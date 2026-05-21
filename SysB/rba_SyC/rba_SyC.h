/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


#ifndef RBA_SYC_H
#define RBA_SYC_H


/**
 * \rba_comp rba_SyC
 * \ingroup SysB
 * \brief System Control for MDG1
 * \image html rba_SyC.png
 *  @{
 */


// Module IDs
#define RBA_SYC_VENDOR_ID   (6)
#define RBA_SYC_MODULE_ID   (0x8002)
#define RBA_SYC_INSTANCE_ID (0)

// Autosar versions
#define RBA_SYC_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_SYC_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_SYC_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_SYC_SW_MAJOR_VERSION (7)
#define RBA_SYC_SW_MINOR_VERSION (0)
#define RBA_SYC_SW_PATCH_VERSION (0)


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

// Check Autosar version
#include "Std_Types.h"
#if ( (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION)) || (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION)) || (!defined(STD_TYPES_AR_RELEASE_REVISION_VERSION)) )
    #error "Autosar version information missing or incomplete"
#else
    #if ( (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_SYC_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_SYC_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_REVISION_VERSION > RBA_SYC_AR_RELEASE_REVISION_VERSION) )
        #error "Autosar version mismatch between component and configuration"
    #endif
#endif


/* infrastructure */
#include "rba_SyC_Rte.h"

/* sub components */
#include "rba_SyC_States.h"
#include "rba_SyC_States_Init.h"
#include "rba_SyC_States_Wait.h"
#include "rba_SyC_States_PrepareDrive.h"
#include "rba_SyC_States_PostDrive.h"
#include "rba_SyC_States_PrepareShutdown.h"

#include "rba_SyC_Power.h"
#include "rba_SyC_PowerOn.h"
#include "rba_SyC_PowerOff.h"

#include "rba_SyC_ShutdownServices.h"

#include "rba_SyC_EcuOffTime.h"
#include "rba_SyC_WakeupTimer.h"
#include "rba_SyC_PowerUnderVoltage.h"

#include "rba_SyC_ObservationCounters.h"
#include "rba_SyC_User.h"


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */



/*! @} */

/* RBA_SYC_H */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
