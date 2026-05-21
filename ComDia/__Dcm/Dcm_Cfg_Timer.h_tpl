/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:H_TPL$
* $Name______:Dcm_Cfg_Timer$
* $Variant___:AR40.8.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/



#ifndef _DCM_CFG_TIMER_H
#define _DCM_CFG_TIMER_H

/* This file shall be used only when the OS Timer is configured as AutosarSpecific/ProjectSpecific
 * This template shows the implementation for using Autosar OS, Project Specific OS and also Mcu counter ,
 * The user shall take full responsibility of using this template
 * If the project wants to use, Autosar OS, please include the file Os.h
 * If the project wants to use, mcu counter, then include file mcu.h
 * If the project wants to use project specific os, then include file os_bsw.h
 */


#if( DCM_CFG_OSTIMER_USE != FALSE )
/*TESTCODE-START
#ifndef TEST_OS_COUNTER
TESTCODE-END*/
#error "configure the Os timer macros according to your project requirements and remove this error code"
/*TESTCODE-START
#endif
TESTCODE-END*/

#include "ComStack_Types.h"

/**
 * @ingroup DCM_TPL
 * Dcm_GetCounterValue :
 * This function get the OS ticks for the autosar specific/Mcu OS counter \n
 *
 * @param[in]     CounterId      OS timer counter Id
 *
 * @param[out]     Value          OS tick count
 *
 * @retval     E_OK	:	If OS ticks are proper
 * @retval     E_NOT_OK :	If OS ticks are not proper
 *
 */

/* Sample implementation for Autosar OS*/
#include "Os.h"
LOCAL_INLINE FUNC(Std_ReturnType,DCM_APPL_CODE) Dcm_GetCounterValue(VAR(CounterType,AUTOMATIC) CounterId, P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) Value);
LOCAL_INLINE FUNC(Std_ReturnType,DCM_APPL_CODE) Dcm_GetCounterValue(VAR(CounterType,AUTOMATIC) CounterId, P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) Value)
{
    VAR(Std_ReturnType,AUTOMATIC) retval_u8;
    VAR(TickType,AUTOMATIC) timer;
    if(GetCounterValue(CounterId, &timer) == E_OK)
    {
    	retval_u8 = E_OK;
    }
    else
    {
    	retval_u8 = E_NOT_OK;
    }
	*Value=(uint32)timer;
    /*TESTCODE-START
    retval_u8 = DcmTest_McuCounter(CounterId,Value);
    TESTCODE-END*/
    return (retval_u8);
}

/* Sample implementation for Mcu Counter usage */

/* #include "Mcu_Rb_SystemTimer.h"

#include "Mcu.h"


LOCAL_INLINE (Std_ReturnType,DCM_APPL_CODE) Dcm_GetCounterValue(P2CONST(void, AUTOMATIC, DCM_APPL_DATA) CounterId,P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) Value);
LOCAL_INLINE (Std_ReturnType,DCM_APPL_CODE) Dcm_GetCounterValue(P2CONST(void, AUTOMATIC, DCM_APPL_DATA) CounterId,P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) Value)
{
	VAR(Std_ReturnType,AUTOMATIC) retval_u8;
	(void) CounterId;
    *Value = Mcu_Rb_GetTIM0;

	if(*Value != 0)
	{
   	   retval_u8 = E_OK;
	}
	else
	{
   	   retval_u8 = E_NOT_OK;
	}
	return (retval_u8);

}
*/

/*Sample implementation for project specific os*/
/*
#include "os_bsw.h"
*/
#endif
#endif /* _DCM_CFG_TIMER_H*/
