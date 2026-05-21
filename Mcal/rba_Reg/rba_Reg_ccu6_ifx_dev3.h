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

#ifndef RBA_CCU6_IFX_DEV3_H
#define RBA_CCU6_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CCU6_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CCU6 on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0002B00] : Clock Control Register
    volatile uint32 MCFG;                                            //[0xF0002B04] : Module Configuration Register
    volatile uint32 ID;                                              //[0xF0002B08] : Module Identification Register
    volatile uint32 MOSEL;                                           //[0xF0002B0C...0xF0002B0F] : Module Output Select Register
    volatile uint32 PISEL0;                                          //[0xF0002B10] : Port Input Select Register 0
    volatile uint32 PISEL2;                                          //[0xF0002B14] : Port Input Select Register 2
    volatile uint32 RESERVED0[1];                                    //[0xF0002B18...0xF0002B1B] : reserved space
    volatile uint32 KSCSR;                                           //[0xF0002B1C] : Kernel State Control Sensitivity Register
    volatile uint32 T12;                                             //[0xF0002B20] : Timer T12 Counter Register
    volatile uint32 T12PR;                                           //[0xF0002B24] : Timer 12 Period Register
    volatile uint32 T12DTC;                                          //[0xF0002B28] : Dead-Time Control Register for Timer12
    volatile uint32 RESERVED1[1];                                    //[0xF0002B2C...0xF0002B2F] : reserved space
    volatile uint32 CC60R;                                           //[0xF0002B30] : Capture/Compare Register for Channel CC60
    volatile uint32 CC61R;                                           //[0xF0002B34] : Capture/Compare Register for Channel CC61
    volatile uint32 CC62R;                                           //[0xF0002B38] : Capture/Compare Register for Channel CC62
    volatile uint32 RESERVED2[1];                                    //[0xF0002B3C...0xF0002B3F] : reserved space
    volatile uint32 CC60SR;                                          //[0xF0002B40] : Capture/Compare Shadow Reg. for Channel CC60
    volatile uint32 CC61SR;                                          //[0xF0002B44] : Capture/Compare Shadow Reg. for Channel CC61
    volatile uint32 CC62SR;                                          //[0xF0002B48] : Capture/Compare Shadow Reg. for Channel CC62
    volatile uint32 RESERVED3[1];                                    //[0xF0002B4C...0xF0002B4F] : reserved space
    volatile uint32 T13;                                             //[0xF0002B50] : Timer T13 Counter Register
    volatile uint32 T13PR;                                           //[0xF0002B54] : Timer 13 Period Register
    volatile uint32 CC63R;                                           //[0xF0002B58] : Compare Register for T13
    volatile uint32 CC63SR;                                          //[0xF0002B5C] : Compare Shadow Register for T13
    volatile uint32 CMPSTAT;                                         //[0xF0002B60] : Compare State Register
    volatile uint32 CMPMODIF;                                        //[0xF0002B64] : Compare State Modification Register
    volatile uint32 T12MSEL;                                         //[0xF0002B68] : T12 Mode Select Register
    volatile uint32 RESERVED4[1];                                    //[0xF0002B6C...0xF0002B6F] : reserved space
    volatile uint32 TCTR0;                                           //[0xF0002B70] : Timer Control Register 0
    volatile uint32 TCTR2;                                           //[0xF0002B74] : Timer Control Register 2
    volatile uint32 TCTR4;                                           //[0xF0002B78] : Timer Control Register 4
    volatile uint32 RESERVED5[1];                                    //[0xF0002B7C...0xF0002B7F] : reserved space
    volatile uint32 MODCTR;                                          //[0xF0002B80] : Modulation Control Register
    volatile uint32 TRPCTR;                                          //[0xF0002B84] : Trap Control Register
    volatile uint32 PSLR;                                            //[0xF0002B88] : Passive State Level Register
    volatile uint32 MCMOUTS;                                         //[0xF0002B8C] : Multi-Channel Mode Output Shadow Register
    volatile uint32 MCMOUT;                                          //[0xF0002B90] : Multi-Channel Mode Output Register
    volatile uint32 MCMCTR;                                          //[0xF0002B94] : Multi-Channel Mode Control Register
    volatile uint32 IMON;                                            //[0xF0002B98] : Input Monitoring Register
    volatile uint32 LI;                                              //[0xF0002B9C] : Lost Indicator Register
    volatile uint32 IS;                                              //[0xF0002BA0] : Interrupt Status Register
    volatile uint32 ISS;                                             //[0xF0002BA4] : Interrupt Status Set Register
    volatile uint32 ISR;                                             //[0xF0002BA8] : Interrupt Status Reset Register
    volatile uint32 INP;                                             //[0xF0002BAC] : Interrupt Node Pointer Register
    volatile uint32 IEN;                                             //[0xF0002BB0] : Interrupt Enable Register
    volatile uint32 RESERVED6[13];                                   //[0xF0002BB4...0xF0002BE7] : reserved space
    volatile uint32 OCS;                                             //[0xF0002BE8] : OCDS Control and Status Register
    volatile uint32 KRSTCLR;                                         //[0xF0002BEC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0002BF0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0002BF4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF0002BF8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF0002BFC] : Access Enable Register 0
} rba_Reg_CCU6_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CCU6_tst CCU60           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_CCU6_tst CCU61           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_CCU6_tst CCU62           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_CCU6_tst CCU63           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_CCU6_tst CCU6[4]         RBA_REG_ATTR_MEM_ZBSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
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

/* RBA_REG_CCU6_CLC_DISR (rw) */
#define RBA_REG_CCU6_CLC_DISR_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CLC_DISR_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CLC_DISS (rh) */
#define RBA_REG_CCU6_CLC_DISS_POS                                          RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_CLC_DISS_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CLC_EDIS (rw) */
#define RBA_REG_CCU6_CLC_EDIS_POS                                          RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_CLC_EDIS_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCFG_T12 (rw) */
#define RBA_REG_CCU6_MCFG_T12_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_MCFG_T12_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCFG_T13 (rw) */
#define RBA_REG_CCU6_MCFG_T13_POS                                          RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_MCFG_T13_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCFG_MCM (rw) */
#define RBA_REG_CCU6_MCFG_MCM_POS                                          RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_MCFG_MCM_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCFG_WREN (rw) */
#define RBA_REG_CCU6_MCFG_WREN_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_MCFG_WREN_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ID_MODREV (r) */
#define RBA_REG_CCU6_ID_MODREV_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_ID_MODREV_LEN                                         RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU6_ID_MODNUMBER (r) */
#define RBA_REG_CCU6_ID_MODNUMBER_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_ID_MODNUMBER_LEN                                      RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU6_MOSEL_TRIG0SEL (rw) */
#define RBA_REG_CCU6_MOSEL_TRIG0SEL_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_MOSEL_TRIG0SEL_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_MOSEL_TRIG1SEL (rw) */
#define RBA_REG_CCU6_MOSEL_TRIG1SEL_POS                                    RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_MOSEL_TRIG1SEL_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_MOSEL_TRIG2SEL (rw) */
#define RBA_REG_CCU6_MOSEL_TRIG2SEL_POS                                    RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_MOSEL_TRIG2SEL_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_PISEL0_ISCC60 (rw) */
#define RBA_REG_CCU6_PISEL0_ISCC60_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_PISEL0_ISCC60_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL0_ISCC61 (rw) */
#define RBA_REG_CCU6_PISEL0_ISCC61_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_PISEL0_ISCC61_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL0_ISCC62 (rw) */
#define RBA_REG_CCU6_PISEL0_ISCC62_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_PISEL0_ISCC62_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL0_ISTRP (rw) */
#define RBA_REG_CCU6_PISEL0_ISTRP_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_PISEL0_ISTRP_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL0_ISPOS0 (rw) */
#define RBA_REG_CCU6_PISEL0_ISPOS0_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_PISEL0_ISPOS0_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL0_ISPOS1 (rw) */
#define RBA_REG_CCU6_PISEL0_ISPOS1_POS                                     RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_PISEL0_ISPOS1_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL0_ISPOS2 (rw) */
#define RBA_REG_CCU6_PISEL0_ISPOS2_POS                                     RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_PISEL0_ISPOS2_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL0_IST12HR (rw) */
#define RBA_REG_CCU6_PISEL0_IST12HR_POS                                    RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_PISEL0_IST12HR_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL2_IST13HR (rw) */
#define RBA_REG_CCU6_PISEL2_IST13HR_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_PISEL2_IST13HR_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL2_ISCNT12 (rw) */
#define RBA_REG_CCU6_PISEL2_ISCNT12_POS                                    RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_PISEL2_ISCNT12_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL2_ISCNT13 (rw) */
#define RBA_REG_CCU6_PISEL2_ISCNT13_POS                                    RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_PISEL2_ISCNT13_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_PISEL2_T12EXT (rw) */
#define RBA_REG_CCU6_PISEL2_T12EXT_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_PISEL2_T12EXT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_PISEL2_T13EXT (rw) */
#define RBA_REG_CCU6_PISEL2_T13EXT_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_PISEL2_T13EXT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KSCSR_SB0 (rw) */
#define RBA_REG_CCU6_KSCSR_SB0_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_KSCSR_SB0_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KSCSR_SB1 (rw) */
#define RBA_REG_CCU6_KSCSR_SB1_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_KSCSR_SB1_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KSCSR_SB2 (rw) */
#define RBA_REG_CCU6_KSCSR_SB2_POS                                         RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_KSCSR_SB2_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KSCSR_SB3 (rw) */
#define RBA_REG_CCU6_KSCSR_SB3_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_KSCSR_SB3_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_T12_T12CV (rwh) */
#define RBA_REG_CCU6_T12_T12CV_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_T12_T12CV_LEN                                         RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_T12PR_T12PV (rwh) */
#define RBA_REG_CCU6_T12PR_T12PV_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_T12PR_T12PV_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_T12DTC_DTM (rw) */
#define RBA_REG_CCU6_T12DTC_DTM_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_T12DTC_DTM_LEN                                        RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU6_T12DTC_DTE2 (rw) */
#define RBA_REG_CCU6_T12DTC_DTE2_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_T12DTC_DTE2_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_T12DTC_DTE1 (rw) */
#define RBA_REG_CCU6_T12DTC_DTE1_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_T12DTC_DTE1_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_T12DTC_DTE0 (rw) */
#define RBA_REG_CCU6_T12DTC_DTE0_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_T12DTC_DTE0_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_T12DTC_DTR2 (rh) */
#define RBA_REG_CCU6_T12DTC_DTR2_POS                                       RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_T12DTC_DTR2_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_T12DTC_DTR1 (rh) */
#define RBA_REG_CCU6_T12DTC_DTR1_POS                                       RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_T12DTC_DTR1_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_T12DTC_DTR0 (rh) */
#define RBA_REG_CCU6_T12DTC_DTR0_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_T12DTC_DTR0_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CC60R_CCV (rh) */
#define RBA_REG_CCU6_CC60R_CCV_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC60R_CCV_LEN                                         RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CC61R_CCV (rh) */
#define RBA_REG_CCU6_CC61R_CCV_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC61R_CCV_LEN                                         RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CC62R_CCV (rh) */
#define RBA_REG_CCU6_CC62R_CCV_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC62R_CCV_LEN                                         RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CC60SR_CCS (rwh) */
#define RBA_REG_CCU6_CC60SR_CCS_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC60SR_CCS_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CC61SR_CCS (rwh) */
#define RBA_REG_CCU6_CC61SR_CCS_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC61SR_CCS_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CC62SR_CCS (rwh) */
#define RBA_REG_CCU6_CC62SR_CCS_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC62SR_CCS_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_T13_T13CV (rwh) */
#define RBA_REG_CCU6_T13_T13CV_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_T13_T13CV_LEN                                         RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_T13PR_T13PV (rwh) */
#define RBA_REG_CCU6_T13PR_T13PV_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_T13PR_T13PV_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CC63R_CCV (rh) */
#define RBA_REG_CCU6_CC63R_CCV_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC63R_CCV_LEN                                         RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CC63SR_CCS (rw) */
#define RBA_REG_CCU6_CC63SR_CCS_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CC63SR_CCS_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU6_CMPSTAT_CC60ST (rh) */
#define RBA_REG_CCU6_CMPSTAT_CC60ST_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CMPSTAT_CC60ST_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CC61ST (rh) */
#define RBA_REG_CCU6_CMPSTAT_CC61ST_POS                                    RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_CMPSTAT_CC61ST_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CC62ST (rh) */
#define RBA_REG_CCU6_CMPSTAT_CC62ST_POS                                    RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_CMPSTAT_CC62ST_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CC63ST (rh) */
#define RBA_REG_CCU6_CMPSTAT_CC63ST_POS                                    RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_CMPSTAT_CC63ST_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CCPOS60 (rh) */
#define RBA_REG_CCU6_CMPSTAT_CCPOS60_POS                                   RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_CMPSTAT_CCPOS60_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CCPOS61 (rh) */
#define RBA_REG_CCU6_CMPSTAT_CCPOS61_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_CMPSTAT_CCPOS61_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CCPOS62 (rh) */
#define RBA_REG_CCU6_CMPSTAT_CCPOS62_POS                                   RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_CMPSTAT_CCPOS62_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CC60PS (rwh) */
#define RBA_REG_CCU6_CMPSTAT_CC60PS_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_CMPSTAT_CC60PS_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CC61PS (rwh) */
#define RBA_REG_CCU6_CMPSTAT_CC61PS_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_CMPSTAT_CC61PS_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_CC62PS (rwh) */
#define RBA_REG_CCU6_CMPSTAT_CC62PS_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_CMPSTAT_CC62PS_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_COUT60PS (rwh) */
#define RBA_REG_CCU6_CMPSTAT_COUT60PS_POS                                  RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_CMPSTAT_COUT60PS_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_COUT61PS (rwh) */
#define RBA_REG_CCU6_CMPSTAT_COUT61PS_POS                                  RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU6_CMPSTAT_COUT61PS_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_COUT62PS (rwh) */
#define RBA_REG_CCU6_CMPSTAT_COUT62PS_POS                                  RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_CMPSTAT_COUT62PS_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_COUT63PS (rwh) */
#define RBA_REG_CCU6_CMPSTAT_COUT63PS_POS                                  RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_CMPSTAT_COUT63PS_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPSTAT_T13IM (rwh) */
#define RBA_REG_CCU6_CMPSTAT_T13IM_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_CMPSTAT_T13IM_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC60S (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC60S_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_CMPMODIF_MCC60S_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC61S (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC61S_POS                                   RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_CMPMODIF_MCC61S_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC62S (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC62S_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_CMPMODIF_MCC62S_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC63S (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC63S_POS                                   RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_CMPMODIF_MCC63S_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC60R (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC60R_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_CMPMODIF_MCC60R_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC61R (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC61R_POS                                   RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_CMPMODIF_MCC61R_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC62R (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC62R_POS                                   RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_CMPMODIF_MCC62R_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_CMPMODIF_MCC63R (w) */
#define RBA_REG_CCU6_CMPMODIF_MCC63R_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_CMPMODIF_MCC63R_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_T12MSEL_MSEL60 (rw) */
#define RBA_REG_CCU6_T12MSEL_MSEL60_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_T12MSEL_MSEL60_LEN                                    RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU6_T12MSEL_MSEL61 (rw) */
#define RBA_REG_CCU6_T12MSEL_MSEL61_POS                                    RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_T12MSEL_MSEL61_LEN                                    RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU6_T12MSEL_MSEL62 (rw) */
#define RBA_REG_CCU6_T12MSEL_MSEL62_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_T12MSEL_MSEL62_LEN                                    RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU6_T12MSEL_HSYNC (rw) */
#define RBA_REG_CCU6_T12MSEL_HSYNC_POS                                     RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_T12MSEL_HSYNC_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_T12MSEL_DBYP (rw) */
#define RBA_REG_CCU6_T12MSEL_DBYP_POS                                      RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_T12MSEL_DBYP_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_T12CLK (rw) */
#define RBA_REG_CCU6_TCTR0_T12CLK_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_TCTR0_T12CLK_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_TCTR0_T12PRE (rw) */
#define RBA_REG_CCU6_TCTR0_T12PRE_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_TCTR0_T12PRE_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_T12R (rh) */
#define RBA_REG_CCU6_TCTR0_T12R_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_TCTR0_T12R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_STE12 (rh) */
#define RBA_REG_CCU6_TCTR0_STE12_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_TCTR0_STE12_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_CDIR (rh) */
#define RBA_REG_CCU6_TCTR0_CDIR_POS                                        RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_TCTR0_CDIR_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_CTM (rw) */
#define RBA_REG_CCU6_TCTR0_CTM_POS                                         RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_TCTR0_CTM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_T13CLK (rw) */
#define RBA_REG_CCU6_TCTR0_T13CLK_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_TCTR0_T13CLK_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_TCTR0_T13PRE (rw) */
#define RBA_REG_CCU6_TCTR0_T13PRE_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU6_TCTR0_T13PRE_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_T13R (rh) */
#define RBA_REG_CCU6_TCTR0_T13R_POS                                        RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_TCTR0_T13R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR0_STE13 (rh) */
#define RBA_REG_CCU6_TCTR0_STE13_POS                                       RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_TCTR0_STE13_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR2_T12SSC (rw) */
#define RBA_REG_CCU6_TCTR2_T12SSC_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_TCTR2_T12SSC_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR2_T13SSC (rw) */
#define RBA_REG_CCU6_TCTR2_T13SSC_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_TCTR2_T13SSC_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR2_T13TEC (rw) */
#define RBA_REG_CCU6_TCTR2_T13TEC_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_TCTR2_T13TEC_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_TCTR2_T13TED (rw) */
#define RBA_REG_CCU6_TCTR2_T13TED_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_TCTR2_T13TED_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_TCTR2_T12RSEL (rw) */
#define RBA_REG_CCU6_TCTR2_T12RSEL_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_TCTR2_T12RSEL_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_TCTR2_T13RSEL (rw) */
#define RBA_REG_CCU6_TCTR2_T13RSEL_POS                                     RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_TCTR2_T13RSEL_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_TCTR4_T12RR (w) */
#define RBA_REG_CCU6_TCTR4_T12RR_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_TCTR4_T12RR_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T12RS (w) */
#define RBA_REG_CCU6_TCTR4_T12RS_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_TCTR4_T12RS_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T12RES (w) */
#define RBA_REG_CCU6_TCTR4_T12RES_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_TCTR4_T12RES_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_DTRES (w) */
#define RBA_REG_CCU6_TCTR4_DTRES_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_TCTR4_DTRES_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T12CNT (w) */
#define RBA_REG_CCU6_TCTR4_T12CNT_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_TCTR4_T12CNT_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T12STR (w) */
#define RBA_REG_CCU6_TCTR4_T12STR_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_TCTR4_T12STR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T12STD (w) */
#define RBA_REG_CCU6_TCTR4_T12STD_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_TCTR4_T12STD_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T13RR (w) */
#define RBA_REG_CCU6_TCTR4_T13RR_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_TCTR4_T13RR_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T13RS (w) */
#define RBA_REG_CCU6_TCTR4_T13RS_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_TCTR4_T13RS_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T13RES (w) */
#define RBA_REG_CCU6_TCTR4_T13RES_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_TCTR4_T13RES_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T13CNT (w) */
#define RBA_REG_CCU6_TCTR4_T13CNT_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_TCTR4_T13CNT_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T13STR (w) */
#define RBA_REG_CCU6_TCTR4_T13STR_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_TCTR4_T13STR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TCTR4_T13STD (w) */
#define RBA_REG_CCU6_TCTR4_T13STD_POS                                      RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_TCTR4_T13STD_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MODCTR_T12MODEN (rw) */
#define RBA_REG_CCU6_MODCTR_T12MODEN_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_MODCTR_T12MODEN_LEN                                   RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU6_MODCTR_MCMEN (rw) */
#define RBA_REG_CCU6_MODCTR_MCMEN_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_MODCTR_MCMEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MODCTR_T13MODEN (rw) */
#define RBA_REG_CCU6_MODCTR_T13MODEN_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_MODCTR_T13MODEN_LEN                                   RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU6_MODCTR_ECT13O (rw) */
#define RBA_REG_CCU6_MODCTR_ECT13O_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_MODCTR_ECT13O_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TRPCTR_TRPM1 (rw) */
#define RBA_REG_CCU6_TRPCTR_TRPM1_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_TRPCTR_TRPM1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TRPCTR_TRPM0 (rw) */
#define RBA_REG_CCU6_TRPCTR_TRPM0_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_TRPCTR_TRPM0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TRPCTR_TRPM2 (rw) */
#define RBA_REG_CCU6_TRPCTR_TRPM2_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_TRPCTR_TRPM2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TRPCTR_TRPEN (rw) */
#define RBA_REG_CCU6_TRPCTR_TRPEN_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_TRPCTR_TRPEN_LEN                                      RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU6_TRPCTR_TRPEN13 (rw) */
#define RBA_REG_CCU6_TRPCTR_TRPEN13_POS                                    RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_TRPCTR_TRPEN13_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_TRPCTR_TRPPEN (rw) */
#define RBA_REG_CCU6_TRPCTR_TRPPEN_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_TRPCTR_TRPPEN_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_PSLR_PSL (rwh) */
#define RBA_REG_CCU6_PSLR_PSL_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_PSLR_PSL_LEN                                          RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU6_PSLR_PSL63 (rwh) */
#define RBA_REG_CCU6_PSLR_PSL63_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_PSLR_PSL63_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCMOUTS_MCMPS (rw) */
#define RBA_REG_CCU6_MCMOUTS_MCMPS_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_MCMOUTS_MCMPS_LEN                                     RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU6_MCMOUTS_STRMCM (w) */
#define RBA_REG_CCU6_MCMOUTS_STRMCM_POS                                    RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_MCMOUTS_STRMCM_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCMOUTS_EXPHS (rw) */
#define RBA_REG_CCU6_MCMOUTS_EXPHS_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_MCMOUTS_EXPHS_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_MCMOUTS_CURHS (rw) */
#define RBA_REG_CCU6_MCMOUTS_CURHS_POS                                     RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU6_MCMOUTS_CURHS_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_MCMOUTS_STRHP (w) */
#define RBA_REG_CCU6_MCMOUTS_STRHP_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_MCMOUTS_STRHP_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCMOUT_MCMP (rh) */
#define RBA_REG_CCU6_MCMOUT_MCMP_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_MCMOUT_MCMP_LEN                                       RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU6_MCMOUT_R (rh) */
#define RBA_REG_CCU6_MCMOUT_R_POS                                          RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_MCMOUT_R_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCMOUT_EXPH (rh) */
#define RBA_REG_CCU6_MCMOUT_EXPH_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_MCMOUT_EXPH_LEN                                       RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_MCMOUT_CURH (rh) */
#define RBA_REG_CCU6_MCMOUT_CURH_POS                                       RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU6_MCMOUT_CURH_LEN                                       RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_MCMCTR_SWSEL (rw) */
#define RBA_REG_CCU6_MCMCTR_SWSEL_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_MCMCTR_SWSEL_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU6_MCMCTR_SWSYN (rw) */
#define RBA_REG_CCU6_MCMCTR_SWSYN_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_MCMCTR_SWSYN_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_MCMCTR_STE12U (rw) */
#define RBA_REG_CCU6_MCMCTR_STE12U_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_MCMCTR_STE12U_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCMCTR_STE12D (rw) */
#define RBA_REG_CCU6_MCMCTR_STE12D_POS                                     RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_MCMCTR_STE12D_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_MCMCTR_STE13U (rw) */
#define RBA_REG_CCU6_MCMCTR_STE13U_POS                                     RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_MCMCTR_STE13U_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_LBE (rwh) */
#define RBA_REG_CCU6_IMON_LBE_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_IMON_LBE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_CCPOS0I (rwh) */
#define RBA_REG_CCU6_IMON_CCPOS0I_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_IMON_CCPOS0I_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_CCPOS1I (rwh) */
#define RBA_REG_CCU6_IMON_CCPOS1I_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_IMON_CCPOS1I_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_CCPOS2I (rwh) */
#define RBA_REG_CCU6_IMON_CCPOS2I_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_IMON_CCPOS2I_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_CC60INI (rwh) */
#define RBA_REG_CCU6_IMON_CC60INI_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_IMON_CC60INI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_CC61INI (rwh) */
#define RBA_REG_CCU6_IMON_CC61INI_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_IMON_CC61INI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_CC62INI (rwh) */
#define RBA_REG_CCU6_IMON_CC62INI_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_IMON_CC62INI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_CTRAPI (rwh) */
#define RBA_REG_CCU6_IMON_CTRAPI_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_IMON_CTRAPI_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_T12HRI (rwh) */
#define RBA_REG_CCU6_IMON_T12HRI_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_IMON_T12HRI_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IMON_T13HRI (rwh) */
#define RBA_REG_CCU6_IMON_T13HRI_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_IMON_T13HRI_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_CCPOS0EN (rw) */
#define RBA_REG_CCU6_LI_CCPOS0EN_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_LI_CCPOS0EN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_CCPOS1EN (rw) */
#define RBA_REG_CCU6_LI_CCPOS1EN_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_LI_CCPOS1EN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_CCPOS2EN (rw) */
#define RBA_REG_CCU6_LI_CCPOS2EN_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_LI_CCPOS2EN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_CC60INEN (rw) */
#define RBA_REG_CCU6_LI_CC60INEN_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_LI_CC60INEN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_CC61INEN (rw) */
#define RBA_REG_CCU6_LI_CC61INEN_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_LI_CC61INEN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_CC62INEN (rw) */
#define RBA_REG_CCU6_LI_CC62INEN_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_LI_CC62INEN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_CTRAPEN (rw) */
#define RBA_REG_CCU6_LI_CTRAPEN_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_LI_CTRAPEN_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_T12HREN (rw) */
#define RBA_REG_CCU6_LI_T12HREN_POS                                        RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_LI_T12HREN_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_T13HREN (rw) */
#define RBA_REG_CCU6_LI_T13HREN_POS                                        RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_LI_T13HREN_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_LBEEN (rw) */
#define RBA_REG_CCU6_LI_LBEEN_POS                                          RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_LI_LBEEN_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_LI_INPLBE (rw) */
#define RBA_REG_CCU6_LI_INPLBE_POS                                         RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_LI_INPLBE_LEN                                         RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_IS_ICC60R (rh) */
#define RBA_REG_CCU6_IS_ICC60R_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_IS_ICC60R_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_ICC61R (rh) */
#define RBA_REG_CCU6_IS_ICC61R_POS                                         RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_IS_ICC61R_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_ICC62R (rh) */
#define RBA_REG_CCU6_IS_ICC62R_POS                                         RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_IS_ICC62R_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_ICC60F (rh) */
#define RBA_REG_CCU6_IS_ICC60F_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_IS_ICC60F_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_ICC61F (rh) */
#define RBA_REG_CCU6_IS_ICC61F_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_IS_ICC61F_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_ICC62F (rh) */
#define RBA_REG_CCU6_IS_ICC62F_POS                                         RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_IS_ICC62F_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_T12OM (rh) */
#define RBA_REG_CCU6_IS_T12OM_POS                                          RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_IS_T12OM_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_T12PM (rh) */
#define RBA_REG_CCU6_IS_T12PM_POS                                          RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_IS_T12PM_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_T13CM (rh) */
#define RBA_REG_CCU6_IS_T13CM_POS                                          RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_IS_T13CM_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_T13PM (rh) */
#define RBA_REG_CCU6_IS_T13PM_POS                                          RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_IS_T13PM_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_TRPF (rh) */
#define RBA_REG_CCU6_IS_TRPF_POS                                           RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_IS_TRPF_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_TRPS (rh) */
#define RBA_REG_CCU6_IS_TRPS_POS                                           RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU6_IS_TRPS_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_CHE (rh) */
#define RBA_REG_CCU6_IS_CHE_POS                                            RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_IS_CHE_LEN                                            RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_WHE (rh) */
#define RBA_REG_CCU6_IS_WHE_POS                                            RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_IS_WHE_LEN                                            RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_IDLE (rh) */
#define RBA_REG_CCU6_IS_IDLE_POS                                           RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_IS_IDLE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IS_STR (rh) */
#define RBA_REG_CCU6_IS_STR_POS                                            RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_IS_STR_LEN                                            RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SCC60R (w) */
#define RBA_REG_CCU6_ISS_SCC60R_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_ISS_SCC60R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SCC61R (w) */
#define RBA_REG_CCU6_ISS_SCC61R_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_ISS_SCC61R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SCC62R (w) */
#define RBA_REG_CCU6_ISS_SCC62R_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_ISS_SCC62R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SCC60F (w) */
#define RBA_REG_CCU6_ISS_SCC60F_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_ISS_SCC60F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SCC61F (w) */
#define RBA_REG_CCU6_ISS_SCC61F_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_ISS_SCC61F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SCC62F (w) */
#define RBA_REG_CCU6_ISS_SCC62F_POS                                        RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_ISS_SCC62F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_ST12OM (w) */
#define RBA_REG_CCU6_ISS_ST12OM_POS                                        RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_ISS_ST12OM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_ST12PM (w) */
#define RBA_REG_CCU6_ISS_ST12PM_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_ISS_ST12PM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_ST13CM (w) */
#define RBA_REG_CCU6_ISS_ST13CM_POS                                        RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_ISS_ST13CM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_ST13PM (w) */
#define RBA_REG_CCU6_ISS_ST13PM_POS                                        RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_ISS_ST13PM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_STRPF (w) */
#define RBA_REG_CCU6_ISS_STRPF_POS                                         RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_ISS_STRPF_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SWHC (w) */
#define RBA_REG_CCU6_ISS_SWHC_POS                                          RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU6_ISS_SWHC_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SCHE (w) */
#define RBA_REG_CCU6_ISS_SCHE_POS                                          RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_ISS_SCHE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SWHE (w) */
#define RBA_REG_CCU6_ISS_SWHE_POS                                          RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_ISS_SWHE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SIDLE (w) */
#define RBA_REG_CCU6_ISS_SIDLE_POS                                         RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_ISS_SIDLE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISS_SSTR (w) */
#define RBA_REG_CCU6_ISS_SSTR_POS                                          RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_ISS_SSTR_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RCC60R (w) */
#define RBA_REG_CCU6_ISR_RCC60R_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_ISR_RCC60R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RCC61R (w) */
#define RBA_REG_CCU6_ISR_RCC61R_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_ISR_RCC61R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RCC62R (w) */
#define RBA_REG_CCU6_ISR_RCC62R_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_ISR_RCC62R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RCC60F (w) */
#define RBA_REG_CCU6_ISR_RCC60F_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_ISR_RCC60F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RCC61F (w) */
#define RBA_REG_CCU6_ISR_RCC61F_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_ISR_RCC61F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RCC62F (w) */
#define RBA_REG_CCU6_ISR_RCC62F_POS                                        RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_ISR_RCC62F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RT12OM (w) */
#define RBA_REG_CCU6_ISR_RT12OM_POS                                        RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_ISR_RT12OM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RT12PM (w) */
#define RBA_REG_CCU6_ISR_RT12PM_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_ISR_RT12PM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RT13CM (w) */
#define RBA_REG_CCU6_ISR_RT13CM_POS                                        RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_ISR_RT13CM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RT13PM (w) */
#define RBA_REG_CCU6_ISR_RT13PM_POS                                        RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_ISR_RT13PM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RTRPF (w) */
#define RBA_REG_CCU6_ISR_RTRPF_POS                                         RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_ISR_RTRPF_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RCHE (w) */
#define RBA_REG_CCU6_ISR_RCHE_POS                                          RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_ISR_RCHE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RWHE (w) */
#define RBA_REG_CCU6_ISR_RWHE_POS                                          RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_ISR_RWHE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RIDLE (w) */
#define RBA_REG_CCU6_ISR_RIDLE_POS                                         RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_ISR_RIDLE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ISR_RSTR (w) */
#define RBA_REG_CCU6_ISR_RSTR_POS                                          RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_ISR_RSTR_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_INP_INPCC60 (rw) */
#define RBA_REG_CCU6_INP_INPCC60_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_INP_INPCC60_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_INP_INPCC61 (rw) */
#define RBA_REG_CCU6_INP_INPCC61_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_INP_INPCC61_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_INP_INPCC62 (rw) */
#define RBA_REG_CCU6_INP_INPCC62_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_INP_INPCC62_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_INP_INPCHE (rw) */
#define RBA_REG_CCU6_INP_INPCHE_POS                                        RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_INP_INPCHE_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_INP_INPERR (rw) */
#define RBA_REG_CCU6_INP_INPERR_POS                                        RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_INP_INPERR_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_INP_INPT12 (rw) */
#define RBA_REG_CCU6_INP_INPT12_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_INP_INPT12_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_INP_INPT13 (rw) */
#define RBA_REG_CCU6_INP_INPT13_POS                                        RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_INP_INPT13_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_IEN_ENCC60R (rw) */
#define RBA_REG_CCU6_IEN_ENCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_IEN_ENCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENCC61R (rw) */
#define RBA_REG_CCU6_IEN_ENCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_IEN_ENCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENCC62R (rw) */
#define RBA_REG_CCU6_IEN_ENCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_IEN_ENCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENCC60F (rw) */
#define RBA_REG_CCU6_IEN_ENCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_IEN_ENCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENCC61F (rw) */
#define RBA_REG_CCU6_IEN_ENCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_IEN_ENCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENCC62F (rw) */
#define RBA_REG_CCU6_IEN_ENCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_IEN_ENCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENT12OM (rw) */
#define RBA_REG_CCU6_IEN_ENT12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_IEN_ENT12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENT12PM (rw) */
#define RBA_REG_CCU6_IEN_ENT12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_IEN_ENT12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENT13CM (rw) */
#define RBA_REG_CCU6_IEN_ENT13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_IEN_ENT13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENT13PM (rw) */
#define RBA_REG_CCU6_IEN_ENT13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_IEN_ENT13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENTRPF (rw) */
#define RBA_REG_CCU6_IEN_ENTRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_IEN_ENTRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENCHE (rw) */
#define RBA_REG_CCU6_IEN_ENCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_IEN_ENCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENWHE (rw) */
#define RBA_REG_CCU6_IEN_ENWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_IEN_ENWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENIDLE (rw) */
#define RBA_REG_CCU6_IEN_ENIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_IEN_ENIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_IEN_ENSTR (rw) */
#define RBA_REG_CCU6_IEN_ENSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_IEN_ENSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_OCS_TGS (rw) */
#define RBA_REG_CCU6_OCS_TGS_POS                                           RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_OCS_TGS_LEN                                           RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU6_OCS_TGB (rw) */
#define RBA_REG_CCU6_OCS_TGB_POS                                           RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_OCS_TGB_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_OCS_TG_P (w) */
#define RBA_REG_CCU6_OCS_TG_P_POS                                          RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_OCS_TG_P_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_OCS_SUS (rw) */
#define RBA_REG_CCU6_OCS_SUS_POS                                           RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU6_OCS_SUS_LEN                                           RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU6_OCS_SUS_P (w) */
#define RBA_REG_CCU6_OCS_SUS_P_POS                                         RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU6_OCS_SUS_P_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_OCS_SUSSTA (rh) */
#define RBA_REG_CCU6_OCS_SUSSTA_POS                                        RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU6_OCS_SUSSTA_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KRSTCLR_CLR (w) */
#define RBA_REG_CCU6_KRSTCLR_CLR_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_KRSTCLR_CLR_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KRST1_RST (rwh) */
#define RBA_REG_CCU6_KRST1_RST_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_KRST1_RST_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KRST0_RST (rwh) */
#define RBA_REG_CCU6_KRST0_RST_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_KRST0_RST_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_KRST0_RSTSTAT (rh) */
#define RBA_REG_CCU6_KRST0_RSTSTAT_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_KRST0_RSTSTAT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN0 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN0_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU6_ACCEN0_EN0_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN1 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN1_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU6_ACCEN0_EN1_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN2 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN2_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU6_ACCEN0_EN2_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN3 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN3_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU6_ACCEN0_EN3_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN4 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN4_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU6_ACCEN0_EN4_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN5 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN5_POS                                        RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU6_ACCEN0_EN5_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN6 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN6_POS                                        RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU6_ACCEN0_EN6_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN7 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN7_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU6_ACCEN0_EN7_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN8 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN8_POS                                        RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU6_ACCEN0_EN8_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN9 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN9_POS                                        RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU6_ACCEN0_EN9_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN10 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN10_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU6_ACCEN0_EN10_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN11 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN11_POS                                       RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU6_ACCEN0_EN11_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN12 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN12_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU6_ACCEN0_EN12_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN13 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN13_POS                                       RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU6_ACCEN0_EN13_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN14 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN14_POS                                       RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU6_ACCEN0_EN14_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN15 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN15_POS                                       RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU6_ACCEN0_EN15_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN16 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN16_POS                                       RBA_REG_CCU6_UL(16)
#define RBA_REG_CCU6_ACCEN0_EN16_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN17 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN17_POS                                       RBA_REG_CCU6_UL(17)
#define RBA_REG_CCU6_ACCEN0_EN17_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN18 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN18_POS                                       RBA_REG_CCU6_UL(18)
#define RBA_REG_CCU6_ACCEN0_EN18_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN19 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN19_POS                                       RBA_REG_CCU6_UL(19)
#define RBA_REG_CCU6_ACCEN0_EN19_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN20 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN20_POS                                       RBA_REG_CCU6_UL(20)
#define RBA_REG_CCU6_ACCEN0_EN20_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN21 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN21_POS                                       RBA_REG_CCU6_UL(21)
#define RBA_REG_CCU6_ACCEN0_EN21_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN22 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN22_POS                                       RBA_REG_CCU6_UL(22)
#define RBA_REG_CCU6_ACCEN0_EN22_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN23 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN23_POS                                       RBA_REG_CCU6_UL(23)
#define RBA_REG_CCU6_ACCEN0_EN23_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN24 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN24_POS                                       RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU6_ACCEN0_EN24_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN25 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN25_POS                                       RBA_REG_CCU6_UL(25)
#define RBA_REG_CCU6_ACCEN0_EN25_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN26 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN26_POS                                       RBA_REG_CCU6_UL(26)
#define RBA_REG_CCU6_ACCEN0_EN26_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN27 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN27_POS                                       RBA_REG_CCU6_UL(27)
#define RBA_REG_CCU6_ACCEN0_EN27_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN28 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN28_POS                                       RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU6_ACCEN0_EN28_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN29 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN29_POS                                       RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU6_ACCEN0_EN29_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN30 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN30_POS                                       RBA_REG_CCU6_UL(30)
#define RBA_REG_CCU6_ACCEN0_EN30_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU6_ACCEN0_EN31 (rw) */
#define RBA_REG_CCU6_ACCEN0_EN31_POS                                       RBA_REG_CCU6_UL(31)
#define RBA_REG_CCU6_ACCEN0_EN31_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CLC_DISR (rw) */
#define RBA_REG_CCU60_CLC_DISR_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CLC_DISR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CLC_DISS (rh) */
#define RBA_REG_CCU60_CLC_DISS_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_CLC_DISS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CLC_EDIS (rw) */
#define RBA_REG_CCU60_CLC_EDIS_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_CLC_EDIS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCFG_T12 (rw) */
#define RBA_REG_CCU60_MCFG_T12_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_MCFG_T12_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCFG_T13 (rw) */
#define RBA_REG_CCU60_MCFG_T13_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_MCFG_T13_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCFG_MCM (rw) */
#define RBA_REG_CCU60_MCFG_MCM_POS                                         RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_MCFG_MCM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCFG_WREN (rw) */
#define RBA_REG_CCU60_MCFG_WREN_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_MCFG_WREN_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ID_MODREV (r) */
#define RBA_REG_CCU60_ID_MODREV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_ID_MODREV_LEN                                        RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU60_ID_MODNUMBER (r) */
#define RBA_REG_CCU60_ID_MODNUMBER_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_ID_MODNUMBER_LEN                                     RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU60_MOSEL_TRIG0SEL (rw) */
#define RBA_REG_CCU60_MOSEL_TRIG0SEL_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_MOSEL_TRIG0SEL_LEN                                   RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_MOSEL_TRIG1SEL (rw) */
#define RBA_REG_CCU60_MOSEL_TRIG1SEL_POS                                   RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_MOSEL_TRIG1SEL_LEN                                   RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_MOSEL_TRIG2SEL (rw) */
#define RBA_REG_CCU60_MOSEL_TRIG2SEL_POS                                   RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_MOSEL_TRIG2SEL_LEN                                   RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_PISEL0_ISCC60 (rw) */
#define RBA_REG_CCU60_PISEL0_ISCC60_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_PISEL0_ISCC60_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL0_ISCC61 (rw) */
#define RBA_REG_CCU60_PISEL0_ISCC61_POS                                    RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_PISEL0_ISCC61_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL0_ISCC62 (rw) */
#define RBA_REG_CCU60_PISEL0_ISCC62_POS                                    RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_PISEL0_ISCC62_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL0_ISTRP (rw) */
#define RBA_REG_CCU60_PISEL0_ISTRP_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_PISEL0_ISTRP_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL0_ISPOS0 (rw) */
#define RBA_REG_CCU60_PISEL0_ISPOS0_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_PISEL0_ISPOS0_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL0_ISPOS1 (rw) */
#define RBA_REG_CCU60_PISEL0_ISPOS1_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_PISEL0_ISPOS1_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL0_ISPOS2 (rw) */
#define RBA_REG_CCU60_PISEL0_ISPOS2_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_PISEL0_ISPOS2_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL0_IST12HR (rw) */
#define RBA_REG_CCU60_PISEL0_IST12HR_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_PISEL0_IST12HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL2_IST13HR (rw) */
#define RBA_REG_CCU60_PISEL2_IST13HR_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_PISEL2_IST13HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL2_ISCNT12 (rw) */
#define RBA_REG_CCU60_PISEL2_ISCNT12_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_PISEL2_ISCNT12_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL2_ISCNT13 (rw) */
#define RBA_REG_CCU60_PISEL2_ISCNT13_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_PISEL2_ISCNT13_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_PISEL2_T12EXT (rw) */
#define RBA_REG_CCU60_PISEL2_T12EXT_POS                                    RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_PISEL2_T12EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_PISEL2_T13EXT (rw) */
#define RBA_REG_CCU60_PISEL2_T13EXT_POS                                    RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_PISEL2_T13EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KSCSR_SB0 (rw) */
#define RBA_REG_CCU60_KSCSR_SB0_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_KSCSR_SB0_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KSCSR_SB1 (rw) */
#define RBA_REG_CCU60_KSCSR_SB1_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_KSCSR_SB1_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KSCSR_SB2 (rw) */
#define RBA_REG_CCU60_KSCSR_SB2_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_KSCSR_SB2_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KSCSR_SB3 (rw) */
#define RBA_REG_CCU60_KSCSR_SB3_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_KSCSR_SB3_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_T12_T12CV (rwh) */
#define RBA_REG_CCU60_T12_T12CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_T12_T12CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_T12PR_T12PV (rwh) */
#define RBA_REG_CCU60_T12PR_T12PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_T12PR_T12PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_T12DTC_DTM (rw) */
#define RBA_REG_CCU60_T12DTC_DTM_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_T12DTC_DTM_LEN                                       RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU60_T12DTC_DTE2 (rw) */
#define RBA_REG_CCU60_T12DTC_DTE2_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_T12DTC_DTE2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_T12DTC_DTE1 (rw) */
#define RBA_REG_CCU60_T12DTC_DTE1_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_T12DTC_DTE1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_T12DTC_DTE0 (rw) */
#define RBA_REG_CCU60_T12DTC_DTE0_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_T12DTC_DTE0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_T12DTC_DTR2 (rh) */
#define RBA_REG_CCU60_T12DTC_DTR2_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_T12DTC_DTR2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_T12DTC_DTR1 (rh) */
#define RBA_REG_CCU60_T12DTC_DTR1_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_T12DTC_DTR1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_T12DTC_DTR0 (rh) */
#define RBA_REG_CCU60_T12DTC_DTR0_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_T12DTC_DTR0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CC60R_CCV (rh) */
#define RBA_REG_CCU60_CC60R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC60R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CC61R_CCV (rh) */
#define RBA_REG_CCU60_CC61R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC61R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CC62R_CCV (rh) */
#define RBA_REG_CCU60_CC62R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC62R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CC60SR_CCS (rwh) */
#define RBA_REG_CCU60_CC60SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC60SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CC61SR_CCS (rwh) */
#define RBA_REG_CCU60_CC61SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC61SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CC62SR_CCS (rwh) */
#define RBA_REG_CCU60_CC62SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC62SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_T13_T13CV (rwh) */
#define RBA_REG_CCU60_T13_T13CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_T13_T13CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_T13PR_T13PV (rwh) */
#define RBA_REG_CCU60_T13PR_T13PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_T13PR_T13PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CC63R_CCV (rh) */
#define RBA_REG_CCU60_CC63R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC63R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CC63SR_CCS (rw) */
#define RBA_REG_CCU60_CC63SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CC63SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU60_CMPSTAT_CC60ST (rh) */
#define RBA_REG_CCU60_CMPSTAT_CC60ST_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CMPSTAT_CC60ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CC61ST (rh) */
#define RBA_REG_CCU60_CMPSTAT_CC61ST_POS                                   RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_CMPSTAT_CC61ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CC62ST (rh) */
#define RBA_REG_CCU60_CMPSTAT_CC62ST_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_CMPSTAT_CC62ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CC63ST (rh) */
#define RBA_REG_CCU60_CMPSTAT_CC63ST_POS                                   RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_CMPSTAT_CC63ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CCPOS60 (rh) */
#define RBA_REG_CCU60_CMPSTAT_CCPOS60_POS                                  RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_CMPSTAT_CCPOS60_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CCPOS61 (rh) */
#define RBA_REG_CCU60_CMPSTAT_CCPOS61_POS                                  RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_CMPSTAT_CCPOS61_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CCPOS62 (rh) */
#define RBA_REG_CCU60_CMPSTAT_CCPOS62_POS                                  RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_CMPSTAT_CCPOS62_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CC60PS (rwh) */
#define RBA_REG_CCU60_CMPSTAT_CC60PS_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_CMPSTAT_CC60PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CC61PS (rwh) */
#define RBA_REG_CCU60_CMPSTAT_CC61PS_POS                                   RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_CMPSTAT_CC61PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_CC62PS (rwh) */
#define RBA_REG_CCU60_CMPSTAT_CC62PS_POS                                   RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_CMPSTAT_CC62PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_COUT60PS (rwh) */
#define RBA_REG_CCU60_CMPSTAT_COUT60PS_POS                                 RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_CMPSTAT_COUT60PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_COUT61PS (rwh) */
#define RBA_REG_CCU60_CMPSTAT_COUT61PS_POS                                 RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU60_CMPSTAT_COUT61PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_COUT62PS (rwh) */
#define RBA_REG_CCU60_CMPSTAT_COUT62PS_POS                                 RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_CMPSTAT_COUT62PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_COUT63PS (rwh) */
#define RBA_REG_CCU60_CMPSTAT_COUT63PS_POS                                 RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_CMPSTAT_COUT63PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPSTAT_T13IM (rwh) */
#define RBA_REG_CCU60_CMPSTAT_T13IM_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_CMPSTAT_T13IM_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC60S (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC60S_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_CMPMODIF_MCC60S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC61S (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC61S_POS                                  RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_CMPMODIF_MCC61S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC62S (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC62S_POS                                  RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_CMPMODIF_MCC62S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC63S (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC63S_POS                                  RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_CMPMODIF_MCC63S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC60R (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC60R_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_CMPMODIF_MCC60R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC61R (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC61R_POS                                  RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_CMPMODIF_MCC61R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC62R (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC62R_POS                                  RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_CMPMODIF_MCC62R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_CMPMODIF_MCC63R (w) */
#define RBA_REG_CCU60_CMPMODIF_MCC63R_POS                                  RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_CMPMODIF_MCC63R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_T12MSEL_MSEL60 (rw) */
#define RBA_REG_CCU60_T12MSEL_MSEL60_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_T12MSEL_MSEL60_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU60_T12MSEL_MSEL61 (rw) */
#define RBA_REG_CCU60_T12MSEL_MSEL61_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_T12MSEL_MSEL61_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU60_T12MSEL_MSEL62 (rw) */
#define RBA_REG_CCU60_T12MSEL_MSEL62_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_T12MSEL_MSEL62_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU60_T12MSEL_HSYNC (rw) */
#define RBA_REG_CCU60_T12MSEL_HSYNC_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_T12MSEL_HSYNC_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_T12MSEL_DBYP (rw) */
#define RBA_REG_CCU60_T12MSEL_DBYP_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_T12MSEL_DBYP_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_T12CLK (rw) */
#define RBA_REG_CCU60_TCTR0_T12CLK_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_TCTR0_T12CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_TCTR0_T12PRE (rw) */
#define RBA_REG_CCU60_TCTR0_T12PRE_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_TCTR0_T12PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_T12R (rh) */
#define RBA_REG_CCU60_TCTR0_T12R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_TCTR0_T12R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_STE12 (rh) */
#define RBA_REG_CCU60_TCTR0_STE12_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_TCTR0_STE12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_CDIR (rh) */
#define RBA_REG_CCU60_TCTR0_CDIR_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_TCTR0_CDIR_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_CTM (rw) */
#define RBA_REG_CCU60_TCTR0_CTM_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_TCTR0_CTM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_T13CLK (rw) */
#define RBA_REG_CCU60_TCTR0_T13CLK_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_TCTR0_T13CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_TCTR0_T13PRE (rw) */
#define RBA_REG_CCU60_TCTR0_T13PRE_POS                                     RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU60_TCTR0_T13PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_T13R (rh) */
#define RBA_REG_CCU60_TCTR0_T13R_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_TCTR0_T13R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR0_STE13 (rh) */
#define RBA_REG_CCU60_TCTR0_STE13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_TCTR0_STE13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR2_T12SSC (rw) */
#define RBA_REG_CCU60_TCTR2_T12SSC_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_TCTR2_T12SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR2_T13SSC (rw) */
#define RBA_REG_CCU60_TCTR2_T13SSC_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_TCTR2_T13SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR2_T13TEC (rw) */
#define RBA_REG_CCU60_TCTR2_T13TEC_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_TCTR2_T13TEC_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_TCTR2_T13TED (rw) */
#define RBA_REG_CCU60_TCTR2_T13TED_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_TCTR2_T13TED_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_TCTR2_T12RSEL (rw) */
#define RBA_REG_CCU60_TCTR2_T12RSEL_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_TCTR2_T12RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_TCTR2_T13RSEL (rw) */
#define RBA_REG_CCU60_TCTR2_T13RSEL_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_TCTR2_T13RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_TCTR4_T12RR (w) */
#define RBA_REG_CCU60_TCTR4_T12RR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_TCTR4_T12RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T12RS (w) */
#define RBA_REG_CCU60_TCTR4_T12RS_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_TCTR4_T12RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T12RES (w) */
#define RBA_REG_CCU60_TCTR4_T12RES_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_TCTR4_T12RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_DTRES (w) */
#define RBA_REG_CCU60_TCTR4_DTRES_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_TCTR4_DTRES_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T12CNT (w) */
#define RBA_REG_CCU60_TCTR4_T12CNT_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_TCTR4_T12CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T12STR (w) */
#define RBA_REG_CCU60_TCTR4_T12STR_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_TCTR4_T12STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T12STD (w) */
#define RBA_REG_CCU60_TCTR4_T12STD_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_TCTR4_T12STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T13RR (w) */
#define RBA_REG_CCU60_TCTR4_T13RR_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_TCTR4_T13RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T13RS (w) */
#define RBA_REG_CCU60_TCTR4_T13RS_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_TCTR4_T13RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T13RES (w) */
#define RBA_REG_CCU60_TCTR4_T13RES_POS                                     RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_TCTR4_T13RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T13CNT (w) */
#define RBA_REG_CCU60_TCTR4_T13CNT_POS                                     RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_TCTR4_T13CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T13STR (w) */
#define RBA_REG_CCU60_TCTR4_T13STR_POS                                     RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_TCTR4_T13STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TCTR4_T13STD (w) */
#define RBA_REG_CCU60_TCTR4_T13STD_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_TCTR4_T13STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MODCTR_T12MODEN (rw) */
#define RBA_REG_CCU60_MODCTR_T12MODEN_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_MODCTR_T12MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU60_MODCTR_MCMEN (rw) */
#define RBA_REG_CCU60_MODCTR_MCMEN_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_MODCTR_MCMEN_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MODCTR_T13MODEN (rw) */
#define RBA_REG_CCU60_MODCTR_T13MODEN_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_MODCTR_T13MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU60_MODCTR_ECT13O (rw) */
#define RBA_REG_CCU60_MODCTR_ECT13O_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_MODCTR_ECT13O_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TRPCTR_TRPM1 (rw) */
#define RBA_REG_CCU60_TRPCTR_TRPM1_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_TRPCTR_TRPM1_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TRPCTR_TRPM0 (rw) */
#define RBA_REG_CCU60_TRPCTR_TRPM0_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_TRPCTR_TRPM0_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TRPCTR_TRPM2 (rw) */
#define RBA_REG_CCU60_TRPCTR_TRPM2_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_TRPCTR_TRPM2_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TRPCTR_TRPEN (rw) */
#define RBA_REG_CCU60_TRPCTR_TRPEN_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_TRPCTR_TRPEN_LEN                                     RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU60_TRPCTR_TRPEN13 (rw) */
#define RBA_REG_CCU60_TRPCTR_TRPEN13_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_TRPCTR_TRPEN13_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_TRPCTR_TRPPEN (rw) */
#define RBA_REG_CCU60_TRPCTR_TRPPEN_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_TRPCTR_TRPPEN_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_PSLR_PSL (rwh) */
#define RBA_REG_CCU60_PSLR_PSL_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_PSLR_PSL_LEN                                         RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU60_PSLR_PSL63 (rwh) */
#define RBA_REG_CCU60_PSLR_PSL63_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_PSLR_PSL63_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCMOUTS_MCMPS (rw) */
#define RBA_REG_CCU60_MCMOUTS_MCMPS_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_MCMOUTS_MCMPS_LEN                                    RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU60_MCMOUTS_STRMCM (w) */
#define RBA_REG_CCU60_MCMOUTS_STRMCM_POS                                   RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_MCMOUTS_STRMCM_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCMOUTS_EXPHS (rw) */
#define RBA_REG_CCU60_MCMOUTS_EXPHS_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_MCMOUTS_EXPHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_MCMOUTS_CURHS (rw) */
#define RBA_REG_CCU60_MCMOUTS_CURHS_POS                                    RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU60_MCMOUTS_CURHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_MCMOUTS_STRHP (w) */
#define RBA_REG_CCU60_MCMOUTS_STRHP_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_MCMOUTS_STRHP_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCMOUT_MCMP (rh) */
#define RBA_REG_CCU60_MCMOUT_MCMP_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_MCMOUT_MCMP_LEN                                      RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU60_MCMOUT_R (rh) */
#define RBA_REG_CCU60_MCMOUT_R_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_MCMOUT_R_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCMOUT_EXPH (rh) */
#define RBA_REG_CCU60_MCMOUT_EXPH_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_MCMOUT_EXPH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_MCMOUT_CURH (rh) */
#define RBA_REG_CCU60_MCMOUT_CURH_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU60_MCMOUT_CURH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_MCMCTR_SWSEL (rw) */
#define RBA_REG_CCU60_MCMCTR_SWSEL_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_MCMCTR_SWSEL_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU60_MCMCTR_SWSYN (rw) */
#define RBA_REG_CCU60_MCMCTR_SWSYN_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_MCMCTR_SWSYN_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_MCMCTR_STE12U (rw) */
#define RBA_REG_CCU60_MCMCTR_STE12U_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_MCMCTR_STE12U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCMCTR_STE12D (rw) */
#define RBA_REG_CCU60_MCMCTR_STE12D_POS                                    RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_MCMCTR_STE12D_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_MCMCTR_STE13U (rw) */
#define RBA_REG_CCU60_MCMCTR_STE13U_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_MCMCTR_STE13U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_LBE (rwh) */
#define RBA_REG_CCU60_IMON_LBE_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_IMON_LBE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_CCPOS0I (rwh) */
#define RBA_REG_CCU60_IMON_CCPOS0I_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_IMON_CCPOS0I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_CCPOS1I (rwh) */
#define RBA_REG_CCU60_IMON_CCPOS1I_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_IMON_CCPOS1I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_CCPOS2I (rwh) */
#define RBA_REG_CCU60_IMON_CCPOS2I_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_IMON_CCPOS2I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_CC60INI (rwh) */
#define RBA_REG_CCU60_IMON_CC60INI_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_IMON_CC60INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_CC61INI (rwh) */
#define RBA_REG_CCU60_IMON_CC61INI_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_IMON_CC61INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_CC62INI (rwh) */
#define RBA_REG_CCU60_IMON_CC62INI_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_IMON_CC62INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_CTRAPI (rwh) */
#define RBA_REG_CCU60_IMON_CTRAPI_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_IMON_CTRAPI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_T12HRI (rwh) */
#define RBA_REG_CCU60_IMON_T12HRI_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_IMON_T12HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IMON_T13HRI (rwh) */
#define RBA_REG_CCU60_IMON_T13HRI_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_IMON_T13HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_CCPOS0EN (rw) */
#define RBA_REG_CCU60_LI_CCPOS0EN_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_LI_CCPOS0EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_CCPOS1EN (rw) */
#define RBA_REG_CCU60_LI_CCPOS1EN_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_LI_CCPOS1EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_CCPOS2EN (rw) */
#define RBA_REG_CCU60_LI_CCPOS2EN_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_LI_CCPOS2EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_CC60INEN (rw) */
#define RBA_REG_CCU60_LI_CC60INEN_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_LI_CC60INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_CC61INEN (rw) */
#define RBA_REG_CCU60_LI_CC61INEN_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_LI_CC61INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_CC62INEN (rw) */
#define RBA_REG_CCU60_LI_CC62INEN_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_LI_CC62INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_CTRAPEN (rw) */
#define RBA_REG_CCU60_LI_CTRAPEN_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_LI_CTRAPEN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_T12HREN (rw) */
#define RBA_REG_CCU60_LI_T12HREN_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_LI_T12HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_T13HREN (rw) */
#define RBA_REG_CCU60_LI_T13HREN_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_LI_T13HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_LBEEN (rw) */
#define RBA_REG_CCU60_LI_LBEEN_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_LI_LBEEN_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_LI_INPLBE (rw) */
#define RBA_REG_CCU60_LI_INPLBE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_LI_INPLBE_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_IS_ICC60R (rh) */
#define RBA_REG_CCU60_IS_ICC60R_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_IS_ICC60R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_ICC61R (rh) */
#define RBA_REG_CCU60_IS_ICC61R_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_IS_ICC61R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_ICC62R (rh) */
#define RBA_REG_CCU60_IS_ICC62R_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_IS_ICC62R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_ICC60F (rh) */
#define RBA_REG_CCU60_IS_ICC60F_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_IS_ICC60F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_ICC61F (rh) */
#define RBA_REG_CCU60_IS_ICC61F_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_IS_ICC61F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_ICC62F (rh) */
#define RBA_REG_CCU60_IS_ICC62F_POS                                        RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_IS_ICC62F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_T12OM (rh) */
#define RBA_REG_CCU60_IS_T12OM_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_IS_T12OM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_T12PM (rh) */
#define RBA_REG_CCU60_IS_T12PM_POS                                         RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_IS_T12PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_T13CM (rh) */
#define RBA_REG_CCU60_IS_T13CM_POS                                         RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_IS_T13CM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_T13PM (rh) */
#define RBA_REG_CCU60_IS_T13PM_POS                                         RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_IS_T13PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_TRPF (rh) */
#define RBA_REG_CCU60_IS_TRPF_POS                                          RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_IS_TRPF_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_TRPS (rh) */
#define RBA_REG_CCU60_IS_TRPS_POS                                          RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU60_IS_TRPS_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_CHE (rh) */
#define RBA_REG_CCU60_IS_CHE_POS                                           RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_IS_CHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_WHE (rh) */
#define RBA_REG_CCU60_IS_WHE_POS                                           RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_IS_WHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_IDLE (rh) */
#define RBA_REG_CCU60_IS_IDLE_POS                                          RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_IS_IDLE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IS_STR (rh) */
#define RBA_REG_CCU60_IS_STR_POS                                           RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_IS_STR_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SCC60R (w) */
#define RBA_REG_CCU60_ISS_SCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_ISS_SCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SCC61R (w) */
#define RBA_REG_CCU60_ISS_SCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_ISS_SCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SCC62R (w) */
#define RBA_REG_CCU60_ISS_SCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_ISS_SCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SCC60F (w) */
#define RBA_REG_CCU60_ISS_SCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_ISS_SCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SCC61F (w) */
#define RBA_REG_CCU60_ISS_SCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_ISS_SCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SCC62F (w) */
#define RBA_REG_CCU60_ISS_SCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_ISS_SCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_ST12OM (w) */
#define RBA_REG_CCU60_ISS_ST12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_ISS_ST12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_ST12PM (w) */
#define RBA_REG_CCU60_ISS_ST12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_ISS_ST12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_ST13CM (w) */
#define RBA_REG_CCU60_ISS_ST13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_ISS_ST13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_ST13PM (w) */
#define RBA_REG_CCU60_ISS_ST13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_ISS_ST13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_STRPF (w) */
#define RBA_REG_CCU60_ISS_STRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_ISS_STRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SWHC (w) */
#define RBA_REG_CCU60_ISS_SWHC_POS                                         RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU60_ISS_SWHC_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SCHE (w) */
#define RBA_REG_CCU60_ISS_SCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_ISS_SCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SWHE (w) */
#define RBA_REG_CCU60_ISS_SWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_ISS_SWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SIDLE (w) */
#define RBA_REG_CCU60_ISS_SIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_ISS_SIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISS_SSTR (w) */
#define RBA_REG_CCU60_ISS_SSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_ISS_SSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RCC60R (w) */
#define RBA_REG_CCU60_ISR_RCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_ISR_RCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RCC61R (w) */
#define RBA_REG_CCU60_ISR_RCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_ISR_RCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RCC62R (w) */
#define RBA_REG_CCU60_ISR_RCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_ISR_RCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RCC60F (w) */
#define RBA_REG_CCU60_ISR_RCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_ISR_RCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RCC61F (w) */
#define RBA_REG_CCU60_ISR_RCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_ISR_RCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RCC62F (w) */
#define RBA_REG_CCU60_ISR_RCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_ISR_RCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RT12OM (w) */
#define RBA_REG_CCU60_ISR_RT12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_ISR_RT12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RT12PM (w) */
#define RBA_REG_CCU60_ISR_RT12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_ISR_RT12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RT13CM (w) */
#define RBA_REG_CCU60_ISR_RT13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_ISR_RT13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RT13PM (w) */
#define RBA_REG_CCU60_ISR_RT13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_ISR_RT13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RTRPF (w) */
#define RBA_REG_CCU60_ISR_RTRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_ISR_RTRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RCHE (w) */
#define RBA_REG_CCU60_ISR_RCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_ISR_RCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RWHE (w) */
#define RBA_REG_CCU60_ISR_RWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_ISR_RWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RIDLE (w) */
#define RBA_REG_CCU60_ISR_RIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_ISR_RIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ISR_RSTR (w) */
#define RBA_REG_CCU60_ISR_RSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_ISR_RSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_INP_INPCC60 (rw) */
#define RBA_REG_CCU60_INP_INPCC60_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_INP_INPCC60_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_INP_INPCC61 (rw) */
#define RBA_REG_CCU60_INP_INPCC61_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_INP_INPCC61_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_INP_INPCC62 (rw) */
#define RBA_REG_CCU60_INP_INPCC62_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_INP_INPCC62_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_INP_INPCHE (rw) */
#define RBA_REG_CCU60_INP_INPCHE_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_INP_INPCHE_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_INP_INPERR (rw) */
#define RBA_REG_CCU60_INP_INPERR_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_INP_INPERR_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_INP_INPT12 (rw) */
#define RBA_REG_CCU60_INP_INPT12_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_INP_INPT12_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_INP_INPT13 (rw) */
#define RBA_REG_CCU60_INP_INPT13_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_INP_INPT13_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_IEN_ENCC60R (rw) */
#define RBA_REG_CCU60_IEN_ENCC60R_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_IEN_ENCC60R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENCC61R (rw) */
#define RBA_REG_CCU60_IEN_ENCC61R_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_IEN_ENCC61R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENCC62R (rw) */
#define RBA_REG_CCU60_IEN_ENCC62R_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_IEN_ENCC62R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENCC60F (rw) */
#define RBA_REG_CCU60_IEN_ENCC60F_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_IEN_ENCC60F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENCC61F (rw) */
#define RBA_REG_CCU60_IEN_ENCC61F_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_IEN_ENCC61F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENCC62F (rw) */
#define RBA_REG_CCU60_IEN_ENCC62F_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_IEN_ENCC62F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENT12OM (rw) */
#define RBA_REG_CCU60_IEN_ENT12OM_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_IEN_ENT12OM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENT12PM (rw) */
#define RBA_REG_CCU60_IEN_ENT12PM_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_IEN_ENT12PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENT13CM (rw) */
#define RBA_REG_CCU60_IEN_ENT13CM_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_IEN_ENT13CM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENT13PM (rw) */
#define RBA_REG_CCU60_IEN_ENT13PM_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_IEN_ENT13PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENTRPF (rw) */
#define RBA_REG_CCU60_IEN_ENTRPF_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_IEN_ENTRPF_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENCHE (rw) */
#define RBA_REG_CCU60_IEN_ENCHE_POS                                        RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_IEN_ENCHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENWHE (rw) */
#define RBA_REG_CCU60_IEN_ENWHE_POS                                        RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_IEN_ENWHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENIDLE (rw) */
#define RBA_REG_CCU60_IEN_ENIDLE_POS                                       RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_IEN_ENIDLE_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_IEN_ENSTR (rw) */
#define RBA_REG_CCU60_IEN_ENSTR_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_IEN_ENSTR_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_OCS_TGS (rw) */
#define RBA_REG_CCU60_OCS_TGS_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_OCS_TGS_LEN                                          RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU60_OCS_TGB (rw) */
#define RBA_REG_CCU60_OCS_TGB_POS                                          RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_OCS_TGB_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_OCS_TG_P (w) */
#define RBA_REG_CCU60_OCS_TG_P_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_OCS_TG_P_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_OCS_SUS (rw) */
#define RBA_REG_CCU60_OCS_SUS_POS                                          RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU60_OCS_SUS_LEN                                          RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU60_OCS_SUS_P (w) */
#define RBA_REG_CCU60_OCS_SUS_P_POS                                        RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU60_OCS_SUS_P_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_OCS_SUSSTA (rh) */
#define RBA_REG_CCU60_OCS_SUSSTA_POS                                       RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU60_OCS_SUSSTA_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KRSTCLR_CLR (w) */
#define RBA_REG_CCU60_KRSTCLR_CLR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_KRSTCLR_CLR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KRST1_RST (rwh) */
#define RBA_REG_CCU60_KRST1_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_KRST1_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KRST0_RST (rwh) */
#define RBA_REG_CCU60_KRST0_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_KRST0_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_KRST0_RSTSTAT (rh) */
#define RBA_REG_CCU60_KRST0_RSTSTAT_POS                                    RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_KRST0_RSTSTAT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN0 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN0_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU60_ACCEN0_EN0_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN1 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN1_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU60_ACCEN0_EN1_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN2 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN2_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU60_ACCEN0_EN2_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN3 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN3_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU60_ACCEN0_EN3_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN4 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN4_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU60_ACCEN0_EN4_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN5 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN5_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU60_ACCEN0_EN5_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN6 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN6_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU60_ACCEN0_EN6_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN7 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN7_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU60_ACCEN0_EN7_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN8 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN8_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU60_ACCEN0_EN8_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN9 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN9_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU60_ACCEN0_EN9_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN10 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN10_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU60_ACCEN0_EN10_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN11 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN11_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU60_ACCEN0_EN11_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN12 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN12_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU60_ACCEN0_EN12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN13 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU60_ACCEN0_EN13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN14 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN14_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU60_ACCEN0_EN14_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN15 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN15_POS                                      RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU60_ACCEN0_EN15_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN16 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN16_POS                                      RBA_REG_CCU6_UL(16)
#define RBA_REG_CCU60_ACCEN0_EN16_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN17 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN17_POS                                      RBA_REG_CCU6_UL(17)
#define RBA_REG_CCU60_ACCEN0_EN17_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN18 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN18_POS                                      RBA_REG_CCU6_UL(18)
#define RBA_REG_CCU60_ACCEN0_EN18_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN19 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN19_POS                                      RBA_REG_CCU6_UL(19)
#define RBA_REG_CCU60_ACCEN0_EN19_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN20 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN20_POS                                      RBA_REG_CCU6_UL(20)
#define RBA_REG_CCU60_ACCEN0_EN20_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN21 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN21_POS                                      RBA_REG_CCU6_UL(21)
#define RBA_REG_CCU60_ACCEN0_EN21_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN22 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN22_POS                                      RBA_REG_CCU6_UL(22)
#define RBA_REG_CCU60_ACCEN0_EN22_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN23 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN23_POS                                      RBA_REG_CCU6_UL(23)
#define RBA_REG_CCU60_ACCEN0_EN23_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN24 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN24_POS                                      RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU60_ACCEN0_EN24_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN25 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN25_POS                                      RBA_REG_CCU6_UL(25)
#define RBA_REG_CCU60_ACCEN0_EN25_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN26 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN26_POS                                      RBA_REG_CCU6_UL(26)
#define RBA_REG_CCU60_ACCEN0_EN26_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN27 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN27_POS                                      RBA_REG_CCU6_UL(27)
#define RBA_REG_CCU60_ACCEN0_EN27_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN28 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN28_POS                                      RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU60_ACCEN0_EN28_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN29 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN29_POS                                      RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU60_ACCEN0_EN29_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN30 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN30_POS                                      RBA_REG_CCU6_UL(30)
#define RBA_REG_CCU60_ACCEN0_EN30_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU60_ACCEN0_EN31 (rw) */
#define RBA_REG_CCU60_ACCEN0_EN31_POS                                      RBA_REG_CCU6_UL(31)
#define RBA_REG_CCU60_ACCEN0_EN31_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CLC_DISR (rw) */
#define RBA_REG_CCU61_CLC_DISR_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CLC_DISR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CLC_DISS (rh) */
#define RBA_REG_CCU61_CLC_DISS_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_CLC_DISS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CLC_EDIS (rw) */
#define RBA_REG_CCU61_CLC_EDIS_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_CLC_EDIS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCFG_T12 (rw) */
#define RBA_REG_CCU61_MCFG_T12_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_MCFG_T12_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCFG_T13 (rw) */
#define RBA_REG_CCU61_MCFG_T13_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_MCFG_T13_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCFG_MCM (rw) */
#define RBA_REG_CCU61_MCFG_MCM_POS                                         RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_MCFG_MCM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCFG_WREN (rw) */
#define RBA_REG_CCU61_MCFG_WREN_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_MCFG_WREN_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ID_MODREV (r) */
#define RBA_REG_CCU61_ID_MODREV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_ID_MODREV_LEN                                        RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU61_ID_MODNUMBER (r) */
#define RBA_REG_CCU61_ID_MODNUMBER_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_ID_MODNUMBER_LEN                                     RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU61_PISEL0_ISCC60 (rw) */
#define RBA_REG_CCU61_PISEL0_ISCC60_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_PISEL0_ISCC60_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL0_ISCC61 (rw) */
#define RBA_REG_CCU61_PISEL0_ISCC61_POS                                    RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_PISEL0_ISCC61_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL0_ISCC62 (rw) */
#define RBA_REG_CCU61_PISEL0_ISCC62_POS                                    RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_PISEL0_ISCC62_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL0_ISTRP (rw) */
#define RBA_REG_CCU61_PISEL0_ISTRP_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_PISEL0_ISTRP_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL0_ISPOS0 (rw) */
#define RBA_REG_CCU61_PISEL0_ISPOS0_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_PISEL0_ISPOS0_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL0_ISPOS1 (rw) */
#define RBA_REG_CCU61_PISEL0_ISPOS1_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_PISEL0_ISPOS1_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL0_ISPOS2 (rw) */
#define RBA_REG_CCU61_PISEL0_ISPOS2_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_PISEL0_ISPOS2_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL0_IST12HR (rw) */
#define RBA_REG_CCU61_PISEL0_IST12HR_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_PISEL0_IST12HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL2_IST13HR (rw) */
#define RBA_REG_CCU61_PISEL2_IST13HR_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_PISEL2_IST13HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL2_ISCNT12 (rw) */
#define RBA_REG_CCU61_PISEL2_ISCNT12_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_PISEL2_ISCNT12_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL2_ISCNT13 (rw) */
#define RBA_REG_CCU61_PISEL2_ISCNT13_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_PISEL2_ISCNT13_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_PISEL2_T12EXT (rw) */
#define RBA_REG_CCU61_PISEL2_T12EXT_POS                                    RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_PISEL2_T12EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_PISEL2_T13EXT (rw) */
#define RBA_REG_CCU61_PISEL2_T13EXT_POS                                    RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_PISEL2_T13EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KSCSR_SB0 (rw) */
#define RBA_REG_CCU61_KSCSR_SB0_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_KSCSR_SB0_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KSCSR_SB1 (rw) */
#define RBA_REG_CCU61_KSCSR_SB1_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_KSCSR_SB1_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KSCSR_SB2 (rw) */
#define RBA_REG_CCU61_KSCSR_SB2_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_KSCSR_SB2_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KSCSR_SB3 (rw) */
#define RBA_REG_CCU61_KSCSR_SB3_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_KSCSR_SB3_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_T12_T12CV (rwh) */
#define RBA_REG_CCU61_T12_T12CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_T12_T12CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_T12PR_T12PV (rwh) */
#define RBA_REG_CCU61_T12PR_T12PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_T12PR_T12PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_T12DTC_DTM (rw) */
#define RBA_REG_CCU61_T12DTC_DTM_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_T12DTC_DTM_LEN                                       RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU61_T12DTC_DTE2 (rw) */
#define RBA_REG_CCU61_T12DTC_DTE2_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_T12DTC_DTE2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_T12DTC_DTE1 (rw) */
#define RBA_REG_CCU61_T12DTC_DTE1_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_T12DTC_DTE1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_T12DTC_DTE0 (rw) */
#define RBA_REG_CCU61_T12DTC_DTE0_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_T12DTC_DTE0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_T12DTC_DTR2 (rh) */
#define RBA_REG_CCU61_T12DTC_DTR2_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_T12DTC_DTR2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_T12DTC_DTR1 (rh) */
#define RBA_REG_CCU61_T12DTC_DTR1_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_T12DTC_DTR1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_T12DTC_DTR0 (rh) */
#define RBA_REG_CCU61_T12DTC_DTR0_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_T12DTC_DTR0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CC60R_CCV (rh) */
#define RBA_REG_CCU61_CC60R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC60R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CC61R_CCV (rh) */
#define RBA_REG_CCU61_CC61R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC61R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CC62R_CCV (rh) */
#define RBA_REG_CCU61_CC62R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC62R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CC60SR_CCS (rwh) */
#define RBA_REG_CCU61_CC60SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC60SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CC61SR_CCS (rwh) */
#define RBA_REG_CCU61_CC61SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC61SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CC62SR_CCS (rwh) */
#define RBA_REG_CCU61_CC62SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC62SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_T13_T13CV (rwh) */
#define RBA_REG_CCU61_T13_T13CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_T13_T13CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_T13PR_T13PV (rwh) */
#define RBA_REG_CCU61_T13PR_T13PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_T13PR_T13PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CC63R_CCV (rh) */
#define RBA_REG_CCU61_CC63R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC63R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CC63SR_CCS (rw) */
#define RBA_REG_CCU61_CC63SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CC63SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU61_CMPSTAT_CC60ST (rh) */
#define RBA_REG_CCU61_CMPSTAT_CC60ST_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CMPSTAT_CC60ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CC61ST (rh) */
#define RBA_REG_CCU61_CMPSTAT_CC61ST_POS                                   RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_CMPSTAT_CC61ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CC62ST (rh) */
#define RBA_REG_CCU61_CMPSTAT_CC62ST_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_CMPSTAT_CC62ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CC63ST (rh) */
#define RBA_REG_CCU61_CMPSTAT_CC63ST_POS                                   RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_CMPSTAT_CC63ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CCPOS60 (rh) */
#define RBA_REG_CCU61_CMPSTAT_CCPOS60_POS                                  RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_CMPSTAT_CCPOS60_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CCPOS61 (rh) */
#define RBA_REG_CCU61_CMPSTAT_CCPOS61_POS                                  RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_CMPSTAT_CCPOS61_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CCPOS62 (rh) */
#define RBA_REG_CCU61_CMPSTAT_CCPOS62_POS                                  RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_CMPSTAT_CCPOS62_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CC60PS (rwh) */
#define RBA_REG_CCU61_CMPSTAT_CC60PS_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_CMPSTAT_CC60PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CC61PS (rwh) */
#define RBA_REG_CCU61_CMPSTAT_CC61PS_POS                                   RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_CMPSTAT_CC61PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_CC62PS (rwh) */
#define RBA_REG_CCU61_CMPSTAT_CC62PS_POS                                   RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_CMPSTAT_CC62PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_COUT60PS (rwh) */
#define RBA_REG_CCU61_CMPSTAT_COUT60PS_POS                                 RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_CMPSTAT_COUT60PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_COUT61PS (rwh) */
#define RBA_REG_CCU61_CMPSTAT_COUT61PS_POS                                 RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU61_CMPSTAT_COUT61PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_COUT62PS (rwh) */
#define RBA_REG_CCU61_CMPSTAT_COUT62PS_POS                                 RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_CMPSTAT_COUT62PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_COUT63PS (rwh) */
#define RBA_REG_CCU61_CMPSTAT_COUT63PS_POS                                 RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_CMPSTAT_COUT63PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPSTAT_T13IM (rwh) */
#define RBA_REG_CCU61_CMPSTAT_T13IM_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_CMPSTAT_T13IM_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC60S (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC60S_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_CMPMODIF_MCC60S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC61S (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC61S_POS                                  RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_CMPMODIF_MCC61S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC62S (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC62S_POS                                  RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_CMPMODIF_MCC62S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC63S (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC63S_POS                                  RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_CMPMODIF_MCC63S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC60R (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC60R_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_CMPMODIF_MCC60R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC61R (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC61R_POS                                  RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_CMPMODIF_MCC61R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC62R (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC62R_POS                                  RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_CMPMODIF_MCC62R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_CMPMODIF_MCC63R (w) */
#define RBA_REG_CCU61_CMPMODIF_MCC63R_POS                                  RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_CMPMODIF_MCC63R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_T12MSEL_MSEL60 (rw) */
#define RBA_REG_CCU61_T12MSEL_MSEL60_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_T12MSEL_MSEL60_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU61_T12MSEL_MSEL61 (rw) */
#define RBA_REG_CCU61_T12MSEL_MSEL61_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_T12MSEL_MSEL61_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU61_T12MSEL_MSEL62 (rw) */
#define RBA_REG_CCU61_T12MSEL_MSEL62_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_T12MSEL_MSEL62_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU61_T12MSEL_HSYNC (rw) */
#define RBA_REG_CCU61_T12MSEL_HSYNC_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_T12MSEL_HSYNC_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_T12MSEL_DBYP (rw) */
#define RBA_REG_CCU61_T12MSEL_DBYP_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_T12MSEL_DBYP_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_T12CLK (rw) */
#define RBA_REG_CCU61_TCTR0_T12CLK_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_TCTR0_T12CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_TCTR0_T12PRE (rw) */
#define RBA_REG_CCU61_TCTR0_T12PRE_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_TCTR0_T12PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_T12R (rh) */
#define RBA_REG_CCU61_TCTR0_T12R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_TCTR0_T12R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_STE12 (rh) */
#define RBA_REG_CCU61_TCTR0_STE12_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_TCTR0_STE12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_CDIR (rh) */
#define RBA_REG_CCU61_TCTR0_CDIR_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_TCTR0_CDIR_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_CTM (rw) */
#define RBA_REG_CCU61_TCTR0_CTM_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_TCTR0_CTM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_T13CLK (rw) */
#define RBA_REG_CCU61_TCTR0_T13CLK_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_TCTR0_T13CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_TCTR0_T13PRE (rw) */
#define RBA_REG_CCU61_TCTR0_T13PRE_POS                                     RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU61_TCTR0_T13PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_T13R (rh) */
#define RBA_REG_CCU61_TCTR0_T13R_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_TCTR0_T13R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR0_STE13 (rh) */
#define RBA_REG_CCU61_TCTR0_STE13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_TCTR0_STE13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR2_T12SSC (rw) */
#define RBA_REG_CCU61_TCTR2_T12SSC_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_TCTR2_T12SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR2_T13SSC (rw) */
#define RBA_REG_CCU61_TCTR2_T13SSC_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_TCTR2_T13SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR2_T13TEC (rw) */
#define RBA_REG_CCU61_TCTR2_T13TEC_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_TCTR2_T13TEC_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_TCTR2_T13TED (rw) */
#define RBA_REG_CCU61_TCTR2_T13TED_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_TCTR2_T13TED_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_TCTR2_T12RSEL (rw) */
#define RBA_REG_CCU61_TCTR2_T12RSEL_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_TCTR2_T12RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_TCTR2_T13RSEL (rw) */
#define RBA_REG_CCU61_TCTR2_T13RSEL_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_TCTR2_T13RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_TCTR4_T12RR (w) */
#define RBA_REG_CCU61_TCTR4_T12RR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_TCTR4_T12RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T12RS (w) */
#define RBA_REG_CCU61_TCTR4_T12RS_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_TCTR4_T12RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T12RES (w) */
#define RBA_REG_CCU61_TCTR4_T12RES_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_TCTR4_T12RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_DTRES (w) */
#define RBA_REG_CCU61_TCTR4_DTRES_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_TCTR4_DTRES_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T12CNT (w) */
#define RBA_REG_CCU61_TCTR4_T12CNT_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_TCTR4_T12CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T12STR (w) */
#define RBA_REG_CCU61_TCTR4_T12STR_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_TCTR4_T12STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T12STD (w) */
#define RBA_REG_CCU61_TCTR4_T12STD_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_TCTR4_T12STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T13RR (w) */
#define RBA_REG_CCU61_TCTR4_T13RR_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_TCTR4_T13RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T13RS (w) */
#define RBA_REG_CCU61_TCTR4_T13RS_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_TCTR4_T13RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T13RES (w) */
#define RBA_REG_CCU61_TCTR4_T13RES_POS                                     RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_TCTR4_T13RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T13CNT (w) */
#define RBA_REG_CCU61_TCTR4_T13CNT_POS                                     RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_TCTR4_T13CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T13STR (w) */
#define RBA_REG_CCU61_TCTR4_T13STR_POS                                     RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_TCTR4_T13STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TCTR4_T13STD (w) */
#define RBA_REG_CCU61_TCTR4_T13STD_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_TCTR4_T13STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MODCTR_T12MODEN (rw) */
#define RBA_REG_CCU61_MODCTR_T12MODEN_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_MODCTR_T12MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU61_MODCTR_MCMEN (rw) */
#define RBA_REG_CCU61_MODCTR_MCMEN_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_MODCTR_MCMEN_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MODCTR_T13MODEN (rw) */
#define RBA_REG_CCU61_MODCTR_T13MODEN_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_MODCTR_T13MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU61_MODCTR_ECT13O (rw) */
#define RBA_REG_CCU61_MODCTR_ECT13O_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_MODCTR_ECT13O_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TRPCTR_TRPM1 (rw) */
#define RBA_REG_CCU61_TRPCTR_TRPM1_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_TRPCTR_TRPM1_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TRPCTR_TRPM0 (rw) */
#define RBA_REG_CCU61_TRPCTR_TRPM0_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_TRPCTR_TRPM0_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TRPCTR_TRPM2 (rw) */
#define RBA_REG_CCU61_TRPCTR_TRPM2_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_TRPCTR_TRPM2_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TRPCTR_TRPEN (rw) */
#define RBA_REG_CCU61_TRPCTR_TRPEN_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_TRPCTR_TRPEN_LEN                                     RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU61_TRPCTR_TRPEN13 (rw) */
#define RBA_REG_CCU61_TRPCTR_TRPEN13_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_TRPCTR_TRPEN13_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_TRPCTR_TRPPEN (rw) */
#define RBA_REG_CCU61_TRPCTR_TRPPEN_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_TRPCTR_TRPPEN_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_PSLR_PSL (rwh) */
#define RBA_REG_CCU61_PSLR_PSL_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_PSLR_PSL_LEN                                         RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU61_PSLR_PSL63 (rwh) */
#define RBA_REG_CCU61_PSLR_PSL63_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_PSLR_PSL63_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCMOUTS_MCMPS (rw) */
#define RBA_REG_CCU61_MCMOUTS_MCMPS_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_MCMOUTS_MCMPS_LEN                                    RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU61_MCMOUTS_STRMCM (w) */
#define RBA_REG_CCU61_MCMOUTS_STRMCM_POS                                   RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_MCMOUTS_STRMCM_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCMOUTS_EXPHS (rw) */
#define RBA_REG_CCU61_MCMOUTS_EXPHS_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_MCMOUTS_EXPHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_MCMOUTS_CURHS (rw) */
#define RBA_REG_CCU61_MCMOUTS_CURHS_POS                                    RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU61_MCMOUTS_CURHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_MCMOUTS_STRHP (w) */
#define RBA_REG_CCU61_MCMOUTS_STRHP_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_MCMOUTS_STRHP_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCMOUT_MCMP (rh) */
#define RBA_REG_CCU61_MCMOUT_MCMP_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_MCMOUT_MCMP_LEN                                      RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU61_MCMOUT_R (rh) */
#define RBA_REG_CCU61_MCMOUT_R_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_MCMOUT_R_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCMOUT_EXPH (rh) */
#define RBA_REG_CCU61_MCMOUT_EXPH_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_MCMOUT_EXPH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_MCMOUT_CURH (rh) */
#define RBA_REG_CCU61_MCMOUT_CURH_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU61_MCMOUT_CURH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_MCMCTR_SWSEL (rw) */
#define RBA_REG_CCU61_MCMCTR_SWSEL_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_MCMCTR_SWSEL_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU61_MCMCTR_SWSYN (rw) */
#define RBA_REG_CCU61_MCMCTR_SWSYN_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_MCMCTR_SWSYN_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_MCMCTR_STE12U (rw) */
#define RBA_REG_CCU61_MCMCTR_STE12U_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_MCMCTR_STE12U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCMCTR_STE12D (rw) */
#define RBA_REG_CCU61_MCMCTR_STE12D_POS                                    RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_MCMCTR_STE12D_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_MCMCTR_STE13U (rw) */
#define RBA_REG_CCU61_MCMCTR_STE13U_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_MCMCTR_STE13U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_LBE (rwh) */
#define RBA_REG_CCU61_IMON_LBE_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_IMON_LBE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_CCPOS0I (rwh) */
#define RBA_REG_CCU61_IMON_CCPOS0I_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_IMON_CCPOS0I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_CCPOS1I (rwh) */
#define RBA_REG_CCU61_IMON_CCPOS1I_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_IMON_CCPOS1I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_CCPOS2I (rwh) */
#define RBA_REG_CCU61_IMON_CCPOS2I_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_IMON_CCPOS2I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_CC60INI (rwh) */
#define RBA_REG_CCU61_IMON_CC60INI_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_IMON_CC60INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_CC61INI (rwh) */
#define RBA_REG_CCU61_IMON_CC61INI_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_IMON_CC61INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_CC62INI (rwh) */
#define RBA_REG_CCU61_IMON_CC62INI_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_IMON_CC62INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_CTRAPI (rwh) */
#define RBA_REG_CCU61_IMON_CTRAPI_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_IMON_CTRAPI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_T12HRI (rwh) */
#define RBA_REG_CCU61_IMON_T12HRI_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_IMON_T12HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IMON_T13HRI (rwh) */
#define RBA_REG_CCU61_IMON_T13HRI_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_IMON_T13HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_CCPOS0EN (rw) */
#define RBA_REG_CCU61_LI_CCPOS0EN_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_LI_CCPOS0EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_CCPOS1EN (rw) */
#define RBA_REG_CCU61_LI_CCPOS1EN_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_LI_CCPOS1EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_CCPOS2EN (rw) */
#define RBA_REG_CCU61_LI_CCPOS2EN_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_LI_CCPOS2EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_CC60INEN (rw) */
#define RBA_REG_CCU61_LI_CC60INEN_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_LI_CC60INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_CC61INEN (rw) */
#define RBA_REG_CCU61_LI_CC61INEN_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_LI_CC61INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_CC62INEN (rw) */
#define RBA_REG_CCU61_LI_CC62INEN_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_LI_CC62INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_CTRAPEN (rw) */
#define RBA_REG_CCU61_LI_CTRAPEN_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_LI_CTRAPEN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_T12HREN (rw) */
#define RBA_REG_CCU61_LI_T12HREN_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_LI_T12HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_T13HREN (rw) */
#define RBA_REG_CCU61_LI_T13HREN_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_LI_T13HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_LBEEN (rw) */
#define RBA_REG_CCU61_LI_LBEEN_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_LI_LBEEN_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_LI_INPLBE (rw) */
#define RBA_REG_CCU61_LI_INPLBE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_LI_INPLBE_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_IS_ICC60R (rh) */
#define RBA_REG_CCU61_IS_ICC60R_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_IS_ICC60R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_ICC61R (rh) */
#define RBA_REG_CCU61_IS_ICC61R_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_IS_ICC61R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_ICC62R (rh) */
#define RBA_REG_CCU61_IS_ICC62R_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_IS_ICC62R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_ICC60F (rh) */
#define RBA_REG_CCU61_IS_ICC60F_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_IS_ICC60F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_ICC61F (rh) */
#define RBA_REG_CCU61_IS_ICC61F_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_IS_ICC61F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_ICC62F (rh) */
#define RBA_REG_CCU61_IS_ICC62F_POS                                        RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_IS_ICC62F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_T12OM (rh) */
#define RBA_REG_CCU61_IS_T12OM_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_IS_T12OM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_T12PM (rh) */
#define RBA_REG_CCU61_IS_T12PM_POS                                         RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_IS_T12PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_T13CM (rh) */
#define RBA_REG_CCU61_IS_T13CM_POS                                         RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_IS_T13CM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_T13PM (rh) */
#define RBA_REG_CCU61_IS_T13PM_POS                                         RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_IS_T13PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_TRPF (rh) */
#define RBA_REG_CCU61_IS_TRPF_POS                                          RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_IS_TRPF_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_TRPS (rh) */
#define RBA_REG_CCU61_IS_TRPS_POS                                          RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU61_IS_TRPS_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_CHE (rh) */
#define RBA_REG_CCU61_IS_CHE_POS                                           RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_IS_CHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_WHE (rh) */
#define RBA_REG_CCU61_IS_WHE_POS                                           RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_IS_WHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_IDLE (rh) */
#define RBA_REG_CCU61_IS_IDLE_POS                                          RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_IS_IDLE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IS_STR (rh) */
#define RBA_REG_CCU61_IS_STR_POS                                           RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_IS_STR_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SCC60R (w) */
#define RBA_REG_CCU61_ISS_SCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_ISS_SCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SCC61R (w) */
#define RBA_REG_CCU61_ISS_SCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_ISS_SCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SCC62R (w) */
#define RBA_REG_CCU61_ISS_SCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_ISS_SCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SCC60F (w) */
#define RBA_REG_CCU61_ISS_SCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_ISS_SCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SCC61F (w) */
#define RBA_REG_CCU61_ISS_SCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_ISS_SCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SCC62F (w) */
#define RBA_REG_CCU61_ISS_SCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_ISS_SCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_ST12OM (w) */
#define RBA_REG_CCU61_ISS_ST12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_ISS_ST12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_ST12PM (w) */
#define RBA_REG_CCU61_ISS_ST12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_ISS_ST12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_ST13CM (w) */
#define RBA_REG_CCU61_ISS_ST13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_ISS_ST13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_ST13PM (w) */
#define RBA_REG_CCU61_ISS_ST13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_ISS_ST13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_STRPF (w) */
#define RBA_REG_CCU61_ISS_STRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_ISS_STRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SWHC (w) */
#define RBA_REG_CCU61_ISS_SWHC_POS                                         RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU61_ISS_SWHC_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SCHE (w) */
#define RBA_REG_CCU61_ISS_SCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_ISS_SCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SWHE (w) */
#define RBA_REG_CCU61_ISS_SWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_ISS_SWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SIDLE (w) */
#define RBA_REG_CCU61_ISS_SIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_ISS_SIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISS_SSTR (w) */
#define RBA_REG_CCU61_ISS_SSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_ISS_SSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RCC60R (w) */
#define RBA_REG_CCU61_ISR_RCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_ISR_RCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RCC61R (w) */
#define RBA_REG_CCU61_ISR_RCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_ISR_RCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RCC62R (w) */
#define RBA_REG_CCU61_ISR_RCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_ISR_RCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RCC60F (w) */
#define RBA_REG_CCU61_ISR_RCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_ISR_RCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RCC61F (w) */
#define RBA_REG_CCU61_ISR_RCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_ISR_RCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RCC62F (w) */
#define RBA_REG_CCU61_ISR_RCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_ISR_RCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RT12OM (w) */
#define RBA_REG_CCU61_ISR_RT12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_ISR_RT12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RT12PM (w) */
#define RBA_REG_CCU61_ISR_RT12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_ISR_RT12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RT13CM (w) */
#define RBA_REG_CCU61_ISR_RT13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_ISR_RT13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RT13PM (w) */
#define RBA_REG_CCU61_ISR_RT13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_ISR_RT13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RTRPF (w) */
#define RBA_REG_CCU61_ISR_RTRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_ISR_RTRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RCHE (w) */
#define RBA_REG_CCU61_ISR_RCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_ISR_RCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RWHE (w) */
#define RBA_REG_CCU61_ISR_RWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_ISR_RWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RIDLE (w) */
#define RBA_REG_CCU61_ISR_RIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_ISR_RIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ISR_RSTR (w) */
#define RBA_REG_CCU61_ISR_RSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_ISR_RSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_INP_INPCC60 (rw) */
#define RBA_REG_CCU61_INP_INPCC60_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_INP_INPCC60_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_INP_INPCC61 (rw) */
#define RBA_REG_CCU61_INP_INPCC61_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_INP_INPCC61_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_INP_INPCC62 (rw) */
#define RBA_REG_CCU61_INP_INPCC62_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_INP_INPCC62_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_INP_INPCHE (rw) */
#define RBA_REG_CCU61_INP_INPCHE_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_INP_INPCHE_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_INP_INPERR (rw) */
#define RBA_REG_CCU61_INP_INPERR_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_INP_INPERR_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_INP_INPT12 (rw) */
#define RBA_REG_CCU61_INP_INPT12_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_INP_INPT12_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_INP_INPT13 (rw) */
#define RBA_REG_CCU61_INP_INPT13_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_INP_INPT13_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_IEN_ENCC60R (rw) */
#define RBA_REG_CCU61_IEN_ENCC60R_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_IEN_ENCC60R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENCC61R (rw) */
#define RBA_REG_CCU61_IEN_ENCC61R_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_IEN_ENCC61R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENCC62R (rw) */
#define RBA_REG_CCU61_IEN_ENCC62R_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_IEN_ENCC62R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENCC60F (rw) */
#define RBA_REG_CCU61_IEN_ENCC60F_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_IEN_ENCC60F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENCC61F (rw) */
#define RBA_REG_CCU61_IEN_ENCC61F_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_IEN_ENCC61F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENCC62F (rw) */
#define RBA_REG_CCU61_IEN_ENCC62F_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_IEN_ENCC62F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENT12OM (rw) */
#define RBA_REG_CCU61_IEN_ENT12OM_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_IEN_ENT12OM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENT12PM (rw) */
#define RBA_REG_CCU61_IEN_ENT12PM_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_IEN_ENT12PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENT13CM (rw) */
#define RBA_REG_CCU61_IEN_ENT13CM_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_IEN_ENT13CM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENT13PM (rw) */
#define RBA_REG_CCU61_IEN_ENT13PM_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_IEN_ENT13PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENTRPF (rw) */
#define RBA_REG_CCU61_IEN_ENTRPF_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_IEN_ENTRPF_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENCHE (rw) */
#define RBA_REG_CCU61_IEN_ENCHE_POS                                        RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_IEN_ENCHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENWHE (rw) */
#define RBA_REG_CCU61_IEN_ENWHE_POS                                        RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_IEN_ENWHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENIDLE (rw) */
#define RBA_REG_CCU61_IEN_ENIDLE_POS                                       RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_IEN_ENIDLE_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_IEN_ENSTR (rw) */
#define RBA_REG_CCU61_IEN_ENSTR_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_IEN_ENSTR_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_OCS_TGS (rw) */
#define RBA_REG_CCU61_OCS_TGS_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_OCS_TGS_LEN                                          RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU61_OCS_TGB (rw) */
#define RBA_REG_CCU61_OCS_TGB_POS                                          RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_OCS_TGB_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_OCS_TG_P (w) */
#define RBA_REG_CCU61_OCS_TG_P_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_OCS_TG_P_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_OCS_SUS (rw) */
#define RBA_REG_CCU61_OCS_SUS_POS                                          RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU61_OCS_SUS_LEN                                          RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU61_OCS_SUS_P (w) */
#define RBA_REG_CCU61_OCS_SUS_P_POS                                        RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU61_OCS_SUS_P_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_OCS_SUSSTA (rh) */
#define RBA_REG_CCU61_OCS_SUSSTA_POS                                       RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU61_OCS_SUSSTA_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KRSTCLR_CLR (w) */
#define RBA_REG_CCU61_KRSTCLR_CLR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_KRSTCLR_CLR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KRST1_RST (rwh) */
#define RBA_REG_CCU61_KRST1_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_KRST1_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KRST0_RST (rwh) */
#define RBA_REG_CCU61_KRST0_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_KRST0_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_KRST0_RSTSTAT (rh) */
#define RBA_REG_CCU61_KRST0_RSTSTAT_POS                                    RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_KRST0_RSTSTAT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN0 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN0_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU61_ACCEN0_EN0_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN1 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN1_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU61_ACCEN0_EN1_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN2 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN2_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU61_ACCEN0_EN2_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN3 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN3_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU61_ACCEN0_EN3_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN4 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN4_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU61_ACCEN0_EN4_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN5 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN5_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU61_ACCEN0_EN5_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN6 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN6_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU61_ACCEN0_EN6_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN7 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN7_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU61_ACCEN0_EN7_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN8 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN8_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU61_ACCEN0_EN8_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN9 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN9_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU61_ACCEN0_EN9_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN10 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN10_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU61_ACCEN0_EN10_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN11 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN11_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU61_ACCEN0_EN11_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN12 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN12_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU61_ACCEN0_EN12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN13 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU61_ACCEN0_EN13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN14 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN14_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU61_ACCEN0_EN14_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN15 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN15_POS                                      RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU61_ACCEN0_EN15_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN16 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN16_POS                                      RBA_REG_CCU6_UL(16)
#define RBA_REG_CCU61_ACCEN0_EN16_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN17 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN17_POS                                      RBA_REG_CCU6_UL(17)
#define RBA_REG_CCU61_ACCEN0_EN17_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN18 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN18_POS                                      RBA_REG_CCU6_UL(18)
#define RBA_REG_CCU61_ACCEN0_EN18_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN19 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN19_POS                                      RBA_REG_CCU6_UL(19)
#define RBA_REG_CCU61_ACCEN0_EN19_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN20 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN20_POS                                      RBA_REG_CCU6_UL(20)
#define RBA_REG_CCU61_ACCEN0_EN20_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN21 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN21_POS                                      RBA_REG_CCU6_UL(21)
#define RBA_REG_CCU61_ACCEN0_EN21_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN22 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN22_POS                                      RBA_REG_CCU6_UL(22)
#define RBA_REG_CCU61_ACCEN0_EN22_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN23 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN23_POS                                      RBA_REG_CCU6_UL(23)
#define RBA_REG_CCU61_ACCEN0_EN23_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN24 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN24_POS                                      RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU61_ACCEN0_EN24_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN25 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN25_POS                                      RBA_REG_CCU6_UL(25)
#define RBA_REG_CCU61_ACCEN0_EN25_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN26 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN26_POS                                      RBA_REG_CCU6_UL(26)
#define RBA_REG_CCU61_ACCEN0_EN26_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN27 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN27_POS                                      RBA_REG_CCU6_UL(27)
#define RBA_REG_CCU61_ACCEN0_EN27_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN28 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN28_POS                                      RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU61_ACCEN0_EN28_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN29 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN29_POS                                      RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU61_ACCEN0_EN29_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN30 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN30_POS                                      RBA_REG_CCU6_UL(30)
#define RBA_REG_CCU61_ACCEN0_EN30_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU61_ACCEN0_EN31 (rw) */
#define RBA_REG_CCU61_ACCEN0_EN31_POS                                      RBA_REG_CCU6_UL(31)
#define RBA_REG_CCU61_ACCEN0_EN31_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CLC_DISR (rw) */
#define RBA_REG_CCU62_CLC_DISR_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CLC_DISR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CLC_DISS (rh) */
#define RBA_REG_CCU62_CLC_DISS_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_CLC_DISS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CLC_EDIS (rw) */
#define RBA_REG_CCU62_CLC_EDIS_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_CLC_EDIS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCFG_T12 (rw) */
#define RBA_REG_CCU62_MCFG_T12_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_MCFG_T12_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCFG_T13 (rw) */
#define RBA_REG_CCU62_MCFG_T13_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_MCFG_T13_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCFG_MCM (rw) */
#define RBA_REG_CCU62_MCFG_MCM_POS                                         RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_MCFG_MCM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCFG_WREN (rw) */
#define RBA_REG_CCU62_MCFG_WREN_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_MCFG_WREN_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ID_MODREV (r) */
#define RBA_REG_CCU62_ID_MODREV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_ID_MODREV_LEN                                        RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU62_ID_MODNUMBER (r) */
#define RBA_REG_CCU62_ID_MODNUMBER_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_ID_MODNUMBER_LEN                                     RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU62_MOSEL_TRIG0SEL (rw) */
#define RBA_REG_CCU62_MOSEL_TRIG0SEL_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_MOSEL_TRIG0SEL_LEN                                   RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_MOSEL_TRIG1SEL (rw) */
#define RBA_REG_CCU62_MOSEL_TRIG1SEL_POS                                   RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_MOSEL_TRIG1SEL_LEN                                   RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_MOSEL_TRIG2SEL (rw) */
#define RBA_REG_CCU62_MOSEL_TRIG2SEL_POS                                   RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_MOSEL_TRIG2SEL_LEN                                   RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_PISEL0_ISCC60 (rw) */
#define RBA_REG_CCU62_PISEL0_ISCC60_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_PISEL0_ISCC60_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL0_ISCC61 (rw) */
#define RBA_REG_CCU62_PISEL0_ISCC61_POS                                    RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_PISEL0_ISCC61_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL0_ISCC62 (rw) */
#define RBA_REG_CCU62_PISEL0_ISCC62_POS                                    RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_PISEL0_ISCC62_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL0_ISTRP (rw) */
#define RBA_REG_CCU62_PISEL0_ISTRP_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_PISEL0_ISTRP_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL0_ISPOS0 (rw) */
#define RBA_REG_CCU62_PISEL0_ISPOS0_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_PISEL0_ISPOS0_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL0_ISPOS1 (rw) */
#define RBA_REG_CCU62_PISEL0_ISPOS1_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_PISEL0_ISPOS1_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL0_ISPOS2 (rw) */
#define RBA_REG_CCU62_PISEL0_ISPOS2_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_PISEL0_ISPOS2_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL0_IST12HR (rw) */
#define RBA_REG_CCU62_PISEL0_IST12HR_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_PISEL0_IST12HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL2_IST13HR (rw) */
#define RBA_REG_CCU62_PISEL2_IST13HR_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_PISEL2_IST13HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL2_ISCNT12 (rw) */
#define RBA_REG_CCU62_PISEL2_ISCNT12_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_PISEL2_ISCNT12_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL2_ISCNT13 (rw) */
#define RBA_REG_CCU62_PISEL2_ISCNT13_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_PISEL2_ISCNT13_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_PISEL2_T12EXT (rw) */
#define RBA_REG_CCU62_PISEL2_T12EXT_POS                                    RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_PISEL2_T12EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_PISEL2_T13EXT (rw) */
#define RBA_REG_CCU62_PISEL2_T13EXT_POS                                    RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_PISEL2_T13EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KSCSR_SB0 (rw) */
#define RBA_REG_CCU62_KSCSR_SB0_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_KSCSR_SB0_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KSCSR_SB1 (rw) */
#define RBA_REG_CCU62_KSCSR_SB1_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_KSCSR_SB1_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KSCSR_SB2 (rw) */
#define RBA_REG_CCU62_KSCSR_SB2_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_KSCSR_SB2_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KSCSR_SB3 (rw) */
#define RBA_REG_CCU62_KSCSR_SB3_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_KSCSR_SB3_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_T12_T12CV (rwh) */
#define RBA_REG_CCU62_T12_T12CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_T12_T12CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_T12PR_T12PV (rwh) */
#define RBA_REG_CCU62_T12PR_T12PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_T12PR_T12PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_T12DTC_DTM (rw) */
#define RBA_REG_CCU62_T12DTC_DTM_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_T12DTC_DTM_LEN                                       RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU62_T12DTC_DTE2 (rw) */
#define RBA_REG_CCU62_T12DTC_DTE2_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_T12DTC_DTE2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_T12DTC_DTE1 (rw) */
#define RBA_REG_CCU62_T12DTC_DTE1_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_T12DTC_DTE1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_T12DTC_DTE0 (rw) */
#define RBA_REG_CCU62_T12DTC_DTE0_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_T12DTC_DTE0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_T12DTC_DTR2 (rh) */
#define RBA_REG_CCU62_T12DTC_DTR2_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_T12DTC_DTR2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_T12DTC_DTR1 (rh) */
#define RBA_REG_CCU62_T12DTC_DTR1_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_T12DTC_DTR1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_T12DTC_DTR0 (rh) */
#define RBA_REG_CCU62_T12DTC_DTR0_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_T12DTC_DTR0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CC60R_CCV (rh) */
#define RBA_REG_CCU62_CC60R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC60R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CC61R_CCV (rh) */
#define RBA_REG_CCU62_CC61R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC61R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CC62R_CCV (rh) */
#define RBA_REG_CCU62_CC62R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC62R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CC60SR_CCS (rwh) */
#define RBA_REG_CCU62_CC60SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC60SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CC61SR_CCS (rwh) */
#define RBA_REG_CCU62_CC61SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC61SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CC62SR_CCS (rwh) */
#define RBA_REG_CCU62_CC62SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC62SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_T13_T13CV (rwh) */
#define RBA_REG_CCU62_T13_T13CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_T13_T13CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_T13PR_T13PV (rwh) */
#define RBA_REG_CCU62_T13PR_T13PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_T13PR_T13PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CC63R_CCV (rh) */
#define RBA_REG_CCU62_CC63R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC63R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CC63SR_CCS (rw) */
#define RBA_REG_CCU62_CC63SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CC63SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU62_CMPSTAT_CC60ST (rh) */
#define RBA_REG_CCU62_CMPSTAT_CC60ST_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CMPSTAT_CC60ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CC61ST (rh) */
#define RBA_REG_CCU62_CMPSTAT_CC61ST_POS                                   RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_CMPSTAT_CC61ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CC62ST (rh) */
#define RBA_REG_CCU62_CMPSTAT_CC62ST_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_CMPSTAT_CC62ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CC63ST (rh) */
#define RBA_REG_CCU62_CMPSTAT_CC63ST_POS                                   RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_CMPSTAT_CC63ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CCPOS60 (rh) */
#define RBA_REG_CCU62_CMPSTAT_CCPOS60_POS                                  RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_CMPSTAT_CCPOS60_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CCPOS61 (rh) */
#define RBA_REG_CCU62_CMPSTAT_CCPOS61_POS                                  RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_CMPSTAT_CCPOS61_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CCPOS62 (rh) */
#define RBA_REG_CCU62_CMPSTAT_CCPOS62_POS                                  RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_CMPSTAT_CCPOS62_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CC60PS (rwh) */
#define RBA_REG_CCU62_CMPSTAT_CC60PS_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_CMPSTAT_CC60PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CC61PS (rwh) */
#define RBA_REG_CCU62_CMPSTAT_CC61PS_POS                                   RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_CMPSTAT_CC61PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_CC62PS (rwh) */
#define RBA_REG_CCU62_CMPSTAT_CC62PS_POS                                   RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_CMPSTAT_CC62PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_COUT60PS (rwh) */
#define RBA_REG_CCU62_CMPSTAT_COUT60PS_POS                                 RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_CMPSTAT_COUT60PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_COUT61PS (rwh) */
#define RBA_REG_CCU62_CMPSTAT_COUT61PS_POS                                 RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU62_CMPSTAT_COUT61PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_COUT62PS (rwh) */
#define RBA_REG_CCU62_CMPSTAT_COUT62PS_POS                                 RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_CMPSTAT_COUT62PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_COUT63PS (rwh) */
#define RBA_REG_CCU62_CMPSTAT_COUT63PS_POS                                 RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_CMPSTAT_COUT63PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPSTAT_T13IM (rwh) */
#define RBA_REG_CCU62_CMPSTAT_T13IM_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_CMPSTAT_T13IM_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC60S (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC60S_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_CMPMODIF_MCC60S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC61S (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC61S_POS                                  RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_CMPMODIF_MCC61S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC62S (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC62S_POS                                  RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_CMPMODIF_MCC62S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC63S (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC63S_POS                                  RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_CMPMODIF_MCC63S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC60R (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC60R_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_CMPMODIF_MCC60R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC61R (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC61R_POS                                  RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_CMPMODIF_MCC61R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC62R (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC62R_POS                                  RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_CMPMODIF_MCC62R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_CMPMODIF_MCC63R (w) */
#define RBA_REG_CCU62_CMPMODIF_MCC63R_POS                                  RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_CMPMODIF_MCC63R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_T12MSEL_MSEL60 (rw) */
#define RBA_REG_CCU62_T12MSEL_MSEL60_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_T12MSEL_MSEL60_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU62_T12MSEL_MSEL61 (rw) */
#define RBA_REG_CCU62_T12MSEL_MSEL61_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_T12MSEL_MSEL61_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU62_T12MSEL_MSEL62 (rw) */
#define RBA_REG_CCU62_T12MSEL_MSEL62_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_T12MSEL_MSEL62_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU62_T12MSEL_HSYNC (rw) */
#define RBA_REG_CCU62_T12MSEL_HSYNC_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_T12MSEL_HSYNC_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_T12MSEL_DBYP (rw) */
#define RBA_REG_CCU62_T12MSEL_DBYP_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_T12MSEL_DBYP_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_T12CLK (rw) */
#define RBA_REG_CCU62_TCTR0_T12CLK_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_TCTR0_T12CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_TCTR0_T12PRE (rw) */
#define RBA_REG_CCU62_TCTR0_T12PRE_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_TCTR0_T12PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_T12R (rh) */
#define RBA_REG_CCU62_TCTR0_T12R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_TCTR0_T12R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_STE12 (rh) */
#define RBA_REG_CCU62_TCTR0_STE12_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_TCTR0_STE12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_CDIR (rh) */
#define RBA_REG_CCU62_TCTR0_CDIR_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_TCTR0_CDIR_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_CTM (rw) */
#define RBA_REG_CCU62_TCTR0_CTM_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_TCTR0_CTM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_T13CLK (rw) */
#define RBA_REG_CCU62_TCTR0_T13CLK_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_TCTR0_T13CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_TCTR0_T13PRE (rw) */
#define RBA_REG_CCU62_TCTR0_T13PRE_POS                                     RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU62_TCTR0_T13PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_T13R (rh) */
#define RBA_REG_CCU62_TCTR0_T13R_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_TCTR0_T13R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR0_STE13 (rh) */
#define RBA_REG_CCU62_TCTR0_STE13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_TCTR0_STE13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR2_T12SSC (rw) */
#define RBA_REG_CCU62_TCTR2_T12SSC_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_TCTR2_T12SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR2_T13SSC (rw) */
#define RBA_REG_CCU62_TCTR2_T13SSC_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_TCTR2_T13SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR2_T13TEC (rw) */
#define RBA_REG_CCU62_TCTR2_T13TEC_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_TCTR2_T13TEC_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_TCTR2_T13TED (rw) */
#define RBA_REG_CCU62_TCTR2_T13TED_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_TCTR2_T13TED_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_TCTR2_T12RSEL (rw) */
#define RBA_REG_CCU62_TCTR2_T12RSEL_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_TCTR2_T12RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_TCTR2_T13RSEL (rw) */
#define RBA_REG_CCU62_TCTR2_T13RSEL_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_TCTR2_T13RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_TCTR4_T12RR (w) */
#define RBA_REG_CCU62_TCTR4_T12RR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_TCTR4_T12RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T12RS (w) */
#define RBA_REG_CCU62_TCTR4_T12RS_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_TCTR4_T12RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T12RES (w) */
#define RBA_REG_CCU62_TCTR4_T12RES_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_TCTR4_T12RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_DTRES (w) */
#define RBA_REG_CCU62_TCTR4_DTRES_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_TCTR4_DTRES_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T12CNT (w) */
#define RBA_REG_CCU62_TCTR4_T12CNT_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_TCTR4_T12CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T12STR (w) */
#define RBA_REG_CCU62_TCTR4_T12STR_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_TCTR4_T12STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T12STD (w) */
#define RBA_REG_CCU62_TCTR4_T12STD_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_TCTR4_T12STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T13RR (w) */
#define RBA_REG_CCU62_TCTR4_T13RR_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_TCTR4_T13RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T13RS (w) */
#define RBA_REG_CCU62_TCTR4_T13RS_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_TCTR4_T13RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T13RES (w) */
#define RBA_REG_CCU62_TCTR4_T13RES_POS                                     RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_TCTR4_T13RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T13CNT (w) */
#define RBA_REG_CCU62_TCTR4_T13CNT_POS                                     RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_TCTR4_T13CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T13STR (w) */
#define RBA_REG_CCU62_TCTR4_T13STR_POS                                     RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_TCTR4_T13STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TCTR4_T13STD (w) */
#define RBA_REG_CCU62_TCTR4_T13STD_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_TCTR4_T13STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MODCTR_T12MODEN (rw) */
#define RBA_REG_CCU62_MODCTR_T12MODEN_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_MODCTR_T12MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU62_MODCTR_MCMEN (rw) */
#define RBA_REG_CCU62_MODCTR_MCMEN_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_MODCTR_MCMEN_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MODCTR_T13MODEN (rw) */
#define RBA_REG_CCU62_MODCTR_T13MODEN_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_MODCTR_T13MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU62_MODCTR_ECT13O (rw) */
#define RBA_REG_CCU62_MODCTR_ECT13O_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_MODCTR_ECT13O_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TRPCTR_TRPM1 (rw) */
#define RBA_REG_CCU62_TRPCTR_TRPM1_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_TRPCTR_TRPM1_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TRPCTR_TRPM0 (rw) */
#define RBA_REG_CCU62_TRPCTR_TRPM0_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_TRPCTR_TRPM0_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TRPCTR_TRPM2 (rw) */
#define RBA_REG_CCU62_TRPCTR_TRPM2_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_TRPCTR_TRPM2_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TRPCTR_TRPEN (rw) */
#define RBA_REG_CCU62_TRPCTR_TRPEN_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_TRPCTR_TRPEN_LEN                                     RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU62_TRPCTR_TRPEN13 (rw) */
#define RBA_REG_CCU62_TRPCTR_TRPEN13_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_TRPCTR_TRPEN13_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_TRPCTR_TRPPEN (rw) */
#define RBA_REG_CCU62_TRPCTR_TRPPEN_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_TRPCTR_TRPPEN_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_PSLR_PSL (rwh) */
#define RBA_REG_CCU62_PSLR_PSL_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_PSLR_PSL_LEN                                         RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU62_PSLR_PSL63 (rwh) */
#define RBA_REG_CCU62_PSLR_PSL63_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_PSLR_PSL63_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCMOUTS_MCMPS (rw) */
#define RBA_REG_CCU62_MCMOUTS_MCMPS_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_MCMOUTS_MCMPS_LEN                                    RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU62_MCMOUTS_STRMCM (w) */
#define RBA_REG_CCU62_MCMOUTS_STRMCM_POS                                   RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_MCMOUTS_STRMCM_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCMOUTS_EXPHS (rw) */
#define RBA_REG_CCU62_MCMOUTS_EXPHS_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_MCMOUTS_EXPHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_MCMOUTS_CURHS (rw) */
#define RBA_REG_CCU62_MCMOUTS_CURHS_POS                                    RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU62_MCMOUTS_CURHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_MCMOUTS_STRHP (w) */
#define RBA_REG_CCU62_MCMOUTS_STRHP_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_MCMOUTS_STRHP_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCMOUT_MCMP (rh) */
#define RBA_REG_CCU62_MCMOUT_MCMP_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_MCMOUT_MCMP_LEN                                      RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU62_MCMOUT_R (rh) */
#define RBA_REG_CCU62_MCMOUT_R_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_MCMOUT_R_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCMOUT_EXPH (rh) */
#define RBA_REG_CCU62_MCMOUT_EXPH_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_MCMOUT_EXPH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_MCMOUT_CURH (rh) */
#define RBA_REG_CCU62_MCMOUT_CURH_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU62_MCMOUT_CURH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_MCMCTR_SWSEL (rw) */
#define RBA_REG_CCU62_MCMCTR_SWSEL_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_MCMCTR_SWSEL_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU62_MCMCTR_SWSYN (rw) */
#define RBA_REG_CCU62_MCMCTR_SWSYN_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_MCMCTR_SWSYN_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_MCMCTR_STE12U (rw) */
#define RBA_REG_CCU62_MCMCTR_STE12U_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_MCMCTR_STE12U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCMCTR_STE12D (rw) */
#define RBA_REG_CCU62_MCMCTR_STE12D_POS                                    RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_MCMCTR_STE12D_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_MCMCTR_STE13U (rw) */
#define RBA_REG_CCU62_MCMCTR_STE13U_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_MCMCTR_STE13U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_LBE (rwh) */
#define RBA_REG_CCU62_IMON_LBE_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_IMON_LBE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_CCPOS0I (rwh) */
#define RBA_REG_CCU62_IMON_CCPOS0I_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_IMON_CCPOS0I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_CCPOS1I (rwh) */
#define RBA_REG_CCU62_IMON_CCPOS1I_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_IMON_CCPOS1I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_CCPOS2I (rwh) */
#define RBA_REG_CCU62_IMON_CCPOS2I_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_IMON_CCPOS2I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_CC60INI (rwh) */
#define RBA_REG_CCU62_IMON_CC60INI_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_IMON_CC60INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_CC61INI (rwh) */
#define RBA_REG_CCU62_IMON_CC61INI_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_IMON_CC61INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_CC62INI (rwh) */
#define RBA_REG_CCU62_IMON_CC62INI_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_IMON_CC62INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_CTRAPI (rwh) */
#define RBA_REG_CCU62_IMON_CTRAPI_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_IMON_CTRAPI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_T12HRI (rwh) */
#define RBA_REG_CCU62_IMON_T12HRI_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_IMON_T12HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IMON_T13HRI (rwh) */
#define RBA_REG_CCU62_IMON_T13HRI_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_IMON_T13HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_CCPOS0EN (rw) */
#define RBA_REG_CCU62_LI_CCPOS0EN_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_LI_CCPOS0EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_CCPOS1EN (rw) */
#define RBA_REG_CCU62_LI_CCPOS1EN_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_LI_CCPOS1EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_CCPOS2EN (rw) */
#define RBA_REG_CCU62_LI_CCPOS2EN_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_LI_CCPOS2EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_CC60INEN (rw) */
#define RBA_REG_CCU62_LI_CC60INEN_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_LI_CC60INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_CC61INEN (rw) */
#define RBA_REG_CCU62_LI_CC61INEN_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_LI_CC61INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_CC62INEN (rw) */
#define RBA_REG_CCU62_LI_CC62INEN_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_LI_CC62INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_CTRAPEN (rw) */
#define RBA_REG_CCU62_LI_CTRAPEN_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_LI_CTRAPEN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_T12HREN (rw) */
#define RBA_REG_CCU62_LI_T12HREN_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_LI_T12HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_T13HREN (rw) */
#define RBA_REG_CCU62_LI_T13HREN_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_LI_T13HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_LBEEN (rw) */
#define RBA_REG_CCU62_LI_LBEEN_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_LI_LBEEN_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_LI_INPLBE (rw) */
#define RBA_REG_CCU62_LI_INPLBE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_LI_INPLBE_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_IS_ICC60R (rh) */
#define RBA_REG_CCU62_IS_ICC60R_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_IS_ICC60R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_ICC61R (rh) */
#define RBA_REG_CCU62_IS_ICC61R_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_IS_ICC61R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_ICC62R (rh) */
#define RBA_REG_CCU62_IS_ICC62R_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_IS_ICC62R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_ICC60F (rh) */
#define RBA_REG_CCU62_IS_ICC60F_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_IS_ICC60F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_ICC61F (rh) */
#define RBA_REG_CCU62_IS_ICC61F_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_IS_ICC61F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_ICC62F (rh) */
#define RBA_REG_CCU62_IS_ICC62F_POS                                        RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_IS_ICC62F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_T12OM (rh) */
#define RBA_REG_CCU62_IS_T12OM_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_IS_T12OM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_T12PM (rh) */
#define RBA_REG_CCU62_IS_T12PM_POS                                         RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_IS_T12PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_T13CM (rh) */
#define RBA_REG_CCU62_IS_T13CM_POS                                         RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_IS_T13CM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_T13PM (rh) */
#define RBA_REG_CCU62_IS_T13PM_POS                                         RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_IS_T13PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_TRPF (rh) */
#define RBA_REG_CCU62_IS_TRPF_POS                                          RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_IS_TRPF_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_TRPS (rh) */
#define RBA_REG_CCU62_IS_TRPS_POS                                          RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU62_IS_TRPS_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_CHE (rh) */
#define RBA_REG_CCU62_IS_CHE_POS                                           RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_IS_CHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_WHE (rh) */
#define RBA_REG_CCU62_IS_WHE_POS                                           RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_IS_WHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_IDLE (rh) */
#define RBA_REG_CCU62_IS_IDLE_POS                                          RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_IS_IDLE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IS_STR (rh) */
#define RBA_REG_CCU62_IS_STR_POS                                           RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_IS_STR_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SCC60R (w) */
#define RBA_REG_CCU62_ISS_SCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_ISS_SCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SCC61R (w) */
#define RBA_REG_CCU62_ISS_SCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_ISS_SCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SCC62R (w) */
#define RBA_REG_CCU62_ISS_SCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_ISS_SCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SCC60F (w) */
#define RBA_REG_CCU62_ISS_SCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_ISS_SCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SCC61F (w) */
#define RBA_REG_CCU62_ISS_SCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_ISS_SCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SCC62F (w) */
#define RBA_REG_CCU62_ISS_SCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_ISS_SCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_ST12OM (w) */
#define RBA_REG_CCU62_ISS_ST12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_ISS_ST12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_ST12PM (w) */
#define RBA_REG_CCU62_ISS_ST12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_ISS_ST12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_ST13CM (w) */
#define RBA_REG_CCU62_ISS_ST13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_ISS_ST13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_ST13PM (w) */
#define RBA_REG_CCU62_ISS_ST13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_ISS_ST13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_STRPF (w) */
#define RBA_REG_CCU62_ISS_STRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_ISS_STRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SWHC (w) */
#define RBA_REG_CCU62_ISS_SWHC_POS                                         RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU62_ISS_SWHC_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SCHE (w) */
#define RBA_REG_CCU62_ISS_SCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_ISS_SCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SWHE (w) */
#define RBA_REG_CCU62_ISS_SWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_ISS_SWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SIDLE (w) */
#define RBA_REG_CCU62_ISS_SIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_ISS_SIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISS_SSTR (w) */
#define RBA_REG_CCU62_ISS_SSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_ISS_SSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RCC60R (w) */
#define RBA_REG_CCU62_ISR_RCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_ISR_RCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RCC61R (w) */
#define RBA_REG_CCU62_ISR_RCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_ISR_RCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RCC62R (w) */
#define RBA_REG_CCU62_ISR_RCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_ISR_RCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RCC60F (w) */
#define RBA_REG_CCU62_ISR_RCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_ISR_RCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RCC61F (w) */
#define RBA_REG_CCU62_ISR_RCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_ISR_RCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RCC62F (w) */
#define RBA_REG_CCU62_ISR_RCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_ISR_RCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RT12OM (w) */
#define RBA_REG_CCU62_ISR_RT12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_ISR_RT12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RT12PM (w) */
#define RBA_REG_CCU62_ISR_RT12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_ISR_RT12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RT13CM (w) */
#define RBA_REG_CCU62_ISR_RT13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_ISR_RT13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RT13PM (w) */
#define RBA_REG_CCU62_ISR_RT13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_ISR_RT13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RTRPF (w) */
#define RBA_REG_CCU62_ISR_RTRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_ISR_RTRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RCHE (w) */
#define RBA_REG_CCU62_ISR_RCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_ISR_RCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RWHE (w) */
#define RBA_REG_CCU62_ISR_RWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_ISR_RWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RIDLE (w) */
#define RBA_REG_CCU62_ISR_RIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_ISR_RIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ISR_RSTR (w) */
#define RBA_REG_CCU62_ISR_RSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_ISR_RSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_INP_INPCC60 (rw) */
#define RBA_REG_CCU62_INP_INPCC60_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_INP_INPCC60_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_INP_INPCC61 (rw) */
#define RBA_REG_CCU62_INP_INPCC61_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_INP_INPCC61_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_INP_INPCC62 (rw) */
#define RBA_REG_CCU62_INP_INPCC62_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_INP_INPCC62_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_INP_INPCHE (rw) */
#define RBA_REG_CCU62_INP_INPCHE_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_INP_INPCHE_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_INP_INPERR (rw) */
#define RBA_REG_CCU62_INP_INPERR_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_INP_INPERR_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_INP_INPT12 (rw) */
#define RBA_REG_CCU62_INP_INPT12_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_INP_INPT12_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_INP_INPT13 (rw) */
#define RBA_REG_CCU62_INP_INPT13_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_INP_INPT13_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_IEN_ENCC60R (rw) */
#define RBA_REG_CCU62_IEN_ENCC60R_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_IEN_ENCC60R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENCC61R (rw) */
#define RBA_REG_CCU62_IEN_ENCC61R_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_IEN_ENCC61R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENCC62R (rw) */
#define RBA_REG_CCU62_IEN_ENCC62R_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_IEN_ENCC62R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENCC60F (rw) */
#define RBA_REG_CCU62_IEN_ENCC60F_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_IEN_ENCC60F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENCC61F (rw) */
#define RBA_REG_CCU62_IEN_ENCC61F_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_IEN_ENCC61F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENCC62F (rw) */
#define RBA_REG_CCU62_IEN_ENCC62F_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_IEN_ENCC62F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENT12OM (rw) */
#define RBA_REG_CCU62_IEN_ENT12OM_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_IEN_ENT12OM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENT12PM (rw) */
#define RBA_REG_CCU62_IEN_ENT12PM_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_IEN_ENT12PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENT13CM (rw) */
#define RBA_REG_CCU62_IEN_ENT13CM_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_IEN_ENT13CM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENT13PM (rw) */
#define RBA_REG_CCU62_IEN_ENT13PM_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_IEN_ENT13PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENTRPF (rw) */
#define RBA_REG_CCU62_IEN_ENTRPF_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_IEN_ENTRPF_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENCHE (rw) */
#define RBA_REG_CCU62_IEN_ENCHE_POS                                        RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_IEN_ENCHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENWHE (rw) */
#define RBA_REG_CCU62_IEN_ENWHE_POS                                        RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_IEN_ENWHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENIDLE (rw) */
#define RBA_REG_CCU62_IEN_ENIDLE_POS                                       RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_IEN_ENIDLE_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_IEN_ENSTR (rw) */
#define RBA_REG_CCU62_IEN_ENSTR_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_IEN_ENSTR_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_OCS_TGS (rw) */
#define RBA_REG_CCU62_OCS_TGS_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_OCS_TGS_LEN                                          RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU62_OCS_TGB (rw) */
#define RBA_REG_CCU62_OCS_TGB_POS                                          RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_OCS_TGB_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_OCS_TG_P (w) */
#define RBA_REG_CCU62_OCS_TG_P_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_OCS_TG_P_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_OCS_SUS (rw) */
#define RBA_REG_CCU62_OCS_SUS_POS                                          RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU62_OCS_SUS_LEN                                          RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU62_OCS_SUS_P (w) */
#define RBA_REG_CCU62_OCS_SUS_P_POS                                        RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU62_OCS_SUS_P_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_OCS_SUSSTA (rh) */
#define RBA_REG_CCU62_OCS_SUSSTA_POS                                       RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU62_OCS_SUSSTA_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KRSTCLR_CLR (w) */
#define RBA_REG_CCU62_KRSTCLR_CLR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_KRSTCLR_CLR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KRST1_RST (rwh) */
#define RBA_REG_CCU62_KRST1_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_KRST1_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KRST0_RST (rwh) */
#define RBA_REG_CCU62_KRST0_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_KRST0_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_KRST0_RSTSTAT (rh) */
#define RBA_REG_CCU62_KRST0_RSTSTAT_POS                                    RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_KRST0_RSTSTAT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN0 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN0_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU62_ACCEN0_EN0_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN1 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN1_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU62_ACCEN0_EN1_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN2 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN2_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU62_ACCEN0_EN2_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN3 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN3_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU62_ACCEN0_EN3_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN4 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN4_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU62_ACCEN0_EN4_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN5 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN5_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU62_ACCEN0_EN5_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN6 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN6_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU62_ACCEN0_EN6_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN7 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN7_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU62_ACCEN0_EN7_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN8 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN8_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU62_ACCEN0_EN8_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN9 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN9_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU62_ACCEN0_EN9_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN10 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN10_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU62_ACCEN0_EN10_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN11 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN11_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU62_ACCEN0_EN11_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN12 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN12_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU62_ACCEN0_EN12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN13 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU62_ACCEN0_EN13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN14 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN14_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU62_ACCEN0_EN14_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN15 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN15_POS                                      RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU62_ACCEN0_EN15_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN16 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN16_POS                                      RBA_REG_CCU6_UL(16)
#define RBA_REG_CCU62_ACCEN0_EN16_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN17 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN17_POS                                      RBA_REG_CCU6_UL(17)
#define RBA_REG_CCU62_ACCEN0_EN17_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN18 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN18_POS                                      RBA_REG_CCU6_UL(18)
#define RBA_REG_CCU62_ACCEN0_EN18_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN19 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN19_POS                                      RBA_REG_CCU6_UL(19)
#define RBA_REG_CCU62_ACCEN0_EN19_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN20 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN20_POS                                      RBA_REG_CCU6_UL(20)
#define RBA_REG_CCU62_ACCEN0_EN20_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN21 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN21_POS                                      RBA_REG_CCU6_UL(21)
#define RBA_REG_CCU62_ACCEN0_EN21_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN22 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN22_POS                                      RBA_REG_CCU6_UL(22)
#define RBA_REG_CCU62_ACCEN0_EN22_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN23 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN23_POS                                      RBA_REG_CCU6_UL(23)
#define RBA_REG_CCU62_ACCEN0_EN23_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN24 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN24_POS                                      RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU62_ACCEN0_EN24_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN25 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN25_POS                                      RBA_REG_CCU6_UL(25)
#define RBA_REG_CCU62_ACCEN0_EN25_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN26 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN26_POS                                      RBA_REG_CCU6_UL(26)
#define RBA_REG_CCU62_ACCEN0_EN26_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN27 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN27_POS                                      RBA_REG_CCU6_UL(27)
#define RBA_REG_CCU62_ACCEN0_EN27_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN28 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN28_POS                                      RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU62_ACCEN0_EN28_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN29 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN29_POS                                      RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU62_ACCEN0_EN29_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN30 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN30_POS                                      RBA_REG_CCU6_UL(30)
#define RBA_REG_CCU62_ACCEN0_EN30_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU62_ACCEN0_EN31 (rw) */
#define RBA_REG_CCU62_ACCEN0_EN31_POS                                      RBA_REG_CCU6_UL(31)
#define RBA_REG_CCU62_ACCEN0_EN31_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CLC_DISR (rw) */
#define RBA_REG_CCU63_CLC_DISR_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CLC_DISR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CLC_DISS (rh) */
#define RBA_REG_CCU63_CLC_DISS_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_CLC_DISS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CLC_EDIS (rw) */
#define RBA_REG_CCU63_CLC_EDIS_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_CLC_EDIS_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCFG_T12 (rw) */
#define RBA_REG_CCU63_MCFG_T12_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_MCFG_T12_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCFG_T13 (rw) */
#define RBA_REG_CCU63_MCFG_T13_POS                                         RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_MCFG_T13_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCFG_MCM (rw) */
#define RBA_REG_CCU63_MCFG_MCM_POS                                         RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_MCFG_MCM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCFG_WREN (rw) */
#define RBA_REG_CCU63_MCFG_WREN_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_MCFG_WREN_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ID_MODREV (r) */
#define RBA_REG_CCU63_ID_MODREV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_ID_MODREV_LEN                                        RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU63_ID_MODNUMBER (r) */
#define RBA_REG_CCU63_ID_MODNUMBER_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_ID_MODNUMBER_LEN                                     RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU63_PISEL0_ISCC60 (rw) */
#define RBA_REG_CCU63_PISEL0_ISCC60_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_PISEL0_ISCC60_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL0_ISCC61 (rw) */
#define RBA_REG_CCU63_PISEL0_ISCC61_POS                                    RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_PISEL0_ISCC61_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL0_ISCC62 (rw) */
#define RBA_REG_CCU63_PISEL0_ISCC62_POS                                    RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_PISEL0_ISCC62_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL0_ISTRP (rw) */
#define RBA_REG_CCU63_PISEL0_ISTRP_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_PISEL0_ISTRP_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL0_ISPOS0 (rw) */
#define RBA_REG_CCU63_PISEL0_ISPOS0_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_PISEL0_ISPOS0_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL0_ISPOS1 (rw) */
#define RBA_REG_CCU63_PISEL0_ISPOS1_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_PISEL0_ISPOS1_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL0_ISPOS2 (rw) */
#define RBA_REG_CCU63_PISEL0_ISPOS2_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_PISEL0_ISPOS2_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL0_IST12HR (rw) */
#define RBA_REG_CCU63_PISEL0_IST12HR_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_PISEL0_IST12HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL2_IST13HR (rw) */
#define RBA_REG_CCU63_PISEL2_IST13HR_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_PISEL2_IST13HR_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL2_ISCNT12 (rw) */
#define RBA_REG_CCU63_PISEL2_ISCNT12_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_PISEL2_ISCNT12_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL2_ISCNT13 (rw) */
#define RBA_REG_CCU63_PISEL2_ISCNT13_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_PISEL2_ISCNT13_LEN                                   RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_PISEL2_T12EXT (rw) */
#define RBA_REG_CCU63_PISEL2_T12EXT_POS                                    RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_PISEL2_T12EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_PISEL2_T13EXT (rw) */
#define RBA_REG_CCU63_PISEL2_T13EXT_POS                                    RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_PISEL2_T13EXT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KSCSR_SB0 (rw) */
#define RBA_REG_CCU63_KSCSR_SB0_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_KSCSR_SB0_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KSCSR_SB1 (rw) */
#define RBA_REG_CCU63_KSCSR_SB1_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_KSCSR_SB1_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KSCSR_SB2 (rw) */
#define RBA_REG_CCU63_KSCSR_SB2_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_KSCSR_SB2_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KSCSR_SB3 (rw) */
#define RBA_REG_CCU63_KSCSR_SB3_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_KSCSR_SB3_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_T12_T12CV (rwh) */
#define RBA_REG_CCU63_T12_T12CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_T12_T12CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_T12PR_T12PV (rwh) */
#define RBA_REG_CCU63_T12PR_T12PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_T12PR_T12PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_T12DTC_DTM (rw) */
#define RBA_REG_CCU63_T12DTC_DTM_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_T12DTC_DTM_LEN                                       RBA_REG_CCU6_UL(8)

/* RBA_REG_CCU63_T12DTC_DTE2 (rw) */
#define RBA_REG_CCU63_T12DTC_DTE2_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_T12DTC_DTE2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_T12DTC_DTE1 (rw) */
#define RBA_REG_CCU63_T12DTC_DTE1_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_T12DTC_DTE1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_T12DTC_DTE0 (rw) */
#define RBA_REG_CCU63_T12DTC_DTE0_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_T12DTC_DTE0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_T12DTC_DTR2 (rh) */
#define RBA_REG_CCU63_T12DTC_DTR2_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_T12DTC_DTR2_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_T12DTC_DTR1 (rh) */
#define RBA_REG_CCU63_T12DTC_DTR1_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_T12DTC_DTR1_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_T12DTC_DTR0 (rh) */
#define RBA_REG_CCU63_T12DTC_DTR0_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_T12DTC_DTR0_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CC60R_CCV (rh) */
#define RBA_REG_CCU63_CC60R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC60R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CC61R_CCV (rh) */
#define RBA_REG_CCU63_CC61R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC61R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CC62R_CCV (rh) */
#define RBA_REG_CCU63_CC62R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC62R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CC60SR_CCS (rwh) */
#define RBA_REG_CCU63_CC60SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC60SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CC61SR_CCS (rwh) */
#define RBA_REG_CCU63_CC61SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC61SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CC62SR_CCS (rwh) */
#define RBA_REG_CCU63_CC62SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC62SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_T13_T13CV (rwh) */
#define RBA_REG_CCU63_T13_T13CV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_T13_T13CV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_T13PR_T13PV (rwh) */
#define RBA_REG_CCU63_T13PR_T13PV_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_T13PR_T13PV_LEN                                      RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CC63R_CCV (rh) */
#define RBA_REG_CCU63_CC63R_CCV_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC63R_CCV_LEN                                        RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CC63SR_CCS (rw) */
#define RBA_REG_CCU63_CC63SR_CCS_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CC63SR_CCS_LEN                                       RBA_REG_CCU6_UL(16)

/* RBA_REG_CCU63_CMPSTAT_CC60ST (rh) */
#define RBA_REG_CCU63_CMPSTAT_CC60ST_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CMPSTAT_CC60ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CC61ST (rh) */
#define RBA_REG_CCU63_CMPSTAT_CC61ST_POS                                   RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_CMPSTAT_CC61ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CC62ST (rh) */
#define RBA_REG_CCU63_CMPSTAT_CC62ST_POS                                   RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_CMPSTAT_CC62ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CC63ST (rh) */
#define RBA_REG_CCU63_CMPSTAT_CC63ST_POS                                   RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_CMPSTAT_CC63ST_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CCPOS60 (rh) */
#define RBA_REG_CCU63_CMPSTAT_CCPOS60_POS                                  RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_CMPSTAT_CCPOS60_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CCPOS61 (rh) */
#define RBA_REG_CCU63_CMPSTAT_CCPOS61_POS                                  RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_CMPSTAT_CCPOS61_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CCPOS62 (rh) */
#define RBA_REG_CCU63_CMPSTAT_CCPOS62_POS                                  RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_CMPSTAT_CCPOS62_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CC60PS (rwh) */
#define RBA_REG_CCU63_CMPSTAT_CC60PS_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_CMPSTAT_CC60PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CC61PS (rwh) */
#define RBA_REG_CCU63_CMPSTAT_CC61PS_POS                                   RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_CMPSTAT_CC61PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_CC62PS (rwh) */
#define RBA_REG_CCU63_CMPSTAT_CC62PS_POS                                   RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_CMPSTAT_CC62PS_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_COUT60PS (rwh) */
#define RBA_REG_CCU63_CMPSTAT_COUT60PS_POS                                 RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_CMPSTAT_COUT60PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_COUT61PS (rwh) */
#define RBA_REG_CCU63_CMPSTAT_COUT61PS_POS                                 RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU63_CMPSTAT_COUT61PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_COUT62PS (rwh) */
#define RBA_REG_CCU63_CMPSTAT_COUT62PS_POS                                 RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_CMPSTAT_COUT62PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_COUT63PS (rwh) */
#define RBA_REG_CCU63_CMPSTAT_COUT63PS_POS                                 RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_CMPSTAT_COUT63PS_LEN                                 RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPSTAT_T13IM (rwh) */
#define RBA_REG_CCU63_CMPSTAT_T13IM_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_CMPSTAT_T13IM_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC60S (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC60S_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_CMPMODIF_MCC60S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC61S (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC61S_POS                                  RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_CMPMODIF_MCC61S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC62S (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC62S_POS                                  RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_CMPMODIF_MCC62S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC63S (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC63S_POS                                  RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_CMPMODIF_MCC63S_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC60R (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC60R_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_CMPMODIF_MCC60R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC61R (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC61R_POS                                  RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_CMPMODIF_MCC61R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC62R (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC62R_POS                                  RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_CMPMODIF_MCC62R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_CMPMODIF_MCC63R (w) */
#define RBA_REG_CCU63_CMPMODIF_MCC63R_POS                                  RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_CMPMODIF_MCC63R_LEN                                  RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_T12MSEL_MSEL60 (rw) */
#define RBA_REG_CCU63_T12MSEL_MSEL60_POS                                   RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_T12MSEL_MSEL60_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU63_T12MSEL_MSEL61 (rw) */
#define RBA_REG_CCU63_T12MSEL_MSEL61_POS                                   RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_T12MSEL_MSEL61_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU63_T12MSEL_MSEL62 (rw) */
#define RBA_REG_CCU63_T12MSEL_MSEL62_POS                                   RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_T12MSEL_MSEL62_LEN                                   RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU63_T12MSEL_HSYNC (rw) */
#define RBA_REG_CCU63_T12MSEL_HSYNC_POS                                    RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_T12MSEL_HSYNC_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_T12MSEL_DBYP (rw) */
#define RBA_REG_CCU63_T12MSEL_DBYP_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_T12MSEL_DBYP_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_T12CLK (rw) */
#define RBA_REG_CCU63_TCTR0_T12CLK_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_TCTR0_T12CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_TCTR0_T12PRE (rw) */
#define RBA_REG_CCU63_TCTR0_T12PRE_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_TCTR0_T12PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_T12R (rh) */
#define RBA_REG_CCU63_TCTR0_T12R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_TCTR0_T12R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_STE12 (rh) */
#define RBA_REG_CCU63_TCTR0_STE12_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_TCTR0_STE12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_CDIR (rh) */
#define RBA_REG_CCU63_TCTR0_CDIR_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_TCTR0_CDIR_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_CTM (rw) */
#define RBA_REG_CCU63_TCTR0_CTM_POS                                        RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_TCTR0_CTM_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_T13CLK (rw) */
#define RBA_REG_CCU63_TCTR0_T13CLK_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_TCTR0_T13CLK_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_TCTR0_T13PRE (rw) */
#define RBA_REG_CCU63_TCTR0_T13PRE_POS                                     RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU63_TCTR0_T13PRE_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_T13R (rh) */
#define RBA_REG_CCU63_TCTR0_T13R_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_TCTR0_T13R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR0_STE13 (rh) */
#define RBA_REG_CCU63_TCTR0_STE13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_TCTR0_STE13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR2_T12SSC (rw) */
#define RBA_REG_CCU63_TCTR2_T12SSC_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_TCTR2_T12SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR2_T13SSC (rw) */
#define RBA_REG_CCU63_TCTR2_T13SSC_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_TCTR2_T13SSC_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR2_T13TEC (rw) */
#define RBA_REG_CCU63_TCTR2_T13TEC_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_TCTR2_T13TEC_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_TCTR2_T13TED (rw) */
#define RBA_REG_CCU63_TCTR2_T13TED_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_TCTR2_T13TED_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_TCTR2_T12RSEL (rw) */
#define RBA_REG_CCU63_TCTR2_T12RSEL_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_TCTR2_T12RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_TCTR2_T13RSEL (rw) */
#define RBA_REG_CCU63_TCTR2_T13RSEL_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_TCTR2_T13RSEL_LEN                                    RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_TCTR4_T12RR (w) */
#define RBA_REG_CCU63_TCTR4_T12RR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_TCTR4_T12RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T12RS (w) */
#define RBA_REG_CCU63_TCTR4_T12RS_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_TCTR4_T12RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T12RES (w) */
#define RBA_REG_CCU63_TCTR4_T12RES_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_TCTR4_T12RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_DTRES (w) */
#define RBA_REG_CCU63_TCTR4_DTRES_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_TCTR4_DTRES_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T12CNT (w) */
#define RBA_REG_CCU63_TCTR4_T12CNT_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_TCTR4_T12CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T12STR (w) */
#define RBA_REG_CCU63_TCTR4_T12STR_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_TCTR4_T12STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T12STD (w) */
#define RBA_REG_CCU63_TCTR4_T12STD_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_TCTR4_T12STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T13RR (w) */
#define RBA_REG_CCU63_TCTR4_T13RR_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_TCTR4_T13RR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T13RS (w) */
#define RBA_REG_CCU63_TCTR4_T13RS_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_TCTR4_T13RS_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T13RES (w) */
#define RBA_REG_CCU63_TCTR4_T13RES_POS                                     RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_TCTR4_T13RES_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T13CNT (w) */
#define RBA_REG_CCU63_TCTR4_T13CNT_POS                                     RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_TCTR4_T13CNT_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T13STR (w) */
#define RBA_REG_CCU63_TCTR4_T13STR_POS                                     RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_TCTR4_T13STR_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TCTR4_T13STD (w) */
#define RBA_REG_CCU63_TCTR4_T13STD_POS                                     RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_TCTR4_T13STD_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MODCTR_T12MODEN (rw) */
#define RBA_REG_CCU63_MODCTR_T12MODEN_POS                                  RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_MODCTR_T12MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU63_MODCTR_MCMEN (rw) */
#define RBA_REG_CCU63_MODCTR_MCMEN_POS                                     RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_MODCTR_MCMEN_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MODCTR_T13MODEN (rw) */
#define RBA_REG_CCU63_MODCTR_T13MODEN_POS                                  RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_MODCTR_T13MODEN_LEN                                  RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU63_MODCTR_ECT13O (rw) */
#define RBA_REG_CCU63_MODCTR_ECT13O_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_MODCTR_ECT13O_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TRPCTR_TRPM1 (rw) */
#define RBA_REG_CCU63_TRPCTR_TRPM1_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_TRPCTR_TRPM1_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TRPCTR_TRPM0 (rw) */
#define RBA_REG_CCU63_TRPCTR_TRPM0_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_TRPCTR_TRPM0_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TRPCTR_TRPM2 (rw) */
#define RBA_REG_CCU63_TRPCTR_TRPM2_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_TRPCTR_TRPM2_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TRPCTR_TRPEN (rw) */
#define RBA_REG_CCU63_TRPCTR_TRPEN_POS                                     RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_TRPCTR_TRPEN_LEN                                     RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU63_TRPCTR_TRPEN13 (rw) */
#define RBA_REG_CCU63_TRPCTR_TRPEN13_POS                                   RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_TRPCTR_TRPEN13_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_TRPCTR_TRPPEN (rw) */
#define RBA_REG_CCU63_TRPCTR_TRPPEN_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_TRPCTR_TRPPEN_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_PSLR_PSL (rwh) */
#define RBA_REG_CCU63_PSLR_PSL_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_PSLR_PSL_LEN                                         RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU63_PSLR_PSL63 (rwh) */
#define RBA_REG_CCU63_PSLR_PSL63_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_PSLR_PSL63_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCMOUTS_MCMPS (rw) */
#define RBA_REG_CCU63_MCMOUTS_MCMPS_POS                                    RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_MCMOUTS_MCMPS_LEN                                    RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU63_MCMOUTS_STRMCM (w) */
#define RBA_REG_CCU63_MCMOUTS_STRMCM_POS                                   RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_MCMOUTS_STRMCM_LEN                                   RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCMOUTS_EXPHS (rw) */
#define RBA_REG_CCU63_MCMOUTS_EXPHS_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_MCMOUTS_EXPHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_MCMOUTS_CURHS (rw) */
#define RBA_REG_CCU63_MCMOUTS_CURHS_POS                                    RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU63_MCMOUTS_CURHS_LEN                                    RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_MCMOUTS_STRHP (w) */
#define RBA_REG_CCU63_MCMOUTS_STRHP_POS                                    RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_MCMOUTS_STRHP_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCMOUT_MCMP (rh) */
#define RBA_REG_CCU63_MCMOUT_MCMP_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_MCMOUT_MCMP_LEN                                      RBA_REG_CCU6_UL(6)

/* RBA_REG_CCU63_MCMOUT_R (rh) */
#define RBA_REG_CCU63_MCMOUT_R_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_MCMOUT_R_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCMOUT_EXPH (rh) */
#define RBA_REG_CCU63_MCMOUT_EXPH_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_MCMOUT_EXPH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_MCMOUT_CURH (rh) */
#define RBA_REG_CCU63_MCMOUT_CURH_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU63_MCMOUT_CURH_LEN                                      RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_MCMCTR_SWSEL (rw) */
#define RBA_REG_CCU63_MCMCTR_SWSEL_POS                                     RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_MCMCTR_SWSEL_LEN                                     RBA_REG_CCU6_UL(3)

/* RBA_REG_CCU63_MCMCTR_SWSYN (rw) */
#define RBA_REG_CCU63_MCMCTR_SWSYN_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_MCMCTR_SWSYN_LEN                                     RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_MCMCTR_STE12U (rw) */
#define RBA_REG_CCU63_MCMCTR_STE12U_POS                                    RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_MCMCTR_STE12U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCMCTR_STE12D (rw) */
#define RBA_REG_CCU63_MCMCTR_STE12D_POS                                    RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_MCMCTR_STE12D_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_MCMCTR_STE13U (rw) */
#define RBA_REG_CCU63_MCMCTR_STE13U_POS                                    RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_MCMCTR_STE13U_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_LBE (rwh) */
#define RBA_REG_CCU63_IMON_LBE_POS                                         RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_IMON_LBE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_CCPOS0I (rwh) */
#define RBA_REG_CCU63_IMON_CCPOS0I_POS                                     RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_IMON_CCPOS0I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_CCPOS1I (rwh) */
#define RBA_REG_CCU63_IMON_CCPOS1I_POS                                     RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_IMON_CCPOS1I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_CCPOS2I (rwh) */
#define RBA_REG_CCU63_IMON_CCPOS2I_POS                                     RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_IMON_CCPOS2I_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_CC60INI (rwh) */
#define RBA_REG_CCU63_IMON_CC60INI_POS                                     RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_IMON_CC60INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_CC61INI (rwh) */
#define RBA_REG_CCU63_IMON_CC61INI_POS                                     RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_IMON_CC61INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_CC62INI (rwh) */
#define RBA_REG_CCU63_IMON_CC62INI_POS                                     RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_IMON_CC62INI_LEN                                     RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_CTRAPI (rwh) */
#define RBA_REG_CCU63_IMON_CTRAPI_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_IMON_CTRAPI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_T12HRI (rwh) */
#define RBA_REG_CCU63_IMON_T12HRI_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_IMON_T12HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IMON_T13HRI (rwh) */
#define RBA_REG_CCU63_IMON_T13HRI_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_IMON_T13HRI_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_CCPOS0EN (rw) */
#define RBA_REG_CCU63_LI_CCPOS0EN_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_LI_CCPOS0EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_CCPOS1EN (rw) */
#define RBA_REG_CCU63_LI_CCPOS1EN_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_LI_CCPOS1EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_CCPOS2EN (rw) */
#define RBA_REG_CCU63_LI_CCPOS2EN_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_LI_CCPOS2EN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_CC60INEN (rw) */
#define RBA_REG_CCU63_LI_CC60INEN_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_LI_CC60INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_CC61INEN (rw) */
#define RBA_REG_CCU63_LI_CC61INEN_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_LI_CC61INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_CC62INEN (rw) */
#define RBA_REG_CCU63_LI_CC62INEN_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_LI_CC62INEN_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_CTRAPEN (rw) */
#define RBA_REG_CCU63_LI_CTRAPEN_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_LI_CTRAPEN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_T12HREN (rw) */
#define RBA_REG_CCU63_LI_T12HREN_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_LI_T12HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_T13HREN (rw) */
#define RBA_REG_CCU63_LI_T13HREN_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_LI_T13HREN_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_LBEEN (rw) */
#define RBA_REG_CCU63_LI_LBEEN_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_LI_LBEEN_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_LI_INPLBE (rw) */
#define RBA_REG_CCU63_LI_INPLBE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_LI_INPLBE_LEN                                        RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_IS_ICC60R (rh) */
#define RBA_REG_CCU63_IS_ICC60R_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_IS_ICC60R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_ICC61R (rh) */
#define RBA_REG_CCU63_IS_ICC61R_POS                                        RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_IS_ICC61R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_ICC62R (rh) */
#define RBA_REG_CCU63_IS_ICC62R_POS                                        RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_IS_ICC62R_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_ICC60F (rh) */
#define RBA_REG_CCU63_IS_ICC60F_POS                                        RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_IS_ICC60F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_ICC61F (rh) */
#define RBA_REG_CCU63_IS_ICC61F_POS                                        RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_IS_ICC61F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_ICC62F (rh) */
#define RBA_REG_CCU63_IS_ICC62F_POS                                        RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_IS_ICC62F_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_T12OM (rh) */
#define RBA_REG_CCU63_IS_T12OM_POS                                         RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_IS_T12OM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_T12PM (rh) */
#define RBA_REG_CCU63_IS_T12PM_POS                                         RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_IS_T12PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_T13CM (rh) */
#define RBA_REG_CCU63_IS_T13CM_POS                                         RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_IS_T13CM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_T13PM (rh) */
#define RBA_REG_CCU63_IS_T13PM_POS                                         RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_IS_T13PM_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_TRPF (rh) */
#define RBA_REG_CCU63_IS_TRPF_POS                                          RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_IS_TRPF_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_TRPS (rh) */
#define RBA_REG_CCU63_IS_TRPS_POS                                          RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU63_IS_TRPS_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_CHE (rh) */
#define RBA_REG_CCU63_IS_CHE_POS                                           RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_IS_CHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_WHE (rh) */
#define RBA_REG_CCU63_IS_WHE_POS                                           RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_IS_WHE_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_IDLE (rh) */
#define RBA_REG_CCU63_IS_IDLE_POS                                          RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_IS_IDLE_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IS_STR (rh) */
#define RBA_REG_CCU63_IS_STR_POS                                           RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_IS_STR_LEN                                           RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SCC60R (w) */
#define RBA_REG_CCU63_ISS_SCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_ISS_SCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SCC61R (w) */
#define RBA_REG_CCU63_ISS_SCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_ISS_SCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SCC62R (w) */
#define RBA_REG_CCU63_ISS_SCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_ISS_SCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SCC60F (w) */
#define RBA_REG_CCU63_ISS_SCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_ISS_SCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SCC61F (w) */
#define RBA_REG_CCU63_ISS_SCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_ISS_SCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SCC62F (w) */
#define RBA_REG_CCU63_ISS_SCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_ISS_SCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_ST12OM (w) */
#define RBA_REG_CCU63_ISS_ST12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_ISS_ST12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_ST12PM (w) */
#define RBA_REG_CCU63_ISS_ST12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_ISS_ST12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_ST13CM (w) */
#define RBA_REG_CCU63_ISS_ST13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_ISS_ST13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_ST13PM (w) */
#define RBA_REG_CCU63_ISS_ST13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_ISS_ST13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_STRPF (w) */
#define RBA_REG_CCU63_ISS_STRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_ISS_STRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SWHC (w) */
#define RBA_REG_CCU63_ISS_SWHC_POS                                         RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU63_ISS_SWHC_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SCHE (w) */
#define RBA_REG_CCU63_ISS_SCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_ISS_SCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SWHE (w) */
#define RBA_REG_CCU63_ISS_SWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_ISS_SWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SIDLE (w) */
#define RBA_REG_CCU63_ISS_SIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_ISS_SIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISS_SSTR (w) */
#define RBA_REG_CCU63_ISS_SSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_ISS_SSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RCC60R (w) */
#define RBA_REG_CCU63_ISR_RCC60R_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_ISR_RCC60R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RCC61R (w) */
#define RBA_REG_CCU63_ISR_RCC61R_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_ISR_RCC61R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RCC62R (w) */
#define RBA_REG_CCU63_ISR_RCC62R_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_ISR_RCC62R_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RCC60F (w) */
#define RBA_REG_CCU63_ISR_RCC60F_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_ISR_RCC60F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RCC61F (w) */
#define RBA_REG_CCU63_ISR_RCC61F_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_ISR_RCC61F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RCC62F (w) */
#define RBA_REG_CCU63_ISR_RCC62F_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_ISR_RCC62F_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RT12OM (w) */
#define RBA_REG_CCU63_ISR_RT12OM_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_ISR_RT12OM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RT12PM (w) */
#define RBA_REG_CCU63_ISR_RT12PM_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_ISR_RT12PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RT13CM (w) */
#define RBA_REG_CCU63_ISR_RT13CM_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_ISR_RT13CM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RT13PM (w) */
#define RBA_REG_CCU63_ISR_RT13PM_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_ISR_RT13PM_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RTRPF (w) */
#define RBA_REG_CCU63_ISR_RTRPF_POS                                        RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_ISR_RTRPF_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RCHE (w) */
#define RBA_REG_CCU63_ISR_RCHE_POS                                         RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_ISR_RCHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RWHE (w) */
#define RBA_REG_CCU63_ISR_RWHE_POS                                         RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_ISR_RWHE_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RIDLE (w) */
#define RBA_REG_CCU63_ISR_RIDLE_POS                                        RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_ISR_RIDLE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ISR_RSTR (w) */
#define RBA_REG_CCU63_ISR_RSTR_POS                                         RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_ISR_RSTR_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_INP_INPCC60 (rw) */
#define RBA_REG_CCU63_INP_INPCC60_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_INP_INPCC60_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_INP_INPCC61 (rw) */
#define RBA_REG_CCU63_INP_INPCC61_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_INP_INPCC61_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_INP_INPCC62 (rw) */
#define RBA_REG_CCU63_INP_INPCC62_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_INP_INPCC62_LEN                                      RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_INP_INPCHE (rw) */
#define RBA_REG_CCU63_INP_INPCHE_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_INP_INPCHE_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_INP_INPERR (rw) */
#define RBA_REG_CCU63_INP_INPERR_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_INP_INPERR_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_INP_INPT12 (rw) */
#define RBA_REG_CCU63_INP_INPT12_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_INP_INPT12_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_INP_INPT13 (rw) */
#define RBA_REG_CCU63_INP_INPT13_POS                                       RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_INP_INPT13_LEN                                       RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_IEN_ENCC60R (rw) */
#define RBA_REG_CCU63_IEN_ENCC60R_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_IEN_ENCC60R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENCC61R (rw) */
#define RBA_REG_CCU63_IEN_ENCC61R_POS                                      RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_IEN_ENCC61R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENCC62R (rw) */
#define RBA_REG_CCU63_IEN_ENCC62R_POS                                      RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_IEN_ENCC62R_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENCC60F (rw) */
#define RBA_REG_CCU63_IEN_ENCC60F_POS                                      RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_IEN_ENCC60F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENCC61F (rw) */
#define RBA_REG_CCU63_IEN_ENCC61F_POS                                      RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_IEN_ENCC61F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENCC62F (rw) */
#define RBA_REG_CCU63_IEN_ENCC62F_POS                                      RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_IEN_ENCC62F_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENT12OM (rw) */
#define RBA_REG_CCU63_IEN_ENT12OM_POS                                      RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_IEN_ENT12OM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENT12PM (rw) */
#define RBA_REG_CCU63_IEN_ENT12PM_POS                                      RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_IEN_ENT12PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENT13CM (rw) */
#define RBA_REG_CCU63_IEN_ENT13CM_POS                                      RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_IEN_ENT13CM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENT13PM (rw) */
#define RBA_REG_CCU63_IEN_ENT13PM_POS                                      RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_IEN_ENT13PM_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENTRPF (rw) */
#define RBA_REG_CCU63_IEN_ENTRPF_POS                                       RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_IEN_ENTRPF_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENCHE (rw) */
#define RBA_REG_CCU63_IEN_ENCHE_POS                                        RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_IEN_ENCHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENWHE (rw) */
#define RBA_REG_CCU63_IEN_ENWHE_POS                                        RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_IEN_ENWHE_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENIDLE (rw) */
#define RBA_REG_CCU63_IEN_ENIDLE_POS                                       RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_IEN_ENIDLE_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_IEN_ENSTR (rw) */
#define RBA_REG_CCU63_IEN_ENSTR_POS                                        RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_IEN_ENSTR_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_OCS_TGS (rw) */
#define RBA_REG_CCU63_OCS_TGS_POS                                          RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_OCS_TGS_LEN                                          RBA_REG_CCU6_UL(2)

/* RBA_REG_CCU63_OCS_TGB (rw) */
#define RBA_REG_CCU63_OCS_TGB_POS                                          RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_OCS_TGB_LEN                                          RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_OCS_TG_P (w) */
#define RBA_REG_CCU63_OCS_TG_P_POS                                         RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_OCS_TG_P_LEN                                         RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_OCS_SUS (rw) */
#define RBA_REG_CCU63_OCS_SUS_POS                                          RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU63_OCS_SUS_LEN                                          RBA_REG_CCU6_UL(4)

/* RBA_REG_CCU63_OCS_SUS_P (w) */
#define RBA_REG_CCU63_OCS_SUS_P_POS                                        RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU63_OCS_SUS_P_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_OCS_SUSSTA (rh) */
#define RBA_REG_CCU63_OCS_SUSSTA_POS                                       RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU63_OCS_SUSSTA_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KRSTCLR_CLR (w) */
#define RBA_REG_CCU63_KRSTCLR_CLR_POS                                      RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_KRSTCLR_CLR_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KRST1_RST (rwh) */
#define RBA_REG_CCU63_KRST1_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_KRST1_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KRST0_RST (rwh) */
#define RBA_REG_CCU63_KRST0_RST_POS                                        RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_KRST0_RST_LEN                                        RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_KRST0_RSTSTAT (rh) */
#define RBA_REG_CCU63_KRST0_RSTSTAT_POS                                    RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_KRST0_RSTSTAT_LEN                                    RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN0 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN0_POS                                       RBA_REG_CCU6_UL(0)
#define RBA_REG_CCU63_ACCEN0_EN0_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN1 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN1_POS                                       RBA_REG_CCU6_UL(1)
#define RBA_REG_CCU63_ACCEN0_EN1_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN2 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN2_POS                                       RBA_REG_CCU6_UL(2)
#define RBA_REG_CCU63_ACCEN0_EN2_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN3 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN3_POS                                       RBA_REG_CCU6_UL(3)
#define RBA_REG_CCU63_ACCEN0_EN3_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN4 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN4_POS                                       RBA_REG_CCU6_UL(4)
#define RBA_REG_CCU63_ACCEN0_EN4_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN5 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN5_POS                                       RBA_REG_CCU6_UL(5)
#define RBA_REG_CCU63_ACCEN0_EN5_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN6 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN6_POS                                       RBA_REG_CCU6_UL(6)
#define RBA_REG_CCU63_ACCEN0_EN6_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN7 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN7_POS                                       RBA_REG_CCU6_UL(7)
#define RBA_REG_CCU63_ACCEN0_EN7_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN8 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN8_POS                                       RBA_REG_CCU6_UL(8)
#define RBA_REG_CCU63_ACCEN0_EN8_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN9 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN9_POS                                       RBA_REG_CCU6_UL(9)
#define RBA_REG_CCU63_ACCEN0_EN9_LEN                                       RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN10 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN10_POS                                      RBA_REG_CCU6_UL(10)
#define RBA_REG_CCU63_ACCEN0_EN10_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN11 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN11_POS                                      RBA_REG_CCU6_UL(11)
#define RBA_REG_CCU63_ACCEN0_EN11_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN12 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN12_POS                                      RBA_REG_CCU6_UL(12)
#define RBA_REG_CCU63_ACCEN0_EN12_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN13 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN13_POS                                      RBA_REG_CCU6_UL(13)
#define RBA_REG_CCU63_ACCEN0_EN13_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN14 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN14_POS                                      RBA_REG_CCU6_UL(14)
#define RBA_REG_CCU63_ACCEN0_EN14_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN15 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN15_POS                                      RBA_REG_CCU6_UL(15)
#define RBA_REG_CCU63_ACCEN0_EN15_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN16 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN16_POS                                      RBA_REG_CCU6_UL(16)
#define RBA_REG_CCU63_ACCEN0_EN16_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN17 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN17_POS                                      RBA_REG_CCU6_UL(17)
#define RBA_REG_CCU63_ACCEN0_EN17_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN18 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN18_POS                                      RBA_REG_CCU6_UL(18)
#define RBA_REG_CCU63_ACCEN0_EN18_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN19 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN19_POS                                      RBA_REG_CCU6_UL(19)
#define RBA_REG_CCU63_ACCEN0_EN19_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN20 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN20_POS                                      RBA_REG_CCU6_UL(20)
#define RBA_REG_CCU63_ACCEN0_EN20_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN21 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN21_POS                                      RBA_REG_CCU6_UL(21)
#define RBA_REG_CCU63_ACCEN0_EN21_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN22 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN22_POS                                      RBA_REG_CCU6_UL(22)
#define RBA_REG_CCU63_ACCEN0_EN22_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN23 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN23_POS                                      RBA_REG_CCU6_UL(23)
#define RBA_REG_CCU63_ACCEN0_EN23_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN24 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN24_POS                                      RBA_REG_CCU6_UL(24)
#define RBA_REG_CCU63_ACCEN0_EN24_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN25 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN25_POS                                      RBA_REG_CCU6_UL(25)
#define RBA_REG_CCU63_ACCEN0_EN25_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN26 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN26_POS                                      RBA_REG_CCU6_UL(26)
#define RBA_REG_CCU63_ACCEN0_EN26_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN27 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN27_POS                                      RBA_REG_CCU6_UL(27)
#define RBA_REG_CCU63_ACCEN0_EN27_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN28 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN28_POS                                      RBA_REG_CCU6_UL(28)
#define RBA_REG_CCU63_ACCEN0_EN28_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN29 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN29_POS                                      RBA_REG_CCU6_UL(29)
#define RBA_REG_CCU63_ACCEN0_EN29_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN30 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN30_POS                                      RBA_REG_CCU6_UL(30)
#define RBA_REG_CCU63_ACCEN0_EN30_LEN                                      RBA_REG_CCU6_UL(1)

/* RBA_REG_CCU63_ACCEN0_EN31 (rw) */
#define RBA_REG_CCU63_ACCEN0_EN31_POS                                      RBA_REG_CCU6_UL(31)
#define RBA_REG_CCU63_ACCEN0_EN31_LEN                                      RBA_REG_CCU6_UL(1)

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
