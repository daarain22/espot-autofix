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


/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"
#include "epmhint_intgen_inf.h"

/*
 ***************************************************************************************************
 * check all defines and (system-)constants for validity and implementation
 ***************************************************************************************************
 */

#ifndef EPM_MEASURE_SY
    #error >>>> 'EPM_MEASURE_SY' not defined!
#endif

#ifndef CRS_BACKUP_SY
  #error >>>> 'CRS_BACKUP_SY' not defined !
#endif

/*
 *************************************************************************************************
 * Defines
 *************************************************************************************************
 */


/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */
 EpmHwe_timer_t         EpmHInt_tiInt4Del;

/*
 *************************************************************************************************
 * Implementation
 *************************************************************************************************
 */

#if (EPM_MEASURE_SY > 1)
/**
 ***************************************************************************************************
 * Measure-Process of EpmHInt to measure the latency time of the task OS_SyncPre_Task
 ***************************************************************************************************
 */
void EpmHInt_Proc(void)
{
    EPMHWE_TIMER_DIFF( EpmHInt_tiInt4Del);
    /* measure the latecny time in µs                                                             */
    EpmHInt_tiInt4DelMeas = CPU_TICKS_TO_US( EpmHInt_tiInt4Del.diff);
}
#endif

/*
 **************************************************************************************************
 * Variables
 **************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Initialize the Interrupt generator
 *
 * This function initializes the interrupt generator of the EPM. The crankshaft interrupt is
 * enabled.
 *
 ***************************************************************************************************
 */
void EpmHInt_Init(void)
{

    EpmHInt_SetEnableInt(EPMHINT_CRS | EPMHINT_CAS | EPMHINT_SYSTEM);


    // Set um configuration for Synchro interupts
    EpmSeq_ConfigSyncActivation(SYNCPRE_ID,
                                CRS_EDGE,
                                SYNC_POS_SYNCPRE,
                                MAXUINT16,
                                EPMHCRS_NUMINCGAP+1,
                                (EPMHCRS_NUMINC * EPM_NUMCRSREVWCY));

}

/**
 ***************************************************************************************************
 * Set the next synchro interrupt
 *
 * This function sets the next synchro-interrupt. The function gets the tooth-number at which the
 * next IR must be generated. The tooth-number relies to the increment-counter of the crankshaft-
 * system.
 * The Synchro-IR is enabled.
 *
 * \param   numIncSyncInt: tooth-no at which the next IR should be generated
 ***************************************************************************************************
*/
void EpmHInt_SetNxtInt (sint16 numIncSyncInt)
{
    if(EMERGENCY_MODE != EpmHAgClk_Gen_GetAgClkMode())
    {
        EpmSeq_EnableEve (SYNC_POS_SYNCPRE, SYNCPRE_ID);       // enable the synchro generation
        EpmSeq_SetNextActivation(SYNCPRE_ID, numIncSyncInt);   // Set the position at which the Task should be activated
    }
    else
    {
        #if (CRS_BACKUP_SY > 0)
        EpmHAgClk_SetTrigEve ((sint32)EpmSeq_phiNxtInt, TRUE, (sint32)(2*EpmCrS_phiSeg));
        #endif
        PARAM_UNUSED(numIncSyncInt);
    }
}

/**
 ***************************************************************************************************
 * Enable/Disable interrupts
 *
 * This function enables or disables the interrupts. The bits given in stInt represent the
 * interrupts which should be enabled. All other interrupt sources are disabled.
 *
 * \param   stInt: Interrupt which should be enabled
 *                 EPMHINT_CRS: enable/disable Crankshaft-Interrupts (Single Bits could also be set)
 *                 EPMHINT_CAS: enable/disable Camshaft-Interrupts (Single Bits could also be set)
 *                 EPMHINT_SYNCRO: enable Synchro-Interrupt (this is automatically done by
 *                                 programming the next syncro-interrupt)
 *
 ***************************************************************************************************
 */
void EpmHInt_SetEnableInt(uint32 stInt)
{
    EpmSeq_EveId_t eve;

    // Add system events wich are not covered by OpMode
    // -> for compatibility reason
    stInt = stInt | EPMHINT_SYSTEM;

    // disable all events
    EpmSeq_DisableEve (ALL_EVENTS,SYNCPRE_ID);

    for (eve=FIRST_EVE ; eve<ALL_EVENTS ; eve++)
    {
        if (stInt & (1<<eve))
        {
            EpmSeq_EnableEve (eve,   SYNCPRE_ID);
        }
    }
}


/**
 ***************************************************************************************************
 * Get interrupt type
 *
 * This function clears the interrupt type after making a copy of it.
 * The copy is returned to the calling function.
 *
 * \return  Interrupt-Type: the values could appear together, e.g. EPMHINT_CRS & EPMHINT_CAS
 * \retval  EPMHINT_CRS:    crankshaft-interrupt
 * \retval  EPMHINT_CAS:    camshaft-interrupt
 * \retval  EPMHINT_SYNCRO: synchro-interupt
 *
 ***************************************************************************************************
*/
uint32 EpmHInt_GetIntTyp(void)
{
    return (EpmSeq_numEveTyp);
}


/**
 ***************************************************************************************************
 * Get value of increment counter at time of interrupt activation
 *
 * This function returns the value of EpmHInt_ctInc. This value is a copy of EpmHCrS_ctInc which is
 * made before the CPU-EPM-interrupt is set.
 * \return  EpmHInt_ctInc
 ***************************************************************************************************
*/
uint8 EpmHInt_GetCtInc(void)
{
    return ( (uint8)EpmSeq_ctInc );
}
