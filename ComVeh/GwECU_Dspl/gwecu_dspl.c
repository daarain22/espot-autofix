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
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* global types */
#include "common.h"
/* module interface */
#include "gwecu_dspl_inf.h"
/* private module interface */
#include "gwecu_dspl_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * GWECU_Dspl_Proc_ini.
 *
 * Initialisation process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Dspl_Proc_Ini(void)
{
    /* Initialisation for the ASW messages */
    /* Dspl_bHoodOpn    = FALSE;    */
    /* Dspl_bDrvDoorOpn = FALSE;    */
    /* Dspl_bWiper      = FALSE;    */
    /* Dspl_bRoofOpn    = FALSE;    */
    /* Dspl_bHoodOpnNoDeb = FALSE;   */
    /* Dspl_bSleepCrntSens = FALSE;   */
    /* Dspl_bTransptMode = FALSE;   */
    /* Dspl_bDoorOpnRrLeft = FALSE; */
    /* Dspl_bDoorOpnFrtPasgr = FALSE; */
    /* Dspl_bDoorOpnRrRht = FALSE; */
    /* Dspl_bDrvDoorActOpn = FALSE; */
    /* Dspl_bDoorLckDrv = FALSE; */

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_DsplWiper);
    ComCIL_InitSignalQuality(DSQ_DsplDrvDoor);
    ComCIL_InitSignalQuality(DSQ_DsplBCM1_02);
    ComCIL_InitSignalQuality(DSQ_DsplHoodNoDeb);
    ComCIL_InitSignalQuality(DSQ_DsplDoorFrtPasgr);
    ComCIL_InitSignalQuality(DSQ_DsplDoorRrLeft);
    ComCIL_InitSignalQuality(DSQ_DsplDoorRrRht);
    ComCIL_InitSignalQuality(DSQ_DsplDrvDoorAct);
    ComCIL_InitSignalQuality(DSQ_DsplRoofOpn);
    ComCIL_InitSignalQuality(DSQ_DsplDoorLckDrv);
    ComCIL_InitSignalQuality(DSQ_DsplSleepCrntSens);
    ComCIL_InitSignalQuality(DSQ_DsplTransptMode);

}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * GWECU_Dspl_Proc
 * Gateway process implementation for messages pertaining display information from Gateway ECU
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetDscPermission, SrvB_GetBit, DSM_ResetDebounce, DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Dspl_Proc(void)
{
    /*===========================================================================================*/
    /* --- Functions for GW05 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)

    /* Check if GW05 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW05_BP) != FALSE)
    {
        /* Reporting DFC only if there is no error in GW05 frame */
        if (DSM_GetDscPermission(FId_ComGW05DefTmp) != FALSE)
        {
            /* Perform the BCM1_02 frame reception check and report the timeout status to DFC */
            (void)DSM_DebRepCheck( DFC_ComBCM102TO
                                  ,((SrvB_GetBit(Com_stRtdFrmTO, COM_STDSPL_RTDFRMTO_BP)) ?
                                  DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                  ,0
                                  ,(uint32)DT
                                 );

            /* Perform the TSG_FT_1 frame reception check and report the timeout status to DFC */
            (void)DSM_DebRepCheck( DFC_ComTSGFT1TO
                                  ,((SrvB_GetBit(Com_stRtdFrmTO, COM_STRTDFRMTO_TSGFT1_BP)) ?
                                  DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                  ,0
                                  ,(uint32)DT
                                 );

            /* Perform the ILM_Fahrer_1 frame TO check and report the timeout status to DFC */
            (void)DSM_DebRepCheck( DFC_ComILMF1TO
                                   ,((SrvB_GetBit(Com_stRtdFrmTO, COM_STRTDFRMTO_ILMF1_BP)) ?
                                   DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                   ,0
                                   ,(uint32)DT
                                 );

            /* Perform the TSG_BT_1 frame TO check and report the timeout status to DFC */
            (void)DSM_DebRepCheck(DFC_ComTSGBT1TO
                                   ,((SrvB_GetBit(Com_stTSGTOut, COM_STTSGTOUT1_TSGBT1_BP)) ?
                                   DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                   ,0
                                   ,(uint32)DT
                                 );

            /* Perform the TSG_HL_1 frame TO check and report the timeout status to DFC */
            (void)DSM_DebRepCheck(DFC_ComTSGHL1TO
                                   ,((SrvB_GetBit(Com_stTSGTOut, COM_STTSGTOUT2_TSGHL1_BP)) ?
                                   DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                   ,0
                                   ,(uint32)DT
                                 );

           /* Perform the TSG_HR_1 frame TO check and report the timeout status to DFC */
            (void)DSM_DebRepCheck(DFC_ComTSGHR1TO
                                   ,((SrvB_GetBit(Com_stTSGTOut, COM_STTSGTOUT3_TSGHR1_BP)) ?
                                   DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                   ,0
                                   ,(uint32)DT
                                 );

        }
        else
        {
            /* Reset the error debouncing for the BCM1_02 frame */
            DSM_ResetDebounce(DFC_ComBCM102TO);

            /* Reset the error debouncing for the TSG_FT_1 frame */
            DSM_ResetDebounce(DFC_ComTSGFT1TO);

            /* Reset the error debouncing for the ILM_Fahrer_1 frame */
            DSM_ResetDebounce(DFC_ComILMF1TO);

            /* Reset the error debouncing for the TSG_BT_1 frame */
            DSM_ResetDebounce(DFC_ComTSGBT1TO);

            /* Reset the error debouncing for the TSG_BT_1 frame */
            DSM_ResetDebounce(DFC_ComTSGHL1TO);

            /* Reset the error debouncing for the TSG_BT_1 frame */
            DSM_ResetDebounce(DFC_ComTSGHR1TO);

        }

        /* Inline function to update the ASW message Dspl_bHoodOpn and the assosiated Sig Quality */
        GWECU_Dspl_DsplBCM1_02_inl();

        /* Update the ASW message Dspl_bDrvDoorOpn and the assosiated Sig Quality */
        GWECU_Dspl_DsplDrvDoor_inl();

        /* Update the ASW message Dspl_bDoorLckDrv and the assosiated Sig Quality */
        GWECU_Dspl_DsplDoorLckDrv_inl();

        /* Update the ASW message Dspl_bDoorOpnFrtPasgr and the associated Sig Quality */
        GWECU_Dspl_DsplDoorFrtPasgr_inl();

        /* Update the ASW message Dspl_bDoorOpnRrLeft and the associated Sig Quality */
        GWECU_Dspl_DsplDoorRrLeft_inl();

        /* Update the ASW message Dspl_bDoorOpnRrRht and the associated Sig Quality */
        GWECU_Dspl_DsplDoorRrRht_inl();

        /* Update the ASW message Dspl_bDrvDoorActOpn and the assosiated Sig Quality */
        GWECU_Dspl_DsplDrvDoorAct_inl();

        /* Inline function to update the ASW message Dspl_bWiper and the assosiated Sig Quality */
        GWECU_Dspl_DsplWiper_inl(COM_RXFRM_GW05_BP, FId_ComGW05DefTmp, FId_ComGW05Def, FId_ComILMF1Def);
    }
    else
    {
        /* Signal qualities are set to init values - Done during initialisation */
    }

    /* Check if GW11 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW11_BP) != FALSE)
    {
        /* Update the ASW message Dspl_bDirIndLeft and Dspl_bDirIndRht */
        GWECU_Dspl_DsplDirInd_inl();

        /* Inline function to update the ASW message FlSys_stFlTnkFlpOpn */
        GWECU_Dspl_TnkFlpOpn_inl();

        /* Inline function to update the ASW message FlSys_stFlTnkReq */
        GWECU_Dspl_FlTnkReq_inl();

        /* Update the ASW msgs with GW11 frame COM msgs based on the signal quality
        DSQ_DsplHoodNoDeb */
        GWECU_Dspl_DsplHoodNoDeb(FId_ComGW11DefTmp, FId_ComGW11Def, COM_RXFRM_GW11_BP);
    }
    else
    {
        /* nothing to do here */
    }

    /* Check if SYS01 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_SYS01_BP) != FALSE)
    {
        /* Update the ASW message Dspl_bTransptMode for transport mode info*/
        GWECU_Dspl_DsplTransptMode_inl(COM_RXFRM_SYS01_BP, FId_ComSYS01DefTmp, FId_ComSYS01Def);
    }
    else
    {
        /* nothing to do here */
    }

#endif
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
    /*===========================================================================================*/
    /* --- Functions for GW1 frame signals ----------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if GW1 frame is activated */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE )
    {
        /* Reporting DFC only if there is no error in GW1 frame */
        if (DSM_GetDscPermission(FId_ComGW1DefTmp) != FALSE)
        {
            /* Perform the ILM_Fahrer_1 frame TO check and report the timeout status to DFC */
            (void)DSM_DebRepCheck( DFC_ComILMF1TO
                                   ,((SrvB_GetBit(Com_stRtdFrmTO, COM_STRTDFRMTO_ILMF1_BP)) ?
                                   DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                   ,0
                                   ,(uint32)DT
                                 );


            /* Perform the TSG_FT_1 frame reception check and report the timeout status to DFC */
            (void)DSM_DebRepCheck( DFC_ComTSGFT1TO
                                  ,((SrvB_GetBit(Com_stRtdFrmTO, COM_STRTDFRMTO_TSGFT1_BP)) ?
                                  DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                  ,0
                                  ,(uint32)DT
                                 );

            /* Perform the LSM frame reception check and report the timeout status to DFC */
            (void)DSM_DebRepCheck( DFC_ComLSMTO
                                  ,((SrvB_GetBit(Com_stLSMFrmTO, COM_STRTDFRMTO_LSM_BP)) ?
                                  DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                  ,0
                                  ,(uint32)DT
                                 );

        }
        else
        {
            /* Reset the error debouncing for the ILM_Fahrer_1 frame */
            DSM_ResetDebounce(DFC_ComILMF1TO);

            /* Reset the error debouncing for the TSG_FT_1 frame */
            DSM_ResetDebounce(DFC_ComTSGFT1TO);

            /* Reset the error debouncing for the TSG_FT_1 frame */
            DSM_ResetDebounce(DFC_ComLSMTO);
        }

        /* Inline function to update the ASW message Dspl_bWiper and the assosiated Sig Quality */
        GWECU_Dspl_DsplWiper_inl(COM_RXFRM_GW1_BP, FId_ComGW1DefTmp, FId_ComGW1Def, FId_ComILMF1Def);

        /* Update the ASW message Dspl_bDrvDoorActOpn and the assosiated Sig Quality */
        GWECU_Dspl_DsplDrvDoorAct_inl();

        /* Update the ASW message Dspl_bDirIndLeft and Dspl_bDirIndRht */
        GWECU_Dspl_DsplDirInd_inl();

    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for ESCU frame signals ---------------------------------------------------- */
    /*===========================================================================================*/
    /* Architectural decision to have it in the wrong xxxecu because we have two sources and     */
    /* only one destination for Dspl_bDrvDoorOpn.                                                */

    /* Check if ESCU frame is enabled and PQ35/46 is selected */
    if (( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESCU_BP) != FALSE ) &&
        ( COM_CANVER_SEL(COM_STCANVER_PQ35_PQ46) != FALSE ))
    {
        /* Reporting DFC only if there is no error in ESCU frame */
        if (DSM_GetDscPermission(FId_ComESCUDefTmp) != FALSE)
        {
            /* Perform the BSG2 frame TO check and report the timeout status to DFC */
            (void)DSM_DebRepCheck( DFC_ComBSG2TO
                                   ,((SrvB_GetBit(Com_stBSGFrmTO, 1)) ?
                                   DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                   ,0
                                   ,(uint32)DT
                                 );
        }
        else
        {
            /* Reset the error debouncing for the ILM_Fahrer_1 frame */
            DSM_ResetDebounce(DFC_ComBSG2TO);
        }

        /* Update the ASW message Dspl_bDrvDoorOpn and the assosiated Sig Quality */
        GWECU_Dspl_DsplDrvDoor_inl();
    }
    else
    {

    }
     /* Check if GW1 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE )&&
           (SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_Q7) != FALSE))
    {
         /* Update the ASW msg Dspl_bHoodOpnNoDeb with ESCU frame COM msg Com_stHood.1 based on the signal quality
        DSQ_DsplHoodNoDeb */
        GWECU_Dspl_DsplHoodNoDeb(FId_ComGW1DefTmp, FId_ComGW1Def, COM_RXFRM_GW1_BP);
    }
    else
    {
        /* Signal qualities are set to init values - Done during initialisation */
    }

    /* Check if ESCU frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESCU_BP) != FALSE )
    {
        /* Inline function to update the ASW message Dspl_bHoodOpn and the assosiated Sig Quality */
        GWECU_Dspl_DsplBCM1_02_inl();
        /* Update the ASW msg Dspl_bHoodOpnNoDeb with ESCU frame COM msg Com_stHood.0 based on the signal quality
        DSQ_DsplHoodNoDeb */
        GWECU_Dspl_DsplHoodNoDeb(FId_ComESCUDefTmp, FId_ComESCUDef, COM_RXFRM_ESCU_BP);
    }
    else
    {
        /* Signal qualities are set to init values - Done during initialisation */
    }
       /*===========================================================================================*/
    /* --- Function for SYS1 Frame Signals ----------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if SYS1 frame is activated */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_SYS1_BP) != FALSE )
    {
        /* Update the ASW message Dspl_bSleepCrntSens  */
        GWECU_Dspl_DsplSleepCrntSens_inl(COM_RXFRM_SYS1_BP, FId_ComSYS1DefTmp, FId_ComSYS1Def);

        /* Update the ASW message Dspl_bTransptMode */
        GWECU_Dspl_DsplTransptMode_inl(COM_RXFRM_SYS1_BP, FId_ComSYS1DefTmp, FId_ComSYS1Def);
    }
    else
    {
        /* Signal qualities are set to init values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for GW2 frame signals ----------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if GW2 frame is activated */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW2_BP) != FALSE )
    {
        /* Update the ASW message Dspl_bRoofOpn */
        GWECU_Dspl_DsplRoofOpn_inl();
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
        /* Message value initialized with False */
    }

#endif
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplBCM1_02_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_DsplBCM1_02 based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplBCM1_02_inl(void)
{
    uint8 stSigQual;

    /* check which CAN version is selected */
    if ( SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V6) != FALSE )
    {
        /* set signal quality according to CAN/signal errors */
        /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                              (SrvB_GetBit(Com_stRtdFrmTO,COM_STDSPL_RTDFRMTO_BP)== FALSE)),
                                              ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComBCM102Def)!= FALSE)),
                                              &DSQ_DsplBCM1_02,
                                              FALSE,
                                              NULL);
    }
    else
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESCU_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComESCUDefTmp,
                                            &FId_ComESCUDef,
                                            &DSQ_DsplBCM1_02,
                                            FALSE,
                                            NULL);
    }

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Hood status information for ASW */
            Dspl_bHoodOpn = SrvB_GetBit(Com_stHood, COM_STDSPL_HOODOPN_BP);
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
    /* Required for Tester, since _bit datatype is not supported by tester */
    Dspl_stHoodOpn = ((uint8)Dspl_bHoodOpn & 0x01);
}


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplHoodNoDeb
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_DsplHoodNoDeb based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

static void GWECU_Dspl_DsplHoodNoDeb(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;
    bool bErrCond;

    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplHoodNoDeb,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* update non debounced hood status */
            /* MISRA RULE 33 VIOLATION: No side effects since functions only get status information */
            if ((( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW11_BP) != FALSE ))||
                 ((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE )&&
                  (SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_Q7) != FALSE)))

            {
                Dspl_bHoodOpnNoDeb = SrvB_GetBit(Com_stHood, COM_STDSPL_HOODNODEB_BP);
            }

            else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESCU_BP) != FALSE )
            {
                Dspl_bHoodOpnNoDeb = SrvB_GetBit(Com_stHood, COM_STDSPL_HOODOPN_BP);
            }
            else
            {
                Dspl_bHoodOpnNoDeb=0;
            }
            break;
        }
        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }
        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Bonnet closed */
            Dspl_bHoodOpnNoDeb = 0;
            break;
        }
    }

    /* check if there is no CAN error */
    if (DSM_GetDscPermission(FIdDefTmp) != FALSE)
    {
        /* calculate error condition: hood open and vehicle velocity > threshold */
        bErrCond = (bool)((Dspl_bHoodOpnNoDeb != FALSE) && (VehV_v > Com_vHoodOpnNpl_C));

        /* report error */
        (void)DSM_DebRepCheck( DFC_ComHoodOpnNpl,
                               (bErrCond != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK,
                               0,
                               (uint32)DT
                             );
    }
    else
    {
        /* reset error debouncing */
        DSM_ResetDebounce(DFC_ComHoodOpnNpl);
    }
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplDrvDoor_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplDrvDoor based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplDrvDoor_inl(void)
{
    uint8 stSigQual;
    bool  bDrvDoorOpn;    /* Driver door contact status */

    if (COM_CANVER_SEL(COM_STCANVER_PQ35_PQ46) != FALSE)
    {
        /* set signal quality according to CAN/signal errors */
        /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_ESCU_BP,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FId_ComESCUDefTmp)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComBSG2DefTmp)!= FALSE)),
                                              ((DSM_GetDscPermission(FId_ComESCUDef)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComBSG2Def)!= FALSE)),
                                              &DSQ_DsplDrvDoor,
                                              FALSE,
                                              NULL);
        /* Driver door contact status information for ASW */
        bDrvDoorOpn = (bool)((Com_stCANWkupReas == 3) && (Com_stCANWkupVld != FALSE));
    }
    else
    {
        /* set signal quality according to CAN/signal errors */
        /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                              (SrvB_GetBit(Com_stRtdFrmTO,COM_STRTDFRMTO_TSGFT1_BP)== FALSE)),
                                              ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComTSGFT1Def)!= FALSE)),
                                              &DSQ_DsplDrvDoor,
                                              FALSE,
                                              NULL);
        /* Driver door contact status information for ASW */
        bDrvDoorOpn = SrvB_GetBit(Com_stDoor, COM_STDSPL_DOOROPN_BP);
    }

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Driver door contact status information for ASW */
            Dspl_bDrvDoorOpn = bDrvDoorOpn;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            break;
        }
    }
}


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplWiper_inl
 * This inline function checks if any frame/hardware errors are present for GW1/GW05 frames and updates
 * the application software message (Dspl_bWiper) with the appropriate values. In case if no error
 * is present, then the application software message (Dspl_bWiper) takes the values sent over CAN
 * (Com_stWiper.0). Also reports signal quality DSQ_DsplWiper based on the error conditions.
 *
 * \param   void
 * \arg     FIdDefTmp (for temporary errors), FIdDef (for final errors), FIdAux (Auxiliary FId)
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplWiper_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef,
                                            DSM_FIdType FIdAux)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stSigQual = ComCIL_RepSignalQualityEx(FrmBitIdx,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FIdDefTmp)!= FALSE) &&
                                          (SrvB_GetBit(Com_stRtdFrmTO,COM_STRTDFRMTO_ILMF1_BP)== FALSE)),
                                          ((DSM_GetDscPermission(FIdDef)!= FALSE) &&
                                          (DSM_GetDscPermission(FIdAux)!= FALSE)),
                                          &DSQ_DsplWiper,
                                          FALSE,
                                          NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Wiper status information for ASW */
            Dspl_bWiper = SrvB_GetBit(Com_stWiper, COM_STWIPER_BP);
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplSleepCrntSens_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplSleepCrntSens based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplSleepCrntSens_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplSleepCrntSens,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Fabriksmodus information for ASW */
            Dspl_bSleepCrntSens = SrvB_GetBit(Com_stSleepCrntSens, 0);
            break;
        }
        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }
        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Fabriksmodus nicht active */
            Dspl_bSleepCrntSens = 0;
            break;
        }
    }

}


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplDrvDoorAct_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplDrvDoorAct based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQualityEx, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplDrvDoorAct_inl(void)
{
    uint8 stSigQual;
    bool  bDrvDoorActOpn;    /* Driver door contact status */

     /* check which CAN version is selected */
    if ( SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V4) != FALSE )
    {
        /* set signal quality according to CAN/signal errors */
        /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW1_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW1DefTmp)!= FALSE) &&
                                          (SrvB_GetBit(Com_stRtdFrmTO,COM_STRTDFRMTO_TSGFT1_BP)== FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW1Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComTSGFT1Def)!= FALSE)),
                                          &DSQ_DsplDrvDoorAct,
                                          FALSE,
                                          NULL);
        /* Driver door contact status information for ASW */
        bDrvDoorActOpn = SrvB_GetBit(Com_stDoorActOpn, COM_STDSPL_DOORACTOPN_BP);
    }
    else
    {
        /* set signal quality according to CAN/signal errors */
        /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                          (SrvB_GetBit(Com_stRtdFrmTO,COM_STRTDFRMTO_TSGFT1_BP)== FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComTSGFT1Def)!= FALSE)),
                                          &DSQ_DsplDrvDoorAct,
                                          FALSE,
                                          NULL);
        /* Driver door contact status information for ASW */
        bDrvDoorActOpn = SrvB_GetBit(Com_stDoor, COM_STDSPL_DOOROPN_BP);
    }

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Driver door contact status information for ASW */
            Dspl_bDrvDoorActOpn = bDrvDoorActOpn;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            Dspl_bDrvDoorActOpn = FALSE;
            break;
        }
    }
}


 /**
 ***************************************************************************************************
 * GWECU_Dspl_DsplDoorLckDrv_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplDoorLckDrv based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQualityEx, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplDoorLckDrv_inl(void)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                          (SrvB_GetBit(Com_stRtdFrmTO,COM_STRTDFRMTO_TSGFT1_BP)== FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComTSGFT1Def)!= FALSE)),
                                          &DSQ_DsplDoorLckDrv,
                                          FALSE,
                                          NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Driver door contact status information for ASW---> bit message */
            Dspl_bDoorLckDrv = SrvB_GetBit(Com_stDoorLckDrv, COM_STDOORLCKDRV_BP);
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            Dspl_bDoorLckDrv = FALSE;
            break;
        }
    }
}


 /**
 ***************************************************************************************************
 * GWECU_Dspl_DsplDoorFrtPasgr_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplDoorFrtPasgr based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQualityEx, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplDoorFrtPasgr_inl(void)
{
    uint8 stSigQual;
    bool  bDoorFrtPasgr;    /* Front passenger door open or close status */

    /* set signal quality according to CAN/signal errors */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                          (SrvB_GetBit(Com_stTSGTOut,COM_STTSGTOUT1_TSGBT1_BP)== FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComTSGBT1Def)!= FALSE)),
                                          &DSQ_DsplDoorFrtPasgr,
                                          FALSE,
                                          NULL);

    /* Front passenger door open/close status information for ASW */
    bDoorFrtPasgr = SrvB_GetBit(Com_stDoor, COM_STDSPL_BTDOOROPN_BP);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Front passenger door open/close status information for ASW---> bit message */
            Dspl_bDoorOpnFrtPasgr = bDoorFrtPasgr;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            Dspl_bDoorOpnFrtPasgr = FALSE;
            break;
        }
    }
}


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplDoorRrLeft_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplDoorRrLeft based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQualityEx, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplDoorRrLeft_inl(void)
{
    uint8 stSigQual;
    bool  bDoorRrLeft;    /* front passenger door open or close status */

    /* set signal quality according to CAN/signal errors */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                          (SrvB_GetBit(Com_stTSGTOut,COM_STTSGTOUT2_TSGHL1_BP)== FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComTSGHL1Def)!= FALSE)),
                                          &DSQ_DsplDoorRrLeft,
                                          FALSE,
                                          NULL);

    /* Front passenger door open/close status information for ASW */
    bDoorRrLeft = SrvB_GetBit(Com_stDoor, COM_STDSPL_HLDOOROPN_BP);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Front passenger door open/close status information for ASW---> bit message */
            Dspl_bDoorOpnRrLeft = bDoorRrLeft;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            Dspl_bDoorOpnRrLeft = FALSE;
            break;
        }
    }
}


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplDoorRrRht_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplDoorRrRht based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQualityEx, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplDoorRrRht_inl(void)
{
    uint8 stSigQual;
    bool  bDoorRrRht;    /* Front passenger door open or close status */

    /* set signal quality according to CAN/signal errors */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                          (SrvB_GetBit(Com_stTSGTOut,COM_STTSGTOUT3_TSGHR1_BP)== FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComTSGHR1Def)!= FALSE)),
                                          &DSQ_DsplDoorRrRht,
                                          FALSE,
                                          NULL);

    /* Front passenger door open/close status information for ASW */
    bDoorRrRht = SrvB_GetBit(Com_stDoor, COM_STDSPL_HRDOOROPN_BP);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Front passenger door open/close status information for ASW---> bit message */
            Dspl_bDoorOpnRrRht = bDoorRrRht;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            Dspl_bDoorOpnRrRht = FALSE;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplTransptMode_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplTransptMode based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplTransptMode_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplTransptMode,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Transport - mode information for ASW */
            Dspl_bTransptMode = SrvB_GetBit(Com_stTransptMode, 0);
            break;
        }
        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }
        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Transport mode nicht active */
            Dspl_bTransptMode = 0;
            break;
        }
    }
}


/**
 ***************************************************************************************************
 * GWECU_Dspl_TnkFlpOpn_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_FlSysTnkFlpOpn based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQualityEx, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_TnkFlpOpn_inl(void)
{
    uint8 stSigQual;
    bool  bTnkFlpOpn;    /* Tank Flap Status */

    /* set signal quality according to CAN/signal errors */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW11_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW11DefTmp)!= FALSE) &&
                                           (DSM_GetDscPermission(FId_ComTnkFlpOpnTmpDef)!= FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW11Def)!= FALSE) &&
                                           (DSM_GetDscPermission(FId_ComTnkFlpOpnDef)!= FALSE)),
                                          &DSQ_FlSysTnkFlpOpn,
                                          FALSE,
                                          NULL);

    /* Front passenger door open/close status information for ASW */
    bTnkFlpOpn = SrvB_GetBit(Com_stTnkFlpOpn, COM_STFLTNKFLPOPN_BP);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Front passenger door open/close status information for ASW---> bit message */
            FlSys_stFlTnkFlpOpn = bTnkFlpOpn;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            FlSys_stFlTnkFlpOpn = FALSE;
            break;
        }
    }
}


/**
 ***************************************************************************************************
 * GWECU_Dspl_FlTnkReq_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_FlSysFlTnkReq based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQualityEx, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_FlTnkReq_inl(void)
{
    uint8 stSigQual;
    bool  bFlTnkReq;    /* Fuel Tank Request */

    /* set signal quality according to CAN/signal errors */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW11_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW11DefTmp)!= FALSE) &&
                                           (DSM_GetDscPermission(FId_ComTnkReqTmpDef)!= FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW11Def)!= FALSE) &&
                                           (DSM_GetDscPermission(FId_ComTnkReqDef)!= FALSE)),
                                          &DSQ_FlSysFlTnkReq,
                                          FALSE,
                                          NULL);

    /* Front passenger door open/close status information for ASW */
    bFlTnkReq = SrvB_GetBit(Com_stTnkReq, COM_STFLTNKREQ_BP);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Front passenger door open/close status information for ASW---> bit message */
            FlSys_stFlTnkReq = bFlTnkReq;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            FlSys_stFlTnkReq = FALSE;
            break;
        }
    }
}


/**
 ***************************************************************************************************
 * GWECU_Dspl_DsplDirInd
 * This inline function updates the application software messages (Dspl_bDirIndLeft and
 * Dspl_bDirIndRht) with the appropriate value.
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 ***************************************************************************************************
 */

static inline void GWECU_Dspl_DsplDirInd_inl(void)
{
    /* Blinker Left information for ASW */
    Dspl_bDirIndLeft = SrvB_GetBit(Com_stDirInd, 0);

    /* Blinker Right information for ASW */
    Dspl_bDirIndRht = SrvB_GetBit(Com_stDirInd, 1);

    /* Tank Flap Status information for ASW - temporary solution ! */


    /* BCM Tank Request information for ASW - temporary solution ! */


}


/**
 ***************************************************************************************************
 * GWECU_Dspl_RoofOpn
 * Checks if frame/hardware errors present and updates the application software messages with the
 * appropriate values. In case if no errors present, the application software message takes
 * the values sent over CAN. Also reports signal quality DSQ_DsplRoofOpn based on the error
 * conditions.
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 ***************************************************************************************************
 */
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

static inline void GWECU_Dspl_DsplRoofOpn_inl(void)
{
    if (BasSvrAppl_swtLCodVehType == BASSVRAPPL_CABRIO)
    {

        uint8 stSigQual;

        /* Examine if there is a preliminary error (TO, DLC) or error value of frame */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_GW2_BP,
                                              BusDiag_bTDiagStrt,
                                              &FId_ComGW2DefTmp,
                                              &FId_ComGW2Def,
                                              &DSQ_DsplRoofOpn,
                                              SrvB_GetBit(Com_stVSG1TOut,COM_STVSG1TOUT_BP),
                                              &DFC_ComVSG1TO);

        /* Set messages for ASW depending on signal quality */
        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case COMCIL_QUAL_OK:
            {
                /* Wiper status information for ASW */
                Dspl_bRoofOpn = SrvB_GetBit(Com_stRoofOpn, COM_STROOFOPN_BP);
                break;
            }

            /* signal quality is preliminary frozen - freeze values */
            case COMCIL_QUAL_PREMFROZEN:
            {
                /* do nothing freeze values */
                break;
            }

            /* signal quality is defect - set defect values */
            case COMCIL_QUAL_INIT:
            case COMCIL_QUAL_DEFAULT:
            default:
            {
                Dspl_bRoofOpn = FALSE;
                break;
            }
        }
    }
    else
    {
        /* Signal qualities are set to init values - Done during initialisation */
    }
}
#endif
