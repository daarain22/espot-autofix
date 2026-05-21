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
 * \brief First Activation time of 10ms task.
 *
 *
 *
 */


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "rba_OsShell_GetStartupTime.h"
#include "rba_MemLay_Types.h"
#include "rba_MemLay.h"
#include "rba_MemLay_Cfg.h"
/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
#define RESET_STARTUP_TIME_UPDATED      0xA5
#define RESET_STARTUP_TIME_FETCHED      0xCA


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

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"
uint16 rba_OsShell_tiResetFrst10ms=0x00;    // [ms]
uint16 rba_OsShell_tiPowerOnFrst10ms=0x00;  // [ms]
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"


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
 * \brief       First Activation time of 10ms task.
 *
 * \param       None
 *
 * \return      None
 *
 * \note        called inside OS_BswStart_10ms_Task
 *
 * This function is called from OS_BswStart_10ms_Task
 * THis measures the first Activation time of 10ms task at core0
 *********************************************************************
 */
void rba_OsShell_GetStartupTime_Proc(void)
{
    rba_MemLay_InfoTable_tst   *rba_OsShell_Handshake;
    rba_MemLay_InfoTable_tst   *rba_OsShell_OtherReset;
    rba_MemLay_InfoTable_tst   *rba_OsShell_Poweron_Reset;
    uint32 rba_OsShell_tp=0x00;
    uint32 rba_OsShell_tr=0x00;
    uint8 rba_OsShell_hs=0x00;
	uint32 rba_OsShell_CurTime=0x00;

    /* Get the Handshake value from the boot block */
    (void) rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID,0x0085,&rba_OsShell_Handshake);
    /* MR12 RULE 11.5 VIOLATION: pointer cast necessary for accessing MemLay_InfoTable */
    rba_OsShell_hs= *(uint8 *)(rba_OsShell_Handshake-> adrInfTabCont_pv);

	/*Check whether handshake value is updated*/
    if(rba_OsShell_hs == RESET_STARTUP_TIME_UPDATED )
    {   /* calculated runtime since reset until first 10ms raster */
        //call power on reset value
        (void) rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID,0x0083,& rba_OsShell_Poweron_Reset);
        /* MR12 RULE 11.5 VIOLATION: pointer cast necessary for accessing MemLay_InfoTable */
        rba_OsShell_tp= *(uint32*)(rba_OsShell_Poweron_Reset -> adrInfTabCont_pv);

        //call any other reset value
        (void) rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID,0x0084,& rba_OsShell_OtherReset);
        /* MR12 RULE 11.5 VIOLATION: pointer cast necessary for accessing MemLay_InfoTable */
        rba_OsShell_tr= *(uint32*)( rba_OsShell_OtherReset -> adrInfTabCont_pv);

       /* Get the current time*/
	   rba_OsShell_CurTime=Mcu_Rb_GetSysTicks();
	   /*Calculate the time values:
	     Time taken between the first activation of 10ms task to power on reset(rba_OsShell_tiPowerOnFrst10ms) and
	     Time taken between the first activation of 10ms task to any other reset(rba_OsShell_tiResetFrst10ms)*/
       rba_OsShell_tiResetFrst10ms = (uint16) MCU_RB_TICKS_TO_MS (rba_OsShell_CurTime - rba_OsShell_tr);
       rba_OsShell_tiPowerOnFrst10ms = (uint16) MCU_RB_TICKS_TO_MS (rba_OsShell_CurTime - rba_OsShell_tp);

	   //Reset the handshake signal
       /* MR12 RULE 11.5 VIOLATION: pointer cast necessary for accessing MemLay_InfoTable */
       *(uint8 *)(rba_OsShell_Handshake-> adrInfTabCont_pv)=RESET_STARTUP_TIME_FETCHED;
    }
}

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
