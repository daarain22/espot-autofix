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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPwr_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_CODE_SLOW
#include RBA_IODIAGPWR_MEMMAP_H
/*!
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcst Pointer to the selected configuration data set
 */
FUNC(void, RBA_IODIAGPWR_CODE_SLOW) rba_IoDiagPwr_Init(
        CONSTP2CONST( rba_IoDiagPwr_ConfigType, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST ) idConfigSet_cpcu8 )
{
    if ( NULL_PTR == idConfigSet_cpcu8 )
    {
        /* This rba_IoDiagPwr implementation only supports post-build configuration */
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_INIT, RBA_IODIAGPWR_E_PARAM_CONFIG )
    }
    else if ( *idConfigSet_cpcu8 >= RBA_IODIAGPWR_NUM_CONFIGSETS  )
    {
        /* Id of post-build config set is out of the number of existing post-build config data sets */
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_INIT, RBA_IODIAGPWR_E_PARAM_OUT_OF_RANGE )
    }
    else if( rba_IoDiagPwr_Prv_PbConfig_pcst != NULL_PTR )
    {
        /* Pointer to selected post-build configuration data set already initialized -> illegal re-init */
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_INIT, RBA_IODIAGPWR_E_SEQ_REINIT )
    }
    else
    {
        rba_IoDiagPwr_Prv_PbConfig_pcst = &rba_IoDiagPwr_ConfigSet_cast[ *idConfigSet_cpcu8 ];
    }
}

#define  RBA_IODIAGPWR_STOP_SEC_CODE_SLOW
#include RBA_IODIAGPWR_MEMMAP_H

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */

/*
*! @}
*/
