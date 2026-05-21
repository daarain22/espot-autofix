/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCj950_Prv.h"
#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
#if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

static Std_ReturnType rba_IoExtCj950_GetPvmtStatus    (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                       rba_IoSigPwr_PvmtSigStatus_ten* stSignal_pen);
static Std_ReturnType rba_IoExtCj950_GetPvmtOperMode  (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                       rba_IoSigPwr_PvmtOperMode_ten* stOperMode_pen);
static Std_ReturnType rba_IoExtCj950_SetPvmtOperMode  (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                       rba_IoSigPwr_PvmtOperMode_ten stOperMode_en);
static Std_ReturnType rba_IoExtCj950_StartMonMode     (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
static Std_ReturnType rba_IoExtCj950_StopMonMode      (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
static Std_ReturnType rba_IoExtCj950_ReqUpdate        (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
static Std_ReturnType rba_IoExtCj950_GetAbeStatus     (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                       boolean* isActive_pb);
static Std_ReturnType rba_IoExtCj950_SetAbeImpact     (rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                       boolean isAbeDelayed_b);
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

const rba_IoSigPwr_PvmtInterface_tst rba_IoExtCj950_PvmtInterface_cst =
{
    &rba_IoExtCj950_GetPvmtStatus,
    &rba_IoExtCj950_GetPvmtOperMode,
    &rba_IoExtCj950_SetPvmtOperMode,
    &rba_IoExtCj950_StartMonMode,
    &rba_IoExtCj950_StopMonMode,
    &rba_IoExtCj950_ReqUpdate,
    &rba_IoExtCj950_GetAbeStatus,
    &rba_IoExtCj950_SetAbeImpact
};

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_GetPvmtStatus
 *
 *    This function reads the VDD5 voltage status of the requested Pvmt signal.
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    rba_IoSigPwr_PvmtSigStatus_ten  *stSignal_pen : Pointer to store the staus of Pvmt signal
 *                                                 rba_IoSigPwr_stVltgOk_e,    //!< voltage within allowed range
 *                                                 rba_IoSigPwr_stUnderVltg_e, //!< undervoltage detected
 *                                                 rba_IoSigPwr_stOverVltg_e   //!< overvoltage detected
 *
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Reading of Pvmt status info of the signal is successful
 *                    E_NOT_OK - Reading of Pvmt status info of the signal is failed
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_GetPvmtStatus(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                   rba_IoSigPwr_PvmtSigStatus_ten* stSignal_pen)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    uint8 *diagReg67_pu8;
    uint8 xChipNum_u8;
    uint8 xPvmtData_u8;
    uint8 data_u8 = 0u;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Check for NULL parameter */
                if(NULL_PTR != stSignal_pen)
                {
                    /* Decrement by 1 as the array starts with 0*/
                    xChipNum_u8--;
                    xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNum_u8];
                    /* If Monitoring is started then analyze the data requested by rba_IoExtCj950_ReqUpdate() otherwise
                     * analyze the data requested by Periodic function rba_IoExtCj950_Proc() */
                    if(rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en == rba_IoExtCj950_PvmtMonStart_e)
                    {
                        /* Check that the message MSC_CMD_ReadPvmtInfo is received correctly */
                        /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function
                         * in the right hand operator has no direct side effects on CJ950 driver variables. Hence this
                         * usage in this context is allowed and not critical.*/
                        if((E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_ReadPvmtInfo_uo,
                                                                       NULL_PTR))
                        && (E_OK == rba_Msc_GetUsBuf (xMscCmdCnt_pcast->xMscCmd_ReadPvmtInfo_uo, &diagReg67_pu8)))
                        {
                            data_u8 = diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG7];
                            retValue_uo = E_OK;
                        }
                    }
                    else
                    {   SchM_Enter_rba_IoExtCj950_GlobalVariables();                // Lock
                        /* Check PVMT Mirror valid bit is set for DIAREG6&7, if yes fetch the data for evaluation */
                        if((rba_IoExtCj950_MscMirror_ast[xChipNum_u8].xPvmtMirrorStatus_u8 &
                                RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG_MASK) == RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG)
                        {
                            data_u8 = rba_IoExtCj950_MscMirror_ast[xChipNum_u8].diaReg7_u8;
                            retValue_uo = E_OK;
                        }
                        SchM_Exit_rba_IoExtCj950_GlobalVariables();                // UnLock
                    }
                    if(retValue_uo == E_OK)
                    {
                        /* fetch the PVMT Bits info from diagreg7 */
                        xPvmtData_u8 = (data_u8 >> RBA_IOEXTCJ950_PVMT_OFFSET_SHIFT) & RBA_IOEXTCJ950_PVMT_STS_MSK;
                        switch(xPvmtData_u8)
                        {
                            case RBA_IOEXTCJ950_PVMT_VLTG_OK:
                            {
                                *stSignal_pen = rba_IoSigPwr_stVltgOk_e;
                            }
                            break;
                            case RBA_IOEXTCJ950_PVMT_UNDRVLTG:
                            {
                                *stSignal_pen = rba_IoSigPwr_stUnderVltg_e;
                            }
                            break;
                            case RBA_IOEXTCJ950_PVMT_OVRVLTG:
                            {
                                *stSignal_pen = rba_IoSigPwr_stOverVltg_e;
                            }
                            break;
                            default:
                            {
                                retValue_uo = E_NOT_OK;
                            }
                            break;
                        } /* end of switch(xPvmtData_u8) */
                    } /* end of if(retValue_uo == E_OK) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                    else
                    {
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_STS,
                                            RBA_IOEXTCJ950_E_MSC_GET_CMDRES_USBUF);
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
                } /* end of if(NULL_PTR != stSignal_pen) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                else
                {
                    /* Wrong 2nd parameter */
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                        RBA_IOEXTCJ950_INSTANCE_ID,
                                        RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_STS,
                                        RBA_IOEXTCJ950_E_PARAM_NULL);
                }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
            } /* end of if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong 1st parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_STS,
                                    RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);

            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong 1st parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_STS,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_STS,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
    (void)stSignal_pen;
#endif /*end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_GetPvmtOperMode
 *
 *    This function reads operating mode of the requested Pvmt signal
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    rba_IoSigPwr_PvmtOperMode_ten* stOperMode_pen : Pointer to store the operating mode of Pvmt signal
 *                                                 rba_IoSigPwr_stPvmtNoLatch_e,
 *                                                 // latching of the voltage monitoring result is switched off
 *                                                 rba_IoSigPwr_stPvmtLatch_e,
 *                                          //!< latching of the voltage monitoring result is enabled (normal operation)
 *                                                 rba_IoSigPwr_stPvmtLoLimActv_e,
 *                                                 //!< lower thresholds for voltage monitoring active
 *                                                 rba_IoSigPwr_stPvmtUpLimActv_e,
 *                                                 //!< upper thresholds for voltage monitoring active
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Reading of Pvmt operating mode of the signal is successful
 *                    E_NOT_OK - Reading of Pvmt operating mode of the signal is failed
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_GetPvmtOperMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                     rba_IoSigPwr_PvmtOperMode_ten* stOperMode_pen)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    uint8 * conReg4_pu8;
    uint8 xChipNum_u8;
    uint8 data_u8 = 0u;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Check for NULL parameter */
                if(NULL_PTR != stOperMode_pen)
                {
                    /* Decrement by 1 as the array starts with 0*/
                    xChipNum_u8--;
                    xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNum_u8];
                    /* If Monitoring is started then analyze the data requested by rba_IoExtCj950_ReqUpdate() otherwise
                     * analyze the data requested by Periodic function rba_IoExtCj950_Proc() */
                    if(rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en == rba_IoExtCj950_PvmtMonStart_e)
                    {
                        /* Check that the message MSC_CMD_ReadPvmtInfo is received correctly */
                        /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function
                         * in the right hand operator has no direct side effects on CJ950 driver variables. Hence this
                         * usage in this context is allowed and not critical.*/
                        if((E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_ReadPvmtConfig_uo,
                                                                       NULL_PTR))
                        && (E_OK == rba_Msc_GetUsBuf(xMscCmdCnt_pcast->xMscCmd_ReadPvmtConfig_uo, &conReg4_pu8)))
                        {
                            data_u8 = conReg4_pu8[RBA_IOEXTCJ950_IDX_UPSTREAM1];
                            retValue_uo = E_OK;
                        }
                    }
                    else
                    {
                        SchM_Enter_rba_IoExtCj950_GlobalVariables();                // Lock
                        /* Check PVMT Mirror valid bit is set for CONREG4, if yes fetch the data for evaluation */
                        if((rba_IoExtCj950_MscMirror_ast[xChipNum_u8].xPvmtMirrorStatus_u8 &
                                RBA_IOEXTCJ950_PVMT_MIRRSTS_CONREG_MASK) == RBA_IOEXTCJ950_PVMT_MIRRSTS_CONREG)
                        {
                            data_u8 = rba_IoExtCj950_MscMirror_ast[xChipNum_u8].conReg4_u8;
                            retValue_uo = E_OK;
                        }
                        SchM_Exit_rba_IoExtCj950_GlobalVariables();                // UnLock
                    }
                    if(retValue_uo == E_OK)
                    {
                        /* If Monitoring test is Inactive then report Monitoring Latch information */
                        if((data_u8 & RBA_IOEXTCJ950_PVMT_MON_TEST_MASK) == RBA_IOEXTCJ950_PVMT_TEST_INACT)
                        {
                            /* Evaluate the Monitoring latch information from CONREG4 */
                            if((data_u8 & RBA_IOEXTCJ950_PVMT_MON_LATCH_MASK) == RBA_IOEXTCJ950_PVMTLATCH_VAL )
                            {
                                *stOperMode_pen = rba_IoSigPwr_stPvmtLatch_e;
                            }
                            else
                            {
                                *stOperMode_pen = rba_IoSigPwr_stPvmtNoLatch_e;
                            }
                        }
                        /* If Monitoring test is active then report Threshold limit selected for voltage monitoring */
                        else
                        {
                            /* Evaluate the Monitoring Threshold information from CONREG4 */
                            if((data_u8 & RBA_IOEXTCJ950_PVMT_MON_THRES_MASK) == RBA_IOEXTCJ950_PVMTLOLIM_VAL)
                            {
                                *stOperMode_pen = rba_IoSigPwr_stPvmtLoLimActv_e;
                            }
                            else
                            {
                                *stOperMode_pen = rba_IoSigPwr_stPvmtUpLimActv_e;
                            }
                        }
                    } /* end of if(retValue_uo == E_OK) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                    else
                    {
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_OPER_MODE,
                                            RBA_IOEXTCJ950_E_MSC_GET_CMDRES_USBUF);
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
                } /* end if(NULL_PTR != stOperMode_pen)*/
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                else
                {
                    /* Wrong 2nd parameter */
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                        RBA_IOEXTCJ950_INSTANCE_ID,
                                        RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_OPER_MODE,
                                        RBA_IOEXTCJ950_E_PARAM_NULL);
                }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
            } /* end of if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong 1st parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_OPER_MODE,
                                    RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong 1st parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_OPER_MODE,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_OPER_MODE,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
    (void)stOperMode_pen;
#endif /*end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_SetPvmtOperMode
 *
 *    This function sets the operating mode of the requested Pvmt signal
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    rba_IoSigPwr_PvmtOperMode_ten stOperMode_en : requested operating mode of Pvmt signal
 *                                                 rba_IoSigPwr_stPvmtNoLatch_e,
 *                                                 // latching of the voltage monitoring result is switched off
 *                                                 rba_IoSigPwr_stPvmtLatch_e,
 *                                          //!< latching of the voltage monitoring result is enabled (normal operation)
 *                                                 rba_IoSigPwr_stPvmtLoLimActv_e,
 *                                                 //!< lower thresholds for voltage monitoring active
 *                                                 rba_IoSigPwr_stPvmtUpLimActv_e,
 *                                                 //!< upper thresholds for voltage monitoring active
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Setting of Pvmt operating mode of the signal is successful
 *                    E_NOT_OK - Setting of Pvmt operating mode of the signal is failed
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_SetPvmtOperMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                                     rba_IoSigPwr_PvmtOperMode_ten stOperMode_en)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    rba_Msc_xCmdVal_tuo xMscCmdVal_uo = 0u;
    rba_Msc_xCmdVal_tuo xConreg4_CmdVal_uo;
    uint8 xChipNum_u8;

    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Decrement by 1 as the array starts with 0*/
                xChipNum_u8--;
                xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNum_u8];

                if((stOperMode_en != rba_IoSigPwr_stPvmtMinOperMode_e) &&
                   (stOperMode_en != rba_IoSigPwr_numPvmtOperModes_e))
                {
                    switch(stOperMode_en)
                    {
                        case rba_IoSigPwr_stPvmtNoLatch_e:
                        {
                            /*Clear LATCH,TESTMODE,THRESHOLD bit and SET the TESTMODE=inactive,RESET latch */
                            xMscCmdVal_uo = RBA_IOEXTCJ950_PVMTNOLATCH;
                        }
                        break;
                        case rba_IoSigPwr_stPvmtLatch_e:
                        {
                            /*Clear LATCH,TESTMODE,THRESHOLD bit and SET the TESTMODE=inactive,latch OV */
                            xMscCmdVal_uo = RBA_IOEXTCJ950_PVMTLATCH;
                        }
                        break;
                        case rba_IoSigPwr_stPvmtLoLimActv_e:
                        {
                            /*Clear LATCH,TESTMODE,THRESHOLD bit and SET the TESTMODE=active,SET UV threshold */
                            xMscCmdVal_uo = RBA_IOEXTCJ950_PVMTLOLIM;
                        }
                        break;
                        case rba_IoSigPwr_stPvmtUpLimActv_e:
                        {
                            /*Clear LATCH,TESTMODE,THRESHOLD bit and SET the TESTMODE=active,SET OV threshold */
                            xMscCmdVal_uo = RBA_IOEXTCJ950_PVMTUPLIM;
                        }
                        break;
                        default:
                        break;
                    } /* end of switch(stOperMode_en) */

                    SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
                    /* Get the New ABE_IMPACT status and update the PVMT Operation Mode */
                    if(E_OK == rba_Msc_GetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg4_AbeImpact_uo,&xConreg4_CmdVal_uo))
                    {
                        xConreg4_CmdVal_uo &= (uint16)RBA_IOEXTCJ950_PVMT_CONF_MASK;
                        xConreg4_CmdVal_uo |= xMscCmdVal_uo;
                        /* Set Command */
                        retValue_uo = rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg4_uo,xConreg4_CmdVal_uo);
                    }
                    SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock

                    if(E_OK == retValue_uo)
                    {
                        /*  transmit new command  */
                        if(E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg4_uo))
                        {
                            retValue_uo = E_OK;
                        } /* end of if(E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg4_uo)) */
                        else
                        {
                            retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                            /* Wrong 1st parameter "signal ID" */
                            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                                RBA_IOEXTCJ950_INSTANCE_ID,
                                                RBA_IOEXTCJ950_SERVICE_ID_SET_PVMT_OPER_MODE,
                                                RBA_IOEXTCJ950_E_MSC_TX_FAILED);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
                        }
                    } /* end of if(E_OK == retValue_uo) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                    else
                    {
                        /* Wrong 1st parameter "signal ID" */
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_SET_PVMT_OPER_MODE,
                                            RBA_IOEXTCJ950_E_MSC_GETSETCMDVAL);
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
                } /* end of if((stOperMode_en != rba_IoSigPwr_stPvmtMinOperMode_e) &&
                               (stOperMode_en != rba_IoSigPwr_numPvmtOperModes_e))    */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                else
                {
                    /* Wrong 2nd parameter */
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                        RBA_IOEXTCJ950_INSTANCE_ID,
                                        RBA_IOEXTCJ950_SERVICE_ID_SET_PVMT_OPER_MODE,
                                        RBA_IOEXTCJ950_E_PARAM_RANGE);
                }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
            } /* end of  if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong 1st parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_SET_PVMT_OPER_MODE,
                                    RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong 1st parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_SET_PVMT_OPER_MODE,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_SET_PVMT_OPER_MODE,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
    (void)stOperMode_en;
#endif /*end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_StartMonMode
 *
 *    This function is used to start the VDD5 monitoring of requested signal
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Success
 *                    E_NOT_OK - Failure
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_StartMonMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    uint8 xChipNum_u8;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Decrement by 1 as the array starts with 0*/
                xChipNum_u8--;
                if(rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en != rba_IoExtCj950_PvmtMonStart_e)
                {
                    rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en = rba_IoExtCj950_PvmtMonStart_e;
                }
                retValue_uo = E_OK;
            } /* end of if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_STRT_MON_MODE,
                                RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_STRT_MON_MODE,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_STRT_MON_MODE,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_StopMonMode
 *
 *    This function is used to stop the VDD5 monitoring of requested signal
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Success
 *                    E_NOT_OK - Failure
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_StopMonMode(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    uint8 xChipNum_u8;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Decrement by 1 as the array starts with 0*/
                xChipNum_u8--;
                if(rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en != rba_IoExtCj950_PvmtMonStop_e)
                {
                    rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en = rba_IoExtCj950_PvmtMonStop_e;
                }
                retValue_uo = E_OK;
            } /* end of if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_STOP_MON_MODE,
                                    RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_STOP_MON_MODE,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_STOP_MON_MODE,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_ReqUpdate
 *
 *    This function shall be used to get the updated status of abe,Pvmt status and configuration of requested
 *    Pvmt signal
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Transmission of xMscCmd_ReadPvmtConfig_uo and xMscCmd_ReadPvmtInfo_uo is successful
 *                    E_NOT_OK - Transmission of xMscCmd_ReadPvmtConfig_uo and xMscCmd_ReadPvmtInfo_uo is failed or
 *                               Pvmt monitoring is not enabled
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_ReqUpdate(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    uint8 xChipNum_u8;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Decrement by 1 as the array starts with 0*/
                xChipNum_u8--;
                xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNum_u8];
                /* Requested PVMT read commands only if monitoring is started */
                if(rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en == rba_IoExtCj950_PvmtMonStart_e)
                {
                    /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function
                     * in the right hand operator has no direct side effects on CJ950 driver variables. Hence this
                     * usage in this context is allowed and not critical.*/
                    if((E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_ReadPvmtInfo_uo)) &&
                       (E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_ReadPvmtConfig_uo)))
                    {
                        retValue_uo = E_OK;
                    }
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                    else
                    {
                        /* Msc Command transmission is failed */
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_REQ_UPD,
                                            RBA_IOEXTCJ950_E_MSC_TX_FAILED);
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
                }/* end of if(rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en ==
                               rba_IoExtCj950_PvmtMonStart_e)*/
            } /* end of if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_REQ_UPD,
                                    RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_REQ_UPD,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of  if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_REQ_UPD,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_GetAbeStatus
 *
 *    This function shall be used to get the ABE status of the requested Pvmt signal
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    rba_IoSigPwr_PvmtOperMode_ten* stOperMode_pen : Pointer to store the ABE status of Pvmt signal
 *                                                    TRUE - ABE active low disabling output stages
 *                                                    FALSE - ABE inactive
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Success
 *                    E_NOT_OK - Failed (Possible reasons are Msc upstream error or Invalid Pvmt signal
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_GetAbeStatus(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8, boolean *isActive_pb)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    uint8 *diagReg67_pu8;
    uint8 xChipNum_u8;
    uint8 data_u8 = 0u;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Check for NULL parameter */
                if(NULL_PTR != isActive_pb)
                {
                    /* Decrement by 1 as the array starts with 0*/
                    xChipNum_u8--;
                    xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNum_u8];
                    /* If Monitoring is started then analyze the data requested by rba_IoExtCj950_ReqUpdate() otherwise
                     * analyze the data requested by Periodic function rba_IoExtCj950_Proc() */
                    if(rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNum_u8].stMonMode_en == rba_IoExtCj950_PvmtMonStart_e)
                    {
                        /* Check that the message MSC_CMD_ReadPvmtInfo is received correctly */
                        /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function
                         * in the right hand operator has no direct side effects on CJ950 driver variables. Hence this
                         * usage in this context is allowed and not critical.*/
                        if((E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_ReadPvmtInfo_uo,
                                                                       NULL_PTR))
                        && (E_OK == rba_Msc_GetUsBuf (xMscCmdCnt_pcast->xMscCmd_ReadPvmtInfo_uo, &diagReg67_pu8)))
                        {
                            data_u8 = diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG6];
                            retValue_uo = E_OK;
                        }
                    }
                    else
                    {
                        SchM_Enter_rba_IoExtCj950_GlobalVariables();                // Lock
                        /* Check PVMT Mirror valid bit is set for DIAREG6&7, if yes fetch the data for evaluation */
                        if((rba_IoExtCj950_MscMirror_ast[xChipNum_u8].xPvmtMirrorStatus_u8 &
                                RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG_MASK) == RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG)
                        {
                            data_u8 = rba_IoExtCj950_MscMirror_ast[xChipNum_u8].diaReg6_u8;
                            retValue_uo = E_OK;
                        }
                        SchM_Exit_rba_IoExtCj950_GlobalVariables();                // UnLock
                    }
                    if(retValue_uo == E_OK)
                    {
                        if((data_u8 & RBA_IOEXTCJ950_DIAREG6_ABE) == 0u)
                        {
                            /* Invert physical level 0/1 => logical level TRUE/FALSE */
                            *isActive_pb = TRUE;
                        }
                        else
                        {
                            *isActive_pb = FALSE;
                        }
                    } /* end of if(retValue_uo == E_OK) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                    else
                    {
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_GET_ABE_STS,
                                            RBA_IOEXTCJ950_E_MSC_GET_CMDRES_USBUF);
                    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
                } /* end of if(NULL_PTR != isActive_pb) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                else
                {
                    /* Wrong 2nd parameter */
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                        RBA_IOEXTCJ950_INSTANCE_ID,
                                        RBA_IOEXTCJ950_SERVICE_ID_GET_ABE_STS,
                                        RBA_IOEXTCJ950_E_PARAM_NULL);
                }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
            } /* end of if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong 1st parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_GET_ABE_STS,
                                    RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong 1st parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_GET_ABE_STS,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_GET_ABE_STS,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
    (void)isActive_pb;
#endif /*end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_SetAbeImpact
 *
 *    This function shall be used to configure the ABE impact for power stages (OUT1..OUT28)
 *
 *    Parameters :
 *    rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8 : Pvmt signal index as defined in rba_IoExtCj950_Cfg.h
 *    boolean isAbeDelayed_b - Abe impact delay configuration
 *                    TRUE - ABE and VDD5 monitoring will disable the OUT1..OU18 after the delay (tFIL OFF DEL)
 *                    FALSE - ABE and VDD5 monitoring will disable the OUT1..OU18 immediately
 *    Return Value : Std_ReturnType :
 *                    E_OK -  Success
 *                    E_NOT_OK - Failed
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_SetAbeImpact(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8, boolean isAbeDelayed_b)
{
    Std_ReturnType retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    uint8 xChipNum_u8;
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    rba_Msc_xCmdVal_tuo xMscCmdVal_uo;
    rba_Msc_xCmdVal_tuo xConreg4_CmdVal_uo;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid PVMT Signal */
        if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS )
        {
            /* Fetch the Chip number form PVMT Signal ID */
            xChipNum_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->PvmtConfig_pcast[idSignal_u8].chipNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
              on current working post build*/
            if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE)
            {
                /* Decrement by 1 as the array starts with 0*/
                xChipNum_u8--;
                xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNum_u8];
                if(isAbeDelayed_b == TRUE)
                {
                    /* ABE and VDD5 monitoring will disable the OUT1..OU18 after the delay (tFIL OFF DEL)*/
                    xMscCmdVal_uo = RBA_IOEXTCJ950_ABEIMPCT_DLYD;
                } /*end of if(isAbeDelayed_b == TRUE) */
                else
                {
                    /* ABE and VDD5 monitoring will disable the OUT1..OU18 immediately */
                    xMscCmdVal_uo = RBA_IOEXTCJ950_ABEIMPCT_IMMD;
                }

                SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
                /* Get the New PVMT Operation Mode and update the ABE_IMPACT status*/
                if(E_OK == rba_Msc_GetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg4_uo,&xConreg4_CmdVal_uo))
                {
                    xConreg4_CmdVal_uo &= (uint16)RBA_IOEXTCJ950_ABEIMPACT_MASK;
                    xConreg4_CmdVal_uo |= xMscCmdVal_uo;
                    /* Set Command */
                    retValue_uo = rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg4_AbeImpact_uo,
                                                    xConreg4_CmdVal_uo);
                } /* end of if(E_OK == rba_Msc_GetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg4_uo,&xConreg4_CmdVal_uo)) */
                SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock

                if(E_OK == retValue_uo)
                {
                    /*  transmit new command  */
                    if(E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg4_AbeImpact_uo))
                    {
                        retValue_uo = E_OK;
                    } /* end of if(E_OK == rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg4_AbeImpact_uo)) */
                    else
                    {
                        retValue_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                        /* Wrong 1st parameter "signal ID" */
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_SET_ABE_IMPCT,
                                            RBA_IOEXTCJ950_E_MSC_TX_FAILED);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
                    }
                } /* end of if(E_OK == retValue_uo) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                else
                {
                    /* Wrong 1st parameter "signal ID" */
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                        RBA_IOEXTCJ950_INSTANCE_ID,
                                        RBA_IOEXTCJ950_SERVICE_ID_SET_ABE_IMPCT,
                                        RBA_IOEXTCJ950_E_MSC_GETSETCMDVAL);
                }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
            } /* end of if(xChipNum_u8 != RBA_IOEXTCJ950_DUMMYDEVICE) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong 1st parameter "signal ID" */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_SET_ABE_IMPCT,
                                    RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* end of if(idSignal_u8 < RBA_IOEXTCJ950_MAXPVMT_SIGNALS ) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            /* Wrong 1st parameter "signal ID" out of range */
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_SET_ABE_IMPCT,
                                RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE);
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* end of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_SET_ABE_IMPCT,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /* else part of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u8;
    (void)isAbeDelayed_b;
#endif /* end of #if (RBA_IOEXTCJ950_MAXPVMT_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retValue_uo;
}

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif /* end of #if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)*/
#endif /* end of #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON) */

