/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_T15
//! @{
//---------------------------------------------------------------------------------------------------------------------

/**
 * \file rba_T15.h
 * \brief Public header of sub component terminal 15 signal
 *
 * Provides access
 *
 */

#ifndef RBA_T15_SIGNAL_H_
#define RBA_T15_SIGNAL_H_


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


#include "Std_Types.h"


/*
 ***********************************************************************************************************************
 * Defines / Enums
 ***********************************************************************************************************************
 */


/**
 * Status of Terminal 15
 */
typedef enum
{
    rba_T15_Signal_Off_e = 0,//!< T15 is Off
    rba_T15_Signal_On_e  = 1 //!< T15 is On

} rba_T15_Signal_Status_ten;

/**
 * Validity of Terminal 15
 */
typedef enum
{
    rba_T15_Signal_InValid_e = 0,//!< Get Interface: Signal is invalid. Integration context: Substitution is inactive
    rba_T15_Signal_Valid_e  =  1  //!<  Get Interface: Signal is valid. Integration context: Substitution is active

} rba_T15_Signal_StatusValid_ten;


/**
 * Validity of Terminal 15 Debug active one
 */
typedef enum
{
    rba_T15_SignalDbgOne_InValid_e = 0,   //!< Signal is invalid
    rba_T15_SignalDbgOne_Valid_e   = 0x568577C1  //!< Signal is valid

} rba_T15_Signal_StatusValidDbgActvOne_ten;

/**
 * Validity of Terminal 15 Debug active two
 */
typedef enum
{
    rba_T15_SignalDbgTwo_InValid_e = 0,   //!< Signal is invalid
    rba_T15_SignalDbgTwo_Valid_e   = 0x73FA2B93  //!<  Signal is valid

} rba_T15_Signal_StatusValidDbgActvTwo_ten;


/**
 * Combination of signal and validity
 */
typedef struct
{
    rba_T15_Signal_Status_ten       signal;     //!< signal status
    rba_T15_Signal_StatusValid_ten  valid;      //!< validity of signal
} rba_T15_Signal_Pair_tst;


#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/*
 ***********************************************************************************************************************
 * Processes
 ***********************************************************************************************************************
 */

FUNC(void, AUTOMATIC) rba_T15_Signal_Init(void);
FUNC(void, AUTOMATIC) rba_T15_Signal_MainFunction(void);


/*
 ***********************************************************************************************************************
 * APIs
 ***********************************************************************************************************************
 */

FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_Get(void);
FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_GetHwDeb(void);
FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_GetHwRaw(void);
FUNC(rba_T15_Signal_StatusValid_ten, AUTOMATIC) rba_T15_Signal_GetHwRawVld(void);
FUNC(void, RBA_T15_CODE) rba_T15_Signal_GetHwRawPair(rba_T15_Signal_Pair_tst *pair_pst);
FUNC(rba_T15_Signal_Status_ten, AUTOMATIC) rba_T15_Signal_GetShDwn(void);

#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"



#endif /* RBA_T15_SIGNAL_H_ */

//! @}


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/

