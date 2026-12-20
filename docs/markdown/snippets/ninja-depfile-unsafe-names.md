## Warning for source names that old Ninja misreads in depfiles

Ninja before 1.13.0 ends a depfile path at `&`, `'`, `"` or `?`. GCC and
Clang write those characters unescaped, so an object compiled from such a
source, and everything linked from it, was rebuilt on every run without any
explanation. Meson now warns at setup, naming the affected sources, when the
detected Ninja is older than 1.13.0 and the compiler uses GCC-style depfiles.
MSVC-style dependency tracking is not affected.
