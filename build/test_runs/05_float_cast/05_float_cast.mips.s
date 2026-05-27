	.text
	.abicalls
	.section	.mdebug.abi32,"",@progbits
	.nan	legacy
	.module	fp=xx
	.module	nooddspreg
	.text
	.file	"05_float_cast.ll"
	.globl	compiled_fn                     # -- Begin function compiled_fn
	.p2align	2
	.type	compiled_fn,@function
	.set	nomicromips
	.set	nomips16
	.ent	compiled_fn
compiled_fn:                            # @compiled_fn
	.cfi_startproc
	.frame	$sp,16,$ra
	.mask 	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noat
# %bb.0:                                # %entry
	addiu	$sp, $sp, -16
	.cfi_def_cfa_offset 16
	sw	$4, 12($sp)
	lw	$1, 12($sp)
	mtc1	$1, $f0
	cvt.d.w	$f0, $f0
	lui	$2, 16376
	addiu	$1, $zero, 0
	mtc1	$1, $f2
	mthc1	$2, $f2
	mul.d	$f0, $f0, $f2
	sdc1	$f0, 0($sp)
	ldc1	$f0, 0($sp)
	trunc.w.d	$f0, $f0
	mfc1	$2, $f0
	addiu	$sp, $sp, 16
	jr	$ra
	nop
	.set	at
	.set	macro
	.set	reorder
	.end	compiled_fn
$func_end0:
	.size	compiled_fn, ($func_end0)-compiled_fn
	.cfi_endproc
                                        # -- End function
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.text
