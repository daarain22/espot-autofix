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

#ifndef RBA_SVBB_RBA_SVBB_PROT_H
#define RBA_SVBB_RBA_SVBB_PROT_H

#define RBA_SVBB_STIMULATION_DISABLED 0x01uL
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Std_Types.h"


#include "rba_Svbb_Types.h"

#include "rba_Svbb_Cfg.h"






#if (RBA_SVBB_ENABLE == 1)


#include "rba_Reset.h"


/*
 *
 ***************************************************************************************************
 * Types
 ***************************************************************************************************
 */

#if (RBA_SVBB_ETK_ENABLE != 0)
#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
#define RBA_SVBB_ENABLE_REQUIRED_BY_ETK   1
#endif
#endif


#if ( defined(RBA_SVBB_ENABLE_REQUIRED_BY_ETK) || (RBA_SVBB_XCP_ENABLE != 0) )


/* Used for rba_SvbbEtk_Enable_C and for rba_SvbbXcp_Enable_C */
typedef enum
{
    RBA_SVBB_DISABLE_E            = 0,
    RBA_SVBB_ENABLE_NOW_E         = 1,
    RBA_SVBB_ENABLE_ALWAYS_E      = 2,
    RBA_SVBB_ENABLE_AFTER_RESET_E = 3
    #if RBA_SVBB_ETK_ENABLE == 1
    #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
    ,RBA_SVBB_DISABLE_FINALLY_E   = 4
    #endif /* (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1) */
    #endif /* RBA_SVBB_ETK_ENABLE == 1 */

} rba_Svbb_Enable_ten;
/* ( defined(RBA_SVBB_ENABLE_REQUIRED_BY_ETK) || (RBA_SVBB_XCP_ENABLE != 0) ) */
#endif



/* Reset information is build this way:
 *
 *                   Source (for example: Etk, Xcp)
 *                   |
 *                   | Resaon (Raster loss, Bypass stopped)
 *                   | |
 *                   | |  Additional Information (for example SP-Number, which caused Reset)
 *                   | |  ||
 * ResetValue_u32 0x01020066 -->
 *
 */

#define RBA_SVBB_RESET_ETK 0x01uL
#define RBA_SVBB_RESET_XCP 0x02uL

#define RBA_SVBB_RESET_ETK_RP_STOPPED       0x01uL
#define RBA_SVBB_RESET_ETK_RP_RASTER_LOSS   0x02uL

#define RBA_SVBB_RESET_XCP_STANDARD         0xFFuL

#define rba_Svbb_SWResetRequest(x) rba_Reset_Request(RBA_RESET_RBA_SVBB_E, RBA_RESET_RBA_SVBB_FINISH_E, (uint32)(x))

/*
 ***************************************************************************************************
 * variables
 ***************************************************************************************************
 */
#define  RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

extern uint8 rba_Svbb_stDisableActivation_u8;

#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"


/*
 ***************************************************************************************************
 * functions
 ***************************************************************************************************
 */
#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

extern uint32 rba_Svbb_EcuSecuIsActive(void);

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/* (RBA_SVBB_ENABLE == 1) */
#endif


/* RBA_SVBB_RBA_SVBB_PROT_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
