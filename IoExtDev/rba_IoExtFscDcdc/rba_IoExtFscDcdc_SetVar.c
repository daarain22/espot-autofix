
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
 * Depending on this configuration different interfaces are called in case of a write access to a parameter
 * If a parameter is not configured          --> rba_IoExtFscDcdc_VarNOK is used because no write access is possible
 * If a parameter is configured as constant  --> rba_IoExtFscDcdc_VarNOK is used because no write access is possible
 * If a parameter is configured as variable  --> rba_IoExtFscDcdc_SetVarFunc is used to update the Dram/Register on the chip
 *
 * Content
 * rba_IoExtFscDcdc_SetVarFunc             - used if the parameter is variable and the dram/register can be updated
 * rba_IoExtFscDcdc_SetVarFuncAll          - used if the parameter is variable and parameter should be written to all devices
 * rba_IoExtFscDcdc_SetVarFunc_Callback    - callback of the rba_IoExtFscDcdc_SetVarFunc
 *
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
/* Method buffer for set                                                                                              */
/* ------------------------------------------------------------------------------------------------------------------ */
VAR(rba_IoExtFscDcdc_Set_tst, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_MethodSetBuf_ast[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT];

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief     rba_IoExtFscDcdc_SetVarFunc - update dram/register on the chip
 *
 * \param     uint16    idxDcdc_u16,   e.g. 0,1,2,3,.....
 * \param     uint16    signal_u16,    e.g. RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX,...
 * \param     sint32    xValue_s32,    e.g. 4512
 *
 * \return    Std_ReturnType
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE)  rba_IoExtFscDcdc_SetVarFunc(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xValue_s32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst        = rba_IoExtFscDcdc_Pb_pcst;  /* Ptr to postbuild variant */

    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst;
    rba_IoExtFscDcdc_Set_tst               * xSignalSet_pst;

    Std_ReturnType                         xExec_b       = E_NOT_OK;
    /* -------------------------------------------------------------------------------------------------------------- */
    (void)xGetMode_en;
    if (RBA_IOEXTFSCDCDC_STATE_RUN == rba_IoExtFscDcdc_stDriver_en)
    {
        /* Check unit against the range of the selected config set                                                    */
        if (idxDcdc_u16 < xPb_pcst->nrUnits_qu16)
        {
            xUnit_pcst = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

            /* Interface is not applied to slave devices                                                              */
            if (NULL_PTR != xUnit_pcst)
            {
                xSignalSet_pst  = &rba_IoExtFscDcdc_MethodSetBuf_ast[idxDcdc_u16];
                /* -------------------------------------------------------------------------------------------------- */
                /* Check if parameter access is free - will be cleared by callback routine after completion           */
                /* -------------------------------------------------------------------------------------------------- */
                SchM_Enter_rba_IoExtFscDcdc_StatusSetVar();
                if (RBA_IOEXTFSCDCDC_VAR_STATUS_FREE == xSignalSet_pst->xStatus_u16)
                {
                    /* Parameter access free - then lock it for the current transaction                               */
                    xSignalSet_pst->xStatus_u16 = RBA_IOEXTFSCDCDC_VAR_STATUS_LOCK;

                    /* Set inidication to start the access                                                            */
                    xExec_b = E_OK;
                }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
                else
                {
                    (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                           RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARFUNC, RBA_IOEXTFSCDCDC_E_SEQ_NOTFREE);
                }
#endif
                SchM_Exit_rba_IoExtFscDcdc_StatusSetVar();

                if (E_OK == xExec_b)
                {
                    /* ---------------------------------------------------------------------------------------------- */
                    /* Convert value to register format (convert sint32 to uin16)                                     */
                    /* ---------------------------------------------------------------------------------------------- */
                    xExec_b =
                        rba_IoExtFscDcdc_SetVarConv (idxDcdc_u16, signal_u16, xValue_s32, &xSignalSet_pst->regVal_u16);

                    xSignalSet_pst->xSignal_u16 = signal_u16;

                    /* ---------------------------------------------------------------------------------------------- */
                    /* Activate the write of the parameter - if conversion possible before                            */
                    /* ---------------------------------------------------------------------------------------------- */
                    if (E_OK == xExec_b)
                    {
                        xExec_b = rba_IoExtFscSrv_ActvMethod(xUnit_pcst->xUnitMethod_pcst->xMethodIdSet_en,
                                                             xUnit_pcst->xAdrOffs_pca[signal_u16],
                                                             xUnit_pcst->xUnitMethod_pcst->xCallbackWrapperSet_pfct
                                                            );
                    }
                    else
                    {
                        /* Method errors cannot be read - set common error bit                                        */
                        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_CONVERSION_MSK);
                    }

                    if (E_OK != xExec_b)
                    {
                        /* Transmission not started - clear the LOCK indication                                       */
                        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_SPIREQ_MSK);

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                               RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARFUNC, RBA_IOEXTFSCDCDC_E_SPI_REQ);
#endif
                        xSignalSet_pst->xStatus_u16 = RBA_IOEXTFSCDCDC_VAR_STATUS_FREE;
                    }
                }
            }
        }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARFUNC, RBA_IOEXTFSCDCDC_E_PARAM_UNIT);
        }
#endif

    }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARFUNC, RBA_IOEXTFSCDCDC_E_SEQ_STATE);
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
 * \brief     rba_IoExtFscDcdc_SetVarFunc_Callback - called automatically after complet transmission
 *
 * \param     uint16    idxDcdc_u16,   e.g. 0,1,2,3,.....
 * \param     uint16    signal_u16,    e.g. RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX,...
 *
 * \return    void
 ***************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_SetVarFunc_Callback(
    uint16 idxDcdc_u16
)
{
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst        = rba_IoExtFscDcdc_Pb_pcst;  /* Ptr to postbuild variant */
    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst      = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

    rba_IoExtFscDcdc_Set_tst               * xSignalSet_pst  = &rba_IoExtFscDcdc_MethodSetBuf_ast[idxDcdc_u16];
    const rba_IoExtFscDcdc_Signal_tst      * xSignal_pcst = &xUnit_pcst->xSignal_pca[xSignalSet_pst->xSignal_u16];

    /* -------------------------------------------------------------------------------------------------------------- */

    /* Get the errors of the transaction                                                                              */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(xUnit_pcst->xUnitMethod_pcst->xMethodIdSet_en,
                                                &xSignalSet_pst->xError_u32)) ||
        (RBA_IOEXTFSCDCDC_METHOD_ERROR_OK != xSignalSet_pst->xError_u32)
       )
    {
        /* Method errors cannot be read - set common error bit                                                        */
        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_SPITX_MSK);

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARFUNC_CALLBACK, RBA_IOEXTFSCDCDC_E_SPI_TX);
#endif
    }


    /* -------------------------------------------------------------------------------------------------------------- */
    /* Call the configured callback of the caller                                                                     */
    /* -------------------------------------------------------------------------------------------------------------- */
    if (NULL_PTR != xSignal_pcst->UserCallback_pfct)
    {
        (xSignal_pcst->UserCallback_pfct)();
    }

    /* -------------------------------------------------------------------------------------------------------------- */
    /* Clear the LOCK indication - all method resources now free                                                      */
    /* -------------------------------------------------------------------------------------------------------------- */
    xSignalSet_pst->xStatus_u16 = RBA_IOEXTFSCDCDC_VAR_STATUS_FREE;
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

