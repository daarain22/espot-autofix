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
* $Class_____:C$
* $Name______:rba_MultiStackTrace$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/***********************************************************************************************************************
* Includes
***********************************************************************************************************************/
#include "rba_MultiStackTrace.h"


/***********************************************************************************************************************
* preprocessor checks -
***********************************************************************************************************************/
#if ((RBA_MULTISTACKTRACE_CFG_ENABLE != STD_ON) && (RBA_MULTISTACKTRACE_CFG_ENABLE != STD_OFF))
   #error ('RBA_MULTISTACKTRACE_CFG_ENABLE must be STD_ON or STD_OFF. No other values are allowed.')
#endif

#if ((RBA_MULTISTACKTRACE_CFG_ENABLETRACE != STD_ON) && (RBA_MULTISTACKTRACE_CFG_ENABLETRACE != STD_OFF))
   #error ('RBA_MULTISTACKTRACE_CFG_ENABLETRACE must be STD_ON or STD_OFF. No other values are allowed.')
#endif

#if ((RBA_MULTISTACKTRACE_CFG_PATTERNINIT != STD_ON) && (RBA_MULTISTACKTRACE_CFG_PATTERNINIT != STD_OFF))
   #error ('RBA_MULTISTACKTRACE_CFG_PATTERNINIT must be STD_ON or STD_OFF. No other values are allowed.')
#endif


#if(RBA_MULTISTACKTRACE_CFG_ENABLE == STD_ON)

/***********************************************************************************************************************
* Data
***********************************************************************************************************************/

#define RBA_MULTISTACKTRACE_START_SEC_VAR_CLEARED
#include "rba_MultiStackTrace_MemMap.h"
VAR(rba_MultiStackTrace_DynStack_t, RBA_MULTISTACKTRACE_VAR_CLEARED) rba_MultiStackTrace_DynStackTable[RBA_MULTISTACKTRACE_NUMBEROFSTACK];
#define RBA_MULTISTACKTRACE_STOP_SEC_VAR_CLEARED
#include "rba_MultiStackTrace_MemMap.h"

#define RBA_MULTISTACKTRACE_START_SEC_CONST
#include "rba_MultiStackTrace_MemMap.h"
CONST(rba_MultiStackTrace_ConstStack_t, RBA_MULTISTACKTRACE_VAR_CONST) rba_MultiStackTrace_ConstStackTable[RBA_MULTISTACKTRACE_NUMBEROFSTACK] = {
        RBA_MULTISTACKTRACE_DEFINE_STACKTABLE
};
#define RBA_MULTISTACKTRACE_STOP_SEC_CONST
#include "rba_MultiStackTrace_MemMap.h"


/***********************************************************************************************************************
* Code
***********************************************************************************************************************/


#define RBA_MULTISTACKTRACE_START_SEC_CODE
#include "rba_MultiStackTrace_MemMap.h"

/**************************************************************************************************/
/** Function: rba_MultiStackTrace_InitCoreLocalStacks_Intern                                     **/
/** Description:                                                                                 **/
/**************************************************************************************************/
LOCAL_INLINE rba_MultiStackTrace_Return_t rba_MultiStackTrace_InitStack_Intern(uint32 StackId)
{
    rba_MultiStackTrace_Return_t ret = RBA_MULTISTACKTRACE_OK;
    rba_MultiStackTrace_DynStack_t* DynStack = &rba_MultiStackTrace_DynStackTable[StackId];
    const rba_MultiStackTrace_ConstStack_t* ConstStack = &rba_MultiStackTrace_ConstStackTable[StackId];
    uint8 indexOfLimit;

    // this check is necessary in order to ensure that the "low" part of the keyword is not out of the stack.
    for(indexOfLimit = 0; indexOfLimit < RBA_MULTISTACKTRACE_CFG_NUM_OF_LIMIT;indexOfLimit++ ){
        if(ConstStack -> LimitTable[indexOfLimit] == ConstStack -> Start){
            ret = RBA_MULTISTACKTRACE_NOK_LIMIT;
            break;
        }
    }
    if( ret != RBA_MULTISTACKTRACE_NOK_LIMIT )
    {
        // filling up the stack must be done under int lock.
        rba_MultiStackTrace_SuspendLock();

        #if(RBA_MULTISTACKTRACE_CFG_ENABLETRACE == STD_ON)
		// initialization of the dynamic stack structure
        // first initialize the scan result to the lowest stack point.
        /* MR12 RULE 11.4, 11.6 VIOLATION:  Cast between a pointer to object and an integral type */
        DynStack -> ScanResult = (uint32*)0xFFFFFFFFUL;

        // the scan must start from the last stack element
        DynStack -> CurrentAddress = ConstStack -> End;

        #if(RBA_MULTISTACKTRACE_CFG_PATTERNINIT == STD_ON)
        {
            uint32* i;

            // This is the definition of the local variable CurrentStackPosition.
            // It allows to find out which is the last position of the current stack pointer.
            // This is defined as a macro for simulation purpose.
            RBA_MULTISTACKTRACE_LOCALVARDEF;

            if(rba_MultiStackTrace_IsSPWithinStack(StackId, &CurrentStackPosition))
            {
                // fill up the remaining stack with the pattern
                // an security offset is added (RBA_MULTISTACKTRACE_PRV_OFFSET) in order
                // to ensure that the stack consumption of the init function is not overwritten.
                for(i = (uint32 *)(&CurrentStackPosition - RBA_MULTISTACKTRACE_PRV_OFFSET); i >= ConstStack -> End; i--)
                {
                    *i = RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE;
                }
            }
            else
            {
                // stack pointer doesn't belong to the stack.
                // => fill up the WHOLE stack with the pattern
                // => that means the init must be called before this stack is used!
                for(i = ConstStack -> Start; i >= ConstStack -> End; i--)
                {
                    *i = RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE;
                }
            }
        }
        #endif
        #endif

        // Fill up the limits if they are configured.
        // 2*32bit words at configured adress and on the next word.
        for(indexOfLimit = 0; indexOfLimit < RBA_MULTISTACKTRACE_CFG_NUM_OF_LIMIT;indexOfLimit++ ){
            if(ConstStack -> LimitTable[indexOfLimit] != RBA_MULTISTACKTRACE_LIMIT_NOTUSED){
                *(ConstStack -> LimitTable[indexOfLimit]    ) = RBA_MULTISTACKTRACE_CFG_LIMITHIGH;
                *(ConstStack -> LimitTable[indexOfLimit] + 1) = RBA_MULTISTACKTRACE_CFG_LIMITLOW;
            }
        }


        // Stack structure is now initialized and ready to be used
        DynStack -> IniFlag = 1;

        rba_MultiStackTrace_ResumeLock();
    }

    return ret;
}


/**************************************************************************************************/
/** Function: rba_MultiStackTrace_InitCoreLocalStacks                                            **/
/** Description:                                                                                 **/
/**************************************************************************************************/
FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_InitCoreLocalStacks(void)
{
	uint32 StackId;
    rba_MultiStackTrace_Return_t RetVal = RBA_MULTISTACKTRACE_OK;
	uint32 CurrentCoreId = rba_MultiStackTrace_Cfg_GetCoreId();

	for(StackId=0; StackId<RBA_MULTISTACKTRACE_NUMBEROFSTACK; StackId++)
	{
		if(rba_MultiStackTrace_ConstStackTable[StackId].CoreId == CurrentCoreId)
		{
			rba_MultiStackTrace_Return_t ret;

			//stack is initialized if it belongs to the current core
			ret = rba_MultiStackTrace_InitStack_Intern(StackId);

			if(ret != RBA_MULTISTACKTRACE_OK)
			{
				RetVal = ret;
			}
		}
	}

    return RetVal;
}


/**************************************************************************************************/
/** Function: rba_MultiStackTrace_ScanStack_Intern                                               **/
/** Description:                                                                                 **/
/**************************************************************************************************/
#if(RBA_MULTISTACKTRACE_CFG_ENABLETRACE == STD_ON)
LOCAL_INLINE rba_MultiStackTrace_Return_t rba_MultiStackTrace_ScanStack_Intern(uint32 StackId)
{
    rba_MultiStackTrace_Return_t ret = RBA_MULTISTACKTRACE_OK;
    rba_MultiStackTrace_DynStack_t* DynStack = &rba_MultiStackTrace_DynStackTable[StackId];
    const rba_MultiStackTrace_ConstStack_t* ConstStack = &rba_MultiStackTrace_ConstStackTable[StackId];
    boolean SkipAddressScan = FALSE;

    if(DynStack -> IniFlag != 1)
    {
        // stack entry was not initialized
        ret = RBA_MULTISTACKTRACE_NOK_INIT;
    }
    else
    {
        if(ConstStack->SkipAddressScan_Cbk != RBA_MULTISTACKTRACE_CBK_NOTUSED)
        {
            SkipAddressScan = ConstStack->SkipAddressScan_Cbk(DynStack->CurrentAddress);
        }

        // scan until the pattern is not more recognized.
        // if limits are available, they must also be taken in account.
        rba_MultiStackTrace_SuspendLock();

        if (((*(DynStack->CurrentAddress) == RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE)
            ||(*(DynStack->CurrentAddress) == RBA_MULTISTACKTRACE_CFG_LIMITHIGH)
            ||(*(DynStack->CurrentAddress) == RBA_MULTISTACKTRACE_CFG_LIMITLOW)
            ||(SkipAddressScan == TRUE)) && (DynStack->CurrentAddress <= ConstStack->Start))
        {
            DynStack -> CurrentAddress++;
        }
        else
        {
            // last used stack word was reached -> store the result
            DynStack -> ScanResult = DynStack -> CurrentAddress;

            // the scan will restart from the last stack element
            DynStack -> CurrentAddress = ConstStack -> End;
        }
        rba_MultiStackTrace_ResumeLock();
    }
    return ret;
}
#endif


/**************************************************************************************************/
/** Function: rba_MultiStackTrace_ScanCoreLocalStacks                                            **/
/** Description:                                                                                 **/
/**************************************************************************************************/
FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_ScanCoreLocalStacks(void)
{
    rba_MultiStackTrace_Return_t RetVal = RBA_MULTISTACKTRACE_OK;

    #if(RBA_MULTISTACKTRACE_CFG_ENABLETRACE == STD_ON)
    {
        uint32 StackId;
        rba_MultiStackTrace_Return_t ret;
        uint32 CurrentCoreId = rba_MultiStackTrace_Cfg_GetCoreId();

        for(StackId=0; StackId<RBA_MULTISTACKTRACE_NUMBEROFSTACK; StackId++)
        {
            if(rba_MultiStackTrace_ConstStackTable[StackId].CoreId == CurrentCoreId)
            {

                ret = rba_MultiStackTrace_ScanStack_Intern(StackId);

                if(ret != RBA_MULTISTACKTRACE_OK)
                {
                    RetVal = ret;
                }
            }
        }
    }
    #endif

    return RetVal;
}



/**************************************************************************************************/
/** Function: rba_MultiStackTrace_GetStackInfo                                                   **/
/** Description:                                                                                 **/
/**************************************************************************************************/
FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_GetStackInfo(uint8 StackId, rba_MultiStackTrace_StackMeas_t* OutPointer)
{
    rba_MultiStackTrace_Return_t ret = RBA_MULTISTACKTRACE_OK;
    rba_MultiStackTrace_DynStack_t* DynStack = &rba_MultiStackTrace_DynStackTable[StackId];
    const rba_MultiStackTrace_ConstStack_t* ConstStack = &rba_MultiStackTrace_ConstStackTable[StackId];
    uint8 indexOfLimit;

    if(StackId >= RBA_MULTISTACKTRACE_NUMBEROFSTACK)
    {
        // stack entry is out of range
        ret = RBA_MULTISTACKTRACE_NOK_ID;
    }
    else if(DynStack -> IniFlag != 1)
    {
        // stack entry was not initialized
        ret = RBA_MULTISTACKTRACE_NOK_INIT;
    }
    else
    {
        {
            uint8 CheckWordReached_temp = 0;


            for(indexOfLimit = 0; indexOfLimit < RBA_MULTISTACKTRACE_CFG_NUM_OF_LIMIT;indexOfLimit++ ){
                if(    (ConstStack -> LimitTable[indexOfLimit] != RBA_MULTISTACKTRACE_LIMIT_NOTUSED)
                                &&(   (*(ConstStack -> LimitTable[indexOfLimit]    ) != RBA_MULTISTACKTRACE_CFG_LIMITHIGH)
                                    ||(*(ConstStack -> LimitTable[indexOfLimit] + 1) != RBA_MULTISTACKTRACE_CFG_LIMITLOW))
                              )
                       {
                            CheckWordReached_temp |= (uint8)(0x01U<<indexOfLimit);
                       }
            }

            OutPointer->CheckWordReached = CheckWordReached_temp;
        }

      #if(RBA_MULTISTACKTRACE_CFG_ENABLETRACE == STD_ON)
            /* MR12 RULE 11.4, 11.6 VIOLATION:  Cast between a pointer to object and an integral type */
            if(DynStack->ScanResult ==(uint32*)0xFFFFFFFFUL)
                {
        OutPointer->FreeSpace =  RBA_MULTISTACKTRACE_FREE_SPACE_NA;
                }
            else
                {
                OutPointer->FreeSpace = sizeof(uint32)*((uint32)(DynStack -> ScanResult - ConstStack -> End));
                }
        #else
            OutPointer->FreeSpace =  RBA_MULTISTACKTRACE_FREE_SPACE_NA;

        #endif
    }

    return ret;
}

/**************************************************************************************************/
/** Function: rba_MultiStackTrace_ScanAllStacks                                                   **/
/** Description:                                                                                 **/
/**************************************************************************************************/
FUNC(rba_MultiStackTrace_Return_t, RBA_MULTISTACKTRACE_CODE) rba_MultiStackTrace_ScanAllStacks(void)
{
    uint32 StackId_temp = 0;
    rba_MultiStackTrace_Return_t RetVal = RBA_MULTISTACKTRACE_OK;

    #if(RBA_MULTISTACKTRACE_CFG_ENABLETRACE == STD_ON)
    rba_MultiStackTrace_Return_t RetVal_Scan = RBA_MULTISTACKTRACE_OK;

    for(StackId_temp=0; StackId_temp<RBA_MULTISTACKTRACE_NUMBEROFSTACK; StackId_temp++)
    {
        if(rba_MultiStackTrace_ConstStackTable[StackId_temp].CoreId != RBA_MULTISTACKTRACE_COREID_NOTUSED)
        {
            RetVal_Scan = rba_MultiStackTrace_ScanStack_Intern(StackId_temp); //Call the API is stack is required to be scanned
        }

        if(RetVal_Scan != RBA_MULTISTACKTRACE_OK)
        {
            RetVal = RetVal_Scan;
        }
    }
    #endif

    return RetVal;
}
#define RBA_MULTISTACKTRACE_STOP_SEC_CODE
#include "rba_MultiStackTrace_MemMap.h"


#endif


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.9.0.0; 0     18.06.2015 RNN6KOR
*   CSCRM00880127: rba_multistacktrace MISRA 2012
* 
* AR40.8.4.0; 2     24.04.2015 HSR3KOR
*   CSCRM00812714 - MultiStackTrace Updated
* 
* AR40.8.4.0; 1     23.04.2015 RNN6KOR
*   CSCRM00812714
* 
* AR40.8.4.0; 0     11.04.2015 HSR3KOR
*   CSCRM00812714 - More Limits introduced
* 
* AR40.7.2.0; 0     23.07.2014 AMT1COB
*   CSCRM00694587:
*   [EbOs]BMW Misra Q- Initiative
* 
* AR40.6.2.0; 1     14.03.2014 AMT1COB
*   CSCRM00628919:
*   [rba_MultiStackTrace] macro naming convention
* 
* AR40.6.2.0; 0     14.03.2014 AMT1COB
*   CSCRM00628919:
*   [rba_MultiStackTrace] macro naming convention
* 
* AR40.6.0.0; 2     09.01.2014 AMT1COB
*   Updated with initialization of global array 
*   rba_MultiStackTrace_DynStackTable
* 
* AR40.6.0.0; 1     09.01.2014 AMT1COB
*   Updated with QAC Warning message
* 
* AR40.6.0.0; 0     09.01.2014 AMT1COB
*   Updated to solve QAC warning
* 
* $
**********************************************************************************************************************
</BASDKey>*/
