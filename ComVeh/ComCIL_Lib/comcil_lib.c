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
#include "comcil_lib_inf.h"


/*
 ***************************************************************************************************
 * Function Name        : ComCIL_TransCANTRQ2TRQ
 * Function description : Translates torque values from the CAN into inner, clutch-input or
 *                        wheel-torque.
 *
 * Input parameters     : Name                 Description
 *                        trqVal_s16           torque value from CAN to be translated
 *                        dCalcMode_u8         calculation mode
 *                        trqMax_u16           maximum calibrated torque (MDI)
 *                        trqUnFltLtd_s16      low idle governor torque
 *                        trqCnvInr_s16        friction torque + accessories torque
 *                        trqLos_s16           transmission torque loss
 *                        rTrq_s16             transmission ratio of power train
 *                        rTrqDfftl_s16        transmission ratio of differential
 *
 * Return value         : Name                 Description
 *                        trqVal_s16           inner or clutch-output or wheel torque value
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

sint16 ComCIL_TransCANTRQ2TRQ( sint16 trqVal_s16,
                               const uint8  dCalcMode_u8,
                               const uint16 trqMax_u16,
                               const sint16 trqUnFltLtd_s16,
                               const sint16 trqCnvInr_s16,
                               const sint16 trqLos_s16,
                               const sint16 rTrq_s16,
                               const sint16 rTrqDfftl_s16
                             )
{
    /* If input value is percentage value translate to absolute value */
    if ( (dCalcMode_u8 == COMCIL_REL2INR)  ||
         (dCalcMode_u8 == COMCIL_REL2CLTH) ||
         (dCalcMode_u8 == COMCIL_REL2WHL)
       )
    {
        /* multiply with torque max and devide by value for 100% */
        trqVal_s16 = (sint16)SrvB_MulDiv16(trqVal_s16,
                                           (sint32)trqMax_u16,
                                           NORM_TRQ2PRC_CAN
                                          );
    }

    /* Translation into inner torque */
    if ( (dCalcMode_u8 == COMCIL_REL2CLTH) ||
         (dCalcMode_u8 == COMCIL_REL2WHL)  ||
         (dCalcMode_u8 == COMCIL_INR2CLTH) ||
         (dCalcMode_u8 == COMCIL_INR2WHL)
       )
    {
        #if (HEVTYP_SY == 0)
        {
            /* subtract LowIdle governor torque */
            trqVal_s16 = (sint16)SrvB_Sub16(trqVal_s16,trqUnFltLtd_s16);

            /* limit to positiv values */
            trqVal_s16 = SrvB_Max(trqVal_s16, TRQ_ZERO);

            /* subtract engine torque loss + accessories */
            trqVal_s16 = (sint16)SrvB_Add16(trqVal_s16, trqCnvInr_s16);
        }
        #else
        {
            /* modification because of new current torque coordination */
            trqVal_s16 = (sint16)SrvB_Sub16(trqVal_s16, trqCnvInr_s16);

            /* To remove Compiler warning  */
            PARAM_UNUSED(trqUnFltLtd_s16);


        }
        #endif
    }

    /* translation into wheel torque */
    if ( (dCalcMode_u8 == COMCIL_REL2WHL)  ||
         (dCalcMode_u8 == COMCIL_INR2WHL)
       )
    {
        /* subtract PT torque loss */
        trqVal_s16 = (sint16)SrvB_Sub16(trqVal_s16, trqLos_s16);

        /* multiply with transmission ratio of power train */
        trqVal_s16 = (sint16)SrvB_MulDiv16(trqVal_s16, rTrq_s16, NORM_TRQ2TRQPRP);

        /* multiply with transmission ratio of differential */
        trqVal_s16 = (sint16)SrvB_MulDiv16(trqVal_s16, rTrqDfftl_s16, TRANS_R_RES_REV);
    }

    /* return local value */
    return trqVal_s16 ;
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END



/*
 ***************************************************************************************************
 * Function Name        : ComCIL_TransCANTRQ2TRQHIGH
 * Function description : Translates torque values from the CAN into high resolution wheel-torque.
 *
 * Input parameters     : Name                 Description
 *                        trqVal_s16           torque value from CAN to be translated
 *                        dCalcMode_u8         calculation mode
 *                        dCoordinator_u8      current/desired torque coordinator selection
 *                        trqMax_u16           maximum calibrated torque (MDI)
 *                        trqUnFltLtd_s16      low idle governor torque
 *                        trqCnvInr_s16        friction torque + accessories torque
 *                        trqLos_s16           torque loss
 *                        rTrq_s16             transmission ratio of power train
 *                        rTrqDffTl_s16        transmission ratio of differential
 *
 * Return value         : Name                 Description
 *                        trqPrpVal_s32        inner or clutch-output or wheel torque value
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

sint32 ComCIL_TransCANTRQ2TRQHIGH( sint16 trqVal_s16,
                                   const uint8  dCalcMode_u8,
                                   const uint16 trqMax_u16,
                                   const sint16 trqUnFltLtd_s16,
                                   const sint16 trqCnvInr_s16,
                                   const sint16 trqLos_s16,
                                   const sint16 rTrq_s16,
                                   const sint16 rTrqDffl_s16
                                 )
{

    sint32 trqPrpVal_s32; /* Output Local Variable */

    /* Check Calculation Mode */
    switch(dCalcMode_u8)
    {
        case COMCIL_REL2WHLHIGH:
        {
            /* multiply with torque max and devide by value for 100% */
            trqVal_s16 = (sint16) SrvB_MulDiv16(trqVal_s16,
                                                (sint32)trqMax_u16,
                                                NORM_TRQ2PRC_CAN
                                                );
            /* MISRA RULE 61 VIOLATION: No break used inorder to reuse the common set of */
            /* calculations in both modes */
        }
        case COMCIL_INR2WHLHIGH:
        {
            #if (HEVTYP_SY == 0)
            {
                /* subtract LowIdle governor torque */
                trqVal_s16 = (sint16)SrvB_Sub16(trqVal_s16, trqUnFltLtd_s16);

                /* limit to positiv values */
                trqVal_s16 = SrvB_Max(trqVal_s16, TRQ_ZERO);

                /* subtract torque loss */
                trqVal_s16 = (sint16)SrvB_Add16(trqVal_s16, trqCnvInr_s16);
            }
            #else
            {
                /* modification because of new current torque coordination */
                trqVal_s16 = (sint16)SrvB_Sub16(trqVal_s16, trqCnvInr_s16);

                /* To remove Compiler warning  */
                PARAM_UNUSED(trqUnFltLtd_s16);

            }
            #endif

            /* subtract PT torque loss */
            trqVal_s16 = (sint16)SrvB_Sub16(trqVal_s16, trqLos_s16);

            /* multiply the Inner Torque with the Gearbox Transmission Ratio */
            trqPrpVal_s32 = SrvB_Mul32((sint32)trqVal_s16, (sint32)rTrq_s16);

            /* multiply the Inner Torque with the Differential Transmission Ratio */
            trqPrpVal_s32 = SrvB_Mul32((sint32)trqPrpVal_s32, (sint32)rTrqDffl_s16);

            /* divide the product of above multiplication with the conversion factor */
            trqPrpVal_s32 = SrvB_Div32(trqPrpVal_s32, NORM_TRQ2TRQPRPHIGH);
            trqPrpVal_s32 = SrvB_Div32(trqPrpVal_s32, TRANS_R_RES_REV);

            /* limit the Propulsion Torque to Maximum or Minimum Propulsion Torque */
            trqPrpVal_s32 = (sint32)SrvB_Limit(trqPrpVal_s32, TRQPRPHIGH_MIN, TRQPRPHIGH_MAX);

            break;
        }
        default:
        {
            /* Assign the zero value as result */
            trqPrpVal_s32 = TRQPRPHIGH_ZERO;

            break;
        }
    }

    /* return local value */
    return trqPrpVal_s32 ;
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_RepSignalQuality
 * Reports signal quality depending on CAN and signal errors.
 *
 * \param    FrmBitIdx_u8       enable bit position of CAN frame which supplys the CAN signal
 * \param    stTDiagStart_b     CAN error fadeout status (FALSE: fadeout inactv; TRUE: fadeout actv.)
 * \param    FIdFrz_ps          pointer to FId to freeze signal
 * \param    FIdDfl_ps          pointer to FId to set signal to default value
 * \param    DSQ_ps             pointer to DSQ to be reported
 * \param    stSigErr_b         signal error condition
 * \param    DFCErrPat_ps       pointer to DFC which gets reported in case of signal error condition
 * \return   uint8              value of reported signal quality
 * \seealso
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

uint8 ComCIL_RepSignalQuality(uint8 FrmBitIdx_u8,
                              bool stTDiagStart_b,
                              const DSM_FIdType *FIdFrz_ps,
                              const DSM_FIdType *FIdDfl_ps,
                              const DSM_DSQType *DSQ_ps,
                              bool stSigErr_b,
                              const DSM_DFCType *DFCErrPat_ps )
{
    return (ComCIL_RepSignalQualityEx(FrmBitIdx_u8,
                                      stTDiagStart_b,
                                      DSM_GetDscPermission(*FIdFrz_ps),
                                      DSM_GetDscPermission(*FIdDfl_ps),
                                      DSQ_ps,
                                      stSigErr_b,
                                      DFCErrPat_ps) );
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_RepSignalQualityEx
 * Reports signal quality depending on CAN and signal errors (Extended interface).
 *
 * \param    FrmBitIdx_u8       enable bit position of CAN frame which supplys the CAN signal
 * \param    stTDiagStart_b     CAN error fadeout status (FALSE: fadeout inactv; TRUE: fadeout actv.)
 * \param    stNoFrzVal         no signal freeze condition (i.e. no preliminary error)
 * \param    stNoDflVal         no default value condition (i.e. no final error)
 * \param    DSQ_ps             pointer to DSQ to be reported
 * \param    stSigErr_b         signal error condition
 * \param    DFCErrPat_ps       pointer to DFC which gets reported in case of signal error condition
 * \return   uint8              value of reported signal quality
 * \seealso
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

uint8 ComCIL_RepSignalQualityEx(uint8 FrmBitIdx_u8,
                                bool stTDiagStart_b,
                                bool  stNoFrzVal,
                                bool  stNoDflVal,
                                const DSM_DSQType *DSQ_ps,
                                bool  stSigErr_b,
                                const DSM_DFCType *DFCErrPat_ps )
{
    uint8 stDFC_u8 = 0;
    uint8 stSigQual_u8;
    bool stRxOnce_b;

    /* get Rx once status */
    stRxOnce_b = ComCIL_GetFrmRxOnce(FrmBitIdx_u8);

    /* frame never received AND TDiagStart active */
    if ( (stRxOnce_b == FALSE) && (stTDiagStart_b != FALSE) )
    {
        stSigQual_u8 = COMCIL_QUAL_INIT;
    }
    /* frame received at least once OR fadeout condition not active */
    else
    {
        /* error condition check allowed */
        if (stNoFrzVal != FALSE)
        {
            /* check if DFC is present */
            if (DFCErrPat_ps != NULL)
            {
                /* report error condtiton to DSM */
                stDFC_u8 = DSM_DebRepCheck( *DFCErrPat_ps
                                          , (stSigErr_b != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                          , 0
                                          , (uint32)DT);
            }
            else
            {
               /* do not report error but indicate that error condition is active */
               SrvB_PutBit(stDFC_u8, DSM_ST_DEB_DEFECT_BIT, stSigErr_b);
            }
        }
        else
        {
            /* an error with higher priority occured => reset the DFC */
            if (DFCErrPat_ps != NULL)
            {
                DSM_ResetDebounce(*DFCErrPat_ps);
            }
            else
            {
                /* no DFC present => do nothing */
            }
        }


        /* no final error active */
        if ( (stNoDflVal != FALSE) &&
             (SrvB_GetBit(stDFC_u8, DSM_ST_DEB_DEFECT_BIT) == FALSE) &&
             (SrvB_GetBit(stDFC_u8, DSM_ST_DEB_PRELIM_HEAL_BIT) == FALSE) )
        {
            /* no preliminary error active */
            if ( (stNoFrzVal != FALSE) &&
                 (SrvB_GetBit(stDFC_u8, DSM_ST_DEB_PRELIM_DEF_BIT) == FALSE) )
            {
                stSigQual_u8 = COMCIL_QUAL_OK;
            }
            else
            {
                stSigQual_u8 = COMCIL_QUAL_PREMFROZEN;
            }
        }
        else
        {
            stSigQual_u8 = COMCIL_QUAL_DEFAULT;
        }
    }

    DSM_RepSignalQuality(*DSQ_ps, stSigQual_u8);

    return(stSigQual_u8);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : ComCIL_SetSignalQual
 * Function description : Sets the signal quality in dependence of FIDs.
 *
 * Input parameters     : Name                 Description
 *                        swtDef_u8            selection of error reaction (preliminary/final error)
 *                        FIdFrz_ps            FId for preliminary error
 *                        FIdDfl_ps            FId for final error
 *                        DSQ_ps               signal qualitiy
 *                        stErrPat_b           status of error pattern
 *                                             or not plausibile value
 *                        DFC_ps               DFC
 *
 * Return value         : Name                 Description
 *                        stSigQual_u8         status of DSQ
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

uint8 ComCIL_SetSignalQual(uint8 swtDef_u8,
                           const DSM_FIdType *FIdFrz_ps,
                           const DSM_FIdType *FIdDfl_ps,
                           const DSM_DSQType *DSQ_ps,
                           bool stErrPat_b,
                           const DSM_DFCType *DFCErrPat_ps )
{
    return (ComCIL_SetSignalQual2(swtDef_u8,
                                  DSM_GetDscPermission(*FIdFrz_ps),
                                  DSM_GetDscPermission(*FIdDfl_ps),
                                  DSQ_ps,
                                  stErrPat_b,
                                  DFCErrPat_ps) );
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_SetSignalQual2
 * Sets the signal quality in dependence of error status.
 *
 * \param    uint8, bool, bool, DSM_DSQType, bool, DSM_DFCType
 * \arg      swtDef_u8, stNoFrzVal, stNoDflVal, DSQ_ps, stErrPat_b, DFC_ps
 * \return   void
 * \retval   stSigQual_u8
 * \seealso  None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

uint8 ComCIL_SetSignalQual2(uint8 swtDef_u8,
                            bool  stNoFrzVal,
                            bool  stNoDflVal,
                            const DSM_DSQType *DSQ_ps,
                            bool  stErrPat_b,
                            const DSM_DFCType *DFCErrPat_ps )
{
    uint8 stSigQual_u8;
    uint8 stDFCstatus = 0;

    /* to prevent double error entries check if a preliminary error (e.g CAN TO) has occured */
    if (stNoFrzVal != FALSE)
    {
        /* check if DFC is present */
        if (DFCErrPat_ps != NULL)
        {
            /* report error pattern to DSM */
            stDFCstatus = DSM_DebRepCheck( *DFCErrPat_ps
                                         , (stErrPat_b != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                         , 0
                                         , (uint32)DT);
        }
        else
        {
           /* else do not report error but use directly the error information*/
           SrvB_PutBit(stDFCstatus,DSM_ST_DEB_DEFECT_BIT,stErrPat_b);
        }
    }
    else
    {
        /* an error with higher priority occured => reset the DFC */
        if (DFCErrPat_ps != NULL)
        {
            DSM_ResetDebounce(*DFCErrPat_ps);
        }
        else
        {
            /* no DFC present => do nothing */
        }
    }


    if ((stNoDflVal != FALSE)&&
        (SrvB_GetBit(stDFCstatus,DSM_ST_DEB_DEFECT_BIT) == FALSE)&&
        (SrvB_GetBit(stDFCstatus,DSM_ST_DEB_PRELIM_HEAL_BIT) == FALSE))
    {
        /* if no final error occured check for preliminary errors */
        if ((stNoFrzVal != FALSE)&&(SrvB_GetBit(stDFCstatus,DSM_ST_DEB_PRELIM_DEF_BIT) == FALSE))
        {
            stSigQual_u8 = DSM_SIGNAL_OK;

        }
        else
        {
            if (swtDef_u8 == COMCIL_SWTDEF_PREMFROZEN)
            {
                /* set signal quality to preliminary frozen */
                stSigQual_u8 = DSM_QUAL_PREMFROZEN;
            }
            else
            {
                stSigQual_u8 = DSM_QUAL_DEFAULT;
            }
        }
    }
    else
    {
        /* set signal quality to defect */
        stSigQual_u8 = DSM_QUAL_DEFAULT;
    }

    DSM_RepSignalQuality(*DSQ_ps, stSigQual_u8);

    return(stSigQual_u8);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_IsFrmReceived
 * Checks if the corresponding CAN frame is received independent of enabling the frame.
 *
 * \param    uint8
 * \arg      RxBitNum2Test = enum COM_RXFRM_xxxx_BP
 * \return   bool
 * \retval   TRUE = CAN frame received
 *           FALSE = CAN frame not received
 * \seealso  None
 * \remark   Can_GetMsgStatus(canhdl_u16) can not be used because of an implementation error in the function.
 *           If the frame is not scheduled the function has to be debounced by the user.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

bool ComCIL_IsFrmReceived(uint8 bitpos_u8)
{
    uint32  msgId_u32;              /* CAN ID of RxBitPos frame */
    uint16  canhdl_u16;             /* CAN handle for RxBitPos frame */
    uint8   rxstate_u8;             /* receive status of RxBitPos CAN frame */
    uint8   buffer_au8[8];          /* dummy buffer for Can_ReceiveMsg */
    uint8   msgdlc_u8;              /* CAN DLC for RxBitPos frame */
    uint8   RxFrmHdl;               /* store local frame handle */
    bool    bResult;


    bResult = FALSE;
    /* if xxxx frame is defined */
    RxFrmHdl = COM_GET_RXFRMHDL(bitpos_u8);
    if (RxFrmHdl != COM_FRMHDL_UNUSED)
    {
        /* check if frame is enabled */
        if (FrmSch_GetEnableFrameStatus(RxFrmHdl) != FALSE )
        {
            /* get receive status from Frm Scheduler */
            if (FrmSch_GetNewMsg(RxFrmHdl) != FALSE )
            {
                bResult = TRUE;
            }
        }
        /* scheduler for xxxx frame is disabled, so Can_Receive has to be called here */
        else
        {
            /* get CAN handle */
            canhdl_u16 = Frm_Ipdu_acs[RxFrmHdl].canhdl_u16;

            if ((Can_MsgStatus_u8[canhdl_u16] & (uint8)CAN_MSG_DONOT_ALLOC_BUFFER) == 0 )
/* Can_GetMsgStatus(canhdl_u16) can not be used because of an implementation error in the function. */
/*            if ((Can_GetMsgStatus(canhdl_u16) & (uint8)CAN_MSG_DONOT_ALLOC_BUFFER) == 0 ) */
            {
                /* receive xxxx frame */
                rxstate_u8 = Can_ReceiveMsg(canhdl_u16, &msgId_u32, &msgdlc_u8, &buffer_au8[0]);

                /* check if xxxx frame is received */
                if ( (rxstate_u8 & (uint8)(CAN_RX_OK | CAN_RX_OVRFLW) ) > 0 )
                {
                    bResult = TRUE;
                }
            }
        }
    }
    return (bResult);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_IsRxFrmHdlValid
 * Checks if the given FRM handle is valid or not.
 *
 * \param    uint8
 * \arg      bitIdx_u8 = enum COM_xXFRM_xxxx_BP
 * \return   uint8
 * \retval   0 = VALID = CAN frame can be enabled
 *           1 = COMCIL_FRMHDL_INVALID = The bit is set to COM_FRMHDL_UNUSED.
 *           2 = COMCIL_FRMHDL_NOCANBUF = The bit is not part of the valid CAN matrix.
 * \seealso  None
 * \remark   Order is important. An fault with low number will mask a fault with higher number
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

uint8 ComCIL_IsRxFrmHdlValid(uint8 bitIdx_u8)
{
    uint8 FrmHdl;
    uint8 Result;

    FrmHdl = COM_GET_RXFRMHDL(bitIdx_u8);
    if (FrmHdl == COM_FRMHDL_UNUSED)
    {
        Result = COMCIL_FRMHDL_INVALID;
    }
    /* check if no CAN object is allocated for this CAN frame */
    else if ((Can_MsgStatus_u8[Frm_Ipdu_acs[FrmHdl].canhdl_u16] & (uint8)CAN_MSG_DONOT_ALLOC_BUFFER) != 0 )
    {
        Result = COMCIL_FRMHDL_NOCANBUF;
    }
    else
    {
        Result = COMCIL_FRMHDL_VALID;
    }
    return (Result);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_IsTxFrmHdlValid
 * Checks if the given FRM handle is valid or not.
 *
 * \param    uint8
 * \arg      bitIdx_u8 = enum COM_xXFRM_xxxx_BP
 * \return   uint8
 * \retval   0 = COMCIL_FRMHDL_VALID = CAN frame can be enabled
 *           1 = COMCIL_FRMHDL_INVALID = The bit is set to COM_FRMHDL_UNUSED.
 *           2 = COMCIL_FRMHDL_NOCANBUF = The bit is not part of the valid CAN matrix.
 * \seealso  None
 * \remark   Order is important. An fault with low number will mask a fault with higher number
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

uint8 ComCIL_IsTxFrmHdlValid(uint8 bitIdx_u8)
{
    uint8 FrmHdl;
    uint8 Result;

    FrmHdl = COM_GET_TXFRMHDL(bitIdx_u8);
    if (FrmHdl == COM_FRMHDL_UNUSED)
    {
        Result = COMCIL_FRMHDL_INVALID;
    }
    /* check if no CAN object is allocated for this CAN frame */
    else if ((Can_MsgStatus_u8[Frm_Ipdu_acs[FrmHdl].canhdl_u16] & (uint8)CAN_MSG_DONOT_ALLOC_BUFFER) != 0 )
    {
        Result = COMCIL_FRMHDL_NOCANBUF;
    }
    else
    {
        Result = COMCIL_FRMHDL_VALID;
    }
    return (Result);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_EnableDisableRxFrame
 * Set/clear enable bit and schedule the frame.
 *
 * \param    uint8
 * \param    bool
 * \arg      stFrmEna_pu8 = Com_stFrmRxEna
 * \arg      bitIdx_u8 = enum COM_xXFRM_xxxx_BP
 * \arg      stEna_b = TRUE/FALSE is used to enable/disable the frame
 * \return   bool
 * \retval   TRUE = Enable bit is set/cleared and frame schedule is enabled/disabled
 *           FALSE = Setting is refused because CAN frame in bitIdx_u8 was not valid.
 * \seealso  None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

bool ComCIL_EnableDisableRxFrame(uint8 *stFrmEna_pu8, uint8 bitIdx_u8, bool stEna_b)
{
    uint16 canhdl_u16;
    uint8 node_u8;
    uint8 frmvld_u8;

 //   frmvld_u8 = ComCIL_IsRxFrmHdlValid(bitIdx_u8);

    /* check if we have a valid FRM handle */
//    if (frmvld_u8 != COMCIL_FRMHDL_INVALID)
//    {
 //       if (stEna_b != FALSE)
//        {
//            /* MISRA RULE 86 VIOLATION: "Return value not used" is violated intentionally */
//            FrmSch_EnableFrame(COM_GET_RXFRMHDL(bitIdx_u8));
//        }
//        else
//        {
            /* MISRA RULE 86 VIOLATION: "Return value not used" is violated intentionally */
//            FrmSch_DisableFrame(COM_GET_RXFRMHDL(bitIdx_u8));
//        }
//    }

//    if (frmvld_u8 == COMCIL_FRMHDL_VALID)
    {
        ComCIL_SetFrmEna(stFrmEna_pu8, (uint8)bitIdx_u8, stEna_b);

        /* get CAN handle */
 //       canhdl_u16 = Frm_Ipdu_acs[COM_GET_RXFRMHDL(bitIdx_u8)].canhdl_u16;

        /* get CAN node on which frame is configured */
//        node_u8 = Can_MsgDetails_cs[canhdl_u16].deviceNo_u8;

        /* set enable mask for the specific CAN node */
        ComCIL_SetFrmEna(ComCIL_stFrmRxEnaCAN_acu8[0], bitIdx_u8, stEna_b);
    }
//    else
    {
        /* all bits are already initialized with 0, so nothing to be done here */
    }

    return (frmvld_u8 == COMCIL_FRMHDL_VALID);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_EnableDisableTxFrame
 * Set/clear enable bit and schedule the frame. Scheduling can be inhibited by Com_swtNoFrmTxAllw
 *
 * \param    uint8
 * \param    bool
 * \arg      stFrmEna_pu8 = Com_stFrmTxEna
 * \arg      bitIdx_u8 = enum COM_xXFRM_xxxx_BP
 * \arg      stEna_b = TRUE/FALSE is used to enable/disable the frame
 * \arg      noSchedul = TRUE/FALSE is used to enable/disable the scheduling of the frame
 * \return   bool
 * \retval   TRUE = Enable bit is set/cleared and frame schedule is enabled/disabled
 *           FALSE = Setting is refused because CAN frame in bitIdx_u8 was not valid.
 * \seealso  None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

bool ComCIL_EnableDisableTxFrame(uint8 *stFrmEna_pu8, uint8 bitIdx_u8, bool stEna_b)
{
    uint16 canhdl_u16;
    uint8 node_u8;
    uint8 frmvld_u8;

    frmvld_u8 = ComCIL_IsTxFrmHdlValid(bitIdx_u8);

    /* check if we have a valid FRM handle */
    if (frmvld_u8 != COMCIL_FRMHDL_INVALID)
    {
        if (stEna_b != FALSE)
        {
            /* MISRA RULE 86 VIOLATION: "Return value not used" is violated intentionally */
            FrmSch_EnableFrame(COM_GET_TXFRMHDL(bitIdx_u8));
        }
        else
        {
            /* MISRA RULE 86 VIOLATION: "Return value not used" is violated intentionally */
            FrmSch_DisableFrame(COM_GET_TXFRMHDL(bitIdx_u8));
        }
    }

    if (frmvld_u8 == COMCIL_FRMHDL_VALID)
    {
        ComCIL_SetFrmEna(stFrmEna_pu8, (uint8)bitIdx_u8, stEna_b);

        /* get CAN handle */
        canhdl_u16 = Frm_Ipdu_acs[COM_GET_TXFRMHDL(bitIdx_u8)].canhdl_u16;

        /* get CAN node on which frame is configured */
        node_u8 = Can_MsgDetails_cs[canhdl_u16].deviceNo_u8;

        /* set enable mask for the specific CAN node */
        ComCIL_SetFrmEna(ComCIL_stFrmTxEnaCAN_acu8[node_u8], bitIdx_u8, stEna_b);
    }
    else
    {
        /* all bits are already initialized with 0, so nothing to be done here */
    }

    return (frmvld_u8 == COMCIL_FRMHDL_VALID);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_SetTstFlag
 * Set tested flag for CAN frames which can be enabled/disabled via variant coding
 *
 * \param    DSM_DFCType
 * \arg      dfcname
 * \return   void
 * \retval
 * \seealso  DSM_RepCheck
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ComCIL_SetTstFlag(const DSM_DFCType *dfcname)
{
    if (dfcname == NULL)
    {
        /* Never dereference NULL pointer */
    }
    else
    {
        (void)DSM_RepCheck( *dfcname,
                             DSM_FAULT_PERCENT_00,
                             DSM_TST_READY,
                             DSM_DEBOUNCE_PERCENT_00,
                             0 );
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * ComCIL_GetFrmRxOnce
 * Get status if desired CAN frame has been received at least once in this driving cycle.
 *
 * \param    FrmBitIdx_u8       enable bit position for CAN frame to be checked
 * \return   bool               FALSE: CAN frame never received; TRUE: CAN frame received at least once
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

bool ComCIL_GetFrmRxOnce(uint8 FrmBitIdx_u8)
{
    bool ret_b;

    /* get status if desired CAN frame has been received at least once in this driving cycle */
    ret_b = (bool)( (ComCIL_IsRxFrmHdlValid(FrmBitIdx_u8) == COMCIL_FRMHDL_VALID) ?
                    FrmSch_GetFrmRxOnce(COM_GET_RXFRMHDL(FrmBitIdx_u8)) : FALSE );

    /* update RX once status in measurement point */
    if (ret_b)
    {
        ComCIL_SetFrmEna(Com_stFrmRxOnce_mp, FrmBitIdx_u8, TRUE);
    }
    else
    {
        /* nothing to do here */
    }

    return (ret_b);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 **************************************************************************************************
 * ComCIL_DisblErrCheck
 * Disables error checking for the given receive frame handle.
 *
 * \param   frmhdl_u8       receive frame handle
 * \return  void
 * \seealso DSM_ResetDebounce, Frm_ResetPeriodCtr, COM_GET_RXFRMHDL
 * \remark  Before using this function check for valid frame handle!
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ComCIL_DisblErrCheck(uint8 frmhdl_u8)
{
    const Frm_Ipdu_t *ipdu_ps;
    const Frm_Dsm_t *msgDsm_ps;
    const FrmSch_SchedMsgTab_t *schedTab_ps;

    /* Intialization of the pointers */
    ipdu_ps = &Frm_ipdu_pcs[COM_GET_RXFRMHDL(frmhdl_u8)];
    schedTab_ps = &FrmSch_SchedTab_cs[COM_GET_RXFRMHDL(frmhdl_u8)];

    /* Check if the DLC DFC is configured. In case it is configured, avoid DLC error. */
    if (ipdu_ps->dlcdsmaddr_ps != NULL)
    {
        msgDsm_ps = ipdu_ps->dlcdsmaddr_ps;
        DSM_ResetDebounce(*msgDsm_ps->dfctype_s);
    }

    /* Check if the checksum DFC is configured. In case it is configured, avoid checksum error. */
    if (ipdu_ps->chkdsmaddr_ps != NULL)
    {
        msgDsm_ps = ipdu_ps->chkdsmaddr_ps;
        DSM_ResetDebounce(*msgDsm_ps->dfctype_s);
        Frm_ResetChkDSMDtValue(COM_GET_RXFRMHDL(frmhdl_u8));
    }

    /* Check if the message counter DFC is configured. In case it is configured, avoid message
       counter error. */
    if (ipdu_ps->ctrdsmaddr_ps != NULL)
    {
        msgDsm_ps = ipdu_ps->ctrdsmaddr_ps;
        DSM_ResetDebounce(*msgDsm_ps->dfctype_s);
        Frm_ResetPeriodCtr(COM_GET_RXFRMHDL(frmhdl_u8));
    }

    /* Disable timeout DFC reporting for receive frame with handle frmhdl_u8 */
    (void)FrmSch_DisTimeoutDsmRep(COM_GET_RXFRMHDL(frmhdl_u8), FRM_PREMERROR);
    /* Set the tested flag for the DFC of the time-out error */
    ComCIL_SetTstFlag(schedTab_ps->dfctype_s);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
