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


#ifndef RBA_SYC_SHUTDOWNSERVICES_H_
#define RBA_SYC_SHUTDOWNSERVICES_H_

/**
 * \file rba_SyC_ShutdownServices.h
 * \addtogroup rba_SyC_ShutdownServices
 * \brief System Control header for Shutdown Services.
 *
 * @{
 */


#include "Std_Types.h"


// service ids
#define RBA_SYC_SHUTDOWNSERVICES_INIT_SERVICE_ID                        (110)
#define RBA_SYC_SHUTDOWNSERVICES_MAINFUNCTION_SERVICE_ID                (111)


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_ShutdownServices_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_ShutdownServices_MainFunction(void);


/* API */
void rba_SyC_ShutdownServices_FetchTimestamp(void);
void rba_SyC_ShutdownServices_StoreTimestamp(void);
void rba_SyC_ShutdownServices_StoreShutdownCounter(void);
void rba_SyC_ShutdownServices_CheckWakeup(void);
uint32 rba_SyC_ShutdownServices_GetTimestamp(void);

/* ISR */
void rba_SyC_ShutdownServices_Isr(void);


#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_SHUTDOWNSERVICES_H_ */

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
