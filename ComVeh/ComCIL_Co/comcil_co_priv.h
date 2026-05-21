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

#ifndef _COMCIL_CO_PRIV_H
#define _COMCIL_CO_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      ComCIL header file for private declarations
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
 * Offline plausibility check for array size of Com_stFrmTxEna and Com_stFrmTxEna2_CA
 * (COM_STFRMTXENA_ARRAYSIZE).
 * If an error is detected, swb will be stopped. To make the swb go through change the system
 * constant COM_STFRMTXENA_ARRAYSIZE in comcil_co_pavast.xml to the resulting integer value of the
 * equation (((COM_TXFRM_LAST_BP) / 8) + 1).
 *
 * NOTE: DO NOT CHANGE OR REMOVE THE FOLLOWING LINES IF YOU DO NOT KNOW WHAT YOU ARE DOING!!
 ***************************************************************************************************
 */
#define COM_CHECK_TXFRMENA_ARRAYSIZE     (((COM_TXFRM_LAST_BP) / COM_STENAMSK_LEN) + 1)

__PRAGMA_USE__comcil__10ms__constant__arr8__START
const uint8 Com_Dummy1_TxFrm_cu8[COM_STFRMTXENA_ARRAYSIZE - COM_CHECK_TXFRMENA_ARRAYSIZE];
const uint8 Com_Dummy2_TxFrm_cu8[COM_CHECK_TXFRMENA_ARRAYSIZE - COM_STFRMTXENA_ARRAYSIZE];
__PRAGMA_USE__comcil__10ms__constant__arr8__END

/*
 ***************************************************************************************************
 * Offline plausibility check for array size of Com_stFrmRxEna and Com_stFrmRxEna2_CA
 * (COM_STFRMRXENA_ARRAYSIZE).
 * If an error is detected, swb will be stopped. To make the swb go through check and change the
 * following system constants:
 * COM_STFRMRXENA_V4_ARRAYSIZE = ((((COM_RXFRM_FIRSTV6_BP) - 1) / COM_STENAMSK_LEN ) + 1)
 * COM_STFRMRXENA_V6_ARRAYSIZE = ((((COM_RXFRM_LAST_BP) / COM_STENAMSK_LEN) + 1) -
 *                               COM_CHECK_RXFRMENA_V4_ARRAYSIZE)
 *
 * NOTE: DO NOT CHANGE OR REMOVE THE FOLLOWING LINES IF YOU DO NOT KNOW WHAT YOU ARE DOING!!
 ***************************************************************************************************
 */
#define COM_CHECK_RXFRMENA_V4_ARRAYSIZE     ((((COM_RXFRM_FIRSTV6_BP) - 1) / COM_STENAMSK_LEN) + 1)

__PRAGMA_USE__comcil__10ms__constant__arr8__START
const uint8 Com_Dummy1_RxFrmV4_cu8[COM_STFRMRXENA_V4_ARRAYSIZE - COM_CHECK_RXFRMENA_V4_ARRAYSIZE];
const uint8 Com_Dummy2_RxFrmV4_cu8[COM_CHECK_RXFRMENA_V4_ARRAYSIZE - COM_STFRMRXENA_V4_ARRAYSIZE];
__PRAGMA_USE__comcil__10ms__constant__arr8__END

#if (HEVTYP_SY == 0)
#define COM_CHECK_RXFRMENA_V6_ARRAYSIZE     ((((COM_RXFRM_LAST_BP) / COM_STENAMSK_LEN) + 1) - \
                                            COM_CHECK_RXFRMENA_V4_ARRAYSIZE)
#else
#define COM_CHECK_RXFRMENA_V6_ARRAYSIZE     (((((COM_RXFRM_FIRSTHYB_BP) - 1) / COM_STENAMSK_LEN) + 1) - \
                                            COM_CHECK_RXFRMENA_V4_ARRAYSIZE)
#endif

__PRAGMA_USE__comcil__10ms__constant__arr8__START
const uint8 Com_Dummy1_RxFrmV6_cu8[COM_STFRMRXENA_V6_ARRAYSIZE - COM_CHECK_RXFRMENA_V6_ARRAYSIZE];
const uint8 Com_Dummy2_RxFrmV6_cu8[COM_CHECK_RXFRMENA_V6_ARRAYSIZE - COM_STFRMRXENA_V6_ARRAYSIZE];
__PRAGMA_USE__comcil__10ms__constant__arr8__END

#define COM_CHECK_RXFRMENA_ARRAYSIZE        (((COM_RXFRM_LAST_BP) / COM_STENAMSK_LEN) + 1)

__PRAGMA_USE__comcil__10ms__constant__arr8__START
const uint8 Com_Dummy1_RxFrm_cu8[COM_STFRMRXENA_ARRAYSIZE - COM_CHECK_RXFRMENA_ARRAYSIZE];
const uint8 Com_Dummy2_RxFrm_cu8[COM_CHECK_RXFRMENA_ARRAYSIZE - COM_STFRMRXENA_ARRAYSIZE];
__PRAGMA_USE__comcil__10ms__constant__arr8__END


#if (HEVTYP_SY != 0)

/* -------------------------------------------------------------------------------------------------
 * Offline plausibility check for hybrid array size of Com_stFrmTxEna and Com_stFrmTxEna2_CA
 * (COM_STFRMTXENA_ARRAYSIZE).
 * If an error is detected, swb will be stopped. To make the swb go through change the system
 * constant COM_STFRMTXENA_ARRAYSIZE:
 * COM_STFRMTXENA_ARRAYSIZE = ((((COM_TXFRM_LASTHYB_BP - COM_TXFRM_FIRSTVHYB_BP) / 8) + 1)
 *
 * NOTE: DO NOT CHANGE OR REMOVE THE FOLLOWING LINES IF YOU DO NOT KNOW WHAT YOU ARE DOING!!
 * -------------------------------------------------------------------------------------------------
 */
#define COM_CHECK_TXFRMENA_HYB_ARRAYSIZE  (((COM_TXFRM_LASTHYB_BP - COM_TXFRM_FIRSTHYB_BP) / 8) + 1)

__PRAGMA_USE__comcil__10ms__constant__arr8__START
const uint8 Com_Dummy1_TxFrmHyb_cu8[COM_STFRMTXENA_HYB_ARRAYSIZE - COM_CHECK_TXFRMENA_HYB_ARRAYSIZE];
const uint8 Com_Dummy2_TxFrmHyb_cu8[COM_CHECK_TXFRMENA_HYB_ARRAYSIZE - COM_STFRMTXENA_HYB_ARRAYSIZE];
__PRAGMA_USE__comcil__10ms__constant__arr8__END
/* -------------------------------------------------------------------------------------------------
 * Offline plausibility check for hybird array size of Com_stFrmRxEna and Com_stFrmRxEna2_CA
 * (COM_STFRMRXENA_HYB_ARRAYSIZE).
 * If an error is detected, swb will be stopped. To make the swb go through check and change the
 * following system constant:
 * COM_STFRMRXENA_HYB_ARRAYSIZE = ((((COM_RXFRM_LASTHYB_BP - COM_RXFRM_FIRSTVHYB_BP) / 8) + 1)
 *
 * NOTE: DO NOT CHANGE OR REMOVE THE FOLLOWING LINES IF YOU DO NOT KNOW WHAT YOU ARE DOING!!
 * -------------------------------------------------------------------------------------------------
 */
#define COM_CHECK_RXFRMENA_HYB_ARRAYSIZE  (((COM_RXFRM_LASTHYB_BP - COM_RXFRM_FIRSTHYB_BP) / 8) + 1)

__PRAGMA_USE__comcil__10ms__constant__arr8__START
const uint8 Com_Dummy1_RxFrmHyb_cu8[COM_STFRMRXENA_HYB_ARRAYSIZE - COM_CHECK_RXFRMENA_HYB_ARRAYSIZE];
const uint8 Com_Dummy2_RxFrmHyb_cu8[COM_CHECK_RXFRMENA_HYB_ARRAYSIZE - COM_STFRMRXENA_HYB_ARRAYSIZE];
__PRAGMA_USE__comcil__10ms__constant__arr8__END
#endif /* HEVTYP_SY */


/*
 ***************************************************************************************************
 * Offline plausibility check for COM_STFRMECUASGNMSK_ARRAYSIZE used for length of X-axis
 * for Com_stFrmECUAsgnMsk2_MAP.
 * COM_STFRMECUASGNMSK_ARRAYSIZE must be the maximum of COM_STFRMRXENA_V4_ARRAYSIZE and
 * COM_STFRMRXENA_V6_ARRAYSIZE.
 *
 * NOTE: COM_STFRMECUASGNMSK_ARRAYSIZE is used instead of COM_STFRMRXENA_ARRAYSIZE for the x-axis
 *       length of Com_stFrmECUAsgnMsk2_MAP to save calibration data resources, because dependend
 *       on the selected CAN version only a part (COM_STFRMRXENA_V4_ARRAYSIZE or
 *       COM_STFRMRXENA_V6_ARRAYSIZE) of the map Com_stFrmECUAsgnMsk2_MAP is needed.
 *       To save calibration data resources it has been decided to set the x-axis length to the
 *       maximum needed value.
 *       The disadvantage of this is to have different calibration for Com_stFrmECUAsgnMsk2_MAP
 *       dependend on the selected CAN version.
 *
 ***************************************************************************************************
 */
#if (COM_STFRMRXENA_V4_ARRAYSIZE > COM_STFRMRXENA_V6_ARRAYSIZE)

    #if (COM_STFRMECUASGNMSK_ARRAYSIZE != COM_STFRMRXENA_V4_ARRAYSIZE)
        #error COM_STFRMECUASGNMSK_ARRAYSIZE must be equal to COM_STFRMRXENA_V4_ARRAYSIZE!
    #endif

#elif (COM_STFRMRXENA_V4_ARRAYSIZE < COM_STFRMRXENA_V6_ARRAYSIZE)

    #if (COM_STFRMECUASGNMSK_ARRAYSIZE != COM_STFRMRXENA_V6_ARRAYSIZE)
        #error COM_STFRMECUASGNMSK_ARRAYSIZE must be equal to COM_STFRMRXENA_V6_ARRAYSIZE!
    #endif

#else

    #if ( (COM_STFRMECUASGNMSK_ARRAYSIZE != COM_STFRMRXENA_V4_ARRAYSIZE) || (COM_STFRMECUASGNMSK_ARRAYSIZE != COM_STFRMRXENA_V6_ARRAYSIZE) )
        #error COM_STFRMECUASGNMSK_ARRAYSIZE must be equal to COM_STFRMRXENA_V4_ARRAYSIZE or COM_STFRMRXENA_V6_ARRAYSIZE!
    #endif

#endif


/*
 ***************************************************************************************************
 * Offline plausibility check for COM_STCANVERMSK_V4, COM_STCANVERMSK_V4HYB and COM_STCANVERMSK_V6.
 ***************************************************************************************************
 */
#define COM_STCANVERMSK_V4_REF        ( COM_STCANVERMSK_PQ24 | \
                                        COM_STCANVERMSK_D1GP | \
                                        COM_STCANVERMSK_COLGP | \
                                        COM_STCANVERMSK_PQ35_PQ46 | \
                                        COM_STCANVERMSK_D3 | \
                                        COM_STCANVERMSK_Q7 | \
                                        COM_STCANVERMSK_C6 | \
                                        COM_STCANVERMSK_PQ25_T5GP )

#define COM_STCANVERMSK_V4HYB_REF     ( COM_STCANVERMSK_PL71HYB | \
                                        COM_STCANVERMSK_PQ35HYB )

#define COM_STCANVERMSK_V6_REF        ( COM_STCANVERMSK_B8 | \
                                        COM_STCANVERMSK_D4 | \
                                        COM_STCANVERMSK_TOUAREGNF )


#if (COM_STCANVERMSK_V4_REF != COM_STCANVERMSK_V4)
    #error COM_STCANVERMSK_V4 not defined properly!
#endif

#if (COM_STCANVERMSK_V4HYB_REF != COM_STCANVERMSK_V4HYB)
    #error COM_STCANVERMSK_V4HYB not defined properly!
#endif

#if (COM_STCANVERMSK_V6_REF != COM_STCANVERMSK_V6)
    #error COM_STCANVERMSK_V6 not defined properly!
#endif


/*
 ***************************************************************************************************
 * Offline plausibility check for COM_STCANVERMSK_SY
 ***************************************************************************************************
 */
#if ((COM_STCANVERMSK_SY != COM_STCANVERMSK_V4) && \
     (COM_STCANVERMSK_SY != COM_STCANVERMSK_V6) && \
     (COM_STCANVERMSK_SY != (COM_STCANVERMSK_V4 | COM_STCANVERMSK_V4HYB)) && \
     (COM_STCANVERMSK_SY != (COM_STCANVERMSK_V4 | COM_STCANVERMSK_V6)) && \
     (COM_STCANVERMSK_SY != COM_STCANVERMSK_ALL))
    #error COM_STCANVERMSK_SY has not allowed value!
#endif


/*
 ***************************************************************************************************
 * Offline plausibility check for consistency of COM_STCANVERMSK_SY with CANVER_SY
 * NOTE: COM_STCANVERMSK_SY is replaced by CANVER_SY. But COM_STCANVERMSK_SY is still used in a lot
 *       of files. Until this is changed, make sure that COM_STCANVERMSK_SY is consistent with
 *       CANVER_SY.
 ***************************************************************************************************
 */
#if ( (CANVER_SY == CANVER_V4V5) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) == 0) )
    #error CANVER_SY and COM_STCANVERMSK_SY not consistent!
#endif

#if ( (CANVER_SY == CANVER_MLB) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) == 0) )
    #error CANVER_SY and COM_STCANVERMSK_SY not consistent!
#endif

#if ( (CANVER_SY == CANVER_MQB) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) == 0) )
    #error CANVER_SY and COM_STCANVERMSK_SY not consistent!
#endif



/* start/end index for Com_stFrmRxEna for V4 CAN versions */
#define COM_STFRMRXENA_V4_STARTIDX      ((COM_RXFRM_FIRST_BP) / COM_STENAMSK_LEN)
#define COM_STFRMRXENA_V4_ENDIDX        (((COM_RXFRM_FIRSTV6_BP) - 1) / COM_STENAMSK_LEN)

/* start/end index for Com_stFrmRxEna for V6 CAN versions */
#define COM_STFRMRXENA_V6_STARTIDX      ((COM_RXFRM_FIRSTV6_BP) / COM_STENAMSK_LEN)
#define COM_STFRMRXENA_V6_ENDIDX        ((COM_RXFRM_LAST_BP) / COM_STENAMSK_LEN)


/* Testertext for ECU not used in timeout check for CAN signal blocks */
#define COM_STFRMRXTOUTTXT_NOTEXT       0x00
/* Norm value for ECU when frame is not enabled */
#define COM_STFRMRXTOUTNORMVAL_NOTEXT   0x00


/* maximum number of monitored CAN nodes */
#define COMCIL_NUMCAN_MAXNODEMON        4

/* maximum number of available CAN handles */
#define COMCIL_NUMCANHANDLES_MAX        CAN_MSG_OBJ_LEN_E

#define COMCIL_CANMSGBUF_INVALID        0xFF


/* macro to get index for Com_stFrmECUAsgnMsk2_MAP array for the given ECU index and index */
#define COM_GETFRMECUASGNMSKIDX(ecuidx, idx)        (2 + COM_STFRMECUASGNMSK_ARRAYSIZE + \
                                                    COM_STFRMRXTO_ARRAYSIZE + \
                                                    (idx * COM_STFRMRXTO_ARRAYSIZE) + \
                                                    ecuidx)
#if(HEVTYP_SY>0)
/*Position where V4HYB strats */
#define COM_STFRMRXTO_V4HYBSTRT     19
/* start/end index for Com_stFrmRxEna for HYB CAN versions */
#define COM_STFRMRXENA_HYB_STARTIDX  COM_RXFRM_FIRSTHYB_BP/COM_STENAMSK_LEN

/* macro to get index for Com_stFrmECUAsgnMskHyb_MAP array for the given ECU index and index */
#define COM_GETFRMECUASGNMSKHYBIDX(ecuidx, idx)        (2 + COM_STFRMRXENA_HYB_ARRAYSIZE + \
                                                            COM_STFRMRXTO_HYB_ARRAYSIZE + \
                                                       (idx * COM_STFRMRXTO_HYB_ARRAYSIZE) + \
                                                        ecuidx)


#endif

/* value for ACC follow to stop coding */
#ifdef BASSVRAPPL_ACCF2S
    #define COMCIL_CODCRCTLACC_ACCF2S  BASSVRAPPL_ACCF2S
#else
    #define COMCIL_CODCRCTLACC_ACCF2S  3
#endif

/* maximal value for timeout debounce reset counter after fadeout condition */
/* i.e. timeout debounce reset runs for DT (20ms) * 255 = 5.1 sec after fadeout condition got inactive */
#define COM_CTTOUTDEBRST_MAX        255


/*
 **************************************************************************************************
 * Transmit FRM handles
 **************************************************************************************************
 */

/* --- CAN version V4.x ------------------------------------------------------------------------ */

#ifdef FRM_ENG1_AVAILABLE
#define COM_FRMHDL_ENG1         ENG1
#else
#define COM_FRMHDL_ENG1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG2_AVAILABLE
#define COM_FRMHDL_ENG2         ENG2
#else
#define COM_FRMHDL_ENG2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG3_AVAILABLE
#define COM_FRMHDL_ENG3         ENG3
#else
#define COM_FRMHDL_ENG3         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG5_AVAILABLE
#define COM_FRMHDL_ENG5         ENG5
#else
#define COM_FRMHDL_ENG5         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG6_AVAILABLE
#define COM_FRMHDL_ENG6         ENG6
#else
#define COM_FRMHDL_ENG6         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG7_AVAILABLE
#define COM_FRMHDL_ENG7         ENG7
#else
#define COM_FRMHDL_ENG7         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG8_AVAILABLE
#define COM_FRMHDL_ENG8         ENG8
#else
#define COM_FRMHDL_ENG8         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGFLX_AVAILABLE
#define COM_FRMHDL_ENGFLX       ENGFLX
#else
#define COM_FRMHDL_ENGFLX       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGBRK_AVAILABLE
#define COM_FRMHDL_ENGBRK       ENGBRK
#else
#define COM_FRMHDL_ENGBRK       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ACC1_TX_AVAILABLE
#define COM_FRMHDL_ACC1_TX      ACC1_TX
#else
#define COM_FRMHDL_ACC1_TX      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGDSPL_AVAILABLE
#define COM_FRMHDL_ENGDSPL      ENGDSPL
#else
#define COM_FRMHDL_ENGDSPL      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG10_V4_AVAILABLE
#define COM_FRMHDL_ENG10V4      ENG10_V4
#else
#define COM_FRMHDL_ENG10V4      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSC2_TX_AVAILABLE
#define COM_FRMHDL_TSC2_TX      TSC2_TX
#else
#define COM_FRMHDL_TSC2_TX      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGACTR1_AVAILABLE
#define COM_FRMHDL_ENGACTR1     ENGACTR1
#else
#define COM_FRMHDL_ENGACTR1     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGHYB1_AVAILABLE
#define COM_FRMHDL_ENGHYB1      ENGHYB1
#else
#define COM_FRMHDL_ENGHYB1      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGHYB3_AVAILABLE
#define COM_FRMHDL_ENGHYB3      ENGHYB3
#else
#define COM_FRMHDL_ENGHYB3      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGCNG1_AVAILABLE
#define COM_FRMHDL_ENGCNG1      ENGCNG1
#else
#define COM_FRMHDL_ENGCNG1      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG12_AVAILABLE
#define COM_FRMHDL_ENG12        ENG12
#else
#define COM_FRMHDL_ENG12        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG13_AVAILABLE
#define COM_FRMHDL_ENG13        ENG13
#else
#define COM_FRMHDL_ENG13        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGNOX1_AVAILABLE
#define COM_FRMHDL_ENGNOX1      ENGNOX1
#else
#define COM_FRMHDL_ENGNOX1      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGNOX2_AVAILABLE
#define COM_FRMHDL_ENGNOX2      ENGNOX2
#else
#define COM_FRMHDL_ENGNOX2      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MT1_AVAILABLE
#define COM_FRMHDL_MT1          MT1
#else
#define COM_FRMHDL_MT1          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGSLV_AVAILABLE
#define COM_FRMHDL_ENGSLV       ENGSLV
#else
#define COM_FRMHDL_ENGSLV       COM_FRMHDL_UNUSED
#endif


/* --- CAN version V6.x ------------------------------------------------------------------------ */

#ifdef FRM_ENG01_AVAILABLE
#define COM_FRMHDL_ENG01        ENG01
#else
#define COM_FRMHDL_ENG01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG02_AVAILABLE
#define COM_FRMHDL_ENG02        ENG02
#else
#define COM_FRMHDL_ENG02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG03_AVAILABLE
#define COM_FRMHDL_ENG03        ENG03
#else
#define COM_FRMHDL_ENG03        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG04_AVAILABLE
#define COM_FRMHDL_ENG04        ENG04
#else
#define COM_FRMHDL_ENG04        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG05_AVAILABLE
#define COM_FRMHDL_ENG05        ENG05
#else
#define COM_FRMHDL_ENG05        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG06_AVAILABLE
#define COM_FRMHDL_ENG06        ENG06
#else
#define COM_FRMHDL_ENG06        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG07_AVAILABLE
#define COM_FRMHDL_ENG07        ENG07
#else
#define COM_FRMHDL_ENG07        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG08_AVAILABLE
#define COM_FRMHDL_ENG08        ENG08
#else
#define COM_FRMHDL_ENG08        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGCOD01_AVAILABLE
#define COM_FRMHDL_ENGCOD01     ENGCOD01
#else
#define COM_FRMHDL_ENGCOD01     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_WIV01_AVAILABLE
#define COM_FRMHDL_WIV01        WIV01
#else
#define COM_FRMHDL_WIV01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_OBD01_AVAILABLE
#define COM_FRMHDL_OBD01        OBD01
#else
#define COM_FRMHDL_OBD01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSK01_AVAILABLE
#define COM_FRMHDL_TSK01        TSK01
#else
#define COM_FRMHDL_TSK01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSK02_AVAILABLE
#define COM_FRMHDL_TSK02        TSK02
#else
#define COM_FRMHDL_TSK02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSK03_AVAILABLE
#define COM_FRMHDL_TSK03        TSK03
#else
#define COM_FRMHDL_TSK03        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSK04_AVAILABLE
#define COM_FRMHDL_TSK04        TSK04
#else
#define COM_FRMHDL_TSK04        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSK05_AVAILABLE
#define COM_FRMHDL_TSK05        TSK05
#else
#define COM_FRMHDL_TSK05        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_WBA01_AVAILABLE
#define COM_FRMHDL_WBA01        WBA01
#else
#define COM_FRMHDL_WBA01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG09_AVAILABLE
#define COM_FRMHDL_ENG09        ENG09
#else
#define COM_FRMHDL_ENG09        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG10_V6_AVAILABLE
#define COM_FRMHDL_ENG10V6      ENG10_V6
#else
#define COM_FRMHDL_ENG10V6      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGSLV01_AVAILABLE
#define COM_FRMHDL_ENGSLV01     ENGSLV01
#else
#define COM_FRMHDL_ENGSLV01     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_WBA02_AVAILABLE
#define COM_FRMHDL_WBA02        WBA02
#else
#define COM_FRMHDL_WBA02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG11_AVAILABLE
#define COM_FRMHDL_ENG11        ENG11
#else
#define COM_FRMHDL_ENG11        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG12_V6_AVAILABLE
#define COM_FRMHDL_ENG12V6      ENG12_V6
#else
#define COM_FRMHDL_ENG12V6      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG12V7_AVAILABLE
#define COM_FRMHDL_ENG12V7      ENG12V7
#else
#define COM_FRMHDL_ENG12V7      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG14_AVAILABLE
#define COM_FRMHDL_ENG14        ENG14
#else
#define COM_FRMHDL_ENG14        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG18_AVAILABLE
#define COM_FRMHDL_ENG18        ENG18
#else
#define COM_FRMHDL_ENG18        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG20_AVAILABLE
#define COM_FRMHDL_ENG20        ENG20
#else
#define COM_FRMHDL_ENG20        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_KNMO01_AVAILABLE
#define COM_FRMHDL_KNMO01        KNMO01
#else
#define COM_FRMHDL_KNMO01        COM_FRMHDL_UNUSED
#endif



/* --- Hybrid CAN Tx frames -------------------------------------------------------------------- */

#ifdef FRM_MSG1_AVAILABLE
#define COM_FRMHDL_MSG1         MSG1
#else
#define COM_FRMHDL_MSG1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG2_AVAILABLE
#define COM_FRMHDL_MSG2         MSG2
#else
#define COM_FRMHDL_MSG2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MoF_mMsg_HYB3_TX_HANDLE_AVAILABLE
#define COM_FRMHDL_MSGHYB03     MoF_mMsg_HYB3_TX_HANDLE
#else
#define COM_FRMHDL_MSGHYB03     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG4_AVAILABLE
#define COM_FRMHDL_MSG4         MSG4
#else
#define COM_FRMHDL_MSG4         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG5_AVAILABLE
#define COM_FRMHDL_MSG5         MSG5
#else
#define COM_FRMHDL_MSG5         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG6_AVAILABLE
#define COM_FRMHDL_MSG6         MSG6
#else
#define COM_FRMHDL_MSG6         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG7_AVAILABLE
#define COM_FRMHDL_MSG7         MSG7
#else
#define COM_FRMHDL_MSG7         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG8_AVAILABLE
#define COM_FRMHDL_MSG8         MSG8
#else
#define COM_FRMHDL_MSG8         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MoF_mMsg_HYB9_TX_HANDLE_AVAILABLE
#define COM_FRMHDL_MSGHYB09     MoF_mMsg_HYB9_TX_HANDLE
#else
#define COM_FRMHDL_MSGHYB09     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG10_AVAILABLE
#define COM_FRMHDL_MSG10        MSG10
#else
#define COM_FRMHDL_MSG10        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG15_AVAILABLE
#define COM_FRMHDL_MSG15        MSG15
#else
#define COM_FRMHDL_MSG15        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG16_AVAILABLE
#define COM_FRMHDL_MSG16        MSG16
#else
#define COM_FRMHDL_MSG16        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG17_AVAILABLE
#define COM_FRMHDL_MSG17        MSG17
#else
#define COM_FRMHDL_MSG17        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MSG18_AVAILABLE
#define COM_FRMHDL_MSG18        MSG18
#else
#define COM_FRMHDL_MSG18        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MOT20_AVAILABLE
#define COM_FRMHDL_MOT20        MOT20
#else
#define COM_FRMHDL_MOT20        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MOT21_AVAILABLE
#define COM_FRMHDL_MOT21        MOT21
#else
#define COM_FRMHDL_MOT21        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MOT22_AVAILABLE
#define COM_FRMHDL_MOT22        MOT22
#else
#define COM_FRMHDL_MOT22        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MOT23_AVAILABLE
#define COM_FRMHDL_MOT23        MOT23
#else
#define COM_FRMHDL_MOT23        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MOT24_AVAILABLE
#define COM_FRMHDL_MOT24        MOT24
#else
#define COM_FRMHDL_MOT24        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_MOT25_AVAILABLE
#define COM_FRMHDL_MOT25        MOT25
#else
#define COM_FRMHDL_MOT25        COM_FRMHDL_UNUSED
#endif


/*
 **************************************************************************************************
 * Receive FRM handles
 **************************************************************************************************
 */

/* --- CAN version V4.x ------------------------------------------------------------------------ */

#ifdef FRM_BRK1_AVAILABLE
#define COM_FRMHDL_BRK1         BRK1
#else
#define COM_FRMHDL_BRK1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BRK2_AVAILABLE
#define COM_FRMHDL_BRK2         BRK2
#else
#define COM_FRMHDL_BRK2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BRK3_AVAILABLE
#define COM_FRMHDL_BRK3         BRK3
#else
#define COM_FRMHDL_BRK3         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BRK4_AVAILABLE
#define COM_FRMHDL_BRK4         BRK4
#else
#define COM_FRMHDL_BRK4         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BRK5_AVAILABLE
#define COM_FRMHDL_BRK5         BRK5
#else
#define COM_FRMHDL_BRK5         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BST1_AVAILABLE
#define COM_FRMHDL_BST1         BST1
#else
#define COM_FRMHDL_BST1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BRK8_AVAILABLE
#define COM_FRMHDL_BRK8         BRK8
#else
#define COM_FRMHDL_BRK8         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSC1_AVAILABLE
#define COM_FRMHDL_TSC1         TSC1
#else
#define COM_FRMHDL_TSC1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSC2_AVAILABLE
#define COM_FRMHDL_TSC2         TSC2
#else
#define COM_FRMHDL_TSC2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSC3_AVAILABLE
#define COM_FRMHDL_TSC3         TSC3
#else
#define COM_FRMHDL_TSC3         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GME_AVAILABLE
#define COM_FRMHDL_GME          GME
#else
#define COM_FRMHDL_GME          COM_FRMHDL_UNUSED
#endif


#ifdef FRM_AC5_AVAILABLE
#define COM_FRMHDL_AC5          AC5
#else
#define COM_FRMHDL_AC5          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSC6_AVAILABLE
#define COM_FRMHDL_TSC6         TSC6
#else
#define COM_FRMHDL_TSC6         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_PRKH1_AVAILABLE
#define COM_FRMHDL_PRKH1         PRKH1
#else
#define COM_FRMHDL_PRKH1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TSCH1_AVAILABLE
#define COM_FRMHDL_TSCH1        TSCH1
#else
#define COM_FRMHDL_TSCH1        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DSP1_AVAILABLE
#define COM_FRMHDL_DSP1         DSP1
#else
#define COM_FRMHDL_DSP1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DSP2_AVAILABLE
#define COM_FRMHDL_DSP2         DSP2
#else
#define COM_FRMHDL_DSP2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DSP3_AVAILABLE
#define COM_FRMHDL_DSP3         DSP3
#else
#define COM_FRMHDL_DSP3         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_VL1_AVAILABLE
#define COM_FRMHDL_VL1          VL1
#else
#define COM_FRMHDL_VL1          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TOS_AVAILABLE
#define COM_FRMHDL_TOS          TOS
#else
#define COM_FRMHDL_TOS          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DIA1_AVAILABLE
#define COM_FRMHDL_DIA1         DIA1
#else
#define COM_FRMHDL_DIA1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GW1_AVAILABLE
#define COM_FRMHDL_GW1          GW1
#else
#define COM_FRMHDL_GW1          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GW2_AVAILABLE
#define COM_FRMHDL_GW2          GW2
#else
#define COM_FRMHDL_GW2          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESCU_AVAILABLE
#define COM_FRMHDL_ESCU         ESCU
#else
#define COM_FRMHDL_ESCU         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BEM1_AVAILABLE
#define COM_FRMHDL_BEM1         BEM1
#else
#define COM_FRMHDL_BEM1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_STIGN1_AVAILABLE
#define COM_FRMHDL_STIGN1       STIGN1
#else
#define COM_FRMHDL_STIGN1       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_SYS1_AVAILABLE
#define COM_FRMHDL_SYS1         SYS1
#else
#define COM_FRMHDL_SYS1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_PRKH01_AVAILABLE
#define COM_FRMHDL_PRKH01       PRKH01
#else
#define COM_FRMHDL_PRKH01       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BRK10_AVAILABLE
#define COM_FRMHDL_BRK10        BRK10
#else
#define COM_FRMHDL_BRK10        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BRK11_AVAILABLE
#define COM_FRMHDL_BRK11        BRK11
#else
#define COM_FRMHDL_BRK11        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_AIRBG1_AVAILABLE
#define COM_FRMHDL_AIRBG1       AIRBG1
#else
#define COM_FRMHDL_AIRBG1       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_AC1_AVAILABLE
#define COM_FRMHDL_AC1          AC1
#else
#define COM_FRMHDL_AC1          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GW3_AVAILABLE
#define COM_FRMHDL_GW3          GW3
#else
#define COM_FRMHDL_GW3          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EAC1_AVAILABLE
#define COM_FRMHDL_EAC1         EAC1
#else
#define COM_FRMHDL_EAC1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_AWD1_AVAILABLE
#define COM_FRMHDL_AWD1         AWD1
#else
#define COM_FRMHDL_AWD1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_LVL1_AVAILABLE
#define COM_FRMHDL_LVL1         LVL1
#else
#define COM_FRMHDL_LVL1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_LWS1_AVAILABLE
#define COM_FRMHDL_LWS1         LWS1
#else
#define COM_FRMHDL_LWS1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_LH3_AVAILABLE
#define COM_FRMHDL_LH3          LH3
#else
#define COM_FRMHDL_LH3          COM_FRMHDL_UNUSED
#endif

#ifdef FRM_CCTL_AVAILABLE
#define COM_FRMHDL_CCTL         CCTL
#else
#define COM_FRMHDL_CCTL         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ACCA_AVAILABLE
#define COM_FRMHDL_ACCA         ACCA
#else
#define COM_FRMHDL_ACCA         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ACC1_RX_AVAILABLE
#define COM_FRMHDL_ACC1_RX      ACC1_RX
#else
#define COM_FRMHDL_ACC1_RX      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_RCS1_AVAILABLE
#define COM_FRMHDL_RCS1         RCS1
#else
#define COM_FRMHDL_RCS1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TRBCH1_AVAILABLE
#define COM_FRMHDL_TRBCH1       TRBCH1
#else
#define COM_FRMHDL_TRBCH1       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TRBCH2_AVAILABLE
#define COM_FRMHDL_TRBCH2       TRBCH2
#else
#define COM_FRMHDL_TRBCH2       COM_FRMHDL_UNUSED
#endif

/*  It is necessary to have 2 bit positions for one frame because of the CAN signal block */
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

#ifdef FRM_NOX1_AVAILABLE
#define COM_FRMHDL_NOX1V4       NOX1
#else
#define COM_FRMHDL_NOX1V4       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_NOX2_AVAILABLE
#define COM_FRMHDL_NOX2V4       NOX2
#else
#define COM_FRMHDL_NOX2V4       COM_FRMHDL_UNUSED
#endif

#else
#define COM_FRMHDL_NOX1V4       COM_FRMHDL_UNUSED
#define COM_FRMHDL_NOX2V4       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EPB1_AVAILABLE
#define COM_FRMHDL_EPB1         EPB1
#else
#define COM_FRMHDL_EPB1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EPB2_AVAILABLE
#define COM_FRMHDL_EPB2         EPB2
#else
#define COM_FRMHDL_EPB2         COM_FRMHDL_UNUSED
#endif



/* --- CAN version V6.x ------------------------------------------------------------------------ */

#ifdef FRM_ENGHYB01_AVAILABLE
#define COM_FRMHDL_ENGHYB01     ENGHYB01
#else
#define COM_FRMHDL_ENGHYB01     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENGHYB02_AVAILABLE
#define COM_FRMHDL_ENGHYB02     ENGHYB02
#else
#define COM_FRMHDL_ENGHYB02     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ENG15PAG_AVAILABLE
#define COM_FRMHDL_ENG15PAG     ENG15PAG
#else
#define COM_FRMHDL_ENG15PAG     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESP01_AVAILABLE
#define COM_FRMHDL_ESP01        ESP01
#else
#define COM_FRMHDL_ESP01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESP02_AVAILABLE
#define COM_FRMHDL_ESP02        ESP02
#else
#define COM_FRMHDL_ESP02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GBX01_AVAILABLE
#define COM_FRMHDL_GBX01        GBX01
#else
#define COM_FRMHDL_GBX01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GBX02_AVAILABLE
#define COM_FRMHDL_GBX02        GBX02
#else
#define COM_FRMHDL_GBX02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GBX03_AVAILABLE
#define COM_FRMHDL_GBX03        GBX03
#else
#define COM_FRMHDL_GBX03        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GBX04_AVAILABLE
#define COM_FRMHDL_GBX04        GBX04
#else
#define COM_FRMHDL_GBX04        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GBXHYB01_AVAILABLE
#define COM_FRMHDL_GBXHYB01     GBXHYB01
#else
#define COM_FRMHDL_GBXHYB01     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DSP01_AVAILABLE
#define COM_FRMHDL_DSP01        DSP01
#else
#define COM_FRMHDL_DSP01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DIA01_AVAILABLE
#define COM_FRMHDL_DIA01        DIA01
#else
#define COM_FRMHDL_DIA01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GW05_AVAILABLE
#define COM_FRMHDL_GW05         GW05
#else
#define COM_FRMHDL_GW05         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GW11_AVAILABLE
#define COM_FRMHDL_GW11         GW11
#else
#define COM_FRMHDL_GW11         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BEM01_AVAILABLE
#define COM_FRMHDL_BEM01        BEM01
#else
#define COM_FRMHDL_BEM01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_STS01_AVAILABLE
#define COM_FRMHDL_STS01        STS01
#else
#define COM_FRMHDL_STS01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_STIGN01_AVAILABLE
#define COM_FRMHDL_STIGN01      STIGN01
#else
#define COM_FRMHDL_STIGN01      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_KSY02_AVAILABLE
#define COM_FRMHDL_KSY02        KSY02
#else
#define COM_FRMHDL_KSY02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_LS01_AVAILABLE
#define COM_FRMHDL_LS01         LS01
#else
#define COM_FRMHDL_LS01         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ACC01_AVAILABLE
#define COM_FRMHDL_ACC01        ACC01
#else
#define COM_FRMHDL_ACC01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ACC05_AVAILABLE
#define COM_FRMHDL_ACC05        ACC05
#else
#define COM_FRMHDL_ACC05        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_AC01_AVAILABLE
#define COM_FRMHDL_AC01         AC01
#else
#define COM_FRMHDL_AC01         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESP03_AVAILABLE
#define COM_FRMHDL_ESP03        ESP03
#else
#define COM_FRMHDL_ESP03        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESP16_AVAILABLE
#define COM_FRMHDL_ESP16        ESP16
#else
#define COM_FRMHDL_ESP16        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESP05_AVAILABLE
#define COM_FRMHDL_ESP05        ESP05
#else
#define COM_FRMHDL_ESP05        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESP07FR_AVAILABLE
#define COM_FRMHDL_ESP07FR        ESP07FR
#else
#define COM_FRMHDL_ESP07FR        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESPK10_AVAILABLE
#define COM_FRMHDL_ESPK10       ESPK10
#else
#define COM_FRMHDL_ESPK10        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_STH01_AVAILABLE
#define COM_FRMHDL_STH01        STH01
#else
#define COM_FRMHDL_STH01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_SYS01_AVAILABLE
#define COM_FRMHDL_SYS01        SYS01
#else
#define COM_FRMHDL_SYS01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_AIRBG01_AVAILABLE
#define COM_FRMHDL_AIRBG01      AIRBG01
#else
#define COM_FRMHDL_AIRBG01      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_AIRBG02_AVAILABLE
#define COM_FRMHDL_AIRBG02      AIRBG02
#else
#define COM_FRMHDL_AIRBG02      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_LWI01_AVAILABLE
#define COM_FRMHDL_LWI01        LWI01
#else
#define COM_FRMHDL_LWI01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_SCU01_AVAILABLE
#define COM_FRMHDL_SCU01        SCU01
#else
#define COM_FRMHDL_SCU01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_CHRSM01_AVAILABLE
#define COM_FRMHDL_CHRSM01      CHRSM01
#else
#define COM_FRMHDL_CHRSM01      COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DSP02_AVAILABLE
#define COM_FRMHDL_DSP02        DSP02
#else
#define COM_FRMHDL_DSP02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DSP03_AVAILABLE
#define COM_FRMHDL_DSP03        DSP03
#else
#define COM_FRMHDL_DSP03        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EPB01_AVAILABLE
#define COM_FRMHDL_EPB01        EPB01
#else
#define COM_FRMHDL_EPB01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_LH01_AVAILABLE
#define COM_FRMHDL_LH01         LH01
#else
#define COM_FRMHDL_LH01         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_TRLR01_AVAILABLE
#define COM_FRMHDL_TRLR01       TRLR01
#else
#define COM_FRMHDL_TRLR01       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_FLS01_AVAILABLE
#define COM_FRMHDL_FLS01        FLS01
#else
#define COM_FRMHDL_FLS01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EAC01_AVAILABLE
#define COM_FRMHDL_EAC01        EAC01
#else
#define COM_FRMHDL_EAC01        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_AWD02_AVAILABLE
#define COM_FRMHDL_AWD02        AWD02
#else
#define COM_FRMHDL_AWD02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_LVL02_AVAILABLE
#define COM_FRMHDL_LVL02        LVL02
#else
#define COM_FRMHDL_LVL02        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EINH01_AVAILABLE
#define COM_FRMHDL_EINH01       EINH01
#else
#define COM_FRMHDL_EINH01       COM_FRMHDL_UNUSED
#endif


/*  It is necessary to have 2 bit positions for one frame because of the CAN signal block */
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
#ifdef FRM_NOX1_AVAILABLE
#define COM_FRMHDL_NOX1V6       NOX1
#else
#define COM_FRMHDL_NOX1V6       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_NOX2_AVAILABLE
#define COM_FRMHDL_NOX2V6       NOX2
#else
#define COM_FRMHDL_NOX2V6       COM_FRMHDL_UNUSED
#endif

#else
#define COM_FRMHDL_NOX1V6       COM_FRMHDL_UNUSED
#define COM_FRMHDL_NOX2V6       COM_FRMHDL_UNUSED
#endif

#ifdef FRM_ESP21_AVAILABLE
#define COM_FRMHDL_ESP21        ESP21
#else
#define COM_FRMHDL_ESP21        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BEM05_AVAILABLE
#define COM_FRMHDL_BEM05        BEM05
#else
#define COM_FRMHDL_BEM05        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GW72_AVAILABLE
#define COM_FRMHDL_GW72         GW72
#else
#define COM_FRMHDL_GW72         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GWFWK01_AVAILABLE
#define COM_FRMHDL_GWFWK01         GWFWK01
#else
#define COM_FRMHDL_GWFWK01         COM_FRMHDL_UNUSED
#endif

/* --- Hybrid CAN Rx handles ------------------------------------------------------------------- */

#ifdef FRM_BMS2_AVAILABLE
#define COM_FRMHDL_BMS2         BMS2
#else
#define COM_FRMHDL_BMS2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BMS3_AVAILABLE
#define COM_FRMHDL_BMS3         BMS3
#else
#define COM_FRMHDL_BMS3         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BMS4_AVAILABLE
#define COM_FRMHDL_BMS4         BMS4
#else
#define COM_FRMHDL_BMS4         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_BMS6_AVAILABLE
#define COM_FRMHDL_BMS6         BMS6
#else
#define COM_FRMHDL_BMS6         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EM2_AVAILABLE
#define COM_FRMHDL_EM2         EM2
#else
#define COM_FRMHDL_EM2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EM3_AVAILABLE
#define COM_FRMHDL_EM3         EM3
#else
#define COM_FRMHDL_EM3         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EM4_AVAILABLE
#define COM_FRMHDL_EM4         EM4
#else
#define COM_FRMHDL_EM4         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EM5_AVAILABLE
#define COM_FRMHDL_EM5         EM5
#else
#define COM_FRMHDL_EM5         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EM6_AVAILABLE
#define COM_FRMHDL_EM6         EM6
#else
#define COM_FRMHDL_EM6         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GBXHC01_AVAILABLE
#define COM_FRMHDL_GBXHC01     GBXHC01
#else
#define COM_FRMHDL_GBXHC01     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_GBXHC02_AVAILABLE
#define COM_FRMHDL_GBXHC02     GBXHC02
#else
#define COM_FRMHDL_GBXHC02     COM_FRMHDL_UNUSED
#endif

#ifdef FRM_EM7_AVAILABLE
#define COM_FRMHDL_EM7         EM7
#else
#define COM_FRMHDL_EM7         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DC1_AVAILABLE
#define COM_FRMHDL_DC1         DC1
#else
#define COM_FRMHDL_DC1         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_DC2_AVAILABLE
#define COM_FRMHDL_DC2         DC2
#else
#define COM_FRMHDL_DC2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_CCU1_AVAILABLE
#define COM_FRMHDL_CCU1        CCU1
#else
#define COM_FRMHDL_CCU1        COM_FRMHDL_UNUSED
#endif

#ifdef FRM_CCU2_AVAILABLE
#define COM_FRMHDL_CCU2        CCU2
#else
#define COM_FRMHDL_CCU2         COM_FRMHDL_UNUSED
#endif

#ifdef FRM_FIS1_AVAILABLE
#define COM_FRMHDL_FIS1        FIS1
#else
#define COM_FRMHDL_FIS1        COM_FRMHDL_UNUSED
#endif


/* scheduling information structure */
typedef struct
{
    const uint8 dHndlStrt_u8;
    const uint8 dHndlEnd_u8;
    const uint32 tiCycl_u32;
} ComCIL_SchedInfo_t;


/*
 ***************************************************************************************************
 * Extern Declerations
 ***************************************************************************************************
 */
//__PRAGMA_USE__comcil__20ms__constant__s32__START
extern const FrmSch_SchedMsgTab_t FrmSch_SchedTab_cs[];
//__PRAGMA_USE__comcil__20ms__constant__s32__END

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static inline void   ComCIL_Co_TOutFadeout_inl(uint node);
static inline void   ComCIL_Co_stFrmRxEna_inl(void);
static inline void   ComCIL_Co_stFrmTxEna_inl(void);
static inline void   ComCIL_Co_CalcNumCANBufUsd(void);
static inline void   ComCIL_Co_RxFrmEnaRuntime(void);
static inline void   ComCIL_Co_TxFrmEnaRuntime(void);
static inline void   ComCIL_Co_stSigBlk_inl(void);
static inline void   ComCIL_Co_stSigBlk_ini_inl(void);
static inline void   ComCIL_Co_stFrmRxTOut_inl(void);
static inline void   ComCIL_Co_NoCom_inl(uint node);
static inline uint32 ComCIL_GetRxModeCycleTime_inl(uint8 frmhdl_u8);
static inline void   ComCIL_RxDisbldFrm_inl(uint bitpos);
static inline void   ComCIL_Co_CodFrmDisbl_inl(void) __attribute__ ((always_inline));

/***************************************************************************************************
* Inline Functions
***************************************************************************************************/

#endif /* _COMCIL_CO_PRIV_H */
