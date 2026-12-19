## `find_library` on macOS skips libraries without a usable slice

When `find_library` searches directories for a library file on macOS, it now
checks the file's architectures with `lipo` again. A library without a slice
for the compiler's target is skipped, so the search can go on to a matching
copy in a later directory.

When the compiler targets arm64e, a plain arm64 slice is not accepted: dyld
will not load arm64 code into an arm64e process. `arm64e.x1`, the subtype
added in macOS 27, is not treated as a substitute for `arm64e` or `arm64`.
Files that `lipo` cannot read, such as `.tbd` stubs, are still left to the
linker.
