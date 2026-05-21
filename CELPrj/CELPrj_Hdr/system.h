/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
*************************************************************************
</RBHead>*/



#ifndef _SYSTEM_H
#define _SYSTEM_H

/**
 **************************************************************************************************
 *  This headerfile is an adapter to include common.h in MDG1 projects. BC: MO is using system.h.
 *  BC: MO should be updated to include common.h. This adapter is a temporary solution until updated BC: MO is released
 ***************************************************************************************************
 */


/*--------------------------------------------------------------------------------------------------
 
 



 * Includes
 *--------------------------------------------------------------------------------------------------
 */

#include "common.h"

/*      Include of Service library                                              */

#include    "srv.h"

/*      Include of ascet adapters                                               */
#include "cdgen.h"

/*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */
/* MISRA RULE 3412 VIOLATION: Macro definition is correct  */

#define TURN_ON_DEL(Cond, DelayTim, Kx_DELAYTIM, OutBit)    \
    if ( (Cond) )                                           \
    {                                                       \
        if ( (DelayTim) != 0 )                              \
        {                                                   \
            (DelayTim)--;                                   \
        }                                                   \
        else                                                \
        {                                                   \
            SET_##OutBit;                                   \
        }                                                   \
    }                                                       \
    else                                                    \
    {                                                       \
        (DelayTim) = (Kx_DELAYTIM);                         \
        CLR_##OutBit;                                       \
    }
/************************************************************************/
/* macro for TurnOffDelay                                               */
/************************************************************************/
/* - do not use signed values for DelayTim or Kx_DELAYTIM               */
/* - define OutBit only as static or global                             */
/* - OutBit is only the Bit-name without Macro-Extension (e.g.: B_out)  */
/* - it is necessary to load DelayTim with Kx_DELAYTIM in ini-process   */
/* - setting of OutBit in ini-process depends on FDEF                   */
/************************************************************************/

/* MISRA RULE 3412 VIOLATION: Macro definition is correct  */

#define TURN_OFF_DEL(Cond, DelayTim, Kx_DELAYTIM, OutBit)   \
    if ( (Cond) )                                           \
    {                                                       \
        (DelayTim) = (Kx_DELAYTIM);                         \
        SET_##OutBit;                                       \
    }                                                       \
    else                                                    \
    {                                                       \
        if ( (DelayTim) != 0 )                              \
        {                                                   \
            (DelayTim)--;                                   \
        }                                                   \
        else                                                \
        {                                                   \
            CLR_##OutBit;                                   \
        }                                                   \
    }

/************************************************************************/
/* macro for TurnOnDelay with variable time during counting             */
/************************************************************************/
/* - define OutBit only as static or global                             */
/* - OutBit is only the Bit-name without Macro-Extension (e.g.: B_out)  */
/* - setting of OutBit in ini-process depends on FDEF                   */
/************************************************************************/

/* MISRA RULE 3412 VIOLATION: Macro definition is correct  */

#define TURN_ON_DEL_VAR(Cond, DelayTim, Kx_DELAYTIM, OutBit)    \
    if ( (Cond) )                                               \
    {                                                           \
        if ( (DelayTim) < (Kx_DELAYTIM))                        \
        {                                                       \
            (DelayTim)++;                                       \
        }                                                       \
        else                                                    \
        {                                                       \
            SET_##OutBit;                                       \
        }                                                       \
    }                                                           \
    else                                                        \
    {                                                           \
        (DelayTim) = 0;                                         \
        CLR_##OutBit;                                           \
    }

/************************************************************************/
/* macro for TurnOffDelay with variable time during counting            */
/************************************************************************/
/* - define OutBit only as static or global                             */
/* - OutBit is only the Bit-name without Macro-Extension (e.g.: B_out)  */
/* - setting of OutBit in ini-process depends on FDEF                   */
/************************************************************************/

/* MISRA RULE 3412 VIOLATION: Macro definition is correct  */

#define TURN_OFF_DEL_VAR(Cond, DelayTim, Kx_DELAYTIM, OutBit)   \
    if ( (Cond) )                                               \
    {                                                           \
        (DelayTim) = 0;                                         \
        SET_##OutBit;                                           \
    }                                                           \
    else                                                        \
    {                                                           \
        if ( (DelayTim) < (Kx_DELAYTIM) )                       \
        {                                                       \
            (DelayTim)++;                                       \
        }                                                       \
        else                                                    \
        {                                                       \
            CLR_##OutBit;                                       \
        }                                                       \
    }


#endif /* _SYSTEM_h*/
