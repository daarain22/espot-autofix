//<BASDKey>
//-----------------------------------------------------------------------------
// COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of its contents to
// others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
//-----------------------------------------------------------------------------
// Administrative Information (automatically filled in)
// $Domain____:BASD$
// $Namespace_:\Deliveries\DGS_MDG1$
// $Class_____:H$
// $Name______:Can_Cfg_Time$
// $Variant___:12.09.00$
// $Revision__:0$
//-----------------------------------------------------------------------------
//</BASDKey>
 
#ifndef CAN_CFG_TIME_H
#define CAN_CFG_TIME_H

#include "Mcu_Cfg_Machine.h"


#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
	#include "rba_Reg_stm_ifx_dev3.h"
#define Can_GetSysTicks()   STM0.TIM0
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_PRE)
	#include "Rba_Stm_Ifx_Dev3_Pre.h"
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	#include "rba_Reg_stm_jdp_dev3.h" 
	    typedef unsigned long TickType;
    #define CAN_TIMESPAN   5000                    /* wait time expected in us, e.g. uint32 */      
    static void Can_Cfg_TimerStartusec(TickType *Can_tick_po)
    {
	    *Can_tick_po = 0;
    }	
    static uint8 Can_Cfg_TimerElapsend(TickType *Can_tick_po, uint32 Can_timeSpan)
    {
	    unsigned long Can_Ticks;
		Can_Ticks = *Can_tick_po;
		if (Can_Ticks == Can_timeSpan)
		{
		    return(1);
		}
		else
		{
		    *Can_tick_po = (Can_Ticks + 1UL);
			return(0);
		}
    }	
#endif

/* configure this timer which gives the system ticks */
#define Can_GetSysTicks()   STM0.TIM0

#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* 12.09.00; 0     31.08.2012 MOR2ABT
*   -
* 
* $
*********************************************************************************************************
</BASDKey>*/
