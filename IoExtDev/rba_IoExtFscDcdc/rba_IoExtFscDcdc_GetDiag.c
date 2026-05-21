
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
 * Content
 *
 * rba_IoExtFscDcdc_GetDiag_Diag  - get functional faults of the unit
 * rba_IoExtFscDcdc_GetDiag_Cerr  - get common errors of the device which hold the unit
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

#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief     rba_IoExtFscDcdc_GetDiag_Diag - returns diagnosis information of one chip
 *
 * \param    uint16            idxDcdc_u16,      e.g. 0,1,2,3,.....
 * \param    uint32 *          xDiagInfo_cpu32   pointer to diag info - bit coded
 *
 * \return    Std_ReturnType
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE)  rba_IoExtFscDcdc_GetDiagCerr(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
)
{
    const rba_IoExtFscDcdc_Pb_tst        * xPb_pcst     = rba_IoExtFscDcdc_Pb_pcst;    /* Ptr to postbuild variant    */
    const rba_IoExtFscDcdc_UnitC_tst     * xUnit_pcst;
    Std_ReturnType                         xExec_b      = E_NOT_OK;
    (void)xGetMode_en;
    /* -------------------------------------------------------------------------------------------------------------- */

    if ((RBA_IOEXTFSCDCDC_STATE_INIT == rba_IoExtFscDcdc_stDriver_en) ||
        (RBA_IOEXTFSCDCDC_STATE_RUN == rba_IoExtFscDcdc_stDriver_en)
       )
    {
        /* Check unit against the range of the selected config set                                                    */
        if (idxDcdc_u16 < xPb_pcst->nrUnits_qu16)
        {
            xUnit_pcst   = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

            /* Interface is not applied to slave devices                                                              */
            if (NULL_PTR != xUnit_pcst)
            {
                switch (signal_u16)
                {
                    case ((uint16)RBA_IOEXTFSCDCDC_DIAG):
                    {
                        xExec_b = E_OK;

                        SchM_Enter_rba_IoExtFscDcdc_Diag();

                        /* Add diag value                                                                             */
                        *xDiagInfo_cpu32 =  rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xDiag_st.xPhyVal_u32;

                        /* Clear error buffer after read                                                              */
                        rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xDiag_st.xPhyVal_u32 = 0u;

                        SchM_Exit_rba_IoExtFscDcdc_Diag();
                    }
                    break;

                    case ((uint16)RBA_IOEXTFSCDCDC_CERR):
                    {
                        /* ------------------------------------------------------------------------------------------ */
                        /* Get the common errors of the device which hold the dcdc unit (lower 16 bit)                */
                        /* ------------------------------------------------------------------------------------------ */
                        xExec_b = rba_IoExtFscSrv_GetDiagInfo(xUnit_pcst->xUnitMethod_pcst->xDiagId_en,
                                                                              xDiagInfo_cpu32);

                        /* ------------------------------------------------------------------------------------------ */
                        /* Add own common errors of the dcdc unit (upper 16 bits)                                     */
                        /* ------------------------------------------------------------------------------------------ */
                        SchM_Enter_rba_IoExtFscDcdc_CErr();

                        /* Add own error bits                                                                         */
                        *xDiagInfo_cpu32 |= (uint32)(((uint32)rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16 ) << 16u);

                        /* Clear error buffer after read                                                              */
                        rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16 = 0u;

                        SchM_Exit_rba_IoExtFscDcdc_CErr();
                    }
                    break;

                    default:
                    {
                        /* Nothing todo - return E_NOT_OK */
                    }
                    break;
                }

            }
        }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_GETDIAGCERR, RBA_IOEXTFSCDCDC_E_PARAM_UNIT);
        }
#endif

    }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_GETDIAGCERR, RBA_IOEXTFSCDCDC_E_SEQ_STATE);
    }
#endif

    return (xExec_b);
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

