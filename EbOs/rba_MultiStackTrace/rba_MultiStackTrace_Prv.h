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
* $Name______:rba_MultiStackTrace_Prv$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_MULTISTACKTRACE_PRV_H
#define RBA_MULTISTACKTRACE_PRV_H


/***********************************************************************************************************************
* Includes
***********************************************************************************************************************/
#include "Std_Types.h"



/***********************************************************************************************************************
* Typedefs
***********************************************************************************************************************/
/* rba_MultiStackTrace_ConstStack_t
 - CoreId: Id of the core to which the given stack belongs.
 - Start: address of the first 32 bit word of the stack.
 - End: address of the last 32 bit word of the stack.
 - LimitTable: Its the array consisting number of user defined limits (1-8) */

typedef boolean (*SkipAddressScan_t)(const uint32* addr);

typedef struct {
    uint32 CoreId;
    uint32* Start;
    uint32* End;
    uint32* LimitTable[RBA_MULTISTACKTRACE_CFG_NUM_OF_LIMIT];
	SkipAddressScan_t SkipAddressScan_Cbk;
} rba_MultiStackTrace_ConstStack_t;

/* rba_MultiStackTrace_DynStack_t
 - ScanResult: last measurement stack consumption.
 - CurrentAddress: current internal index of the stack scanning.
 - IniFlag: initialization flag. This flag is set once a stack was initialized. */
typedef struct {
    uint32* ScanResult;
    uint32* CurrentAddress;
	uint8 IniFlag;
} rba_MultiStackTrace_DynStack_t;


/***********************************************************************************************************************
* Defines/Macros
***********************************************************************************************************************/
#define RBA_MULTISTACKTRACE_PRV_OFFSET (0x10)

#define rba_MultiStackTrace_IsSPWithinStack(StackId, CurrentSP) (rba_MultiStackTrace_ConstStackTable[StackId].Start >= (CurrentSP))&&(rba_MultiStackTrace_ConstStackTable[StackId].End <= (CurrentSP))

/* MR12  ISO:C90-6.5.6 VIOLATION: local variable definition necessary to avoid hardware dependency of stack position. */
#define RBA_MULTISTACKTRACE_LOCALVARDEF   uint32 CurrentStackPosition



#define RBA_MULTISTACKTRACE_START_SEC_VAR_CLEARED
#include "rba_MultiStackTrace_MemMap.h"
extern VAR(rba_MultiStackTrace_DynStack_t, RBA_MULTISTACKTRACE_VAR_CLEARED) rba_MultiStackTrace_DynStackTable[RBA_MULTISTACKTRACE_NUMBEROFSTACK];
#define RBA_MULTISTACKTRACE_STOP_SEC_VAR_CLEARED
#include "rba_MultiStackTrace_MemMap.h"

#define RBA_MULTISTACKTRACE_START_SEC_CONST
#include "rba_MultiStackTrace_MemMap.h"
extern CONST(rba_MultiStackTrace_ConstStack_t, RBA_MULTISTACKTRACE_VAR_CONST) rba_MultiStackTrace_ConstStackTable[RBA_MULTISTACKTRACE_NUMBEROFSTACK];
#define RBA_MULTISTACKTRACE_STOP_SEC_CONST
#include "rba_MultiStackTrace_MemMap.h"


#if ((RBA_MULTISTACKTRACE_CFG_NUM_OF_LIMIT < 1) || (RBA_MULTISTACKTRACE_CFG_NUM_OF_LIMIT > 8))
    #error "rba_MultiStackTrace: Number of limits must be between 1 to 8"
#endif

#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.9.0.0; 0     18.06.2015 RNN6KOR
*   CSCRM00880127: rba_multistacktrace MISRA 2012
* 
* AR40.8.4.0; 1     24.04.2015 HSR3KOR
*   CSCRM00812714 - MultiStackTrace Updated
* 
* AR40.8.4.0; 0     11.04.2015 HSR3KOR
*   CSCRM00812714 - More Limits introduced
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
* AR40.5.1.0; 0     19.09.2013 IE83ABT
*   export of the stack tables
* 
* 00.02.00; 5     13.05.2013 IE83ABT
*   introductin of memeap concept
* 
* 00.02.00; 4     28.03.2013 IE83ABT
*   Added comments
* 
* 00.02.00; 3     28.02.2013 IE83ABT
*   commented misra warning 19.4
* 
* 00.02.00; 2     16.01.2013 IE83ABT
*   Corrected QAC warnings
* 
* 00.02.00; 1     15.01.2013 IE83ABT
*   introduced RBA_MULTISTACKTRACE_LOCALVARDEF
* 
* $
**********************************************************************************************************************
</BASDKey>*/
