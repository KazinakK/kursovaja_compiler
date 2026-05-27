	.text
	.abicalls
	.section	.mdebug.abi32,"",@progbits
	.nan	legacy
	.module	fp=xx
	.module	nooddspreg
	.text
	.file	"02_if_else_ternary.ll"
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
	addiu	$2, $zero, 0
	slt	$1, $zero, $1
	bgtz	$1, $BB0_2
	nop
# %bb.1:                                # %entry
	b	$BB0_3
	nop
$BB0_2:                                 # %ternary.then.0
	addiu	$1, $zero, 1
	sw	$1, 4($sp)                      # 4-byte Folded Spill
	b	$BB0_4
	nop
$BB0_3:                                 # %ternary.else.1
	addiu	$1, $zero, 0
	addiu	$1, $zero, 1
	negu	$1, $1
	sw	$1, 4($sp)                      # 4-byte Folded Spill
$BB0_4:                                 # %ternary.end.2
	lw	$1, 4($sp)                      # 4-byte Folded Reload
	sw	$1, 8($sp)
	lw	$1, 12($sp)
	addiu	$2, $zero, 0
	xor	$1, $1, $zero
	sltiu	$1, $1, 1
	bgtz	$1, $BB0_6
	nop
# %bb.5:                                # %ternary.end.2
	b	$BB0_7
	nop
$BB0_6:                                 # %if.then.3
	addiu	$2, $zero, 0
	addiu	$sp, $sp, 16
	jr	$ra
	nop
$BB0_7:                                 # %if.else.4
	lw	$1, 8($sp)
	lw	$2, 12($sp)
	addiu	$3, $zero, 4
	addu	$2, $2, $3
	mul	$2, $1, $2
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
