#ifndef EEREGS_H
#define EEREGS_H

#include <eetypes.h>

#define T0_COUNT ((volatile int *)0x10000000)
#define T0_MODE ((volatile int *)0x10000010)
#define T1_COUNT ((volatile int *)0x10000800)
#define T1_MODE ((volatile int *)0x10000810)
#define T3_MODE ((volatile int *)0x10001810)

#define IPU_CMD ((volatile int *)0x10002000)
#define IPU_CTRL ((volatile int *)0x10002010)
#define IPU_BP ((volatile int *)0x10002020)
#define IPU_TOP ((volatile int *)0x10002030)

#define GIF_CTRL ((volatile int *)0x10003000)
#define GIF_STAT ((volatile int *)0x10003020)

#define VIF0_STAT ((volatile unsigned int *)0x10003800)
#define VIF0_FBRST ((volatile int *)0x10003810)
#define VIF0_ERR ((volatile unsigned int *)0x10003820)
#define VIF0_MARK ((volatile int *)0x10003830)
#define VIF0_CYCLE ((volatile unsigned int *)0x10003840)
#define VIF0_MODE ((volatile unsigned int *)0x10003850)
#define VIF0_NUM ((volatile unsigned int *)0x10003860)
#define VIF0_MASK ((volatile unsigned int *)0x10003870)
#define VIF0_CODE ((volatile unsigned int *)0x10003880)
#define VIF0_ITOPS ((volatile unsigned int *)0x10003890)
#define VIF0_ITOP ((volatile unsigned int *)0x100038D0)
#define VIF0_R0 ((volatile unsigned int *)0x10003900)
#define VIF0_R1 ((volatile unsigned int *)0x10003910)
#define VIF0_R2 ((volatile unsigned int *)0x10003920)
#define VIF0_R3 ((volatile unsigned int *)0x10003930)
#define VIF0_C0 ((volatile unsigned int *)0x10003940)
#define VIF0_C1 ((volatile unsigned int *)0x10003950)
#define VIF0_C2 ((volatile unsigned int *)0x10003960)
#define VIF0_C3 ((volatile unsigned int *)0x10003970)

#define VIF1_STAT ((volatile int *)0x10003C00)
#define VIF1_FBRST ((volatile int *)0x10003C10)

#define VIF0_FIFO ((volatile u_long128 *)0x10004000)
#define VIF1_FIFO ((volatile u_long128 *)0x10005000)
#define IPU_in_FIFO ((volatile u_long128 *)0x10007010)

#define D0_CHCR ((volatile int *)0x10008000)

#define D1_CHCR ((volatile int *)0x10009000)
#define D1_MADR ((volatile int *)0x10009010)
#define D1_QWC ((volatile int *)0x10009020)
#define D1_TADR ((volatile int *)0x10009030)

#define D2_CHCR ((volatile int *)0x1000A000)
#define D2_MADR ((volatile int *)0x1000A010)
#define D2_QWC ((volatile int *)0x1000A020)
#define D2_TADR ((volatile int *)0x1000A030)

#define D3_CHCR ((volatile int *)0x1000B000)
#define D3_MADR ((volatile int *)0x1000B010)
#define D3_QWC ((volatile int *)0x1000B020)

#define D4_CHCR ((volatile int *)0x1000B400)
#define D4_MADR ((volatile int *)0x1000B410)
#define D4_QWC ((volatile int *)0x1000B420)
#define D4_TADR ((volatile int *)0x1000B430)

#define D5_CHCR ((volatile int *)0x1000C000)
#define D6_CHCR ((volatile int *)0x1000C400)
#define D7_CHCR ((volatile int *)0x1000C800)

#define D8_CHCR ((volatile int *)0x1000D000)
#define D8_MADR ((volatile int *)0x1000D010)
#define D8_QWC ((volatile int *)0x1000D020)
#define D8_SADR ((volatile int *)0x1000D080)

#define D9_CHCR ((volatile int *)0x1000D400)
#define D9_MADR ((volatile int *)0x1000D410)
#define D9_QWC ((volatile int *)0x1000D420)
#define D9_TADR ((volatile int *)0x1000D430)
#define D9_SADR ((volatile int *)0x1000D480)

#define D_CTRL ((volatile int *)0x1000E000)
#define D_STAT ((volatile int *)0x1000E010)
#define D_PCR ((volatile int *)0x1000E020)
#define D_SQWC ((volatile int *)0x1000E030)
#define D_RBSR ((volatile int *)0x1000E040)
#define D_RBOR ((volatile int *)0x1000E050)
#define D_STADR ((volatile int *)0x1000E060)

#define INTC_STAT ((volatile int *)0x1000F000)

#define D_ENABLER ((volatile int *)0x1000F520)
#define D_ENABLEW ((volatile int *)0x1000F590)

#define GS_PMODE ((volatile long *)0x12000000)
#define GS_SMODE2 ((volatile long *)0x12000020)
#define GS_DISPFB1 ((volatile long *)0x12000070)
#define GS_DISPLAY1 ((volatile long *)0x12000080)
#define GS_DISPFB2 ((volatile long *)0x12000090)
#define GS_DISPLAY2 ((volatile long *)0x120000A0)
#define GS_EXTDATA ((volatile long *)0x120000C0)
#define GS_BGCOLOR ((volatile long *)0x120000E0)
#define GS_CSR ((volatile unsigned long *)0x12001000)
#define GS_BUSDIR ((volatile unsigned long *)0x12001040)
#endif
