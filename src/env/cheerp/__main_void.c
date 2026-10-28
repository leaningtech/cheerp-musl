#if defined(__wasm__) && !defined(__CHEERP__)
#include "libc.h"

// NOTE: Clang names a C main(int, char **) __main_argc_argv and a main(void) __main_void. _start calls
//       __main_void, so this one is only linked when the program defines main with arguments.

extern hidden int __libc_argc;
extern hidden char **__libc_argv;

int __main_argc_argv(int argc, char **argv);

extern char **__environ;

// NOTE: Clang keeps the name of a main(int, char **, char **), which takes the environment too
__attribute__((__weak__)) int main(int argc, char **argv, char **envp);

__attribute__((__weak__)) int __main_argc_argv(int argc, char **argv)
{
	return main(argc, argv, __environ);
}

int __main_void(void)
{
	return __main_argc_argv(__libc_argc, __libc_argv);
}
#endif
