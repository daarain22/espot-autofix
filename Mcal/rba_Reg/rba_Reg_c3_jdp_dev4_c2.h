/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

 #ifndef RBA_C3_JDP_DEV4_C2_H
 #define RBA_C3_JDP_DEV4_C2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_C3_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module C3 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 SYS_SCR;                                         //[0xA3F80000] : Status and Control Register
    volatile uint32 SYS_STR;                                         //[0xA3F80004] : Channel Status Register
    volatile uint32 RESERVED0[250];                                  //[0xA3F80008...0xA3F803EF] : reserved space
    volatile uint32 SYS_VER;                                         //[0xA3F803F0] : Hardware Version and Revision Register
    volatile uint32 RESERVED1[2];                                    //[0xA3F803F4...0xA3F803FB] : reserved space
    volatile uint32 SYS_HWID;                                        //[0xA3F803FC] : Hardware ID Register
    volatile uint32 RESERVED2[209];                                  //[0xA3F80400...0xA3F80743] : reserved space
    volatile uint32 HIF_NBAR;                                        //[0xA3F80744] : Byte Bucket Base Address Register
    volatile uint32 HIF_NCR;                                         //[0xA3F80748] : Byte Bucket Control Register
    volatile uint32 RESERVED3[557];                                  //[0xA3F8074C...0xA3F80FFF] : reserved space
    volatile uint32 ID0_SCR;                                         //[0xA3F81000] : Instruction Dispatcher 0 Status and Control Register
    volatile uint32 RESERVED4[3];                                    //[0xA3F81004...0xA3F8100F] : reserved space
    volatile uint32 ID0_IP;                                          //[0xA3F81010] : Instruction Dispatcher #0 Registers Instruction Pointer
    volatile uint32 RESERVED5[3];                                    //[0xA3F81014...0xA3F8101F] : reserved space
    volatile uint32 ID0_IR[4];                                       //[0xA3F81020...0xA3F8102C] : Instruction Dispatcher #0 Registers Instruction Word 0 Register
    volatile uint32 RESERVED6[1018];                                 //[0xA3F81030...0xA3F82017] : reserved space
    volatile uint32 TRNG_CSCR;                                       //[0xA3F82018] : Core Status & Control Register
    volatile uint32 TRNG_VAL;                                        //[0xA3F8201C] : 32-bit Random Value
    volatile uint32 RESERVED7[120];                                  //[0xA3F82020...0xA3F821FF] : reserved space
    volatile uint32 TRNG_SCR;                                        //[0xA3F82200] : Channel Status and Control Register
    volatile uint32 RESERVED8[4];                                    //[0xA3F82204...0xA3F82213] : reserved space
    volatile uint32 TRNG_DSTR;                                       //[0xA3F82214] : Destination Address Register
    volatile uint32 TRNG_CNTR;                                       //[0xA3F82218] : Count Register
    volatile uint32 RESERVED9[120];                                  //[0xA3F8221C...0xA3F823FB] : reserved space
    volatile uint32 TRNG_IR;                                         //[0xA3F823FC] : Channel ID
    volatile uint32 MPAES_USEQ_MEMORY[1];                            //[0xA3F82400] : USEQ Memory page Register
    volatile uint32 RESERVED10[63];                                  //[0xA3F82404...0xA3F824FF] : reserved space
    volatile uint32 MPAES_USEQ_MSIZE;                                //[0xA3F82500] : Memory Size Register
    volatile uint32 MPAES_USEQ_MACR;                                 //[0xA3F82504] : Memory Access Control Register
    volatile uint32 MPAES_USEQ_MPBAR;                                //[0xA3F82508] : Memory Page Base Address Register
    volatile uint32 MPAES_USEQ_MAAR;                                 //[0xA3F8250C] : Memory Access Address Register
    volatile uint32 MPAES_USEQ_MADR;                                 //[0xA3F82510] : Memory Access Data Register
    volatile uint32 MPAES_USEQ_MLO;                                  //[0xA3F82514] : Memory Low Word Register
    volatile uint32 MPAES_USEQ_MHI;                                  //[0xA3F82518] : Memory Hi Word Register
    volatile uint32 MPAES_USEQ_SCR;                                  //[0xA3F8251C] : USEQ Status and Control Register
    volatile uint32 MPAES_USEQ_VEC;                                  //[0xA3F82520] : USEQ Vector Table and Number
    volatile uint32 MPAES_USEQ_PC;                                   //[0xA3F82524] : USEQ Program Counter (PC) Register
    volatile uint32 RESERVED11[23];                                  //[0xA3F82528...0xA3F82583] : reserved space
    volatile uint32 MPAES_AESW_STATUS;                               //[0xA3F82584] : AESW Status Register
    volatile uint32 RESERVED12[10];                                  //[0xA3F82588...0xA3F825AF] : reserved space
    volatile uint32 MPAES_MBW_DOUTLL;                                //[0xA3F825B0] : MBW Data Register
    volatile uint32 MPAES_MBW_DOUTLH;                                //[0xA3F825B4] : MBW Data Register
    volatile uint32 MPAES_MBW_DOUTHL;                                //[0xA3F825B8] : MBW Data Register
    volatile uint32 MPAES_MBW_DOUTHH;                                //[0xA3F825BC] : MBW Data Register
    volatile uint32 MPAES_RF_OUTLL;                                  //[0xA3F825C0] : OUTPUT Data Register
    volatile uint32 MPAES_RF_OUTLH;                                  //[0xA3F825C4] : OUTPUT Data Register
    volatile uint32 MPAES_RF_OUTHL;                                  //[0xA3F825C8] : OUTPUT Data Register
    volatile uint32 MPAES_RF_OUTHH;                                  //[0xA3F825CC] : OUTPUT Data Register - R(127:96)
    volatile uint32 MPAES_RF_INLL;                                   //[0xA3F825D0] : INPUT Data Register
    volatile uint32 MPAES_RF_INLH;                                   //[0xA3F825D4] : INPUT Data Register
    volatile uint32 MPAES_RF_INHL;                                   //[0xA3F825D8] : INPUT Data Register
    volatile uint32 MPAES_RF_INHH;                                   //[0xA3F825DC] : INPUT Data Register
    volatile uint32 MPAES_RF_SEL;                                    //[0xA3F825E0] : RF Register Selection
    volatile uint32 MPAES_RF_CNT;                                    //[0xA3F825E4] : RF Count Register
    volatile uint32 MPAES_RF_PRM;                                    //[0xA3F825E8] : RF Parameter register
    volatile uint32 RESERVED13[1];                                   //[0xA3F825EC...0xA3F825EF] : reserved space
    volatile uint32 MPAES_RF_RLL;                                    //[0xA3F825F0] : RF Data Register
    volatile uint32 MPAES_RF_RLH;                                    //[0xA3F825F4] : RF Data Register
    volatile uint32 MPAES_RF_RHL;                                    //[0xA3F825F8] : RF Data Register
    volatile uint32 MPAES_RF_RHH;                                    //[0xA3F825FC] : RF Data Register
    volatile uint32 MPAES_SCR;                                       //[0xA3F82600] : Status and Control Register
    volatile uint32 RESERVED14[3];                                   //[0xA3F82604...0xA3F8260F] : reserved space
    volatile uint32 MPAES_SRCR;                                      //[0xA3F82610] : Source Address Register
    volatile uint32 MPAES_DSTR;                                      //[0xA3F82614] : Destination Address Register
    volatile uint32 MPAES_CNTR;                                      //[0xA3F82618] : Count Register
    volatile uint32 RESERVED15[120];                                 //[0xA3F8261C...0xA3F827FB] : reserved space
    volatile uint32 MPAES_IR;                                        //[0xA3F827FC] : Channel ID
} rba_Reg_C3_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_C3_tst C3                RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 0                      |              Bit 31
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* RBA_REG_C3_SYS_SCR_C0SL (RW) */
#define RBA_REG_C3_SYS_SCR_C0SL_POS                                        RBA_REG_C3_UL(0)
#define RBA_REG_C3_SYS_SCR_C0SL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_C0SH (RW) */
#define RBA_REG_C3_SYS_SCR_C0SH_POS                                        RBA_REG_C3_UL(1)
#define RBA_REG_C3_SYS_SCR_C0SH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_C1SL (RW) */
#define RBA_REG_C3_SYS_SCR_C1SL_POS                                        RBA_REG_C3_UL(2)
#define RBA_REG_C3_SYS_SCR_C1SL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_C1SH (RW) */
#define RBA_REG_C3_SYS_SCR_C1SH_POS                                        RBA_REG_C3_UL(3)
#define RBA_REG_C3_SYS_SCR_C1SH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_C0S (RO) */
#define RBA_REG_C3_SYS_SCR_C0S_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_SYS_SCR_C0S_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_SYS_SCR_C1S (RO) */
#define RBA_REG_C3_SYS_SCR_C1S_POS                                         RBA_REG_C3_UL(2)
#define RBA_REG_C3_SYS_SCR_C1S_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_SYS_SCR_ARST (RW) */
#define RBA_REG_C3_SYS_SCR_ARST_POS                                        RBA_REG_C3_UL(16)
#define RBA_REG_C3_SYS_SCR_ARST_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_CISR (RW) */
#define RBA_REG_C3_SYS_SCR_CISR_POS                                        RBA_REG_C3_UL(18)
#define RBA_REG_C3_SYS_SCR_CISR_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_ISA (RW) */
#define RBA_REG_C3_SYS_SCR_ISA_POS                                         RBA_REG_C3_UL(19)
#define RBA_REG_C3_SYS_SCR_ISA_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_ISD0 (RW) */
#define RBA_REG_C3_SYS_SCR_ISD0_POS                                        RBA_REG_C3_UL(20)
#define RBA_REG_C3_SYS_SCR_ISD0_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_IDS0L (RW) */
#define RBA_REG_C3_SYS_SCR_IDS0L_POS                                       RBA_REG_C3_UL(24)
#define RBA_REG_C3_SYS_SCR_IDS0L_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_IDS0H (RW) */
#define RBA_REG_C3_SYS_SCR_IDS0H_POS                                       RBA_REG_C3_UL(25)
#define RBA_REG_C3_SYS_SCR_IDS0H_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_STR_C0SL (RO) */
#define RBA_REG_C3_SYS_STR_C0SL_POS                                        RBA_REG_C3_UL(0)
#define RBA_REG_C3_SYS_STR_C0SL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_STR_C0SH (RO) */
#define RBA_REG_C3_SYS_STR_C0SH_POS                                        RBA_REG_C3_UL(1)
#define RBA_REG_C3_SYS_STR_C0SH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_STR_C1SL (RO) */
#define RBA_REG_C3_SYS_STR_C1SL_POS                                        RBA_REG_C3_UL(2)
#define RBA_REG_C3_SYS_STR_C1SL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_STR_C1SH (RO) */
#define RBA_REG_C3_SYS_STR_C1SH_POS                                        RBA_REG_C3_UL(3)
#define RBA_REG_C3_SYS_STR_C1SH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_SYS_SCR_IDS0 (RO) */
#define RBA_REG_C3_SYS_SCR_IDS0_POS                                        RBA_REG_C3_UL(24)
#define RBA_REG_C3_SYS_SCR_IDS0_LEN                                        RBA_REG_C3_UL(2)

/* RBA_REG_C3_SYS_STR_C0S (RO) */
#define RBA_REG_C3_SYS_STR_C0S_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_SYS_STR_C0S_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_SYS_STR_C1S (RO) */
#define RBA_REG_C3_SYS_STR_C1S_POS                                         RBA_REG_C3_UL(2)
#define RBA_REG_C3_SYS_STR_C1S_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_SYS_VER_HW_SRV (RO) */
#define RBA_REG_C3_SYS_VER_HW_SRV_POS                                      RBA_REG_C3_UL(0)
#define RBA_REG_C3_SYS_VER_HW_SRV_LEN                                      RBA_REG_C3_UL(16)

/* RBA_REG_C3_SYS_VER_HW_REV (RO) */
#define RBA_REG_C3_SYS_VER_HW_REV_POS                                      RBA_REG_C3_UL(16)
#define RBA_REG_C3_SYS_VER_HW_REV_LEN                                      RBA_REG_C3_UL(8)

/* RBA_REG_C3_SYS_VER_HW_VER (RO) */
#define RBA_REG_C3_SYS_VER_HW_VER_POS                                      RBA_REG_C3_UL(24)
#define RBA_REG_C3_SYS_VER_HW_VER_LEN                                      RBA_REG_C3_UL(8)

/* RBA_REG_C3_SYS_HWID_HWID (RO) */
#define RBA_REG_C3_SYS_HWID_HWID_POS                                       RBA_REG_C3_UL(0)
#define RBA_REG_C3_SYS_HWID_HWID_LEN                                       RBA_REG_C3_UL(32)

/* RBA_REG_C3_HIF_NBAR_BB_BAR (RO) */
#define RBA_REG_C3_HIF_NBAR_BB_BAR_POS                                     RBA_REG_C3_UL(16)
#define RBA_REG_C3_HIF_NBAR_BB_BAR_LEN                                     RBA_REG_C3_UL(16)

/* RBA_REG_C3_HIF_NCR_ENM (RW) */
#define RBA_REG_C3_HIF_NCR_ENM_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_HIF_NCR_ENM_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_C0SL (RW) */
#define RBA_REG_C3_ID0_SCR_C0SL_POS                                        RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_SCR_C0SL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_C0SH (RW) */
#define RBA_REG_C3_ID0_SCR_C0SH_POS                                        RBA_REG_C3_UL(1)
#define RBA_REG_C3_ID0_SCR_C0SH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_C1SL (RW) */
#define RBA_REG_C3_ID0_SCR_C1SL_POS                                        RBA_REG_C3_UL(2)
#define RBA_REG_C3_ID0_SCR_C1SL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_C1SH (RW) */
#define RBA_REG_C3_ID0_SCR_C1SH_POS                                        RBA_REG_C3_UL(3)
#define RBA_REG_C3_ID0_SCR_C1SH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_C0S (RO) */
#define RBA_REG_C3_ID0_SCR_C0S_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_SCR_C0S_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_ID0_SCR_C1S (RO) */
#define RBA_REG_C3_ID0_SCR_C1S_POS                                         RBA_REG_C3_UL(2)
#define RBA_REG_C3_ID0_SCR_C1S_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_ID0_SCR_RST (RW) */
#define RBA_REG_C3_ID0_SCR_RST_POS                                         RBA_REG_C3_UL(16)
#define RBA_REG_C3_ID0_SCR_RST_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_IGR (RW) */
#define RBA_REG_C3_ID0_SCR_IGR_POS                                         RBA_REG_C3_UL(17)
#define RBA_REG_C3_ID0_SCR_IGR_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_SSE (RW) */
#define RBA_REG_C3_ID0_SCR_SSE_POS                                         RBA_REG_C3_UL(19)
#define RBA_REG_C3_ID0_SCR_SSE_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_SSC (RW) */
#define RBA_REG_C3_ID0_SCR_SSC_POS                                         RBA_REG_C3_UL(20)
#define RBA_REG_C3_ID0_SCR_SSC_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_IER (RW) */
#define RBA_REG_C3_ID0_SCR_IER_POS                                         RBA_REG_C3_UL(21)
#define RBA_REG_C3_ID0_SCR_IER_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_IES (RW) */
#define RBA_REG_C3_ID0_SCR_IES_POS                                         RBA_REG_C3_UL(22)
#define RBA_REG_C3_ID0_SCR_IES_LEN                                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_IS (RW) */
#define RBA_REG_C3_ID0_SCR_IS_POS                                          RBA_REG_C3_UL(23)
#define RBA_REG_C3_ID0_SCR_IS_LEN                                          RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_CDNX (RO) */
#define RBA_REG_C3_ID0_SCR_CDNX_POS                                        RBA_REG_C3_UL(24)
#define RBA_REG_C3_ID0_SCR_CDNX_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_CBSY (RO) */
#define RBA_REG_C3_ID0_SCR_CBSY_POS                                        RBA_REG_C3_UL(25)
#define RBA_REG_C3_ID0_SCR_CBSY_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_CERR (RO) */
#define RBA_REG_C3_ID0_SCR_CERR_POS                                        RBA_REG_C3_UL(26)
#define RBA_REG_C3_ID0_SCR_CERR_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_BERR (RO) */
#define RBA_REG_C3_ID0_SCR_BERR_POS                                        RBA_REG_C3_UL(29)
#define RBA_REG_C3_ID0_SCR_BERR_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_IDSL (RW) */
#define RBA_REG_C3_ID0_SCR_IDSL_POS                                        RBA_REG_C3_UL(30)
#define RBA_REG_C3_ID0_SCR_IDSL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_SCR_IDSH (RW) */
#define RBA_REG_C3_ID0_SCR_IDSH_POS                                        RBA_REG_C3_UL(31)
#define RBA_REG_C3_ID0_SCR_IDSH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_ID0_IP_ADDR (RW) */
#define RBA_REG_C3_ID0_IP_ADDR_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_IP_ADDR_LEN                                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_ID0_SCR_IDS (RO) */
#define RBA_REG_C3_ID0_SCR_IDS_POS                                         RBA_REG_C3_UL(30)
#define RBA_REG_C3_ID0_SCR_IDS_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_ID0_IP_IP (RW) */
#define RBA_REG_C3_ID0_IP_IP_POS                                           RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_IP_IP_LEN                                           RBA_REG_C3_UL(32)

/* RBA_REG_C3_ID0_IR0_IR0 (RO) */
#define RBA_REG_C3_ID0_IR0_IR0_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_IR0_IR0_LEN                                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_ID0_IR1_IR1 (RO) */
#define RBA_REG_C3_ID0_IR1_IR1_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_IR1_IR1_LEN                                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_ID0_IR2_IR2 (RO) */
#define RBA_REG_C3_ID0_IR2_IR2_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_IR2_IR2_LEN                                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_ID0_IR3_IR3 (RO) */
#define RBA_REG_C3_ID0_IR3_IR3_POS                                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_ID0_IR3_IR3_LEN                                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_TRNG_CSCR_OEC0 (RO) */
#define RBA_REG_C3_TRNG_CSCR_OEC0_POS                                      RBA_REG_C3_UL(0)
#define RBA_REG_C3_TRNG_CSCR_OEC0_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_OEC1 (RO) */
#define RBA_REG_C3_TRNG_CSCR_OEC1_POS                                      RBA_REG_C3_UL(1)
#define RBA_REG_C3_TRNG_CSCR_OEC1_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_OEC2 (RO) */
#define RBA_REG_C3_TRNG_CSCR_OEC2_POS                                      RBA_REG_C3_UL(2)
#define RBA_REG_C3_TRNG_CSCR_OEC2_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_OEC3 (RO) */
#define RBA_REG_C3_TRNG_CSCR_OEC3_POS                                      RBA_REG_C3_UL(3)
#define RBA_REG_C3_TRNG_CSCR_OEC3_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_VAL_READY (RO) */
#define RBA_REG_C3_TRNG_CSCR_VAL_READY_POS                                 RBA_REG_C3_UL(4)
#define RBA_REG_C3_TRNG_CSCR_VAL_READY_LEN                                 RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_FIFO_FULL (RO) */
#define RBA_REG_C3_TRNG_CSCR_FIFO_FULL_POS                                 RBA_REG_C3_UL(5)
#define RBA_REG_C3_TRNG_CSCR_FIFO_FULL_LEN                                 RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_EQ_ERROR (RW) */
#define RBA_REG_C3_TRNG_CSCR_EQ_ERROR_POS                                  RBA_REG_C3_UL(7)
#define RBA_REG_C3_TRNG_CSCR_EQ_ERROR_LEN                                  RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_CLKDIV (RW) */
#define RBA_REG_C3_TRNG_CSCR_CLKDIV_POS                                    RBA_REG_C3_UL(8)
#define RBA_REG_C3_TRNG_CSCR_CLKDIV_LEN                                    RBA_REG_C3_UL(5)

/* RBA_REG_C3_TRNG_CSCR_CLKDIV0 (RW) */
#define RBA_REG_C3_TRNG_CSCR_CLKDIV0_POS                                   RBA_REG_C3_UL(8)
#define RBA_REG_C3_TRNG_CSCR_CLKDIV0_LEN                                   RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_CLKDIV1 (RW) */
#define RBA_REG_C3_TRNG_CSCR_CLKDIV1_POS                                   RBA_REG_C3_UL(9)
#define RBA_REG_C3_TRNG_CSCR_CLKDIV1_LEN                                   RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_CLKDIV2 (RW) */
#define RBA_REG_C3_TRNG_CSCR_CLKDIV2_POS                                   RBA_REG_C3_UL(10)
#define RBA_REG_C3_TRNG_CSCR_CLKDIV2_LEN                                   RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_CLKDIV3 (RW) */
#define RBA_REG_C3_TRNG_CSCR_CLKDIV3_POS                                   RBA_REG_C3_UL(11)
#define RBA_REG_C3_TRNG_CSCR_CLKDIV3_LEN                                   RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_CLKDIV4 (RW) */
#define RBA_REG_C3_TRNG_CSCR_CLKDIV4_POS                                   RBA_REG_C3_UL(12)
#define RBA_REG_C3_TRNG_CSCR_CLKDIV4_LEN                                   RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_EN_DIS (RW) */
#define RBA_REG_C3_TRNG_CSCR_EN_DIS_POS                                    RBA_REG_C3_UL(17)
#define RBA_REG_C3_TRNG_CSCR_EN_DIS_LEN                                    RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_CSCR_IF_MODE (RW) */
#define RBA_REG_C3_TRNG_CSCR_IF_MODE_POS                                   RBA_REG_C3_UL(31)
#define RBA_REG_C3_TRNG_CSCR_IF_MODE_LEN                                   RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_VAL_TRNG_VAL (RO) */
#define RBA_REG_C3_TRNG_VAL_TRNG_VAL_POS                                   RBA_REG_C3_UL(0)
#define RBA_REG_C3_TRNG_VAL_TRNG_VAL_LEN                                   RBA_REG_C3_UL(32)

/* RBA_REG_C3_TRNG_SCR_OEC0 (RO) */
#define RBA_REG_C3_TRNG_SCR_OEC0_POS                                       RBA_REG_C3_UL(0)
#define RBA_REG_C3_TRNG_SCR_OEC0_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_OEC1 (RO) */
#define RBA_REG_C3_TRNG_SCR_OEC1_POS                                       RBA_REG_C3_UL(1)
#define RBA_REG_C3_TRNG_SCR_OEC1_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_OEC2 (RO) */
#define RBA_REG_C3_TRNG_SCR_OEC2_POS                                       RBA_REG_C3_UL(2)
#define RBA_REG_C3_TRNG_SCR_OEC2_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_OEC3 (RO) */
#define RBA_REG_C3_TRNG_SCR_OEC3_POS                                       RBA_REG_C3_UL(3)
#define RBA_REG_C3_TRNG_SCR_OEC3_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_RST (RW) */
#define RBA_REG_C3_TRNG_SCR_RST_POS                                        RBA_REG_C3_UL(16)
#define RBA_REG_C3_TRNG_SCR_RST_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_EN_DIS (RW) */
#define RBA_REG_C3_TRNG_SCR_EN_DIS_POS                                     RBA_REG_C3_UL(17)
#define RBA_REG_C3_TRNG_SCR_EN_DIS_LEN                                     RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_BEND (RO) */
#define RBA_REG_C3_TRNG_SCR_BEND_POS                                       RBA_REG_C3_UL(18)
#define RBA_REG_C3_TRNG_SCR_BEND_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_OERR (RO) */
#define RBA_REG_C3_TRNG_SCR_OERR_POS                                       RBA_REG_C3_UL(24)
#define RBA_REG_C3_TRNG_SCR_OERR_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_AERR (RO) */
#define RBA_REG_C3_TRNG_SCR_AERR_POS                                       RBA_REG_C3_UL(25)
#define RBA_REG_C3_TRNG_SCR_AERR_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_IERR (RO) */
#define RBA_REG_C3_TRNG_SCR_IERR_POS                                       RBA_REG_C3_UL(26)
#define RBA_REG_C3_TRNG_SCR_IERR_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_DERR (RO) */
#define RBA_REG_C3_TRNG_SCR_DERR_POS                                       RBA_REG_C3_UL(28)
#define RBA_REG_C3_TRNG_SCR_DERR_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_BERR (RO) */
#define RBA_REG_C3_TRNG_SCR_BERR_POS                                       RBA_REG_C3_UL(29)
#define RBA_REG_C3_TRNG_SCR_BERR_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_CSL (RW) */
#define RBA_REG_C3_TRNG_SCR_CSL_POS                                        RBA_REG_C3_UL(30)
#define RBA_REG_C3_TRNG_SCR_CSL_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_CSH (RW) */
#define RBA_REG_C3_TRNG_SCR_CSH_POS                                        RBA_REG_C3_UL(31)
#define RBA_REG_C3_TRNG_SCR_CSH_LEN                                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_TRNG_SCR_CS (RO) */
#define RBA_REG_C3_TRNG_SCR_CS_POS                                         RBA_REG_C3_UL(30)
#define RBA_REG_C3_TRNG_SCR_CS_LEN                                         RBA_REG_C3_UL(2)

/* RBA_REG_C3_TRNG_DSTR_TRNG_DST2 (ROZ) */
#define RBA_REG_C3_TRNG_DSTR_TRNG_DST2_POS                                 RBA_REG_C3_UL(0)
#define RBA_REG_C3_TRNG_DSTR_TRNG_DST2_LEN                                 RBA_REG_C3_UL(2)

/* RBA_REG_C3_TRNG_DSTR_TRNG_DST1 (RW) */
#define RBA_REG_C3_TRNG_DSTR_TRNG_DST1_POS                                 RBA_REG_C3_UL(2)
#define RBA_REG_C3_TRNG_DSTR_TRNG_DST1_LEN                                 RBA_REG_C3_UL(30)

/* RBA_REG_C3_TRNG_CNTR_TRNG_CNT2 (ROZ) */
#define RBA_REG_C3_TRNG_CNTR_TRNG_CNT2_POS                                 RBA_REG_C3_UL(0)
#define RBA_REG_C3_TRNG_CNTR_TRNG_CNT2_LEN                                 RBA_REG_C3_UL(2)

/* RBA_REG_C3_TRNG_CNTR_TRNG_CNT (RW) */
#define RBA_REG_C3_TRNG_CNTR_TRNG_CNT_POS                                  RBA_REG_C3_UL(2)
#define RBA_REG_C3_TRNG_CNTR_TRNG_CNT_LEN                                  RBA_REG_C3_UL(14)

/* RBA_REG_C3_TRNG_IR_TRNG_IR (RO) */
#define RBA_REG_C3_TRNG_IR_TRNG_IR_POS                                     RBA_REG_C3_UL(0)
#define RBA_REG_C3_TRNG_IR_TRNG_IR_LEN                                     RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_USEQ_MEMORYx_MPAES_USEQ_MEMORY (RW) */
#define RBA_REG_C3_MPAES_USEQ_MEMORYx_MPAES_USEQ_MEMORY_POS                RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_USEQ_MEMORYx_MPAES_USEQ_MEMORY_LEN                RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_USEQ_MSIZE_MSIZE (RO) */
#define RBA_REG_C3_MPAES_USEQ_MSIZE_MSIZE_POS                              RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_USEQ_MSIZE_MSIZE_LEN                              RBA_REG_C3_UL(16)

/* RBA_REG_C3_MPAES_USEQ_MACR_DAIW (RW) */
#define RBA_REG_C3_MPAES_USEQ_MACR_DAIW_POS                                RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_USEQ_MACR_DAIW_LEN                                RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_MACR_DAIR (RW) */
#define RBA_REG_C3_MPAES_USEQ_MACR_DAIR_POS                                RBA_REG_C3_UL(1)
#define RBA_REG_C3_MPAES_USEQ_MACR_DAIR_LEN                                RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_MPBAR_MPBAR (RW) */
#define RBA_REG_C3_MPAES_USEQ_MPBAR_MPBAR_POS                              RBA_REG_C3_UL(8)
#define RBA_REG_C3_MPAES_USEQ_MPBAR_MPBAR_LEN                              RBA_REG_C3_UL(11)

/* RBA_REG_C3_MPAES_USEQ_SCR_ECSTATE (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_ECSTATE_POS                              RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_USEQ_SCR_ECSTATE_LEN                              RBA_REG_C3_UL(3)

/* RBA_REG_C3_MPAES_USEQ_SCR_OUT_BUF_VALID (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_OUT_BUF_VALID_POS                        RBA_REG_C3_UL(3)
#define RBA_REG_C3_MPAES_USEQ_SCR_OUT_BUF_VALID_LEN                        RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_IN_BUF_VALID (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_IN_BUF_VALID_POS                         RBA_REG_C3_UL(4)
#define RBA_REG_C3_MPAES_USEQ_SCR_IN_BUF_VALID_LEN                         RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_IBBSIZE (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_IBBSIZE_POS                              RBA_REG_C3_UL(8)
#define RBA_REG_C3_MPAES_USEQ_SCR_IBBSIZE_LEN                              RBA_REG_C3_UL(2)

/* RBA_REG_C3_MPAES_USEQ_SCR_RAMWE (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_RAMWE_POS                                RBA_REG_C3_UL(10)
#define RBA_REG_C3_MPAES_USEQ_SCR_RAMWE_LEN                                RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_RAMEN (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_RAMEN_POS                                RBA_REG_C3_UL(11)
#define RBA_REG_C3_MPAES_USEQ_SCR_RAMEN_LEN                                RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_OPSEL (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_OPSEL_POS                                RBA_REG_C3_UL(12)
#define RBA_REG_C3_MPAES_USEQ_SCR_OPSEL_LEN                                RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_RAMSEL (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_RAMSEL_POS                               RBA_REG_C3_UL(13)
#define RBA_REG_C3_MPAES_USEQ_SCR_RAMSEL_LEN                               RBA_REG_C3_UL(2)

/* RBA_REG_C3_MPAES_USEQ_SCR_RESET (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_RESET_POS                                RBA_REG_C3_UL(16)
#define RBA_REG_C3_MPAES_USEQ_SCR_RESET_LEN                                RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_STOP (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_STOP_POS                                 RBA_REG_C3_UL(17)
#define RBA_REG_C3_MPAES_USEQ_SCR_STOP_LEN                                 RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_BKP (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_BKP_POS                                  RBA_REG_C3_UL(18)
#define RBA_REG_C3_MPAES_USEQ_SCR_BKP_LEN                                  RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_CTX (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_CTX_POS                                  RBA_REG_C3_UL(24)
#define RBA_REG_C3_MPAES_USEQ_SCR_CTX_LEN                                  RBA_REG_C3_UL(6)

/* RBA_REG_C3_MPAES_USEQ_SCR_CLEAN_CTX (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_CLEAN_CTX_POS                            RBA_REG_C3_UL(30)
#define RBA_REG_C3_MPAES_USEQ_SCR_CLEAN_CTX_LEN                            RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_SCR_IF_MODE (RW) */
#define RBA_REG_C3_MPAES_USEQ_SCR_IF_MODE_POS                              RBA_REG_C3_UL(31)
#define RBA_REG_C3_MPAES_USEQ_SCR_IF_MODE_LEN                              RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_USEQ_VEC_VNBRR (RW) */
#define RBA_REG_C3_MPAES_USEQ_VEC_VNBRR_POS                                RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_USEQ_VEC_VNBRR_LEN                                RBA_REG_C3_UL(6)

/* RBA_REG_C3_MPAES_USEQ_VEC_VTBLR (RW) */
#define RBA_REG_C3_MPAES_USEQ_VEC_VTBLR_POS                                RBA_REG_C3_UL(8)
#define RBA_REG_C3_MPAES_USEQ_VEC_VTBLR_LEN                                RBA_REG_C3_UL(6)

/* RBA_REG_C3_MPAES_USEQ_PC_PC (RO) */
#define RBA_REG_C3_MPAES_USEQ_PC_PC_POS                                    RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_USEQ_PC_PC_LEN                                    RBA_REG_C3_UL(16)

/* RBA_REG_C3_MPAES_AESW_STATUS_KSZ (RO) */
#define RBA_REG_C3_MPAES_AESW_STATUS_KSZ_POS                               RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_AESW_STATUS_KSZ_LEN                               RBA_REG_C3_UL(2)

/* RBA_REG_C3_MPAES_AESW_STATUS_KIDX (RW) */
#define RBA_REG_C3_MPAES_AESW_STATUS_KIDX_POS                              RBA_REG_C3_UL(8)
#define RBA_REG_C3_MPAES_AESW_STATUS_KIDX_LEN                              RBA_REG_C3_UL(4)

/* RBA_REG_C3_MPAES_RF_OUTLL_MPAES_RF_OUTLL (RO) */
#define RBA_REG_C3_MPAES_RF_OUTLL_MPAES_RF_OUTLL_POS                       RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_OUTLL_MPAES_RF_OUTLL_LEN                       RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_OUTLH_MPAES_RF_OUTLH (RO) */
#define RBA_REG_C3_MPAES_RF_OUTLH_MPAES_RF_OUTLH_POS                       RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_OUTLH_MPAES_RF_OUTLH_LEN                       RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_OUTHL_MPAES_RF_OUTHL (RO) */
#define RBA_REG_C3_MPAES_RF_OUTHL_MPAES_RF_OUTHL_POS                       RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_OUTHL_MPAES_RF_OUTHL_LEN                       RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_OUTHH_MPAES_RF_OUTHH (RO) */
#define RBA_REG_C3_MPAES_RF_OUTHH_MPAES_RF_OUTHH_POS                       RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_OUTHH_MPAES_RF_OUTHH_LEN                       RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_INLL_MPAES_RF_INLL (RW) */
#define RBA_REG_C3_MPAES_RF_INLL_MPAES_RF_INLL_POS                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_INLL_MPAES_RF_INLL_LEN                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_INLH_MPAES_RF_INLH (RW) */
#define RBA_REG_C3_MPAES_RF_INLH_MPAES_RF_INLH_POS                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_INLH_MPAES_RF_INLH_LEN                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_INHL_MPAES_RF_INHL (RW) */
#define RBA_REG_C3_MPAES_RF_INHL_MPAES_RF_INHL_POS                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_INHL_MPAES_RF_INHL_LEN                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_INHH_MPAES_RF_INHH (RW) */
#define RBA_REG_C3_MPAES_RF_INHH_MPAES_RF_INHH_POS                         RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_INHH_MPAES_RF_INHH_LEN                         RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_RF_CNT_CNT (RW) */
#define RBA_REG_C3_MPAES_RF_CNT_CNT_POS                                    RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_CNT_CNT_LEN                                    RBA_REG_C3_UL(16)

/* RBA_REG_C3_MPAES_RF_PRM_PRM (RO) */
#define RBA_REG_C3_MPAES_RF_PRM_PRM_POS                                    RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_RF_PRM_PRM_LEN                                    RBA_REG_C3_UL(32)

/* RBA_REG_C3_MPAES_SCR_RST (RO) */
#define RBA_REG_C3_MPAES_SCR_RST_POS                                       RBA_REG_C3_UL(16)
#define RBA_REG_C3_MPAES_SCR_RST_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_BEND (RO) */
#define RBA_REG_C3_MPAES_SCR_BEND_POS                                      RBA_REG_C3_UL(18)
#define RBA_REG_C3_MPAES_SCR_BEND_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_AERR (RO) */
#define RBA_REG_C3_MPAES_SCR_AERR_POS                                      RBA_REG_C3_UL(25)
#define RBA_REG_C3_MPAES_SCR_AERR_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_IERR (RO) */
#define RBA_REG_C3_MPAES_SCR_IERR_POS                                      RBA_REG_C3_UL(26)
#define RBA_REG_C3_MPAES_SCR_IERR_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_DERR (RO) */
#define RBA_REG_C3_MPAES_SCR_DERR_POS                                      RBA_REG_C3_UL(28)
#define RBA_REG_C3_MPAES_SCR_DERR_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_BERR (RO) */
#define RBA_REG_C3_MPAES_SCR_BERR_POS                                      RBA_REG_C3_UL(29)
#define RBA_REG_C3_MPAES_SCR_BERR_LEN                                      RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_CSL (RO) */
#define RBA_REG_C3_MPAES_SCR_CSL_POS                                       RBA_REG_C3_UL(30)
#define RBA_REG_C3_MPAES_SCR_CSL_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_CSH (RO) */
#define RBA_REG_C3_MPAES_SCR_CSH_POS                                       RBA_REG_C3_UL(31)
#define RBA_REG_C3_MPAES_SCR_CSH_LEN                                       RBA_REG_C3_UL(1)

/* RBA_REG_C3_MPAES_SCR_CS (RO) */
#define RBA_REG_C3_MPAES_SCR_CS_POS                                        RBA_REG_C3_UL(30)
#define RBA_REG_C3_MPAES_SCR_CS_LEN                                        RBA_REG_C3_UL(2)

/* RBA_REG_C3_MPAES_SRCR_SRC2 (ROZ) */
#define RBA_REG_C3_MPAES_SRCR_SRC2_POS                                     RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_SRCR_SRC2_LEN                                     RBA_REG_C3_UL(2)

/* RBA_REG_C3_MPAES_SRCR_SRC1 (RW) */
#define RBA_REG_C3_MPAES_SRCR_SRC1_POS                                     RBA_REG_C3_UL(2)
#define RBA_REG_C3_MPAES_SRCR_SRC1_LEN                                     RBA_REG_C3_UL(30)

/* RBA_REG_C3_MPAES_DSTR_DST2 (ROZ) */
#define RBA_REG_C3_MPAES_DSTR_DST2_POS                                     RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_DSTR_DST2_LEN                                     RBA_REG_C3_UL(2)

/* RBA_REG_C3_MPAES_DSTR_DST1 (RW) */
#define RBA_REG_C3_MPAES_DSTR_DST1_POS                                     RBA_REG_C3_UL(2)
#define RBA_REG_C3_MPAES_DSTR_DST1_LEN                                     RBA_REG_C3_UL(30)

/* RBA_REG_C3_MPAES_IR_MPAES_IR (RO) */
#define RBA_REG_C3_MPAES_IR_MPAES_IR_POS                                   RBA_REG_C3_UL(0)
#define RBA_REG_C3_MPAES_IR_MPAES_IR_LEN                                   RBA_REG_C3_UL(32)

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
