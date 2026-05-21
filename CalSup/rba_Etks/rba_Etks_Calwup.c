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
 * \rba_comp rba_Etks
 *  @{
 */
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"
#include "Mcu.h"
#include "rba_Reg.h" /* required by rba_Etks_Prv.h */
#include "rba_MemLay.h"

#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
#include "rba_CalWup.h"
#endif

#include "rba_Etks_Prv.h"



#ifdef RBA_ETKS_ENABLE
#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)


/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
volatile uint32 rba_Etks_stCalWupTool_vu32;
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Etks_CalWupCheck - check if a ETK-S calibration wakeup has occured.
 *
 * check if a ETK-S calibration wakeup has occured. Must only be called once in Init by CalWup.
 *
 * \param   no parameters used (void)
 * \return  calibration wakeup detection
 * \retval  1: calibration wakeup
 * \retval  0: no calibration wakeup
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Etks_CalWupCheck(void)
{
    uint32 stCalWup_u32 = 0u;

    if(rba_Etks_Prv_stActive_u8 != 0)
    {
        if(rba_Etks_stCalWupTool_vu32 == RBA_ETKS_CALWUP_TOOL_PRESENT)
        {
            rba_Etks_stCalWupTool_vu32 = 0u;   // destroy Keepalive pattern, that is written by INCA
            stCalWup_u32 = 1u;
        }
    }

    return stCalWup_u32;
}

/**
 ***************************************************************************************************
 * rba_Etks_CalWupCheck_Proc - calibration wakeup keep alive trigger.
 *
 * transfer ETK-S keep alive trigger to SyC. Must only be called by CalWup tasks
 *
 * \param   no parameters used (void)
 * \return  no return (void)
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_CalWupCheck_Proc(void)
{
    if(rba_Etks_Prv_stActive_u8 != 0)
    {
        /* Detection of CalWup could also be possible by mailbox -> RBA_ETKS_CALWAKEUP_POS */
        /* In this case timeout would not be needed and detetction of CalWup could be faster */

        /* retrigger WakeUp timeout when pattern is set by calibration tool */
        if(rba_Etks_stCalWupTool_vu32 == RBA_ETKS_CALWUP_TOOL_PRESENT)
        {
            RBA_ETKS_DEBUG_WRITE(0x1100uL, 0uL, 0uL);
            /* keep ECU alive */
            rba_CalWup_PendingRequest();
            rba_Etks_stCalWupTool_vu32 = 0uL;    // destroy KeepAlive pattern, that was written by INCA
        }
    }
    return;
}

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* (RBA_ETKS_CALWUP_ENABLE == STD_ON) */
#endif

/* RBA_ETKS_ENABLE */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
