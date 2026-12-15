	.file	"main.cpp"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	_Z3addii
	.def	_Z3addii;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z3addii
_Z3addii:
.LFB24:
	.seh_endprologue
	lea	eax, [rcx+rdx]
	ret
	.seh_endproc
	.p2align 4
	.globl	_Z7mul_addxxx
	.def	_Z7mul_addxxx;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z7mul_addxxx
_Z7mul_addxxx:
.LFB25:
	.seh_endprologue
	imul	rcx, rdx
	lea	rax, [rcx+r8]
	ret
	.seh_endproc
	.p2align 4
	.globl	_Z6max_ofii
	.def	_Z6max_ofii;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z6max_ofii
_Z6max_ofii:
.LFB26:
	.seh_endprologue
	cmp	ecx, edx
	mov	eax, edx
	cmovge	eax, ecx
	ret
	.seh_endproc
	.p2align 4
	.globl	_Z6sum_toi
	.def	_Z6sum_toi;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z6sum_toi
_Z6sum_toi:
.LFB27:
	.seh_endprologue
	mov	r8d, ecx
	test	ecx, ecx
	jle	.L8
	xor	edx, edx
	and	r8d, 1
	lea	ecx, 1[rcx]
	mov	eax, 1
	je	.L7
	mov	eax, 2
	mov	edx, 1
	cmp	eax, ecx
	je	.L5
	.p2align 4
	.p2align 4
	.p2align 3
.L7:
	lea	edx, 1[rdx+rax*2]
	add	eax, 2
	cmp	eax, ecx
	jne	.L7
.L5:
	mov	eax, edx
	ret
	.p2align 4,,10
	.p2align 3
.L8:
	xor	edx, edx
	mov	eax, edx
	ret
	.seh_endproc
	.p2align 4
	.globl	_Z6var_fni
	.def	_Z6var_fni;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z6var_fni
_Z6var_fni:
.LFB28:
	.seh_endprologue
	lea	eax, 0[0+rcx*8]
	ret
	.seh_endproc
	.section .rdata,"dr"
.LC0:
	.ascii "var_fn=%d\12\0"
.LC1:
	.ascii "x=%d m=%d u=%u v=%d\12\0"
	.align 8
.LC2:
	.ascii "add=%d mul_add=%lld max_of=%d sum_to=%d\12\0"
	.section	.text.startup,"x"
	.p2align 4
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
.LFB29:
	sub	rsp, 56
	.seh_stackalloc	56
	.seh_endprologue
	call	__main
	mov	edx, -24
	lea	rcx, .LC0[rip]
	call	__mingw_printf
	mov	r9d, 200
	mov	r8d, -1
	mov	DWORD PTR 32[rsp], -56
	mov	edx, 287454020
	lea	rcx, .LC1[rip]
	call	__mingw_printf
	mov	r9d, 4
	mov	r8d, 142
	mov	DWORD PTR 32[rsp], 55
	mov	edx, 5
	lea	rcx, .LC2[rip]
	call	__mingw_printf
	xor	eax, eax
	add	rsp, 56
	ret
	.seh_endproc
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (GNU) 15.2.0"
