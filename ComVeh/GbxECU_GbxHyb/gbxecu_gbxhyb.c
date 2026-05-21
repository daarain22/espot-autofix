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
/* private module interface */
#include "gbxecu_gbxhyb_inf.h"
#include "gbxecu_gbxhyb_priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_GbxHyb_Proc_ini
 * Function description : Init process.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Gbx_bACCmprShOff     Request AC compressor shut off
 *                        Gbx_stFanClgDem      Status cooling fan demand from gearbox
 *                        Gbx_bGearShftActv    Status gear shift activ
 *                        Gbx_bConvPrtDem      Status gearbox converter protection
 *                        Gbx_bGearShft        Status gear shift
 *                        Gbx_bGearTrgtRea     Status gear reached
 *                        Gbx_stConvClth       Gearbox converter clutch status
 *                        Gbx_numGear          Gear information from Gearbox ECU
 *                        Gbx_numGearTrgt      Target gear information from Gearbox ECU
 *                        Gbx_stGearLvr        Gear lever position information from gearbox ECU
 *                        Gbx_rTrq             Transmission function information from gearbox ECU
 *                        VehPos_rIncIX        Road resistance index information from gearbox ECU
 *                        Gbx_trqConvLos       Gearbox convertor torque loss absolute
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GbxECU_GbxHyb_Proc_Ini(void)
{
    /* Gbx_bEClClsd      = FALSE; */
    /* Gbx_bRlsEngStop   = FALSE; */
    Gbx_bSpdGovRls       = 1;          /*Activation of Speed regulation of combustion engine(VM) or Electric Motor (EM)*/
    initValueRAM(EPM_N_ZERO, &Gbx_nEngPrdc);
    initValueRAM(TRQ_ZERO, &Gbx_trqElmIntv);
    initValueRAM(0, &Gbx_stTSCHybErr);

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_GbxHyb1);
    ComCIL_InitSignalQuality(DSQ_GbxNEngPrdc);
    ComCIL_InitSignalQuality(DSQ_GbxTrqElmIntv);
    ComCIL_InitSignalQuality(DSQ_GbxSlipStrtSpdIntv);
    
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : GbxECU_GbxHyb_Proc
 * Function description : Process for TSCH1\GBXHYB01.
 *
 * Input messages       : Name                    Description
 *                        none                    -
 *
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        void                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void GbxECU_GbxHyb_Proc(void)
{

#if (HEVTYP_SY > 0)
    /*===========================================================================================*/
    /* --- Functions for TSCH1 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSCH1_BP) != FALSE )
    {
        /* KO status, Release Motor stop status and Gearbox Error status */
        GbxECU_GbxHyb_GbxHyb1_inl(FId_ComTSCH1DefTmp, FId_ComTSCH1Def, COM_RXFRM_TSCH1_BP);

        /* Predicted Speed information after closing of K0 */
        GbxECU_GbxHyb_GbxNEngPrdc_inl();

        /* Transmission intervention information on the electric machine */
        GbxECU_GbxHyb_GbxTrqElmIntv_inl();
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for GBXHYB01 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBXHYB01_BP) != FALSE )
    {
        /* KO status, Release Motor stop status and Gearbox Error status */
        GbxECU_GbxHyb_GbxHyb1_inl(FId_ComGBXHYB01DefTmp, FId_ComGBXHYB01Def, COM_RXFRM_GBXHYB01_BP);

    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for TSC2 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/

    /* check if TSC2 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC2_BP) != FALSE )
    {
        /* Update hybrid specific signals of TSC2 frame */
        GbxECU_GbxHyb_SlipStrtSpdIntv(FId_ComTSC2DefTmp, FId_ComTSC2Def, COM_RXFRM_TSC2_BP);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for GBX02 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if GBX02 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX02_BP) != FALSE )
    {
        /* Update hybrid specific signals of GBX02 frame */
        GbxECU_GbxHyb_SlipStrtSpdIntv(FId_ComGBX02DefTmp, FId_ComGBX02Def, COM_RXFRM_GBX02_BP);

    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

#endif
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * GbxECU_GbxHyb_GbxHyb1_inl
 *
 * This inline function updates the ASW messages from the signals of TSCH1 frame.
 * ASW interface messages Gbx_bEClClsd, Gbx_bRlsEngStop and Gbx_stTSCHybErr are updated based on
 * the signal quality DSQ_st.DSQ_GbxHyb1.
 * The signal quality DSQ_st.DSQ_GbxHyb1 is set based on following conditions:
 * DSM_QUAL_DEFAULT ==>
 * 1) If TSCH1 frame is not active, Com_stFrmRxEna[1].7 = 0 OR
 * 2) If any permanent error for the frame TSCH1 (DINH_stFId.FId_ComTSCH1Def.5 = 0), then the
 *    messages Gbx_bEClClsd, Gbx_bRlsEngStop and Gbx_stTSCHybErr are set to 0.
 * DSM_QUAL_PREMFROZEN ==>
 * If any temporary error for the frame TSCH1 (DINH_stFId.FId_ComTSCH1DefTmp.5 = 0), then the
 * messages Gbx_bEClClsd, Gbx_bRlsEngStop and Gbx_stTSCHybErr are freezed.
 * DSM_SIGNAL_OK ==>
 * If none of the above conditions are true, then the ASW interface messages Gbx_bEClClsd,
 * Gbx_bRlsEngStop and Gbx_stTSCHybErr are updated with Com_stEClClsd.0, Com_stRlsEngStop.0 and
 * Com_stTSCHybErr respectively.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual  SrvB_GetBit
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)

static inline void GbxECU_GbxHyb_GbxHyb1_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is any error (TO, DLC, CNT) or error value from TSCH1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxHyb1,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Update the KO status for ASW */
            Gbx_bEClClsd = SrvB_GetBit(Com_stEClClsd, COM_STECLCLSD_K0_BP);

            /* Release Engine stop status for ASW */
            Gbx_bRlsEngStop = SrvB_GetBit(Com_stRlsEngStop, COM_STRLSENGSTOP_BP);

            /* Gearbox Error status for ASW */
            Gbx_stTSCHybErr = Com_stTSCHybErr;

            /* permission to close K0 fast */
            Gbx_bEClClsdFst = Com_stEClClsdFst;

            /* restart is active */
            Gbx_bRstrtActv = Com_stRstrtActv;

            /* keep combustion engine active */
            Gbx_bEngHldActv = Com_stEngHldActv;

            /* sport factor */
            Gbx_facSprt = Com_facSprt;

            /* Start control information for ASW */
            Gbx_bStrtCtl = Com_stGbxStrtCtl;

            /* Start Demand information for ASW */
            Gbx_bStrtDem = Com_stGbxStrtDem;

            /*Activation of Speed regulation of combustion engine(VM) or Electric Motor (EM) */
            Gbx_bSpdGovRls = Com_stGbxSpdGovRls;

            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing - Freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Set default value */
            Gbx_bEClClsd = FALSE;
            Gbx_bRlsEngStop = FALSE;
            Gbx_stTSCHybErr = 0;
            Gbx_bStrtCtl = 0;
            Gbx_bStrtDem = 0;
            Gbx_bSpdGovRls = 1;
            break;
        }
    }
}
#endif


/**
 ***************************************************************************************************
 * GbxECU_GbxHyb_GbxNEngPrdc_inl
 *
 * This inline function updates the ASW messages from the signals of TSCH1 frame.
 * ASW interface message Gbx_nEngPrdc (Predicted engine speed after closing K0) is updated based on
 * the signal quality DSQ_st.DSQ_GbxNEngPrdc.
 * The signal quality DSQ_st.DSQ_GbxNEngPrdc is set based on following conditions:
 * DSM_QUAL_DEFAULT ==>
 * 1) If TSCH1 frame is not active, Com_stFrmRxEna[1].7 = 0 OR
 * 2) If the error value is recieved over CAN (Com_nEngPrdc = MAXSINT16) OR
 * 3) If any permanent error for the frame TSCH1 (DINH_stFId.FId_ComTSCH1Def.5 = 0), then the
 *    message Gbx_nEngPrdc is set to 0 rpm.
 * DSM_QUAL_PREMFROZEN ==>
 * If any temporary error for the frame TSCH1 (DINH_stFId.FId_ComTSCH1DefTmp.5 = 0), then the
 * message Gbx_nEngPrdc is freezed.
 * DSM_SIGNAL_OK ==>
 * If none of the above conditions are true, then the ASW interface message Gbx_nEngPrdc is updated
 * with Com_nEngPrdc.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)

static inline void GbxECU_GbxHyb_GbxNEngPrdc_inl(void)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is any error (TO, DLC, CNT) or error value from TSCH1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_TSCH1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComTSCH1DefTmp,
                                        &FId_ComTSCH1Def,
                                        &DSQ_GbxNEngPrdc,
                                        (bool)(Com_nEngPrdc == FRM_ERRVAL_S16),
                                        NULL);

    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Predicted Engine speed after closing K0 for ASW */
            Gbx_nEngPrdc = Com_nEngPrdc;

            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing - Freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Set default value */
            Gbx_nEngPrdc = EPM_N_ZERO;
            break;
        }
    }
}
#endif

/**
 ***************************************************************************************************
 * GbxECU_GbxHyb_GbxTrqElmIntv_inl
 *
 * This inline function updates the ASW messages from the signals of TSCH1 frame.
 * ASW interface message Gbx_trqElmIntv (Transmission intervention on the electric machine) is
 * updated based on the signal quality DSQ_st.DSQ_GbxTrqElmIntv.
 * The signal quality DSQ_st.DSQ_GbxTrqElmIntv is set based on following conditions:
 * DSM_QUAL_DEFAULT ==>
 * 1) If TSCH1 frame is not active, Com_stFrmRxEna[1].7 = 0 OR
 * 2) If the error value is recieved over CAN (Com_trqElmIntv = MAXSINT16) OR
 * 3) If any permanent error for the frame TSCH1 (DINH_stFId.FId_ComTSCH1Def.5 = 0), then the
 *    message Gbx_trqElmIntv is set to 0 Nm.
 * DSM_QUAL_PREMFROZEN ==>
 * If any temporary error for the frame TSCH1 (DINH_stFId.FId_ComTSCH1DefTmp.5 = 0), then the
 * message Gbx_trqElmIntv is freezed.
 * DSM_SIGNAL_OK ==>
 * If none of the above conditions are true, then the ASW interface message Gbx_trqElmIntv is
 * updated with Com_trqElmIntv.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)

static inline void GbxECU_GbxHyb_GbxTrqElmIntv_inl(void)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is any error (TO, DLC, CNT) or error value from TSCH1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_TSCH1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComTSCH1DefTmp,
                                        &FId_ComTSCH1Def,
                                        &DSQ_GbxTrqElmIntv,
                                        (bool)(Com_trqElmIntv == FRM_ERRVAL_S16),
                                        NULL);

    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Transmission intervention on the electric machine info for ASW */
            /* and change sign according to received sign */
            if (Com_dSignElMIntv == 0)
            {
                Gbx_trqElmIntv = -Com_trqElmIntv;
            }
            else
            {
                Gbx_trqElmIntv = Com_trqElmIntv;
            }

            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing - Freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Set default value */
            Gbx_trqElmIntv = TRQ_ZERO;
            break;
        }
    }
}
#endif


/**
 ***************************************************************************************************
 * GbxECU_GbxHyb_SlipStrtSpdIntv
 *
 * This inline function updates the ASW hybrid specific messages from the signals of TSC2/GBX02 frame.
 * ASW interface messages Gbx_bSlipStrtSpdIntv are updated based on
 * the signal quality DSQ_st.DSQ_GbxSlipStrtSpdIntv.
 * The signal quality DSQ_st.DSQ_GbxSlipStrtSpdIntv is set based on following conditions:
 * DSM_QUAL_DEFAULT ==>
 * 1) If TSC2//GBX02 frame is not active, (Com_stFrmRxEna[1].1/Com_stFrmRxEna[7].1) = 0 OR
 * 2) If any permanent error for the frame TSC2/GBX02 (DINH_stFId.FId_ComTSC2Def.5/
 *    DINH_stFId.FId_ComGBX02Def.5 = 0), then the messages Gbx_bSlipStrtSpdIntv are set to 0.
 * DSM_QUAL_PREMFROZEN ==>
 * If any temporary error for the frame TSC2/GBX02 (DINH_stFId.FId_ComTSC2DefTmp.5/
 * DINH_stFId.FId_ComGBX02DefTmp.5 = 0), then the messages Gbx_bSlipStrtSpdIntv are freezed.
 * DSM_SIGNAL_OK ==>
 * If none of the above conditions are true, then the ASW interface messages Gbx_bSlipStrtSpdIntv,
 *  are updated with Com_stSlipStrtSpdIntv  *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual  SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

#if (HEVTYP_SY > 0)
static void GbxECU_GbxHyb_SlipStrtSpdIntv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is any error (TO, DLC, CNT) or error value from TSC2/GBX02 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxSlipStrtSpdIntv,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Update the KO status for ASW */
            Gbx_bSlipStrtSpdIntv = ((Com_stSlipStrtSpdIntv == 1) ? TRUE : FALSE);


            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing - Freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Set default value */
            Gbx_bSlipStrtSpdIntv = FALSE;
            break;
        }
    }
}
#endif

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


