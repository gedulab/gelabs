	.file	"intflow.c"
	.text
	.p2align 4
	.globl	overflow_check
	.type	overflow_check, @function
overflow_check:
.LFB3:
	.cfi_startproc
	leal	1(%rdi), %eax
	cmpl	%edi, %eax
	setl	%al
	movzbl	%al, %eax
	ret
	.cfi_endproc
.LFE3:
	.size	overflow_check, .-overflow_check
	.p2align 4
	.globl	len_add_ok
	.type	len_add_ok, @function
len_add_ok:
.LFB4:
	.cfi_startproc
	leal	(%rdi,%rsi), %eax
	cmpl	%edi, %eax
	setl	%al
	movzbl	%al, %eax
	ret
	.cfi_endproc
.LFE4:
	.size	len_add_ok, .-len_add_ok
	.p2align 4
	.globl	my_abs
	.type	my_abs, @function
my_abs:
.LFB5:
	.cfi_startproc
	movl	%edi, %eax
	cltd
	xorl	%edx, %eax
	subl	%edx, %eax
	ret
	.cfi_endproc
.LFE5:
	.size	my_abs, .-my_abs
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align 8
.LC0:
	.string	"demo1 overflow_check(INT_MAX) = %d\n"
	.align 8
.LC1:
	.string	"demo2 len_add_ok(INT_MAX, 1) = %d\n"
	.align 8
.LC2:
	.string	"demo3 my_abs(INT_MIN)        = %d\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB6:
	.cfi_startproc
	subq	$24, %rsp
	.cfi_def_cfa_offset 32
	xorl	%esi, %esi
	movl	$.LC0, %edi
	movl	$2147483647, 4(%rsp)
	movl	$-2147483648, 8(%rsp)
	movl	$1, 12(%rsp)
	movl	4(%rsp), %eax
	leal	1(%rax), %edx
	cmpl	%edx, %eax
	setg	%sil
	xorl	%eax, %eax
	call	printf
	movl	12(%rsp), %eax
	movl	4(%rsp), %edx
	xorl	%esi, %esi
	movl	$.LC1, %edi
	addl	%edx, %eax
	cmpl	%eax, %edx
	setg	%sil
	xorl	%eax, %eax
	call	printf
	movl	8(%rsp), %esi
	movl	$.LC2, %edi
	movl	%esi, %eax
	sarl	$31, %eax
	xorl	%eax, %esi
	subl	%eax, %esi
	xorl	%eax, %eax
	call	printf
	xorl	%eax, %eax
	addq	$24, %rsp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE6:
	.size	main, .-main
	.ident	"GCC: (GNU) 10.2.1 20200825 (Alibaba 10.2.1-3.8 2.32)"
	.section	.note.GNU-stack,"",@progbits
