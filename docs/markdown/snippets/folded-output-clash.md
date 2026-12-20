## Outputs that differ only in case or Unicode normalization

Two build outputs such as `Config.h` and `config.h`, or `café.h` written in
NFC and in NFD, are distinct to Ninja but one file on default APFS, HFS+ and
NTFS, so one silently overwrote the other there. Meson now detects such
pairs. It probes the build directory once: if its filesystem folds those
names, setup fails naming both producers; otherwise it warns, because the
project would break on such a filesystem.
