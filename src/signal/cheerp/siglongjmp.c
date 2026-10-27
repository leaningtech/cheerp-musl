#include <setjmp.h>
#include <signal.h>
#include "syscall.h"
#include "pthread_impl.h"

_Noreturn void siglongjmp(sigjmp_buf buf, int ret)
{
#if defined(__wasm__) && !defined(__CHEERP__)
	// NOTE: sigsetjmp is a macro that cannot restore the mask when it returns again, so the
	//       jump restores the mask sigsetjmp saved
	if (buf->__fl)
		__syscall(SYS_rt_sigprocmask, SIG_SETMASK, buf->__ss, 0, _NSIG/8);
#endif
	longjmp(buf, ret);
}
