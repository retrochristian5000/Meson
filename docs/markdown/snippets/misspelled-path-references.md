## Warning for references spelled differently from the disk

On a case-insensitive filesystem (default APFS, NTFS) or a normalization-
insensitive one (APFS, HFS+), `files('lib/Foo.c')` finds `Lib/foo.c`, so a
project worked there and failed on Linux or case-sensitive APFS. Meson now
warns, showing the on-disk spelling, when a source file, an
`include_directories()` entry or a `subdir()` differs from the name on disk
only in case or Unicode normalization.
