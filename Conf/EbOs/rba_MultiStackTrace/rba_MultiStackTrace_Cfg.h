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
* $Name______:rba_MultiStackTrace_Cfg$
* $Variant___:AR40.8.1.0_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_MULTISTACKTRACE_CFG_H
#define RBA_MULTISTACKTRACE_CFG_H

#include "rba_OsShell_Resources.h"
#include "rba_BswSrv.h"
#include "os.h"
#include "Mcu.h"


/***********************************************************************************************************************
* Defines/Macros
***********************************************************************************************************************/

/***********************************************************************************************************************
* Defines/Macros
***********************************************************************************************************************/

/*********************************************************************/
/** RBA_MULTISTACKTRACE_CFG_ENABLE                                  **/
/** Activates rba_MultiStackTrace component                         **/
/** MDG1 projects: MUST be set to STD_ON                            **/
/*********************************************************************/
#define RBA_MULTISTACKTRACE_CFG_ENABLE          STD_ON

/*********************************************************************/
/** RBA_MULTISTACKTRACE_CFG_ENABLETRACE                             **/
/** Activates stack tracing feature                                 **/
/** MDG1 projects: MUST be set to STD_ON                            **/
/*********************************************************************/
#define RBA_MULTISTACKTRACE_CFG_ENABLETRACE     STD_ON

/*********************************************************************/
/** RBA_MULTISTACKTRACE_CFG_PATTERNINIT                             **/
/** Initializes the stack with the configured pattern               **/
/** MDG1 projects: MUST be set to STD_OFF                           **/
/*********************************************************************/
#define RBA_MULTISTACKTRACE_CFG_PATTERNINIT     STD_OFF

/*********************************************************************/
/** RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE                      **/
/** Defines the pattern for the stack tracing feature.              **/
/** MDG1 projects: MUST be set to 0x00000000UL                      **/
/*********************************************************************/
#define RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE (0x00000000UL)

/*********************************************************************/
/** RBA_MULTISTACKTRACE_CFG_LIMITHIGH                               **/
/** RBA_MULTISTACKTRACE_CFG_LIMITLOW                                **/
/** Defines the check word for the satck limit feature.             **/
/*********************************************************************/
#define RBA_MULTISTACKTRACE_CFG_LIMITHIGH          ((uint32)0x3179656B)  // ascii for "key1"
#define RBA_MULTISTACKTRACE_CFG_LIMITLOW           ((uint32)0x3279656B)  // ascii for "key2"

/*********************************************************************/
/** LOCK MAPPING                                                    **/
/*********************************************************************/
#define rba_MultiStackTrace_SuspendLock()       rba_BswSrv_SuspendCoreLocalInt()
#define rba_MultiStackTrace_ResumeLock()        rba_BswSrv_ResumeCoreLocalInt()

/* the Configuration parameter to set the number of limits allowed to be set by the user */
#define RBA_MULTISTACKTRACE_CFG_NUM_OF_LIMIT    8

/*********************************************************************/
/** Stack description                                               **/
/*********************************************************************/
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

	/* the stack table must have exactly RBA_MULTISTACKTRACE_NUMBEROFSTACK entries */
	#define RBA_MULTISTACKTRACE_NUMBEROFSTACK       6
#if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)
	#define RBA_MULTISTACKTRACE_DEFINE_STACKTABLE \
		{Stack0_CoreId, Stack0_Start, Stack0_End, {Stack0_Limit0, Stack0_Limit1, Stack0_Limit2, Stack0_Limit3, Stack0_Limit4, Stack0_Limit5, Stack0_Limit6, Stack0_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
		{Stack1_CoreId, Stack1_Start, Stack1_End, {Stack1_Limit0, Stack1_Limit1, Stack1_Limit2, Stack1_Limit3, Stack1_Limit4, Stack1_Limit5, Stack1_Limit6, Stack1_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
		{Stack2_CoreId, Stack2_Start, Stack2_End, {Stack2_Limit0, Stack2_Limit1, Stack2_Limit2, Stack2_Limit3, Stack2_Limit4, Stack2_Limit5, Stack2_Limit6, Stack2_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
		{CsaStack0_CoreId, CsaStack0_Start, CsaStack0_End, {CsaStack0_Limit0, CsaStack0_Limit1, CsaStack0_Limit2, CsaStack0_Limit3, CsaStack0_Limit4, CsaStack0_Limit5, CsaStack0_Limit6, CsaStack0_Limit7}, CsaStack0_SkipAddressScan},\
		{CsaStack1_CoreId, CsaStack1_Start, CsaStack1_End, {CsaStack1_Limit0, CsaStack1_Limit1, CsaStack1_Limit2, CsaStack1_Limit3, CsaStack1_Limit4, CsaStack1_Limit5, CsaStack1_Limit6, CsaStack1_Limit7}, CsaStack1_SkipAddressScan},\
		{CsaStack2_CoreId, CsaStack2_Start, CsaStack2_End, {CsaStack2_Limit0, CsaStack2_Limit1, CsaStack2_Limit2, CsaStack2_Limit3, CsaStack2_Limit4, CsaStack2_Limit5, CsaStack2_Limit6, CsaStack2_Limit7}, CsaStack2_SkipAddressScan}
#else
    #define RBA_MULTISTACKTRACE_DEFINE_STACKTABLE \
        {Stack0_CoreId, Stack0_Start, Stack0_End, {Stack0_Limit0, Stack0_Limit1, Stack0_Limit2, Stack0_Limit3, Stack0_Limit4, Stack0_Limit5, Stack0_Limit6, Stack0_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
        {Stack1_CoreId, Stack1_Start, Stack1_End, {Stack1_Limit0, Stack1_Limit1, Stack1_Limit2, Stack1_Limit3, Stack1_Limit4, Stack1_Limit5, Stack1_Limit6, Stack1_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
        {Stack2_CoreId, Stack2_Start, Stack2_End, {Stack2_Limit0, Stack2_Limit1, Stack2_Limit2, Stack2_Limit3, Stack2_Limit4, Stack2_Limit5, Stack2_Limit6, Stack2_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
        {CsaStack0_CoreId, CsaStack0_Start,CsaStack0_End, {CsaStack0_Limit0, CsaStack0_Limit1, CsaStack0_Limit2, CsaStack0_Limit3, CsaStack0_Limit4, CsaStack0_Limit5, CsaStack0_Limit6, CsaStack0_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
        {CsaStack1_CoreId, CsaStack1_Start, CsaStack1_End, {CsaStack1_Limit0, CsaStack1_Limit1, CsaStack1_Limit2, CsaStack1_Limit3, CsaStack1_Limit4, CsaStack1_Limit5, CsaStack1_Limit6, CsaStack1_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
        {CsaStack2_CoreId, CsaStack2_Start, CsaStack2_End, {CsaStack2_Limit0, CsaStack2_Limit1, CsaStack2_Limit2, CsaStack2_Limit3, CsaStack2_Limit4, CsaStack2_Limit5, CsaStack2_Limit6, CsaStack2_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED}
#endif

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

	/* the stack table must have exactly RBA_MULTISTACKTRACE_NUMBEROFSTACK entries */
	#define RBA_MULTISTACKTRACE_NUMBEROFSTACK       3
	#define RBA_MULTISTACKTRACE_DEFINE_STACKTABLE \
		{Stack0_CoreId, Stack0_Start, Stack0_End, {Stack0_Limit0, Stack0_Limit1, Stack0_Limit2, Stack0_Limit3, Stack0_Limit4, Stack0_Limit5, Stack0_Limit6, Stack0_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
		{Stack1_CoreId, Stack1_Start, Stack1_End, {Stack1_Limit0, Stack1_Limit1, Stack1_Limit2, Stack1_Limit3, Stack1_Limit4, Stack1_Limit5, Stack1_Limit6, Stack1_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED},\
		{Stack2_CoreId, Stack2_Start, Stack2_End, {Stack2_Limit0, Stack2_Limit1, Stack2_Limit2, Stack2_Limit3, Stack2_Limit4, Stack2_Limit5, Stack2_Limit6, Stack2_Limit7}, RBA_MULTISTACKTRACE_CBK_NOTUSED}

#else
	#error "rba_MultiStackTrace: Hardware not supported"
#endif


#if OS_NUM_CORES > 1
	#define rba_MultiStackTrace_Cfg_GetCoreId()  ((uint32)GetCoreID())
#else
	// in single core case, no need to call the Os API
	#define rba_MultiStackTrace_Cfg_GetCoreId()  ((uint32)Stack0_CoreId)
#endif



#endif
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.1.0_COMMON; 0     19.02.2015 IE83ABT
*   git transfer
* 
* AR40.7.0.0_COMMON; 0     26.06.2014 ABB2ABT
*   reference MDG1 configuration for AR40.7.0.0
* 
* AR40.6.2.0_COMMON; 0     05.05.2014 IE83ABT
*   Git -> BASD transfer
* 
* AR40.5.2.0; 0     29.10.2013 IE83ABT
*   update for DGS delivery ar40.5.2.0
* 
* AR40.5.1.0_COMMON; 1     08.10.2013 IE83ABT
*   rba_MultiStackTrace: correction of the stack overflow/underflow pattern 
*   address
* 
* AR40.5.1.0_COMMON; 0     20.09.2013 IE83ABT
*   Resources integration code
* 
* AR40.4.4.0_COMMON; 1     13.06.2013 IE83ABT
*   Introduced configuration for MemMap concept
* 
* AR40.4.4.0_COMMON; 0     16.05.2013 IE83ABT
*   Provided CLF
* 
* $
**********************************************************************************************************************
</BASDKey>*/
