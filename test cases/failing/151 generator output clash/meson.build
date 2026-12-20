project('generator output clash', 'c')

# Two inputs with the same name in different directories produce the same
# generator output in the target's private directory.
copy = find_program('copyfile.py')
g = generator(copy, output: '@BASENAME@.c', arguments: ['@INPUT@', '@OUTPUT@'])
static_library('clash', g.process('a/x.in', 'b/x.in'))
