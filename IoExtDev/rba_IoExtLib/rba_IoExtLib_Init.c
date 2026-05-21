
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
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtLib.h"


#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE

#include "rba_IoExtLib_Prv.h"

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

P2CONST(rba_IoExtLib_KeepAliveFunc_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveIni_Pb_pcst;
P2CONST(rba_IoExtLib_KeepAliveFunc_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveDrv_Pb_pcst;
P2CONST(rba_IoExtLib_Pb_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_Pb_pcst;
P2CONST(rba_IoExtLib_TstdFlg_Pb_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_TstdFlg_Pb_pcst;

#define  RBA_IOEXTLIB_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_Init
 * Initialisation function used for Post Build functionality
 *
 * \param   [in] * PBidx_pca    = Post Build variant
 *
 * \return  void
 *
 ***************************************************************************************************
*/
FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_Init(
     CONSTP2CONST(rba_IoExtLib_ConfigType, AUTOMATIC, RBA_IOEXTLIB_APPL_CONST) PBidx_pca
)
{
    /* Check if passed configuration set reference is valid */
    if((PBidx_pca != NULL_PTR) && ( (uint16) *PBidx_pca < RBA_IOEXTLIB_CONFIGSETS))
    {

        if(rba_IoExtLib_Pb_pcst != NULL_PTR)
        {
            /* re-initialisation */
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_INIT,
                                  RBA_IOEXTLIB_E_INIT_REINITIALISATION);
# endif
        }
        else
        {
            /* PB initialization */

#if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON
            /* PB init KeepAlive */
            rba_IoExtLib_KeepAliveIni_Pb_pcst = &rba_IoExtLib_iniFuncSet_cs[*PBidx_pca][0];
            rba_IoExtLib_KeepAliveDrv_Pb_pcst = &rba_IoExtLib_drvFuncSet_cs[*PBidx_pca][0];
#endif

            /* PB init timer */
            rba_IoExtLib_Pb_pcst = &rba_IoExtLib_Pb_cas[*PBidx_pca];

            /* PB TestedFlags */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE
            rba_IoExtLib_TstdFlg_Pb_pcst = &rba_IoExtLib_TstdFlg_Pb_cast[*PBidx_pca];
#endif /*RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE*/
        }
    }
}


/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_MoInitCheck - check if the given pointer is the currently active post build pointer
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
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE) rba_IoExtLib_MoInitCheck(
    CONSTP2CONST(rba_IoExtLib_ConfigType, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) idxPB_cpcu32
)
{
    Std_ReturnType xExec_b = E_NOT_OK;

    if (NULL_PTR == idxPB_cpcu32)
    {
        /* Parameter is NULL_PTR                                                                                      */
        xExec_b = E_NOT_OK;
    }
    else if ( RBA_IOEXTLIB_CONFIGSETS <= (uint16) *idxPB_cpcu32)
    {
        /* Index of post build set addressed by pointer is higher than number of configured ones                      */
        xExec_b = E_NOT_OK;
    }
    else if (&rba_IoExtLib_Pb_cas[*idxPB_cpcu32] != rba_IoExtLib_Pb_pcst)
    {
        /* Input pointer and pointer of active post build set do not match                                            */
        xExec_b = E_NOT_OK;
    }
#if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON
	else if (  (&rba_IoExtLib_iniFuncSet_cs[*idxPB_cpcu32][0] != rba_IoExtLib_KeepAliveIni_Pb_pcst)  ||
	           (&rba_IoExtLib_drvFuncSet_cs[*idxPB_cpcu32][0] != rba_IoExtLib_KeepAliveDrv_Pb_pcst)  )
    {
        /* Input pointer and pointer of active post build set do not match                                            */
        xExec_b = E_NOT_OK;
    }
#endif
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE
	else if (&rba_IoExtLib_TstdFlg_Pb_cast[*idxPB_cpcu32] != rba_IoExtLib_TstdFlg_Pb_pcst)
    {
        /* Input pointer and pointer of active post build set do not match                                            */
        xExec_b = E_NOT_OK;
    }
#endif
    else
    {
        /* Input pointer and pointer of active post build set match                                                   */
        xExec_b = E_OK;
    }

    return xExec_b;
}


#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#endif

