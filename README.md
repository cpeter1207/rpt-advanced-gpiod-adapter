# RPT Advanced GPIO adapter

This library exposes the released RPT Advanced C ABI for libgpiod.
The independently versioned Debian packages install the existing SONAME in
the standard multiarch directory instead of replacing the legacy private copy.

Run make quality and make platform-verify with the pinned Debian quality
environment. The AMD64 platform runs the full instrumented suite once and
checks strict production coverage; packaging checks exercise the ordinary DSO.
