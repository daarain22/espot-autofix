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
#include "rba_IoDiagHlfBr.h"

#if( RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagHlfBr_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define RBA_IODIAGHLFBR_START_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H

/*!
 ***************************************************************************************************
 * \rba_IoDiagHlfBr_ReqSwtOffModeDiag
 * \brief Function to request: start of switch off mode diagnosis.
 *
 * \param[in]       idSignal_cu16    HlfBr Signal identifier.
 *
 * \retval E_OK     Request accepted
 * \retval E_NOT_OK Request not accepted
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_ReqSwtOffModeDiag(
        const rba_IoSigHlfBr_idSignal_tu16 idSignal_cu16
    )
{
    Std_ReturnType stRetVal;       /* Local variable for return value of this function*/
    uint16         numDiagSig_u16; /* Local variable for diagnosis signal */

    stRetVal = E_NOT_OK; /* Initialise return value to "Request not accepted" */


    if ( rba_IoDiagHlfBr_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* check range of the Signal Id*/
        if ( RBA_IODIAGHLFBR_SIG_ID_IS_IN_RANGE( idSignal_cu16 ))
        {
            /* get diagnosis signal number */
            numDiagSig_u16 = rba_IoDiagHlfBr_Prv_PbConfig_pcst->hlfBrSignalConfig_cpcau16[ idSignal_cu16 ];

            /* Call "Switch Off mode diagnosis" function of the corresponding driver for the particular powerstage */
            stRetVal = rba_IoDiagHlfBr_DiagSignalConfig_cast[ numDiagSig_u16 ].
                       adrDevIf_cpcst->ReqSwtOffModeDiag_pfct(
                       rba_IoDiagHlfBr_DiagSignalConfig_cast[ numDiagSig_u16 ].idxIoExtSig_cu16 );
        }
        else
        {
            /* Signal Id out of range */
            RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_REQSWTOFFMODEDIAG,
                    RBA_IODIAGHLFBR_E_PARAM_INVLDSIGIDX)
        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_REQSWTOFFMODEDIAG, RBA_IODIAGHLFBR_E_PARAM_NOINIT)
    }

    return (stRetVal);

}

#define RBA_IODIAGHLFBR_STOP_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H

#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */

