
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

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/
#include "rba_IoExtFscDcdc.h"
#include "rba_IoExtFscDcdc_Prv.h"

#ifdef RBA_IOEXTFSCDCDC_ACTIVE

/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
*/

#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

VAR(rba_IoExtFscDcdc_stDriver_ten, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_stDriver_en = RBA_IOEXTFSCDCDC_STATE_UNINIT;

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

VAR(rba_IoExtFscDcdc_InternalBuf_tst, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_InternalBuf_ast[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT];

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscDcdc_Init - Setup postbuild selectable pointer
 *
 *          setup pointer to selected post build variant
 *
 * \param   void
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_Init(
    CONSTP2CONST(rba_IoExtFscDcdc_ConfigType, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_CONST) idxPB_cpcu32
)
{
    uint32                              idxDcdc_u32;
    uint16                              idxSignal_u16;
    const rba_IoExtFscDcdc_UnitC_tst  * xUnit_pcst;

    if ((NULL_PTR != idxPB_cpcu32) && (RBA_IOEXTFSCDCDC_STATE_UNINIT == rba_IoExtFscDcdc_stDriver_en))
    {
        if (RBA_IOEXTFSCDCDC_NUM_PB > *idxPB_cpcu32)
        {
            rba_IoExtFscDcdc_Pb_pcst = &rba_IoExtFscDcdc_Pb_cast[*idxPB_cpcu32];

            for (idxDcdc_u32 = 0; idxDcdc_u32 < rba_IoExtFscDcdc_Pb_pcst->nrUnits_qu16; idxDcdc_u32++)
            {
                xUnit_pcst = rba_IoExtFscDcdc_Pb_pcst->xUnit_cpcap[idxDcdc_u32];

                /* Slave devices are not addressed                                                                    */
                if (NULL_PTR != xUnit_pcst)
                {
                    /* ---------------------------------------------------------------------------------------------- */
                    /* write init values to buffer                                                                    */
                    /* ---------------------------------------------------------------------------------------------- */
                    for (idxSignal_u16 = 0; idxSignal_u16 < xUnit_pcst->nrInitMethod_u16; idxSignal_u16++)
                    {
                        rba_IoExtFscDcdc_MethodInitBuf_ast[idxDcdc_u32][idxSignal_u16].regVal_u16 =
                            xUnit_pcst->xSignal_pca[idxSignal_u16].regVal_u16;
                    }

                    rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u32].xChrgCurrMax_u8 =
                        (uint8) xUnit_pcst->xSignal_pca[RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX].regVal_u16;
                    rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u32].xChrgCurrMin_u8 =
                        (uint8) xUnit_pcst->xSignal_pca[RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX].regVal_u16;
                    rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u32].xAct_u8 =
                        (uint8) xUnit_pcst->xSignal_pca[RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX].regVal_u16;
                }
            }

            rba_IoExtFscDcdc_stDriver_en = RBA_IOEXTFSCDCDC_STATE_INIT;
        }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_INIT, RBA_IOEXTFSCDCDC_E_PARAM_CONFIG);
        }
#endif
    }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_INIT, RBA_IOEXTFSCDCDC_E_SEQ_INIT);
    }
#endif
}

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscDcdc_MoInitCheck - check if given pointer is currently active post build set
 *
 *          setup pointer to selected post build variant
 *
 * \param        idxPB_cpcu32      Pointer referring to a post-build config set.
 *
 * \return       E_OK      Post-build config set identified by the input pointer is identical to the active config set.
 *               E_NOT_OK  Post-build config set identified by the input pointer is not identical to the active config set
 *                         or is a NULL_PTR.
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_MoInitCheck(
    CONSTP2CONST(rba_IoExtFscDcdc_ConfigType, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) idxPB_cpcu32
)
{
    Std_ReturnType xExec_b = E_NOT_OK;

    if (NULL_PTR == idxPB_cpcu32)
    {
        /* Parameter is NULL_PTR                                                                                      */
        xExec_b = E_NOT_OK;
    }
    else if (RBA_IOEXTFSCDCDC_NUM_PB <= *idxPB_cpcu32)
    {
        /* Index of post build set addressed by pointer is higher than number of configured ones                      */
        xExec_b = E_NOT_OK;
    }
    else if (&rba_IoExtFscDcdc_Pb_cast[*idxPB_cpcu32] != rba_IoExtFscDcdc_Pb_pcst)
    {
        /* Input pointer and pointer of active post build set do not match                                            */
        xExec_b = E_NOT_OK;
    }
    else
    {
        /* Input pointer and pointer of active post build set match                                                   */
        xExec_b = E_OK;
    }

    return xExec_b;
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

