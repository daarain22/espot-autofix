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
#include "gwecu_auxhtg_inf.h"
/* private module interface */
#include "gwecu_auxhtg_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * GWECU_AuxHtg_Proc_Ini.
 *
 * Initialisation process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_AuxHtg_Proc_Ini(void)
{
    /* AuxHtg_bActv       = FALSE;                           */
    /* AuxHtg_bEngPreWrm  = FALSE;                           */
    /* AuxHtg_bFlPmpReq   = FALSE;                           */

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_AuxHtgSt);
    ComCIL_InitSignalQuality(DSQ_AuxHtgFlPmpReq);
}

 __PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_AuxHtg_Proc
 * Process for calculation of auxiliary heating signals
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_GetFrmEna
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void GWECU_AuxHtg_Proc(void)
{

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
    /* check if GW1 frame is enabled and selected*/
    if ((Com_swtAuxHtg_C == COM_AUXHTGSEL_GW1) &&
        (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE))
    {
        GWECU_AuxHtg_AuxHtgSt_GW1_inl();
    }
    /* check if AC1 frame is enabled and selected*/
    else if ((Com_swtAuxHtg_C == COM_AUXHTGSEL_AC1) &&
             (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AC1_BP) != FALSE))
    {
        GWECU_AuxHtg_AuxHtgSt_AC1_inl();
    }
    else
    {
        /* Report the signal quality as defect is done in Ini*/
        /* ComCIL_InitSignalQuality(DSQ_AuxHtgSt);*/
    }

    /* check if ESCU or GW1 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESCU_BP) != FALSE) ||
         (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE) )
    {
        GWECU_AuxHtg_FlPmpReq_ESCU_inl();
    }
    else
    {
       /* Report the signal quality is already done in Ini*/
       /* ComCIL_InitSignalQuality(DSQ_AuxHtgFlPmpReq); */
    }

    /* check if GW1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE  )
    {
        GWECU_AuxHtg_WtPmpReq_GW1_inl();
    }
    else
    {
       /* Report the signal quality is already done in Ini*/
    }

#elif ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)

    /* check if STH01 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_STH01_BP) != FALSE  )
    {
        GWECU_AuxHtg_AuxHtgSt_STH01_inl();
        GWECU_AuxHtg_FlPmpReq_inl(FId_ComSTH01DefTmp, FId_ComSTH01Def);
    }
    else
    {
       /* Report the signal quality is already done in Ini*/
       /* ComCIL_InitSignalQuality(DSQ_AuxHtgSt); */
       /* ComCIL_InitSignalQuality(DSQ_AuxHtgFlPmpReq); */
    }

#endif
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * GWECU_AuxHtg_AuxHtgSt_GW1_inl
 * This function is used to update the ASW messages with COM messages of GW1 frame based on the
 * signal quality DSQ_st.DSQ_AuxHtgSt and Com_swtAuxHtg_C.
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_AuxHtg_AuxHtgSt_GW1_inl(void)
{
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    if ((SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_PRS_BP) != FALSE))
    {
        uint8 stSigQual;

        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW1_BP,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FId_ComGW1DefTmp)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComSTH1DefTmp)!= FALSE)),
                                              ((DSM_GetDscPermission(FId_ComGW1Def)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComSTH1Def)!= FALSE)),
                                              &DSQ_AuxHtgSt,
                                              FALSE,
                                              NULL);

        /* Set messages for ASW depending on signal quality */
        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case COMCIL_QUAL_OK:
            {
                AuxHtg_bActv = SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_CLNTWTWRM_BP);
                AuxHtg_bEngPreWrm = FALSE;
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
                /* use default values */
                AuxHtg_bActv = FALSE;
                AuxHtg_bEngPreWrm = FALSE;
                break;
            }
        }
    }
    else
    {
        /* Report the signal quality is already done in Ini*/
        /* DSM_RepSignalQuality(DSQ_AuxHtgSt, COMCIL_QUAL_INIT); */
    }

#endif
}

/**
 ***************************************************************************************************
 * GWECU_AuxHtg_AuxHtgSt_AC1_inl
 * This function is used to update the ASW messages with COM messages of Klima_1 frame based on the
 * signal quality DSQ_st.DSQ_AuxHtgSt and Com_swtAuxHtg_C.
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_AuxHtg_AuxHtgSt_AC1_inl(void)
{
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    if (BASSVRAPPL_HEATER_ENA == BasSvrAppl_swtLCodHeater)
    {
        uint8 stSigQual;

        /*set signal quality according to AC1 CAN error state */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_AC1_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComAC1DefTmp,
                                            &FId_ComAC1Def,
                                            &DSQ_AuxHtgSt,
                                            FALSE,
                                            NULL);

        /* Set messages for ASW depending on signal quality */
        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case COMCIL_QUAL_OK:
            {
                AuxHtg_bActv = SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_ACTV_BP);
                AuxHtg_bEngPreWrm = SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_ENGPREWRM_BP);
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
                /* use default values */
                AuxHtg_bActv = FALSE;
                AuxHtg_bEngPreWrm = FALSE;
                break;
            }
        }
    }
    else
    {
        /* Report the signal quality is already done in Ini*/
        /* DSM_RepSignalQuality(DSQ_AuxHtgSt, COMCIL_QUAL_INIT); */
    }

#endif
}

/**
 ***************************************************************************************************
 * GWECU_AuxHtg_AuxHtgSt_STH01_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_AuxHtgSt based on the error
 * conditions.
 *
 * \param
 * \arg
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_AuxHtg_AuxHtgSt_STH01_inl(void)
{
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    uint8 stSigQual;

    /* set signal quality according to STH1 CAN error state */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_STH01_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComSTH01DefTmp,
                                        &FId_ComSTH01Def,
                                        &DSQ_AuxHtgSt,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Auxiliary heating status for ASW */
            AuxHtg_bActv = (SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_ACTV_BP)||
                            SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_ACTACTV_BP));
            /* Engine pre-warming heating status for ASW */
            AuxHtg_bEngPreWrm = SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_ENGPREWRM_BP);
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
            /* used default values */
            AuxHtg_bActv = FALSE;
            AuxHtg_bEngPreWrm = FALSE;
            break;
        }
    }
#endif
}

/**
 ***************************************************************************************************
 * GWECU_AuxHtg_FlPmpReq_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_AuxHtgFlPmpReq based on the error
 * conditions.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_AuxHtg_FlPmpReq_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC) or error value of STH01 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_STH01_BP,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_AuxHtgFlPmpReq,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Fuel pump request status for ASW */
            AuxHtg_bFlPmpReq = SrvB_GetBit(Com_stFlPmpReq, COM_STAUXHTG_FLPMPREQ_BP);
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
            /* used default values */
            AuxHtg_bFlPmpReq   = FALSE;
            break;
        }


    }
}


/**
 ***************************************************************************************************
 * GWECU_AuxHtg_FlPmpReq_ESCU_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_AuxHtgFlPmpReq based on the error
 * conditions.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_AuxHtg_FlPmpReq_ESCU_inl(void)
{

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    uint8 stSigQual;
    bool bFlPmpReq;

    if (COM_CANVER_SEL(COM_STCANVER_PQ35_PQ46) != FALSE)
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_ESCU_BP,
                                              BusDiag_bTDiagStrt,
                                              ((DSM_GetDscPermission(FId_ComESCUDefTmp)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComBSG2DefTmp)!= FALSE)),
                                              ((DSM_GetDscPermission(FId_ComESCUDef)!= FALSE) &&
                                              (DSM_GetDscPermission(FId_ComBSG2Def)!= FALSE)),
                                              &DSQ_AuxHtgFlPmpReq,
                                              FALSE,
                                              NULL);

        bFlPmpReq = (bool)((Com_stCANWkupReas == 2) && (Com_stCANWkupVld != FALSE));
    }
    else if (COM_CANVER_SEL(COM_STCANVER_Q7) != FALSE)
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW1_BP,
                                              BusDiag_bTDiagStrt,
                                              DSM_GetDscPermission(FId_ComGW1DefTmp)!= FALSE,
                                              DSM_GetDscPermission(FId_ComGW1Def)!= FALSE,
                                              &DSQ_AuxHtgFlPmpReq,
                                              FALSE,
                                              NULL);

        bFlPmpReq = (bool)(Com_stFlPmpReq != 0);
    }
    else
    {
        stSigQual = COMCIL_QUAL_INIT;
        bFlPmpReq = FALSE;
    }

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Fuel pump request status for ASW */
            AuxHtg_bFlPmpReq = bFlPmpReq;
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
            /* used default values */
            AuxHtg_bFlPmpReq = FALSE;
            break;
        }
    }
#endif
}

/**
 ***************************************************************************************************
 * GWECU_AuxHtg_WtPmpReq_GW1_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_AuxHtgFlPmpReq based on the error
 * conditions.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_AuxHtg_WtPmpReq_GW1_inl(void)
{

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW1_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW1DefTmp)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComSTH1DefTmp)!= FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW1Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComSTH1Def)!= FALSE)),
                                          &DSQ_AuxHtgWtPmpReq,
                                          FALSE,
                                          NULL);


    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Fuel pump request status for ASW */
            AuxHtg_bWtPmpReq = SrvB_GetBit(Com_stWtPmpReqAuxHtg, COM_STWTPMPREQAUXHTG_BP);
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
            /* used default values */
            AuxHtg_bWtPmpReq = FALSE;
            break;
        }
    }
#endif
}
