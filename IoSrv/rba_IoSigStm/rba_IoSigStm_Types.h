/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
 </RBHead>*/

#ifndef RBA_IOSIGSTM_TYPES_H
#define RBA_IOSIGSTM_TYPES_H

/*
 **********************************************************************************************************************
 * Type definitions

 **********************************************************************************************************************
*/
// Type for stm signal id's
typedef uint16 rba_IoSigStm_idSignal_tu16;

// Type for under lying driver's signal state(active/idle)
typedef uint8 rba_IoSigStm_tu8;

// Type for the states of digital I/O signals on ECU level
typedef enum
{
    rba_IoSigStm_stIdle_e   = STD_IDLE,
    rba_IoSigStm_stActive_e = STD_ACTIVE
} rba_IoSigStm_stSignal_ten;

// ARREF: IoSigStm_RBA_2947
// Type for defining one complete data set of post-build configuration
typedef struct
{
    const rba_IoSigStm_idSignal_tu16 *rba_IoSigStm_ConfigSet_SignalNames_au16; // Array of signal Names
} rba_IoSigStm_PbConfig_tst;

// Type for defining ID of post build data set
typedef uint8 rba_IoSigStm_ConfigType;

#endif
