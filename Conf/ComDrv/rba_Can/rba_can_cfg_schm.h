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
* $Domain____:BASD$
* $Namespace_:\Comp\rba_Can$
* $Class_____:H_TPL$
* $Name______:rba_Can_Cfg_SchM$
* $Variant___:AR40_MPC57.3.2.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_CAN_CFG_SCHM_H
#define RBA_CAN_CFG_SCHM_H

// ---- Includes --------------------------------------------------------------
#include "rba_Can_Cfg_Time.h"
#include "rba_BswSrv.h"
/*If Rte is used for schm_can.h code generation then the below header file inclusion has to be enabled*/
#include "SchM_Can.h"

static rba_BswSrv_Lock_to rba_Can_Lock_st;

/*The integrator shall implement the particular services which disables only the
specific interrupts which are required to lock during CAN Init*/
#define SchM_Enter_CAN_INIT_LOCK()			RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_CAN_INIT_LOCK()			RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* The integrator shall implement the particular services for this NoNest locks  */
/* This different NoNest locks are created for different functionality. User has to map to the required system locks */

#define SchM_Enter_Can_SetBaud_NoNest()     RBA_BSWSRV_GET_LOCK_NONEST(&rba_Can_Lock_st)
#define SchM_Exit_Can_SetBaud_NoNest()      RBA_BSWSRV_RELEASE_LOCK_NONEST(&rba_Can_Lock_st)

#define SchM_Enter_Can_Tx_NoNest()          RBA_BSWSRV_GET_LOCK_NONEST(&rba_Can_Lock_st)
#define SchM_Exit_Can_Tx_NoNest()           RBA_BSWSRV_RELEASE_LOCK_NONEST(&rba_Can_Lock_st)

#define SchM_Enter_Can_StartStop_NoNest()   RBA_BSWSRV_GET_LOCK_NONEST(&rba_Can_Lock_st)
#define SchM_Exit_Can_StartStop_NoNest()    RBA_BSWSRV_RELEASE_LOCK_NONEST(&rba_Can_Lock_st)

#define SchM_Enter_Can_Rx_NoNest()          RBA_BSWSRV_GET_LOCK_NONEST(&rba_Can_Lock_st)
#define SchM_Exit_Can_Rx_NoNest()           RBA_BSWSRV_RELEASE_LOCK_NONEST(&rba_Can_Lock_st)

#define SchM_Enter_Can_EnaDisIntr_NoNest()  RBA_BSWSRV_GET_LOCK_NONEST(&rba_Can_Lock_st)
#define SchM_Exit_Can_EnaDisIntr_NoNest()   RBA_BSWSRV_RELEASE_LOCK_NONEST(&rba_Can_Lock_st)

#endif /* RBA_CAN_CFG_SCHM_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
*
* AR40_MPC57.3.2.0; 1     27.09.2013 HMA2KOR
*   corrections
*
* AR40_MPC57.3.2.0; 0     26.09.2013 HMA2KOR
*   CSCRM00545266- Multicore, CSCRM00523765- Memmap support
*
* AR40_MPC57.3.0.0; 1     24.06.2013 HMA2KOR
*   corrections
*
* AR40_MPC57.3.0.0; 0     20.06.2013 HMA2KOR
*   Postbuild support.
*
* $
*********************************************************************************************************
</BASDKey>*/
