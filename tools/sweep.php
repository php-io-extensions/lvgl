<?php

declare(strict_types=1);

/*
 * The NULL sweep: every function of ext-lvgl that takes a handle, called in a child process with each of
 * its handles holding NULL and the lvgl-null-handle check turned off, after lv_init() and a 32 x 32
 * display. It answers which functions LVGL dereferences NULL in (the child dies by a signal) and which it
 * checks itself: the first keep the refusal, the second pass NULL through.
 *
 *   php tools/sweep.php                 every function
 *   php tools/sweep.php --one <name>    one function
 *
 * Needs a probe build (configure --enable-lvgl-probes). On macOS the children run under libgmalloc.
 * Prints one line per function: "<name> crashes (signal N)" or "<name> passes NULL". Exit 1 when the
 * build is not a probe build.
 */

if (! defined('PHPLV_PROBES')) {
    fwrite(STDERR, "ext-lvgl is not a probe build (configure --enable-lvgl-probes)\n");
    exit(1);
}

/** The PHP expression for one argument of $p, with handles holding NULL. */
function sweep_argument(ReflectionParameter $p): string
{
    $type = $p->getType();
    $name = $type instanceof ReflectionNamedType ? $type->getName() : 'mixed';
    if ($p->isPassedByReference()) {
        return '$ref'.$p->getPosition();
    }
    if (class_exists($name)) {
        $class = new ReflectionClass($name);
        if ($class->hasMethod('fromPointer')) {
            return "{$name}::fromPointer(0)";
        }
        $init = preg_replace('/_t$/', '_init', $name);
        if (function_exists($init)) {
            return "(static function () { \$d = new {$name}(); {$init}(\$d); return \$d; })()";
        }
        if ($name === 'lv_grad_stop_t') {
            return "(static function () { \$s = new lv_grad_stop_t(); \$s->color = lv_color_hex(0); return \$s; })()";
        }

        return "new {$name}()";
    }

    return match ($name) {
        'int' => '1',
        'float' => '1.0',
        'bool' => 'false',
        'string' => "'x'",
        'array' => '[]',
        'callable' => 'static function (...$a) { return 0; }',
        default => 'null',
    };
}

/** @return array{int|null, string} the signal the child died by, or null, and its output */
function sweep_run(string $function, string $call): array
{
    $script = "<?php\nlv_init();\nlv_display_create(32, 32);\ntry { {$call}; } catch (Throwable \$t) { echo get_class(\$t), ': ', \$t->getMessage(), \"\\n\"; }\necho \"SURVIVED\\n\";\n";
    $file = tempnam(sys_get_temp_dir(), 'lv-sweep').'.php';
    file_put_contents($file, $script);
    $env = getenv();
    $env['PHPLV_PROBE_OFF'] = 'lvgl-null-handle';
    $env['XDEBUG_MODE'] = 'off';
    if (PHP_OS_FAMILY === 'Darwin') {
        $env['DYLD_INSERT_LIBRARIES'] = '/usr/lib/libgmalloc.dylib';
        $env['USE_ZEND_ALLOC'] = '0';
    }
    $process = proc_open([PHP_BINARY, '-d', 'memory_limit=128M', $file], [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $out = (string) stream_get_contents($pipes[1]).(string) stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    do {
        $status = proc_get_status($process);
    } while ($status['running'] && usleep(5_000) === null);
    proc_close($process);
    @unlink($file);

    return [$status['signaled'] ? $status['termsig'] : null, $out];
}

$only = ($i = array_search('--one', $argv, true)) !== false ? ($argv[$i + 1] ?? '') : null;
foreach ((new ReflectionExtension('lvgl'))->getFunctions() as $function) {
    $name = $function->getName();
    if ($only !== null && $name !== $only) {
        continue;
    }
    $handles = array_filter($function->getParameters(), static function (ReflectionParameter $p): bool {
        $t = $p->getType();

        return $t instanceof ReflectionNamedType && class_exists($t->getName()) && method_exists($t->getName(), 'fromPointer');
    });
    if ($handles === []) {
        continue;
    }
    $args = implode(', ', array_map('sweep_argument', $function->getParameters()));
    [$signal, $out] = sweep_run($name, "{$name}({$args})");
    echo $signal !== null ? "{$name} crashes (signal {$signal})\n" : (str_contains($out, 'SURVIVED') ? "{$name} passes NULL\n" : "{$name} other: ".trim($out)."\n");
}
