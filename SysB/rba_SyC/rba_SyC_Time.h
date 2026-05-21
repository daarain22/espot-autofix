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


#ifndef RBA_SYC_TIME_H_
#define RBA_SYC_TIME_H_

#include "rba_SyC_Environment_Cfg.h"


/* mapping of APIs providing time to internal used symbols */

#include "Mcu.h"
#include "rba_Reset.h"

#ifndef RBA_SYC_TIME_USE_32BIT

#include "Efx.h" // 64 bit division


/* normal resolution time */
typedef rba_BswSrv_uint64                               rba_SyC_Time_Ticks_t;
typedef uint32                                          rba_SyC_Time_10ms_t;            //resolution: 10ms; overflow after approx. 497 days !!

#else

/* normal resolution time */
typedef uint32 rba_SyC_Time_Ticks_t;                    // with TIM4@80MHz: overflow after approx. 41 days; resolution: < 1 ms
typedef uint32 rba_SyC_Time_10ms_t;                     //resolution: 10ms; overflow after approx 497 days !!

/* RBA_SYC_TIME_CFG_H_ */
#endif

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
