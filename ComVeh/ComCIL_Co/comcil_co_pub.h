/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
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
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _COMCIL_CO_PUB_H
#define _COMCIL_CO_PUB_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      ComCIL header file for public declarations
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Enums
 ***************************************************************************************************
 */

/* bit positions for transmit frames */
enum
{
    COM_TXFRM_FIRST_BP = 0,

    /* --- CAN version V4.x -------------------------------------------------------------------- */

    /* --- engine ECU frames (byte 0) --- */
    COM_TXFRM_ENG1_BP = COM_TXFRM_FIRST_BP,
    COM_TXFRM_ENG2_BP,
    COM_TXFRM_ENG3_BP,
    COM_TXFRM_ENG5_BP = 4,
    COM_TXFRM_ENG6_BP,
    COM_TXFRM_ENG7_BP,
    COM_TXFRM_ENG8_BP,

    /* --- engine ECU frames (byte 1) --- */
    COM_TXFRM_ENGFLX_BP = 8,
    COM_TXFRM_ENGBRK_BP,
    COM_TXFRM_ACC1_TX_BP,
    COM_TXFRM_ENG10V4_BP,
    COM_TXFRM_TSC2_TX_BP,
    COM_TXFRM_ENGDSPL_BP,
    COM_TXFRM_ENG13_BP,
    COM_TXFRM_ENGACTR1_BP,

    /* --- engine ECU frames (byte 2) --- */
    COM_TXFRM_ENGHYB1_BP = 16,
    COM_TXFRM_ENGHYB3_BP,
    COM_TXFRM_ENGCNG1_BP,
    COM_TXFRM_ENGSLV_BP,
    COM_TXFRM_ENG12_BP,
    COM_TXFRM_ENGNOX1_BP,
    COM_TXFRM_ENGNOX2_BP,
    COM_TXFRM_MT1_BP,

    /* --- engine ECU frames (byte 3) --- */
    /* to be filled */


    /* --- CAN version V6.x -------------------------------------------------------------------- */

    COM_TXFRM_FIRSTV6_BP = 32,
    /* --- engine ECU frames (byte 4) --- */
    COM_TXFRM_ENG01_BP = COM_TXFRM_FIRSTV6_BP,
    COM_TXFRM_ENG02_BP,
    COM_TXFRM_ENG03_BP,
    COM_TXFRM_ENG04_BP,
    COM_TXFRM_ENG05_BP,
    COM_TXFRM_ENG06_BP,
    COM_TXFRM_ENG07_BP,
    COM_TXFRM_ENG08_BP,

    /* --- engine ECU frames (byte 5) --- */
    COM_TXFRM_ENGCOD01_BP = 40,
    COM_TXFRM_WIV01_BP,
    COM_TXFRM_OBD01_BP,
    COM_TXFRM_TSK01_BP,
    COM_TXFRM_TSK02_BP,
    COM_TXFRM_TSK03_BP,
    COM_TXFRM_TSK04_BP,
    COM_TXFRM_WBA01_BP,

    /* --- engine ECU frames (byte 6) --- */
    COM_TXFRM_ENG09_BP = 48,
    COM_TXFRM_ENG10V6_BP,
    COM_TXFRM_TSK05_BP,
    COM_TXFRM_WBA02_BP,
    COM_TXFRM_ENGHYB01_BP,
    COM_TXFRM_ENGHYB02_BP,
    COM_TXFRM_ENG15PAG_BP,
    COM_TXFRM_ENGSLV01_BP,

    /* --- engine ECU frames (byte 7) --- */
    COM_TXFRM_ENG11_BP = 56,
    COM_TXFRM_ENG12V6_BP,
    COM_TXFRM_ENG12V7_BP,
    COM_TXFRM_ENG14_BP = 59,
    COM_TXFRM_ENG18_BP = 61,
    COM_TXFRM_ENG20_BP = 62,
    COM_TXFRM_KNMO01_BP,

    /* --- engine ECU frames (byte 8) --- */
    /* first index in byte 8 = 64 */

    /* --- engine ECU frames (byte 9) --- */
    /* first index in byte 9 = 72 */

#if (HEVTYP_SY == 0)
    /* last possible element for CAN version V6.x is bit position 79! */
    COM_TXFRM_LAST_BP = 79                     /* CAUTION: MUST BE LAST ELEMENT FOR NON-HYBRID! */
#else

    /* --- Hybrid CAN frames ------------------------------------------------------------------- */
    /* first element for hyrid CAN frames is bit position 80! */

    /* --- Hybrid CAN frames  (byte 10) --- */
    COM_TXFRM_FIRSTHYB_BP = 80,
    COM_TXFRM_MSG1_BP = COM_TXFRM_FIRSTHYB_BP,
    COM_TXFRM_MSG2_BP,
    COM_TXFRM_MSG4_BP = 83,
    COM_TXFRM_MSG5_BP,
    COM_TXFRM_MSG6_BP,
    COM_TXFRM_MSG7_BP,
    COM_TXFRM_MSG8_BP,

    /* --- Hybrid CAN frames  (byte 11) --- */
    COM_TXFRM_MSG10_BP = 89,
    COM_TXFRM_MSG15_BP = 94,
    COM_TXFRM_MSG18_BP,

    /* --- Hybrid CAN frames  (byte 12) --- */
    COM_TXFRM_MOT20_BP = 96,
    COM_TXFRM_MOT21_BP,
    COM_TXFRM_MOT22_BP,
    COM_TXFRM_MOT23_BP,
    COM_TXFRM_MOT24_BP,
    COM_TXFRM_MOT25_BP,
    COM_TXFRM_MSG16_BP,
    COM_TXFRM_MSG17_BP,
    COM_TXFRM_LASTHYB_BP = COM_TXFRM_MSG17_BP,
    COM_TXFRM_LAST_BP = COM_TXFRM_LASTHYB_BP   /* CAUTION: MUST BE LAST ELEMENT FOR HYBRID! */
#endif
};


/* bit positions for receive frames */
enum
{
    COM_RXFRM_FIRST_BP = 0,

    /* --- CAN version V4.x -------------------------------------------------------------------- */

    /* --- receive frames (byte 0) --- */
    COM_RXFRM_BRK1_BP = COM_RXFRM_FIRST_BP,
    COM_RXFRM_BRK2_BP,
    COM_RXFRM_BRK3_BP,
    COM_RXFRM_BRK4_BP,
    COM_RXFRM_BRK5_BP,
    COM_RXFRM_BST1_BP,
    COM_RXFRM_EPB1_BP,
    COM_RXFRM_BRK8_BP,

    /* --- receive frames (byte 1) --- */
    COM_RXFRM_TSC1_BP = 8,
    COM_RXFRM_TSC2_BP,
    COM_RXFRM_TSC3_BP,
    COM_RXFRM_GME_BP,
    COM_RXFRM_AC5_BP,
    COM_RXFRM_TSC6_BP,
    COM_RXFRM_PRKH1_BP,
    COM_RXFRM_TSCH1_BP,

    /* --- receive frames (byte 2) --- */
    COM_RXFRM_DSP1_BP = 16,
    COM_RXFRM_DSP2_BP,
    COM_RXFRM_DSP3_BP,
    COM_RXFRM_VL1_BP,
    COM_RXFRM_TOS_BP,
    COM_RXFRM_DIA1_BP,
    COM_RXFRM_GW1_BP ,
    COM_RXFRM_GW2_BP ,

    /* --- receive frames (byte 3)--- */
    COM_RXFRM_ESCU_BP = 24,
    COM_RXFRM_BEM1_BP,
    COM_RXFRM_STIGN1_BP,
    COM_RXFRM_SYS1_BP,
    COM_RXFRM_PRKH01_BP,
    COM_RXFRM_BRK10_BP,
    COM_RXFRM_EPB2_BP,
    COM_RXFRM_BRK11_BP,

    /* --- receive frames (byte 4) --- */
    COM_RXFRM_AIRBG1_BP = 32,
    COM_RXFRM_AC1_BP,
    COM_RXFRM_GW3_BP,
    COM_RXFRM_EAC1_BP,
    COM_RXFRM_AWD1_BP,
    COM_RXFRM_LVL1_BP,
    COM_RXFRM_LH3_BP,
    COM_RXFRM_LWS1_BP,

    /* --- receive frames (byte 5) --- */
    COM_RXFRM_CCTL_BP = 40,
    COM_RXFRM_ACCA_BP,
    COM_RXFRM_ACC1_RX_BP,
    COM_RXFRM_RCS1_BP,
    COM_RXFRM_TRBCH1_BP,
    COM_RXFRM_TRBCH2_BP,
    COM_RXFRM_NOX1V4_BP,
    COM_RXFRM_NOX2V4_BP,

    /* --- receive frames (byte 6) --- */
    /* first index in byte 6 = 48 */


    /* --- CAN version V6.x -------------------------------------------------------------------- */

    /* --- receive frames (byte 7) --- */
    COM_RXFRM_FIRSTV6_BP = 56,
    COM_RXFRM_ESP01_BP = COM_RXFRM_FIRSTV6_BP,
    COM_RXFRM_ESP02_BP,
    COM_RXFRM_ESP03_BP,
    COM_RXFRM_ESP16_BP,
    COM_RXFRM_ESP05_BP,
    COM_RXFRM_ESP07FR_BP,
    COM_RXFRM_ESPK10_BP,
    COM_RXFRM_EPB01_BP,

    /* --- receive frames (byte 8) --- */
    COM_RXFRM_GBX01_BP = 64,
    COM_RXFRM_GBX02_BP,
    COM_RXFRM_GBX03_BP,
    COM_RXFRM_GBX04_BP,
    COM_RXFRM_GBXHYB01_BP,

    /* --- receive frames (byte 9) --- */
    COM_RXFRM_DSP01_BP = 72,
    COM_RXFRM_DSP02_BP,
    COM_RXFRM_DSP03_BP,
    COM_RXFRM_FLS01_BP,
    COM_RXFRM_LH01_BP,
    COM_RXFRM_DIA01_BP,
    COM_RXFRM_GW05_BP,
    COM_RXFRM_GW11_BP,

    /* --- receive frames (byte 10) --- */
    COM_RXFRM_BEM01_BP = 80,
    COM_RXFRM_STS01_BP,
    COM_RXFRM_STIGN01_BP,
    COM_RXFRM_KSY02_BP,
    COM_RXFRM_LS01_BP,
    COM_RXFRM_ACC01_BP,
    COM_RXFRM_ACC05_BP,
    COM_RXFRM_TRLR01_BP,

    /* --- receive frames (byte 11) --- */
    COM_RXFRM_AC01_BP = 88,
    COM_RXFRM_STH01_BP,
    COM_RXFRM_SYS01_BP,
    COM_RXFRM_AIRBG01_BP,
    COM_RXFRM_AIRBG02_BP,
    COM_RXFRM_LWI01_BP,
    COM_RXFRM_SCU01_BP,
    COM_RXFRM_CHRSM01_BP,

    /* --- receive frames (byte 12) --- */
    COM_RXFRM_EAC01_BP = 96,
    COM_RXFRM_AWD02_BP,
    COM_RXFRM_LVL02_BP = 99,
    COM_RXFRM_EINH01_BP,
    COM_RXFRM_NOX1V6_BP = 102,
    COM_RXFRM_NOX2V6_BP,

    /* --- receive frames (byte 13) --- */
    COM_RXFRM_ESP21_BP = 104,
    COM_RXFRM_BEM05_BP,
    COM_RXFRM_GW72_BP,
    COM_RXFRM_GWFWK01_BP,

    /* --- receive frames (byte 14) --- */
    /* first index in byte 14 = 112 */

    /* --- receive frames (byte 15) --- */
    /* first index in byte 15 = 120 */

#if (HEVTYP_SY == 0)
    /* last possible element for CAN version V6.x is bit position 127! */
    COM_RXFRM_LAST_BP = 127                     /* CAUTION: MUST BE LAST ELEMENT FOR NON-HYBRID! */
#else

    /* --- Hybrid CAN frames ------------------------------------------------------------------- */
    /* first element for hyrid CAN frames is bit position 128! */

    /* Hybrid CAN frames (byte 16) */
    COM_RXFRM_FIRSTHYB_BP = 128,
    COM_RXFRM_BMS2_BP = COM_RXFRM_FIRSTHYB_BP,
    COM_RXFRM_BMS3_BP,
    COM_RXFRM_BMS4_BP,
    COM_RXFRM_BMS6_BP,
    COM_RXFRM_EM2_BP = 133,
    COM_RXFRM_EM3_BP,
    COM_RXFRM_EM4_BP,

    /* Hybrid CAN frames (byte 17) */
    COM_RXFRM_EM5_BP = 136,
    COM_RXFRM_EM6_BP,
    COM_RXFRM_GBXHC01_BP,
    COM_RXFRM_GBXHC02_BP,
    COM_RXFRM_EM7_BP,

    /* Hybrid CAN frames (byte 18) */
    COM_RXFRM_DC1_BP = 145,
    COM_RXFRM_DC2_BP,
    COM_RXFRM_CCU1_BP = 148,
    COM_RXFRM_CCU2_BP,
    COM_RXFRM_FIS1_BP = 151,
    COM_RXFRM_LASTHYB_BP = COM_RXFRM_FIS1_BP,
    COM_RXFRM_LAST_BP = COM_RXFRM_LASTHYB_BP    /* CAUTION: MUST BE LAST ELEMENT FOR HYBRID! */
#endif
};


/* size in bits of one array element of Com_stFrmRxEna and Com_stFrmTxEna, up to now these */
/* message arrays are of type uint8, so the number of bits is 8 */
#define COM_STENAMSK_LEN    8

/* dummy handle for unused bit positions */
#define COM_FRMHDL_UNUSED   0xFF



/* bit positions for accessing the bits of message Com_stCodFrmDisbl */
#define COM_STCODFRMDISBL_AC_BP         0   /* AC disabled via coding */
#define COM_STCODFRMDISBL_AIRBG_BP      1   /* Airbag disabled via coding */
#define COM_STCODFRMDISBL_AWD_BP        2   /* AWD disabled via coding */
#define COM_STCODFRMDISBL_PRKH_BP       3   /* Park Assistent disabled via coding */
#define COM_STCODFRMDISBL_STS_BP        4   /* Satellite Tracking System (STS) disabled via coding*/


/* Defines for long coding */
#define COM_BASSVRAPPL_PREPOST_DIS   0x00   /* pre-post-setting disabled */
#define COM_BASSVRAPPL_PARK_DIS      0x00   /* parkhilfe disabled, concern and long coding */
#define COM_BASSVRAPPL_STS_DIS       0x00   /* STS disabled, concern and long coding*/


__PRAGMA_USE__comcil__10ms__constant__arr8__START
/* cross tables */
extern const uint8 ComCIL_TxCrossTab_cs[];
extern const uint8 ComCIL_RxCrossTab_cs[];
__PRAGMA_USE__comcil__10ms__constant__arr8__END



/*
 ***************************************************************************************************
 * Macros
 ***************************************************************************************************
 */

/* macors to get Frm handle for given message enum */
#define COM_GET_TXFRMHDL(BitPos)        (ComCIL_TxCrossTab_cs[BitPos])
#define COM_GET_RXFRMHDL(BitPos)        (ComCIL_RxCrossTab_cs[BitPos])


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

/* process prototypes */
void ComCIL_Co_CANVer_Proc_ini(void);
void ComCIL_Co_Proc_ini(void);
void ComCIL_Co_Proc(void);
void ComCIL_SigBlk_Clear(void);
void ComCIL_SetTstFlags_Proc(void);

/* function prototypes */
void ComCIL_EnaDisTxFrm(uint8 node_u8, bool ena_b);
void ComCIL_EnaDisRxFrm(uint8 node_u8, bool ena_b);
uint16 ComCIL_SigBlk_Callback(uint8 ecu_idx);


#endif /* _COMCIL_CO_PUB_H */
