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
 * \rba_IoDiagHbr_ReqSwtOffModeDiag
 * \brief Function to request: start of switch off mode diagnosis.
 *
 * \param[in]       idSignal_cu16    Hbr Signal identifier.
 *
 * \retval E_OK     Request accepted
 * \retval E_NOT_OK Request not accepted
 ***************************************************************************************************
 */
/* MISRA RULE 16.4 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ReqSwtOffModeDiag(
        const uint16 idSignal_cu16
    )
{
    Std_ReturnType stRetVal;       /* Local variable for return value of this function*/
    uint16         numDiagSig_u16; /* Local variable for Diagosis Signal */

    stRetVal = E_NOT_OK; /* Initialise return value to "Request not accepted" */


    if ( rba_IoDiagHbr_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* check range of the Signal Id*/
        if ( RBA_IODIAGHBR_SIG_ID_IS_IN_RANGE( idSignal_cu16 ))
        {
            /* get diagnosis signal number */
            numDiagSig_u16 = rba_IoDiagHbr_Prv_PbConfig_pcst->hbrSignalConfig_cpcau16[ idSignal_cu16 ];

            /* Call "Switch Off mode diagnosis" function of the corresponding driver for the particular powerstage */
            stRetVal = rba_IoDiagHbr_DiagSignalConfig_cast[ numDiagSig_u16 ].
                       adrDevIf_cpcst->ReqSwtOffModeDiag_pfct(
                       rba_IoDiagHbr_DiagSignalConfig_cast[ numDiagSig_u16 ].idxIoExtSig_cu16 );
        }
        else
        {
            /* Signal Id out of range */
            RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_REQSWTOFFMODEDIAG, RBA_IODIAGHBR_E_PARAM_INVLDSIGIDX)

        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_REQSWTOFFMODEDIAG, RBA_IODIAGHBR_E_PARAM_NOINIT)
    }

    return (stRetVal);

}

#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */

