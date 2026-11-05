// NOTE: Only programs built by upstream clang start here, Cheerp generates its own _start
__asm__(
".globaltype __stack_pointer, i32 \n"
".functype " START "_c (i32) -> () \n"
".globl " START " \n"
".export_name " START ", " START " \n"
".type " START ",@function \n"
START ": \n"
".functype " START " () -> () \n"
"	global.get __stack_pointer \n"
"	call " START "_c \n"
"	end_function \n"
);
