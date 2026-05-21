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
 * $Namespace_:\Misc\rba_WdgDeadline$
 * $Class_____:C$
 * $Name______:rba_WdgTaskMonitor$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_WdgTaskMonitor.h"
#if ((RBA_WDGDEADLINE_PRV_CONDITIONAL_BG_PING_ENABLED) == (STD_ON))
#include "Mcu.h"
#include "Efx.h"
#endif /* RBA_WDGDEADLINE_PRV_CONDITIONAL_BG_PING_ENABLED */

/*
 **********************************************************************************************************************
 * Function definition
 **********************************************************************************************************************
*/

#if ((RBA_WDGDEADLINE_PRV_CONDITIONAL_BG_PING_ENABLED) == (STD_ON))
#define RBA_WDGDEADLINE_START_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"

/************************************************************************************************************************
 * Name              :   rba_WdgDeadline_Prv_ConditionToPingWdgM_b
 * Description       :   Background is not required to ping WdgM at every activation. It is enough to ping to WdgM every
 *                       "RBA_WDGDEADLINE_BACKGROUND_TIME_MS" ms. For this, rough estimation of time is stored.
 * Parameters[in]    :   Asw_u8
 * Limitations       :   None
 * Return Value      :   boolean
 ************************************************************************************************************************/
FUNC(boolean, RBA_WDGDEADLINE_CODE_SLOW) rba_WdgDeadline_Prv_ConditionToPingWdgM_b(VAR(uint8, AUTOMATIC) Asw_u8)
{
    VAR(boolean,AUTOMATIC) Condition;
    static VAR(uint32,AUTOMATIC) timeOld_ms_u32[RBA_WDGDEADLINE_CFG_NUMBER_OF_ASW_PARTITION]= 0;
    VAR(rba_BswSrv_uint64,AUTOMATIC) tiCurTimestamp_u64;

    Condition = FALSE;

    SchM_Enter_rba_WdgDeadline(RBA_WDGDEADLINE_SCHM_EXCLSV_AREA);

    /* TODO: Taking care of the Wrap around that can occur at 4294967295 ...!!! */

    tiCurTimestamp_u64 = Mcu_Rb_GetSysTime();



    if((Efx_Div_s64u32_u32(tiCurTimestamp_u64, MCU_RB_TICKS_PER_MS_U32) - timeOld_ms_u32[Asw_u8]) >= RBA_WDGDEADLINE_BACKGROUND_TIME_MS)
    {
        timeOld_ms_u32[Asw_u8] = Efx_Div_s64u32_u32(tiCurTimestamp_u64, MCU_RB_TICKS_PER_MS_U32);
        Condition = TRUE;
    }

    SchM_Exit_rba_WdgDeadline(RBA_WDGDEADLINE_SCHM_EXCLSV_AREA);

    return Condition;
}

#define RBA_WDGDEADLINE_STOP_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"

#endif /* RBA_WDGDEADLINE_PRV_CONDITIONAL_BG_PING_ENABLED */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     16.01.2015 JGU4KOR
 *   CSCRM00725008: Modified for E01/2015 release
 * 
 * AR40.5.0.0; 0     02.07.2014 MAL6KOR
 *   CSCRM00677142 : Check and correct BASD header's in C and H file for WdgS
 * 
 * AR40.4.0.0; 2     03.12.2013 JGU4KOR
 *   CSCRM00572711: Review changes for Compiler Abstraction
 * 
 * AR40.4.0.0; 1     08.10.2013 MAL6KOR
 *   MemMap Review Changes done
 * 
 * AR40.4.0.0; 0     01.10.2013 MAL6KOR
 *   CSCRM00523731 : Provide MemMap header for each COMP
 * 
 * AR40.3.0.0; 0     16.07.2013 MAL6KOR
 *   MISRA warnings removed
 * 
 * AR40.2.0.0; 4     16.01.2013 SKH8KOR
 *   Update after QAC
 * 
 * AR40.2.0.0; 3     14.01.2013 SKH8KOR
 *   Update
 * 
 * AR40.2.0.0; 2     25.10.2012 SKH8KOR
 *   Remove Mx17 legacy checks
 * 
 * AR40.2.0.0; 1     25.09.2012 SKH8KOR
 *   Comments Added
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
