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

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_KeepAliveErrorIni
 *
 *    This function return the status of initilization for requested Cj950 Device.
 *
 *    Parameters :
 *      uint8 idxDev_u8: Device configured in the Config set
 *      boolean* isAliveErr_pb - TRUE: Error during Initialization of Cj950 Device
 *                               False: Initialization of Cj950 Device is successful
 *    Return Value : Std_ReturnType
 *                    E_OK : KeepAliveError Ini status request for Device is success
 *                    E_NOT_OK : KeepAliveError Ini status request for Device is failed
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_KeepAliveErrorIni(uint8 idxDev_u8, boolean* isAliveErr_pb)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid configured Chip Number */
        if(idxDev_u8 < rba_IoExtCj950_Prv_PbConfig_pcst->numChips_u8)
        {
            /* Check for NULL parameter */
            if(NULL_PTR != isAliveErr_pb)
            {
                retval_uo = E_OK;
                /* Check the requested Device Initialised correctly By reading xKeepAlvErrIni_b flag         */
                /* This falg is set in Ini function only if read Conreg values are same as configured values */
                if( rba_IoExtCj950_Prv_VarChipInfo_ast[idxDev_u8].xKeepAlvErrIni_b == TRUE )
                {
                    /* Initialization of CJ950 Device is not successful  => error */
                    *isAliveErr_pb = TRUE;
                }
                else
                {
                    /* Initialization of CJ950 Device is successful  => no error */
                    *isAliveErr_pb = FALSE;
                }
            } /* end of if(NULL_PTR != isAliveErr_pb) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong 2nd parameter */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_INI,
                                    RBA_IOEXTCJ950_E_PARAM_NULL);
            }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* End of  if(idxDev_u8 < rba_IoExtCj950_Prv_PbConfig_pcst->numChips_u8) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_INI,
                                RBA_IOEXTCJ950_E_PARAM_RANGE);
        }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* End of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_INI,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/

    return retval_uo;
}

/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_KeepAliveErrorDrv
 *
 *    This function return the status of Pheripheral monitoring during normal drive for requested Cj950 Device.
 *
 *    Parameters :
 *      uint8 idxDev_u8: Device configured in the Config set
 *      boolean* isAliveErr_pb - TRUE: Error in the PM during drive
 *                               False: No Error in the PM during drive
 *    Return Value : Std_ReturnType
 *                    E_OK : KeepAliveError Drv status request for Device is success
 *                    E_NOT_OK : KeepAliveError Drv status request for Device is failed
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_KeepAliveErrorDrv(uint8 idxDev_u8, boolean* isAliveErr_pb)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    /* check whether driver is initialized */
    if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid configured Chip Number */
        if(idxDev_u8 < rba_IoExtCj950_Prv_PbConfig_pcst->numChips_u8)
        {
            /* Check for NULL parameter */
            if(NULL_PTR != isAliveErr_pb)
            {
                retval_uo = E_OK;
                /* Check the requested Device Initialised correctly By reading xKeepAlvErrIni_b flag         */
                /* This falg is set in Ini function only if read Conreg values are same as configured values */
                if( rba_IoExtCj950_Prv_VarChipInfo_ast[idxDev_u8].xKeepAlvErrDrv_b == TRUE )
                {
                    /* COM error or Status of MON,POR is not correct => error */
                    *isAliveErr_pb = TRUE;
                    rba_IoExtCj950_Prv_VarChipInfo_ast[idxDev_u8].xKeepAlvErrDrv_b = FALSE;
                }
                else
                {
                    *isAliveErr_pb = FALSE;
                }
            } /* End of if(NULL_PTR != isAliveErr_pb) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                /* Wrong 2nd parameter */
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_DRV,
                                    RBA_IOEXTCJ950_E_PARAM_NULL);
            }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        } /* End of if(idxDev_u8 < rba_IoExtCj950_Prv_PbConfig_pcst->numChips_u8) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_DRV,
                                RBA_IOEXTCJ950_E_PARAM_RANGE);
        }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    } /* End of if (NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst) */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        /* PbConfig struct not initialized */
        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                            RBA_IOEXTCJ950_INSTANCE_ID,
                            RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_DRV,
                            RBA_IOEXTCJ950_E_NO_INIT);
    }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/

    return retval_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_Prv_UpdKeepAlvErr
 *
 *    This is internal function called by rba_IoExtCj950_Proc() to Update the status of
 *    partial reset occured inside Cj950 Device.
 *
 *    Parameters :
 *      uint8 idxDev_u8: Device configured in the Config set

 *    Return Value : void
 *
 *******************************************************************************************************************
 */
void rba_IoExtCj950_Prv_UpdKeepAlvErr(uint8 idxDev_u8)
{
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    rba_IoExtCj950_VarChipInfo_tst *VarChipInfo_past;
    uint8 *diagReg67_pu8;
    rba_Msc_xCmdResult_ten xCmdResult_en;

    xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[idxDev_u8];
    VarChipInfo_past = &rba_IoExtCj950_Prv_VarChipInfo_ast[idxDev_u8];
    /* Check that the message MSC_CMD_CJ950_RD_VMT_INFO is received correctly */
    /*MISRA RULE 12.4 VIOLATION: Based on Rule 1-4D from coding guideline document, the function in the
     * right hand operator has no direct side effects on CJ950 driver variables. Hence this usage in
     * this context is allowed and not critical.*/
    if((E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_ReadDiagReg67_uo, &xCmdResult_en))
    &&(E_OK == rba_Msc_GetUsBuf (xMscCmdCnt_pcast->xMscCmd_ReadDiagReg67_uo, &diagReg67_pu8))
    && ((rba_IoExtCj950_Prv_VarChipInfo_ast[idxDev_u8].xQueueErrorFlags_u8 & RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK)
                                                                                                            == 0u))
    {
        if(xCmdResult_en == rba_Msc_CmdOk_e)
        {
            /* Check for the MSC_MON,POR,ABE bits */
            if((diagReg67_pu8[RBA_IOEXTCJ950_IDX_DIAG_REG6]& RBA_IOEXTCJ950_POR_MON_STBY_MSK) !=
                    RBA_IOEXTCJ950_POR_MON_STBY_PM)
            {
                /* Indicate we have a error */
                VarChipInfo_past->xKeepAlvErrDrv_b = TRUE;
            }
            /* Decrement the error counter when we have a correct transmission */
            if(VarChipInfo_past->xComErrCntr_u8 > 0)
            {
                VarChipInfo_past->xComErrCntr_u8--;
            }
        }
    }
    else
    {
        /* Increment the Comm Error only if it is less than the limit */
        /* We freeze the error counter at the maximum limit */
        if(VarChipInfo_past->xComErrCntr_u8 <= RBA_IOEXTCJ950_COM_ERRCTR_LIMIT)
        {
        /* Increment error counter by two */
            VarChipInfo_past->xComErrCntr_u8 +=(uint8)RBA_IOEXTCJ950_COM_ERRCTR_STEP;
        }
        /* Clearing the Queue / Com error flag to be ready to get updated if there is any error in the next proc*/
        rba_IoExtCj950_Prv_VarChipInfo_ast[idxDev_u8].xQueueErrorFlags_u8 &=
                                                                        (uint8)~RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK;
    }
    /* When the communication error is completely healed */
    if( VarChipInfo_past->xComErrCntr_u8 == 0)
    {
        /* Reset the flag indicating the COM error healing */
        VarChipInfo_past->xComErrHeal_b = FALSE;
    }
    /* Check that the error limit is exceeded or COM error is healing is not finished */
    else if((VarChipInfo_past->xComErrCntr_u8 >  RBA_IOEXTCJ950_COM_ERRCTR_LIMIT) ||
        ((VarChipInfo_past->xComErrCntr_u8 >  0) && (VarChipInfo_past->xComErrHeal_b != FALSE)))
    {
            /* Report Error */
            VarChipInfo_past->xKeepAlvErrDrv_b = TRUE;
            /* Set the flag to indicate the COM error is reported now
               and it is ready for healing */
            VarChipInfo_past->xComErrHeal_b = TRUE;
    }
    else
    {
        /* To avoid MISRA warning */
    }
}
# define  RBA_IOEXTCJ950_STOP_SEC_CODE
# include RBA_IOEXTCJ950_MEMMAP_H

#endif /* end of #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON) */

