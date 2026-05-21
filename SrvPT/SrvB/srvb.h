/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
																		    
 ************************************************************************* 
 *    Administrative Information (automatically filled in by eASEE)      * 
 ************************************************************************* 
 *	
 * $Filename__:$ 
 * 
 * $Author____:$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User______:$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name______:$ 
 * $Variant___:$ 
 * $Revision__:$ 
 * $Type______:$ 
 * $State_____:$ 
 * $Generated_:$ 
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/

#ifndef _SRVB_H
#define _SRVB_H


/*
 **********************************************************************************************************************
 * Import headers
 **********************************************************************************************************************
 */

/* CPU is required for hardware timers which needs the TIM4 register */
#include "Mcu.h"

/* Memlay is required to alocate the routines in SPRAM or make them INLINE */
#include "memlay.h"


/*
 **********************************************************************************************************************
 * Configuration of package
 **********************************************************************************************************************
 */

/* Configuration of memory-location */
#include "srvb_conf.h"


/*
 **********************************************************************************************************************
 * Public definitions and types of package
 **********************************************************************************************************************
 */

/* Common definitions and types */
#include "srvb_pub.h"

/*TC27 and JDP asm APIs */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    #include "srvb_tc27_asm_inl.h"
#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    #include "srvb_jdp_asm_inl.h"
	
	#if (SRVB_CFG_OPTIMIZATION == SRVB_CFG_MPCCUT2)
        #include "srvb_jdpcut2_asm_inl.h"
    #endif
	
#endif

/* Adapter DGS --> AUTOSAR */
#include "srvb_autosar.h"

/*
 **********************************************************************************************************************
 * Public headers package with DGS services
 **********************************************************************************************************************
 */

#include "srvb_bit.h"
#include "srvb_bit_inl.h"
#include "srvb_control.h"
#include "srvb_control_inl.h"
#include "srvb_div.h"
#include "srvb_div_inl.h"
#include "srvb_mul.h"
#include "srvb_mul_inl.h"
#include "srvb_mem.h"
#include "srvb_mem_inl.h"
#include "srvb_stat.h"
#include "srvb_stat_inl.h"
#include "srvb_timer.h"
#include "srvb_timer_inl.h"

/*
 **********************************************************************************************************************
 * Adapters of package
 **********************************************************************************************************************
 */



/* Adapter DS/GS --> DGS, and DS/GS specific implementations */
#include "srvb_adapter.h"
#include "srvb_adapter_inl.h"


/* _SRVB_H */
#endif
