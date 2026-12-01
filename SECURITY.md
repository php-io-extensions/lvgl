# Security Policy

## Supported versions

ext-lvgl is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the next
release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/lvgl](https://github.com/php-io-extensions/lvgl) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS) and the output
of `php --ri lvgl`, and the smallest PHP script that shows it. Reports are read and weighed for the
release line in development; before 1.0 there is no response-time commitment.

A defect in LVGL or its ThorVG belongs with the LVGL project. Report it here as well when ext-lvgl
should guard against it.

## Security model

ext-lvgl binds LVGL one to one and compiles LVGL 9.6.0 and its internal ThorVG into the module, so it
is exactly as robust as that copy. It exports `get_module` only: the LVGL and ThorVG symbols stay
inside the module.

- **Addresses.** Display buffers, canvas buffers, `lv_draw_buf_init`'s `data`, the conversion
  helpers' buffers and `lv_vector_path_append_segments`' kinds and numbers are memory addresses, trusted: LVGL writes through them for as long as it uses
  them. Pass only addresses of memory you own that holds what the call reads and writes, such as one
  `lv_draw_buf_goto_xy()` answers, and keep that memory alive while LVGL uses it. `fromPointer()`
  trusts any address it is given. Never pass either an integer from untrusted input.
- **Refusals.** LVGL checks NULL arguments itself in most functions. The extension refuses a handle
  holding NULL only in the functions LVGL dereferences it in, and a negative point count, which LVGL
  reads as a size no copy holds, and segments that would make `lv_vector_path_append_segments` read past
  what its caller described. Each refusal is a `ValueError`, and each has a probe test that shows
  the crash without it.
- **Pass-through.** NULL in a function LVGL checks it in, a NULL display (the default display), and a
  count past a list (the copy holds zeros past it) reach LVGL unchanged.
- **Lifetimes.** LVGL frees objects, displays and buffers; the extension clears each handle when it
  does, so a freed object reaches LVGL as NULL. An image source in a draw descriptor is read when the
  layer is dispatched: destroy a draw buffer only after the layer that draws it is finished.
- **Callbacks.** LVGL calls PHP on the calling thread, inside the LVGL call. A flush callable that
  never calls `lv_display_flush_ready()` leaves LVGL waiting, as in C.

A report is in scope when ext-lvgl itself reads or writes memory it should not, leaks, or crashes on
a call that its README does not document as a pass-through.
