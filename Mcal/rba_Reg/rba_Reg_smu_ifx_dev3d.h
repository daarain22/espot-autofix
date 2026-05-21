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

 #ifndef RBA_SMU_IFX_DEV3D_H
 #define RBA_SMU_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SMU on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CF[3];
} rba_Reg_SMU_Cmnd_tst;

typedef struct
{
    volatile uint32 FSP;
} rba_Reg_SMU_Config_tst;

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0036800] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0036804...0xF0036807] : reserved space
    volatile uint32 ID;                                              //[0xF0036808] : Module Identification Register
    volatile uint32 RESERVED1[5];                                    //[0xF003680C...0xF003681F] : reserved space
    volatile uint32 CMD;                                             //[0xF0036820] : Command Register
    volatile uint32 STS;                                             //[0xF0036824] : Status Register
    volatile uint32 FSP;                                             //[0xF0036828] : Fault Signaling Protocol
    volatile uint32 AGC;                                             //[0xF003682C] : Alarm Global Configuration
    volatile uint32 RTC;                                             //[0xF0036830] : Fault Signaling Protocol
    volatile uint32 KEYS;                                            //[0xF0036834] : Key Register
    volatile uint32 DBG;                                             //[0xF0036838] : Debug Register
    volatile uint32 PCTL;                                            //[0xF003683C] : Port Control
    volatile uint32 AFCNT;                                           //[0xF0036840] : Alarm and Fault Counter
    volatile uint32 RESERVED2[7];                                    //[0xF0036844...0xF003685F] : reserved space
    volatile uint32 RTAC[2];                                         //[0xF0036860...0xF0036864] : Recovery Timer Alarm Configuration
    volatile uint32 RESERVED3[38];                                   //[0xF0036868...0xF00368FF] : reserved space
    rba_Reg_SMU_Cmnd_tst           AGCF[7];
    volatile uint32 RESERVED4[11];                                   //[0xF0036954...0xF003697F] : reserved space
    rba_Reg_SMU_Config_tst         AGCONF[7];
    volatile uint32 RESERVED5[9];                                    //[0xF003699C...0xF00369BF] : reserved space
    volatile uint32 AG[7];                                           //[0xF00369C0...0xF00369D8] : Alarm Status Register
    volatile uint32 RESERVED6[9];                                    //[0xF00369DC...0xF00369FF] : reserved space
    volatile uint32 AD[7];                                           //[0xF0036A00...0xF0036A18] : Alarm Status Register
    volatile uint32 RESERVED7[57];                                   //[0xF0036A1C...0xF0036AFF] : reserved space
    volatile uint32 RMCTL;                                           //[0xF0036B00] : Register Monitor Control
    volatile uint32 RMEF;                                            //[0xF0036B04] : Register Monitor Error Flags
    volatile uint32 RMSTS;                                           //[0xF0036B08] : Register Monitor Self Test Status
    volatile uint32 RESERVED8[311];                                  //[0xF0036B0C...0xF0036FE7] : reserved space
    volatile uint32 OCS;                                             //[0xF0036FE8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF0036FEC] : SMU Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0036FF0] : SMU Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0036FF4] : SMU Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF0036FF8] : SMU Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF0036FFC] : SMU Access Enable Register 0
} rba_Reg_SMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SMU_tst SMU              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SMU_CLC_DISR (RW) */
#define RBA_REG_SMU_CLC_DISR_POS                                           RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_CLC_DISR_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_CLC_DISS (RH) */
#define RBA_REG_SMU_CLC_DISS_POS                                           RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_CLC_DISS_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_CLC_FDIS (RW) */
#define RBA_REG_SMU_CLC_FDIS_POS                                           RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_CLC_FDIS_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_CLC_EDIS (RW) */
#define RBA_REG_SMU_CLC_EDIS_POS                                           RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_CLC_EDIS_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ID_MOD_REV (R) */
#define RBA_REG_SMU_ID_MODREV_POS                                          RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_ID_MODREV_LEN                                          RBA_REG_SMU_UL(8)

/* RBA_REG_SMU_ID_MOD_TYPE (R) */
#define RBA_REG_SMU_ID_MODTYPE_POS                                         RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_ID_MODTYPE_LEN                                         RBA_REG_SMU_UL(8)

/* RBA_REG_SMU_ID_MOD_NUMBER (R) */
#define RBA_REG_SMU_ID_MODNUMBER_POS                                       RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_ID_MODNUMBER_LEN                                       RBA_REG_SMU_UL(16)

/* RBA_REG_SMU_CMD_CMD (W) */
#define RBA_REG_SMU_CMD_CMD_POS                                            RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_CMD_CMD_LEN                                            RBA_REG_SMU_UL(4)

/* RBA_REG_SMU_CMD_ARG (W) */
#define RBA_REG_SMU_CMD_ARG_POS                                            RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_CMD_ARG_LEN                                            RBA_REG_SMU_UL(4)

/* RBA_REG_SMU_STS_CMD (RWH) */
#define RBA_REG_SMU_STS_CMD_POS                                            RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_STS_CMD_LEN                                            RBA_REG_SMU_UL(4)

/* RBA_REG_SMU_STS_ARG (RWH) */
#define RBA_REG_SMU_STS_ARG_POS                                            RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_STS_ARG_LEN                                            RBA_REG_SMU_UL(4)

/* RBA_REG_SMU_STS_RES (RWH) */
#define RBA_REG_SMU_STS_RES_POS                                            RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_STS_RES_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_STS_ASCE (RWH) */
#define RBA_REG_SMU_STS_ASCE_POS                                           RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_STS_ASCE_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_STS_FSP (RH) */
#define RBA_REG_SMU_STS_FSP_POS                                            RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_STS_FSP_LEN                                            RBA_REG_SMU_UL(2)

/* RBA_REG_SMU_STS_FSTS (RWH) */
#define RBA_REG_SMU_STS_FSTS_POS                                           RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_STS_FSTS_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_STS_RTS0 (RWH) */
#define RBA_REG_SMU_STS_RTS0_POS                                           RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_STS_RTS0_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_STS_RTME0 (RWH) */
#define RBA_REG_SMU_STS_RTME0_POS                                          RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_STS_RTME0_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_STS_RTS1 (RWH) */
#define RBA_REG_SMU_STS_RTS1_POS                                           RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_STS_RTS1_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_STS_RTME1 (RWH) */
#define RBA_REG_SMU_STS_RTME1_POS                                          RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_STS_RTME1_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_FSP_PRE1 (RW) */
#define RBA_REG_SMU_FSP_PRE1_POS                                           RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_FSP_PRE1_LEN                                           RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_FSP_PRE2 (RW) */
#define RBA_REG_SMU_FSP_PRE2_POS                                           RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_FSP_PRE2_LEN                                           RBA_REG_SMU_UL(2)

/* RBA_REG_SMU_FSP_MODE (RW) */
#define RBA_REG_SMU_FSP_MODE_POS                                           RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_FSP_MODE_LEN                                           RBA_REG_SMU_UL(2)

/* RBA_REG_SMU_FSP_PES (RW) */
#define RBA_REG_SMU_FSP_PES_POS                                            RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_FSP_PES_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_FSP_TFSP_LOW (R) */
#define RBA_REG_SMU_FSP_TFSP_LOW_POS                                       RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_FSP_TFSP_LOW_LEN                                       RBA_REG_SMU_UL(14)

/* RBA_REG_SMU_FSP_TFSP_HIGH (RW) */
#define RBA_REG_SMU_FSP_TFSP_HIGH_POS                                      RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_FSP_TFSP_HIGH_LEN                                      RBA_REG_SMU_UL(10)

/* RBA_REG_SMU_AGC_IGCS0 (RW) */
#define RBA_REG_SMU_AGC_IGCS0_POS                                          RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_AGC_IGCS0_LEN                                          RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_AGC_IGCS1 (RW) */
#define RBA_REG_SMU_AGC_IGCS1_POS                                          RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_AGC_IGCS1_LEN                                          RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_AGC_IGCS2 (RW) */
#define RBA_REG_SMU_AGC_IGCS2_POS                                          RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_AGC_IGCS2_LEN                                          RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_AGC_ICS (RW) */
#define RBA_REG_SMU_AGC_ICS_POS                                            RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_AGC_ICS_LEN                                            RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_AGC_PES (RW) */
#define RBA_REG_SMU_AGC_PES_POS                                            RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_AGC_PES_LEN                                            RBA_REG_SMU_UL(5)

/* RBA_REG_SMU_AGC_EFRST (RW) */
#define RBA_REG_SMU_AGC_EFRST_POS                                          RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_AGC_EFRST_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RTC_RT0E (RW) */
#define RBA_REG_SMU_RTC_RT0E_POS                                           RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_RTC_RT0E_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RTC_RT1E (RW) */
#define RBA_REG_SMU_RTC_RT1E_POS                                           RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_RTC_RT1E_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RTC_RTD (RW) */
#define RBA_REG_SMU_RTC_RTD_POS                                            RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_RTC_RTD_LEN                                            RBA_REG_SMU_UL(24)

/* RBA_REG_SMU_KEYS_CFGLCK (RW) */
#define RBA_REG_SMU_KEYS_CFGLCK_POS                                        RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_KEYS_CFGLCK_LEN                                        RBA_REG_SMU_UL(8)

/* RBA_REG_SMU_KEYS_PERLCK (RW) */
#define RBA_REG_SMU_KEYS_PERLCK_POS                                        RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_KEYS_PERLCK_LEN                                        RBA_REG_SMU_UL(8)

/* RBA_REG_SMU_DBG_SSM (RH) */
#define RBA_REG_SMU_DBG_SSM_POS                                            RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_DBG_SSM_LEN                                            RBA_REG_SMU_UL(2)

/* RBA_REG_SMU_PCTL_HWDIR (RW) */
#define RBA_REG_SMU_PCTL_HWDIR_POS                                         RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_PCTL_HWDIR_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_PCTL_HWEN (RW) */
#define RBA_REG_SMU_PCTL_HWEN_POS                                          RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_PCTL_HWEN_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_PCTL_PCS (RW) */
#define RBA_REG_SMU_PCTL_PCS_POS                                           RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_PCTL_PCS_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_PCTL_PCFG (RH) */
#define RBA_REG_SMU_PCTL_PCFG_POS                                          RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_PCTL_PCFG_LEN                                          RBA_REG_SMU_UL(16)

/* RBA_REG_SMU_AFCNT_FCNT (RH) */
#define RBA_REG_SMU_AFCNT_FCNT_POS                                         RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_AFCNT_FCNT_LEN                                         RBA_REG_SMU_UL(4)

/* RBA_REG_SMU_AFCNT_ACNT (RH) */
#define RBA_REG_SMU_AFCNT_ACNT_POS                                         RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_AFCNT_ACNT_LEN                                         RBA_REG_SMU_UL(8)

/* RBA_REG_SMU_AFCNT_FCO (RH) */
#define RBA_REG_SMU_AFCNT_FCO_POS                                          RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_AFCNT_FCO_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AFCNT_ACO (RH) */
#define RBA_REG_SMU_AFCNT_ACO_POS                                          RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_AFCNT_ACO_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RTACx_GID0 (RW) */
#define RBA_REG_SMU_RTACx_GID0_POS                                         RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_RTACx_GID0_LEN                                         RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_RTACx_ALID0 (RW) */
#define RBA_REG_SMU_RTACx_ALID0_POS                                        RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_RTACx_ALID0_LEN                                        RBA_REG_SMU_UL(5)

/* RBA_REG_SMU_RTACx_GID1 (RW) */
#define RBA_REG_SMU_RTACx_GID1_POS                                         RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_RTACx_GID1_LEN                                         RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_RTACx_ALID1 (RW) */
#define RBA_REG_SMU_RTACx_ALID1_POS                                        RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_RTACx_ALID1_LEN                                        RBA_REG_SMU_UL(5)

/* RBA_REG_SMU_RTACx_GID2 (RW) */
#define RBA_REG_SMU_RTACx_GID2_POS                                         RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_RTACx_GID2_LEN                                         RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_RTACx_ALID2 (RW) */
#define RBA_REG_SMU_RTACx_ALID2_POS                                        RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_RTACx_ALID2_LEN                                        RBA_REG_SMU_UL(5)

/* RBA_REG_SMU_RTACx_GID3 (RW) */
#define RBA_REG_SMU_RTACx_GID3_POS                                         RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_RTACx_GID3_LEN                                         RBA_REG_SMU_UL(3)

/* RBA_REG_SMU_RTACx_ALID3 (RW) */
#define RBA_REG_SMU_RTACx_ALID3_POS                                        RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_RTACx_ALID3_LEN                                        RBA_REG_SMU_UL(5)

/* RBA_REG_SMU_AGxCFy_CF0 (RW) */
#define RBA_REG_SMU_AGxCFy_CF0_POS                                         RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_AGxCFy_CF0_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF1 (RW) */
#define RBA_REG_SMU_AGxCFy_CF1_POS                                         RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_AGxCFy_CF1_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF2 (RW) */
#define RBA_REG_SMU_AGxCFy_CF2_POS                                         RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_AGxCFy_CF2_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF3 (RW) */
#define RBA_REG_SMU_AGxCFy_CF3_POS                                         RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_AGxCFy_CF3_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF4 (RW) */
#define RBA_REG_SMU_AGxCFy_CF4_POS                                         RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_AGxCFy_CF4_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF5 (RW) */
#define RBA_REG_SMU_AGxCFy_CF5_POS                                         RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_AGxCFy_CF5_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF6 (RW) */
#define RBA_REG_SMU_AGxCFy_CF6_POS                                         RBA_REG_SMU_UL(6)
#define RBA_REG_SMU_AGxCFy_CF6_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF7 (RW) */
#define RBA_REG_SMU_AGxCFy_CF7_POS                                         RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_AGxCFy_CF7_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF8 (RW) */
#define RBA_REG_SMU_AGxCFy_CF8_POS                                         RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_AGxCFy_CF8_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF9 (RW) */
#define RBA_REG_SMU_AGxCFy_CF9_POS                                         RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_AGxCFy_CF9_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF10 (RW) */
#define RBA_REG_SMU_AGxCFy_CF10_POS                                        RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_AGxCFy_CF10_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF11 (RW) */
#define RBA_REG_SMU_AGxCFy_CF11_POS                                        RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_AGxCFy_CF11_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF12 (RW) */
#define RBA_REG_SMU_AGxCFy_CF12_POS                                        RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_AGxCFy_CF12_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF13 (RW) */
#define RBA_REG_SMU_AGxCFy_CF13_POS                                        RBA_REG_SMU_UL(13)
#define RBA_REG_SMU_AGxCFy_CF13_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF14 (RW) */
#define RBA_REG_SMU_AGxCFy_CF14_POS                                        RBA_REG_SMU_UL(14)
#define RBA_REG_SMU_AGxCFy_CF14_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF15 (RW) */
#define RBA_REG_SMU_AGxCFy_CF15_POS                                        RBA_REG_SMU_UL(15)
#define RBA_REG_SMU_AGxCFy_CF15_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF16 (RW) */
#define RBA_REG_SMU_AGxCFy_CF16_POS                                        RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_AGxCFy_CF16_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF17 (RW) */
#define RBA_REG_SMU_AGxCFy_CF17_POS                                        RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_AGxCFy_CF17_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF18 (RW) */
#define RBA_REG_SMU_AGxCFy_CF18_POS                                        RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_AGxCFy_CF18_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF19 (RW) */
#define RBA_REG_SMU_AGxCFy_CF19_POS                                        RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_AGxCFy_CF19_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF20 (RW) */
#define RBA_REG_SMU_AGxCFy_CF20_POS                                        RBA_REG_SMU_UL(20)
#define RBA_REG_SMU_AGxCFy_CF20_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF21 (RW) */
#define RBA_REG_SMU_AGxCFy_CF21_POS                                        RBA_REG_SMU_UL(21)
#define RBA_REG_SMU_AGxCFy_CF21_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF22 (RW) */
#define RBA_REG_SMU_AGxCFy_CF22_POS                                        RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_AGxCFy_CF22_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF23 (RW) */
#define RBA_REG_SMU_AGxCFy_CF23_POS                                        RBA_REG_SMU_UL(23)
#define RBA_REG_SMU_AGxCFy_CF23_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF24 (RW) */
#define RBA_REG_SMU_AGxCFy_CF24_POS                                        RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_AGxCFy_CF24_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF25 (RW) */
#define RBA_REG_SMU_AGxCFy_CF25_POS                                        RBA_REG_SMU_UL(25)
#define RBA_REG_SMU_AGxCFy_CF25_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF26 (RW) */
#define RBA_REG_SMU_AGxCFy_CF26_POS                                        RBA_REG_SMU_UL(26)
#define RBA_REG_SMU_AGxCFy_CF26_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF27 (RW) */
#define RBA_REG_SMU_AGxCFy_CF27_POS                                        RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_AGxCFy_CF27_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF28 (RW) */
#define RBA_REG_SMU_AGxCFy_CF28_POS                                        RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_AGxCFy_CF28_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF29 (RW) */
#define RBA_REG_SMU_AGxCFy_CF29_POS                                        RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_AGxCFy_CF29_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF30 (RW) */
#define RBA_REG_SMU_AGxCFy_CF30_POS                                        RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_AGxCFy_CF30_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxCFy_CF31 (RW) */
#define RBA_REG_SMU_AGxCFy_CF31_POS                                        RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_AGxCFy_CF31_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE0 (RW) */
#define RBA_REG_SMU_AGxFSP_FE0_POS                                         RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_AGxFSP_FE0_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE1 (RW) */
#define RBA_REG_SMU_AGxFSP_FE1_POS                                         RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_AGxFSP_FE1_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE2 (RW) */
#define RBA_REG_SMU_AGxFSP_FE2_POS                                         RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_AGxFSP_FE2_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE3 (RW) */
#define RBA_REG_SMU_AGxFSP_FE3_POS                                         RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_AGxFSP_FE3_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE4 (RW) */
#define RBA_REG_SMU_AGxFSP_FE4_POS                                         RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_AGxFSP_FE4_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE5 (RW) */
#define RBA_REG_SMU_AGxFSP_FE5_POS                                         RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_AGxFSP_FE5_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE6 (RW) */
#define RBA_REG_SMU_AGxFSP_FE6_POS                                         RBA_REG_SMU_UL(6)
#define RBA_REG_SMU_AGxFSP_FE6_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE7 (RW) */
#define RBA_REG_SMU_AGxFSP_FE7_POS                                         RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_AGxFSP_FE7_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE8 (RW) */
#define RBA_REG_SMU_AGxFSP_FE8_POS                                         RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_AGxFSP_FE8_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE9 (RW) */
#define RBA_REG_SMU_AGxFSP_FE9_POS                                         RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_AGxFSP_FE9_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE10 (RW) */
#define RBA_REG_SMU_AGxFSP_FE10_POS                                        RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_AGxFSP_FE10_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE11 (RW) */
#define RBA_REG_SMU_AGxFSP_FE11_POS                                        RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_AGxFSP_FE11_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE12 (RW) */
#define RBA_REG_SMU_AGxFSP_FE12_POS                                        RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_AGxFSP_FE12_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE13 (RW) */
#define RBA_REG_SMU_AGxFSP_FE13_POS                                        RBA_REG_SMU_UL(13)
#define RBA_REG_SMU_AGxFSP_FE13_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE14 (RW) */
#define RBA_REG_SMU_AGxFSP_FE14_POS                                        RBA_REG_SMU_UL(14)
#define RBA_REG_SMU_AGxFSP_FE14_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE15 (RW) */
#define RBA_REG_SMU_AGxFSP_FE15_POS                                        RBA_REG_SMU_UL(15)
#define RBA_REG_SMU_AGxFSP_FE15_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE16 (RW) */
#define RBA_REG_SMU_AGxFSP_FE16_POS                                        RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_AGxFSP_FE16_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE17 (RW) */
#define RBA_REG_SMU_AGxFSP_FE17_POS                                        RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_AGxFSP_FE17_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE18 (RW) */
#define RBA_REG_SMU_AGxFSP_FE18_POS                                        RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_AGxFSP_FE18_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE19 (RW) */
#define RBA_REG_SMU_AGxFSP_FE19_POS                                        RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_AGxFSP_FE19_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE20 (RW) */
#define RBA_REG_SMU_AGxFSP_FE20_POS                                        RBA_REG_SMU_UL(20)
#define RBA_REG_SMU_AGxFSP_FE20_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE21 (RW) */
#define RBA_REG_SMU_AGxFSP_FE21_POS                                        RBA_REG_SMU_UL(21)
#define RBA_REG_SMU_AGxFSP_FE21_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE22 (RW) */
#define RBA_REG_SMU_AGxFSP_FE22_POS                                        RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_AGxFSP_FE22_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE23 (RW) */
#define RBA_REG_SMU_AGxFSP_FE23_POS                                        RBA_REG_SMU_UL(23)
#define RBA_REG_SMU_AGxFSP_FE23_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE24 (RW) */
#define RBA_REG_SMU_AGxFSP_FE24_POS                                        RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_AGxFSP_FE24_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE25 (RW) */
#define RBA_REG_SMU_AGxFSP_FE25_POS                                        RBA_REG_SMU_UL(25)
#define RBA_REG_SMU_AGxFSP_FE25_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE26 (RW) */
#define RBA_REG_SMU_AGxFSP_FE26_POS                                        RBA_REG_SMU_UL(26)
#define RBA_REG_SMU_AGxFSP_FE26_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE27 (RW) */
#define RBA_REG_SMU_AGxFSP_FE27_POS                                        RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_AGxFSP_FE27_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE28 (RW) */
#define RBA_REG_SMU_AGxFSP_FE28_POS                                        RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_AGxFSP_FE28_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE29 (RW) */
#define RBA_REG_SMU_AGxFSP_FE29_POS                                        RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_AGxFSP_FE29_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE30 (RW) */
#define RBA_REG_SMU_AGxFSP_FE30_POS                                        RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_AGxFSP_FE30_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGxFSP_FE31 (RW) */
#define RBA_REG_SMU_AGxFSP_FE31_POS                                        RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_AGxFSP_FE31_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF0 (RWH) */
#define RBA_REG_SMU_AGx_SF0_POS                                            RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_AGx_SF0_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF1 (RWH) */
#define RBA_REG_SMU_AGx_SF1_POS                                            RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_AGx_SF1_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF2 (RWH) */
#define RBA_REG_SMU_AGx_SF2_POS                                            RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_AGx_SF2_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF3 (RWH) */
#define RBA_REG_SMU_AGx_SF3_POS                                            RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_AGx_SF3_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF4 (RWH) */
#define RBA_REG_SMU_AGx_SF4_POS                                            RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_AGx_SF4_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF5 (RWH) */
#define RBA_REG_SMU_AGx_SF5_POS                                            RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_AGx_SF5_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF6 (RWH) */
#define RBA_REG_SMU_AGx_SF6_POS                                            RBA_REG_SMU_UL(6)
#define RBA_REG_SMU_AGx_SF6_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF7 (RWH) */
#define RBA_REG_SMU_AGx_SF7_POS                                            RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_AGx_SF7_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF8 (RWH) */
#define RBA_REG_SMU_AGx_SF8_POS                                            RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_AGx_SF8_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF9 (RWH) */
#define RBA_REG_SMU_AGx_SF9_POS                                            RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_AGx_SF9_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF10 (RWH) */
#define RBA_REG_SMU_AGx_SF10_POS                                           RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_AGx_SF10_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF11 (RWH) */
#define RBA_REG_SMU_AGx_SF11_POS                                           RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_AGx_SF11_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF12 (RWH) */
#define RBA_REG_SMU_AGx_SF12_POS                                           RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_AGx_SF12_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF13 (RWH) */
#define RBA_REG_SMU_AGx_SF13_POS                                           RBA_REG_SMU_UL(13)
#define RBA_REG_SMU_AGx_SF13_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF14 (RWH) */
#define RBA_REG_SMU_AGx_SF14_POS                                           RBA_REG_SMU_UL(14)
#define RBA_REG_SMU_AGx_SF14_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF15 (RWH) */
#define RBA_REG_SMU_AGx_SF15_POS                                           RBA_REG_SMU_UL(15)
#define RBA_REG_SMU_AGx_SF15_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF16 (RWH) */
#define RBA_REG_SMU_AGx_SF16_POS                                           RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_AGx_SF16_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF17 (RWH) */
#define RBA_REG_SMU_AGx_SF17_POS                                           RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_AGx_SF17_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF18 (RWH) */
#define RBA_REG_SMU_AGx_SF18_POS                                           RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_AGx_SF18_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF19 (RWH) */
#define RBA_REG_SMU_AGx_SF19_POS                                           RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_AGx_SF19_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF20 (RWH) */
#define RBA_REG_SMU_AGx_SF20_POS                                           RBA_REG_SMU_UL(20)
#define RBA_REG_SMU_AGx_SF20_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF21 (RWH) */
#define RBA_REG_SMU_AGx_SF21_POS                                           RBA_REG_SMU_UL(21)
#define RBA_REG_SMU_AGx_SF21_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF22 (RWH) */
#define RBA_REG_SMU_AGx_SF22_POS                                           RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_AGx_SF22_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF23 (RWH) */
#define RBA_REG_SMU_AGx_SF23_POS                                           RBA_REG_SMU_UL(23)
#define RBA_REG_SMU_AGx_SF23_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF24 (RWH) */
#define RBA_REG_SMU_AGx_SF24_POS                                           RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_AGx_SF24_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF25 (RWH) */
#define RBA_REG_SMU_AGx_SF25_POS                                           RBA_REG_SMU_UL(25)
#define RBA_REG_SMU_AGx_SF25_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF26 (RWH) */
#define RBA_REG_SMU_AGx_SF26_POS                                           RBA_REG_SMU_UL(26)
#define RBA_REG_SMU_AGx_SF26_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF27 (RWH) */
#define RBA_REG_SMU_AGx_SF27_POS                                           RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_AGx_SF27_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF28 (RWH) */
#define RBA_REG_SMU_AGx_SF28_POS                                           RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_AGx_SF28_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF29 (RWH) */
#define RBA_REG_SMU_AGx_SF29_POS                                           RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_AGx_SF29_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF30 (RWH) */
#define RBA_REG_SMU_AGx_SF30_POS                                           RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_AGx_SF30_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_AGx_SF31 (RWH) */
#define RBA_REG_SMU_AGx_SF31_POS                                           RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_AGx_SF31_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF0 (RH) */
#define RBA_REG_SMU_ADx_DF0_POS                                            RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_ADx_DF0_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF1 (RH) */
#define RBA_REG_SMU_ADx_DF1_POS                                            RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_ADx_DF1_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF2 (RH) */
#define RBA_REG_SMU_ADx_DF2_POS                                            RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_ADx_DF2_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF3 (RH) */
#define RBA_REG_SMU_ADx_DF3_POS                                            RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_ADx_DF3_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF4 (RH) */
#define RBA_REG_SMU_ADx_DF4_POS                                            RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_ADx_DF4_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF5 (RH) */
#define RBA_REG_SMU_ADx_DF5_POS                                            RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_ADx_DF5_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF6 (RH) */
#define RBA_REG_SMU_ADx_DF6_POS                                            RBA_REG_SMU_UL(6)
#define RBA_REG_SMU_ADx_DF6_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF7 (RH) */
#define RBA_REG_SMU_ADx_DF7_POS                                            RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_ADx_DF7_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF8 (RH) */
#define RBA_REG_SMU_ADx_DF8_POS                                            RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_ADx_DF8_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF9 (RH) */
#define RBA_REG_SMU_ADx_DF9_POS                                            RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_ADx_DF9_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF10 (RH) */
#define RBA_REG_SMU_ADx_DF10_POS                                           RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_ADx_DF10_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF11 (RH) */
#define RBA_REG_SMU_ADx_DF11_POS                                           RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_ADx_DF11_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF12 (RH) */
#define RBA_REG_SMU_ADx_DF12_POS                                           RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_ADx_DF12_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF13 (RH) */
#define RBA_REG_SMU_ADx_DF13_POS                                           RBA_REG_SMU_UL(13)
#define RBA_REG_SMU_ADx_DF13_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF14 (RH) */
#define RBA_REG_SMU_ADx_DF14_POS                                           RBA_REG_SMU_UL(14)
#define RBA_REG_SMU_ADx_DF14_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF15 (RH) */
#define RBA_REG_SMU_ADx_DF15_POS                                           RBA_REG_SMU_UL(15)
#define RBA_REG_SMU_ADx_DF15_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF16 (RH) */
#define RBA_REG_SMU_ADx_DF16_POS                                           RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_ADx_DF16_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF17 (RH) */
#define RBA_REG_SMU_ADx_DF17_POS                                           RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_ADx_DF17_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF18 (RH) */
#define RBA_REG_SMU_ADx_DF18_POS                                           RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_ADx_DF18_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF19 (RH) */
#define RBA_REG_SMU_ADx_DF19_POS                                           RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_ADx_DF19_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF20 (RH) */
#define RBA_REG_SMU_ADx_DF20_POS                                           RBA_REG_SMU_UL(20)
#define RBA_REG_SMU_ADx_DF20_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF21 (RH) */
#define RBA_REG_SMU_ADx_DF21_POS                                           RBA_REG_SMU_UL(21)
#define RBA_REG_SMU_ADx_DF21_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF22 (RH) */
#define RBA_REG_SMU_ADx_DF22_POS                                           RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_ADx_DF22_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF23 (RH) */
#define RBA_REG_SMU_ADx_DF23_POS                                           RBA_REG_SMU_UL(23)
#define RBA_REG_SMU_ADx_DF23_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF24 (RH) */
#define RBA_REG_SMU_ADx_DF24_POS                                           RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_ADx_DF24_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF25 (RH) */
#define RBA_REG_SMU_ADx_DF25_POS                                           RBA_REG_SMU_UL(25)
#define RBA_REG_SMU_ADx_DF25_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF26 (RH) */
#define RBA_REG_SMU_ADx_DF26_POS                                           RBA_REG_SMU_UL(26)
#define RBA_REG_SMU_ADx_DF26_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF27 (RH) */
#define RBA_REG_SMU_ADx_DF27_POS                                           RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_ADx_DF27_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF28 (RH) */
#define RBA_REG_SMU_ADx_DF28_POS                                           RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_ADx_DF28_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF29 (RH) */
#define RBA_REG_SMU_ADx_DF29_POS                                           RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_ADx_DF29_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF30 (RH) */
#define RBA_REG_SMU_ADx_DF30_POS                                           RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_ADx_DF30_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ADx_DF31 (RH) */
#define RBA_REG_SMU_ADx_DF31_POS                                           RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_ADx_DF31_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMCTL_TE (RW) */
#define RBA_REG_SMU_RMCTL_TE_POS                                           RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_RMCTL_TE_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF0 (RWH) */
#define RBA_REG_SMU_RMEF_EF0_POS                                           RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_RMEF_EF0_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF1 (RWH) */
#define RBA_REG_SMU_RMEF_EF1_POS                                           RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_RMEF_EF1_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF2 (RWH) */
#define RBA_REG_SMU_RMEF_EF2_POS                                           RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_RMEF_EF2_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF3 (RWH) */
#define RBA_REG_SMU_RMEF_EF3_POS                                           RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_RMEF_EF3_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF4 (RWH) */
#define RBA_REG_SMU_RMEF_EF4_POS                                           RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_RMEF_EF4_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF5 (RWH) */
#define RBA_REG_SMU_RMEF_EF5_POS                                           RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_RMEF_EF5_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF6 (RWH) */
#define RBA_REG_SMU_RMEF_EF6_POS                                           RBA_REG_SMU_UL(6)
#define RBA_REG_SMU_RMEF_EF6_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF7 (RWH) */
#define RBA_REG_SMU_RMEF_EF7_POS                                           RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_RMEF_EF7_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF8 (RWH) */
#define RBA_REG_SMU_RMEF_EF8_POS                                           RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_RMEF_EF8_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF9 (RWH) */
#define RBA_REG_SMU_RMEF_EF9_POS                                           RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_RMEF_EF9_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF10 (RWH) */
#define RBA_REG_SMU_RMEF_EF10_POS                                          RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_RMEF_EF10_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF11 (RWH) */
#define RBA_REG_SMU_RMEF_EF11_POS                                          RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_RMEF_EF11_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF12 (RWH) */
#define RBA_REG_SMU_RMEF_EF12_POS                                          RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_RMEF_EF12_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF13 (RWH) */
#define RBA_REG_SMU_RMEF_EF13_POS                                          RBA_REG_SMU_UL(13)
#define RBA_REG_SMU_RMEF_EF13_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF14 (RWH) */
#define RBA_REG_SMU_RMEF_EF14_POS                                          RBA_REG_SMU_UL(14)
#define RBA_REG_SMU_RMEF_EF14_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF15 (RWH) */
#define RBA_REG_SMU_RMEF_EF15_POS                                          RBA_REG_SMU_UL(15)
#define RBA_REG_SMU_RMEF_EF15_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF16 (RWH) */
#define RBA_REG_SMU_RMEF_EF16_POS                                          RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_RMEF_EF16_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF17 (RWH) */
#define RBA_REG_SMU_RMEF_EF17_POS                                          RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_RMEF_EF17_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF18 (RWH) */
#define RBA_REG_SMU_RMEF_EF18_POS                                          RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_RMEF_EF18_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF19 (RWH) */
#define RBA_REG_SMU_RMEF_EF19_POS                                          RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_RMEF_EF19_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF20 (RWH) */
#define RBA_REG_SMU_RMEF_EF20_POS                                          RBA_REG_SMU_UL(20)
#define RBA_REG_SMU_RMEF_EF20_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF21 (RWH) */
#define RBA_REG_SMU_RMEF_EF21_POS                                          RBA_REG_SMU_UL(21)
#define RBA_REG_SMU_RMEF_EF21_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF22 (RWH) */
#define RBA_REG_SMU_RMEF_EF22_POS                                          RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_RMEF_EF22_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF23 (RWH) */
#define RBA_REG_SMU_RMEF_EF23_POS                                          RBA_REG_SMU_UL(23)
#define RBA_REG_SMU_RMEF_EF23_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF24 (RWH) */
#define RBA_REG_SMU_RMEF_EF24_POS                                          RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_RMEF_EF24_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF25 (RWH) */
#define RBA_REG_SMU_RMEF_EF25_POS                                          RBA_REG_SMU_UL(25)
#define RBA_REG_SMU_RMEF_EF25_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF26 (RWH) */
#define RBA_REG_SMU_RMEF_EF26_POS                                          RBA_REG_SMU_UL(26)
#define RBA_REG_SMU_RMEF_EF26_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF27 (RWH) */
#define RBA_REG_SMU_RMEF_EF27_POS                                          RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_RMEF_EF27_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF28 (RWH) */
#define RBA_REG_SMU_RMEF_EF28_POS                                          RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_RMEF_EF28_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF29 (RWH) */
#define RBA_REG_SMU_RMEF_EF29_POS                                          RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_RMEF_EF29_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF30 (RWH) */
#define RBA_REG_SMU_RMEF_EF30_POS                                          RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_RMEF_EF30_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMEF_EF31 (RWH) */
#define RBA_REG_SMU_RMEF_EF31_POS                                          RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_RMEF_EF31_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS0 (RWH) */
#define RBA_REG_SMU_RMSTS_STS0_POS                                         RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_RMSTS_STS0_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS1 (RWH) */
#define RBA_REG_SMU_RMSTS_STS1_POS                                         RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_RMSTS_STS1_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS2 (RWH) */
#define RBA_REG_SMU_RMSTS_STS2_POS                                         RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_RMSTS_STS2_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS3 (RWH) */
#define RBA_REG_SMU_RMSTS_STS3_POS                                         RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_RMSTS_STS3_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS4 (RWH) */
#define RBA_REG_SMU_RMSTS_STS4_POS                                         RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_RMSTS_STS4_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS5 (RWH) */
#define RBA_REG_SMU_RMSTS_STS5_POS                                         RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_RMSTS_STS5_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS6 (RWH) */
#define RBA_REG_SMU_RMSTS_STS6_POS                                         RBA_REG_SMU_UL(6)
#define RBA_REG_SMU_RMSTS_STS6_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS7 (RWH) */
#define RBA_REG_SMU_RMSTS_STS7_POS                                         RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_RMSTS_STS7_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS8 (RWH) */
#define RBA_REG_SMU_RMSTS_STS8_POS                                         RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_RMSTS_STS8_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS9 (RWH) */
#define RBA_REG_SMU_RMSTS_STS9_POS                                         RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_RMSTS_STS9_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS10 (RWH) */
#define RBA_REG_SMU_RMSTS_STS10_POS                                        RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_RMSTS_STS10_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS11 (RWH) */
#define RBA_REG_SMU_RMSTS_STS11_POS                                        RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_RMSTS_STS11_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS12 (RWH) */
#define RBA_REG_SMU_RMSTS_STS12_POS                                        RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_RMSTS_STS12_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS13 (RWH) */
#define RBA_REG_SMU_RMSTS_STS13_POS                                        RBA_REG_SMU_UL(13)
#define RBA_REG_SMU_RMSTS_STS13_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS14 (RWH) */
#define RBA_REG_SMU_RMSTS_STS14_POS                                        RBA_REG_SMU_UL(14)
#define RBA_REG_SMU_RMSTS_STS14_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS15 (RWH) */
#define RBA_REG_SMU_RMSTS_STS15_POS                                        RBA_REG_SMU_UL(15)
#define RBA_REG_SMU_RMSTS_STS15_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS16 (RWH) */
#define RBA_REG_SMU_RMSTS_STS16_POS                                        RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_RMSTS_STS16_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS17 (RWH) */
#define RBA_REG_SMU_RMSTS_STS17_POS                                        RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_RMSTS_STS17_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS18 (RWH) */
#define RBA_REG_SMU_RMSTS_STS18_POS                                        RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_RMSTS_STS18_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS19 (RWH) */
#define RBA_REG_SMU_RMSTS_STS19_POS                                        RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_RMSTS_STS19_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS20 (RWH) */
#define RBA_REG_SMU_RMSTS_STS20_POS                                        RBA_REG_SMU_UL(20)
#define RBA_REG_SMU_RMSTS_STS20_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS21 (RWH) */
#define RBA_REG_SMU_RMSTS_STS21_POS                                        RBA_REG_SMU_UL(21)
#define RBA_REG_SMU_RMSTS_STS21_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS22 (RWH) */
#define RBA_REG_SMU_RMSTS_STS22_POS                                        RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_RMSTS_STS22_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS23 (RWH) */
#define RBA_REG_SMU_RMSTS_STS23_POS                                        RBA_REG_SMU_UL(23)
#define RBA_REG_SMU_RMSTS_STS23_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS24 (RWH) */
#define RBA_REG_SMU_RMSTS_STS24_POS                                        RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_RMSTS_STS24_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS25 (RWH) */
#define RBA_REG_SMU_RMSTS_STS25_POS                                        RBA_REG_SMU_UL(25)
#define RBA_REG_SMU_RMSTS_STS25_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS26 (RWH) */
#define RBA_REG_SMU_RMSTS_STS26_POS                                        RBA_REG_SMU_UL(26)
#define RBA_REG_SMU_RMSTS_STS26_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS27 (RWH) */
#define RBA_REG_SMU_RMSTS_STS27_POS                                        RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_RMSTS_STS27_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS28 (RWH) */
#define RBA_REG_SMU_RMSTS_STS28_POS                                        RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_RMSTS_STS28_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS29 (RWH) */
#define RBA_REG_SMU_RMSTS_STS29_POS                                        RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_RMSTS_STS29_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS30 (RWH) */
#define RBA_REG_SMU_RMSTS_STS30_POS                                        RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_RMSTS_STS30_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_RMSTS_STS31 (RWH) */
#define RBA_REG_SMU_RMSTS_STS31_POS                                        RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_RMSTS_STS31_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_OCS_TGS (RW) */
#define RBA_REG_SMU_OCS_TGS_POS                                            RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_OCS_TGS_LEN                                            RBA_REG_SMU_UL(2)

/* RBA_REG_SMU_OCS_TGB (RW) */
#define RBA_REG_SMU_OCS_TGB_POS                                            RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_OCS_TGB_LEN                                            RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_OCS_TG_P (W) */
#define RBA_REG_SMU_OCS_TG_P_POS                                           RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_OCS_TG_P_LEN                                           RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_OCS_SUS (RW) */
#define RBA_REG_SMU_OCS_SUS_POS                                            RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_OCS_SUS_LEN                                            RBA_REG_SMU_UL(4)

/* RBA_REG_SMU_OCS_SUS_P (W) */
#define RBA_REG_SMU_OCS_SUS_P_POS                                          RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_OCS_SUS_P_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_OCS_SUSSTA (RH) */
#define RBA_REG_SMU_OCS_SUSSTA_POS                                         RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_OCS_SUSSTA_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_KRSTCLR_CLR (W) */
#define RBA_REG_SMU_KRSTCLR_CLR_POS                                        RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_KRSTCLR_CLR_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_KRST1_RST (RWH) */
#define RBA_REG_SMU_KRST1_RST_POS                                          RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_KRST1_RST_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_KRST0_RST (RWH) */
#define RBA_REG_SMU_KRST0_RST_POS                                          RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_KRST0_RST_LEN                                          RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_KRST0_RSTSTAT (RH) */
#define RBA_REG_SMU_KRST0_RSTSTAT_POS                                      RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_KRST0_RSTSTAT_LEN                                      RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN0 (RW) */
#define RBA_REG_SMU_ACCEN0_EN0_POS                                         RBA_REG_SMU_UL(0)
#define RBA_REG_SMU_ACCEN0_EN0_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN1 (RW) */
#define RBA_REG_SMU_ACCEN0_EN1_POS                                         RBA_REG_SMU_UL(1)
#define RBA_REG_SMU_ACCEN0_EN1_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN2 (RW) */
#define RBA_REG_SMU_ACCEN0_EN2_POS                                         RBA_REG_SMU_UL(2)
#define RBA_REG_SMU_ACCEN0_EN2_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN3 (RW) */
#define RBA_REG_SMU_ACCEN0_EN3_POS                                         RBA_REG_SMU_UL(3)
#define RBA_REG_SMU_ACCEN0_EN3_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN4 (RW) */
#define RBA_REG_SMU_ACCEN0_EN4_POS                                         RBA_REG_SMU_UL(4)
#define RBA_REG_SMU_ACCEN0_EN4_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN5 (RW) */
#define RBA_REG_SMU_ACCEN0_EN5_POS                                         RBA_REG_SMU_UL(5)
#define RBA_REG_SMU_ACCEN0_EN5_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN6 (RW) */
#define RBA_REG_SMU_ACCEN0_EN6_POS                                         RBA_REG_SMU_UL(6)
#define RBA_REG_SMU_ACCEN0_EN6_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN7 (RW) */
#define RBA_REG_SMU_ACCEN0_EN7_POS                                         RBA_REG_SMU_UL(7)
#define RBA_REG_SMU_ACCEN0_EN7_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN8 (RW) */
#define RBA_REG_SMU_ACCEN0_EN8_POS                                         RBA_REG_SMU_UL(8)
#define RBA_REG_SMU_ACCEN0_EN8_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN9 (RW) */
#define RBA_REG_SMU_ACCEN0_EN9_POS                                         RBA_REG_SMU_UL(9)
#define RBA_REG_SMU_ACCEN0_EN9_LEN                                         RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN10 (RW) */
#define RBA_REG_SMU_ACCEN0_EN10_POS                                        RBA_REG_SMU_UL(10)
#define RBA_REG_SMU_ACCEN0_EN10_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN11 (RW) */
#define RBA_REG_SMU_ACCEN0_EN11_POS                                        RBA_REG_SMU_UL(11)
#define RBA_REG_SMU_ACCEN0_EN11_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN12 (RW) */
#define RBA_REG_SMU_ACCEN0_EN12_POS                                        RBA_REG_SMU_UL(12)
#define RBA_REG_SMU_ACCEN0_EN12_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN13 (RW) */
#define RBA_REG_SMU_ACCEN0_EN13_POS                                        RBA_REG_SMU_UL(13)
#define RBA_REG_SMU_ACCEN0_EN13_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN14 (RW) */
#define RBA_REG_SMU_ACCEN0_EN14_POS                                        RBA_REG_SMU_UL(14)
#define RBA_REG_SMU_ACCEN0_EN14_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN15 (RW) */
#define RBA_REG_SMU_ACCEN0_EN15_POS                                        RBA_REG_SMU_UL(15)
#define RBA_REG_SMU_ACCEN0_EN15_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN16 (RW) */
#define RBA_REG_SMU_ACCEN0_EN16_POS                                        RBA_REG_SMU_UL(16)
#define RBA_REG_SMU_ACCEN0_EN16_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN17 (RW) */
#define RBA_REG_SMU_ACCEN0_EN17_POS                                        RBA_REG_SMU_UL(17)
#define RBA_REG_SMU_ACCEN0_EN17_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN18 (RW) */
#define RBA_REG_SMU_ACCEN0_EN18_POS                                        RBA_REG_SMU_UL(18)
#define RBA_REG_SMU_ACCEN0_EN18_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN19 (RW) */
#define RBA_REG_SMU_ACCEN0_EN19_POS                                        RBA_REG_SMU_UL(19)
#define RBA_REG_SMU_ACCEN0_EN19_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN20 (RW) */
#define RBA_REG_SMU_ACCEN0_EN20_POS                                        RBA_REG_SMU_UL(20)
#define RBA_REG_SMU_ACCEN0_EN20_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN21 (RW) */
#define RBA_REG_SMU_ACCEN0_EN21_POS                                        RBA_REG_SMU_UL(21)
#define RBA_REG_SMU_ACCEN0_EN21_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN22 (RW) */
#define RBA_REG_SMU_ACCEN0_EN22_POS                                        RBA_REG_SMU_UL(22)
#define RBA_REG_SMU_ACCEN0_EN22_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN23 (RW) */
#define RBA_REG_SMU_ACCEN0_EN23_POS                                        RBA_REG_SMU_UL(23)
#define RBA_REG_SMU_ACCEN0_EN23_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN24 (RW) */
#define RBA_REG_SMU_ACCEN0_EN24_POS                                        RBA_REG_SMU_UL(24)
#define RBA_REG_SMU_ACCEN0_EN24_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN25 (RW) */
#define RBA_REG_SMU_ACCEN0_EN25_POS                                        RBA_REG_SMU_UL(25)
#define RBA_REG_SMU_ACCEN0_EN25_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN26 (RW) */
#define RBA_REG_SMU_ACCEN0_EN26_POS                                        RBA_REG_SMU_UL(26)
#define RBA_REG_SMU_ACCEN0_EN26_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN27 (RW) */
#define RBA_REG_SMU_ACCEN0_EN27_POS                                        RBA_REG_SMU_UL(27)
#define RBA_REG_SMU_ACCEN0_EN27_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN28 (RW) */
#define RBA_REG_SMU_ACCEN0_EN28_POS                                        RBA_REG_SMU_UL(28)
#define RBA_REG_SMU_ACCEN0_EN28_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN29 (RW) */
#define RBA_REG_SMU_ACCEN0_EN29_POS                                        RBA_REG_SMU_UL(29)
#define RBA_REG_SMU_ACCEN0_EN29_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN30 (RW) */
#define RBA_REG_SMU_ACCEN0_EN30_POS                                        RBA_REG_SMU_UL(30)
#define RBA_REG_SMU_ACCEN0_EN30_LEN                                        RBA_REG_SMU_UL(1)

/* RBA_REG_SMU_ACCEN0_EN31 (RW) */
#define RBA_REG_SMU_ACCEN0_EN31_POS                                        RBA_REG_SMU_UL(31)
#define RBA_REG_SMU_ACCEN0_EN31_LEN                                        RBA_REG_SMU_UL(1)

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
