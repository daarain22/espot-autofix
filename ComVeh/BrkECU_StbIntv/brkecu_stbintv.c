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
#include "brkecu_stbintv_inf.h"
#include "brkecu_stbintv_priv.h"

/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */

/* For hybridsystems a different Losstorqueinterface is used for changing
   between inner torque and clthtorque */
#if (HEVTYP_SY > 0)
    #define TRQLOSS Com_trqFrc
#else
    #define TRQLOSS RngMod_trqClthMin
#endif

/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_Proc_Ini
 * Function description : Init process. Initializes send messages.
 *
 * Input messages       : Name                  Description
 *                        none                  -
 *
 * Output messages      : Name                  Description
 *                        StbIntv_bTCSIntv      TCS status - Active Intervention
 *                        StbIntv_bTCSNeutr     TCS status - Neutral Value received
 *                        StbIntv_trqInrTCSDes  desired TCS torque (inner torque)
 *                        StbIntv_trqTCSDes     desired TCS torque (wheel torque)
 *                        StbIntv_trqInrTCSLead intervention torque slow (innner torque)
 *                        StbIntv_trqTCSLead    intervention torque slow (wheel torque)
 *                        StbIntv_bDCSIntv      DCS status - Active Intervention
 *                        StbIntv_bDCSNeutr     DCS status - Neutral Value received
 *                        StbIntv_trqClthDCSDes desired DCS torque (clutch torque)
 *                        StbIntv_trqDCSDes     desired DCS torque (wheel torque)
 *                        StbIntv_bESPIntvActv  ESP intevention active
 *                        StbIntv_bABSIntvActv  ABS intervention active
 *                        StbIntv_bDfftlLckIntvActv EDC intervention active
 *                        StbIntv_bESPErr       ESP error status
 *                        StbIntv_vVeh          vehicle speed for stability intervention
 *                        StbIntv_bTCSDeActv    TCS deactivate status
 *                        StbIntv_bESPDeActv    ESP deactivate status
 *
 * Return value         : Name                  Description
 *                        void                  -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void BrkECU_StbIntv_Proc_Ini(void)
{
    /* initialize TCS intervention messages */
    initValueRAM( (sint16)TRQ_MAX,        &StbIntv_trqInrTCSDes );
    initValueRAM( (sint32)TRQPRPHIGH_MAX, &StbIntv_trqTCSDes    );
    initValueRAM( (sint16)TRQ_MAX,        &StbIntv_trqInrTCSLead);
    initValueRAM( (sint32)TRQPRPHIGH_MAX, &StbIntv_trqTCSLead   );

    /* initialize DCS intervention messages */
    initValueRAM( (sint16)TRQ_MIN,        &StbIntv_trqClthDCSDes );
    initValueRAM( (sint32)TRQPRPHIGH_MIN, &StbIntv_trqDCSDes     );

    /* initialize other messages */
    initValueRAM( (sint16)VEL_ZERO,  &StbIntv_vVeh );

    /*********************************************************/
    /* initValueRAM() should not be used for Bit Messages */
    /*********************************************************/

    /* initialize TCS intervention messages */
    /* StbIntv_bTCSIntv = 0;                */
    /* StbIntv_bTCSNeutr = 0;               */

    /* initialize DCS intervention messages */
    /* StbIntv_bDCSIntv = 0;                */
    /* StbIntv_bDCSNeutr = 0;               */

    /* initialize other messages */
    /* StbIntv_bESPIntvActv = 0;            */
    /* StbIntv_bABSIntvActv = 0;            */
    /* StbIntv_bDfftlLckIntvActv = 0;       */
    /* StbIntv_bESPErr = 0;                 */
    /* StbIntv_bTCSDeActv = 0;              */
    /* StbIntv_bESPDeActv = 0;              */

    /* status TCS slow available */
    StbIntv_bTCSSlwAvl = (Com_swtTCSLead_C != FALSE) ? TRUE : FALSE;


    /* Report the signal status to DSM */
    DSM_RepSignalQuality(DSQ_StbIntvTCS, DSM_QUAL_DEFAULT);
    DSM_RepSignalQuality(DSQ_StbIntvDCS, DSM_QUAL_DEFAULT);

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_StbIntvESPErr);
    ComCIL_InitSignalQuality(DSQ_StbIntvESP);
    ComCIL_InitSignalQuality(DSQ_StbIntvVVeh);

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_Proc
 * Function description : Process for stability intervention signal processing of CAN frames.
 *
 * Input messages       : Name                 Description
 *                        Com_stFrmRxEna       enable status of RX CAN frames
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void BrkECU_StbIntv_Proc(void)
{
    /* check if BRK1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK1_BP) )
    {
        /* get TCS/DCS intervention status */
        BrkECU_StbIntv_GetIntvStatus_BRK1_inl();

        /* calculate TCS torque */
        BrkECU_StbIntv_CalcTrqTCS_BRK1_inl();

        /* calculate DCS torque */
        BrkECU_StbIntv_CalcTrqDCS_BRK1_inl();

        /* get ESP system error status */
        BrkECU_StbIntv_ESPErr(COM_RXFRM_BRK1_BP, FId_ComBRK1DefTmp, FId_ComBRK1Def);

        /* get ESP intervention status */
        BrkECU_StbIntv_ESPIntv(COM_RXFRM_BRK1_BP, FId_ComBRK1DefTmp, FId_ComBRK1Def);

        /* get vehicle velocity */
        BrkECU_StbIntv_VehV(COM_RXFRM_BRK1_BP, FId_ComBRK1DefTmp, FId_ComBRK1Def);

    }
    /* check if ESP01 frame is enabled */
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP01_BP) )
    {
        /* get TCS/DCS intervention status */
        BrkECU_StbIntv_GetIntvStatus_ESP01_inl();

        /* calculate TCS torque */
        BrkECU_StbIntv_CalcTrqTCS_ESP01_inl();

        /* calculate DCS torque */
        BrkECU_StbIntv_CalcTrqDCS_ESP01_inl();

        /* get ESP system error status */
        BrkECU_StbIntv_ESPErr(COM_RXFRM_ESP01_BP, FId_ComESP01DefTmp, FId_ComESP01Def);

        /* get ESP intervention status */
        BrkECU_StbIntv_ESPIntv(COM_RXFRM_ESP01_BP, FId_ComESP01DefTmp, FId_ComESP01Def);

        /* get vehicle velocity */
        BrkECU_StbIntv_VehV(COM_RXFRM_ESP01_BP, FId_ComESP01DefTmp, FId_ComESP01Def);

    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */

        /*Set the tested flag for DFC_StbIntvTCSNpl */
        ComCIL_SetTstFlag(&DFC_StbIntvTCSNpl);
        /*Set the tested flag for DFC_StbIntvDCSNpl */
        ComCIL_SetTstFlag(&DFC_StbIntvDCSNpl);
    }

    /* check if ESP21 frame is enabled (Frames ESP_21 and ESP_01 are mutually exclusive) */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP21_BP) )
    {
       /* get ESP intervention status */
        BrkECU_StbIntv_ESPIntv(COM_RXFRM_ESP21_BP, FId_ComESP21DefTmp, FId_ComESP21Def);

        /* get ESP system error status */
        BrkECU_StbIntv_ESPErr(COM_RXFRM_ESP21_BP, FId_ComESP21DefTmp, FId_ComESP21Def);
    }
    else
    {
        /* Do nothing*/
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_GetIntvStatus_BRK1_inl
 * Function description : Gets TCS and DCS intervention request status from CAN and does the
 *                        necessary plausibilisation.
 *
 * Input messages       : Name                 Description
 *                        Com_stESPDem         ESP intervention status from CAN
 *                        Com_rtrqTCSLeadRaw   raw TCS relative torque slow from CAN
 *                        Com_rtrqTCSRaw       raw TCS relative torque from CAN
 *                        Com_rtrqDCSRaw       raw DCS relative torque from CAN
 *
 * Output messages      : Name                 Description
 *                        StbIntv_bTCSIntv     TCS status - Active Intervention
 *                        StbIntv_bTCSNeutr    TCS status - Neutral Value received
 *                        StbIntv_bDCSIntv     DCS status - Active Intervention
 *                        StbIntv_bDCSNeutr    DCS status - Neutral Value received
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
static inline void BrkECU_StbIntv_GetIntvStatus_BRK1_inl(void)
{
    bool bDCSMsgNpl = 0;  /* local variable for DCS intervention is not plausible */
    bool bTCSMsgNpl = 0;  /* local variable for TCS intervention is not plausible */

    if (DSM_GetDscPermission(FId_ComBRK1DefTmp))
    {
        /* --- DCS status ----------------------------------------------------------------------- */

        /* get DCS intervention status from CAN */
        StbIntv_bDCSIntv = (bool)(SrvB_GetBit(Com_stESPDem, COM_STESPDEM_DCS_BP));

        /* check for DCS neutral value from CAN */
        StbIntv_bDCSNeutr = (bool)(Com_rtrqDCSRaw == BRKECU_DCSNEUTVAL_U8);

        /* check for DCS error value from CAN */
        bDCSMsgNpl = (bool)(Com_rtrqDCSRaw == FRM_ERRVAL_U8);


        /* --- TCS status ----------------------------------------------------------------------- */

        /* get TCS intervention status from CAN */
        StbIntv_bTCSIntv = (bool)(SrvB_GetBit(Com_stESPDem, COM_STESPDEM_TCS_BP));

        /* if there is no DCS intervention, check for error and neutral value */
        if ( !StbIntv_bDCSIntv )
        {
            /* check for TCS neutral value from CAN */
            StbIntv_bTCSNeutr = (bool)(Com_rtrqTCSRaw == FRM_NEUTVAL_U8);

            /* check for TCS error value from CAN */
            bTCSMsgNpl = (bool)(Com_rtrqTCSRaw == FRM_ERRVAL_U8);
        }

        /* if TCS lead should be considered */
        if (StbIntv_bTCSSlwAvl != FALSE)
        {
            /* check for TCS lead error value from CAN and unplausible TCS lead torque */
            bTCSMsgNpl = (bool)( (bTCSMsgNpl != FALSE) ||
                                 (Com_rtrqTCSLeadRaw == FRM_ERRVAL_U8) ||
                                 ( (StbIntv_bTCSIntv != FALSE) &&
                                   (Com_rtrqTCSLeadRaw < Com_rtrqTCSRaw) &&
                                   (Com_rtrqTCSLeadRaw != FRM_NEUTVAL_U8)
                                 )
                               );
        }


        /* --- check plausibility of TCS/DCS demand --------------------------------------------- */

        /* check if TCS demand is bitcomplement of DCS demand if there is a DCS intervention */
        if ( ( StbIntv_bDCSIntv ) &&
             ( (Com_rtrqDCSRaw & 0xFF) != (~Com_rtrqTCSRaw & 0xFF) )
           )
        {
            /* set error flag for illegal DCS demand in DCS status */
            bDCSMsgNpl = TRUE;
        }

        /* --- check for TCS and DCS demand at same time ---------------------------------------- */
        if ( ( StbIntv_bTCSIntv ) &&
             ( StbIntv_bDCSIntv )
           )
        {
            /* set error flag for illegal demand in TCS/DCS status */
            /* The TCS error will not be reported if both the interventions(TCS, DCS) are active */
            bTCSMsgNpl = TRUE;
            bDCSMsgNpl = TRUE;
        }
        /* When DCS intervention is not active */
        if (StbIntv_bDCSIntv == FALSE)
        {
            /* When TCS intevention is not active and TCS torque != neutral value */
            if (( StbIntv_bTCSIntv == FALSE ) && (Com_rtrqTCSRaw != FRM_NEUTVAL_U8 ))
            {
                /* Report the TCS Error */
                bTCSMsgNpl = TRUE;
            }
            /* DCS torque != neutral value */
            if (Com_rtrqDCSRaw != BRKECU_DCSNEUTVAL_U8)
            {
                /* Report the DCS Error */
                bDCSMsgNpl = TRUE;
            }
        }
    }
    else if (DSM_GetDscPermission(FId_ComBRK1Def) && (Com_swtTCSDCSDef_C == COMCIL_SWTDEF_PREMFROZEN))
    {
        /* do nothing => freeze last values as long as there is no final CAN error */
    }
    else
    {
        /* set error values */
        StbIntv_bDCSIntv   = 0;
        StbIntv_bDCSNeutr  = 0;
        bDCSMsgNpl = 0;

        StbIntv_bTCSIntv   = 0;
        StbIntv_bTCSNeutr  = 0;
        bTCSMsgNpl = 0;
    }


    /* --- TCS/DCS error reporting -------------------------------------------------------------- */

    if (DSM_GetDscPermission(FId_ComBRK1DefTmp))
    {
        /* clear the status bit for CAN error, because no CAN error is active */
        SrvB_ClrBit(StbIntv_stTCSMsgNpl_mp, STBINTV_STTCSMSGNPL_CANERR_BP);
        SrvB_ClrBit(StbIntv_stDCSMsgNpl_mp, STBINTV_STDCSMSGNPL_CANERR_BP);

        /* Report the TCS Error(TCS error will not be reported incase DCS error is reported)  */
        (void)DSM_DebRepCheck(DFC_StbIntvTCSNpl
                       ,(((bTCSMsgNpl != FALSE)&& (bDCSMsgNpl == FALSE))? DSM_FAULT_PERCENT_100
                       : DSM_FAULT_PERCENT_00 )
                       ,0
                       ,(uint32)DT
                       );

        /* Report the DCS Error */
        (void)DSM_DebRepCheck(DFC_StbIntvDCSNpl
                       ,((bDCSMsgNpl != FALSE)? DSM_FAULT_PERCENT_100
                       : DSM_FAULT_PERCENT_00 )
                       ,0
                       ,(uint32)DT
                       );
    }
    else
    {
        /* set the status bit for CAN error */
        SrvB_SetBit(StbIntv_stTCSMsgNpl_mp, STBINTV_STTCSMSGNPL_CANERR_BP);
        SrvB_SetBit(StbIntv_stDCSMsgNpl_mp, STBINTV_STDCSMSGNPL_CANERR_BP);

        DSM_ResetDebounce(DFC_StbIntvTCSNpl);
        DSM_ResetDebounce(DFC_StbIntvDCSNpl);
    }


    /* Set the status bit for TCS MsgNpl, because following condition:                          */
    /*          1) TCS and DCS demand at same time                                              */
    /*          2) TCS error value from CAN                                                     */
    SrvB_PutBit(StbIntv_stTCSMsgNpl_mp,
                STBINTV_STTCSMSGNPL_NPLERR_BP,
                (bool)bTCSMsgNpl
               );

    /* Set the status bit for DCS MsgNpl, because following condition:                          */
    /*          1) TCS and DCS demand at same time                                              */
    /*          2) DCS error value from CAN                                                     */
    /*          3) TCS demand is not bitcomplement of DCS demand if there is a DCS intervention */
    SrvB_PutBit(StbIntv_stDCSMsgNpl_mp,
                STBINTV_STDCSMSGNPL_NPLERR_BP,
                (bDCSMsgNpl != FALSE)
               );

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of Brk frame */
    (void)ComCIL_SetSignalQual(Com_swtTCSDCSDef_C,
                               &FId_ComBRK1DefTmp,
                               &FId_ComBRK1Def,
                               &DSQ_StbIntvTCS,
                               (bTCSMsgNpl != FALSE),
                               NULL);


    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of Brk frame */
    (void)ComCIL_SetSignalQual(Com_swtTCSDCSDef_C,
                               &FId_ComBRK1DefTmp,
                               &FId_ComBRK1Def,
                               &DSQ_StbIntvDCS,
                               (DSM_GetDscPermission(FId_ComDCSShOffIrv) == FALSE),
                               NULL);
}


/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_CalcTrqTCS_BRK1_inl
 * Function description : Calculates the TCS intervention torque.
 *
 * Input messages       : Name                  Description
 *                        StbIntv_bTCSNeutr     TCS status - Neutral Value received
 *                        StbIntv_bDCSIntv      DCS status - Active Intervention
 *                        StbIntv_bDCSNeutr     DCS status - Neutral Value received
 *                        Com_rtrqTCSRaw        raw TCS relative torque from CAN
 *                        CoETS_trqUnFltLtd     low idle governor torque
 *                        RngMod_trqClthMin     friction torque + accessories torque
 *                        PT_trqLos             transmission torque loss
 *                        PT_rTrq               transmission ratio of power train
 *                        VehMot_rTrqDfftl      transmission ratio of differential
 *
 * Output messages      : Name                  Description
 *                        StbIntv_trqInrTCSDes  calculated desired TCS torque (inner torque)
 *                        StbIntv_trqTCSDes     calculated desired TCS torque (wheel torque)
 *                        StbIntv_trqInrTCSLead calculated desired TCS torque slow (inner torque)
 *                        StbIntv_trqTCSLead    calculated desired TCS torque slow (wheel torque)
 *
 * Return value         : Name                  Description
 *                        void                  -
 ***************************************************************************************************
 */
static inline void BrkECU_StbIntv_CalcTrqTCS_BRK1_inl(void)
{
    bool bLeadNeutr;

    /* if there is no TCS intervention OR TCS neutral value received OR a DCS intervention */
    /* active or TCS intervention error => set TCS intervention torques to default value */
    /* NOTE: DCS intervention has to be checked here because in case of DCS intervention the TCS */
    /*       torque is the bit complement of the DCS torque! */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    if (!StbIntv_bTCSIntv || StbIntv_bTCSNeutr ||
        StbIntv_bDCSIntv || !DSM_GetDscPermission(FId_ComTCSIntv))
    {
        /* set default values */
        StbIntv_trqInrTCSDes = TRQ_MAX;
        StbIntv_trqTCSDes = TRQPRPHIGH_MAX;
    }
    else
    {
        /* translate to Absolute Inner Torque */
        StbIntv_trqInrTCSDes = ComCIL_TransCANTRQ2TRQ( (sint16)Com_rtrqTCSRaw,
                                                       COMCIL_REL2INR,
                                                       (uint16)Com_trqMaxNorm_C,
                                                       TRQ_ZERO,
                                                       TRQ_ZERO,
                                                       TRQ_ZERO,
                                                       TRANS_R_ONE,
                                                       TRANS_R_ONE
                                                     );

        /* translate into high resolution wheel torque */
        StbIntv_trqTCSDes = ComCIL_TransCANTRQ2TRQHIGH( StbIntv_trqInrTCSDes,
                                                        COMCIL_INR2WHLHIGH,
                                                        (uint16)Com_trqMaxNorm_C,
                                                        #if (TRQ_WOTRAINTV_SY == 0)
                                                            CoETS_trqUnFltLtd,
                                                        #else
                                                            TRQ_ZERO,
                                                        #endif
                                                        TRQLOSS,
                                                        PT_trqLos,
                                                        PT_rTrq,
                                                        VehMot_rTrqDfftl
                                                      );
    }


    /* if there is no TCS intervention OR a DCS intervention active or TCS intervention error */
    /* OR neutral value received for lead torque => set TCS intervention torques to default */
    /* value */
    /* NOTE: DCS intervention has to be checked here because in case of DCS intervention the TCS */
    /*       torque is the bit complement of the DCS torque! */
    bLeadNeutr = (StbIntv_bTCSSlwAvl == FALSE) ? StbIntv_bTCSNeutr :
                                                 (Com_rtrqTCSLeadRaw == FRM_NEUTVAL_U8);

    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    if (!StbIntv_bTCSIntv || StbIntv_bDCSIntv || !DSM_GetDscPermission(FId_ComTCSIntv) || bLeadNeutr)
    {
        /* set default values */
        StbIntv_trqInrTCSLead = TRQ_MAX;
        StbIntv_trqTCSLead = TRQPRPHIGH_MAX;
    }
    else
    {
        /* if TCS lead should be used */
        if (StbIntv_bTCSSlwAvl != FALSE)
        {
            /* translate TCS lead torque to Absolute Inner Torque */
            StbIntv_trqInrTCSLead = ComCIL_TransCANTRQ2TRQ( (sint16)Com_rtrqTCSLeadRaw,
                                                            COMCIL_REL2INR,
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
            /* Use the Desired Value from CAN also as Lead Value */
            StbIntv_trqInrTCSLead = StbIntv_trqInrTCSDes;
        }

        #if (CMBTYP_SY == CMBTYP_GS)
        if (Com_swtTCSLeadOfs_C != FALSE)
        {
            /* use a offset for the lead path */
            StbIntv_trqInrTCSLead = SrvB_Add16( StbIntv_trqInrTCSLead,
                                                SrvX_IpoCurveS16( Epm_nEng,
                                                                  StbIntv_trqInrTCSLeadOfs_CUR)
                                              );
        }
        #endif

        /* translate TCS lead torque into high resolution wheel torque */
        StbIntv_trqTCSLead = ComCIL_TransCANTRQ2TRQHIGH( StbIntv_trqInrTCSLead,
                                                         COMCIL_INR2WHLHIGH,
                                                         (uint16)Com_trqMaxNorm_C,
                                                         #if (TRQ_WOTRAINTV_SY == 0)
                                                             CoETS_trqUnFltLtd,
                                                         #else
                                                             TRQ_ZERO,
                                                         #endif
                                                         TRQLOSS,
                                                         PT_trqLos,
                                                         PT_rTrq,
                                                         VehMot_rTrqDfftl
                                                       );
    }
}


/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_CalcTrqDCS_BRK1_inl
 * Function description : Calculates the DCS intervention torque.
 *
 * Input messages       : Name                 Description
 *                        StbIntv_bDCSNeutr    DCS status - Neutral Value received
 *                        Com_rtrqDCSRaw       raw DCS relative torque from CAN
 *                        CoETS_trqUnFltLtd    low idle governor torque
 *                        RngMod_trqClthMin    friction torque + accessories torque
 *                        PT_trqLos            transmission torque loss
 *                        PT_rTrq              transmission ratio of power train
 *                        VehMot_rTrqDfftl     transmission ratio of differential
 *
 * Output messages      : Name                 Description
 *                        StbIntv_trqDCSDes       calculated desired DCS torque (wheel torque)
 *                        StbIntv_trqClthDCSDes   calculated desired DCS torque (clutch torque)
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
static inline void BrkECU_StbIntv_CalcTrqDCS_BRK1_inl(void)
{
    /* if there is no DCS intervention OR DCS neutral value received OR a DCS intervention error */
    /* set DCS internvention torques to default value */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    if (!StbIntv_bDCSIntv || StbIntv_bDCSNeutr || !DSM_GetDscPermission(FId_ComDCSIntv))
    {
        /* set error value */
        StbIntv_trqClthDCSDes = TRQ_MIN;
        StbIntv_trqDCSDes = TRQPRPHIGH_MIN;
    }
    else
    {
        /* translate into clutch-input torque */
        StbIntv_trqClthDCSDes = ComCIL_TransCANTRQ2TRQ( (sint16)Com_rtrqDCSRaw,
                                                        COMCIL_REL2CLTH,
                                                        (uint16)Com_trqMaxNorm_C,
                                                        TRQ_ZERO,
                                                        TRQLOSS,
                                                        TRQ_ZERO,
                                                        TRANS_R_ONE,
                                                        TRANS_R_ONE
                                                      );

        /* translate into high resolution wheel torque */
        StbIntv_trqDCSDes = ComCIL_TransCANTRQ2TRQHIGH( (sint16)Com_rtrqDCSRaw,
                                                        COMCIL_REL2WHLHIGH,
                                                        (uint16)Com_trqMaxNorm_C,
                                                        #if (TRQ_WOTRAINTV_SY == 0)
                                                            CoETS_trqUnFltLtd,
                                                        #else
                                                            TRQ_ZERO,
                                                        #endif
                                                        TRQLOSS,
                                                        PT_trqLos,
                                                        PT_rTrq,
                                                        VehMot_rTrqDfftl
                                                      );
    }
}

/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_GetIntvStatus_ESP01_inl
 * Function description : Gets TCS and DCS intervention request status from CAN and does the
 *                        necessary plausibilisation.
 *
 * Input messages       : Name                 Description
 *                        Com_stESPDem         ESP intervention status from CAN
 *                        Com_trqInrTCSLead    inner TCS torque slow from CAN
 *                        Com_trqInrTCSDCSDes     inner TCS torque from CAN
 *
 * Output messages      : Name                 Description
 *                        StbIntv_bTCSIntv     TCS status - Active Intervention
 *                        StbIntv_bTCSNeutr    TCS status - Neutral Value received
 *                        StbIntv_bDCSIntv     DCS status - Active Intervention
 *                        StbIntv_bDCSNeutr    DCS status - Neutral Value received
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
static inline void BrkECU_StbIntv_GetIntvStatus_ESP01_inl(void)
{
    bool bDCSMsgNpl = 0;  /* local variable for DCS intervention is not plausible */
    bool bTCSMsgNpl = 0;  /* local variable for TCS intervention is not plausible */

    if (DSM_GetDscPermission(FId_ComESP01DefTmp))
    {
        /* --- DCS status ----------------------------------------------------------------------- */

        /* get DCS intervention status from CAN */
        StbIntv_bDCSIntv = (bool)(SrvB_GetBit(Com_stESPDem, COM_STESPDEM_DCS_BP));

        /* check for DCS neutral value from CAN */
        StbIntv_bDCSNeutr = (bool)(Com_trqInrTCSDCSDes == FRM_NEUTVAL_S16);

        /* check for DCS error value from CAN */
        bDCSMsgNpl = (bool)(Com_trqInrTCSDCSDes == FRM_ERRVAL_S16);


        /* --- TCS status ----------------------------------------------------------------------- */

        /* get TCS intervention status from CAN */
        StbIntv_bTCSIntv = (bool)(SrvB_GetBit(Com_stESPDem, COM_STESPDEM_TCS_BP));

        /* check for TCS neutral value from CAN */
        StbIntv_bTCSNeutr = (bool)(Com_trqInrTCSDCSDes == FRM_NEUTVAL_S16);

        /* check for TCS error value from CAN */
        bTCSMsgNpl = (bool)(Com_trqInrTCSDCSDes == FRM_ERRVAL_S16);


        /* if TCS lead should be considered */
        if (StbIntv_bTCSSlwAvl != FALSE)
        {
            /* check for TCS lead error value from CAN and unplausible TCS lead torque*/
            bTCSMsgNpl = (bool)( (bTCSMsgNpl != FALSE) ||
                                 (Com_trqInrTCSLead == FRM_ERRVAL_S16) ||
                                 ( (StbIntv_bTCSIntv != FALSE) &&
                                   (Com_trqInrTCSLead < Com_trqInrTCSDCSDes) &&
                                   (Com_trqInrTCSLead != FRM_NEUTVAL_S16)
                                 )
                               );
        }


        /* --- check for TCS and DCS demand at same time ---------------------------------------- */
        if ( ( StbIntv_bTCSIntv ) &&
             ( StbIntv_bDCSIntv )
           )
        {
            /* set error flag for illegal demand in TCS/DCS status */
            /* The TCS error will not be reported if both the interventions(TCS, DCS) are active */
            bTCSMsgNpl = TRUE;
            bDCSMsgNpl = TRUE;
        }
    }
    else if (DSM_GetDscPermission(FId_ComESP01Def) && (Com_swtTCSDCSDef_C == COMCIL_SWTDEF_PREMFROZEN))
    {
        /* do nothing => freeze last values as long as there is no final CAN error */
    }
    else
    {
        /* set error values */
        StbIntv_bDCSIntv   = 0;
        StbIntv_bDCSNeutr  = 0;
        bDCSMsgNpl = 0;

        StbIntv_bTCSIntv   = 0;
        StbIntv_bTCSNeutr  = 0;
        bTCSMsgNpl = 0;
    }


    /* --- TCS/DCS error reporting -------------------------------------------------------------- */

    if (DSM_GetDscPermission(FId_ComESP01DefTmp))
    {
        /* clear the status bit for CAN error, because no CAN error is active */
        SrvB_ClrBit(StbIntv_stTCSMsgNpl_mp, STBINTV_STTCSMSGNPL_CANERR_BP);
        SrvB_ClrBit(StbIntv_stDCSMsgNpl_mp, STBINTV_STDCSMSGNPL_CANERR_BP);

        /* report the TCS Error (TCS error will not be reported incase DCS error is reported )*/
        (void)DSM_DebRepCheck(DFC_StbIntvTCSNpl
                       ,(((bTCSMsgNpl != FALSE)&&(bDCSMsgNpl == FALSE)) ? DSM_FAULT_PERCENT_100
                       : DSM_FAULT_PERCENT_00 )
                       ,0
                       ,(uint32)DT
                       );


        /* report the DCS error  */
        (void)DSM_DebRepCheck(DFC_StbIntvDCSNpl
                       ,(((bDCSMsgNpl != FALSE))? DSM_FAULT_PERCENT_100
                       : DSM_FAULT_PERCENT_00 )
                       ,0
                       ,(uint32)DT
                       );
    }
    else
    {
         /* set the status bit for CAN error */
        SrvB_SetBit(StbIntv_stTCSMsgNpl_mp, STBINTV_STTCSMSGNPL_CANERR_BP);
        SrvB_SetBit(StbIntv_stDCSMsgNpl_mp, STBINTV_STDCSMSGNPL_CANERR_BP);

        DSM_ResetDebounce(DFC_StbIntvTCSNpl);
        DSM_ResetDebounce(DFC_StbIntvDCSNpl);
    }


    /* Set the status bit for TCS MsgNpl, because following condition:                          */
    /*          1) TCS and DCS demand at same time                                              */
    /*          2) TCS error value from CAN                                                     */
    SrvB_PutBit(StbIntv_stTCSMsgNpl_mp,
                STBINTV_STTCSMSGNPL_NPLERR_BP,
                (bool)bTCSMsgNpl
               );

    /* Set the status bit for DCS MsgNpl, because following condition:                          */
    /*          1) TCS and DCS demand at same time                                              */
    /*          2) DCS error value from CAN                                                     */
    SrvB_PutBit(StbIntv_stDCSMsgNpl_mp,
                STBINTV_STDCSMSGNPL_NPLERR_BP,
                (bDCSMsgNpl != FALSE )
               );

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of ESP01 frame */
    (void)ComCIL_SetSignalQual((uint8)Com_swtTCSDCSDef_C,
                               &FId_ComESP01DefTmp,
                               &FId_ComESP01Def,
                               &DSQ_StbIntvTCS,
                               (bTCSMsgNpl != FALSE),
                               NULL);


    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of ESP01 frame */
    (void)ComCIL_SetSignalQual((uint8)Com_swtTCSDCSDef_C,
                               &FId_ComESP01DefTmp,
                               &FId_ComESP01Def,
                               &DSQ_StbIntvDCS,
                               (DSM_GetDscPermission(FId_ComDCSShOffIrv) == FALSE),
                               NULL);
}

/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_CalcTrqTCS_ESP01_inl
 * Function description : Calculates the TCS intervention torque.
 *
 * Input messages       : Name                  Description
 *                        StbIntv_bTCSNeutr     TCS status - Neutral Value received
 *                        Com_trqInrTCSDCSDes      TCS intervention torque from CAN
 *                        Com_trqInrTCSLead     TCS intervention lead torque from CAN
 *                        CoETS_trqUnFltLtd     low idle governor torque
 *                        RngMod_trqClthMin     friction torque + accessories torque
 *                        PT_trqLos             transmission torque loss
 *                        PT_rTrq               transmission ratio of power train
 *                        VehMot_rTrqDfftl      transmission ratio of differential
 *
 * Output messages      : Name                  Description
 *                        StbIntv_trqInrTCSDes  calculated desired TCS torque (inner torque)
 *                        StbIntv_trqTCSDes     calculated desired TCS torque (wheel torque)
 *                        StbIntv_trqInrTCSLead calculated desired TCS torque slow (wheel torque)
 *                        StbIntv_trqTCSLead    calculated desired TCS torque slow (wheel torque)
 *
 * Return value         : Name                  Description
 *                        void                  -
 ***************************************************************************************************
 */
static inline void BrkECU_StbIntv_CalcTrqTCS_ESP01_inl(void)
{
    bool bLeadNeutr;

    /* if there is no TCS intervention OR TCS neutral value received OR a TCS intervention error */
    /* => set TCS intervention torques to default value */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    if (!StbIntv_bTCSIntv || StbIntv_bTCSNeutr || !DSM_GetDscPermission(FId_ComTCSIntv))
    {
        /* set default values */
        StbIntv_trqInrTCSDes = TRQ_MAX;
        StbIntv_trqTCSDes = TRQPRPHIGH_MAX;
    }
    else
    {
        /* absolute inner torque */
        StbIntv_trqInrTCSDes = Com_trqInrTCSDCSDes;


        /* translate into high resolution wheel torque */
        StbIntv_trqTCSDes = ComCIL_TransCANTRQ2TRQHIGH( Com_trqInrTCSDCSDes,
                                                        COMCIL_INR2WHLHIGH,
                                                        TRQ_ZERO,
                                                        #if (TRQ_WOTRAINTV_SY == 0)
                                                            CoETS_trqUnFltLtd,
                                                        #else
                                                            TRQ_ZERO,
                                                        #endif
                                                        TRQLOSS,
                                                        PT_trqLos,
                                                        PT_rTrq,
                                                        VehMot_rTrqDfftl
                                                       );
    }


    /* if there is no TCS intervention OR a TCS intervention error OR neutral value received for */
    /* lead torque => set TCS lead intervention torques to default value */
    bLeadNeutr = (StbIntv_bTCSSlwAvl == FALSE) ? (Com_trqInrTCSDCSDes == FRM_NEUTVAL_S16) :
                                                 (Com_trqInrTCSLead == FRM_NEUTVAL_S16);

    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    if (!StbIntv_bTCSIntv || !DSM_GetDscPermission(FId_ComTCSIntv) || bLeadNeutr)
    {
        /* set default values */
        StbIntv_trqInrTCSLead = TRQ_MAX;
        StbIntv_trqTCSLead = TRQPRPHIGH_MAX;
    }
    else
    {
        /* if TCS lead should be used */
        if (StbIntv_bTCSSlwAvl != FALSE)
        {
            /* absolute inner TCS lead torque */
            StbIntv_trqInrTCSLead = Com_trqInrTCSLead;
        }
        else
        {
            /* use the desired value from CAN also as lead value */
            StbIntv_trqInrTCSLead = Com_trqInrTCSDCSDes;
        }

        #if (CMBTYP_SY == CMBTYP_GS)
        if (Com_swtTCSLeadOfs_C != FALSE)
        {
            /* use a offset for the lead path */
            StbIntv_trqInrTCSLead = SrvB_Add16( StbIntv_trqInrTCSLead,
                                                SrvX_IpoCurveS16( Epm_nEng,
                                                                  StbIntv_trqInrTCSLeadOfs_CUR)
                                              );
        }
        #endif

        /* translate TCS lead torque into high resolution wheel torque */
        StbIntv_trqTCSLead = ComCIL_TransCANTRQ2TRQHIGH( StbIntv_trqInrTCSLead,
                                                         COMCIL_INR2WHLHIGH,
                                                         TRQ_ZERO,
                                                         #if (TRQ_WOTRAINTV_SY == 0)
                                                             CoETS_trqUnFltLtd,
                                                         #else
                                                             TRQ_ZERO,
                                                         #endif
                                                         TRQLOSS,
                                                         PT_trqLos,
                                                         PT_rTrq,
                                                         VehMot_rTrqDfftl
                                                       );
    }
}


/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_CalcTrqDCS_ESP01_inl
 * Function description : Calculates the DCS intervention torque.
 *
 * Input messages       : Name                 Description
 *                        StbIntv_bDCSNeutr    DCS status - Neutral Value received
 *                        Com_trqInrTCSDCSDes     DCS intervention torque from CAN
 *                        CoETS_trqUnFltLtd    low idle governor torque
 *                        RngMod_trqClthMin    friction torque + accessories torque
 *                        PT_trqLos            transmission torque loss
 *                        PT_rTrq              transmission ratio of power train
 *                        VehMot_rTrqDfftl     transmission ratio of differential
 *
 * Output messages      : Name                 Description
 *                        StbIntv_trqDCSDes       calculated desired DCS torque (wheel torque)
 *                        StbIntv_trqClthDCSDes   calculated desired DCS torque (clutch torque)
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
static inline void BrkECU_StbIntv_CalcTrqDCS_ESP01_inl(void)
{
    /* if there is no DCS intervention OR DCS neutral value received OR a DCS intervention error */
    /* set DCS internvention torques to default value */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    if (!StbIntv_bDCSIntv || StbIntv_bDCSNeutr || !DSM_GetDscPermission(FId_ComDCSIntv))
    {
        /* set error value */
        StbIntv_trqClthDCSDes = TRQ_MIN;
        StbIntv_trqDCSDes = TRQPRPHIGH_MIN;
    }
    else
    {

        /* translate into clutch-input torque */
        StbIntv_trqClthDCSDes = ComCIL_TransCANTRQ2TRQ( Com_trqInrTCSDCSDes,
                                                        COMCIL_INR2CLTH,
                                                        TRQ_ZERO,
                                                        TRQ_ZERO,
                                                        TRQLOSS,
                                                        TRQ_ZERO,
                                                        TRANS_R_ONE,
                                                        TRANS_R_ONE
                                                      );

        /* translate into high resolution wheel torque */
        StbIntv_trqDCSDes = ComCIL_TransCANTRQ2TRQHIGH( Com_trqInrTCSDCSDes,
                                                        COMCIL_INR2WHLHIGH,
                                                        TRQ_ZERO,
                                                        #if (TRQ_WOTRAINTV_SY == 0)
                                                            CoETS_trqUnFltLtd,
                                                        #else
                                                            TRQ_ZERO,
                                                        #endif
                                                        TRQLOSS,
                                                        PT_trqLos,
                                                        PT_rTrq,
                                                        VehMot_rTrqDfftl
                                                      );
    }
}

/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_ESPErr
 * Function description : Report status of ESP system error.
 *
 * Input messages       : Name                 Description
 *                        Com_stBrk            status of brake
 *
 * Output messages      : Name                 Description
 *                        StbIntv_bESPErr      status of brake
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_StbIntv_ESPErr(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* set signal quality according to CAN error status */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_StbIntvESPErr,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status brake force amplifier available */
            StbIntv_bESPErr = SrvB_GetBit(Com_stBrk, COM_STBRK_ESPERR_BP);
            break;
        }

        /* signal quality is init */
        case COMCIL_QUAL_INIT:
        {
            StbIntv_bESPErr = 0;
            break;
        }

        /* signal quality is preliminary frozen or defect */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_ESPIntv
 * Function description : Report ESP intervention status.
 *
 * Input messages       : Name                      Description
 *                        Com_stBrk                 status of brake
 *
 * Output messages      : Name                      Description
 *                        StbIntv_bABSIntvActv      bit position for ABS
 *                        StbIntv_bDfftlLckIntvActv bit position for EDS intervention
 *                        StbIntv_bESPIntvActv      bit position for ESP intervention
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_StbIntv_ESPIntv(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* set signal quality according to CAN error status */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_StbIntvESP,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status of ABS */
            StbIntv_bABSIntvActv = SrvB_GetBit(Com_stBrk, COM_STBRK_ABS_BP);

            /* Status of EDS intervention */
            StbIntv_bDfftlLckIntvActv = SrvB_GetBit(Com_stBrk, COM_STBRK_EDS_BP);

            /* Status of ESP intervention */
            StbIntv_bESPIntvActv =  SrvB_GetBit(Com_stBrk, COM_STBRK_DEMBIT_BP);

            /* UPdating ASW message for TCS*/
            StbIntv_bTCSDeActv =  SrvB_GetBit(Com_stBrk, COM_STBRK_TCSDEACTV_BP);

            /* Status of ESP Getastet AUS*/
            StbIntv_bESPDeActv =  SrvB_GetBit(Com_stBrk, COM_STBRK_ESPDEACTV_BP);

            break; /* break for DSM_SIGNAL_OK */
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break; /* break for DSM_QUAL_PREMFROZEN */
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Status of ABS */
            StbIntv_bABSIntvActv = 0;

            /* Status of EDS intervention */
            StbIntv_bDfftlLckIntvActv = 0;

            /* Status of ESP intervention */
            StbIntv_bESPIntvActv = 0;

            /* Status of TCS */
            StbIntv_bTCSDeActv =  0;

            /* Status of ESP Getastet AUS*/
            StbIntv_bESPDeActv =  0;

            break; /* break for COMCIL_QUAL_DEFAULT */
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : BrkECU_StbIntv_VehV
 * Function description : Get vehicle velocity for ASW from BRK1(v4.x) frame or ESP01(v6.x) frame.
 *
 * Input messages       : Name                 Description
 *                        Com_vVeh             vehicle velocity
 *
 * Output messages      : Name                 Description
 *                        StbIntv_vVeh            vehicle velocity
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_StbIntv_VehV(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of Brk frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_StbIntvVVeh,
                                        (bool)(Com_vVeh == FRM_ERRVAL_S16),
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set status of Brake */
            StbIntv_vVeh = Com_vVeh;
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
            StbIntv_vVeh = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
