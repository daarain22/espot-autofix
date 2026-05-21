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
#include "gbxecu_gbx_inf.h"
#include "gbxecu_gbx_priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__comcil__10ms__RAM__x8__START
static uint8 stSigQual_GbxCod;     /* Status of signal quality DSQ_st.DSQ_GbxEngCod */
static uint8 frmseen_u8 ;         /* 0 = no message received */
__PRAGMA_USE__comcil__10ms__RAM__x8__END

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_Proc_ini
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
 *                        Gbx_bFadeOutPhd      Status of Comfort circuits
 *                        Gbx_stConvClth       Gearbox converter clutch status
 *                        Gbx_numGear          Gear information from Gearbox ECU
 *                        Gbx_numGearTrgt      Target gear information from Gearbox ECU
 *                        Gbx_stGearLvr        Gear lever position information from gearbox ECU
 *                        Gbx_rTrq             Transmission function information from gearbox ECU
 *                        VehPos_rIncIX        Road resistance index information from gearbox ECU
 *                        Gbx_trqConvLos       Gearbox convertor torque loss absolute
 *                        Gbx_bRevGear         Reverse gear status information
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GbxECU_Gbx_Proc_Ini(void)
{
    /* Initialise the static variables */
    initValueRAM(COMCIL_QUAL_OK, &stSigQual_GbxCod);

    /* Initialize the messages */
    /* Gbx_bACCmprShOff = FALSE;  */                /* Request AC compressor shut off */
    initValueRAM(0, &Gbx_stFanClgDem);              /* Cooling demand from Gearbox ECU */
    Gbx_bGearShftActv = 0;                          /* Status gear shift active */
    Gbx_bConvPrtDem   = 0;                          /* Status gearbox converter protection */
    Gbx_bGearShft     = 0;                          /* Status gear shift */
    Gbx_bGearTrgtRea  = 0;                          /* Status gear reached */
    Gbx_bFadeOutPhd = 0;                            /* Status of Comfort circuits */
    Gbx_bRevGear = 0;                               /* Status of Reverse gear */
    initValueRAM(0, &Gbx_stConvClth);               /* Status converter cluth */
    initValueRAM(GEAR0, &Gbx_numGear);              /* Gear information */
    initValueRAM(GEAR0, &Gbx_numGearTrgt);
    initValueRAM(0, &Gbx_stGearLvr);
    initValueRAM(TRANS_R_ONE, &Gbx_rTrq);           /* Transmission ratio */
    initValueRAM(0, &VehPos_rIncIX);                /* Drive resistantce */
    initValueRAM(TRQ_MAX, &Gbx_trqConvLos);         /* Gbx torque is set to maximum torque value */
    initValueRAM(EPM_N_ZERO, &Gbx_nIdlDes);         /* Gearbox low idle speed */
    initValueRAM(EPM_N_MAX, &Gbx_nTrbn);            /* Turbine speed */
    initValueRAM(TEMP_CELS_ZERO, &Gbx_tOilConv);    /* Gearbox oil temperature */
    initValueRAM(TRQ_ZERO, &Gbx_trqPreCtl);         /* Gearbox precontrol torque */
    /* Gbx_bOvrRstrtActv  = FALSE; */               /* Gearbox Overrun restart active status */
    initValueRAM(ACC_ZERO, &Gbx_aMax);              /* Maximum possible Gearbox acceleration */
    Gbx_bTrqFrcAdap   = 1;                          /* Status of Friction torque adaption */
    /* Gbx_bLnchCtlActv  = FALSE; */                /* Launch Control Active status */
    #if (STSP_SY > 0)
    initValueRAM(0, &Gbx_stStrtStop); /* Status of Gearbox Start Stop Information */
    #endif
    initValueRAM(1, &Gbx_stHtgReq);   /* Status of Gearbox heating requirement Information */
    initValueRAM(0, &Gbx_bSailActv);  /* Status sail active */

    /* Initialise the Signal qualities to COMCIL_QUAL_INIT (1) value */
    ComCIL_InitSignalQuality(DSQ_GbxAcs);
    ComCIL_InitSignalQuality(DSQ_GbxTOil);
    ComCIL_InitSignalQuality(DSQ_VehPosIncIX);
    ComCIL_InitSignalQuality(DSQ_GbxOvrRstrtActv);
    ComCIL_InitSignalQuality(DSQ_GbxTrqFrcAdap);
    ComCIL_InitSignalQuality(DSQ_GbxAMax);
    ComCIL_InitSignalQuality(DSQ_GbxLnchCtl);
    ComCIL_InitSignalQuality(DSQ_GbxShftActv);
    ComCIL_InitSignalQuality(DSQ_GbxConvClth);
    ComCIL_InitSignalQuality(DSQ_GbxEngCod);
    ComCIL_InitSignalQuality(DSQ_GbxShft);
    ComCIL_InitSignalQuality(DSQ_GbxConvPrt);
    ComCIL_InitSignalQuality(DSQ_GbxHtgReq);
    ComCIL_InitSignalQuality(DSQ_GbxFadeOutPhd);
    ComCIL_InitSignalQuality(DSQ_GbxConvLos);
    ComCIL_InitSignalQuality(DSQ_GbxTrqRat);
    ComCIL_InitSignalQuality(DSQ_GbxPreCtl);
    ComCIL_InitSignalQuality(DSQ_GbxNTrbn);
    ComCIL_InitSignalQuality(DSQ_GbxNIdlDes);
    ComCIL_InitSignalQuality(DSQ_GbxRevGear);
    ComCIL_InitSignalQuality(DSQ_GbxGear);
    ComCIL_InitSignalQuality(DSQ_GbxGearLvr);

    #if (STSP_SY > 0)
    ComCIL_InitSignalQuality(DSQ_GbxStrtStop);
    #endif

    ComCIL_InitSignalQuality(DSQ_GbxSailActv);
    ComCIL_InitSignalQuality(DSQ_GbxAuthLosImb);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_Proc
 * Function description : Process for TSC1.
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

void GbxECU_Gbx_Proc(void)
{
    bool bErrPat;
    /*===========================================================================================*/
    /* --- Functions for TSC1 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/

    /* check if TSC1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC1_BP) != FALSE )
    {
        /* gear shifting information */
        GbxECU_Gbx_GbxShftActv( FId_ComTSC1DefTmp
                                , FId_ComTSC1Def
                                , SrvB_GetBit(Com_stTSC1, COM_STTSC1_GEARSHFTACTV_BP)
                                , COM_RXFRM_TSC1_BP);

        /* converter clutch status */
        GbxECU_Gbx_ConvClth(FId_ComTSC1DefTmp, FId_ComTSC1Def, COM_RXFRM_TSC1_BP);
        /* Converter Clutch status for DE */
        /* Shall be removed after interface change in DE */
        GbxECU_Gbx_stClth_inl();

        /* Report the signal quality of gearbox coding information */
        GbxECU_Gbx_GbxEngCod_inl();

        /* gear shifting information */
        GbxECU_Gbx_GbxShft_inl(FId_ComTSC1DefTmp, FId_ComTSC1Def, COM_RXFRM_TSC1_BP);

        /* gearbox converter protection status */
        GbxECU_Gbx_GbxConvPrt_inl();

        /* Gear information */
        bErrPat = (bool)((Com_stGear > COM_STGEAR_MAX_V4) && (Com_stGear != COM_STGEAR_UNDEF_V4V6));

        GbxECU_Gbx_Gear(FId_ComTSC1DefTmp, FId_ComTSC1Def2, bErrPat);

        /* Gear lever position information */
        GbxECU_Gbx_GearLvr(FId_ComTSC1DefTmp, FId_ComTSC1Def, COM_RXFRM_TSC1_BP);

        /* transmission function information */
        GbxECU_Gbx_TrqRat(FId_ComTSC1DefTmp, FId_ComTSC1Def, COM_RXFRM_TSC1_BP);

        /* Gearbox accesories information */
        GbxECU_Gbx_GbxAcs(FId_ComTSC1DefTmp, FId_ComTSC1Def);

        /* Driving resistance index information */
        GbxECU_Gbx_DrvRstn(FId_ComTSC1DefTmp, FId_ComTSC1Def, COM_RXFRM_TSC1_BP);

        /* Update the Gearbox Precontrol torque for ASW */
        GbxECU_Gbx_PreCtl(FId_ComTSC1DefTmp, FId_ComTSC1Def, Com_rtrqPreCtl, TRUE, COM_RXFRM_TSC1_BP);

        /* Update the Launch Control Active status for ASW */
        GbxECU_Gbx_LnchCtlActv_inl();

        #if (STSP_SY > 0)
        if (SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_Q7) == FALSE)
        {
            /* Update the status of Gearbox Start Stop Information */
            GbxECU_Gbx_StrtStop_inl(FId_ComTSC1DefTmp, FId_ComTSC1Def, COM_RXFRM_TSC1_BP);
        }
        #endif

    }
    else
    {
       /* do nothing*/
    }

    /*===========================================================================================*/
    /* --- Functions for TSC2 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/

    /* check if TSC2 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC2_BP) != FALSE )
    {
        /* Update Idle engine speed with the signal from TSC2 frame */
        GbxECU_Gbx_IdlDes(FId_ComTSC2DefTmp, FId_ComTSC2Def, COM_RXFRM_TSC2_BP);

        /* Update Overrun restart status with the signal from TSC2 frame */
        GbxECU_Gbx_OvrRstrtActv(FId_ComTSC2DefTmp, FId_ComTSC2Def, COM_RXFRM_TSC2_BP);

        /* Status of Friction torque adaption for ASW */
        GbxECU_Gbx_GbxTrqFrcAdap(FId_ComTSC2DefTmp, FId_ComTSC2Def, COM_RXFRM_TSC2_BP);

        /* Update dynamic speedometer damping information */
        GbxECU_Gbx_NDynReq(FId_ComTSC2DefTmp, FId_ComTSC2Def);

        GbxECU_Gbx_Sail_inl();
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for TSC6 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/

    /* check if TSC6 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC6_BP) != FALSE )
    {
        /* Gearbox Turbine rotations */
        GbxECU_Gbx_NTrbn_inl(FId_ComTSC6DefTmp, FId_ComTSC6Def, COM_RXFRM_TSC6_BP);

        /* gear shifting information */
        GbxECU_Gbx_GbxShft_inl(FId_ComTSC6DefTmp, FId_ComTSC6Def, COM_RXFRM_TSC6_BP);

        /* Gearbox Oil Temperature */
        GbxECU_Gbx_tOil(FId_ComTSC6DefTmp, FId_ComTSC6Def, COM_RXFRM_TSC6_BP);

        /* Gearbox Max acceleration */
        GbxECU_Gbx_GbxAMax_inl(FId_ComTSC6DefTmp, FId_ComTSC6Def, COM_RXFRM_TSC6_BP);

        /* Convertor loss information */
        GbxECU_Gbx_ConvLos(FId_ComTSC6DefTmp, FId_ComTSC6Def, Com_rtrqConvLos, COM_RXFRM_TSC6_BP);

        /* Gearbox heating requirement for ASW */
        GbxECU_Gbx_GbxHtgReq_inl(FId_ComTSC6DefTmp, FId_ComTSC6Def, COM_RXFRM_TSC6_BP);

        #if (STSP_SY > 0)
        if (SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_Q7) != FALSE)
        {
            /* Update the status of Gearbox Start Stop Information */
            GbxECU_Gbx_StrtStop_inl(FId_ComTSC6DefTmp, FId_ComTSC6Def, COM_RXFRM_TSC6_BP);
        }
        #endif
    }
    else
    {
       /*do nothing*/
    }
    /*===========================================================================================*/
    /* --- Functions for GBX01 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    /* check if GBX01 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX01_BP) != FALSE )
    {
        /* gear shifting information */
        GbxECU_Gbx_GbxShftActv( FId_ComGBX01DefTmp
                                , FId_ComGBX01Def
                                , SrvB_GetBit(Com_stGbx, COM_STGBX01_GEARSHFTACTV_BP)
                                , COM_RXFRM_GBX01_BP);

        /* converter clutch status */
        GbxECU_Gbx_ConvClth(FId_ComGBX01DefTmp, FId_ComGBX01Def, COM_RXFRM_GBX01_BP);
        /* Converter Clutch status for DE */
        /* Shall be removed after interface change in DE */
        GbxECU_Gbx_stClth_inl();
        /* Permission status info for Comfort circuits */
        GbxECU_Gbx_GbxFadeOutPhd_inl();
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
        /* Update the Launch Control Active status for ASW */
        GbxECU_Gbx_PreCtl(FId_ComGBX02DefTmp, FId_ComGBX02Def, Com_trqPreCtl, FALSE, COM_RXFRM_GBX02_BP);

        /* Update Idle engine speed with the signal from GBX02 frame */
        GbxECU_Gbx_IdlDes(FId_ComGBX02DefTmp, FId_ComGBX02Def, COM_RXFRM_GBX02_BP);

        /* Update Overrun restart status with the signal from GBX02 frame */
        GbxECU_Gbx_OvrRstrtActv(FId_ComGBX02DefTmp, FId_ComGBX02Def, COM_RXFRM_GBX02_BP);

        /* Update dynamic speedometer damping information */
        GbxECU_Gbx_NDynReq(FId_ComGBX02DefTmp, FId_ComGBX02Def);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for GBX03 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    /* check if GBX03 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX03_BP) != FALSE )
    {
        /* Error pattern evaluation, required for updating Gear information */
        bErrPat = (bool)((Com_stGear > COM_STGEAR_R_V6) &&
                         (Com_stGear != COM_STGEAR_8_V6) &&
                         (Com_stGear != COM_STGEAR_9_V6) &&
                         (Com_stGear != COM_STGEAR_UNDEF_V4V6));
        /* Gear position information */
        GbxECU_Gbx_Gear(FId_ComGBX03DefTmp, FId_ComGBX03Def2, bErrPat);

        /* Gear lever position information */
        GbxECU_Gbx_GearLvr(FId_ComGBX03DefTmp, FId_ComGBX03Def, COM_RXFRM_GBX03_BP);

        /* transmission function information */
        GbxECU_Gbx_TrqRat(FId_ComGBX03DefTmp, FId_ComGBX03Def, COM_RXFRM_GBX03_BP);

        /* Update the turbine speed information */
        GbxECU_Gbx_NTrbn_inl(FId_ComGBX03DefTmp, FId_ComGBX03Def, COM_RXFRM_GBX03_BP);

        #if (STSP_SY > 0)
        /* Update the status of Gearbox Start Stop Information */
        GbxECU_Gbx_StrtStop_inl(FId_ComGBX03DefTmp, FId_ComGBX03Def, COM_RXFRM_GBX03_BP);
        #endif

    }
    else
    {
        /* do nothing*/
    }

    /* if both TSC1 and GBX03 frames are disabled then the tested flag
    of the DFC's mentioned below should be set*/

    if (( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC1_BP) == FALSE )&&
        ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX03_BP) == FALSE ))
    {
        /*Set the tested flag for DFC_GbxGearLvr */
        ComCIL_SetTstFlag(&DFC_GbxGearLvr);
        /*Set the tested flag forDFC_GbxTrqRatSig */
        ComCIL_SetTstFlag(&DFC_GbxTrqRatSig);
    }
    else
    {
        /* do nothing*/
    }

    /* if both TSC6 and GBX03 frames are disabled the tested flag of the DFC
    should be set*/

    if (( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC6_BP) == FALSE )&&
        ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX03_BP) == FALSE ))
    {
        /*Set the tested flag for DFC_GbxNTrbn*/
        ComCIL_SetTstFlag(&DFC_GbxNTrbn);
    }
    else
    {
        /* do nothing*/
    }
    /*===========================================================================================*/
    /* --- Functions for GBX04 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX04_BP) != FALSE )
    {

        /* Gearbox Oil Temperature */
        GbxECU_Gbx_tOil(FId_ComGBX04DefTmp, FId_ComGBX04Def, COM_RXFRM_GBX04_BP);

        /* Driving resistance index information */
        GbxECU_Gbx_DrvRstn(FId_ComGBX04DefTmp, FId_ComGBX04Def, COM_RXFRM_GBX04_BP);

        /* Convertor loss information */
        GbxECU_Gbx_ConvLos(FId_ComGBX04DefTmp, FId_ComGBX04Def, Com_trqConvLos, COM_RXFRM_GBX04_BP);

        /* Status of Friction torque adaption for ASW */
        GbxECU_Gbx_GbxTrqFrcAdap(FId_ComGBX04DefTmp, FId_ComGBX04Def, COM_RXFRM_GBX04_BP);

        /* Maximum possible Gearbox acceleration for ASW */
        GbxECU_Gbx_GbxAMax_inl(FId_ComGBX04DefTmp, FId_ComGBX04Def, COM_RXFRM_GBX04_BP);

        /* Gearbox heating requirement for ASW */
        GbxECU_Gbx_GbxHtgReq_inl(FId_ComGBX04DefTmp, FId_ComGBX04Def, COM_RXFRM_GBX04_BP);

        /* Info on terminal key authentification loss for ASW */
        GbxECU_Gbx_AuthLosImb_inl(FId_ComGBX04DefTmp, FId_ComGBX04Def, COM_RXFRM_GBX04_BP);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }



    /* Calculation of reverse gear information */
    GbxECU_Gbx_RevGear_inl();

    /* Check plausibility of the PT configuration */
    GbxECU_Gbx_PTTraTypePlaus();
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * GbxECU_Gbx_GbxAcs
 *
 * This inline function is used to update the Cooling demand (Gbx_stFanClgDem) with COM message
 * Com_stClgGbx and the AC compressor shutoff status (Gbx_bACCmprShOff) with Com_stTSC1.2 from
 * TSC1 frame if TSC1 frame is active. And if the frame GBX04 is selected, then the gearbox oil
 * temperature (Gbx_tOilConv) is updated with the message Com_tGbx if there is no frame error based on
 * the signal quality DSQ_st.DSQ_GbxAcs.
 *
 * \param   FIdDefTmp
 * \param   FIdDef
 * \param   TSC1Act
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual  SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_GbxAcs(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is any preliminary CAN frame error for TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_TSC1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxAcs,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* AC compressor shutoff status from gearbox ECU - TSC1 frame */
            Gbx_bACCmprShOff = SrvB_GetBit(Com_stTSC1, COM_STTSC1_ACCMPRSHOFF_BP);

            /* Cooling demand from gearbox ECU - TSC1 frame */
            Gbx_stFanClgDem = Com_stClgGbx;
            break;
        }

        /* Signal quality is init or preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Do nothing - freeze values */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * GbxECU_Gbx_tOil
 *
 * This inline function is used to update the Gearbox Oil Temperature (Gbx_tOilConv) with COM message.
 * If TSC6 frame is active, and the Oil-temperature is valid (Com_stTGbx = 0) then the gearbox oil
 * temperature (Gbx_tOilConv) is updated with the message Com_tGbx if there is no frame error based on
 * the signal quality DSQ_st.DSQ_GbxtOil.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC6 frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC6 frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_tOil(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;
    uint8 stTGbx;

    if (Gbx_swtTOilDiagEna_C == 1)
    {
        /* Enable QBit Evaluation */
        stTGbx = Com_stTGbx;
    }
    else
    {
        /* Ignore QBit for Gbx-Oil-Temperature */
        stTGbx = 0;
    }

    /* Examine if there is any preliminary CAN frame error */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxTOil,
                                        ((stTGbx == 1) || (Com_tGbx == FRM_ERRVAL_S16)),
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {

            /* Update Gearbox oil temperature */
            Gbx_tOilConv = Com_tGbx;
            break;
        }
        /* Signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Do nothing - freeze values */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * GbxECU_Gbx_GbxEngCod_inl.
 * The error status of the Gearbox coding is used to set the signal quality DSQ_st.DSQ_GbxEngCod.
 * The following are the conditions for different states of the signal quality DSQ_st.DSQ_GbxEngCod:
 * 1. DSM_QUAL_DEFAULT: If the gearbox coding is erraneous (Com_stTSC1.3 = 1).
 * 2. DSM_SIGNAL_OK : If the gearbox coding is ok (Com_stTSC1.3 = 0) and no TSC1 frame errors.
 * 3. During the TSC1 frame error conditions, the signal quality should be freezed.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetDscPermission  SrvB_GetBit  DSM_RepSignalQuality
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_GbxEngCod_inl(void)
{
    /* Bit info of Com_stTSC1.3 */
    bool stGbxCod;

    /* Check if there is any permanent frame error in TSC1 frame */
    if ( DSM_GetDscPermission(FId_ComTSC1Def) != FALSE )
    {
        /* Check if there is any temporary frame error in TSC1 frame */
        if ( DSM_GetDscPermission(FId_ComTSC1DefTmp) != FALSE )
        {
            /* Get the Gearbox coding information from Com_stTSC1.3 */
            stGbxCod  =  SrvB_GetBit(Com_stTSC1, COM_STTSC1_STCODENGECUVLD_BP);

            /* Check if the Gearbox coding is ok */
            if ( stGbxCod == FALSE )
            {
                /* In case of no frm err and correct coding info, update the signal quality as ok */
                stSigQual_GbxCod  =  COMCIL_QUAL_OK;
            }
            else
            {
                /* If the coding is wrong then update the signal quality as defective */
                stSigQual_GbxCod  =  COMCIL_QUAL_DEFAULT;
            }
        }
        else
        {
            /* Freeze the DSQ status */
        }
    }
    else
    {
        /* Freeze the DSQ status */
    }

    /* Update the status of Gearbox coding signal quality */
    ComCIL_InitSignalQuality(DSQ_GbxEngCod);
}

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_GbxShftActv
 * Function description : -
 *
 * Input messages       : Name                 Description
 *                        Com_stTSC1           Status of TSC1
 *
 * Output messages      : Name                 Description
 *                        Gbx_bGearShftActv    Status gear shift activ
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_GbxShftActv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool ShftActv_b, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxShftActv,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status gear shift active */
            Gbx_bGearShftActv = ShftActv_b;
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
            /* Status gear shift active */
            Gbx_bGearShftActv = 0;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_GbxFadeOutPhd_inl
 * Function description : -
 *
 * Input messages       : Name                 Description
 *                        Com_stGbxFadeOutPhd  Status of Comfort feature circuits from CAN
 *
 * Output messages      : Name                 Description
 *                        Gbx_bFadeOutPhd      Permission status of Comfort feature circuits
 ***************************************************************************************************
 */
static inline void GbxECU_Gbx_GbxFadeOutPhd_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_GBX01_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComGBX01DefTmp,
                                        &FId_ComGBX01Def,
                                        &DSQ_GbxFadeOutPhd,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Permission status of Comfort feature circuits */
            Gbx_bFadeOutPhd =  SrvB_GetBit(Com_stGbxFadeOutPhd, COM_STGBX_FADEOUTPHD_BP);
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
            /* Permission available */
            Gbx_bFadeOutPhd = 0;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_GbxShft_inl
 * Function description : -
 *
 * Input messages       : Name                 Description
 *                        Com_stTSC1           Status of TSC1
 *
 * Output messages      : Name                 Description
 *                        Gbx_bGearShftActv    Status gear shift activ
 *                        Gbx_bGearShft        Status gear shift
 *                        Gbx_bGearTrgtRea     Status gear reached
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_GbxShft_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxShft,
                                        FALSE,
                                        NULL);
    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            if (Com_swtGearShft_C == 0)
            {
                /* Status gear shift */
                Gbx_bGearShft = ( (!SrvB_GetBit(Com_stTSC1, COM_STTSC1_LMPHM_BP))
                                   &&(SrvB_GetBit(Com_stGearInfo, COM_TSC_GEARINFO_ONE_BP))
                                   &&(SrvB_GetBit(Com_stGearInfo, COM_TSC_GEARINFO_TWO_BP))
                                 );

                /* Status gear reached */
                Gbx_bGearTrgtRea  = ((!SrvB_GetBit(Com_stTSC1, COM_STTSC1_LMPHM_BP))
                                       &&(SrvB_GetBit(Com_stGearInfo, COM_TSC_GEARINFO_TWO_BP))
                                       &&(SrvB_GetBit(Com_stGearInfo, COM_TSC_GEARINFO_ZERO_BP))
                                    );
            }
            else
            {
                /* Gear information applied for usage in TSC6 */
                /* Status gear shift */
                Gbx_bGearShft = SrvB_GetBit(Com_stGearInfoTSC6, COM_GEARINFOTSC6_SHFT_BP);

                /* Status gear reached */
                Gbx_bGearTrgtRea  = SrvB_GetBit(Com_stGearInfoTSC6, COM_GEARINFOTSC6_TRGTREA_BP);
            }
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
            /* Status gear shift */
            Gbx_bGearShft = 0;
            /* Status gear reached */
            Gbx_bGearTrgtRea = 0;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_GbxConvPrt_inl
 * Function description : Report status of gearbox converter protection.
 *
 * Input messages       : Name                 Description
 *                        Com_stTSC1           Status of TSC1
 *
 * Output messages      : Name                 Description
 *                        Gbx_bConvPrtDem      Status gearbox converter protection
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_GbxConvPrt_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_TSC1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComTSC1DefTmp,
                                        &FId_ComTSC1Def,
                                        &DSQ_GbxConvPrt,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status gearbox converter protection */
            Gbx_bConvPrtDem = SrvB_GetBit(Com_stTSC1, COM_STTSC1_CONFPRT_BP);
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
            /* Status gearbox converter protection */
            Gbx_bConvPrtDem  = 0;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_ConvClth
 * Function description : Report convertor clutch information.
 *
 * Input messages       : Name                    Description
 *                        Com_stClth              Converter clutch information from Gbx ECU
 *
 * Output messages      : Name                    Description
 *                        Gbx_stConvClth          Gearbox converter clutch status
 *
 * Return value         : Name                    Description
 *                        void                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_ConvClth(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxConvClth,
                                        Com_stConvClth == FRM_ERRVAL_U8,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Convertor clutch information */
            Gbx_stConvClth = Com_stConvClth;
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
            /* Set default value */
            Gbx_stConvClth = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_stClth_inl
 * Function description : Report converter cluth status.
 *
 * Input messages       : Name                       Description
 *                        Com_stConvClth             Converter Cluth status from CAN
 *
 * Output messages      : Name                       Description
 *                        Com_stClth                 Converter Cluth status from CAN (for DE)
 *
 * Return value         : Name                       Description
 *                        void                       -
 ***************************************************************************************************
 */

/* DUMMY - Inline shall has to be removed when DE bugfix available */

static inline void GbxECU_Gbx_stClth_inl(void)
{
    uint8  stClth;

    switch (Com_stConvClth)
    {
    case 0:
        stClth = 1 << CLTH_ST_OPN_BP;
        break;
    case 2:
        stClth = 0;
        break;
    case 1:
        stClth = 1 << CLTH_ST_SLIP_BP;
        break;
    case 3:
    default:
        stClth = 1 << CLTH_ST_ERR_BP;
        break;
    }

    Com_stClth = stClth;
}

/*
 ***************************************************************************************************
 * GbxECU_Gbx_Gear
 * Report the signal quality DSQ_GbxGear for set gear information. Updates the Gear information
 * Gbx_numGear from the gear information from Gearbox ECU and Gbx_numGearTrgt by Target gear
 * information from Gearbox ECU.
 *
 * \param   DSM_FIdType, DSM_FIdType, bool
 * \arg     FIdDefTmp  , FIdDef     , bErrPat
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, SrvB_TstBitInMask
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_Gear(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool bErrPat)
{
    /* CAN version V6.x selected (new CAN layout), Cross Reference table for gear positions */
    const sint8 GearTab_V6_cs8[] =
    {
        GEAR0,    /* P/N */
        GEAR1,    /* 1. Gear */
        GEAR2,    /* 2. Gear */
        GEAR3,    /* 3. Gear */
        GEAR4,    /* 4. Gear */
        GEAR5,    /* 5. Gear */
        GEAR6,    /* 6. Gear */
        GEAR7,    /* 7. Gear */
        REVGEAR1, /* 1. Reverse Gear */
        GEAR0,    /* 1m Gear (not used) */
        GEAR0,    /* not defined */
        GEAR8,    /* 8. Gear */
        GEAR9,    /* 9. Gear */
        GEAR0,    /* not defined */
        GEAR0,    /* not defined */
    };
    /* CAN version V4.x selected (old CAN layout), Cross Reference table for gear positions  */
    const sint8 GearTab_V4_cs8[] =
    {
        GEAR0,    /* P/N */
        GEAR1,    /* 1. Gear */
        GEAR2,    /* 2. Gear */
        GEAR3,    /* 3. Gear */
        GEAR4,    /* 4. Gear */
        GEAR5,    /* 5. Gear */
        GEAR0,    /* 1m Gear (not used) */
        REVGEAR1, /* 1. Reverse Gear */
        GEAR6,    /* 6. Gear */
        GEAR7,    /* 7. Gear */
        GEAR8,    /* 8. Gear */
        GEAR0,    /* not defined */
        GEAR0,    /* not defined */
        GEAR0,    /* not defined */
        GEAR0,    /* not defined */
    };

    uint8 stSigQual;  /* status of DSQ */

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1/GBX03 frame */
    if (DSM_GetDscPermission(FIdDef))
    {
        if (DSM_GetDscPermission(FIdDefTmp))
        {
            /* Check for error pattern or no plausible signal */
            if (bErrPat != FALSE)
            {
                /* Set signal quality to defect */
                stSigQual = COMCIL_QUAL_DEFAULT;
            }
            else
            {
                if (Com_stGear == COM_STGEAR_UNDEF_V4V6)
                {
                    /* CVT gearboxes set gear status to 14 ("Istgang_nicht_definiert"), but */
                    /* this is no valid gear information. Set signal quality accordingly. */
                    stSigQual = COMCIL_QUAL_INIT;
                }
                else
                {
                    /* Set signal quality to ok */
                    stSigQual = COMCIL_QUAL_OK;
                }
            }
        }
        else
        {
            /* Set signal quality to preliminary frozen */
            stSigQual = COMCIL_QUAL_PREMFROZEN;
        }
    }
    else
    {
        /* Set signal quality to defect */
        stSigQual = COMCIL_QUAL_DEFAULT;
    }
    /* Update the signal quality */
    DSM_RepSignalQuality(DSQ_GbxGear, stSigQual);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            if ( SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V6) != FALSE )
            {
                /* gear information for ASW */
                Gbx_numGear = GearTab_V6_cs8[Com_stGear];
            }
            else
            {
                /* gear information for ASW */
                Gbx_numGear = GearTab_V4_cs8[Com_stGear];
            }
            Gbx_numGearTrgt = Gbx_numGear;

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
            /* Set default value */
            Gbx_numGear = GEAR0;
            Gbx_numGearTrgt = GEAR0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_GearLvr
 * Report the signal quality DSQ_GbxGearLvr for gear-lever position information. Updates the
 * Gear-lever position information Gbx_stGearLvr from the Gear lever position information recieved
 * from Gearbox ECU, Com_stGearLvr. The gear-lever position is recieved from TSC1(CAN version V4.x)
 * or GBX03(CAN Version V6.x).
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp  , FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality, SrvB_TstBitInMask
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_GearLvr(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* CAN version V6.x selected (new CAN layout), Cross Reference table for gear positions */
    const sint8 GearLvrTab_V6_cs8[] =
    {
        GBX_GEARLVR_PN,             /* Zwischenstellung   */
        GBX_GEARLVR_PN,             /* Not Defined        */
        GBX_GEARLVR_PN,             /* Not Defined        */
        GBX_GEARLVR_PN,             /* Not Defined        */
        GBX_GEARLVR_PN,             /* Not Defined        */
        GBX_GEARLVR_P,              /* Position P         */
        GBX_GEARLVR_R,              /* Position R         */
        GBX_GEARLVR_N,              /* Position N         */
        GBX_GEARLVR_D,              /* Position D         */
        GBX_GEARLVR_S,              /* Position S         */
        GBX_GEARLVR_EFFICIENCY,     /* Position Efficiency*/
        GBX_GEARLVR_PN,             /* Not Defined        */
        GBX_GEARLVR_PN,             /* Not Defined        */
        GBX_GEARLVR_TIPP,           /* Position Tippgasse */
        GBX_GEARLVR_TIPP,           /* Position Tippgasse */
    };

    /* CAN version V6.x selected (new CAN layout), cross reference table for Gbx_stGearLvrMsk */
    const sint8 GearLvrMskTab_V6_cs8[] =
    {
        GBX_GEARLVR_PN,             /* Zwischenstellung             */
        GBX_GEARLVR_INIT,           /* Position Init                */
        GBX_GEARLVR_PN,             /* Not Defined                  */
        GBX_GEARLVR_PN,             /* Not Defined                  */
        GBX_GEARLVR_PN,             /* Not Defined                  */
        GBX_GEARLVR_P,              /* Position P                   */
        GBX_GEARLVR_R,              /* Position R                   */
        GBX_GEARLVR_N,              /* Position N                   */
        GBX_GEARLVR_D,              /* Position D                   */
        GBX_GEARLVR_S_V6,           /* Position S for CAN_V6 only   */
        GBX_GEARLVR_EFFICIENCY,     /* Position Efficiency          */
        GBX_GEARLVR_PN,             /* Not Defined                  */
        GBX_GEARLVR_PN,             /* Not Defined                  */
        GBX_GEARLVR_TIPP_S,         /* Tippen in S                  */
        GBX_GEARLVR_TIPP_D,         /* Tippen in D                  */
        GBX_GEARLVR_ERR,            /* Error                        */
    };

    /* CAN version V4.x selected (old CAN layout), Cross Reference table for gear positions  */
    const sint8 GearLvrTab_V4_cs8[] =
    {
        GBX_GEARLVR_PN,   /* Zwischenstellung   */
        GBX_GEARLVR_1,    /* Position 1         */
        GBX_GEARLVR_2,    /* Position 2         */
        GBX_GEARLVR_3,    /* Position 3         */
        GBX_GEARLVR_4,    /* Position 4         */
        GBX_GEARLVR_D,    /* Position D         */
        GBX_GEARLVR_N,    /* Position N         */
        GBX_GEARLVR_R,    /* Position R         */
        GBX_GEARLVR_P,    /* Position P         */
        GBX_GEARLVR_RSP,  /* Position RSP       */
        GBX_GEARLVR_Z1,   /* Position Z1        */
        GBX_GEARLVR_Z2,   /* Position Z2        */
        GBX_GEARLVR_S,    /* Position S         */
        GBX_GEARLVR_L,    /* Position L         */
        GBX_GEARLVR_TIPP, /* Position Tippgasse */
    };

    /* status of DSQ */
    uint8 stSigQual;
    bool bInit;

    /* init value for CAN V6 */
    if ( (SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V6) != FALSE) )
    {
        /* for CAN V6 two separate values are defined for init value and intermediate position */
        bInit = (bool)( (Com_stGearLvr == COM_STGEARLVR_INIT) || (Com_stGearLvr == COM_STGEARLVR_ITMPOS) );
    }
    /* init value for CAN V4 */
    else
    {
        /* for CAN V4 only one value shows init value or intermediate position */
        bInit = (bool)(Com_stGearLvr == COM_STGEARLVR_INIT);
    }


    /* if init value received an no CAN error */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    if ((bInit != FALSE) && (DSM_GetDscPermission(FIdDefTmp) != FALSE))
    {
        /* signal quality for init value */
        stSigQual = COMCIL_QUAL_INIT;

        /* set signal quality to DSM_QUAL_1 to indicate init value */
        DSM_RepSignalQuality(DSQ_GbxGearLvr, stSigQual);

        /* heal error in case init value is received */
        (void)DSM_DebRepCheck(DFC_GbxGearLvr, DSM_CHECK_RESULT_OK, 0, (uint32)DT);
    }
    else
    {

        /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1/GBX03 frame */
        stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                            BusDiag_bTDiagStrt,
                                            &FIdDefTmp,
                                            &FIdDef,
                                            &DSQ_GbxGearLvr,
                                            Com_stGearLvr == FRM_ERRVAL_U8,
                                            &DFC_GbxGearLvr);
    }

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* check which CAN version is selected */
            if ( SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V6) != FALSE )
            {
                /* Gear lever position information for ASW */
                Gbx_stGearLvr = GearLvrTab_V6_cs8[Com_stGearLvr];
                Gbx_stGearLvrMsk = (uint32)1 << GearLvrMskTab_V6_cs8[Com_stGearLvr];
                if (Gbx_stGearLvr == GBX_GEARLVR_TIPP)
                {
                    SrvB_SetBit(Gbx_stGearLvrMsk, GBX_GEARLVR_TIPP);
                }
            }
            else
            {
                /* Gear lever position information for ASW */
                Gbx_stGearLvr = GearLvrTab_V4_cs8[Com_stGearLvr];
                Gbx_stGearLvrMsk = (uint32)1 <<  GearLvrTab_V4_cs8[Com_stGearLvr];
            }

            /* Park/Neutral Position information for ASW */
            Gbx_stPNPos = ((Gbx_stGearLvr == GBX_GEARLVR_N) || (Gbx_stGearLvr == GBX_GEARLVR_P));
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
            /* Set default value */
            Gbx_stGearLvr = GBX_GEARLVR_PN;
            Gbx_stGearLvrMsk = (uint32)0;
            Gbx_stPNPos = 1;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_TrqRat
 * Report the signal quality DSQ_GbxTrqRat for Transmission function information. Updates the
 * Transmission function information Gbx_rTrq from Transmission function information from
 * from Gearbox ECU, Com_rTra. The Transmission function information is recieved from
 * TSC1(CAN version V4.x) or GBX03(CAN Version V6.x).
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp  , FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_TrqRat(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 and GBX03  frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxTrqRat,
                                        Com_rTra == FRM_ERRVAL_S16,
                                        &DFC_GbxTrqRatSig);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Transmission function information for ASW */
            Gbx_rTrq = Com_rTra;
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
            /* Set default value */
            Gbx_rTrq = TRANS_R_ONE;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * GbxECU_Gbx_DrvRstn
 *
 * This inline function is used to update the Driving Resistance Index VehPos_rIncIX with COM
 * message Com_rDrvRstn if there is no frame error, based on the signal quality
 * DSQ_st.DSQ_VehPosIncIX.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC1 (or GBX04) frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC1 (or GBX04) frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_DrvRstn(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC, CNT) or error value for TSC1/GBX04 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_VehPosIncIX,
                                        Com_rDrvRstn == FRM_ERRVAL_S16,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Driving resistance index information for ASW */
            VehPos_rIncIX = Com_rDrvRstn;
            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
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
            /* Set default value */
            VehPos_rIncIX = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_ConvLos
 * The function calculates convertor torque loss information Gbx_trqConvLos. The function is called
 * if TSC6 or GBX04 frame is enabled. Also reports signal quality DSQ_GbxConvLos for the convertor
 * torque loss information.
 *
 * TSC6 frame enabled (stFlag == TRUE)
 * The convertor loss information is recieved as relative torque Com_rtrqConvLos, hence it is
 * required here to convert the relative torque to absolute torque.
 *
 * GBX04 frame enabled (stFlag == FALSE)
 * The convertor loss information is recieved interms of absolute torque Com_trqConvLos. Hence we
 * need not do any conversion.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC6 (or GBX04) frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC6 (or GBX04) frame.
 * \arg     trqConvLos
 * \param   Com_rtrqConvLos for TSC6 and Com_trqConvLos for GBX04 frame.
 * \param   dFrmId
 * \arg     Identifier of the frame that is actually elaborated (e.g. COM_RXFRM_TSC6_BP)
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality, ComCIL_TransCANTRQ2TRQ
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_ConvLos(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef,
                                   sint16 trqConvLos, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 and GBX04 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxConvLos,
                                        trqConvLos == FRM_ERRVAL_S16,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Check if relative to inner torque converion is required */
            switch(FrmBitIdx)
            {
                case COM_RXFRM_TSC6_BP:
                {
                    /* translate to Absolute Inner Torque => TSC1 frame is enabled */
                    Gbx_trqConvLos = ComCIL_TransCANTRQ2TRQ( trqConvLos,
                                                            (uint8)COMCIL_REL2INR,
                                                            (uint16)Com_trqMaxNorm_C,
                                                            TRQ_ZERO,
                                                            TRQ_ZERO,
                                                            TRQ_ZERO,
                                                            TRANS_R_ONE,
                                                            TRANS_R_ONE
                                                            );
                    break;
                }

                case COM_RXFRM_GBX04_BP:
                {
                    /* Update the absolute torque information => GBX04 frame enabled */
                    Gbx_trqConvLos = trqConvLos;
                    break;
                }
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
            /* update the Gearbox torque with Maximum Torque value */
            Gbx_trqConvLos = TRQ_MAX;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_PreCtl
 * This function calculates Gearbox precontrol torque (Gbx_trqPreCtl). The function is called
 * if TSC1 or GBX02 frame is enabled. Also reports signal quality DSQ_GbxPreCtl for the precontrol
 * torque information.
 *
 * TSC1 frame enabled (stFlag == TRUE)
 * The convertor loss information is recieved as relative torque Com_rtrqPreCtl, hence it is
 * required here to convert the relative torque to absolute torque.
 *
 * GBX02 frame enabled (stFlag == FALSE)
 * The Gearbox precontrol torque is recieved in terms of absolute torque Com_trqPreCtl. Hence we
 * need not do any conversion.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC1 (or GBX02) frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC1 (or GBX02) frame.
 * \param   stFlag
 * \arg     trqPreCtl
 * \param   Com_rtrqConvLos for TSC1 and Com_trqPreCtl for GBX02 frame.
 * \arg     TRUE for TSC1 frame and FALSE for GBX02 frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality, ComCIL_TransCANTRQ2TRQ
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_PreCtl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef,
                                   sint16 trqPreCtl, bool stFlag, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of  TSC1 or GBX02 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxPreCtl,
                                        trqPreCtl == FRM_ERRVAL_S16,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Check if relative to inner torque converion is required */
            if (stFlag != FALSE)
            {
                /* Translate to Absolute Inner Torque => TSC1 frame is enabled */
                Gbx_trqPreCtl = ComCIL_TransCANTRQ2TRQ( trqPreCtl,
                                                        (uint8)COMCIL_REL2INR,
                                                        (uint16)Com_trqMaxNorm_C,
                                                        TRQ_ZERO,
                                                        TRQ_ZERO,
                                                        TRQ_ZERO,
                                                        TRANS_R_ONE,
                                                        TRANS_R_ONE
                                                        );
            }
            else
            {
                /* Check whether neutral value is received for GBX02 message (Com_trqPreCtl) */
                if (trqPreCtl != FRM_NEUTVAL_S16 )
                {
                    /* Update the absolute torque information => GBX02 frame enabled */
                    Gbx_trqPreCtl = trqPreCtl;
                }
                else
                {
                    /* Update the Gearbox precontrol torque with default torque value */
                    Gbx_trqPreCtl = TRQ_ZERO;
                }
            }
            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing - Freeze values */
            break;
        }

        /* Signal quality is defective - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Update the Gearbox precontrol torque with default torque value */
            Gbx_trqPreCtl = TRQ_ZERO;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_IdlDes
 * Report the signal quality for idle engine speed. The function is called if TSC2 or GBX02 frame is
 * enabled. The function updates the ASW interface message Gbx_nIdlDes with the desired idle speed
 * information Com_nIdlDes from CAN.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_IdlDes(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

        /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AC1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxNIdlDes,
                                        Com_nIdlDes == FRM_ERRVAL_S16,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Get idle engine speed for ASW */
            Gbx_nIdlDes = Com_nIdlDes;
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
            /* Set default value */
            Gbx_nIdlDes = EPM_N_ZERO;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_NDynReq
 * Report the signal quality for speedometer damping and provide interface for ASW.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_NDynReq(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    /* check if there is no final CAN error */
    if (DSM_GetDscPermission(FIdDef) != FALSE)
    {
        /* check if there is no preliminary CAN error */
        if (DSM_GetDscPermission(FIdDefTmp) != FALSE)
        {
            /* update speedometer damping with received value from CAN */
            Gbx_bNDynReq = Com_stNDynReq;
        }
        /* preliminary CAN error */
        else
        {
            /* freeze last valid value */
        }
    }
    else
    {
        /* update speedometer damping with default value */
        Gbx_bNDynReq = FALSE;
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * GbxECU_Gbx_OvrRstrtActv
 *
 * This inline function is used to update the Overrun restart status Gbx_bOvrRstrtActv with COM
 * message Com_stOvrRstrtActv if there is no frame error, based on the signal quality
 * DSQ_st.DSQ_GbxOvrRstrtActv.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC2 (or GBX02) frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC2 (or GBX02) frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_OvrRstrtActv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC, CNT) or error value for TSC2/GBX02 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxOvrRstrtActv,
                                        FALSE,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Gearbox Overrun restart Active status for ASW */
            Gbx_bOvrRstrtActv = Com_stOvrRstrtActv;
            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* Signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Set default value */
            Gbx_bOvrRstrtActv = FALSE;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_NTrbn_inl
 * Report the signal quality DSQ_GbxNTrbn for turbine speed information. Updates the Turbine speed
 * information Gbx_nTrbn from turbine speed information recieved from Gearbox ECU, Com_nTrbn
 * The turbine speed information is recieved from
 * TSC6(CAN version V4.x) or GBX03(CAN Version V6.x).
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC6 (or GBX03) frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC6 (or GBX03) frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_NTrbn_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC6/GBX03 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxNTrbn,
                                        Com_nTrbn == FRM_ERRVAL_S16,
                                        &DFC_GbxNTrbn);

    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            if (Com_nTrbn != FRM_NEUTVAL_S16)
            {
                /* Turbine speed information for ASW */
                Gbx_nTrbn = Com_nTrbn;
            }
            else
            {
                /* Set default value */
                Gbx_nTrbn = 0;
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
            /* Set default value */
            Gbx_nTrbn = EPM_N_MAX;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * GbxECU_Gbx_GbxTrqFrcAdap
 *
 * This inline function is used to update the Status of Friction torque adaption Gbx_bTrqFrcAdap
 * with COM message Com_stTrqFrcAdap if there is no frame error, based on the signal quality
 * DSQ_st.DSQ_GbxTrqFrcAdap.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC2 (or GBX04) frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC2 (or GBX04) frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_GbxTrqFrcAdap(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC, CNT) or error value for TSC2/GBX04 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxTrqFrcAdap,
                                        FALSE,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status of Friction torque adaption for ASW */
            Gbx_bTrqFrcAdap = Com_stTrqFrcAdap;
            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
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
            /* Set default value */
            Gbx_bTrqFrcAdap = 1;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * GbxECU_Gbx_GbxAMax_inl
 *
 * This inline function is used to update the Maximum possible Gearbox acceleration Gbx_aMax with
 * COM message Com_aGbxMax if there is no error in frame GBX04, based on the signal quality
 * DSQ_st.DSQ_GbxAMax.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors
 * \param   dFrmId
 * \arg     Identifier of the frame that is actually elaborated (e.g. COM_RXFRM_TSC1_BP)
 * \return  void * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_GbxAMax_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 dFrmId)
{
    /* status of DSQ */
    uint8 stSigQual;
    uint8 stAGbxMax;

    if (dFrmId != COM_RXFRM_TSC6_BP)
    {
        /* Avoid general DSQ falsification by evaluation of a non-TSC6 specific signal */
        stAGbxMax = 0;
    }
    else
    {
        /* Use the value received over CAN frame TSC6 */
        stAGbxMax = Com_stAGbxMax;
    }

    /* Check if there is a preliminary error (TO, DLC) or error value of GBX04 frame */
    stSigQual = ComCIL_RepSignalQuality(dFrmId,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxAMax,
                                        ((Com_aGbxMax == FRM_ERRVAL_S16) || (stAGbxMax == 1)),
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Maximum possible Gearbox acceleration for ASW */
            Gbx_aMax = Com_aGbxMax;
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
            Gbx_aMax = ACC_ZERO;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * GbxECU_Gbx_LnchCtlActv_inl
 *
 * This inline function is used to update the Launch Control Active status Gbx_bLnchCtlActv with
 * COM message Com_stLnchCtlActv if there is no error in frame TSC1, based on the signal quality
 * DSQ_st.DSQ_GbxLnchCtl.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_LnchCtlActv_inl(void)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_TSC1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComTSC1DefTmp,
                                        &FId_ComTSC1Def,
                                        &DSQ_GbxLnchCtl,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Launch Control Active status for ASW */
            Gbx_bLnchCtlActv = (bool)Com_stLnchCtlActv;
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
            Gbx_bLnchCtlActv = FALSE;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * Function Name        : GbxECU_Gbx_RevGear_inl
 * Function description : This function calculates the reverse gear information out of Lght_bGearRvs
 *
 * Input messages       : Name                 Description
 *                        Lght_bGearRvs        Status of reverse gear status from CAN
 *
 * Output messages      : Name                 Description
 *                        Gbx_bRevGear         Status of reverse gear status updated from Lght_bGearRvs
 ***************************************************************************************************
 */
static inline void GbxECU_Gbx_RevGear_inl(void)
{
    /* Updation of Reverse gear status info to Gbx_bRevGear from Lght_bGearRvs */
    if (Com_swtGbxRevGearDisbl_C == 0)
    {
        if ( DSM_GetDscPermission(FId_ComGbxRevGear) != FALSE )
        {
            Gbx_bRevGear = Lght_bGearRvs;          /* Updation of Reverse gear status info */
            DSM_RepSignalQuality( DSQ_GbxRevGear, COMCIL_QUAL_OK );       /* Signal quality OK */
        }
        else
        {
            Gbx_bRevGear = 0;
            DSM_RepSignalQuality( DSQ_GbxRevGear, COMCIL_QUAL_DEFAULT );  /* Updating DSQ with quality 12 */
        }
    }
    else
    {
        Gbx_bRevGear = 0;
        DSM_RepSignalQuality( DSQ_GbxRevGear, COMCIL_QUAL_OK );           /* Signal quality OK */
    }
}

/**
 ***************************************************************************************************
 * {GbxECU_Gbx_PTTraTypePlaus}
 *
 * {If handschaltung is configured than
 *  set a DFC in case a CAN frame from gearbox is received.}
 *
 * \param           void
 * \return          void
 ***************************************************************************************************
 */

 /* CAN frames to be tested (Not more than 255 allowed) */
__PRAGMA_USE__comcil__10ms__InitRAM__arr8__START

static uint8 rxBitTested_au8[] =
{
    COM_RXFRM_TSC1_BP  ,
    COM_RXFRM_TSC2_BP  ,
    COM_RXFRM_TSC3_BP  ,
    COM_RXFRM_GBX01_BP ,
    COM_RXFRM_GBX02_BP ,
    COM_RXFRM_GBX03_BP ,
    COM_RXFRM_GBX04_BP ,
};

__PRAGMA_USE__comcil__10ms__InitRAM__arr8__END


__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GbxECU_Gbx_PTTraTypePlaus(void)
{
    uint8 index_u8;                 /* */


    /* if manual transmission than check gear message */
    if (PT_stTraType == TRATYPE_MT_SY)
    {
        index_u8 = 0;
        while ((index_u8 < (uint8)sizeof(rxBitTested_au8)) && (frmseen_u8 == 0))
        {
            if (ComCIL_IsFrmReceived(rxBitTested_au8[index_u8]) != FALSE)
            {
                frmseen_u8 = 1;
            }
            ++index_u8;
        }

        /* set error depending on result */
        (void)DSM_DebRepCheck( DFC_GbxPTTraTypePlaus
                              ,(((frmseen_u8 > 0)) ? DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                              ,0
                              ,(uint32)DT
                             );

    }
    else
    {
        /* Tra_stTraType_C selects PT_stTraType but might change */
        /* MISRA warning rule 86 "Return value not used" is violated intentionally */
        (void)DSM_DebRepCheck( DFC_GbxPTTraTypePlaus
                              ,DSM_CHECK_RESULT_OK
                              ,0
                              ,(uint32)DT
                             );

    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * GbxECU_Gbx_StrtStop_inl
 * Update the ASW message for the status of Gearbox Start Stop information from COM message based
 * on DSQ_GbxStrtStop
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of TSC1, TSC6 or GBX03 frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of TSC1, TSC6 or GBX03 frame.
 * \param   FrmBitIdx
 * \arg     This is Frame enable bit postion.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
#if (STSP_SY > 0)
static inline void GbxECU_Gbx_StrtStop_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC, CNT) or error value for TSC1, TSC6 or GBX03 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxStrtStop,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            if (SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_Q7) != FALSE)
            {
                Gbx_stStrtStop = Com_stGbxStrtStopTSC6;
            }

            else
            {
                Gbx_stStrtStop = Com_stGbxStrtStop;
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
            Gbx_stStrtStop = 0;
            break;
        }
    }
}
#endif

/**
 ***************************************************************************************************
 * GbxECU_Gbx_GbxHtgReq_inl
 *
 * This inline function is used to update the gearbox heating requirement information
 * with COM message Com_stGbxHtgReq if there is no frame error, based on the signal quality
 * DSQ_st.DSQ_GbxHtgReq.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of GBX04 frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of GBX04 frame.
 * \param   FrmBitIdx
 * \arg     This is Frame enable bit postion.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_GbxHtgReq_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC, CNT) or error value for TSC2/GBX04 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxHtgReq,
                                        FALSE,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Inforamtion about heating requirement for ASW */
            Gbx_stHtgReq  = Com_stGbxHtgReq;
            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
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
            /* Set default value */
            Gbx_stHtgReq = 1;
            break;
        }
    }
}


/**
 ***************************************************************************************************
 * GbxECU_Gbx_Sail_inl
 *
 * Calculate sail status.
 *
 * \param   void
 * \arg     none
 * \return  void
 * \retval  none
 * \seealso
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_Sail_inl(void)
{
#if (SAIL_SY != 0)

    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC, CNT) or error value for TSC2/GBX04 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_TSC2_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComTSC2DefTmp,
                                        &FId_ComTSC2Def,
                                        &DSQ_GbxSailActv,
                                        FALSE,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Inforamtion about heating requirement for ASW */
            Gbx_bSailActv = Com_stSailActv;
            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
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
            /* set default value */
            Gbx_bSailActv = FALSE;
            break;
        }
    }

#else

    /* set default value */
    Gbx_bSailActv = FALSE;

#endif /* #if (SAIL_SY != 0) */
}

/**
 ***************************************************************************************************
 * GbxECU_Gbx_AuthLosImb_inl
 *
 * This inline function is used to update the final key authentification loss information
 * with COM message Com_stAuthLosImb if there is no frame error, based on the signal quality
 * DSQ_st.DSQ_GbxAuthLosImb.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of GBX04 frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of GBX04 frame.
 * \param   FrmBitIdx
 * \arg     This is Frame enable bit postion.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

static inline void GbxECU_Gbx_AuthLosImb_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is a preliminary error (TO, DLC, CNT) or error value for GBX04 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_GbxAuthLosImb,
                                        FALSE,
                                        NULL);

    /* Check for state of message */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Information on final key authentification loss for ASW */
            Gbx_bAuthLosImb  = Com_stAuthLosImb;
            break;
        }

        /* Signal quality is preliminary frozen - freeze values */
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
            /* Set default value */
            Gbx_bAuthLosImb = 0;
            break;
        }
    }
}
