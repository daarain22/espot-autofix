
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
 ***************************************************************************************************
</RBHead>*/

/*---------------------------------------------------------------------------------------------------------------------
 * General Parameter handling :
 * Each parameter can be configured as constant or variable (restricted by the perl script).
 * Depending on this configuration different interfaces are called in case of a read access to a parameter
 * If a parameter is not configured          --> rba_IoExtFscDcdc_VarNOK is used because no read access is possible
 * If a parameter is configured as constant  --> rba_IoExtFscDcdc_GetVarVal is used because not located on chip
 * If a parameter is configured as variable  --> rba_IoExtFscDcdc_GetVarFunc is used to read from chip Dram/Register
 *
 * Content
 *
 * rba_IoExtFscDcdc_GetVarVal              - used if the parameter is const and not located on chip
 * rba_IoExtFscDcdc_GetVarValAll           - used if the parameter is const and is requested for all devices
 * rba_IoExtFscDcdc_GetVarFunc             - used if the parameter is variable and loacted on dram/register of the chip
 * rba_IoExtFscDcdc_GetVarFuncAll          - used if the parameter is variable and is requested for all devices
 * rba_IoExtFscDcdc_GetVarFunc_Callback    -
 *---------------------------------------------------------------------------------------------------------------------
 */
/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/
#include "rba_IoExtFscDcdc.h"
#include "rba_IoExtFscDcdc_Prv.h"

#ifdef RBA_IOEXTFSCDCDC_ACTIVE

#include "rba_IoExtFscDcdc_Cfg_SchM.h"

#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Method buffer for get                                                                                              */
/* ------------------------------------------------------------------------------------------------------------------ */
VAR(rba_IoExtFscDcdc_Get_tst, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_MethodGetBuf_ast[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT];

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"


/**
 **********************************************************************************************************************
 * \brief     rba_IoExtFscDcdc_GetVarVal - get constant paramter value from flash
 *
 * \param     uint16    idxDcdc_u16,   e.g. 0,1,2,3,.....
 * \param     uint16    signal_u16,    e.g. RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX,...
 * \param     sint32 *  xDest_cps32,   e.g. 4512
 *
 * \return    Std_ReturnType
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE)  rba_IoExtFscDcdc_GetVarVal(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    const rba_IoExtFscDcdc_Pb_tst           * xPb_pcst     = rba_IoExtFscDcdc_Pb_pcst;    /* Ptr to postbuild variant */
    const rba_IoExtFscDcdc_Signal_tst       * xSignal_pcst;
    const rba_IoExtFscDcdc_UnitC_tst        * xUnit_pcst;
    Std_ReturnType                            xExec_b    = E_NOT_OK;
    (void)xGetMode_en;
    /* -------------------------------------------------------------------------------------------------------------- */
    if ((RBA_IOEXTFSCDCDC_STATE_INIT == rba_IoExtFscDcdc_stDriver_en) ||
        (RBA_IOEXTFSCDCDC_STATE_RUN == rba_IoExtFscDcdc_stDriver_en)
       )
    {
        /* Check unit against the range of the selected config set                                                    */
        if (idxDcdc_u16 < xPb_pcst->nrUnits_qu16)
        {
            xUnit_pcst = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

            /* Interface is not applied to slave devices                                                              */
            if (NULL_PTR != xUnit_pcst)
            {
                xSignal_pcst = &xPb_pcst->xUnit_cpcap[idxDcdc_u16]->xSignal_pca[signal_u16];
                /* -------------------------------------------------------------------------------------------------- */
                /* Convert value from register value to physical value (convert uint16 to sint32)                     */
                /* -------------------------------------------------------------------------------------------------- */
                xExec_b = rba_IoExtFscDcdc_GetVarConv(idxDcdc_u16,
                                                      signal_u16,
                                                      xSignal_pcst->regVal_u16,
                                                      xDest_cps32
                                                     );

                /* -------------------------------------------------------------------------------------------------- */
                /* Call the configured callback of the user                                                           */
                /* -------------------------------------------------------------------------------------------------- */
                if (xSignal_pcst->UserCallback_pfct != NULL_PTR)
                {
                    (xSignal_pcst->UserCallback_pfct)();
                }
            }
        }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARVAL, RBA_IOEXTFSCDCDC_E_PARAM_UNIT);
        }
#endif

    }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARVAL, RBA_IOEXTFSCDCDC_E_SEQ_STATE);
    }
#endif

    return (xExec_b);
}

/**
 **********************************************************************************************************************
 * \brief     rba_IoExtFscDcdc_GetVarFunc - get variable value out of the chip dram/register
 *
 * \param     uint16    idxDcdc_u16,   e.g. 0,1,2,3,.....
 * \param     uint16    signal_u16,    e.g. RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX,...
 * \param     sint32 *  xDest_cps32,   e.g. 4512
 *
 * \return    Std_ReturnType
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE)  rba_IoExtFscDcdc_GetVarFunc(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst        = rba_IoExtFscDcdc_Pb_pcst;  /* Ptr to postbuild variant */

    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst;
    rba_IoExtFscDcdc_Get_tst               * xSignalGet_pst;

    Std_ReturnType                           xExec_b       = E_NOT_OK;
    /* -------------------------------------------------------------------------------------------------------------- */

    if (RBA_IOEXTFSCDCDC_STATE_RUN == rba_IoExtFscDcdc_stDriver_en)
    {
        /* Check unit against the range of the selected config set                                                    */
        if (idxDcdc_u16 < xPb_pcst->nrUnits_qu16)
        {
            xUnit_pcst = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

            /* Interface is not applied to slave devices                                                              */
            if (NULL_PTR != xUnit_pcst)
            {
                xSignalGet_pst = &rba_IoExtFscDcdc_MethodGetBuf_ast[idxDcdc_u16];

                /* -------------------------------------------------------------------------------------------------- */
                /* Check if parameter access is free - will be cleared by callback routine after completion           */
                /* -------------------------------------------------------------------------------------------------- */
                SchM_Enter_rba_IoExtFscDcdc_StatusGetVar();
                if (RBA_IOEXTFSCDCDC_VAR_STATUS_FREE == xSignalGet_pst->xStatus_u16)
                {
                    /* Parameter access free - then lock it for the current transaction                               */
                    xSignalGet_pst->xStatus_u16 = RBA_IOEXTFSCDCDC_VAR_STATUS_LOCK;

                    /* Set inidication to start the access                                                            */
                    xExec_b = E_OK;
                }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
                else
                {
                    (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                           RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARFUNC, RBA_IOEXTFSCDCDC_E_SEQ_NOTFREE);
                }
#endif
                SchM_Exit_rba_IoExtFscDcdc_StatusGetVar();

                if (E_OK == xExec_b)
                {
                    /* ---------------------------------------------------------------------------------------------- */
                    /* Store destination pointer (used in callback routine)                                           */
                    /* ---------------------------------------------------------------------------------------------- */
                    xSignalGet_pst->xDest_ps32 = xDest_cps32;

                    xSignalGet_pst->xSignal_u16 = signal_u16;

                    /* ---------------------------------------------------------------------------------------------- */
                    /* Activate the parameter access                                                                  */
                    /* ---------------------------------------------------------------------------------------------- */
                    if (RBA_IOEXTFSCDCDC_MODE_MULTI == xGetMode_en)
                    {
                        xExec_b = rba_IoExtFscSrv_ActvMethod(xUnit_pcst->xUnitMethod_pcst->xMethodIdGet_en,
                                                             xUnit_pcst->xAdrOffs_pca[signal_u16],
                                                             xUnit_pcst->xUnitMethod_pcst->xCallbackWrapperGetAll_pfct
                                                            );
                    }
                    else
                    {
                        xExec_b = rba_IoExtFscSrv_ActvMethod(xUnit_pcst->xUnitMethod_pcst->xMethodIdGet_en,
                                                             xUnit_pcst->xAdrOffs_pca[signal_u16],
                                                             xUnit_pcst->xUnitMethod_pcst->xCallbackWrapperGet_pfct
                                                            );
                    }

                    if (E_OK != xExec_b)
                    {
                        /* Tranmission not started - clear the LOCK indication */
                        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_SPIREQ_MSK);
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                               RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARFUNC, RBA_IOEXTFSCDCDC_E_SPI_REQ);
#endif
                        xSignalGet_pst->xStatus_u16 = RBA_IOEXTFSCDCDC_VAR_STATUS_FREE;
                    }
                }
            }
        }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARFUNC, RBA_IOEXTFSCDCDC_E_PARAM_UNIT);
        }
#endif

    }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARFUNC, RBA_IOEXTFSCDCDC_E_SEQ_STATE);
    }
#endif

    return (xExec_b);
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

#define  RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 ***************************************************************************************************
 * \brief     rba_IoExtFscDcdc_GetVarFunc_Callback - called automatically after complet transmission
 *
 * \param     uint16    idxDcdc_u16,           e.g. 0,1,2,3,.....
 *
 * \return    void
 ***************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_GetVarFunc_Callback(
    uint16 idxDcdc_u16,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    #if (RBA_IOEXTFSCDCDC_ALL_NUM_UNIT > 1)
    uint16_least                             tmpIdxDcdc_qu16;
    uint8                                    xStatus_u8 = RBA_IOEXTFSCDCDC_VAR_STATUS_FREE;
    #endif
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst        = rba_IoExtFscDcdc_Pb_pcst;  /* ptr to postbuild variant */
    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst      = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

    rba_IoExtFscDcdc_Get_tst               * xSignalGet_pst = &rba_IoExtFscDcdc_MethodGetBuf_ast[idxDcdc_u16];
    const rba_IoExtFscDcdc_Signal_tst      * xSignal_pcst = &xUnit_pcst->xSignal_pca[xSignalGet_pst->xSignal_u16];

    /* -------------------------------------------------------------------------------------------------------------- */

    /* Get the errors of the transaction                                                                              */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(xUnit_pcst->xUnitMethod_pcst->xMethodIdGet_en,
                                                &xSignalGet_pst->xError_u32)) ||
        (RBA_IOEXTFSCDCDC_METHOD_ERROR_OK != xSignalGet_pst->xError_u32)
       )
    {
        /* Method errors cannot be read - set common error bit                                                        */
        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_SPITX_MSK);

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARFUNC_CALLBACK, RBA_IOEXTFSCDCDC_E_SPI_TX);
#endif
    }
    else
    {
        #if (RBA_IOEXTFSCDCDC_ALL_NUM_UNIT > 1)
        /* If getVar interface was applied to all devices we check if the returned values of all devices match        */
        if (xPb_pcst->nrUnits_qu16 > 1u)
        {
            SchM_Enter_rba_IoExtFscDcdc_StatusGetVar();
            if (RBA_IOEXTFSCDCDC_MODE_MULTI == xGetMode_en)
            {
                for (tmpIdxDcdc_qu16 = 0; tmpIdxDcdc_qu16 < xPb_pcst->nrUnits_qu16; tmpIdxDcdc_qu16++)
                {
                    /* Compare the return value to each master device which is not the current one                    */
                    if ((tmpIdxDcdc_qu16 != idxDcdc_u16) && (NULL_PTR != xPb_pcst->xUnit_cpcap[tmpIdxDcdc_qu16]))
                    {
                        /* If result is not yet availabe we indicate this and do not compare                          */
                        if (RBA_IOEXTFSCDCDC_VAR_STATUS_FREE != rba_IoExtFscDcdc_MethodGetBuf_ast[tmpIdxDcdc_qu16].xStatus_u16)
                        {
                            xStatus_u8 = RBA_IOEXTFSCDCDC_VAR_STATUS_LOCK;
                        }
                        else
                        {
                            /* Compare the results in case of parameters which can differ between two units           */
                            if (((uint16)RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX) != xSignalGet_pst->xSignal_u16)
                            {
                                if (rba_IoExtFscDcdc_MethodGetBuf_ast[idxDcdc_u16].regVal_u16 !=
                                    rba_IoExtFscDcdc_MethodGetBuf_ast[tmpIdxDcdc_qu16].regVal_u16)
                                {
                                    rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16,
                                            RBA_IOEXTFSCDCDC_CERR_VALDIFF_MSK);
                                    xStatus_u8 = RBA_IOEXTFSCDCDC_VAR_STATUS_ERROR;
                                }
                            }
                        }
                    }
                }
            }
            SchM_Exit_rba_IoExtFscDcdc_StatusGetVar();
        }

        if (RBA_IOEXTFSCDCDC_VAR_STATUS_FREE == xStatus_u8)
        #endif
        {
            /* ------------------------------------------------------------------------------------------------------ */
            /* Convert value to register format (convert uint16 to sint32)                                            */
            /* ------------------------------------------------------------------------------------------------------ */
            if(E_OK != rba_IoExtFscDcdc_GetVarConv(idxDcdc_u16,
                                               xSignalGet_pst->xSignal_u16,
                                               rba_IoExtFscDcdc_MethodGetBuf_ast[idxDcdc_u16].regVal_u16,
                                               xSignalGet_pst->xDest_ps32
                                              ))
            {
                /* Method return errors - set common error bit                                                        */
                rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16,
                    RBA_IOEXTFSCDCDC_CERR_CONVERSION_MSK);
            }
        }
    }

    /* -------------------------------------------------------------------------------------------------------------- */
    /* Call the configured callback of the user                                                                       */
    /* -------------------------------------------------------------------------------------------------------------- */
    #if (RBA_IOEXTFSCDCDC_ALL_NUM_UNIT > 1)
    /* Interface was applied only to all devices. Callback functions are called after all results are available       */
    if ((xPb_pcst->nrUnits_qu16 > 1u) && (RBA_IOEXTFSCDCDC_MODE_MULTI == xGetMode_en))
    {
        if ((RBA_IOEXTFSCDCDC_VAR_STATUS_FREE == xStatus_u8) || (RBA_IOEXTFSCDCDC_VAR_STATUS_ERROR == xStatus_u8))
        {
            /* Call the callback function of each device                                                              */
            for (tmpIdxDcdc_qu16 = 0; tmpIdxDcdc_qu16 < xPb_pcst->nrUnits_qu16; tmpIdxDcdc_qu16++)
            {
                if (NULL_PTR != xPb_pcst->xUnit_cpcap[tmpIdxDcdc_qu16])
                {
                    if (NULL_PTR !=
                        xPb_pcst->xUnit_cpcap[tmpIdxDcdc_qu16]->xSignal_pca[xSignalGet_pst->xSignal_u16].UserCallback_pfct)
                    {
                        (xPb_pcst->xUnit_cpcap[tmpIdxDcdc_qu16]->xSignal_pca[xSignalGet_pst->xSignal_u16].UserCallback_pfct)();
                    }
                }
            }
        }
    }
    else
    {
        /* Interface was applied only to one device. We can directly call the callback function                       */
        if (NULL_PTR != xSignal_pcst->UserCallback_pfct)
        {
            (xSignal_pcst->UserCallback_pfct)();
        }
    }
    #else
    (void) xGetMode_en;
    /* Interface was applied only to one device. We can directly call the callback function                           */
    if (NULL_PTR != xSignal_pcst->UserCallback_pfct)
    {
        (xSignal_pcst->UserCallback_pfct)();
    }
    #endif

    /* -------------------------------------------------------------------------------------------------------------- */
    /* Clear the LOCK indication - all method resources now free                                                      */
    /* -------------------------------------------------------------------------------------------------------------- */
    xSignalGet_pst->xStatus_u16 = RBA_IOEXTFSCDCDC_VAR_STATUS_FREE;
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

