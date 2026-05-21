/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:rba_Runtime_Cfg_SchM$
 * $Variant___:AR40.7.2.0_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_RUNTIME_CFG_SCHM_H_
#define RBA_RUNTIME_CFG_SCHM_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

/* If BSW Service (BswSrv) is available, include its header here and all the settings are done automatically
 * If not please insert settings below */
#include "rba_BswSrv.h"

/*
 ***********************************************************************************************************************
 * Preprocessor defines
 ***********************************************************************************************************************
 */

/* Note on exclusive area "CtrlMeasure":
 * This lock secures the controlled measures from measurements that could take place in a preemption
 * It must not lock other cores and should disable all interrupts on local core
 * If no CAT 1 interrupts will be measured it would be enough to only lock on OS level
 * It is likely that it is uses from different cores at the same time
 */
# define SchM_Enter_rba_Runtime_CtrlMeasure() rba_BswSrv_SuspendCoreLocalInt()
# define  SchM_Exit_rba_Runtime_CtrlMeasure()  rba_BswSrv_ResumeCoreLocalInt()

/* Note on exclusive area "CtrlTrigger":
 * This lock secures the controlled sample generation from measurements that could take place in a preemption
 * It must not lock other cores and should disable all interrupts on local core
 * If no CAT 1 interrupts will be measured it would be enough to only lock on OS level
 * This is for sure not used nested on the same core and only used from one core
 */
# define SchM_Enter_rba_Runtime_CtrlTrigger() rba_BswSrv_SuspendCoreLocalInt()
# define  SchM_Exit_rba_Runtime_CtrlTrigger()  rba_BswSrv_ResumeCoreLocalInt()

/* Note on exclusive area "MTMeasure":
 * This lock secures the MT measures from measurements that could take place in a preemption
 * It must not lock other cores and should disable all interrupts on local core
 * If no CAT 1 interrupts will be measured it would be enough to only lock on OS level
 * It is likely that it is uses from different cores at the same time
 */
# define SchM_Enter_rba_Runtime_MTMeasure() rba_BswSrv_SuspendCoreLocalInt()
# define  SchM_Exit_rba_Runtime_MTMeasure()  rba_BswSrv_ResumeCoreLocalInt()

/* Typedef for unsigned long long is in BsvSrv */

/* Which algorithm should be used to calculate load per 64k
 * Count leading zeros will use a 32 bit divide but the core should provide a special assembler command for this
 * Default uses 64 bit divide */
# define RBA_RUNTIME_USE_COUNT_LEADING_ZEROS_ALGO STD_ON

/* "CountLeadingZero" algo */
# define rba_Runtime_CountLeadingZero32(x) rba_BswSrv_CountLeadingZero32(x)

/* No operation */
# define RBA_RUNTIME_NOP RBA_BSWSRV_NOP

#endif /* #ifndef RBA_RUNTIME_CFG_SCHM_H_ */

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/

