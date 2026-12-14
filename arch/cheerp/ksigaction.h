#include <features.h>
#include <signal.h>

/* The start of the signal frame that the kernel makes for a handler: i386's
 * rt_sigframe, with the handler in place of the return address. uc_flags
 * of the ucontext_t is the number of parameters that the handler has. */
struct k_sigframe {
	void (*handler)(int, siginfo_t *, void *);
	int sig;
	siginfo_t *info;
	ucontext_t *uc;
};

/* The kernel returns from a system call into the restorer, with the address
 * of the signal frame as the argument. The result of the restorer is the
 * result of the system call. */
struct k_sigaction {
	void (*handler)(int);
	unsigned long flags;
	long (*restorer)(void *);
	unsigned mask[2];
};

hidden long __restore(void *), __restore_rt(void *);
