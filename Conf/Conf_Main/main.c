/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

/*!
 **************************************************************************************************
 * \moduldescription
 *          Main
 *
 * \scope
 **************************************************************************************************
 */

/*
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */
#include "main.h"

#include "rba_Reg.h"
#include RBA_REG_STM_H
#include RBA_REG_SRC_H
#include RBA_REG_CSFR_H
#include "Mcu.h"
#include "rba_Emm_main.h"
#include "rba_Eec.h"
#include "rba_Etks.h"
#include "rba_Dme.h"
#include "rba_MemLay.h"
#include "rba_Reset.h"
#include "rba_BswSrv.h"
#include "rba_CalWup.h"
#include "rba_OsShell.h"
#include "EcuM.h"
#include "EcuM_Prv.h"
#include "Wdg.h"
#include "rba_OsShell_ErrorHook.h"
#include "rba_Byp.h"
/* Patch Prototypes: must be real functions because no local variables are allowed in main() */

/*
 * Core numbering scheme:
 * ======================
 * IFX physical         JDP physical        Logical (OS)        Core usage
 * core numbering       core numbering      core numbering
 * -------------------------------------------------------------------------------
 *      0                    2                   0              BSW
 *      1                    0                   1              ASW + Checker core
 *      2                    1                   2              ASW
 * -------------------------------------------------------------------------------
 * (10/2012):
 * The list above is valid for Device3+4 chips.
 * For Device2, the logical core #2 is missing
 * The function names of the main-function are named after the logical numbering schema.
 */

/* *************************************************************** */
/* Main for Core0 = Bsw-Core  (called from SB )                    */
/* *************************************************************** */

void Core0_main(void)
{
    /* **************************************************************
     * Do NOT use local variables in this function, because the stack
     * will be set up later in this function (in CORE_STACK_INIT) !!
	 * This also applies to inline and static functions!
     * **************************************************************/
	rba_Emm_MemuInit(); /* ECC initialisation */

    rba_MemLay_RamSetInit_TmpRam(); /* must be a inline function as it also initializes Stack RAM */
    /* **************************************************************
     * Attention: Only use variables in section .bss.ram_firstavailable
     * until function rba_MemLay_RamInit is executed!!!
     * **************************************************************/

    /* Init CSA (only IFX) and Stack */
    MAIN_CORE0_STACK_INIT

    /* Init global small adressing register */
    MAIN_GLOBREG_INIT

    /* reset initialisation */
    rba_Reset_Init();

    rba_MemLay_RamInit();
    rba_MemLay_CacheInit();

    /* fix for boot problem - jhe2si
       Background: ASCLIN0RX SRC is still enabled when Boot is left -> DMA is triggered wrong
       Clear SRE bit */
    //SRC.ASCLIN[0].RX &= 0xFFFFFBFF;

    /* Enable ED-RAM: must be done before any other core is started */
    rba_Eec_FirstInit();

	/* Is debug mode active ? :: Workaround still implemented as fix not implemented in INCA V7.1.5. */
    if (!rba_Reg_GetBit(CBS, OSTATE, OSTATE_OEN))
    {
        /* Write pattern to enable debugging (to OCS.OEC.PAT) */
        CBS.OEC = 0xA1;
        CBS.OEC = 0x5E;
        CBS.OEC = 0xA1;
        CBS.OEC = 0x5E;
        RBA_BSWSRV_IFX_DSYNC();
    }
	
	/* check, if ETKS is available: must be done before any other core is started */
	#ifdef RBA_ETKS_ENABLE
		rba_Etks_FirstInit();
    #endif
    rba_Dme_FirstInit();

    rba_OsShell_InitBiv0();
	Os_InitializeServiceRequests(); // As recommended by KG Meyer, to be moved from EcuM_AL_SetProgrammableInterrupts to this position in projects

	
	rba_OsShell_IniTasklist();      /* Initialization Drive Mode: always Predrive */
    rba_OsShell_SystemTimerInit();  /* Initialization of RTA-OS SystemTimer Driver HW */
    rba_OsShell_AlarmTimerInit();   /* Initialization of RTA-OS AlarmTimer Driver HW */

    rba_OsShell_ErrorHookIni();   /* sde4kor:29.5.13, added here as per rsso v1.21 */
    rba_OsShell_StartupResources(); /* Initialization of rba_MutliStackTrace and rba_Runtime */
	
	/* V14.06.00_4 :: dummy init  function "rba_BypEhooks_InitRam ()" for EHooks RAM initialization, Content of  this function will be replaced by Ehooks tool at DGS */
	#if (RBA_BYP_EHOOKS_ENABLE != 0)
    	rba_BypEhooks_InitRam ();
	#endif

	rba_MemLay_ValidateCB();	/* V14.09.00_2 :: Check SysRam size of CB with configured size  */


    // Start the Autosar framework
    EcuM_Init();
    //hint: cpu core is automatically detected inside EcuM via GetCoreID()
    //hint. EcuM calls StartOS()

	RBA_BSWSRV_DEBUG_HALT(); /* code should never be reached */
    while(1);
}


#if OS_NUM_OS_CORES >= 2U
/* ***************************************************************
 * Main initialization called for Core1 during startup.
 * ***************************************************************/

void Core1_main(void)
{
    /* Initialize Core Registers for consistency with Checker Core! */
    MAIN_REGISTER_INIT

    /* Init CSA (only IFX) and Stack */
    MAIN_CORE1_STACK_INIT

    /* Init global small adressing register */
    MAIN_GLOBREG_INIT

    /* copy BTV from Core0 to current core. BTV: Base Address of Trap Vector Table */
    Mcu_Rb_ResetEndInit();
    RBA_BSWSRV_IFX_MTCR($BTV, *((uint32*)0xF881FE24));
    Mcu_Rb_SetEndInit();

    rba_MemLay_CacheInit();

    rba_OsShell_InitBiv1();
	
	//Wdg_6_IfxUc1Cpu1_Init(&Wdg_6_IfxUc1Cpu1_ConfigSet_4Cyl); Replaced with Wdg_Init() from 14.03 delivery
    Wdg_Init(EcuM_Rb_adrConfigPtr_st->ModuleInitPtrPB.WdgInitConfigPtr_cpst);

    rba_Dme_Core1_Init();

    rba_CalWup_CoreX_Init(); // This function will start OS in CalWup Opmode. No return in this case.

    rba_OsShell_StartupResources(); /* Initialization of rba_MutliStackTrace and rba_Runtime */

    // Start the Autosar framework
    EcuM_Init();
    //hint: cpu core is automatically detected inside EcuM via GetCoreID()
    //hint. EcuM calls StartOS()

	RBA_BSWSRV_DEBUG_HALT(); /* code should never be reached */
    while(1);
}
#endif


#if OS_NUM_OS_CORES >= 3U
/* ***************************************************************
 * Main initialization called for Core2 during startup.
 * ***************************************************************/

void Core2_main(void)
{
    /* Init CSA (only IFX) and Stack */
    MAIN_CORE2_STACK_INIT

    /* Init global small adressing register */
    MAIN_GLOBREG_INIT

    /* copy BTV from Core0 to current core. BTV: Base Address of Trap Vector Table */
    Mcu_Rb_ResetEndInit();
    RBA_BSWSRV_IFX_MTCR($BTV, *((uint32*)0xF881FE24));
    Mcu_Rb_SetEndInit();

    rba_MemLay_CacheInit();

    rba_OsShell_InitBiv2();
	
    //Wdg_6_IfxUc1Cpu2_Init(&Wdg_6_IfxUc1Cpu2_ConfigSet_4Cyl); Replaced with Wdg_Init() from 14.03 delivery
    Wdg_Init(EcuM_Rb_adrConfigPtr_st->ModuleInitPtrPB.WdgInitConfigPtr_cpst);

    rba_Dme_Core2_Init();

    rba_CalWup_CoreX_Init(); // This function will start OS in CalWup Opmode. No return in this case.

    rba_OsShell_StartupResources(); /* Initialization of rba_MutliStackTrace and rba_Runtime */

    // Start the Autosar framework
    EcuM_Init();
    //hint: cpu core is automatically detected inside EcuM via GetCoreID()
    //hint. EcuM calls StartOS()

	RBA_BSWSRV_DEBUG_HALT(); /* code should never be reached */
    while(1);
}
#endif




// End of main.c
