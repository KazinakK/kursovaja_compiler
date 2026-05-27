	.text
	.abicalls
	.section	.mdebug.abi32,"",@progbits
	.nan	legacy
	.module	fp=xx
	.module	nooddspreg
	.text
	.file	"07_nested_for_ternary.ll"
	.globl	compiled_fn                     # -- Begin function compiled_fn
	.p2align	2
	.type	compiled_fn,@function
	.set	nomicromips
	.set	nomips16
	.ent	compiled_fn
compiled_fn:                            # @compiled_fn
	.cfi_startproc
	.frame	$fp,40,$ra
	.mask 	0xc0000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noat
# %bb.0:                                # %entry
	addiu	$sp, $sp, -40
	.cfi_def_cfa_offset 40
	sw	$ra, 36($sp)                    # 4-byte Folded Spill
	sw	$fp, 32($sp)                    # 4-byte Folded Spill
	.cfi_offset 31, -4
	.cfi_offset 30, -8
	move	$fp, $sp
	.cfi_def_cfa_register 30
	sw	$4, 28($fp)
	addiu	$1, $zero, 0
	sw	$zero, 24($fp)
	lw	$1, 28($fp)
	sw	$1, 16($fp)                     # 4-byte Folded Spill
	addiu	$1, $zero, 0
	sw	$zero, 20($fp)
$BB0_1:                                 # %for.cond.0
                                        # =>This Inner Loop Header: Depth=1
	lw	$2, 16($fp)                     # 4-byte Folded Reload
	lw	$1, 20($fp)
	slt	$1, $1, $2
	bgtz	$1, $BB0_3
	nop
# %bb.2:                                # %for.cond.0
	b	$BB0_9
	nop
$BB0_3:                                 # %for.body.1
                                        #   in Loop: Header=BB0_1 Depth=1
	move	$1, $sp
	addiu	$1, $1, -8
	sw	$1, 12($fp)                     # 4-byte Folded Spill
	move	$sp, $1
	lw	$2, 20($fp)
	addiu	$1, $zero, 2
	div	$zero, $2, $1
	teq	$1, $zero, 7
	mfhi	$1
	addiu	$2, $zero, 0
	xor	$1, $1, $zero
	sltiu	$1, $1, 1
	bgtz	$1, $BB0_5
	nop
# %bb.4:                                # %for.body.1
                                        #   in Loop: Header=BB0_1 Depth=1
	b	$BB0_6
	nop
$BB0_5:                                 # %ternary.then.4
                                        #   in Loop: Header=BB0_1 Depth=1
	lw	$1, 20($fp)
	sw	$1, 8($fp)                      # 4-byte Folded Spill
	b	$BB0_7
	nop
$BB0_6:                                 # %ternary.else.5
                                        #   in Loop: Header=BB0_1 Depth=1
	addiu	$1, $zero, 1
	sw	$1, 8($fp)                      # 4-byte Folded Spill
	b	$BB0_7
	nop
$BB0_7:                                 # %ternary.end.6
                                        #   in Loop: Header=BB0_1 Depth=1
	lw	$2, 12($fp)                     # 4-byte Folded Reload
	lw	$1, 8($fp)                      # 4-byte Folded Reload
	sw	$1, 0($2)
	lw	$1, 24($fp)
	lw	$2, 0($2)
	addu	$1, $1, $2
	sw	$1, 24($fp)
# %bb.8:                                # %for.step.2
                                        #   in Loop: Header=BB0_1 Depth=1
	lw	$1, 20($fp)
	addiu	$2, $zero, 1
	addu	$1, $1, $2
	sw	$1, 20($fp)
	b	$BB0_1
	nop
$BB0_9:                                 # %for.end.3
	lw	$2, 24($fp)
	move	$sp, $fp
	lw	$fp, 32($sp)                    # 4-byte Folded Reload
	lw	$ra, 36($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 40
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
