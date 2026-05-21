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
 ***********************************************************************************************************
 * \rba_IoDiagHlfBr_SwtOffModeDiagReqd
 * \brief Function returns if switch off mode diagnosis is required for detection of any error.
 *        If yes, then for which errors it is required (bit coded).
 * \param[in]       idSignal_cu16         Signal identifier of the HlfBr signal.
 * \param[out]   stSwtOffModeDiagReqd result pointer contains
 *                                       == 0x00 - Switch-off mode diagnosis not needed for any error.
 *                                       != 0x00 - Switch-off mode diagnosis needed for at least one error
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
FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_SwtOffModeDiagReqd (
        const rba_IoSigHlfBr_idSignal_tu16 idSignal_cu16,
        CONSTP2VAR( uint8, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stSwtOffModeDiagReqd_cpu8
    )
{
    Std_ReturnType stRetVal;       /* Local variable for return value of this function*/
    uint16         numDiagSig_u16; /* Local variable for diagnosis signal */

    stRetVal = E_NOT_OK; /* Initialise return value to "Result pointer contains an invalid value." */

    if ( NULL_PTR != rba_IoDiagHlfBr_Prv_PbConfig_pcst )
    {
        /* check NULL output pointer */
        if( NULL_PTR != stSwtOffModeDiagReqd_cpu8)
        {
            /* Initialise result to "switchoff mode diagnosis not required for any error" */
            *stSwtOffModeDiagReqd_cpu8 = RBA_IODIAGHLFBR_RB_SWTOFFMODEDIAGREQD_NO;

            /* check range of the Signal Id*/
            if( RBA_IODIAGHLFBR_SIG_ID_IS_IN_RANGE( idSignal_cu16 ))
            {
                /* get diagnosis signal number */
                numDiagSig_u16 = rba_IoDiagHlfBr_Prv_PbConfig_pcst->hlfBrSignalConfig_cpcau16[ idSignal_cu16 ];

                /* Call Switch off mode diagnosis required function of the corresponding driver
                 * for the particular powerstage */
                stRetVal = rba_IoDiagHlfBr_DiagSignalConfig_cast[ numDiagSig_u16 ].
                         adrDevIf_cpcst-> SwtOffModeDiagReq_pfct(
                         rba_IoDiagHlfBr_DiagSignalConfig_cast[ numDiagSig_u16 ].idxIoExtSig_cu16,
                         stSwtOffModeDiagReqd_cpu8);
            }
            else
            {
                /* Signal Id out of range */
                RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQD,
                        RBA_IODIAGHLFBR_E_PARAM_INVLDSIGIDX)
            }
        }
        else
        {
            /* output pointer is NULL */
            RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQD,
                    RBA_IODIAGHLFBR_E_PARAM_NULLPOINTER)
        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQD,
                RBA_IODIAGHLFBR_E_PARAM_NOINIT)
    }

    return (stRetVal);

}


#define RBA_IODIAGHLFBR_STOP_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H

#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */

