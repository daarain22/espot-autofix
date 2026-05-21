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
* $Namespace_:\Comp\rba_OsShell$
* $Class_____:C$
* $Name______:rba_OsShell_Callouts_Cfg$
* $Variant___:AR40.5.2.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "common.h"					// include of gnu_pragma_conf.h
#include "syc.h"
#include "Mcu.h"					
#include "rba_OsShell_ModeM_Cfg.h"  // prototypes of the rba_OsShell_OnChange...() hooks

#if MCU_RB_MACHINE_FAM != MCU_RB_IFX_UC1 
	#include RBA_REG_INTC_H
#else
	#include RBA_REG_SRC_H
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

extern uint8 SyC_stSub;
/*
**********************************************************************************************************************
* functions
**********************************************************************************************************************
*/

/* These functions are running under CoreLocalInt-Lock and must have very short
 * code sequences. The codes synchronizes the internal states of the OS and the EcuM.
 * The functions are called just before the the task chains are linked back to standard
 * chaining behavior (BswStart -> User-Task -> BswEnd).
 */

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"


/* hook for the integrator to execute very short code-sequences
 * after ReIni & IniDrv, but before Transition is finished
 
void rba_OsShell_OnChange_PreDrive2Drive_Hook(void)
{
    SyC_stSubOld    = SYC_PREDRIVE;
    SyC_stSub       = SYC_DRIVE;
    SyC_tiDrive     = 0;
}

 ms81ru: already defined in \SysA\SyC_Vld2Lcy\syc_vld2lcy.c */

/* hook for the integrator to execute very short code-sequences
 * after ReIni & IniDrv, but before Transition is finished
 
void rba_OsShell_OnChange_Drive2PostDrive_Hook(void)
{
    SyC_stSubOld    = SYC_DRIVE;
    SyC_stSub       = SYC_POSTDRIVE;
    SyC_tiPostDrive = 0;
}

 ms81ru: already defined in \SysA\SyC_Vld2Lcy\syc_vld2lcy.c */

/* hook for the integrator to execute very short code-sequences
 * after ReIni & IniDrv, but before Transition is finished
 
void rba_OsShell_OnChange_PostDrive2Drive_Hook(void)
{
    SyC_stSubOld    = SYC_POSTDRIVE;
    SyC_stSub       = SYC_DRIVE;
    SyC_tiDrive     = 0;
}

 ms81ru: already defined in \SysA\SyC_Vld2Lcy\syc_vld2lcy.c */

/* hook for the integrator to execute very short code-sequences
 * after ReIni & IniDrv, but before Transition is finished
 
void rba_OsShell_OnChange_PostDrive2PreDrive_Hook(void)
{
    SyC_stSubOld    = SYC_POSTDRIVE;
    SyC_stSub       = SYC_PREDRIVE;
    SyC_tiPreDrive     = 0;
}

 ms81ru: already defined in \SysA\SyC_Vld2Lcy\syc_vld2lcy.c */

/* hook for the integrator to execute very short code-sequences after
 * stopping all Tasks and ISRs, but just before Task OS_Shutdown_Seq_Task is started.
 * Only called if switching from PreDrive to Shutdown.
 
void rba_OsShell_OnChange_PreDrive2Shutdown_Hook(void)
{
    SyC_stSubOld    = SYC_PREDRIVE;
    SyC_stSub       = SYC_SHUTDOWN;
}

 ms81ru: already defined in \SysA\SyC_Vld2Lcy\syc_vld2lcy.c */

/* hook for the integrator to execute very short code-sequences after
 * stopping all Tasks and ISRs, but just before Task OS_Shutdown_Seq_Task is started.
 */
void rba_OsShell_OnEnter_Shutdown_Hook(void)
{
    SyC_stSub       = SYC_SHUTDOWN;
}

/* IFX and JDP InfraBswApp_ISR */
void Trigger_OS_InfraBswApp_10ms_ISR_Proc(void)
{
	#if MCU_RB_MACHINE_FAM != MCU_RB_IFX_UC1 
		INTC.SSCIR[3] = 2;         					//JDP Triggering OS_InfraBswApp_10ms_ISR configured in RTAOS
	#else
		SRC.GPSR00|= 1 << RBA_REG_SRC_SETR_POS;		//IFX Triggering OS_InfraBswApp_10ms_ISR configured in RTAOS (Bit 26)
	#endif
}

void Clear_OS_InfraBswApp_10ms_ISR_Proc(void)
{
	#if MCU_RB_MACHINE_FAM != MCU_RB_IFX_UC1 
		INTC.SSCIR[3] = 1;         					//JDP Clear OS_InfraBswApp_10ms_ISR configured in RTAOS
	#else
		SRC.GPSR00|= 1 << RBA_REG_SRC_CLRR_POS;	 	//IFX Clear OS_InfraBswApp_10ms_ISR configured in RTAOS (Bit 25)
	#endif
}


#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

/* <BASDKey>
*********************************************************************************************************
* $History__:$
*********************************************************************************************************
</BASDKey>*/
