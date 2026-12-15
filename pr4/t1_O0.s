	.file	"main.cpp"
	.intel_syntax noprefix
	.text
	.globl	_Z3addii
	.def	_Z3addii;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z3addii
_Z3addii:
.LFB21:
	push	rbp
	.seh_pushreg	rbp
	mov	rbp, rsp
	.seh_setframe	rbp, 0
	.seh_endprologue
	mov	DWORD PTR 16[rbp], ecx
	mov	DWORD PTR 24[rbp], edx
	mov	edx, DWORD PTR 16[rbp]
	mov	eax, DWORD PTR 24[rbp]
	add	eax, edx
	pop	rbp
	ret
	.seh_endproc
	.globl	_Z7mul_addxxx
	.def	_Z7mul_addxxx;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z7mul_addxxx
_Z7mul_addxxx:
.LFB22:
	push	rbp
	.seh_pushreg	rbp
	mov	rbp, rsp
	.seh_setframe	rbp, 0
	.seh_endprologue
	mov	QWORD PTR 16[rbp], rcx
	mov	QWORD PTR 24[rbp], rdx
	mov	QWORD PTR 32[rbp], r8
	mov	rax, QWORD PTR 16[rbp]
	imul	rax, QWORD PTR 24[rbp]
	mov	rdx, rax
	mov	rax, QWORD PTR 32[rbp]
	add	rax, rdx
	pop	rbp
	ret
	.seh_endproc
	.globl	_Z6max_ofii
	.def	_Z6max_ofii;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z6max_ofii
_Z6max_ofii:
.LFB23:
	push	rbp
	.seh_pushreg	rbp
	mov	rbp, rsp
	.seh_setframe	rbp, 0
	.seh_endprologue
	mov	DWORD PTR 16[rbp], ecx
	mov	DWORD PTR 24[rbp], edx
	mov	eax, DWORD PTR 16[rbp]
	cmp	eax, DWORD PTR 24[rbp]
	jle	.L6
	mov	eax, DWORD PTR 16[rbp]
	jmp	.L7
.L6:
	mov	eax, DWORD PTR 24[rbp]
.L7:
	pop	rbp
	ret
	.seh_endproc
	.globl	_Z6sum_toi
	.def	_Z6sum_toi;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z6sum_toi
_Z6sum_toi:
.LFB24:
	push	rbp
	.seh_pushreg	rbp
	mov	rbp, rsp
	.seh_setframe	rbp, 0
	sub	rsp, 16
	.seh_stackalloc	16
	.seh_endprologue
	mov	DWORD PTR 16[rbp], ecx
	mov	DWORD PTR -4[rbp], 0
	mov	DWORD PTR -8[rbp], 1
	jmp	.L9
.L10:
	mov	eax, DWORD PTR -8[rbp]
	add	DWORD PTR -4[rbp], eax
	add	DWORD PTR -8[rbp], 1
.L9:
	mov	eax, DWORD PTR -8[rbp]
	cmp	eax, DWORD PTR 16[rbp]
	jle	.L10
	mov	eax, DWORD PTR -4[rbp]
	add	rsp, 16
	pop	rbp
	ret
	.seh_endproc
	.globl	_Z6var_fni
	.def	_Z6var_fni;	.scl	2;	.type	32;	.endef
	.seh_proc	_Z6var_fni
_Z6var_fni:
.LFB25:
	push	rbp
	.seh_pushreg	rbp
	mov	rbp, rsp
	.seh_setframe	rbp, 0
	.seh_endprologue
	mov	DWORD PTR 16[rbp], ecx
	mov	eax, DWORD PTR 16[rbp]
	sal	eax, 3
	pop	rbp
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
	.text
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
.LFB26:
	push	rbp
	.seh_pushreg	rbp
	mov	rbp, rsp
	.seh_setframe	rbp, 0
	sub	rsp, 96
	.seh_stackalloc	96
	.seh_endprologue
	call	__main
	mov	DWORD PTR -4[rbp], 287454020
	mov	DWORD PTR -8[rbp], -1
	mov	BYTE PTR -9[rbp], -56
	movzx	eax, BYTE PTR -9[rbp]
	mov	BYTE PTR -10[rbp], al
	mov	DWORD PTR -16[rbp], -3
	mov	eax, DWORD PTR -16[rbp]
	mov	ecx, eax
	call	_Z6var_fni
	mov	DWORD PTR -20[rbp], eax
	mov	eax, DWORD PTR -20[rbp]
	lea	rcx, .LC0[rip]
	mov	edx, eax
	call	__mingw_printf
	mov	edx, 3
	mov	ecx, 2
	call	_Z3addii
	mov	DWORD PTR -24[rbp], eax
	mov	r8d, 100
	mov	edx, 7
	mov	ecx, 6
	call	_Z7mul_addxxx
	mov	QWORD PTR -32[rbp], rax
	mov	edx, 4
	mov	ecx, -5
	call	_Z6max_ofii
	mov	DWORD PTR -36[rbp], eax
	mov	ecx, 10
	call	_Z6sum_toi
	mov	DWORD PTR -40[rbp], eax
	movsx	edx, BYTE PTR -10[rbp]
	movzx	r9d, BYTE PTR -9[rbp]
	mov	r8d, DWORD PTR -8[rbp]
	mov	eax, DWORD PTR -4[rbp]
	lea	rcx, .LC1[rip]
	mov	DWORD PTR 32[rsp], edx
	mov	edx, eax
	call	__mingw_printf
	mov	r9d, DWORD PTR -36[rbp]
	mov	r8, QWORD PTR -32[rbp]
	mov	eax, DWORD PTR -24[rbp]
	lea	rcx, .LC2[rip]
	mov	edx, DWORD PTR -40[rbp]
	mov	DWORD PTR 32[rsp], edx
	mov	edx, eax
	call	__mingw_printf
	mov	eax, 0
	add	rsp, 96
	pop	rbp
	ret
	.seh_endproc
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (GNU) 15.2.0"
