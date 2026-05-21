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
 *************************************************************************
</RBHead>*/

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPs_Prv.h"


/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CODE_SLOW
#include RBA_IODIAGPS_MEMMAP_H
/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */
FUNC( void, RBA_IODIAGPS_CODE_SLOW ) rba_IoDiagPs_Init(
    CONSTP2CONST( rba_IoDiagPs_ConfigType, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) idConfigSet_cpcu8 )
{
    if ( NULL_PTR == idConfigSet_cpcu8 )
    {
        /* This rba_IoDiagPs implementation only supports post-build configuration */
        RBA_IODIAGPS_DET_REPORTERROR( RBA_IODIAGPS_SERVICE_ID_INIT, RBA_IODIAGPS_E_PARAM_CONFIG )
    }
    else if (( *idConfigSet_cpcu8 == RBA_IODIAGPS_NUM_CONFIGSETS  )
            || ( *idConfigSet_cpcu8 > RBA_IODIAGPS_NUM_CONFIGSETS  ))
    {
        /* Id of post-build config set is out of the number of existing post-build config data sets */
        RBA_IODIAGPS_DET_REPORTERROR( RBA_IODIAGPS_SERVICE_ID_INIT, RBA_IODIAGPS_E_PARAM_OUT_OF_RANGE )
    }
    else if ( rba_IoDiagPs_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* Pointer to selected post-build configuration data set already initialized -> illegal re-init */
        RBA_IODIAGPS_DET_REPORTERROR( RBA_IODIAGPS_SERVICE_ID_INIT, RBA_IODIAGPS_E_SEQ_REINIT )
    }
    else
    {
        rba_IoDiagPs_Prv_PbConfig_pcst = &rba_IoDiagPs_ConfigSet_cast[ *idConfigSet_cpcu8 ];
    }
}
#define  RBA_IODIAGPS_STOP_SEC_CODE_SLOW
#include RBA_IODIAGPS_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
