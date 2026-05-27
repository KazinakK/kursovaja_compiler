	.text
	.abicalls
	.section	.mdebug.abi32,"",@progbits
	.nan	legacy
	.module	fp=xx
	.module	nooddspreg
	.text
	.file	"04_logic.ll"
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
	lw	$2, 12($sp)
	addiu	$1, $zero, 3
	slt	$1, $1, $2
	slti	$2, $2, 10
	and	$1, $1, $2
	sb	$1, 11($sp)
	lbu	$1, 11($sp)
	not	$1, $1
	andi	$1, $1, 1
	sb	$1, 10($sp)
	lbu	$1, 10($sp)
	andi	$1, $1, 1
	bgtz	$1, $BB0_2
	nop
# %bb.1:                                # %entry
	b	$BB0_3
	nop
$BB0_2:                                 # %ternary.then.0
	addiu	$1, $zero, 0
	sw	$1, 4($sp)                      # 4-byte Folded Spill
	b	$BB0_4
	nop
$BB0_3:                                 # %ternary.else.1
	addiu	$1, $zero, 1
	sw	$1, 4($sp)                      # 4-byte Folded Spill
	b	$BB0_4
	nop
$BB0_4:                                 # %ternary.end.2
	lw	$2, 4($sp)                      # 4-byte Folded Reload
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
