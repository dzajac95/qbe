#include "all.h"

int armv6_rsave[] = {
	R0,  R1,  R2,  R3,  R4, R5, R6,
    R7, R8, R9, R10, R11, R12, SP, LR, PC,
	-1
};

//callee-saved registers go in rclob?
int armv6_rclob[] = {
    R4, R5, R6, R7, R8, R10, R11, SP,
	-1
};

#define RGLOB (BIT(LR) | BIT(SP) | BIT(R9))

static int
armv6_memargs(int op)
{
	(void)op;
	return 0;
}

Target T_armv6 = {
	.name = "armv6",
	.abi0 = elimsb,
	.emitfin = elf_emitfin,
	.asloc = ".L",
	.gpr0 = R0,
	.ngpr = NGPR,
	.fpr0 = 0,
	.nfpr = NFPR,
	.rglob = RGLOB,
	.nrglob = 3,
	.rsave = armv6_rsave,
	.nrsave = {NGPS, NFPS},
	.retregs = NULL, //armv6_retregs,
	.argregs = NULL, //armv6_argregs,
	.memargs = armv6_memargs,
	.isel = NULL, //armv6_isel,
	.abi1 = armv6_abi,
	.emitfn = NULL, //armv6_emitfn,
	.cansel = 0,
};

// MAKESURE(globals_are_not_arguments,
// 	(RGLOB & (BIT(R8+1) - 1)) == 0
// );
MAKESURE(rsave_size_ok, sizeof armv6_rsave == (NGPS+1) * sizeof(int));
MAKESURE(rclob_size_ok, sizeof armv6_rclob == (NCLR+1) * sizeof(int));
