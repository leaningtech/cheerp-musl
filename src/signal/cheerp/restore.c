#include <signal.h>
#include "syscall.h"
#include "ksigaction.h"

/* The type of an indirect call must match the type of the function, so the
 * handler is called with the number of arguments that the kernel reports.
 * SA_SIGINFO does not decide it: a handler with three parameters may be
 * installed without the flag. */
#if defined(__wasm__) && !defined(__CHEERP__)
/* clang refuses the tail call below unless the function has the feature */
__attribute__((__target__("tail-call")))
#endif
hidden long __restore_rt(void *frame)
{
	struct k_sigframe *f = frame;
	switch (f->uc->uc_flags) {
	case 0:
		((void (*)(void))f->handler)();
		break;
	case 1:
		((void (*)(int))f->handler)(f->sig);
		break;
	case 2:
		((void (*)(int, siginfo_t *))f->handler)(f->sig, f->info);
		break;
	default:
		f->handler(f->sig, f->info, f->uc);
	}
	/* rt_sigreturn restores the stack pointer that the signal frame saved.
	 * It must be a tail call: the frame of this function is then released
	 * before the call, and nothing sets the stack pointer after it. */
	__attribute__((__musttail__)) return __syscall_rt_sigreturn(frame);
}

hidden long __restore(void *) __attribute__((__alias__("__restore_rt")));
