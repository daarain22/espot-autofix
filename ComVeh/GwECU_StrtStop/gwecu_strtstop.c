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

#include "common.h"
#include "gwecu_strtstop_inf.h"
#include "gwecu_strtstop_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * GWECU_Dspl_Proc_ini.
 *
 * Initialization process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_StrtStop_Proc_Ini(void)
{
    /* Initialise the Signal qualities to init (1) value */
    ComCIL_InitSignalQuality(DSQ_StrtStopSwt);
    ComCIL_InitSignalQuality(DSQ_StrtStopKlsStrt);
    ComCIL_InitSignalQuality(DSQ_StrtStopQSP);
    ComCIL_InitSignalQuality(DSQ_StrtStopFA);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_StrtStop_Proc
 * Gateway process implementation for messages pertaining StartStop information from Gateway ECU
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetDscPermission, SrvB_GetBit, DSM_ResetDebounce, DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_StrtStop_Proc(void)
{
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    /*===========================================================================================*/
    /* --- Functions for GW2 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/
    /* Check if GW2 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW2_BP) != FALSE)
    {
        /* get Kessy start stop info */
        GWECU_StrtStop_KlsStrt_inl();
    }
    else
    {
        /* all DSQ on COMCIL_QUAL_INIT based on initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for Parkhilfe_01 frame signals ------------------------------------------------ */
    /*===========================================================================================*/
    /* Check if Parkhilfe_01 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH01_BP) != FALSE)
    {
        /* Update the ASW message StrtStop_MnvrAsst and the assosiated Sig Quality */
        GWECU_StrtStop_MnvrAsst(FId_ComPRKH01DefTmp, FId_ComPRKH01Def, COM_RXFRM_PRKH01_BP);
    }
    else
    {
        /* all DSQ on COMCIL_QUAL_INIT based on initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for Parkhilfe_1 frame signals ------------------------------------------------ */
    /*===========================================================================================*/
    /* Check if Parkhilfe_1 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH1_BP) != FALSE)
    {
        /* Update the ASW message StrtStop_MnvrAsst and the assosiated Sig Quality */
        GWECU_StrtStop_MnvrAsst(FId_ComPRKH1DefTmp, FId_ComPRKH1Def, COM_RXFRM_PRKH1_BP);
    }
    else
    {
        /* all DSQ on COMCIL_QUAL_INIT based on initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for Klima_5 frame signals ------------------------------------------------ */
    /*===========================================================================================*/
    /* Check if Klima_5 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AC5_BP) != FALSE)
    {
        /* Update the ASW message StrtStop_stStrtStopSwt and the assosiated Sig Quality */
        GWECU_StrtStop_StrtStopSwt(FId_ComAC5DefTmp, FId_ComAC5Def, COM_RXFRM_AC5_BP);
    }
    else
    {
        /* all DSQ on COMCIL_QUAL_INIT based on initialisation */
    }


#endif

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)

    /*===========================================================================================*/
    /* --- Functions for GW05 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/
    /* Check if GW05 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW05_BP) != FALSE)
    {
        /* Update the ASW message StrtStop_MnvrAsst and the assosiated Sig Quality */
        GWECU_StrtStop_MnvrAsst(FId_ComGW05DefTmp, FId_ComGW05Def, COM_RXFRM_GW05_BP);            

        /* Update the ASW message StrtStop_StrtStopSwt and the assosiated Sig Quality */
        GWECU_StrtStop_StrtStopSwt(FId_ComGW05DefTmp, FId_ComGW05Def, COM_RXFRM_GW05_BP);

        /* Update the ASW message StrtStop_stQSPReq and the assosiated Sig Quality */
        GWECU_StrtStop_QSPReq_inl();            

        /* Update the ASW message StrtStop_stFAReq and the assosiated Sig Quality */
        GWECU_StrtStop_FAReq_inl();            
    }
    else
    {
        /* all DSQ on COMCIL_QUAL_INIT based on initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for Kessy_02 frame signals ------------------------------------------------ */
    /*===========================================================================================*/
    /* Check if Kessy_02 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_KSY02_BP) != FALSE)
    {
        /* get Kessy start stop info */
        GWECU_StrtStop_KlsStrt_inl();
    }
    else
    {
        /* all DSQ on COMCIL_QUAL_INIT based on initialisation */
    }
#endif

}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_StrtStop_MnvrAsst
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_StrtStopMnvrAsst based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

static void GWECU_StrtStop_MnvrAsst(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* check which CAN version is selected */
    if ( SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V6) != FALSE )
    {
        /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of GW05 frame*/
        stSigQual = ComCIL_RepSignalQualityEx(FrmBitIdx,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FIdDefTmp)!= FALSE) &&
                                               (DSM_GetDscPermission(FId_ComPRKA01DefTmp)!= FALSE)),
                                              ((DSM_GetDscPermission(FIdDef)!= FALSE) &&
                                               (DSM_GetDscPermission(FId_ComPRKA01Def)!= FALSE)),
                                              &DSQ_StrtStopMnvrAsst,
                                              FALSE,
                                              NULL);
    }
    else
    {
        /* MISRA RULE 33 VIOLATION: "No side effect" because only observer are used */
        /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of Parkhilfe_01 frame*/
        stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                            BusDiag_bTDiagStrt,
                                            &FIdDefTmp,
                                            &FIdDef,
                                            &DSQ_StrtStopMnvrAsst,
                                            FALSE,
                                            NULL);
    }

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Check if PRKH01 Frame is enabled */
            if (FrmBitIdx == COM_RXFRM_PRKH01_BP || COM_RXFRM_GW05_BP)
            {
                /* Parkhilfe Start-Stop information for ASW */
                StrtStop_stMnvrAsst = Com_stParkAsstStrtStop ;
            }
            /* Check if PRKH1 Frame is enabled */
            else if (FrmBitIdx == COM_RXFRM_PRKH1_BP)
            {
                /* Parkhilfe Start-Stop information for ASW */
                StrtStop_stMnvrAsst = Com_stParkAsstStrtStop2 ;
            }
            else
            {
                /* Do Nothing */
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
            /* set init value */
            StrtStop_stMnvrAsst = 0;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_StrtStop_StrtStopSwt
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_StrtStopSwt based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

static void GWECU_StrtStop_StrtStopSwt(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;
    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of GW05 frame*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_StrtStopSwt,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Hood status information for ASW */
            StrtStop_stStrtStopSwt = Com_stStrtStopSwt;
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
            /* set init value */
            StrtStop_stStrtStopSwt = 0;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_StrtStop_KlsStrt_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_StrtStopKlsStrt based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_StrtStop_KlsStrt_inl(void)
{
    uint8 stSigQual;


    /* check which CAN version is selected */
    if ( SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V6) != FALSE )
    {
        /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of Kessy_02 frame*/
     stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_KSY02_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComKSY02DefTmp,
                                        &FId_ComKSY02Def,
                                        &DSQ_StrtStopKlsStrt,
                                        FALSE,
                                        NULL);
    }
    else
    {
        /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of GW2 frame*/
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW2_BP,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FId_ComGW2DefTmp)!= FALSE) &&
                                               (DSM_GetDscPermission(FId_ComKSY04DefTmp)!= FALSE)),
                                              ((DSM_GetDscPermission(FId_ComGW2Def)!= FALSE) &&
                                               (DSM_GetDscPermission(FId_ComKSY04Def)!= FALSE)),
                                              &DSQ_StrtStopKlsStrt,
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
            StrtStop_stKlsStrt = Com_stKessyStrtStop;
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
            /* set init value */
            StrtStop_stKlsStrt = 0;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * GWECU_StrtStop_QSPReq_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_StrtStopQSP based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_StrtStop_QSPReq_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of GW05 frame*/
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                           (DSM_GetDscPermission(FId_ComQSP01DefTmp)!= FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                           (DSM_GetDscPermission(FId_ComQSP01Def)!= FALSE)),
                                          &DSQ_StrtStopQSP,
                                          FALSE,
                                          NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* SQP Start-Stop information for ASW */
            StrtStop_stQSPReq = Com_stQSPStrtStop;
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
            /* set init value */
            StrtStop_stQSPReq = 0;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * GWECU_StrtStop_FAReq_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_StrtStopFA based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_StrtStop_FAReq_inl(void)
{
    uint8 stSigQual;

        /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of GW05 frame*/
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW05_BP,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FId_ComGW05DefTmp)!= FALSE) &&
                                               (DSM_GetDscPermission(FId_ComFA02DefTmp)!= FALSE)),
                                              ((DSM_GetDscPermission(FId_ComGW05Def)!= FALSE) &&
                                               (DSM_GetDscPermission(FId_ComFA02Def)!= FALSE)),
                                              &DSQ_StrtStopFA,
                                              FALSE,
                                              NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* SQP Start-Stop information for ASW */
            StrtStop_stFAReq = Com_stFAStrtStop;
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
            /* set init value */
            StrtStop_stFAReq = 0;
            break;
        }
    }
}
