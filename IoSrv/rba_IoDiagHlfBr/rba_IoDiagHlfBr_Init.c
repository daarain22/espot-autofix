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
#define  RBA_IODIAGHLFBR_START_SEC_CODE_SLOW
#include RBA_IODIAGHLFBR_MEMMAP_H
/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] idConfigSet_cpcu8 Pointer to ID of the selected post-build configuration data set
 */
FUNC(void, RBA_IODIAGHLFBR_CODE_SLOW) rba_IoDiagHlfBr_Init(
        CONSTP2CONST(rba_IoDiagHlfBr_ConfigType, AUTOMATIC, RBA_IODIAGHLFBR_APPL_CONST) idConfigSet_cpcu8
    )
{
    if( NULL_PTR == idConfigSet_cpcu8 )
    {
        /* Pointer to ID of the selected post-build config data set is NULL */
        RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_INIT, RBA_IODIAGHLFBR_E_PARAM_CONFIG)
    }
    else if( RBA_IODIAGHLFBR_CONFIGSETCOUNT <= (*idConfigSet_cpcu8)  )
    {
        /* Id of post-build config set is out of the number of existing post-build config data sets */
        RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_INIT, RBA_IODIAGHLFBR_E_PARAM_OUTOFRANGE)
    }
    else if( rba_IoDiagHlfBr_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* Pointer to selected post-build configuration data set already initialized -> illegal re-init */
        RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_INIT, RBA_IODIAGHLFBR_E_SEQ_REINIT)
    }
    else
    {
        rba_IoDiagHlfBr_Prv_PbConfig_pcst = &rba_IoDiagHlfBr_ConfigSet_cast[ (*idConfigSet_cpcu8) ];
    }
}
#define  RBA_IODIAGHLFBR_STOP_SEC_CODE_SLOW
#include RBA_IODIAGHLFBR_MEMMAP_H


#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */

