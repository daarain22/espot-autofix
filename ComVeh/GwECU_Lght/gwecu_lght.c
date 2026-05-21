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
#include "gwecu_lght_inf.h"
/* private module interface */
#include "gwecu_lght_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__comcil__50ms_1s__RAM__x8__START

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
static uint8 dLghtRrMsgCntOld; /* To get the previous value of the message counter */
static uint8 dLghtRrPrdCnt;    /* Period counter to count the reception of same frames */
#endif
__PRAGMA_USE__comcil__50ms_1s__RAM__x8__END



/**
 ***************************************************************************************************
 * GWECU_lght_Proc_ini.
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

void GWECU_Lght_Proc_Ini(void)
{
    /* Initialise ASW messaqe for the status of brake light activation by ECD intervention  */
    /* Lght_bBrkECD = 0 ; */
    /*Initialise ASW message for the error status of rear brake light */
    /*Lght_bBrkRrMid  = 0;*/
    /*Lght_bBrkRrLeft = 0;*/
    /*Lght_bBrkRrRht  = 0;*/
    /*Lght_bBrkECDRed = 0;*/

    /* Initialize the signal qualities */
    ComCIL_InitSignalQuality(DSQ_LghtRr);
    ComCIL_InitSignalQuality(DSQ_LghtGearRvs);

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    dLghtRrMsgCntOld = Com_dLghtRrMsgCnt;
    /* dLghtRrPrdCnt    = 0;*/

    /* If Frame is deactivated, mark all the DFCs as tested */
    if((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP)) == FALSE)
    {
        DSM_RepCheck( DFC_ComLghtRrTO,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );

        DSM_RepCheck( DFC_ComLghtRrCNT,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );

        DSM_RepCheck( DFC_ComLght2TO,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );

        DSM_RepCheck( DFC_ComLght1BCM101TO,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );
    }
    if ((CoVMD_swtCCSel != COVMD_CRCTL)
        || (SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE) == FALSE)
        || ((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP)) == FALSE))
    {

        DSM_RepCheck( DFC_LghtBrkECD,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );
    }

#elif ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)

    /* If frames are deactivated, mark DFC as tested */
    if ((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW05_BP)) == FALSE)
    {
        DSM_RepCheck( DFC_ComLght1BCM101TO,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );
    }

#endif
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * GWECU_Lght_Proc
 * This is a 100msec process, which updates the ASW messages with the messages received from Gwecu
 * based on the signal qualities and activation/deactivation of frames.
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso  ComCIL_GetFrmEna,DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Lght_Proc(void)
{

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    /* check if LH01 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_LH01_BP))!= FALSE)
    {
        GWECU_Lght_BrkLghtRr(COM_RXFRM_LH01_BP, FId_ComLH01DefTmp, FId_ComLH01Def);
    }

    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW05_BP))!= FALSE)
    {
        /* BCM1_01 frame error monitoring */
        GWECU_Lght_FrmErrMon_inl();
        /* Update ASW for gear reverse switch */
        GWECU_Lght_GearRvs(COM_RXFRM_GW05_BP, FId_ComLghtBCM101DefTmp, FId_ComLghtBCM101Def);
    }

    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP05_BP))!= FALSE)
    {
       /* Update Lght_bBrkECDRed */
       GWECU_Lght_BrkECDRed();
    }

#endif

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP))!= FALSE)
    {
        /* LH,LH1,LH2,LH3 frame error monitoring */
        GWECU_Lght_FrmErrMon_inl();
        /* Update the ASW for Brake light status */
        GWECU_Lght_BrkLghtRr(COM_RXFRM_GW1_BP, FId_ComLghtDefTmp,FId_ComLghtDef);
        /* Update ASW for gear reverse switch */
        GWECU_Lght_GearRvs(COM_RXFRM_GW1_BP, FId_ComLghtBCM101DefTmp, FId_ComLghtBCM101Def);
    }
    else
    {
        /* Nothing to do */
    }
#endif

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * GWECU_Lght_BrkLghtRr
 * This function is used to update the ASW messages with COM messages of LH_01 frame based
 * on the signal quality DSQ_st.DSQ_LghtRr. If there is any type of CAN error(TO, DLC, CNT)present
 * then ASW is not being updated by COM messages hence it has the last valid value.
 * \param   uint8, DSM_FIdType, DSM_FIdType
 * \arg     FrmBitIdx, FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, SrvB_PutBit, SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Lght_BrkLghtRr(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{

    uint8 stSigQual;

    /* Examine if there is a CAN error (TO, DLC, CNT)  */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_LghtRr,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            if (FrmBitIdx == COM_RXFRM_LH01_BP)
            {
                /*ASW messaqe for the status of brake light activation by ECD intervention  */
                Lght_bBrkECD = SrvB_GetBit(Com_stBrkECD, COM_STBRKECD_INTV_BP);
            }

            /*ASW message for the error status of middle brake light */
            Lght_bBrkRrMid = SrvB_GetBit(Com_stBrkLghtRr, COM_STBRKLGHTRR_MID_BP);

            /*ASW message for the error status of rear left  brake light */
            Lght_bBrkRrLeft = SrvB_GetBit(Com_stBrkLghtRr, COM_STBRKLGHTRR_LEFT_BP);

             /*ASW message for the error status of rear right  brake light */
            Lght_bBrkRrRht = SrvB_GetBit(Com_stBrkLghtRr, COM_STBRKLGHTRR_RHT_BP);
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect value */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * GWECU_Lght_GearRvs
 * This function is used to update the ASW messages with COM messages of GW1 or GW05 frame based
 * on the signal quality DSQ_st.DSQ_LghtGearRvs. If there is any type of CAN error(TO, DLC, CNT)
 * present then ASW is not being updated by COM messages hence it has the last valid value.
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, SrvB_PutBit, SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Lght_GearRvs(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{

    uint8 stSigQual;

    /* Examine if there is a CAN error (TO, DLC, CNT)  */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_LghtGearRvs,
                                        FALSE,
                                        NULL);


    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Lght_bGearRvs = Com_stGearRvs;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect value */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * GWECU_Lght_FrmErrMon_inl
 * This function is used for monitoring the CAN frame errors for Licht_hinten/Licht 1/Licht2/Licht3
 * frames or from BCM1_01 frame.
 * If there is any type of CAN error(TO, DLC, CNT) the GateWay ECU sends this information over GW1
 * or GW05 frame.
 * This information from GW1 is used to monitor the frame errors of the breaklight frames.
 * The information from GW1 or GW05 is used to monitor the frame errors of the gear reverse bit.
 * The Error(TO, DLC, CNT) status detected here will be used to set the ASW messages
 * Lght_bBrkRrMid, Lght_bBrkRrLeft, Lght_bBrkRrRht, Lght_bGearRvs
 * \param
 * \arg
 * \return
 * \retval
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Lght_FrmErrMon_inl()
{
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    uint8 ctrdif_u8; /* varible to find the difference between the present and previous MsgCnt*/

    /* Check if any frame errors are present in GW1 frame */
    if (DSM_GetDscPermission(FId_ComGW1DefTmp) != FALSE)
    {

        /* Perform the TimeOut monitoring for Licht_hinten/Licht3 frames */
        DSM_DebRepCheck( DFC_ComLghtRrTO
                        ,((SrvB_GetBit(Com_stLghtTOut, COM_STLGHT_LH3TO_BP)) ?
                        DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                        ,0
                        ,DT
                       );

        /* Monitoring for the Message counter errors for Licht_hinten Message */
        /* Library function should not be used here. Library function limits the negative value to
           Zero. and this would mean that we have recieved same frame, which increases the period
           counter value */
        ctrdif_u8 = ((uint8)(Com_dLghtRrMsgCnt - dLghtRrMsgCntOld)) & (uint8)(0xF);

        /* Check the difference between the new and the old value */
        if(ctrdif_u8 == 0x00)
        {
            /* New value is same as the old value, increment the error
               counter and limit it to 0xFE */
            if (dLghtRrPrdCnt < 0xFE)
            {
                dLghtRrPrdCnt++;
            }
        }
        else
        {
            dLghtRrPrdCnt = 0x00;
        }
        /* Set the error if same message counter value is received for
           configured min value of times or when the difference is greater
           than the configured max value */
        if ((dLghtRrPrdCnt >= Com_dLghtRrMaxPer_C) || (ctrdif_u8 >= Com_dLghtRrMaxDiff_C))
        {
            /* Report Message counter error for Licht_hinten frame */
            DSM_DebRepCheck( DFC_ComLghtRrCNT
                             ,DSM_CHECK_RESULT_DEF
                             ,0
                             ,DT
                           );
        }
        else
        {
            /* Reset DSM error */
             DSM_DebRepCheck( DFC_ComLghtRrCNT
                              ,DSM_CHECK_RESULT_OK
                              ,0
                              ,DT
                             );
        }

        /* Perform the TimeOut monitoring for Licht1 */
        DSM_DebRepCheck( DFC_ComLght1BCM101TO
                        ,((SrvB_GetBit(Com_stLghtTOut, COM_STLGHT_LH1TO_BP)) ?
                        DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                        ,0
                        ,DT
                       );

        /* Perform the TimeOut monitoring for Licht2 */
        DSM_DebRepCheck( DFC_ComLght2TO
                        ,((SrvB_GetBit(Com_stLghtTOut, COM_STLGHT_LH2TO_BP)) ?
                        DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                        ,0
                        ,DT
                       );

        /* Reporting of ECD ILM non-plausibility error */
        if ((CoVMD_swtCCSel == COVMD_CRCTL) && SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE))
        {
            /* Perform ECD ILM non-plausibility test */
            DSM_DebRepCheck( DFC_LghtBrkECD
                            ,((SrvB_GetBit(Com_stBrkECD, COM_STBRKECD_NPL_BP)) ?
                            DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                            ,0
                            ,DT
                           );
        }
        else
        {
            DSM_ResetDebounce(DFC_LghtBrkECD);
        }

        /* update the static variable */
        dLghtRrMsgCntOld = Com_dLghtRrMsgCnt;
        /* update the period counter measurement point */
        Com_dLghtRrPrdCnt_mp = dLghtRrPrdCnt;
    }
    else
    {
        /* Reset the error debouncing in case of GW1 frame errors */
        DSM_ResetDebounce(DFC_ComLghtRrTO);
        DSM_ResetDebounce(DFC_ComLght1BCM101TO);
        DSM_ResetDebounce(DFC_ComLght2TO);
        DSM_ResetDebounce(DFC_LghtBrkECD);
        DSM_ResetDebounce(DFC_ComLghtRrCNT);
    }

#elif ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)

    /* Check if any frame errors are present in GW05 frame */
    if (DSM_GetDscPermission(FId_ComGW05DefTmp) != FALSE)
    {
        /* Perform the TimeOut monitoring for BCM1_01 */
        DSM_DebRepCheck( DFC_ComLght1BCM101TO
                        ,((SrvB_GetBit(Com_stRtdFrmTO, COM_RTDFRMTO_BCM101_BP)) ?
                        DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                        ,0
                        ,DT
                       );
    }
    else
    {
       /* Reset the error debouncing in case of GW05 frame errors */
       DSM_ResetDebounce(DFC_ComLght1BCM101TO);
    }

#endif
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * GWECU_Lght_BrkECDRed
 * This function is used to update the ASW messages with COM messages of ESP_05 frame based
 * on the signal quality DSQ_st.DSQ_LghtBrkECDRed. If there is any type of CAN error(TO, DLC, CNT)present
 * then ASW is not being updated by COM messages hence it has the last valid value.
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, SrvB_PutBit, SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
void GWECU_Lght_BrkECDRed(void)
{
    uint8 stSigQual;

    /* Examine if there is a CAN error (TO, DLC, CNT)  */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESP05_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComESP05DefTmp,
                                        &FId_ComESP05Def,
                                        &DSQ_LghtBrkECDRed,
                                        FALSE,
                                        NULL);


    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
               /*ASW message for the status of brake light via ECD */
               Lght_bBrkECDRed = SrvB_GetBit(Com_stECDBrkLght, COM_STECDBRKLGHT_BP);
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect value */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}
#endif /* COM_STCANVERMSK_V6 */
__PRAGMA_USE__CODE__comcil__LowSpeed__END



