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


#ifndef RBA_SYC_OBERVATIONCOUNTER_TYPES_H
#define RBA_SYC_OBERVATIONCOUNTER_TYPES_H


/**
 * @file rba_SyC_ObservationCounter_Types.h
 * @brief Internal header of system control.
 */



/**
 * \brief Enumeration for storage status.
 */
typedef enum
{
    RBA_SYC_OBSERVATIONCOUNTER_ERROR_UNKNOWN                    = 0,//!< error unknown (e.g. after PowerOn)
    RBA_SYC_OBSERVATIONCOUNTER_ERROR_NO_ERROR                   = 1,//!< no error
    RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ_REQUEST       = 2,//!< error while trigger a read request
    RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_READ               = 3,//!< error while reading occoured
    RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_WRITE_REQUEST      = 4,//!< error while trigger a write request
    RBA_SYC_OBSERVATIONCOUNTER_ERROR_STORAGE_WRITE              = 5 //!< error while writing occoured
} rba_SyC_ObservationCounter_Error_ten;


/**
 * \brief Enumeration for evaluation of the counter.
 */
typedef enum
{
  RBA_SYC_OBSERVATIONCOUNTER_EVENT_UNKNOWN = 0, /* e.g. if counter is not read yet or could not be read *///!< RBA_SYC_OBSERVATIONCOUNTER_EVENT_UNKNOWN
  RBA_SYC_OBSERVATIONCOUNTER_EVENT_OK      = 1, /* e.g. counter is zero */                                //!< RBA_SYC_OBSERVATIONCOUNTER_EVENT_OK
  RBA_SYC_OBSERVATIONCOUNTER_EVENT_NOT_OK  = 2  /* e.g. counter is not zero */                            //!< RBA_SYC_OBSERVATIONCOUNTER_EVENT_NOT_OK
} rba_SyC_ObservationCounter_Event_ten;


/* RBA_SYC_OBERVATIONCOUNTER_TYPES_H */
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
