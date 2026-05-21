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
 *
 *************************************************************************
 </RBHead>*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHbr.h"

#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

#include "Rte_rba_IoDiagHbr.h"
#include "rba_IoDiagHbr_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

/*!
 ***************************************************************************************************
 * \rba_IoDiagHbr_SetDiagDisbl
 * \brief This function is used to disable or enable diagnosis.
 *
 * \param[in]       idSignal_cu16         Identifier of the Hbr signal for which diag info is needed.
 * \param[in]       stDiagDisbl_cb        Diagnosis disabled:
 *
 *  TRUE: diagnosis disabled
 *  FALSE: diagnosis enabled
 *
 *
 * \retval E_OK     Setting diagnosis disabled/enabled is successful.
 * \retval E_NOT_OK Setting diagnosis disabled/enabled is failed
 *
 ***************************************************************************************************
 */
/* MISRA RULE 16.4 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_SetDiagDisbl(
        const uint16 idSignal_cu16,
        const boolean stDiagDisbl_cb
)
{
    Std_ReturnType stRetVal_u8;   /* Local variable for return value of this function*/
    uint16 cfgSigId_u16; /* pre-build config signal Id */

    /* Initialise local variables */
    stRetVal_u8 = E_OK;
    cfgSigId_u16 = 0xFFFF;

    /* Check signal Id */
    if( E_NOT_OK != ( rba_IoDiagHbr_Prv_GetCfgSigId (idSignal_cu16, &cfgSigId_u16,
            RBA_IODIAGHBR_SERVICE_ID_SETDIAGDISBL) ) )
    {
        /* Set diagnosis disabled status */
        rba_IoDiagHbr_SigDiagData_ast[cfgSigId_u16].stDiagDisbl_b = stDiagDisbl_cb;
    }
    else
    {
        /* Exit with NOT_OK */
        stRetVal_u8 = E_NOT_OK;
    }

    return (stRetVal_u8);
}

#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */

