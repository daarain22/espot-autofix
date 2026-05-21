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

 #ifndef RBA_FCE_IFX_DEV3D_H
 #define RBA_FCE_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FCE_UL(x) x##UL

typedef struct
{
    volatile uint32 IR;
    volatile uint32 RES;
    volatile uint32 CFG;
    volatile uint32 STS;
    volatile uint32 LENGTH;
    volatile uint32 CHECK;
    volatile uint32 CRC;
    volatile uint32 CTR;
} rba_Reg_FCE_Input_CRC_tst;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FCE on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF0003F00] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0003F04...0xF0003F07] : reserved space
    volatile uint32 ID;                                              //[0xF0003F08] : Module Identification Register
    volatile uint32 RESERVED1[5];                                    //[0xF0003F0C...0xF0003F1F] : reserved space
    rba_Reg_FCE_Input_CRC_tst      CRC[4];
    volatile uint32 RESERVED2[19];                                   //[0xF0003FA0...0xF0003FEB] : reserved space
    volatile uint32 KRSTCLR;                                         //[0xF0003FEC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0003FF0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0003FF4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF0003FF8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF0003FFC] : Access Enable Register 0
} rba_Reg_FCE_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FCE_tst FCE              RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_FCE_CLC_DISR (RW) */
#define RBA_REG_FCE_CLC_DISR_POS                                           RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_CLC_DISR_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CLC_DISS (RH) */
#define RBA_REG_FCE_CLC_DISS_POS                                           RBA_REG_FCE_UL(1)
#define RBA_REG_FCE_CLC_DISS_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ID_MOD_REV (R) */
#define RBA_REG_FCE_ID_MODREV_POS                                          RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_ID_MODREV_LEN                                          RBA_REG_FCE_UL(8)

/* RBA_REG_FCE_ID_MOD_TYPE (R) */
#define RBA_REG_FCE_ID_MODTYPE_POS                                         RBA_REG_FCE_UL(8)
#define RBA_REG_FCE_ID_MODTYPE_LEN                                         RBA_REG_FCE_UL(8)

/* RBA_REG_FCE_ID_MOD_NUMBER (R) */
#define RBA_REG_FCE_ID_MODNUMBER_POS                                       RBA_REG_FCE_UL(16)
#define RBA_REG_FCE_ID_MODNUMBER_LEN                                       RBA_REG_FCE_UL(16)

/* RBA_REG_FCE_IRx_IR (RW) */
#define RBA_REG_FCE_IRx_IR_POS                                             RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_IRx_IR_LEN                                             RBA_REG_FCE_UL(32)

/* RBA_REG_FCE_RESx_RES (RH) */
#define RBA_REG_FCE_RESx_RES_POS                                           RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_RESx_RES_LEN                                           RBA_REG_FCE_UL(32)

/* RBA_REG_FCE_CFGx_CMI (RW) */
#define RBA_REG_FCE_CFGx_CMI_POS                                           RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_CFGx_CMI_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_CEI (RW) */
#define RBA_REG_FCE_CFGx_CEI_POS                                           RBA_REG_FCE_UL(1)
#define RBA_REG_FCE_CFGx_CEI_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_LEI (RW) */
#define RBA_REG_FCE_CFGx_LEI_POS                                           RBA_REG_FCE_UL(2)
#define RBA_REG_FCE_CFGx_LEI_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_BEI (RW) */
#define RBA_REG_FCE_CFGx_BEI_POS                                           RBA_REG_FCE_UL(3)
#define RBA_REG_FCE_CFGx_BEI_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_CCE (RW) */
#define RBA_REG_FCE_CFGx_CCE_POS                                           RBA_REG_FCE_UL(4)
#define RBA_REG_FCE_CFGx_CCE_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_ALR (RW) */
#define RBA_REG_FCE_CFGx_ALR_POS                                           RBA_REG_FCE_UL(5)
#define RBA_REG_FCE_CFGx_ALR_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_REFIN (RW) */
#define RBA_REG_FCE_CFGx_REFIN_POS                                         RBA_REG_FCE_UL(8)
#define RBA_REG_FCE_CFGx_REFIN_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_REFOUT (RW) */
#define RBA_REG_FCE_CFGx_REFOUT_POS                                        RBA_REG_FCE_UL(9)
#define RBA_REG_FCE_CFGx_REFOUT_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CFGx_XSEL (RW) */
#define RBA_REG_FCE_CFGx_XSEL_POS                                          RBA_REG_FCE_UL(10)
#define RBA_REG_FCE_CFGx_XSEL_LEN                                          RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_STSx_CMF (RWH) */
#define RBA_REG_FCE_STSx_CMF_POS                                           RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_STSx_CMF_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_STSx_CEF (RWH) */
#define RBA_REG_FCE_STSx_CEF_POS                                           RBA_REG_FCE_UL(1)
#define RBA_REG_FCE_STSx_CEF_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_STSx_LEF (RWH) */
#define RBA_REG_FCE_STSx_LEF_POS                                           RBA_REG_FCE_UL(2)
#define RBA_REG_FCE_STSx_LEF_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_STSx_BEF (RWH) */
#define RBA_REG_FCE_STSx_BEF_POS                                           RBA_REG_FCE_UL(3)
#define RBA_REG_FCE_STSx_BEF_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_LENGTHx_LENGTH (RWH) */
#define RBA_REG_FCE_LENGTHx_LENGTH_POS                                     RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_LENGTHx_LENGTH_LEN                                     RBA_REG_FCE_UL(16)

/* RBA_REG_FCE_CHECKx_CHECK (RW) */
#define RBA_REG_FCE_CHECKx_CHECK_POS                                       RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_CHECKx_CHECK_LEN                                       RBA_REG_FCE_UL(32)

/* RBA_REG_FCE_CRCx_CRC (RWH) */
#define RBA_REG_FCE_CRCx_CRC_POS                                           RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_CRCx_CRC_LEN                                           RBA_REG_FCE_UL(32)

/* RBA_REG_FCE_CTRx_FCM (RW) */
#define RBA_REG_FCE_CTRx_FCM_POS                                           RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_CTRx_FCM_LEN                                           RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CTRx_FRM_CFG (RW) */
#define RBA_REG_FCE_CTRx_FRM_CFG_POS                                       RBA_REG_FCE_UL(1)
#define RBA_REG_FCE_CTRx_FRM_CFG_LEN                                       RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_CTRx_FRM_CHECK (RW) */
#define RBA_REG_FCE_CTRx_FRM_CHECK_POS                                     RBA_REG_FCE_UL(2)
#define RBA_REG_FCE_CTRx_FRM_CHECK_LEN                                     RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_KRSTCLR_CLR (W) */
#define RBA_REG_FCE_KRSTCLR_CLR_POS                                        RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_KRSTCLR_CLR_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_KRST1_RST (RWH) */
#define RBA_REG_FCE_KRST1_RST_POS                                          RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_KRST1_RST_LEN                                          RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_KRST0_RST (RWH) */
#define RBA_REG_FCE_KRST0_RST_POS                                          RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_KRST0_RST_LEN                                          RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_KRST0_RSTSTAT (RW) */
#define RBA_REG_FCE_KRST0_RSTSTAT_POS                                      RBA_REG_FCE_UL(1)
#define RBA_REG_FCE_KRST0_RSTSTAT_LEN                                      RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN0 (RW) */
#define RBA_REG_FCE_ACCEN0_EN0_POS                                         RBA_REG_FCE_UL(0)
#define RBA_REG_FCE_ACCEN0_EN0_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN1 (RW) */
#define RBA_REG_FCE_ACCEN0_EN1_POS                                         RBA_REG_FCE_UL(1)
#define RBA_REG_FCE_ACCEN0_EN1_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN2 (RW) */
#define RBA_REG_FCE_ACCEN0_EN2_POS                                         RBA_REG_FCE_UL(2)
#define RBA_REG_FCE_ACCEN0_EN2_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN3 (RW) */
#define RBA_REG_FCE_ACCEN0_EN3_POS                                         RBA_REG_FCE_UL(3)
#define RBA_REG_FCE_ACCEN0_EN3_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN4 (RW) */
#define RBA_REG_FCE_ACCEN0_EN4_POS                                         RBA_REG_FCE_UL(4)
#define RBA_REG_FCE_ACCEN0_EN4_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN5 (RW) */
#define RBA_REG_FCE_ACCEN0_EN5_POS                                         RBA_REG_FCE_UL(5)
#define RBA_REG_FCE_ACCEN0_EN5_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN6 (RW) */
#define RBA_REG_FCE_ACCEN0_EN6_POS                                         RBA_REG_FCE_UL(6)
#define RBA_REG_FCE_ACCEN0_EN6_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN7 (RW) */
#define RBA_REG_FCE_ACCEN0_EN7_POS                                         RBA_REG_FCE_UL(7)
#define RBA_REG_FCE_ACCEN0_EN7_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN8 (RW) */
#define RBA_REG_FCE_ACCEN0_EN8_POS                                         RBA_REG_FCE_UL(8)
#define RBA_REG_FCE_ACCEN0_EN8_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN9 (RW) */
#define RBA_REG_FCE_ACCEN0_EN9_POS                                         RBA_REG_FCE_UL(9)
#define RBA_REG_FCE_ACCEN0_EN9_LEN                                         RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN10 (RW) */
#define RBA_REG_FCE_ACCEN0_EN10_POS                                        RBA_REG_FCE_UL(10)
#define RBA_REG_FCE_ACCEN0_EN10_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN11 (RW) */
#define RBA_REG_FCE_ACCEN0_EN11_POS                                        RBA_REG_FCE_UL(11)
#define RBA_REG_FCE_ACCEN0_EN11_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN12 (RW) */
#define RBA_REG_FCE_ACCEN0_EN12_POS                                        RBA_REG_FCE_UL(12)
#define RBA_REG_FCE_ACCEN0_EN12_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN13 (RW) */
#define RBA_REG_FCE_ACCEN0_EN13_POS                                        RBA_REG_FCE_UL(13)
#define RBA_REG_FCE_ACCEN0_EN13_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN14 (RW) */
#define RBA_REG_FCE_ACCEN0_EN14_POS                                        RBA_REG_FCE_UL(14)
#define RBA_REG_FCE_ACCEN0_EN14_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN15 (RW) */
#define RBA_REG_FCE_ACCEN0_EN15_POS                                        RBA_REG_FCE_UL(15)
#define RBA_REG_FCE_ACCEN0_EN15_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN16 (RW) */
#define RBA_REG_FCE_ACCEN0_EN16_POS                                        RBA_REG_FCE_UL(16)
#define RBA_REG_FCE_ACCEN0_EN16_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN17 (RW) */
#define RBA_REG_FCE_ACCEN0_EN17_POS                                        RBA_REG_FCE_UL(17)
#define RBA_REG_FCE_ACCEN0_EN17_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN18 (RW) */
#define RBA_REG_FCE_ACCEN0_EN18_POS                                        RBA_REG_FCE_UL(18)
#define RBA_REG_FCE_ACCEN0_EN18_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN19 (RW) */
#define RBA_REG_FCE_ACCEN0_EN19_POS                                        RBA_REG_FCE_UL(19)
#define RBA_REG_FCE_ACCEN0_EN19_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN20 (RW) */
#define RBA_REG_FCE_ACCEN0_EN20_POS                                        RBA_REG_FCE_UL(20)
#define RBA_REG_FCE_ACCEN0_EN20_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN21 (RW) */
#define RBA_REG_FCE_ACCEN0_EN21_POS                                        RBA_REG_FCE_UL(21)
#define RBA_REG_FCE_ACCEN0_EN21_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN22 (RW) */
#define RBA_REG_FCE_ACCEN0_EN22_POS                                        RBA_REG_FCE_UL(22)
#define RBA_REG_FCE_ACCEN0_EN22_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN23 (RW) */
#define RBA_REG_FCE_ACCEN0_EN23_POS                                        RBA_REG_FCE_UL(23)
#define RBA_REG_FCE_ACCEN0_EN23_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN24 (RW) */
#define RBA_REG_FCE_ACCEN0_EN24_POS                                        RBA_REG_FCE_UL(24)
#define RBA_REG_FCE_ACCEN0_EN24_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN25 (RW) */
#define RBA_REG_FCE_ACCEN0_EN25_POS                                        RBA_REG_FCE_UL(25)
#define RBA_REG_FCE_ACCEN0_EN25_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN26 (RW) */
#define RBA_REG_FCE_ACCEN0_EN26_POS                                        RBA_REG_FCE_UL(26)
#define RBA_REG_FCE_ACCEN0_EN26_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN27 (RW) */
#define RBA_REG_FCE_ACCEN0_EN27_POS                                        RBA_REG_FCE_UL(27)
#define RBA_REG_FCE_ACCEN0_EN27_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN28 (RW) */
#define RBA_REG_FCE_ACCEN0_EN28_POS                                        RBA_REG_FCE_UL(28)
#define RBA_REG_FCE_ACCEN0_EN28_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN29 (RW) */
#define RBA_REG_FCE_ACCEN0_EN29_POS                                        RBA_REG_FCE_UL(29)
#define RBA_REG_FCE_ACCEN0_EN29_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN30 (RW) */
#define RBA_REG_FCE_ACCEN0_EN30_POS                                        RBA_REG_FCE_UL(30)
#define RBA_REG_FCE_ACCEN0_EN30_LEN                                        RBA_REG_FCE_UL(1)

/* RBA_REG_FCE_ACCEN0_EN31 (RW) */
#define RBA_REG_FCE_ACCEN0_EN31_POS                                        RBA_REG_FCE_UL(31)
#define RBA_REG_FCE_ACCEN0_EN31_LEN                                        RBA_REG_FCE_UL(1)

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
