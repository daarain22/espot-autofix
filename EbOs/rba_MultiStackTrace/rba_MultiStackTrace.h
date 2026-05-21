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
* $Namespace_:\Comp\rba_MultiStackTrace$
* $Class_____:H$
* $Name______:rba_MultiStackTrace$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_MULTISTACKTRACE_H
#define RBA_MULTISTACKTRACE_H

/***********************************************************************************************************************
* Includes
***********************************************************************************************************************/
#include "Std_Types.h"
#include "rba_MultiStackTrace_Cfg.h"
#include "rba_MultiStackTrace_Prv.h"


/***********************************************************************************************************************
* Typedefs
***********************************************************************************************************************/
typedef enum {
    RBA_MULTISTACKTRACE_OK = 0,
    RBA_MULTISTACKTRACE_NOK_LIMIT,
    RBA_MULTISTACKTRACE_NOK_INIT,
    RBA_MULTISTACKTRACE_NOK_ID
} rba_MultiStackTrace_Return_t;

/* Structure rba_MultiStackTrace_StackMeas_t:
 - FreeSpace: last measured free space of a stack (in bytes).
 - CheckWordReached: this is a mask which gives the reached checkword levels. */
typedef struct {
    uint32 FreeSpace;
    uint8 CheckWordReached;
} rba_MultiStackTrace_StackMeas_t;

#define RBA_MULTISTACKTRACE_LIMIT_NOTUSED  ((uint32*)0)
#define RBA_MULTISTACKTRACE_CBK_NOTUSED    (SkipAddressScan_t)0
#define RBA_MULTISTACKTRACE_COREID_NOTUSED  0xFFFFFFFFUL	          //macro used to turn off a stack in the stack table at configuration time.
#define RBA_MULTISTACKTRACE_FREE_SPACE_NA	0xFFFFFFFFUL

#if(RBA_MULTISTACKTRACE_CFG_ENABLE == STD_ON)

    /***********************************************************************************************************************
    * externs
    ***********************************************************************************************************************/
    #define RBA_MULTISTACKTRACE_START_SEC_CODE
    #include "rba_MultiStackTrace_MemMap.h"

    FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_InitCoreLocalStacks(void);
    FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_ScanCoreLocalStacks(void);
    FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_GetStackInfo(uint8 StackId, rba_MultiStackTrace_StackMeas_t* OutPointer);
    FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_ScanAllStacks(void);
    
    LOCAL_INLINE uint32 rba_MultiStackTrace_IsLimitExceeded(const rba_MultiStackTrace_StackMeas_t* ResultStruct, uint8 Level)
	{
		return ((uint8)((uint8)(ResultStruct->CheckWordReached & ((uint8)(1U << (Level))))) >> (Level));
	}

    #define RBA_MULTISTACKTRACE_STOP_SEC_CODE
    #include "rba_MultiStackTrace_MemMap.h"

#else

    /***********************************************************************************************************************
    * Defines/Macros
    ***********************************************************************************************************************/
    #define rba_MultiStackTrace_InitCoreLocalStacks()           (RBA_MULTISTACKTRACE_OK)
    #define rba_MultiStackTrace_ScanCoreLocalStacks()           (RBA_MULTISTACKTRACE_OK)
    #define rba_MultiStackTrace_GetStackInfo(Id, OutPointer)    (RBA_MULTISTACKTRACE_OK)
    
    #define rba_MultiStackTrace_IsLimitExceeded(ResultStruct, Level) (0)

#endif

#endif
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.9.0.0; 0     18.06.2015 RNN6KOR
*   CSCRM00880127: rba_multistacktrace MISRA 2012
* 
* AR40.6.2.0; 1     14.03.2014 AMT1COB
*   CSCRM00628919:
*   [rba_MultiStackTrace] macro naming convention
* 
* AR40.6.2.0; 0     14.03.2014 AMT1COB
*   CSCRM00628919:
*   [rba_MultiStackTrace] macro naming convention
* 
* AR40.6.0.0; 0     06.01.2014 AMT1COB
*   QAC Warning fix
* 
* AR40.5.3.0; 0     11.11.2013 IE83ABT
*   fixed ScanAllStacks
* 
* AR40.5.2.0; 2     08.11.2013 AMT1COB
*   CSCRM00591668:
*   [rba_MultiStackTrace] 1. remove the COREID_NOTUSED macro from the 
*   rba_MultiStackTrace_Return_t enumeration as this is not an error.
*   
*   CSCRM00591669:
*   [rba_MultiStackTrace] 2. in the API rba_MultiStackTrace_ScanAllStacks() the 
*   internal function rba_MultiStackTrace_ScanStack_Intern() should be only 
*   called if the stack id is != than COREID_NOTUSED
*   
*   CSCRM00591670:
*   [rba_MultiStackTrace] 3. in the API rba_MultiStackTrace_ScanAllStacks() the 
*   return value of the last rba_MultiStackTrace_ScanStack_Intern() call is 
*   returned and the other calls are ignored.
* 
* AR40.5.2.0; 1     24.10.2013 AMT1COB
*   CSCRM00562756
*   
*   [rba_MultiStackTrace] 1. Multi-core extension: Flexibility concerning task 
*   to core mapping
* 
* AR40.5.2.0; 0     22.10.2013 AMT1COB
*   CSCRM00576833
*   [rba_MultiStackTrace] 4. Introduction of a address check cbk in the scanner
*    if(ConstStack->SkipAddressScan_Cbk != CBK_NOTUSED)
*       {
*           SkipAddressScan = 
*   ConstStack->SkipAddressScan_Cbk(DynStack->CurrentAddress);
*       }
*   
*   	
*   		// scan until the pattern is not more recognized.
*           // if limits are available, they must also be taken in account.
*           rba_MultiStackTrace_SuspendLock();
*   
*       if (((*(DynStack->CurrentAddress) == 
*   RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE)
*               ||(*(DynStack->CurrentAddress) == 
*   RBA_MULTISTACKTRACE_CFG_LIMITHIGH)
*               ||(*(DynStack->CurrentAddress) == 
*   RBA_MULTISTACKTRACE_CFG_LIMITLOW)
*               ||(SkipAddressScan)) && (DynStack->CurrentAddress <= 
*   ConstStack->Start))
*           {
*               DynStack -> CurrentAddress++;
*           }
*           else
*           {
*               .........
*                     }
* 
* 00.01.00; 4     13.05.2013 IE83ABT
*   introductin of memeap concept
* 
* 00.01.00; 3     03.04.2013 IE83ABT
*   fixed QAC warnings
* 
* $
**********************************************************************************************************************
</BASDKey>*/

