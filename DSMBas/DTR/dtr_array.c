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


/**
 ***************************************************************************************************
 * \moduledescription
 *  DSM Diagnostic test result array access function.
 *
 *  The functions within this file enable the use of dtr arrays
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* no configuration headers are allowed here, because the lib can't be adopted to them            */
#include "common.h"
#include "dtr_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Help function for access of array elements within DTR arrays.
 *
 * Because of the Typedef protected dtr reference numbers, a simple
 * add is not sufficient. For this reason the conversion function is needed.
 *
 * \param            Name of dtr array = name from dtr definition
 * \param            Array index = offset from array base number
 * \return           reference number of DTRType for array element Index
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DSM_DTRType DSM_DTRArray(DSM_DTRType RName, uint idx)
{
    RName.id += (uint16) idx;
    return(RName);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
