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
#include "rba_IoDiagSmrtDev.h"

#if( RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagSmrtDev_Prv.h"

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IODIAGSMRTDEV_START_SEC_CODE_SLOW
#include RBA_IODIAGSMRTDEV_MEMMAP_H
/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */
FUNC(void, RBA_IODIAGSMRTDEV_CODE_SLOW) rba_IoDiagSmrtDev_Init(
    CONSTP2CONST( rba_IoDiagSmrtDev_ConfigType, AUTOMATIC, RBA_IODIAGSMRTDEV_APPL_CONST) idConfigSet_cpcu8
    )
{
    if ( NULL_PTR == idConfigSet_cpcu8 )
    {
        /* This rba_IoDiagSmrtDev implementation only supports post-build configuration */
        RBA_IODIAGSMRTDEV_DET_REPORTERROR( RBA_IODIAGSMRTDEV_SERVICE_ID_INIT, RBA_IODIAGSMRTDEV_E_PARAM_CONFIG )
    }
    else if (( *idConfigSet_cpcu8 == RBA_IODIAGSMRTDEV_NUM_CONFIGSETS  )
             || ( *idConfigSet_cpcu8 > RBA_IODIAGSMRTDEV_NUM_CONFIGSETS  ))
    {
        /* Id of post-build config set is out of the number of existing post-build config data sets */
        RBA_IODIAGSMRTDEV_DET_REPORTERROR( RBA_IODIAGSMRTDEV_SERVICE_ID_INIT,
                                           RBA_IODIAGSMRTDEV_E_PARAM_OUT_OF_RANGE )
    }
    else if ( rba_IoDiagSmrtDev_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* Pointer to selected post-build configuration data set already initialized -> illegal re-init */
        RBA_IODIAGSMRTDEV_DET_REPORTERROR( RBA_IODIAGSMRTDEV_SERVICE_ID_INIT, RBA_IODIAGSMRTDEV_E_SEQ_REINIT )
    }
    else
    {
        rba_IoDiagSmrtDev_Prv_PbConfig_pcst = &rba_IoDiagSmrtDev_ConfigSet_cast[ *idConfigSet_cpcu8 ];
    }
}
#define  RBA_IODIAGSMRTDEV_STOP_SEC_CODE_SLOW
#include RBA_IODIAGSMRTDEV_MEMMAP_H


#endif /* RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE */
