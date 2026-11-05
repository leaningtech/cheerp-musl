#if defined(__wasm__) && !defined(__CHEERP__)
#include "libc.h"

// NOTE: Clang names a C main(int, char **) __main_argc_argv and a main(void) __main_void. _start calls
//       __main_void, so this one is only linked when the program defines main with arguments.

extern hidden int __libc_argc;
extern hidden char **__libc_argv;

int __main_argc_argv(int argc, char **argv);

int __main_void(void)
{
	return __main_argc_argv(__libc_argc, __libc_argv);
}
#endif
