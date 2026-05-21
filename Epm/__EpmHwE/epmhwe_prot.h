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

#ifndef _EPMHWE_PROT_H
#define _EPMHWE_PROT_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "epmhwe_ini_prot.h"

#include "epmhcas_prot.h"
#include "epmhcrs_prot.h"
#include "epmhint_prot.h"
#include "epmhwe_fil_prot.h"
#include "epmhagclk_prot.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* MISRA RULE 90,93 VIOLATION: macro neeeds less ressources */
/**
 * The macro calculate the index of last array element.
 * The calculation occur during the compile time.
 */
#define LAST( array)  ((sizeof((array)) / sizeof((array)[0])) - 1UL)
/**
 * The macro calculate the index of last array element.
 * The calculation occur during the compile time.
 */
#define SIZE( array)  (sizeof((array)) / sizeof((array)[0]))


/**
 * Compiler switch EPMHWE_RTM_SY for EpmHwe Run Time Measuerement.
 * 0 - deactivated (no extra code).
 * 1 - activated.
 */

#if   (EPMHWE_RTM_SY == 1)    /* EpmHwe Run Time Measurement activated							  */
/**
 * Macro: Time Start.
 * The macro read System Timer and save the current time as start value for Run Time Measurement.
 * The timer value is put into an array at the position determinate by idx.
 * After store the index will be incremented.
 */
#define EPMHWE_TI_STRT(member)                                                                     \
                   	if (EpmHwe_Rtm.member.idx < LAST(EpmHwe_Rtm.member.tiStrt))                    \
                   	{                                                                              \
                    	EpmHwe_Rtm.member.idx++;                                                   \
                    }                                                                              \
                    else                                                                           \
                    {                                                                              \
                        EpmHwe_Rtm.member.idx = 0;                                                 \
                    }                                                                              \
                    EpmHwe_Rtm.member.tiStrt[EpmHwe_Rtm.member.idx] = Mcu_Rb_GetSysTimePart(TIM0)


/**
 * Macro: Time Stop.
 * The macro read System Timer and calculate the time difference for Run Time Measurement.
 * The difference is put into an array at the position determinate by current idx.
 */
#define EPMHWE_TI_STOP(member)                                                                     \
                    EpmHwe_Rtm.member.tiDiff[EpmHwe_Rtm.member.idx] = Mcu_Rb_GetSysTimePart(TIM0)- \
                    EpmHwe_Rtm.member.tiStrt[EpmHwe_Rtm.member.idx]



/**
 * Macro: Read register into variable start.
 * The macro read register value and put it to the array of start marks.
 * The array position is determinate by idx.
 * After store the index will be incremented.
 */
#define EPMHWE_TI_REG2STRT(member, reg)                                                            \
                    if (EpmHwe_Rtm.member.idx < LAST(EpmHwe_Rtm.member.tiStrt))                    \
                    {                                                                              \
                    	EpmHwe_Rtm.member.idx++;                                                   \
                    }                                                                              \
                    else                                                                           \
                    {                                                                              \
                    	EpmHwe_Rtm.member.idx = 0;                                                 \
                    }                                                                              \
                    EpmHwe_Rtm.member.tiStrt[EpmHwe_Rtm.member.idx] = (reg)


#endif


/**
 * Macro: Timer Start.
 * The macro read System Timer and save the current time as start value.
 * The System Timer work at 75MHz METIS, 80MHz LEDA Light...etc
 *
 * currently e.g.:
 *                714
 *  tiINC [µs] = ------ = 9,52 [µs]
 *                 75
 */
#define EPMHWE_TIMER_STRT( var) ((var).strt = Mcu_Rb_GetSysTimePart(TIM0))

/**
 * Macro: Timer Diff.
 * The macro read System Timer and calculate the time difference from start value.
 * The System Timer work at 75MHz METIS, 80MHz LEDA Light...etc
 */
#define EPMHWE_TIMER_DIFF( var)   ((var).diff = Mcu_Rb_GetSysTimePart(TIM0) - (var).strt)

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

#if   (EPMHWE_RTM_SY == 1)    /* EpmHwe Run Time Measurement activated							  */
/**
 * EpmHwe Run Time Measurement
 */
typedef struct
{
    uint32          idx;            /* index. 													  */
    uint32          tiDiff[120];    /* time differenz between ti_strt() and ti_stop(). 			  */
    uint32          tiStrt[120];    /* time differenz between ti_strt() and ti_stop(). 			  */

} EpmHwe_tiMeas_t;

/**
 * EpmHwe Run Time Measurement
 */
typedef struct
{
    EpmHwe_tiMeas_t     EpmHCrS_tiINC;
    EpmHwe_tiMeas_t     EpmHCrS_tiIGNTIME;
    EpmHwe_tiMeas_t     EpmHCrS_tiPllCor;
    EpmHwe_tiMeas_t     EpmHCrS_PLL;
    EpmHwe_tiMeas_t     EpmHInt_ti;
    EpmHwe_tiMeas_t     EpmHInt_tiPCP2CPU;
    EpmHwe_tiMeas_t     EpmHCaS_ti;

} EpmHwe_Rtm_t;
#endif


typedef struct
{
    uint32          strt;       /* start time stamp. 											  */
    uint32          diff;       /* time differenz between strt and stop(). 						  */

} EpmHwe_timer_t;


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#if   (EPMHWE_RTM_SY == 1)    /* EpmHwe Run Time Measurement activated							  */
extern EpmHwe_Rtm_t   EpmHwe_Rtm;
#endif

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
#endif
