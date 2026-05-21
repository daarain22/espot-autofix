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
#include "gwecu_trlr_inf.h"
#include "gwecu_trlr_priv.h"


/*
***************************************************************************************************
* Variables
***************************************************************************************************
*/

__PRAGMA_USE__comcil__50ms_1s__RAM__x8__START

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
static uint8 dTRLR1MsgCntOld; /* To get the previous value of the message counter */
static uint8 dTRLR1PrdCnt;    /* Period counter to count the reception of same frames */
#endif

__PRAGMA_USE__comcil__50ms_1s__RAM__x8__END

/**
 ***************************************************************************************************
 * GWECU_Trlr_Proc_Ini.
 *
 * Init process for GWECU_Trlr.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso  DSM_RepSignalQuality
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Trlr_Proc_Ini(void)
{
    /* Initialize the ASW messages */
    /* Trlr_bBrkLghtECD = FALSE;   */
    /* Trlr_bPrs        = FALSE;   */
    /* Trlr_bBrkLghtDef = FALSE;   */

    /* Initialize the signal qualities */
    ComCIL_InitSignalQuality(DSQ_Trlr);


#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    /* Initialise satatic variables */
    dTRLR1MsgCntOld = Com_dTRLR1MsgCnt;

    /* If Frame is deactivated, mark all the DFCs as tested */
    if((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP)) == FALSE)
    {
        DSM_RepCheck( DFC_ComTRLR1TO,
                      DSM_FAULT_PERCENT_00,
                      DSM_TST_READY,
                      DSM_DEBOUNCE_PERCENT_00,
                      0
                    );

        DSM_RepCheck( DFC_ComTRLR1CNT,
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

        DSM_RepCheck( DFC_TrlrBrkECD,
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
 * GWECU_Trlr_Proc.
 *
 * This process takes care of updating the messages for ASW with the messages from TRLR_01 frame.
 * Signal qualities are set to DEFAULT states if none of the frames mentioned are enabled, which is
 * already done in the initialisation stage.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso  ComCIL_GetFrmEna
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Trlr_Proc(void)
{

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)

    /*===========================================================================================*/
    /* --- Functions for TRLR_01 frame signals ------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if TRLR_01 frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TRLR01_BP)) != FALSE )
    {
        /* Update the ASW messages for Trailer status */
        GWECU_Trlr_TrlrSt(COM_RXFRM_TRLR01_BP, FId_ComTRLR01DefTmp,FId_ComTRLR01Def);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }
#endif

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
    /*===========================================================================================*/
    /* --- Functions for GW1 frame signals -------------------------------------------------   */
    /*===========================================================================================*/
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP))!= FALSE)
    {
        /* TRLR1 frame error monitoring status recieved over GW1 frame  */
        GWECU_Trlr_FrmErrMon_inl();
        /* Update the ASW for break light status */
        GWECU_Trlr_TrlrSt(COM_RXFRM_GW1_BP, FId_ComTRLR1DefTmp,FId_ComTRLR1Def);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }
#endif
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * GWECU_Trlr_TrlrSt.
 *
 * The function checks the TRLR01 frame for prelimnary and final errors and updates the signal
 * quality DSQ_st.DSQ_Trlr with corresponding values. Based on the signal quality, the ASW messages
 * are updated with Com messages.
 *
 * \param   uint8, DSM_FIdType, DSM_FIdType
 * \arg     FrmBitIdx, FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual  SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Trlr_TrlrSt(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Check if there is any preliminary or final error (TO, DLC, CNT) for TRLR01 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_Trlr,
                                        FALSE,
                                        NULL);

    /* Set the ASW messages depending on signal quality */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            if (FrmBitIdx == COM_RXFRM_TRLR01_BP)
            {
                /* Update the ASW message for the status of Brake light by ECD (Com_stTrlr.0) */
                Trlr_bBrkLghtECD = SrvB_GetBit(Com_stTrlr, COM_STTRLR_BRKLGHTECD_BP);
            }

            /* Update the ASW message for the status Trailer recognized (Com_stTrlr.1) */
            Trlr_bPrs = SrvB_GetBit(Com_stTrlr, COM_STTRLR_PRS_BP);

            /* Update the ASW message for the status of Trailer brake light faulty (Com_stTrlr.2) */
            Trlr_bBrkLghtDef = SrvB_GetBit(Com_stTrlr, COM_STTRLR_BRKLGHTDEF_BP);

            break;
        }

        /* Signal quality is preliminary frozen - Freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Freeze the ASW messages - Do Nothing */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            Trlr_bBrkLghtECD = FALSE;
            /* Trlr_bPrs, Trlr_bBrkLghtDef is freezed - No default value update for this message */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * GWECU_Trlr_FrmErrMon_inl
 * This function is used for monitoring the CAN frame errors for TRLR1 frame
 * If there is any type of CAN error(TO, DLC, CNT), the GateWay ECU sends this information over GW1
 * frame. This information from GW1 is used to monitor the frame errors of the TRLR1 frames.
 * The Error(TO, DLC, CNT) status detected here will be used to set the ASW messages
 * Trlr_bPrs, Trlr_bBrkLghtDef
 * \param
 * \arg
 * \return
 * \retval
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_Trlr_FrmErrMon_inl(void)
{
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    uint8 ctrdif_u8; /* varible to find the difference between the present and previous MsgCnt*/

    /* Check if any frame errors are present in GW1 frame */
    if (DSM_GetDscPermission(FId_ComGW1DefTmp) != FALSE)
    {
        if ((SrvB_GetBit(Com_stTrlr, COM_STTRLR_PRS_BP)) && (BasSvrAppl_swtCodTrlCtl == 0x01) )
        {
            /* Perform the TimeOut monitoring for TRLR1 frames */
            DSM_DebRepCheck( DFC_ComTRLR1TO
                            ,((SrvB_GetBit(Com_stTrlr, COM_STTRLR_TRLRTO_BP)) ?
                            DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                            ,0
                            ,DT
                           );

            /* Monitoring for the Message counter errors for TRLR1 Message */
            /* Library function should not be used here. Library function limits the negative value to
               Zero. and this would mean that we have recieved same frame, which increases the period
               counter value */
            ctrdif_u8 = ((uint8)(Com_dTRLR1MsgCnt - dTRLR1MsgCntOld)) & (uint8)(0xF);

            /* Check the difference between the new and the old value */
            if(ctrdif_u8 == 0x00)
            {
                /* New value is same as the old value, increment the error
                   counter and limit it to 0xFE */
                if (dTRLR1PrdCnt < 0xFE)
                {
                    dTRLR1PrdCnt++;
                }
            }
            else
            {
                dTRLR1PrdCnt = 0x00;
            }
            /* Set the error if same message counter value is received for
               configured min value of times or when the difference is greater
               than the configured max value */
            if ((dTRLR1PrdCnt >= Com_dTRLR1MaxPer_C) || (ctrdif_u8 >= Com_dTRLR1MaxDiff_C))
            {
                /* Report Message counter error for TRLR1 frame */
                DSM_DebRepCheck( DFC_ComTRLR1CNT
                                 ,DSM_CHECK_RESULT_DEF
                                 ,0
                                 ,DT
                               );
            }
            else
            {
                /* Reset DSM error */
                 DSM_DebRepCheck( DFC_ComTRLR1CNT
                                  ,DSM_CHECK_RESULT_OK
                                  ,0
                                  ,DT
                                 );
            }
            /* Reporting of ECD ILM non-plausibility error */
            if ((CoVMD_swtCCSel == COVMD_CRCTL) && SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE))
            {
                /* Perform ECD ILM non-plausibility test */
                DSM_DebRepCheck( DFC_TrlrBrkECD
                                ,((SrvB_GetBit(Com_stTrlr, COM_STTRLR_ECDNPL_BP)) ?
                                DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                                ,0
                                ,DT
                               );
            }
            else
            {
                DSM_ResetDebounce(DFC_TrlrBrkECD);

            }
            /* update the static variable */
            dTRLR1MsgCntOld = Com_dTRLR1MsgCnt;
            /* update the period counter measurement point */
            Com_dTRLR1PrdCnt_mp = dTRLR1PrdCnt;
        }
        else
        {
            DSM_ResetDebounce(DFC_ComTRLR1TO);
            DSM_ResetDebounce(DFC_ComTRLR1CNT);
            DSM_ResetDebounce(DFC_TrlrBrkECD);

            /*Set the tested flag for DFC_ComTRLR1TO */
            ComCIL_SetTstFlag(&DFC_ComTRLR1TO);
            /*Set the tested flag for DFC_ComTRLR1CNT */
            ComCIL_SetTstFlag(&DFC_ComTRLR1CNT);
            /*Set the tested flag for DFC_TrlrBrkECD */
            ComCIL_SetTstFlag(&DFC_TrlrBrkECD);
        }
    }
    else
    {
        /* Reset the error debouncing in case of GW1 frame errors */
        DSM_ResetDebounce(DFC_ComTRLR1TO);
        DSM_ResetDebounce(DFC_ComTRLR1CNT);
        DSM_ResetDebounce(DFC_TrlrBrkECD);
    }
#endif
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


