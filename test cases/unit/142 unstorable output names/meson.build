project('unstorable output names', 'c')

# Names some filesystems cannot store. Only the text lives in this file, so
# the repository itself stays checkout-safe everywhere.
py = find_program('python3')
w = [py, '-c', 'import sys; open(sys.argv[1], "w").write("x")', '@OUTPUT@']
foreach n : get_option('names')
  custom_target('t' + n.underscorify(), output: n, command: w, build_by_default: true)
endforeach
