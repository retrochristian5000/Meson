project('objective c++ args', 'objcpp',
  default_options: ['objcpp_args=-DMESON_OBJCPP_CONFIG_TEST'])

if get_option('backend').startswith('vs')
  error('MESON_SKIP_TEST: objcpp is not supported by vs backend')
endif

add_project_arguments('-DMESON_OBJCPP_PROJECT_TEST', language: 'objcpp')
exe = executable('prog', 'prog.mm', objcpp_args : ['-DMESON_OBJCPP_TEST'])
test('objective c++ args', exe)
