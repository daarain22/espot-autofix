/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/
 
#ifndef CAN_CFG_SCHM_H
#define CAN_CFG_SCHM_H

// ---- Includes --------------------------------------------------------------
#include "rba_BswSrv.h"


/* -------------------------------------------------------------------------- */
/*                               CAN Interface                                */
/* -------------------------------------------------------------------------- */
#define CANIF_CODE              /* Code */

/* -------------------------------------------------------------------------- */
/*                               CAN Module                                */
/* -------------------------------------------------------------------------- */
#define CAN_CFG_CONST        /* Configuration constants that CanDrv either owns or has a pointer to */
#define CAN_UPPER_READONLY   /* Data provided by an upper layer. CanDrv never modifies the data, but the data may be in either ROM or RAM */

/* Generic Macros to access any exclusive area of Can */
#define SchM_Enter_Can(CAN_EXCLUSIVE_AREA)        SchM_Enter_Can_##CAN_EXCLUSIVE_AREA
#define SchM_Exit_Can(CAN_EXCLUSIVE_AREA)         SchM_Exit_Can_##CAN_EXCLUSIVE_AREA

/* The integrator shall implement the particular services SchM_Enter and SchM_Exit.  */
#define SchM_Enter_Can_RESOURCE     rba_BswSrv_GetLockCommon()
#define SchM_Exit_Can_RESOURCE      rba_BswSrv_ReleaseLockCommon()

/*The integrator shall implement the particular services which disables only the
specific interrupts which are required to lock during CAN Init*/
#define SchM_Enter_CAN_INIT_LOCK()
#define SchM_Exit_CAN_INIT_LOCK()


#endif /* CAN_CFG_SCHM_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:$
*********************************************************************************************************
</BASDKey>*/
