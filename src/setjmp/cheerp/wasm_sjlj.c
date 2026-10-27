#if defined(__wasm__) && !defined(__CHEERP__)
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>

// NOTE: clang's -wasm-enable-sjlj lowering turns each setjmp into __wasm_setjmp, which records the
//       invocation of the calling function and the label of the setjmp site, and each longjmp into
//       __wasm_longjmp, which throws the __c_longjmp exception. The function that called setjmp
//       catches it and asks __wasm_setjmp_test whether the jump targets one of its own setjmps.

struct wasm_jmp_buf {
	void *func_invocation_id;
	uint32_t label;
	// The exception carries a pointer to these, stored in the jmp_buf so that threads don't share them
	struct {
		void *env;
		int val;
	} arg;
};

_Static_assert(sizeof(struct wasm_jmp_buf) <= sizeof(((jmp_buf){0})->__jb), "jmp_buf too small");

void __wasm_setjmp(void *env, uint32_t label, void *func_invocation_id)
{
	struct wasm_jmp_buf *jb = env;
	jb->func_invocation_id = func_invocation_id;
	jb->label = label;
}

uint32_t __wasm_setjmp_test(void *env, void *func_invocation_id)
{
	struct wasm_jmp_buf *jb = env;
	if (jb->func_invocation_id == func_invocation_id)
		return jb->label;
	return 0;
}

_Noreturn void __wasm_longjmp(void *env, int val)
{
	struct wasm_jmp_buf *jb = env;
	jb->arg.env = env;
	jb->arg.val = val ? val : 1;
	__builtin_wasm_throw(1, &jb->arg);
}

// NOTE: Callers built with the lowering never reach these: they are for code built without it,
//       like the rest of the libc
_Noreturn void longjmp(jmp_buf env, int val)
{
	__wasm_longjmp(env, val);
}

_Noreturn void _longjmp(jmp_buf env, int val)
{
	__wasm_longjmp(env, val);
}

int __sigsetjmp_save(sigjmp_buf buf, int savemask)
{
	buf->__fl = savemask;
	if (savemask)
		sigprocmask(SIG_SETMASK, 0, (sigset_t *)buf->__ss);
	return 0;
}
#endif
