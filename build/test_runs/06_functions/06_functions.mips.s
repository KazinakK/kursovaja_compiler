	.text
	.abicalls
	.section	.mdebug.abi32,"",@progbits
	.nan	legacy
	.module	fp=xx
	.module	nooddspreg
	.text
	.file	"06_functions.ll"
	.globl	add_twice                       # -- Begin function add_twice
	.p2align	2
	.type	add_twice,@function
	.set	nomicromips
	.set	nomips16
	.ent	add_twice
add_twice:                              # @add_twice
	.cfi_startproc
	.frame	$sp,8,$ra
	.mask 	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noat
# %bb.0:                                # %entry
	addiu	$sp, $sp, -8
	.cfi_def_cfa_offset 8
	sw	$4, 4($sp)
	sw	$5, 0($sp)
	lw	$1, 4($sp)
	lw	$2, 0($sp)
	addu	$1, $1, $2
	lw	$2, 0($sp)
	addu	$2, $1, $2
	addiu	$sp, $sp, 8
	jr	$ra
	nop
	.set	at
	.set	macro
	.set	reorder
	.end	add_twice
$func_end0:
	.size	add_twice, ($func_end0)-add_twice
	.cfi_endproc
                                        # -- End function
	.globl	compiled_fn                     # -- Begin function compiled_fn
	.p2align	2
	.type	compiled_fn,@function
	.set	nomicromips
	.set	nomips16
	.ent	compiled_fn
compiled_fn:                            # @compiled_fn
	.cfi_startproc
	.frame	$sp,24,$ra
	.mask 	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noat
# %bb.0:                                # %entry
	lui	$2, %hi(_gp_disp)
	addiu	$2, $2, %lo(_gp_disp)
	addiu	$sp, $sp, -24
	.cfi_def_cfa_offset 24
	sw	$ra, 20($sp)                    # 4-byte Folded Spill
	.cfi_offset 31, -4
	addu	$1, $2, $25
	sw	$4, 16($sp)
	lw	$4, 16($sp)
	addiu	$5, $zero, 3
	lw	$25, %got(add_twice)($1)
	.reloc ($tmp0), R_MIPS_JALR, add_twice
$tmp0:
	jalr	$25
	nop
	lw	$ra, 20($sp)                    # 4-byte Folded Reload
	addiu	$sp, $sp, 24
	jr	$ra
	nop
	.set	at
	.set	macro
	.set	reorder
	.end	compiled_fn
$func_end1:
	.size	compiled_fn, ($func_end1)-compiled_fn
	.cfi_endproc
                                        # -- End function
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym add_twice
	.text
