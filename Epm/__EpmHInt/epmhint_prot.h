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

#ifndef _EPMHINT_PROT_H
#define _EPMHINT_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  protected interface of EPM Hardware Encapsulation - interrupt system
 *
 * \scope                       INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#ifndef _LIBRARYABILITY_H
#include "epmhint_intgen_dat.h"
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define EPMHINT_SYNCRO          ((1<< SYNC_POS_SYNCPRE) | (1<< SYNC_POS_ANGLE))
#define EPMHINT_EVEHNDLR        (1<<EVEHNDLR_ERROR)
#define EPMHINT_RRSDIRECTION    (1<<EPMRRS_DIRECTION)

#define EPMHINT_HALT            ((1<< CRS_TIMEOUT) | (1<< CRS_SIGERR) | (1<< CRS_DYNTIMEOUT) | (1<< CRS_DIRECTION) | (1<< CRS_STOPSIGMODE)| (1<< CRS_STOPBACKUP))
#define EPMHINT_WAITSIG         (1<< CRS_WAITSIG)
#define EPMHINT_IGNTIME         (1<< CRS_IGNTIME)
#define EPMHINT_DEBEDGE         (1<< CRS_DEBEDGE)
#define EPMHINT_WAITGAP         (1<< CRS_WAITGAP)
#define EPMHINT_VERIFYGAP       (1<< CRS_VERIFYGAP)
#define EPMHINT_KEEPDGISYNC     (1<< CRS_KEEPDGI)
#define EPMHINT_GAPFOUND        (1<< CRS_GAPFOUND)
#define EPMHINT_DIRECTION       (1<< CRS_DIRECTION)
#define EPMHINT_CRS             (EPMHINT_HALT | EPMHINT_WAITGAP | EPMHINT_VERIFYGAP | EPMHINT_GAPFOUND | EPMHINT_KEEPDGISYNC | EPMHINT_DIRECTION)

#define EPMHINT_CAS_I1          (1<< CAS_1_EDGE)
#define EPMHINT_CAS_O1          (1<< CAS_2_EDGE)
#define EPMHINT_CAS_I2          (1<< CAS_3_EDGE)
#define EPMHINT_CAS_O2          (1<< CAS_4_EDGE)
#define EPMHINT_CAS             (EPMHINT_CAS_I1 | EPMHINT_CAS_O1 | EPMHINT_CAS_I2 | EPMHINT_CAS_O2)

#define EPMHINT_RESYNCUPPERLVL  (1<< FORCE_RESYNC)

#define EPMHINT_SYSTEM          (EPMHINT_RESYNCUPPERLVL | EPMHINT_SYNCRO | EPMHINT_EVEHNDLR | (1<< CRS_STOPBACKUP))


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Initialize the Interrupt generator
 *
 * This function initializes the interrupt generator of the EPM. The crankshaft interrupt is
 * enabled.
 ***************************************************************************************************
 */
extern void EpmHInt_Init(void);


/**
 ***************************************************************************************************
 * Measure-Process of EpmHInt to measure Latency between activation of CPU-Task from PCP and real
 * activation of CPU-Task
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Set the next syncro interrupt
 *
 * This function sets the next syncro-interrupt. The function gets the tooth-number at which the
 * next IR must be generated. The tooth-number relies to the increment-counter of the crankshaft-
 * system.
 * The Syncro-IR is enabled.
 *
 * \param   numIncSyncInt: tooth-no at which the next IR should be generated
 ***************************************************************************************************
*/
extern void EpmHInt_SetNxtInt (sint16 numIncSyncInt);

/**
 ***************************************************************************************************
 * Configure the GTC for next angular event
 *
 * This function uses another interface function to convert the absolute angle position of the next
 * task into hardware angle base.This output of the interface function is directly copied into the
 * GTC comparator.
 ***************************************************************************************************
*/
extern void EpmHInt_AngleEvent_GtcUpdate (sint32 GtcTicks);



/**
 ***************************************************************************************************
 * Function to disable the anglular event interrupt
 *
 * This function is called by the EpmSeq module during SyncIni task. Interrupt is disabled by
 * clearing the SRE bit of the Interrupt Service Node.
 *
 ***************************************************************************************************
*/
void EpmHInt_AngleEvent_Disabl (void);
/**
 ***************************************************************************************************
 * Enable/Disable interrupts
 *
 * This function enables or disables the interrupts. The bits given in stInt represent the
 * interrupts which should be enabled. All other interrupt sources are disabled.
 *
 * \param   stInt Interrupt which should be enabled
 * \arg     EPMHINT_CRS enable crankshaft-interrupts (Single Bits could also be set)
 * \arg     EPMHINT_CAS enable/disable Camshaft-Interrupts (Single Bits could also be set)
 * \arg     EPMHINT_SYNCRO enable Syncro-Interrupt (this is automatically done by programming the
 *          next syncro-interrupt)
 * \arg     for single crankshaft- or camshaft interrupts refer to the values of the enumerator
 *          EpmHInt_numIntTyp_t
 ***************************************************************************************************
 */
extern void EpmHInt_SetEnableInt(uint32 stInt);


/**
 ***************************************************************************************************
 * Get interrupt type
 *
 * This function checks, if the PCP is changing the global interrupt type. If so, it reads the value
 * as long the PCP operates on this value. If the PCP is not changing the value, a copy of this
 * value is made and the global value is reset. The copy is returned to the calling function.
 *
 * \return  Interrupt-Type the values could appear together, e.g. EPMHINT_CRS & EPMHINT_CAS
 * \retval  EPMHINT_CRS crankshaft-interrupt - normaly only single bits should be set, for
 *          detailed interrupttype refer to the defines
 * \retval  EPMHINT_CAS camshaft-interrupt - normaly only single bits should be set, for
 *          detailed interrupttype refer to the defines
 * \retval  EPMHINT_SYNCRO syncro-interupt
 * \retval  to demask the interrupt type use the values of the enumerator EpmHInt_numIntTyp_t
 ***************************************************************************************************
*/
extern uint32 EpmHInt_GetIntTyp(void);


/**
 ***************************************************************************************************
 * Get value of increment counter at time of interrupt activation
 *
 * This function returns the value of EpmHInt_ctInc. This value is a copy of EpmHCrS_ctInc which is
 * made before the CPU-EPM-interrupt is set.
 * \return  EpmHInt_ctInc increment counter at time of interrupt activation
 ***************************************************************************************************
*/
extern uint8 EpmHInt_GetCtInc(void);

#endif
