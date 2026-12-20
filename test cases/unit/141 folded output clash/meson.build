project('folded output clash', 'c')

# Distinct names to Ninja, one file on default APFS, HFS+ and NTFS.
py = find_program('python3')
w = [py, '-c', 'import sys; open(sys.argv[1], "w").write(sys.argv[2])', '@OUTPUT@']
custom_target('upper', output: 'Config.h', command: w + ['upper'], build_by_default: true)
custom_target('lower', output: 'config.h', command: w + ['lower'], build_by_default: true)
custom_target('nfc', output: 'caf\u00e9.h', command: w + ['nfc'], build_by_default: true)
custom_target('nfd', output: 'cafe\u0301.h', command: w + ['nfd'], build_by_default: true)
subdir('sub')
