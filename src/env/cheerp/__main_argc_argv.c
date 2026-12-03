#if defined(__wasm__) && !defined(__CHEERP__)

extern char **__environ;

// NOTE: Clang keeps the name of a main(int, char **, char **), which takes the environment too. This
//       definition is only linked when the program has no main(int, char **): a weak one would also hide
//       a main the linker has yet to pull from an archive.
int main(int argc, char **argv, char **envp);

int __main_argc_argv(int argc, char **argv)
{
	return main(argc, argv, __environ);
}
#endif
