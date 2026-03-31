#include "../all.h"

enum ArmV6Reg {
	R0 = RXX + 1,
  R1,  R2,  R3,  R4,  R5,  R6,  R7,
  R8,  R9,  R10, R11, R12, SP, LR, PC,
	NGPR = R12 - R0 + 1,
  NFPR = 0,
  NGPS = PC - R0 + 1,
  NFPS = 0,
  NCLR = R8-R4+1 + R11-R10+1 + 1 /* SP */
};
MAKESURE(reg_not_tmp, PC < (int)Tmp0);

/* targ.c */
extern int armv6_rsave[];
extern int armv6_rclob[];

/* abi.c */
bits armv6_retregs(Ref, int[2]);
bits armv6_argregs(Ref, int[2]);
void armv6_abi(Fn *);

/* isel.c */
int armv6_logimm(uint64_t, int);
void armv6_isel(Fn *);

/* emit.c */
void armv6_emitfn(Fn *, FILE *);
