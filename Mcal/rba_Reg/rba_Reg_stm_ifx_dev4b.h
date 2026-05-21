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

 #ifndef RBA_STM_IFX_DEV4B_H
 #define RBA_STM_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_STM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module STM on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF0000000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0000004...0xF0000007] : reserved space
    volatile uint32 ID;                                              //[0xF0000008] : Module Identification Register
    volatile uint32 RESERVED1[1];                                    //[0xF000000C...0xF000000F] : reserved space
    volatile uint32 TIM0;                                            //[0xF0000010] : Timer Register 0
    volatile uint32 TIM1;                                            //[0xF0000014] : Timer Register 1
    volatile uint32 TIM2;                                            //[0xF0000018] : Timer Register 2
    volatile uint32 TIM3;                                            //[0xF000001C] : Timer Register 3
    volatile uint32 TIM4;                                            //[0xF0000020] : Timer Register 4
    volatile uint32 TIM5;                                            //[0xF0000024] : Timer Register 5
    volatile uint32 TIM6;                                            //[0xF0000028] : Timer Register 6
    volatile uint32 CAP;                                             //[0xF000002C] : Timer Capture Register
    volatile uint32 CMP0;                                            //[0xF0000030] : Compare Register 0
    volatile uint32 CMP1;                                            //[0xF0000034] : Compare Register 1
    volatile uint32 CMCON;                                           //[0xF0000038] : Compare Match Control Register
    volatile uint32 ICR;                                             //[0xF000003C] : Interrupt Control Register
    volatile uint32 ISCR;                                            //[0xF0000040] : Interrupt Set/Clear Register
    volatile uint32 RESERVED2[3];                                    //[0xF0000044...0xF000004F] : reserved space
    volatile uint32 TIM0SV;                                          //[0xF0000050] : Timer Register 0 Second View
    volatile uint32 CAPSV;                                           //[0xF0000054] : Timer Capture Register Second View
    volatile uint32 RESERVED3[36];                                   //[0xF0000058...0xF00000E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00000E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00000EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00000F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00000F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00000F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00000FC] : Access Enable Register 0
} rba_Reg_STM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_STM_tst STM0             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_STM_tst STM1             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_STM_tst STM2             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_STM_tst STM[3]           RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_STM_CLC_DISR (RW) */
#define RBA_REG_STM_CLC_DISR_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_CLC_DISR_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_CLC_DISS (R) */
#define RBA_REG_STM_CLC_DISS_POS                                           RBA_REG_STM_UL(1)
#define RBA_REG_STM_CLC_DISS_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_CLC_EDIS (RW) */
#define RBA_REG_STM_CLC_EDIS_POS                                           RBA_REG_STM_UL(3)
#define RBA_REG_STM_CLC_EDIS_LEN                                           RBA_REG_STM_UL(1)

/* RBA_REG_STM_ID_MODREV (R) */
#define RBA_REG_STM_ID_MODREV_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM_ID_MODREV_LEN                                          RBA_REG_STM_UL(8)

/* RBA_REG_STM_ID_MODTYPE (R) */
#define RBA_REG_STM_ID_MODTYPE_POS                                         RBA_REG_STM_UL(8)
#define RBA_REG_STM_ID_MODTYPE_LEN                                         RBA_REG_STM_UL(8)

/* RBA_REG_STM_ID_MODNUM (R) */
#define RBA_REG_STM_ID_MODNUMBER_POS                                       RBA_REG_STM_UL(16)
#define RBA_REG_STM_ID_MODNUMBER_LEN                                       RBA_REG_STM_UL(16)

/* RBA_REG_STM_TIM0_STM (R) */
#define RBA_REG_STM_TIM0_STM_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM0_STM_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_TIM1_STM (R) */
#define RBA_REG_STM_TIM1_STM_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM1_STM_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_TIM2_STM (R) */
#define RBA_REG_STM_TIM2_STM_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM2_STM_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_TIM3_STM (R) */
#define RBA_REG_STM_TIM3_STM_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM3_STM_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_TIM4_STM (R) */
#define RBA_REG_STM_TIM4_STM_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM4_STM_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_TIM5_STM (R) */
#define RBA_REG_STM_TIM5_STM_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM5_STM_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_TIM6_STM (R) */
#define RBA_REG_STM_TIM6_STM_POS                                           RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM6_STM_LEN                                           RBA_REG_STM_UL(32)

/* RBA_REG_STM_CAP_STMCAP (RH) */
#define RBA_REG_STM_CAP_STMCAP_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_CAP_STMCAP_LEN                                         RBA_REG_STM_UL(32)

/* RBA_REG_STM_CMP0_CMPVAL (RW) */
#define RBA_REG_STM_CMP0_CMPVAL_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM_CMP0_CMPVAL_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM_CMP1_CMPVAL (RW) */
#define RBA_REG_STM_CMP1_CMPVAL_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM_CMP1_CMPVAL_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM_CMCON_MSIZE0 (RW) */
#define RBA_REG_STM_CMCON_MSIZE0_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM_CMCON_MSIZE0_LEN                                       RBA_REG_STM_UL(5)

/* RBA_REG_STM_CMCON_MSTART0 (RW) */
#define RBA_REG_STM_CMCON_MSTART0_POS                                      RBA_REG_STM_UL(8)
#define RBA_REG_STM_CMCON_MSTART0_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM_CMCON_MSIZE1 (RW) */
#define RBA_REG_STM_CMCON_MSIZE1_POS                                       RBA_REG_STM_UL(16)
#define RBA_REG_STM_CMCON_MSIZE1_LEN                                       RBA_REG_STM_UL(5)

/* RBA_REG_STM_CMCON_MSTART1 (RW) */
#define RBA_REG_STM_CMCON_MSTART1_POS                                      RBA_REG_STM_UL(24)
#define RBA_REG_STM_CMCON_MSTART1_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM_ICR_CMP0EN (RW) */
#define RBA_REG_STM_ICR_CMP0EN_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_ICR_CMP0EN_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ICR_CMP0IR (RH) */
#define RBA_REG_STM_ICR_CMP0IR_POS                                         RBA_REG_STM_UL(1)
#define RBA_REG_STM_ICR_CMP0IR_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ICR_CMP0OS (RW) */
#define RBA_REG_STM_ICR_CMP0OS_POS                                         RBA_REG_STM_UL(2)
#define RBA_REG_STM_ICR_CMP0OS_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ICR_CMP1EN (RW) */
#define RBA_REG_STM_ICR_CMP1EN_POS                                         RBA_REG_STM_UL(4)
#define RBA_REG_STM_ICR_CMP1EN_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ICR_CMP1IR (RH) */
#define RBA_REG_STM_ICR_CMP1IR_POS                                         RBA_REG_STM_UL(5)
#define RBA_REG_STM_ICR_CMP1IR_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ICR_CMP1OS (RW) */
#define RBA_REG_STM_ICR_CMP1OS_POS                                         RBA_REG_STM_UL(6)
#define RBA_REG_STM_ICR_CMP1OS_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ISCR_CMP0IRR (W) */
#define RBA_REG_STM_ISCR_CMP0IRR_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM_ISCR_CMP0IRR_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM_ISCR_CMP0IRS (W) */
#define RBA_REG_STM_ISCR_CMP0IRS_POS                                       RBA_REG_STM_UL(1)
#define RBA_REG_STM_ISCR_CMP0IRS_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM_ISCR_CMP1IRR (W) */
#define RBA_REG_STM_ISCR_CMP1IRR_POS                                       RBA_REG_STM_UL(2)
#define RBA_REG_STM_ISCR_CMP1IRR_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM_ISCR_CMP1IRS (W) */
#define RBA_REG_STM_ISCR_CMP1IRS_POS                                       RBA_REG_STM_UL(3)
#define RBA_REG_STM_ISCR_CMP1IRS_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM_TIM0SV_STM (R) */
#define RBA_REG_STM_TIM0SV_STM_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_TIM0SV_STM_LEN                                         RBA_REG_STM_UL(32)

/* RBA_REG_STM_CAPSV_STMCAP (RH) */
#define RBA_REG_STM_CAPSV_STMCAP_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM_CAPSV_STMCAP_LEN                                       RBA_REG_STM_UL(32)

/* RBA_REG_STM_OCS_SUS (RW) */
#define RBA_REG_STM_OCS_SUS_POS                                            RBA_REG_STM_UL(24)
#define RBA_REG_STM_OCS_SUS_LEN                                            RBA_REG_STM_UL(4)

/* RBA_REG_STM_OCS_SUS_P (W) */
#define RBA_REG_STM_OCS_SUS_P_POS                                          RBA_REG_STM_UL(28)
#define RBA_REG_STM_OCS_SUS_P_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM_OCS_SUSSTA (RH) */
#define RBA_REG_STM_OCS_SUSSTA_POS                                         RBA_REG_STM_UL(29)
#define RBA_REG_STM_OCS_SUSSTA_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_KRSTCLR_CLR (W) */
#define RBA_REG_STM_KRSTCLR_CLR_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM_KRSTCLR_CLR_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_KRST1_RST (RWH) */
#define RBA_REG_STM_KRST1_RST_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM_KRST1_RST_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM_KRST0_RST (RWH) */
#define RBA_REG_STM_KRST0_RST_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM_KRST0_RST_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM_KRST0_RSTSTAT (RW) */
#define RBA_REG_STM_KRST0_RSTSTAT_POS                                      RBA_REG_STM_UL(1)
#define RBA_REG_STM_KRST0_RSTSTAT_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN0 (RW) */
#define RBA_REG_STM_ACCEN0_EN0_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM_ACCEN0_EN0_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN1 (RW) */
#define RBA_REG_STM_ACCEN0_EN1_POS                                         RBA_REG_STM_UL(1)
#define RBA_REG_STM_ACCEN0_EN1_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN2 (RW) */
#define RBA_REG_STM_ACCEN0_EN2_POS                                         RBA_REG_STM_UL(2)
#define RBA_REG_STM_ACCEN0_EN2_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN3 (RW) */
#define RBA_REG_STM_ACCEN0_EN3_POS                                         RBA_REG_STM_UL(3)
#define RBA_REG_STM_ACCEN0_EN3_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN4 (RW) */
#define RBA_REG_STM_ACCEN0_EN4_POS                                         RBA_REG_STM_UL(4)
#define RBA_REG_STM_ACCEN0_EN4_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN5 (RW) */
#define RBA_REG_STM_ACCEN0_EN5_POS                                         RBA_REG_STM_UL(5)
#define RBA_REG_STM_ACCEN0_EN5_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN6 (RW) */
#define RBA_REG_STM_ACCEN0_EN6_POS                                         RBA_REG_STM_UL(6)
#define RBA_REG_STM_ACCEN0_EN6_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN7 (RW) */
#define RBA_REG_STM_ACCEN0_EN7_POS                                         RBA_REG_STM_UL(7)
#define RBA_REG_STM_ACCEN0_EN7_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN8 (RW) */
#define RBA_REG_STM_ACCEN0_EN8_POS                                         RBA_REG_STM_UL(8)
#define RBA_REG_STM_ACCEN0_EN8_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN9 (RW) */
#define RBA_REG_STM_ACCEN0_EN9_POS                                         RBA_REG_STM_UL(9)
#define RBA_REG_STM_ACCEN0_EN9_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN10 (RW) */
#define RBA_REG_STM_ACCEN0_EN10_POS                                        RBA_REG_STM_UL(10)
#define RBA_REG_STM_ACCEN0_EN10_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN11 (RW) */
#define RBA_REG_STM_ACCEN0_EN11_POS                                        RBA_REG_STM_UL(11)
#define RBA_REG_STM_ACCEN0_EN11_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN12 (RW) */
#define RBA_REG_STM_ACCEN0_EN12_POS                                        RBA_REG_STM_UL(12)
#define RBA_REG_STM_ACCEN0_EN12_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN13 (RW) */
#define RBA_REG_STM_ACCEN0_EN13_POS                                        RBA_REG_STM_UL(13)
#define RBA_REG_STM_ACCEN0_EN13_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN14 (RW) */
#define RBA_REG_STM_ACCEN0_EN14_POS                                        RBA_REG_STM_UL(14)
#define RBA_REG_STM_ACCEN0_EN14_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN15 (RW) */
#define RBA_REG_STM_ACCEN0_EN15_POS                                        RBA_REG_STM_UL(15)
#define RBA_REG_STM_ACCEN0_EN15_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN16 (RW) */
#define RBA_REG_STM_ACCEN0_EN16_POS                                        RBA_REG_STM_UL(16)
#define RBA_REG_STM_ACCEN0_EN16_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN17 (RW) */
#define RBA_REG_STM_ACCEN0_EN17_POS                                        RBA_REG_STM_UL(17)
#define RBA_REG_STM_ACCEN0_EN17_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN18 (RW) */
#define RBA_REG_STM_ACCEN0_EN18_POS                                        RBA_REG_STM_UL(18)
#define RBA_REG_STM_ACCEN0_EN18_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN19 (RW) */
#define RBA_REG_STM_ACCEN0_EN19_POS                                        RBA_REG_STM_UL(19)
#define RBA_REG_STM_ACCEN0_EN19_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN20 (RW) */
#define RBA_REG_STM_ACCEN0_EN20_POS                                        RBA_REG_STM_UL(20)
#define RBA_REG_STM_ACCEN0_EN20_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN21 (RW) */
#define RBA_REG_STM_ACCEN0_EN21_POS                                        RBA_REG_STM_UL(21)
#define RBA_REG_STM_ACCEN0_EN21_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN22 (RW) */
#define RBA_REG_STM_ACCEN0_EN22_POS                                        RBA_REG_STM_UL(22)
#define RBA_REG_STM_ACCEN0_EN22_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN23 (RW) */
#define RBA_REG_STM_ACCEN0_EN23_POS                                        RBA_REG_STM_UL(23)
#define RBA_REG_STM_ACCEN0_EN23_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN24 (RW) */
#define RBA_REG_STM_ACCEN0_EN24_POS                                        RBA_REG_STM_UL(24)
#define RBA_REG_STM_ACCEN0_EN24_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN25 (RW) */
#define RBA_REG_STM_ACCEN0_EN25_POS                                        RBA_REG_STM_UL(25)
#define RBA_REG_STM_ACCEN0_EN25_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN26 (RW) */
#define RBA_REG_STM_ACCEN0_EN26_POS                                        RBA_REG_STM_UL(26)
#define RBA_REG_STM_ACCEN0_EN26_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN27 (RW) */
#define RBA_REG_STM_ACCEN0_EN27_POS                                        RBA_REG_STM_UL(27)
#define RBA_REG_STM_ACCEN0_EN27_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN28 (RW) */
#define RBA_REG_STM_ACCEN0_EN28_POS                                        RBA_REG_STM_UL(28)
#define RBA_REG_STM_ACCEN0_EN28_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN29 (RW) */
#define RBA_REG_STM_ACCEN0_EN29_POS                                        RBA_REG_STM_UL(29)
#define RBA_REG_STM_ACCEN0_EN29_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN30 (RW) */
#define RBA_REG_STM_ACCEN0_EN30_POS                                        RBA_REG_STM_UL(30)
#define RBA_REG_STM_ACCEN0_EN30_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM_ACCEN0_EN31 (RW) */
#define RBA_REG_STM_ACCEN0_EN31_POS                                        RBA_REG_STM_UL(31)
#define RBA_REG_STM_ACCEN0_EN31_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_CLC_DISR (RW) */
#define RBA_REG_STM0_CLC_DISR_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_CLC_DISR_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM0_CLC_DISS (R) */
#define RBA_REG_STM0_CLC_DISS_POS                                          RBA_REG_STM_UL(1)
#define RBA_REG_STM0_CLC_DISS_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM0_CLC_EDIS (RW) */
#define RBA_REG_STM0_CLC_EDIS_POS                                          RBA_REG_STM_UL(3)
#define RBA_REG_STM0_CLC_EDIS_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ID_MODREV (R) */
#define RBA_REG_STM0_ID_MODREV_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM0_ID_MODREV_LEN                                         RBA_REG_STM_UL(8)

/* RBA_REG_STM0_ID_MODTYPE (R) */
#define RBA_REG_STM0_ID_MODTYPE_POS                                        RBA_REG_STM_UL(8)
#define RBA_REG_STM0_ID_MODTYPE_LEN                                        RBA_REG_STM_UL(8)

/* RBA_REG_STM0_ID_MODNUM (R) */
#define RBA_REG_STM0_ID_MODNUMBER_POS                                      RBA_REG_STM_UL(16)
#define RBA_REG_STM0_ID_MODNUMBER_LEN                                      RBA_REG_STM_UL(16)

/* RBA_REG_STM0_TIM0_STM (R) */
#define RBA_REG_STM0_TIM0_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM0_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM0_TIM1_STM (R) */
#define RBA_REG_STM0_TIM1_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM1_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM0_TIM2_STM (R) */
#define RBA_REG_STM0_TIM2_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM2_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM0_TIM3_STM (R) */
#define RBA_REG_STM0_TIM3_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM3_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM0_TIM4_STM (R) */
#define RBA_REG_STM0_TIM4_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM4_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM0_TIM5_STM (R) */
#define RBA_REG_STM0_TIM5_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM5_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM0_TIM6_STM (R) */
#define RBA_REG_STM0_TIM6_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM6_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM0_CAP_STMCAP (RH) */
#define RBA_REG_STM0_CAP_STMCAP_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM0_CAP_STMCAP_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM0_CMP0_CMPVAL (RW) */
#define RBA_REG_STM0_CMP0_CMPVAL_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM0_CMP0_CMPVAL_LEN                                       RBA_REG_STM_UL(32)

/* RBA_REG_STM0_CMP1_CMPVAL (RW) */
#define RBA_REG_STM0_CMP1_CMPVAL_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM0_CMP1_CMPVAL_LEN                                       RBA_REG_STM_UL(32)

/* RBA_REG_STM0_CMCON_MSIZE0 (RW) */
#define RBA_REG_STM0_CMCON_MSIZE0_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM0_CMCON_MSIZE0_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM0_CMCON_MSTART0 (RW) */
#define RBA_REG_STM0_CMCON_MSTART0_POS                                     RBA_REG_STM_UL(8)
#define RBA_REG_STM0_CMCON_MSTART0_LEN                                     RBA_REG_STM_UL(5)

/* RBA_REG_STM0_CMCON_MSIZE1 (RW) */
#define RBA_REG_STM0_CMCON_MSIZE1_POS                                      RBA_REG_STM_UL(16)
#define RBA_REG_STM0_CMCON_MSIZE1_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM0_CMCON_MSTART1 (RW) */
#define RBA_REG_STM0_CMCON_MSTART1_POS                                     RBA_REG_STM_UL(24)
#define RBA_REG_STM0_CMCON_MSTART1_LEN                                     RBA_REG_STM_UL(5)

/* RBA_REG_STM0_ICR_CMP0EN (RW) */
#define RBA_REG_STM0_ICR_CMP0EN_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM0_ICR_CMP0EN_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ICR_CMP0IR (RH) */
#define RBA_REG_STM0_ICR_CMP0IR_POS                                        RBA_REG_STM_UL(1)
#define RBA_REG_STM0_ICR_CMP0IR_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ICR_CMP0OS (RW) */
#define RBA_REG_STM0_ICR_CMP0OS_POS                                        RBA_REG_STM_UL(2)
#define RBA_REG_STM0_ICR_CMP0OS_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ICR_CMP1EN (RW) */
#define RBA_REG_STM0_ICR_CMP1EN_POS                                        RBA_REG_STM_UL(4)
#define RBA_REG_STM0_ICR_CMP1EN_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ICR_CMP1IR (RH) */
#define RBA_REG_STM0_ICR_CMP1IR_POS                                        RBA_REG_STM_UL(5)
#define RBA_REG_STM0_ICR_CMP1IR_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ICR_CMP1OS (RW) */
#define RBA_REG_STM0_ICR_CMP1OS_POS                                        RBA_REG_STM_UL(6)
#define RBA_REG_STM0_ICR_CMP1OS_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ISCR_CMP0IRR (W) */
#define RBA_REG_STM0_ISCR_CMP0IRR_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM0_ISCR_CMP0IRR_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ISCR_CMP0IRS (W) */
#define RBA_REG_STM0_ISCR_CMP0IRS_POS                                      RBA_REG_STM_UL(1)
#define RBA_REG_STM0_ISCR_CMP0IRS_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ISCR_CMP1IRR (W) */
#define RBA_REG_STM0_ISCR_CMP1IRR_POS                                      RBA_REG_STM_UL(2)
#define RBA_REG_STM0_ISCR_CMP1IRR_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ISCR_CMP1IRS (W) */
#define RBA_REG_STM0_ISCR_CMP1IRS_POS                                      RBA_REG_STM_UL(3)
#define RBA_REG_STM0_ISCR_CMP1IRS_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM0_TIM0SV_STM (R) */
#define RBA_REG_STM0_TIM0SV_STM_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM0_TIM0SV_STM_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM0_CAPSV_STMCAP (RH) */
#define RBA_REG_STM0_CAPSV_STMCAP_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM0_CAPSV_STMCAP_LEN                                      RBA_REG_STM_UL(32)

/* RBA_REG_STM0_OCS_SUS (RW) */
#define RBA_REG_STM0_OCS_SUS_POS                                           RBA_REG_STM_UL(24)
#define RBA_REG_STM0_OCS_SUS_LEN                                           RBA_REG_STM_UL(4)

/* RBA_REG_STM0_OCS_SUS_P (W) */
#define RBA_REG_STM0_OCS_SUS_P_POS                                         RBA_REG_STM_UL(28)
#define RBA_REG_STM0_OCS_SUS_P_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM0_OCS_SUSSTA (RH) */
#define RBA_REG_STM0_OCS_SUSSTA_POS                                        RBA_REG_STM_UL(29)
#define RBA_REG_STM0_OCS_SUSSTA_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_KRSTCLR_CLR (W) */
#define RBA_REG_STM0_KRSTCLR_CLR_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM0_KRSTCLR_CLR_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_KRST1_RST (RWH) */
#define RBA_REG_STM0_KRST1_RST_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM0_KRST1_RST_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM0_KRST0_RST (RWH) */
#define RBA_REG_STM0_KRST0_RST_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM0_KRST0_RST_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM0_KRST0_RSTSTAT (RW) */
#define RBA_REG_STM0_KRST0_RSTSTAT_POS                                     RBA_REG_STM_UL(1)
#define RBA_REG_STM0_KRST0_RSTSTAT_LEN                                     RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN0 (RW) */
#define RBA_REG_STM0_ACCEN0_EN0_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM0_ACCEN0_EN0_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN1 (RW) */
#define RBA_REG_STM0_ACCEN0_EN1_POS                                        RBA_REG_STM_UL(1)
#define RBA_REG_STM0_ACCEN0_EN1_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN2 (RW) */
#define RBA_REG_STM0_ACCEN0_EN2_POS                                        RBA_REG_STM_UL(2)
#define RBA_REG_STM0_ACCEN0_EN2_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN3 (RW) */
#define RBA_REG_STM0_ACCEN0_EN3_POS                                        RBA_REG_STM_UL(3)
#define RBA_REG_STM0_ACCEN0_EN3_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN4 (RW) */
#define RBA_REG_STM0_ACCEN0_EN4_POS                                        RBA_REG_STM_UL(4)
#define RBA_REG_STM0_ACCEN0_EN4_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN5 (RW) */
#define RBA_REG_STM0_ACCEN0_EN5_POS                                        RBA_REG_STM_UL(5)
#define RBA_REG_STM0_ACCEN0_EN5_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN6 (RW) */
#define RBA_REG_STM0_ACCEN0_EN6_POS                                        RBA_REG_STM_UL(6)
#define RBA_REG_STM0_ACCEN0_EN6_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN7 (RW) */
#define RBA_REG_STM0_ACCEN0_EN7_POS                                        RBA_REG_STM_UL(7)
#define RBA_REG_STM0_ACCEN0_EN7_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN8 (RW) */
#define RBA_REG_STM0_ACCEN0_EN8_POS                                        RBA_REG_STM_UL(8)
#define RBA_REG_STM0_ACCEN0_EN8_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN9 (RW) */
#define RBA_REG_STM0_ACCEN0_EN9_POS                                        RBA_REG_STM_UL(9)
#define RBA_REG_STM0_ACCEN0_EN9_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN10 (RW) */
#define RBA_REG_STM0_ACCEN0_EN10_POS                                       RBA_REG_STM_UL(10)
#define RBA_REG_STM0_ACCEN0_EN10_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN11 (RW) */
#define RBA_REG_STM0_ACCEN0_EN11_POS                                       RBA_REG_STM_UL(11)
#define RBA_REG_STM0_ACCEN0_EN11_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN12 (RW) */
#define RBA_REG_STM0_ACCEN0_EN12_POS                                       RBA_REG_STM_UL(12)
#define RBA_REG_STM0_ACCEN0_EN12_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN13 (RW) */
#define RBA_REG_STM0_ACCEN0_EN13_POS                                       RBA_REG_STM_UL(13)
#define RBA_REG_STM0_ACCEN0_EN13_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN14 (RW) */
#define RBA_REG_STM0_ACCEN0_EN14_POS                                       RBA_REG_STM_UL(14)
#define RBA_REG_STM0_ACCEN0_EN14_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN15 (RW) */
#define RBA_REG_STM0_ACCEN0_EN15_POS                                       RBA_REG_STM_UL(15)
#define RBA_REG_STM0_ACCEN0_EN15_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN16 (RW) */
#define RBA_REG_STM0_ACCEN0_EN16_POS                                       RBA_REG_STM_UL(16)
#define RBA_REG_STM0_ACCEN0_EN16_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN17 (RW) */
#define RBA_REG_STM0_ACCEN0_EN17_POS                                       RBA_REG_STM_UL(17)
#define RBA_REG_STM0_ACCEN0_EN17_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN18 (RW) */
#define RBA_REG_STM0_ACCEN0_EN18_POS                                       RBA_REG_STM_UL(18)
#define RBA_REG_STM0_ACCEN0_EN18_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN19 (RW) */
#define RBA_REG_STM0_ACCEN0_EN19_POS                                       RBA_REG_STM_UL(19)
#define RBA_REG_STM0_ACCEN0_EN19_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN20 (RW) */
#define RBA_REG_STM0_ACCEN0_EN20_POS                                       RBA_REG_STM_UL(20)
#define RBA_REG_STM0_ACCEN0_EN20_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN21 (RW) */
#define RBA_REG_STM0_ACCEN0_EN21_POS                                       RBA_REG_STM_UL(21)
#define RBA_REG_STM0_ACCEN0_EN21_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN22 (RW) */
#define RBA_REG_STM0_ACCEN0_EN22_POS                                       RBA_REG_STM_UL(22)
#define RBA_REG_STM0_ACCEN0_EN22_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN23 (RW) */
#define RBA_REG_STM0_ACCEN0_EN23_POS                                       RBA_REG_STM_UL(23)
#define RBA_REG_STM0_ACCEN0_EN23_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN24 (RW) */
#define RBA_REG_STM0_ACCEN0_EN24_POS                                       RBA_REG_STM_UL(24)
#define RBA_REG_STM0_ACCEN0_EN24_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN25 (RW) */
#define RBA_REG_STM0_ACCEN0_EN25_POS                                       RBA_REG_STM_UL(25)
#define RBA_REG_STM0_ACCEN0_EN25_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN26 (RW) */
#define RBA_REG_STM0_ACCEN0_EN26_POS                                       RBA_REG_STM_UL(26)
#define RBA_REG_STM0_ACCEN0_EN26_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN27 (RW) */
#define RBA_REG_STM0_ACCEN0_EN27_POS                                       RBA_REG_STM_UL(27)
#define RBA_REG_STM0_ACCEN0_EN27_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN28 (RW) */
#define RBA_REG_STM0_ACCEN0_EN28_POS                                       RBA_REG_STM_UL(28)
#define RBA_REG_STM0_ACCEN0_EN28_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN29 (RW) */
#define RBA_REG_STM0_ACCEN0_EN29_POS                                       RBA_REG_STM_UL(29)
#define RBA_REG_STM0_ACCEN0_EN29_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN30 (RW) */
#define RBA_REG_STM0_ACCEN0_EN30_POS                                       RBA_REG_STM_UL(30)
#define RBA_REG_STM0_ACCEN0_EN30_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM0_ACCEN0_EN31 (RW) */
#define RBA_REG_STM0_ACCEN0_EN31_POS                                       RBA_REG_STM_UL(31)
#define RBA_REG_STM0_ACCEN0_EN31_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_CLC_DISR (RW) */
#define RBA_REG_STM1_CLC_DISR_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_CLC_DISR_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM1_CLC_DISS (R) */
#define RBA_REG_STM1_CLC_DISS_POS                                          RBA_REG_STM_UL(1)
#define RBA_REG_STM1_CLC_DISS_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM1_CLC_EDIS (RW) */
#define RBA_REG_STM1_CLC_EDIS_POS                                          RBA_REG_STM_UL(3)
#define RBA_REG_STM1_CLC_EDIS_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ID_MODREV (R) */
#define RBA_REG_STM1_ID_MODREV_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM1_ID_MODREV_LEN                                         RBA_REG_STM_UL(8)

/* RBA_REG_STM1_ID_MODTYPE (R) */
#define RBA_REG_STM1_ID_MODTYPE_POS                                        RBA_REG_STM_UL(8)
#define RBA_REG_STM1_ID_MODTYPE_LEN                                        RBA_REG_STM_UL(8)

/* RBA_REG_STM1_ID_MODNUM (R) */
#define RBA_REG_STM1_ID_MODNUMBER_POS                                      RBA_REG_STM_UL(16)
#define RBA_REG_STM1_ID_MODNUMBER_LEN                                      RBA_REG_STM_UL(16)

/* RBA_REG_STM1_TIM0_STM (R) */
#define RBA_REG_STM1_TIM0_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM0_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM1_TIM1_STM (R) */
#define RBA_REG_STM1_TIM1_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM1_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM1_TIM2_STM (R) */
#define RBA_REG_STM1_TIM2_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM2_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM1_TIM3_STM (R) */
#define RBA_REG_STM1_TIM3_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM3_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM1_TIM4_STM (R) */
#define RBA_REG_STM1_TIM4_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM4_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM1_TIM5_STM (R) */
#define RBA_REG_STM1_TIM5_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM5_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM1_TIM6_STM (R) */
#define RBA_REG_STM1_TIM6_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM6_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM1_CAP_STMCAP (RH) */
#define RBA_REG_STM1_CAP_STMCAP_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM1_CAP_STMCAP_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM1_CMP0_CMPVAL (RW) */
#define RBA_REG_STM1_CMP0_CMPVAL_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM1_CMP0_CMPVAL_LEN                                       RBA_REG_STM_UL(32)

/* RBA_REG_STM1_CMP1_CMPVAL (RW) */
#define RBA_REG_STM1_CMP1_CMPVAL_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM1_CMP1_CMPVAL_LEN                                       RBA_REG_STM_UL(32)

/* RBA_REG_STM1_CMCON_MSIZE0 (RW) */
#define RBA_REG_STM1_CMCON_MSIZE0_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM1_CMCON_MSIZE0_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM1_CMCON_MSTART0 (RW) */
#define RBA_REG_STM1_CMCON_MSTART0_POS                                     RBA_REG_STM_UL(8)
#define RBA_REG_STM1_CMCON_MSTART0_LEN                                     RBA_REG_STM_UL(5)

/* RBA_REG_STM1_CMCON_MSIZE1 (RW) */
#define RBA_REG_STM1_CMCON_MSIZE1_POS                                      RBA_REG_STM_UL(16)
#define RBA_REG_STM1_CMCON_MSIZE1_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM1_CMCON_MSTART1 (RW) */
#define RBA_REG_STM1_CMCON_MSTART1_POS                                     RBA_REG_STM_UL(24)
#define RBA_REG_STM1_CMCON_MSTART1_LEN                                     RBA_REG_STM_UL(5)

/* RBA_REG_STM1_ICR_CMP0EN (RW) */
#define RBA_REG_STM1_ICR_CMP0EN_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM1_ICR_CMP0EN_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ICR_CMP0IR (RH) */
#define RBA_REG_STM1_ICR_CMP0IR_POS                                        RBA_REG_STM_UL(1)
#define RBA_REG_STM1_ICR_CMP0IR_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ICR_CMP0OS (RW) */
#define RBA_REG_STM1_ICR_CMP0OS_POS                                        RBA_REG_STM_UL(2)
#define RBA_REG_STM1_ICR_CMP0OS_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ICR_CMP1EN (RW) */
#define RBA_REG_STM1_ICR_CMP1EN_POS                                        RBA_REG_STM_UL(4)
#define RBA_REG_STM1_ICR_CMP1EN_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ICR_CMP1IR (RH) */
#define RBA_REG_STM1_ICR_CMP1IR_POS                                        RBA_REG_STM_UL(5)
#define RBA_REG_STM1_ICR_CMP1IR_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ICR_CMP1OS (RW) */
#define RBA_REG_STM1_ICR_CMP1OS_POS                                        RBA_REG_STM_UL(6)
#define RBA_REG_STM1_ICR_CMP1OS_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ISCR_CMP0IRR (W) */
#define RBA_REG_STM1_ISCR_CMP0IRR_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM1_ISCR_CMP0IRR_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ISCR_CMP0IRS (W) */
#define RBA_REG_STM1_ISCR_CMP0IRS_POS                                      RBA_REG_STM_UL(1)
#define RBA_REG_STM1_ISCR_CMP0IRS_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ISCR_CMP1IRR (W) */
#define RBA_REG_STM1_ISCR_CMP1IRR_POS                                      RBA_REG_STM_UL(2)
#define RBA_REG_STM1_ISCR_CMP1IRR_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ISCR_CMP1IRS (W) */
#define RBA_REG_STM1_ISCR_CMP1IRS_POS                                      RBA_REG_STM_UL(3)
#define RBA_REG_STM1_ISCR_CMP1IRS_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM1_TIM0SV_STM (R) */
#define RBA_REG_STM1_TIM0SV_STM_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM1_TIM0SV_STM_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM1_CAPSV_STMCAP (RH) */
#define RBA_REG_STM1_CAPSV_STMCAP_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM1_CAPSV_STMCAP_LEN                                      RBA_REG_STM_UL(32)

/* RBA_REG_STM1_OCS_SUS (RW) */
#define RBA_REG_STM1_OCS_SUS_POS                                           RBA_REG_STM_UL(24)
#define RBA_REG_STM1_OCS_SUS_LEN                                           RBA_REG_STM_UL(4)

/* RBA_REG_STM1_OCS_SUS_P (W) */
#define RBA_REG_STM1_OCS_SUS_P_POS                                         RBA_REG_STM_UL(28)
#define RBA_REG_STM1_OCS_SUS_P_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM1_OCS_SUSSTA (RH) */
#define RBA_REG_STM1_OCS_SUSSTA_POS                                        RBA_REG_STM_UL(29)
#define RBA_REG_STM1_OCS_SUSSTA_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_KRSTCLR_CLR (W) */
#define RBA_REG_STM1_KRSTCLR_CLR_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM1_KRSTCLR_CLR_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_KRST1_RST (RWH) */
#define RBA_REG_STM1_KRST1_RST_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM1_KRST1_RST_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM1_KRST0_RST (RWH) */
#define RBA_REG_STM1_KRST0_RST_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM1_KRST0_RST_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM1_KRST0_RSTSTAT (RW) */
#define RBA_REG_STM1_KRST0_RSTSTAT_POS                                     RBA_REG_STM_UL(1)
#define RBA_REG_STM1_KRST0_RSTSTAT_LEN                                     RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN0 (RW) */
#define RBA_REG_STM1_ACCEN0_EN0_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM1_ACCEN0_EN0_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN1 (RW) */
#define RBA_REG_STM1_ACCEN0_EN1_POS                                        RBA_REG_STM_UL(1)
#define RBA_REG_STM1_ACCEN0_EN1_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN2 (RW) */
#define RBA_REG_STM1_ACCEN0_EN2_POS                                        RBA_REG_STM_UL(2)
#define RBA_REG_STM1_ACCEN0_EN2_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN3 (RW) */
#define RBA_REG_STM1_ACCEN0_EN3_POS                                        RBA_REG_STM_UL(3)
#define RBA_REG_STM1_ACCEN0_EN3_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN4 (RW) */
#define RBA_REG_STM1_ACCEN0_EN4_POS                                        RBA_REG_STM_UL(4)
#define RBA_REG_STM1_ACCEN0_EN4_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN5 (RW) */
#define RBA_REG_STM1_ACCEN0_EN5_POS                                        RBA_REG_STM_UL(5)
#define RBA_REG_STM1_ACCEN0_EN5_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN6 (RW) */
#define RBA_REG_STM1_ACCEN0_EN6_POS                                        RBA_REG_STM_UL(6)
#define RBA_REG_STM1_ACCEN0_EN6_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN7 (RW) */
#define RBA_REG_STM1_ACCEN0_EN7_POS                                        RBA_REG_STM_UL(7)
#define RBA_REG_STM1_ACCEN0_EN7_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN8 (RW) */
#define RBA_REG_STM1_ACCEN0_EN8_POS                                        RBA_REG_STM_UL(8)
#define RBA_REG_STM1_ACCEN0_EN8_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN9 (RW) */
#define RBA_REG_STM1_ACCEN0_EN9_POS                                        RBA_REG_STM_UL(9)
#define RBA_REG_STM1_ACCEN0_EN9_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN10 (RW) */
#define RBA_REG_STM1_ACCEN0_EN10_POS                                       RBA_REG_STM_UL(10)
#define RBA_REG_STM1_ACCEN0_EN10_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN11 (RW) */
#define RBA_REG_STM1_ACCEN0_EN11_POS                                       RBA_REG_STM_UL(11)
#define RBA_REG_STM1_ACCEN0_EN11_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN12 (RW) */
#define RBA_REG_STM1_ACCEN0_EN12_POS                                       RBA_REG_STM_UL(12)
#define RBA_REG_STM1_ACCEN0_EN12_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN13 (RW) */
#define RBA_REG_STM1_ACCEN0_EN13_POS                                       RBA_REG_STM_UL(13)
#define RBA_REG_STM1_ACCEN0_EN13_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN14 (RW) */
#define RBA_REG_STM1_ACCEN0_EN14_POS                                       RBA_REG_STM_UL(14)
#define RBA_REG_STM1_ACCEN0_EN14_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN15 (RW) */
#define RBA_REG_STM1_ACCEN0_EN15_POS                                       RBA_REG_STM_UL(15)
#define RBA_REG_STM1_ACCEN0_EN15_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN16 (RW) */
#define RBA_REG_STM1_ACCEN0_EN16_POS                                       RBA_REG_STM_UL(16)
#define RBA_REG_STM1_ACCEN0_EN16_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN17 (RW) */
#define RBA_REG_STM1_ACCEN0_EN17_POS                                       RBA_REG_STM_UL(17)
#define RBA_REG_STM1_ACCEN0_EN17_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN18 (RW) */
#define RBA_REG_STM1_ACCEN0_EN18_POS                                       RBA_REG_STM_UL(18)
#define RBA_REG_STM1_ACCEN0_EN18_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN19 (RW) */
#define RBA_REG_STM1_ACCEN0_EN19_POS                                       RBA_REG_STM_UL(19)
#define RBA_REG_STM1_ACCEN0_EN19_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN20 (RW) */
#define RBA_REG_STM1_ACCEN0_EN20_POS                                       RBA_REG_STM_UL(20)
#define RBA_REG_STM1_ACCEN0_EN20_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN21 (RW) */
#define RBA_REG_STM1_ACCEN0_EN21_POS                                       RBA_REG_STM_UL(21)
#define RBA_REG_STM1_ACCEN0_EN21_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN22 (RW) */
#define RBA_REG_STM1_ACCEN0_EN22_POS                                       RBA_REG_STM_UL(22)
#define RBA_REG_STM1_ACCEN0_EN22_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN23 (RW) */
#define RBA_REG_STM1_ACCEN0_EN23_POS                                       RBA_REG_STM_UL(23)
#define RBA_REG_STM1_ACCEN0_EN23_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN24 (RW) */
#define RBA_REG_STM1_ACCEN0_EN24_POS                                       RBA_REG_STM_UL(24)
#define RBA_REG_STM1_ACCEN0_EN24_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN25 (RW) */
#define RBA_REG_STM1_ACCEN0_EN25_POS                                       RBA_REG_STM_UL(25)
#define RBA_REG_STM1_ACCEN0_EN25_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN26 (RW) */
#define RBA_REG_STM1_ACCEN0_EN26_POS                                       RBA_REG_STM_UL(26)
#define RBA_REG_STM1_ACCEN0_EN26_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN27 (RW) */
#define RBA_REG_STM1_ACCEN0_EN27_POS                                       RBA_REG_STM_UL(27)
#define RBA_REG_STM1_ACCEN0_EN27_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN28 (RW) */
#define RBA_REG_STM1_ACCEN0_EN28_POS                                       RBA_REG_STM_UL(28)
#define RBA_REG_STM1_ACCEN0_EN28_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN29 (RW) */
#define RBA_REG_STM1_ACCEN0_EN29_POS                                       RBA_REG_STM_UL(29)
#define RBA_REG_STM1_ACCEN0_EN29_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN30 (RW) */
#define RBA_REG_STM1_ACCEN0_EN30_POS                                       RBA_REG_STM_UL(30)
#define RBA_REG_STM1_ACCEN0_EN30_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM1_ACCEN0_EN31 (RW) */
#define RBA_REG_STM1_ACCEN0_EN31_POS                                       RBA_REG_STM_UL(31)
#define RBA_REG_STM1_ACCEN0_EN31_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_CLC_DISR (RW) */
#define RBA_REG_STM2_CLC_DISR_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_CLC_DISR_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM2_CLC_DISS (R) */
#define RBA_REG_STM2_CLC_DISS_POS                                          RBA_REG_STM_UL(1)
#define RBA_REG_STM2_CLC_DISS_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM2_CLC_EDIS (RW) */
#define RBA_REG_STM2_CLC_EDIS_POS                                          RBA_REG_STM_UL(3)
#define RBA_REG_STM2_CLC_EDIS_LEN                                          RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ID_MODREV (R) */
#define RBA_REG_STM2_ID_MODREV_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM2_ID_MODREV_LEN                                         RBA_REG_STM_UL(8)

/* RBA_REG_STM2_ID_MODTYPE (R) */
#define RBA_REG_STM2_ID_MODTYPE_POS                                        RBA_REG_STM_UL(8)
#define RBA_REG_STM2_ID_MODTYPE_LEN                                        RBA_REG_STM_UL(8)

/* RBA_REG_STM2_ID_MODNUM (R) */
#define RBA_REG_STM2_ID_MODNUMBER_POS                                      RBA_REG_STM_UL(16)
#define RBA_REG_STM2_ID_MODNUMBER_LEN                                      RBA_REG_STM_UL(16)

/* RBA_REG_STM2_TIM0_STM (R) */
#define RBA_REG_STM2_TIM0_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM0_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM2_TIM1_STM (R) */
#define RBA_REG_STM2_TIM1_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM1_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM2_TIM2_STM (R) */
#define RBA_REG_STM2_TIM2_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM2_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM2_TIM3_STM (R) */
#define RBA_REG_STM2_TIM3_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM3_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM2_TIM4_STM (R) */
#define RBA_REG_STM2_TIM4_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM4_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM2_TIM5_STM (R) */
#define RBA_REG_STM2_TIM5_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM5_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM2_TIM6_STM (R) */
#define RBA_REG_STM2_TIM6_STM_POS                                          RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM6_STM_LEN                                          RBA_REG_STM_UL(32)

/* RBA_REG_STM2_CAP_STMCAP (RH) */
#define RBA_REG_STM2_CAP_STMCAP_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM2_CAP_STMCAP_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM2_CMP0_CMPVAL (RW) */
#define RBA_REG_STM2_CMP0_CMPVAL_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM2_CMP0_CMPVAL_LEN                                       RBA_REG_STM_UL(32)

/* RBA_REG_STM2_CMP1_CMPVAL (RW) */
#define RBA_REG_STM2_CMP1_CMPVAL_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM2_CMP1_CMPVAL_LEN                                       RBA_REG_STM_UL(32)

/* RBA_REG_STM2_CMCON_MSIZE0 (RW) */
#define RBA_REG_STM2_CMCON_MSIZE0_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM2_CMCON_MSIZE0_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM2_CMCON_MSTART0 (RW) */
#define RBA_REG_STM2_CMCON_MSTART0_POS                                     RBA_REG_STM_UL(8)
#define RBA_REG_STM2_CMCON_MSTART0_LEN                                     RBA_REG_STM_UL(5)

/* RBA_REG_STM2_CMCON_MSIZE1 (RW) */
#define RBA_REG_STM2_CMCON_MSIZE1_POS                                      RBA_REG_STM_UL(16)
#define RBA_REG_STM2_CMCON_MSIZE1_LEN                                      RBA_REG_STM_UL(5)

/* RBA_REG_STM2_CMCON_MSTART1 (RW) */
#define RBA_REG_STM2_CMCON_MSTART1_POS                                     RBA_REG_STM_UL(24)
#define RBA_REG_STM2_CMCON_MSTART1_LEN                                     RBA_REG_STM_UL(5)

/* RBA_REG_STM2_ICR_CMP0EN (RW) */
#define RBA_REG_STM2_ICR_CMP0EN_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM2_ICR_CMP0EN_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ICR_CMP0IR (RH) */
#define RBA_REG_STM2_ICR_CMP0IR_POS                                        RBA_REG_STM_UL(1)
#define RBA_REG_STM2_ICR_CMP0IR_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ICR_CMP0OS (RW) */
#define RBA_REG_STM2_ICR_CMP0OS_POS                                        RBA_REG_STM_UL(2)
#define RBA_REG_STM2_ICR_CMP0OS_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ICR_CMP1EN (RW) */
#define RBA_REG_STM2_ICR_CMP1EN_POS                                        RBA_REG_STM_UL(4)
#define RBA_REG_STM2_ICR_CMP1EN_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ICR_CMP1IR (RH) */
#define RBA_REG_STM2_ICR_CMP1IR_POS                                        RBA_REG_STM_UL(5)
#define RBA_REG_STM2_ICR_CMP1IR_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ICR_CMP1OS (RW) */
#define RBA_REG_STM2_ICR_CMP1OS_POS                                        RBA_REG_STM_UL(6)
#define RBA_REG_STM2_ICR_CMP1OS_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ISCR_CMP0IRR (W) */
#define RBA_REG_STM2_ISCR_CMP0IRR_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM2_ISCR_CMP0IRR_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ISCR_CMP0IRS (W) */
#define RBA_REG_STM2_ISCR_CMP0IRS_POS                                      RBA_REG_STM_UL(1)
#define RBA_REG_STM2_ISCR_CMP0IRS_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ISCR_CMP1IRR (W) */
#define RBA_REG_STM2_ISCR_CMP1IRR_POS                                      RBA_REG_STM_UL(2)
#define RBA_REG_STM2_ISCR_CMP1IRR_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ISCR_CMP1IRS (W) */
#define RBA_REG_STM2_ISCR_CMP1IRS_POS                                      RBA_REG_STM_UL(3)
#define RBA_REG_STM2_ISCR_CMP1IRS_LEN                                      RBA_REG_STM_UL(1)

/* RBA_REG_STM2_TIM0SV_STM (R) */
#define RBA_REG_STM2_TIM0SV_STM_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM2_TIM0SV_STM_LEN                                        RBA_REG_STM_UL(32)

/* RBA_REG_STM2_CAPSV_STMCAP (RH) */
#define RBA_REG_STM2_CAPSV_STMCAP_POS                                      RBA_REG_STM_UL(0)
#define RBA_REG_STM2_CAPSV_STMCAP_LEN                                      RBA_REG_STM_UL(32)

/* RBA_REG_STM2_OCS_SUS (RW) */
#define RBA_REG_STM2_OCS_SUS_POS                                           RBA_REG_STM_UL(24)
#define RBA_REG_STM2_OCS_SUS_LEN                                           RBA_REG_STM_UL(4)

/* RBA_REG_STM2_OCS_SUS_P (W) */
#define RBA_REG_STM2_OCS_SUS_P_POS                                         RBA_REG_STM_UL(28)
#define RBA_REG_STM2_OCS_SUS_P_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM2_OCS_SUSSTA (RH) */
#define RBA_REG_STM2_OCS_SUSSTA_POS                                        RBA_REG_STM_UL(29)
#define RBA_REG_STM2_OCS_SUSSTA_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_KRSTCLR_CLR (W) */
#define RBA_REG_STM2_KRSTCLR_CLR_POS                                       RBA_REG_STM_UL(0)
#define RBA_REG_STM2_KRSTCLR_CLR_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_KRST1_RST (RWH) */
#define RBA_REG_STM2_KRST1_RST_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM2_KRST1_RST_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM2_KRST0_RST (RWH) */
#define RBA_REG_STM2_KRST0_RST_POS                                         RBA_REG_STM_UL(0)
#define RBA_REG_STM2_KRST0_RST_LEN                                         RBA_REG_STM_UL(1)

/* RBA_REG_STM2_KRST0_RSTSTAT (RW) */
#define RBA_REG_STM2_KRST0_RSTSTAT_POS                                     RBA_REG_STM_UL(1)
#define RBA_REG_STM2_KRST0_RSTSTAT_LEN                                     RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN0 (RW) */
#define RBA_REG_STM2_ACCEN0_EN0_POS                                        RBA_REG_STM_UL(0)
#define RBA_REG_STM2_ACCEN0_EN0_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN1 (RW) */
#define RBA_REG_STM2_ACCEN0_EN1_POS                                        RBA_REG_STM_UL(1)
#define RBA_REG_STM2_ACCEN0_EN1_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN2 (RW) */
#define RBA_REG_STM2_ACCEN0_EN2_POS                                        RBA_REG_STM_UL(2)
#define RBA_REG_STM2_ACCEN0_EN2_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN3 (RW) */
#define RBA_REG_STM2_ACCEN0_EN3_POS                                        RBA_REG_STM_UL(3)
#define RBA_REG_STM2_ACCEN0_EN3_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN4 (RW) */
#define RBA_REG_STM2_ACCEN0_EN4_POS                                        RBA_REG_STM_UL(4)
#define RBA_REG_STM2_ACCEN0_EN4_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN5 (RW) */
#define RBA_REG_STM2_ACCEN0_EN5_POS                                        RBA_REG_STM_UL(5)
#define RBA_REG_STM2_ACCEN0_EN5_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN6 (RW) */
#define RBA_REG_STM2_ACCEN0_EN6_POS                                        RBA_REG_STM_UL(6)
#define RBA_REG_STM2_ACCEN0_EN6_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN7 (RW) */
#define RBA_REG_STM2_ACCEN0_EN7_POS                                        RBA_REG_STM_UL(7)
#define RBA_REG_STM2_ACCEN0_EN7_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN8 (RW) */
#define RBA_REG_STM2_ACCEN0_EN8_POS                                        RBA_REG_STM_UL(8)
#define RBA_REG_STM2_ACCEN0_EN8_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN9 (RW) */
#define RBA_REG_STM2_ACCEN0_EN9_POS                                        RBA_REG_STM_UL(9)
#define RBA_REG_STM2_ACCEN0_EN9_LEN                                        RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN10 (RW) */
#define RBA_REG_STM2_ACCEN0_EN10_POS                                       RBA_REG_STM_UL(10)
#define RBA_REG_STM2_ACCEN0_EN10_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN11 (RW) */
#define RBA_REG_STM2_ACCEN0_EN11_POS                                       RBA_REG_STM_UL(11)
#define RBA_REG_STM2_ACCEN0_EN11_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN12 (RW) */
#define RBA_REG_STM2_ACCEN0_EN12_POS                                       RBA_REG_STM_UL(12)
#define RBA_REG_STM2_ACCEN0_EN12_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN13 (RW) */
#define RBA_REG_STM2_ACCEN0_EN13_POS                                       RBA_REG_STM_UL(13)
#define RBA_REG_STM2_ACCEN0_EN13_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN14 (RW) */
#define RBA_REG_STM2_ACCEN0_EN14_POS                                       RBA_REG_STM_UL(14)
#define RBA_REG_STM2_ACCEN0_EN14_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN15 (RW) */
#define RBA_REG_STM2_ACCEN0_EN15_POS                                       RBA_REG_STM_UL(15)
#define RBA_REG_STM2_ACCEN0_EN15_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN16 (RW) */
#define RBA_REG_STM2_ACCEN0_EN16_POS                                       RBA_REG_STM_UL(16)
#define RBA_REG_STM2_ACCEN0_EN16_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN17 (RW) */
#define RBA_REG_STM2_ACCEN0_EN17_POS                                       RBA_REG_STM_UL(17)
#define RBA_REG_STM2_ACCEN0_EN17_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN18 (RW) */
#define RBA_REG_STM2_ACCEN0_EN18_POS                                       RBA_REG_STM_UL(18)
#define RBA_REG_STM2_ACCEN0_EN18_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN19 (RW) */
#define RBA_REG_STM2_ACCEN0_EN19_POS                                       RBA_REG_STM_UL(19)
#define RBA_REG_STM2_ACCEN0_EN19_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN20 (RW) */
#define RBA_REG_STM2_ACCEN0_EN20_POS                                       RBA_REG_STM_UL(20)
#define RBA_REG_STM2_ACCEN0_EN20_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN21 (RW) */
#define RBA_REG_STM2_ACCEN0_EN21_POS                                       RBA_REG_STM_UL(21)
#define RBA_REG_STM2_ACCEN0_EN21_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN22 (RW) */
#define RBA_REG_STM2_ACCEN0_EN22_POS                                       RBA_REG_STM_UL(22)
#define RBA_REG_STM2_ACCEN0_EN22_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN23 (RW) */
#define RBA_REG_STM2_ACCEN0_EN23_POS                                       RBA_REG_STM_UL(23)
#define RBA_REG_STM2_ACCEN0_EN23_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN24 (RW) */
#define RBA_REG_STM2_ACCEN0_EN24_POS                                       RBA_REG_STM_UL(24)
#define RBA_REG_STM2_ACCEN0_EN24_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN25 (RW) */
#define RBA_REG_STM2_ACCEN0_EN25_POS                                       RBA_REG_STM_UL(25)
#define RBA_REG_STM2_ACCEN0_EN25_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN26 (RW) */
#define RBA_REG_STM2_ACCEN0_EN26_POS                                       RBA_REG_STM_UL(26)
#define RBA_REG_STM2_ACCEN0_EN26_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN27 (RW) */
#define RBA_REG_STM2_ACCEN0_EN27_POS                                       RBA_REG_STM_UL(27)
#define RBA_REG_STM2_ACCEN0_EN27_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN28 (RW) */
#define RBA_REG_STM2_ACCEN0_EN28_POS                                       RBA_REG_STM_UL(28)
#define RBA_REG_STM2_ACCEN0_EN28_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN29 (RW) */
#define RBA_REG_STM2_ACCEN0_EN29_POS                                       RBA_REG_STM_UL(29)
#define RBA_REG_STM2_ACCEN0_EN29_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN30 (RW) */
#define RBA_REG_STM2_ACCEN0_EN30_POS                                       RBA_REG_STM_UL(30)
#define RBA_REG_STM2_ACCEN0_EN30_LEN                                       RBA_REG_STM_UL(1)

/* RBA_REG_STM2_ACCEN0_EN31 (RW) */
#define RBA_REG_STM2_ACCEN0_EN31_POS                                       RBA_REG_STM_UL(31)
#define RBA_REG_STM2_ACCEN0_EN31_LEN                                       RBA_REG_STM_UL(1)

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
