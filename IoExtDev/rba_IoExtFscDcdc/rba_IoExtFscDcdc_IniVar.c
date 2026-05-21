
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
 * If a parameter is configured as variable  --> rba_IoExtFscDcdc_IniVarVal is used to update the Dram/Register on the chip
 *
 * --> during init time no access to the chip is done only a update of the transmit buffer
 *
 * Content
 *
 * rba_IoExtFscDcdc_IniVarVal
 * rba_IoExtFscDcdc_IniVarValAll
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

#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Method buffer for init                                                                                             */
/* ------------------------------------------------------------------------------------------------------------------ */
VAR(rba_IoExtFscDcdc_Init_tst, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_MethodInitBuf_ast[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT][RBA_IOEXTFSCDCDC_NUM_PARAMETER_INIT_MAX];

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"


/**
 **********************************************************************************************************************
 * \brief     rba_IoExtFscDcdc_IniVarVal - update the transmit buffer of a variable paramter
 *
 * \param     uint16    idxDcdc_u16,   e.g. 0,1,2,3,.....
 * \param     uint16    signal_u16,    e.g. RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX,...
 * \param     sint32    xValue_s32,    e.g. 4512
 *
 * \return    Std_ReturnType
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE)  rba_IoExtFscDcdc_IniVarVal(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xValue_s32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    const rba_IoExtFscDcdc_Pb_tst         * xPb_pcst   = rba_IoExtFscDcdc_Pb_pcst;    /* Ptr to postbuild variant     */
    const rba_IoExtFscDcdc_UnitC_tst      * xUnit_pcst;
    Std_ReturnType                          xExec_b  = E_NOT_OK;
    rba_IoExtFscDcdc_Init_tst             * xSignalInit_pst = rba_IoExtFscDcdc_MethodInitBuf_ast[idxDcdc_u16];
    /* -------------------------------------------------------------------------------------------------------------- */
    (void)xGetMode_en;
    if (RBA_IOEXTFSCDCDC_STATE_INIT == rba_IoExtFscDcdc_stDriver_en)
    {
        /* check unit against the range of the selected config set                                                    */
        if (idxDcdc_u16 < xPb_pcst->nrUnits_qu16)
        {
            xUnit_pcst = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

            /* Interface is not applied to slave devices                                                              */
            if (NULL_PTR != xUnit_pcst)
            {
                /* -------------------------------------------------------------------------------------------------- */
                /* convert value to register format (convert sint32 to uin16)                                         */
                /* -------------------------------------------------------------------------------------------------- */
                switch (signal_u16)
                {
                    case RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX:
                    case RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX:
                    case RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX:
                    case RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX:
                    {
                        xExec_b = rba_IoExtFscDcdc_SetVarConv(idxDcdc_u16, signal_u16, xValue_s32,
                            &xSignalInit_pst[signal_u16].regVal_u16);
                    }
                    break;

                    case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX:
                    case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX:
                    {
                        xExec_b = rba_IoExtFscDcdc_SetVarConv(idxDcdc_u16, signal_u16, xValue_s32,
                            &xSignalInit_pst[RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURR_IDX].regVal_u16);
                    }
                    break;


                    default:
                    {
                        xExec_b = E_NOT_OK;
                    }
                    break;
                }
            }
        }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_INIVARVAL, RBA_IOEXTFSCDCDC_E_PARAM_UNIT);
        }
#endif

    }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_INIVARVAL, RBA_IOEXTFSCDCDC_E_SEQ_STATE);
    }
#endif

    return (xExec_b);
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

