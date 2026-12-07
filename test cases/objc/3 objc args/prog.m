#if !defined(__OBJC__) || defined(__cplusplus)
#error Expected Objective-C mode for .m
#endif
#include <stdio.h>

int main(void)
{
#ifdef MESON_TEST
  int x = 3;
#endif

  printf("x = %d\n", x);
  return 0;
}
