/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
</RBHead>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Svbb.h"
#include "rba_Svbb_rba_SvbbXcp.h"
#include "rba_SvbbXcp_Prv.h"


#if (RBA_SVBB_XCP_ENABLE != 0)

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

uint8 rba_SvbbXcp_ctMissingStimData_au8[RBA_SVBB_XCP_NUM_STIMEVENTS];
uint8 rba_SvbbXcp_stEnable;

#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_SvbbXcp_Monitor
 *
 * rba_SvbbXcp_Monitor is called from SvbbXcp_Statemachine
 * It monitors, that task delay is not getting bigger than allowed
 *
 * \param   no parameter
 * \return  true|false
 ***************************************************************************************************
 */
uint32 rba_SvbbXcp_Monitor(void)
{
    uint32 stCheck_u32 = 1uL; // success is default value

    uint32 MaxLostRaster_u32 = RBA_SVBB_XCP_MAX_LOST_RASTER;
    uint32 ct_u32;

    for (ct_u32=0uL; ct_u32<RBA_SVBB_XCP_NUM_STIMEVENTS; ct_u32++)
    {
        if (rba_SvbbXcp_ctMissingStimData_au8[ct_u32] > MaxLostRaster_u32)
        {
            stCheck_u32 = 0uL; // stimData is missing
            break;
        }
    }

    return stCheck_u32;
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (RBA_SVBB_XCP_ENABLE != 0) */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
