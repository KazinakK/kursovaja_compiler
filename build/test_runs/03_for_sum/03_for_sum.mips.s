	.text
	.abicalls
	.section	.mdebug.abi32,"",@progbits
	.nan	legacy
	.module	fp=xx
	.module	nooddspreg
	.text
	.file	"03_for_sum.ll"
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
	addiu	$1, $zero, 0
	sw	$zero, 8($sp)
	lw	$1, 12($sp)
	sw	$1, 0($sp)                      # 4-byte Folded Spill
	addiu	$1, $zero, 1
	sw	$1, 4($sp)
$BB0_1:                                 # %for.cond.0
                                        # =>This Inner Loop Header: Depth=1
	lw	$1, 0($sp)                      # 4-byte Folded Reload
	lw	$2, 4($sp)
	slt	$1, $1, $2
	xori	$1, $1, 1
	bgtz	$1, $BB0_3
	nop
# %bb.2:                                # %for.cond.0
	b	$BB0_5
	nop
$BB0_3:                                 # %for.body.1
                                        #   in Loop: Header=BB0_1 Depth=1
	lw	$1, 8($sp)
	lw	$2, 4($sp)
	addu	$1, $1, $2
	sw	$1, 8($sp)
# %bb.4:                                # %for.step.2
                                        #   in Loop: Header=BB0_1 Depth=1
	lw	$1, 4($sp)
	addiu	$2, $zero, 1
	addu	$1, $1, $2
	sw	$1, 4($sp)
	b	$BB0_1
	nop
$BB0_5:                                 # %for.end.3
	lw	$2, 8($sp)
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
