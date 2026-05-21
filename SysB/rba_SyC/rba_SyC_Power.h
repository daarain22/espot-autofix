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


/**
 * \file rba_SyC_Power.h
 * \addtogroup rba_SyC_Power
 * \brief System Control Power Supply Device Handling Header
 *
 * @{
 */

#ifndef RBA_SYC_POWER_H_
#define RBA_SYC_POWER_H_

#include "Std_Types.h"

// service ids
#define RBA_SYC_POWER_INIT_SERVICE_ID                       (80)
#define RBA_SYC_POWER_MAINFUNCTION_SERVICE_ID               (81)


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

FUNC(void, AUTOMATIC) rba_SyC_Power_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_Power_MainFunction(void);

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_POWER_H_ */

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
