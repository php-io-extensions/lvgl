#!/bin/bash
# Linux: inside a container of one release on one CPU, builds the extension for every PHP of each
# series given, loads it, and runs the suite on each, in one job:
#
#   docker run --rm --platform linux/arm64 -e EXTENSION=lvgl -v "$PWD:/src:ro" -v "$TEMP/cells:/cells" \
#       debian:trixie bash /src/.github/scripts/linux-cells.sh "8.4 8.5 8.6"
#
# Each PHP is the one a user of that release installs:
#   thread-safe  php<series>-zts, with its -dev, from the php-io-extensions apt repository
#   system       php<series> from the release itself, or from packages.sury.org where the release
#                does not carry that series; a series neither has for this release and CPU is
#                not built, and the summary says so
# The Debian packages the build and the suite need are the ones composer.json lists under
# extra.venusian.system.apt (build, depends, test). Nothing but the extension under test is
# compiled here, and a module already in /cells/modules (restored from the workflow's cache) is
# not compiled again.
#
# The first PHP also checks the support list, and is built with --enable-lvgl-probes, the one
# build where tests/Probes run.
set -euo pipefail

SERIES_LIST="${1:?usage: linux-cells.sh \"<major.minor> ...\"}"
EXTENSION="${EXTENSION:?EXTENSION names the extension under test, such as lvgl}"

SOURCE=/src
MODULES=/cells/modules
SUMMARY=/cells/summary.md
WORK=/work
REPOSITORY=https://php-io-extensions.github.io/apt
# A run of the suite that has not ended in this many seconds is hung: it is stopped, with its
# output so far, and does not hold the runner until the job's own limit.
SUITE_LIMIT=900
export DEBIAN_FRONTEND=noninteractive COMPOSER_ALLOW_SUPERUSER=1 XDEBUG_MODE=off

mkdir -p "$MODULES" "$WORK"
: > "$SUMMARY"

started=$SECONDS
apt-get update -qq
apt-get install -y -qq --no-install-recommends ca-certificates curl build-essential autoconf pkg-config composer unzip > /dev/null
. /etc/os-release

install -d /etc/apt/keyrings
curl -fsSL --retry 4 "$REPOSITORY/key.gpg" -o /etc/apt/keyrings/php-io-extensions.gpg
echo "deb [signed-by=/etc/apt/keyrings/php-io-extensions.gpg] $REPOSITORY $VERSION_CODENAME main" \
    > /etc/apt/sources.list.d/php-io-extensions.list

# A series the release does not carry comes from packages.sury.org, where its users get it.
for series in $SERIES_LIST; do
    if [[ -z "$(apt-cache search --names-only "^php${series}-cli\$")" ]] \
        && curl -fsSIo /dev/null "https://packages.sury.org/php/dists/${VERSION_CODENAME}/Release"; then
        curl -fsSLo /tmp/debsuryorg-archive-keyring.deb https://packages.sury.org/debsuryorg-archive-keyring.deb
        dpkg -i /tmp/debsuryorg-archive-keyring.deb > /dev/null
        echo "deb [signed-by=/usr/share/keyrings/debsuryorg-archive-keyring.gpg] https://packages.sury.org/php/ ${VERSION_CODENAME} main" \
            > /etc/apt/sources.list.d/sury-php.list
        break
    fi
done
apt-get update -qq

# The suite runs from a copy, so the checkout stays as it was.
mkdir -p "$WORK/suite"
tar -C "$SOURCE" --exclude=./.git --exclude=./vendor -cf - . | tar -C "$WORK/suite" -xf -
cd "$WORK/suite"

printf '| PHP | Build | Suite | Result |\n|---|---|---|---|\n' >> "$SUMMARY"

system_packages() {
    "$1" -r '
        $composer = json_decode(file_get_contents("composer.json"), true, 512, JSON_THROW_ON_ERROR);
        $system = $composer["extra"]["venusian"]["system"]["apt"] ?? [];
        echo implode(" ", array_merge($system["build"] ?? [], $system["depends"] ?? [], $system["test"] ?? []));'
}

# build <series>-<ts> <phpize> <php-config> <module to write> [configure flags]
build() {
    local cell="$1" phpize="$2" config="$3" target="$4" tree
    shift 4
    tree="$WORK/tree-$cell-$(basename "$target" .so)"
    mkdir -p "$tree"
    tar -C "$SOURCE" --exclude=./.git --exclude=./vendor -cf - . | tar -C "$tree" -xf -
    # A pointer of the wrong type is an error on every system here, as it is where a newer
    # compiler already says so: one that only warns builds a module that reads the wrong memory.
    if ! (cd "$tree" && "$phpize" && ./configure "--enable-$EXTENSION" --with-php-config="$config" "$@" \
        CFLAGS="-g -O2 -Werror=incompatible-pointer-types" \
        && make -j"$(nproc)") > "$tree.log" 2>&1; then
        tail -60 "$tree.log" >&2
        return 1
    fi
    mkdir -p "$(dirname "$target")"
    cp "$tree/modules/$EXTENSION.so" "$target"
}

# pest <php> <module> [pest arguments]
# The module is loaded from an ini folder added to this PHP's own, which the PHP processes the
# suite starts inherit.
pest() {
    local php="$1" module="$2" ini
    shift 2
    ini="$WORK/ini-$(basename "$php")-$(basename "$module" .so)"
    mkdir -p "$ini"
    echo "extension=$module" > "$ini/30-$EXTENSION.ini"
    PHP_INI_SCAN_DIR=":$ini" \
        timeout --signal=KILL "$SUITE_LIMIT" "$php" -d memory_limit=128M vendor/bin/pest --ci --colors=never "$@"
}

installed=""
provisioned=""
for series in $SERIES_LIST; do
    for ts in zts nts; do
        if [[ "$ts" == zts ]]; then
            php="php$series-zts"
            phpize="phpize$series-zts"
            config="/usr/bin/php-config$series-zts"
            packages="php$series-zts php$series-zts-dev"
        else
            php="php$series"
            phpize="phpize$series"
            config="/usr/bin/php-config$series"
            # mbstring, xml and curl for the suite; intl for the release's Composer, which calls Normalizer.
            packages="php$series-cli php$series-dev php$series-mbstring php$series-xml php$series-curl php$series-intl"
            if [[ -z "$(apt-cache search --names-only "^php${series}-dev\$")" ]]; then
                printf '| %s nts | | | not packaged for %s on this CPU |\n' "$series" "$VERSION_CODENAME" >> "$SUMMARY"
                continue
            fi
        fi

        echo "::group::PHP $series $ts"
        # shellcheck disable=SC2086 # one package per word
        apt-get install -y -qq --no-install-recommends $packages > /dev/null

        # A cell that got another PHP would pass while testing nothing it claims to.
        PHP_SERIES="$series" PHP_TS="$ts" "$php" -r '
            $ts = PHP_ZTS ? "zts" : "nts";
            if (PHP_MAJOR_VERSION.".".PHP_MINOR_VERSION !== getenv("PHP_SERIES") || $ts !== getenv("PHP_TS")) {
                fwrite(STDERR, "Expected PHP ".getenv("PHP_SERIES")." ".getenv("PHP_TS").", got ".PHP_VERSION." ".$ts.PHP_EOL);
                exit(1);
            }
            echo "PHP ", PHP_VERSION, " ", $ts, ", ", PHP_INT_SIZE * 8, "-bit", PHP_EOL;'

        if [[ -z "$provisioned" ]]; then
            # shellcheck disable=SC2046 # one package per word
            apt-get install -y -qq --no-install-recommends $(system_packages "$php") > /dev/null
            provisioned=yes
        fi

        built="$MODULES/$series-$ts/$EXTENSION.so"
        build_started=$SECONDS
        if [[ -f "$built" ]]; then
            build_note="cached"
        else
            build "$series-$ts" "$phpize" "$config" "$built" || { echo "The build failed for PHP $series $ts" >&2; exit 1; }
            build_note="$((SECONDS - build_started)) s"
        fi

        info="$("$php" -d "extension=$built" --ri "$EXTENSION")"
        sed -n '1,4p' <<< "$info"

        # Composer resolves the suite once, on the first PHP; every later PHP checks it can run it.
        if [[ -z "$installed" ]]; then
            "$php" -d "extension=$built" /usr/bin/composer install --no-interaction --no-progress
            "$php" scripts/support.php --check
        else
            "$php" -d "extension=$built" /usr/bin/composer check-platform-reqs --no-interaction --quiet
        fi

        suite_started=$SECONDS
        result=passed
        pest "$php" "$built" || result="the suite failed"

        # tests/Probes show each kept refusal's crash with its check off, which only a probe build
        # allows: the first PHP of the job is built that way as well.
        if [[ "$result" == passed && -z "$installed" ]]; then
            probes="$MODULES/$series-$ts/$EXTENSION-probes.so"
            if [[ ! -f "$probes" ]]; then
                build "$series-$ts" "$phpize" "$config" "$probes" "--enable-$EXTENSION-probes" \
                    || { echo "The probe build failed for PHP $series $ts" >&2; exit 1; }
            fi
            pest "$php" "$probes" tests/Probes || result="the probe tests failed"
        fi
        installed=yes

        printf '| %s %s | %s | %s s | %s |\n' "$series" "$ts" "$build_note" "$((SECONDS - suite_started))" "$result" >> "$SUMMARY"
        echo "::endgroup::"
        [[ "$result" == passed ]] || { echo "PHP $series $ts: $result" >&2; exit 1; }
    done
done

printf '\nThe whole job took %s s inside the container, the installs included.\n' "$((SECONDS - started))" >> "$SUMMARY"
