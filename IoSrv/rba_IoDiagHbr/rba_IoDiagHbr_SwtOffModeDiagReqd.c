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
 ***********************************************************************************************************
 * \rba_IoDiagHbr_SwtOffModeDiagReqd
 * \brief Function returns if switch off mode diagnosis is required for detection of any error.
 *        If yes, then for which errors it is required (bit coded).
 * \param[in]       idSignal_cu16         Signal identifier of the Hbr signal.
 * \param[in,out]   stSwtOffModeDiagReqd result pointer contains
 *                                       == 0x00 - Switch-off mode diagnosis not needed for any error.
 *                                       != 0x00 - Switch-off mode diagnosis needed for atleast one error
 *                                       == 0x01 - Switch-off mode diagnosis needed for detection of OL
 *
 *                                       +------+------+------+------+------+------+------+------+
 *                                       + bit7 + bit6 + bit5 + bit4 + bit3 + bit2 + bit1 + bit0 +
 *                                       +------+------+------+------+------+------+------+------+
 *                                       +  ------------Currently not used -------------  +  OL  +
 *                                       +------+------+------+------+------+------+------+------+
 *                                       +  0   +   0  +   0  +   0  +   0  +   0  +   0  +  1/0 +
 *                                       +------+------+------+------+------+------+------+------+
 *                                       bit value '1' indicates switchoff mode diagnosis needed to
 *                                       detect the corresponding error
 *                                       bit value '0' indicates switchoff mode diagnosis is not needed to
 *                                       detect the corresponding error
 *
 * \retval E_OK     Result pointer contains a    valid value.
 * \retval E_NOT_OK Result pointer contains an invalid value.
 ***********************************************************************************************************
 */
/* Function to check whether swicth off mode diagnosis is required for detecting any error */
/* MISRA RULE 16.4 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_SwtOffModeDiagReqd (
        const uint16 idSignal_cu16,
        CONSTP2VAR( uint8, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stSwtOffModeDiagReqd_cpu8
    )
{
    Std_ReturnType stRetVal;       /* Local variable for return value of this function*/
    uint16         numDiagSig_u16; /* Local variable for Diagosis Signal */

    stRetVal = E_NOT_OK; /* Initialise return value to "Result pointer contains an invalid value." */

    if ( NULL_PTR != rba_IoDiagHbr_Prv_PbConfig_pcst )
    {
        /* check NULL output pointer */
        if( NULL_PTR != stSwtOffModeDiagReqd_cpu8)
        {
            /* Initialise result to "switchoff mode diagnosis not required for any error" */
            *stSwtOffModeDiagReqd_cpu8 = RBA_IODIAGHBR_RB_SWTOFFMODEDIAGREQD_NO;

            /* check range of the Signal Id*/
            if( RBA_IODIAGHBR_SIG_ID_IS_IN_RANGE( idSignal_cu16 ))
            {
                /* get diagnosis signal number */
                numDiagSig_u16 = rba_IoDiagHbr_Prv_PbConfig_pcst->hbrSignalConfig_cpcau16[ idSignal_cu16 ];

                /* Call Switch off mode diagnosis required function of the corresponding driver
                 * for the particular powerstage */
                stRetVal = rba_IoDiagHbr_DiagSignalConfig_cast[ numDiagSig_u16 ].
                         adrDevIf_cpcst-> SwtOffModeDiagReq_pfct(
                         rba_IoDiagHbr_DiagSignalConfig_cast[ numDiagSig_u16 ].idxIoExtSig_cu16,
                         stSwtOffModeDiagReqd_cpu8);
            }
            else
            {
                /* Signal Id out of range */
                RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_SWTOFFMODEDIAGREQD,
                        RBA_IODIAGHBR_E_PARAM_INVLDSIGIDX)

            }
        }
        else
        {
            /* output pointer is NULL */
            RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_SWTOFFMODEDIAGREQD,
                    RBA_IODIAGHBR_E_PARAM_NULLPOINTER)
        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_SWTOFFMODEDIAGREQD,
                RBA_IODIAGHBR_E_PARAM_NOINIT)
    }

    return (stRetVal);

}


#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */


