## Clear error for `|` in file names with the Ninja backend

On a Ninja build line `|` separates implicit and order-only dependencies,
and Ninja has no escape for it. A source or output whose name contains `|`
used to produce a `build.ninja` that failed at build time with an unrelated
"missing and no known rule to make it" error. Meson now refuses at setup and
names the file.
