#if !defined(__OBJC__) || !defined(__cplusplus)
#error Expected Objective-C++ mode for .mm
#endif
#if !defined(MESON_OBJCPP_TEST) || !defined(MESON_OBJCPP_CONFIG_TEST) || !defined(MESON_OBJCPP_PROJECT_TEST)
#error Missing Objective-C++ target, configuration or project arguments
#endif

#include <stdio.h>

class TestClass
{
};

int main()
{
  printf("Objective-C++ arguments active\n");
  return 0;
}
