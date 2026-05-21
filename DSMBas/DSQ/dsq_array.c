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
 *  DSM API to get an individual array element from a DSQ array
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* no configuration headers are allowed here, because the lib cant be adopted to them             */
#include "common.h"       /* Project definitions                                                */
#include "dsq_inf.h"

/**
 ***************************************************************************************************
 * Help function for access of array elements within signal quality arrays.
 *
 * Because of the Typedef protected signals quality reference numbers a simple
 * add is not sufficient. For this reason the conversion function is needed.
 *
 * \param            Name of status array = name from defineSignalQualiy
 * \param            Array index = offset from array base number
 * \return           reference number of DSQType for array element Index
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DSM_DSQType DSM_DSQArray(DSM_DSQType SQName, uint idx)
{
    SQName.id += (uint16) idx;
    return(SQName);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
