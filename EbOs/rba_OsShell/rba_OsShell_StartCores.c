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
</RBHead>*/

/*!
 * \rba_comp OsShell
 *  @{
 */


/*! \file
 *
 * \brief Startup Code for multicore
 *
 * This file contains the startup code used to start non master cores on a multicore Microcontroller variant.
 *
 * - set the start address of the "main" function of any core to start a non master core on a multicore Microcontroller.
 * - currently dual and three core configuration are supported
 *
 */


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

//#include "rba_OsShell_StartCores.h"

#include "rba_OsShell.h"
#include "Os.h"
#include "Mcu.h"
#include "rba_BswSrv.h"
#include "main.h"       /* get extern prototype of CoreX_main() */
#include "rba_OsShell_Prv.h"
#include "rba_Reg.h"
#include RBA_REG_XBAR_H

#if OS_NUM_CORES>1

#ifndef MCU_RB_MACHINE_FAM
    #error Machine family type MCU_RB_MACHINE_FAM is not defined
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    #include RBA_REG_MC_ME_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    #include RBA_REG_CSFR_H
    #include RBA_REG_CORE_H
#else
    #error "Machine family not supported"
#endif


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* functions
**********************************************************************************************************************
*/

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*!
 ********************************************************************
 * \brief       Callback function starting non master core
 *
 * \param       CoreID
 *
 * \return      E_OK
 *
 * \note        called indirectly via StartCore()
 *
 * In a multi-core application, the StartCore must be called prior
 * to StartOS for each core that is to run.
 * This initialization is responsible for starting the specified
 * non master core and causing it to enter a "main" function.
 * Os_Cbk_StartCore does not get called for core 0 (master core),
 * because core 0 must be started first to boot the system.
 *********************************************************************
 */

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

FUNC(StatusType, OS_CALLOUT_CODE) Os_Cbk_StartCore(uint16 CoreID)
{
    if (CoreID == 1U)
    {
        /* Workaround: Last write to local ram of core 1 is lost if core 1 is started. */
        static volatile uint32 rba_OsShell_DummyWriteRam1_au32[2] __attribute__ ((asection(".bss.ram1.a4","f=awB")));
        rba_OsShell_DummyWriteRam1_au32[0] = 0;
        rba_OsShell_DummyWriteRam1_au32[1] = 0;
        (void)rba_OsShell_DummyWriteRam1_au32[0];
        (void)rba_OsShell_DummyWriteRam1_au32[1];

        /* Enable core1 and checker core, will start on next mode transition */
        MC_ME.CCTL[1] = RUN_ALL;
        MC_ME.CCTL[2] = RUN_ALL;

        /* Start addresses plus reset bit (1) for main core1 and checker core */
        /* RMC=0: Core will not be reset on the next mode change              */
        /* RMC=1: Core will be reset on the next mode change                  */
        /* MISRA RULE 11.3 VIOLATION: converting address to integer           */
        if( ( ((uint32) &Core1_main) & 0x3u) > 0u )
        {
            RBA_BSWSRV_DEBUG_HALT();    /* The main-address must be 32-bit word aligned! */
        }

        XBAR_0.CHANNEL[2].CRS = SET_XBAR0_CRS2_DEFAULT_RESET;   //FIX XBAR

        /* MISRA RULE 11.3 VIOLATION: converting address to integer */
        MC_ME.CADDR[1] = (uint32) &Core1_main | 1U;  /* RMC (Reset on Mode Change)-bit */
        MC_ME.CADDR[2] = (uint32) &Core1_main | 1U;
    }

#if OS_NUM_OS_CORES >= 3U
    else if(CoreID == 2U)
    {
        /* Workaround: Last write to local ram of core 2 is lost if core 2 is started. */
        static volatile uint32 rba_OsShell_DummyWriteRam2_au32[2] __attribute__ ((asection(".bss.ram2.a4","f=awB")));
        rba_OsShell_DummyWriteRam2_au32[0] = 0;
        rba_OsShell_DummyWriteRam2_au32[1] = 0;
        (void)rba_OsShell_DummyWriteRam2_au32[0];
        (void)rba_OsShell_DummyWriteRam2_au32[1];

        /* Enable main core2, will start on next mode transition */
        MC_ME.CCTL[3] = RUN_ALL;

        /* Start addresses plus reset bit (1) for main core1      */
        /* RMC=0: Core will not be reset on the next mode change  */
        /* RMC=1: Core will be reset on the next mode change      */
        /* MISRA RULE 11.3 VIOLATION: converting address to integer */
        if( ( ((uint32) &Core2_main) & 0x3u) > 0u )
        {
            RBA_BSWSRV_DEBUG_HALT();    /* The main-address must be 32-bit word aligned! */
        }

        /* MISRA RULE 11.3 VIOLATION: converting address to integer */
        MC_ME.CADDR[3] = (uint32) &Core2_main | 1U; /* RMC (Reset on Mode Change)-bit */
    }
#endif

    else    //Unknown core ID - should never occur
    {
        RBA_BSWSRV_DEBUG_HALT();
    }


   /* Mode change, re-enter the DRUN mode to start cores clock tree */
    MC_ME.MCTL = (MCTL_MODE_DRUN | MCTL_KEY);
    MC_ME.MCTL = (MCTL_MODE_DRUN | MCTL_INV_KEY);

    /* MR12 RULE 14.2 VIOLATION: the loop control variable is a Global Status Register */
    while( (MC_ME.GS & GS_S_MTRANS) != 0u) { /* Spin */ }   /* Wait for mode transition to complete */
    while((MC_ME.GS & GS_S_CURRENT_MODE) != MCTL_MODE_DRUN) { /* Spin */ }  /* Check DRUN mode entered */

    if (CoreID == 1U)
    {
        XBAR_0.CHANNEL[2].CRS = SET_XBAR0_CRS2_DEFAULT_RUN;   //FIX XBAR
    }
    return E_OK;
}


#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/* On IFX no address-alignment-check is needed because the main-address
 * must be 16-bit word aligned and the linker ensures that */

FUNC(StatusType, OS_CALLOUT_CODE) Os_Cbk_StartCore(uint16 CoreID)
{
    if (CoreID == 1U)
    {
		/* MISRA RULE 11.3 VIOLATION: converting address to integer */
        CPU1_PC = (uint32) &Core1_main;           // load main address into PC Register of CPU1
        CPU1_DBGSR = ( CPU1_DBGSR & ~6UL) | 4UL;  // Debug Status Register of CPU1, writing 2 in HALT-Bitfield starts the CPU
    }

#if OS_NUM_OS_CORES >= 3U
    else if (CoreID == 2U)
    {
		/* MISRA RULE 11.3 VIOLATION: converting address to integer */
        CPU2_PC = (uint32) &Core2_main;          // load main address into PC Register of CPU2
        CPU2_DBGSR = ( CPU2_DBGSR & ~6UL) | 4UL; // Debug Status Register of CPU2, writing 2 in HALT-Bitfield starts the CPU
    }
#endif

    else    //Unknown core ID - should never occur
    {
        RBA_BSWSRV_DEBUG_HALT();
    }

    return E_OK;
}

#else
    #error "Machine family not supported"
#endif /* (MCU_RB_MACHINE_FAM == IFX || JDP) */


#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


#endif /* OS_NUM_CORES>1 */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
