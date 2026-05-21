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


#ifndef RBA_SYC_ECUOFFTIME_H
#define RBA_SYC_ECUOFFTIME_H


/**
 * \file rba_SyC_EcuOffTime.h
 * \addtogroup rba_SyC_EcuOffTime
 * \brief System Control header for ECU Off Time calculation.
 *
 * @{
 */

#include "Std_Types.h"


/**
 * \brief Datatype for validity of ECU Off Time.
 *
 * Used internally and via API to calculate and publish status of validation of the ECU Off Time.
 */
typedef enum
{
    RBA_SYC_ECUOFFTIME_VALIDITY_UNKNOWN                 = 0,  //!< Validity is unknown, e.g. initialization not done yet
    RBA_SYC_ECUOFFTIME_VALIDITY_VALID                   = 1,  //!< ECU Off Time is valid
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_DISABLED        = 2,  //!< ECU Off Time is invalid because it is disabled
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_READ_ERROR      = 3,  //!< ECU Off Time is invalid because hardware could not be read
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_IRRSWOFF        = 4,  //!< ECU Off Time is invalid because ECU was switched off irregular
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_POWERFAIL       = 5,  //!< ECU Off Time is invalid because ECU has lost power supply
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_WRONG_MODE      = 6,  //!< ECU Off Time is invalid because hardware was in wrong mode
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_NOT_RUNNING     = 7,  //!< ECU Off Time is invalid because hardware was not running and has not expired
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_STORAGE_ERROR   = 8,  //!< ECU Off Time is invalid because data could not be stored
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_EXTERNAL        = 9,  //!< ECU Off Time is marked as invalid from an external source
    RBA_SYC_ECUOFFTIME_VALIDITY_VALID_EXPIRED           = 10, //!< ECU Off Time is valid and hardware has expired during ECU was switched off
    RBA_SYC_ECUOFFTIME_VALIDITY_INVALID_DATA            = 11  //!< ECU Off Time is invalid because of data inconsistency
} rba_SyC_EcuOffTime_Validity_ten;


/**
 * \brief Datatype for states of ECU Off Time.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum
{
    RBA_SYC_ECUOFFTIME_NOT_ACTIVE                =  0, //!< initial state
    RBA_SYC_ECUOFFTIME_WAIT                      =  1, //!< state to wait for 5 seconds 
    RBA_SYC_ECUOFFTIME_CHECK                     =  2, //!< state to check the real-time clock
    RBA_SYC_ECUOFFTIME_DONE                      =  3  //!< activities for EcuOffTime done

} rba_SyC_EcuOffTime_States_ten;


/* service ids */
#define RBA_SYC_ECUOFFTIME_INIT_SERVICE_ID                      (150)
#define RBA_SYC_ECUOFFTIME_MAINFUNCTION_SERVICE_ID              (151)
#define RBA_SYC_ECUOFFTIME_SHUTDOWN_SERVICE_ID                  (152)
#define RBA_SYC_ECUOFFTIME_GETVALUE_SERVICE_ID                  (153)
#define RBA_SYC_ECUOFFTIME_GETLASTERROR_SERVICE_ID              (154)


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

FUNC(void, AUTOMATIC) rba_SyC_EcuOffTime_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_EcuOffTime_MainFunction(void);
FUNC(void, AUTOMATIC) rba_SyC_EcuOffTime_Shutdown(void);

/* APIs */
FUNC(uint32,                          AUTOMATIC) rba_SyC_EcuOffTime_GetValue(void);
FUNC(rba_SyC_EcuOffTime_Validity_ten, AUTOMATIC) rba_SyC_EcuOffTime_GetLastError(void);

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

/* RBA_SYC_ECUOFFTIME_H */
#endif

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
