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

#ifndef RBA_SYC_OBSERVATIONCOUNTERS_H_
#define RBA_SYC_OBSERVATIONCOUNTERS_H_

/**
 * \file rba_SyC_ObservationCounters.h
 * \addtogroup rba_SyC_ObservationCounters
 * \brief System Control header for Observatrion Counter Instances.
 *
 * @{
 */
#include "rba_SyC_ObservationCounters_Cfg.h"
#include "rba_SyC_ObservationCounter_Types.h"
#include "NvM.h"


/* service ids */
#define RBA_SYC_OBSERVATIONCOUNTERS_INIT_SERVICE_ID                             (140)
#define RBA_SYC_OBSERVATIONCOUNTERS_MAINFUNCTION_SERVICE_ID                     (141)


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

FUNC(void, AUTOMATIC) rba_SyC_ObservationCounters_PreInit(void);
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounters_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounters_MainFunction(void);
FUNC(void, AUTOMATIC) rba_SyC_ObservationCounters_Shutdown(void);



#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_OBSERVATIONCOUNTERS_H_ */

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
