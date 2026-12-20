## Output names that some filesystems cannot store

Meson now checks build output names at setup. A name the build directory's
filesystem refuses (for example one longer than 255 bytes, or `a:b.h` on
NTFS or FAT/exFAT) fails setup with the system's reason instead of failing
mid-build. Names that only some filesystems accept warn: characters that
Windows and FAT/exFAT reject (`< > : " \ | ? *` and control characters),
trailing dots or spaces that Windows strips, and Windows device names such
as `aux` or `com1` with any extension. On Windows, reserved names and
trailing dots or spaces are errors. Reserved device names are never probed,
since opening them on Windows can open the device.
