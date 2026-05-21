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




#ifndef RBA_AMU_TYPES_H
#define RBA_AMU_TYPES_H

///////////////////////////////////////////////////////////////////////////////
// This file supports AMU data format 2.0 !!!!
///////////////////////////////////////////////////////////////////////////////

// This file encapsulates all rba_Amu types.

//- Includes ------------------------------------------------------------------
/*!
 * \rba_comp rba_Amu_Types
 *  @{
 */

#include "Mcu.h"
#include "Mcu_Cfg_Machine.h"

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

//! \brief This data type describes the possible Model calculation states.
typedef enum
{
    AMU_NOT_OK_E,
    AMU_OK_E,                           //!< AMU calculation/parameter set OK
    AMU_OUTOFRANGE_E,                   //!< wrong AMU model index
    AMU_INPLIMIT_E,                     //!< Input vector was limited to valid range
    AMU_DATAINVALID_E,                  //!< passed AMU data not valid */
    AMU_DATAFORMATINVALID_E,            //!< Formatversion of AMU data not valid
    AMU_CALCERROR_E,                    //!< calculation error occurred
    AMU_CALCTIMEOUT_E,                   //!< calculation timeout reached
    AMU_LIMITED_E,                      //!< Outer Loop has been limited
    AMU_CANCELLED_E                     //!< calculation has been cancelled
}rba_Amu_Status_ten;


//! \brief This data type describes the calculation state.
typedef enum
{
  RBA_AMU_MODEL_CALC_INIT = 0,          //!< Model calculation initialized.
  RBA_AMU_MODEL_CALC_FINISHED,          //!< Model calculation finished.
  RBA_AMU_MODEL_CALC_PENDING            //!< Model calculation running.
} rba_Amu_ModelResultType_ten;



//#endif //(RBA_AMU_CFG_USED == STD_ON)
#endif // RBA_AMU_TYPES_H

/*! @} */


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

