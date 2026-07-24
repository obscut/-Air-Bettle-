#include <cstdio>

#if defined(__GNUC__)
// 这个兼容文件只给 MinGW / GCC 使用。
// easyX 某些旧库在这套组合下仍会寻找 __iob_func，
// 而 Visual Studio 自己的 CRT 不需要这段兼容层。
extern "C" FILE* __cdecl __iob_func(void)
{
    return __acrt_iob_func(0);
}

extern "C" FILE* (__cdecl* __imp___iob_func)(void) = __iob_func;
#endif
