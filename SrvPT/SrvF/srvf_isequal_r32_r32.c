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
 * $Function__:                                                                $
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
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "srvf_inf.h"

/**
 ***************************************************************************************************
 * Checks if two numbers are equal if they are equal within the given input precision.
 *
 * brief Checks if the input numbers are equal
 *
 *
 *
 * \param           X_r32     First number to be compared
 * \param           Y_r32     Second number to be compared
 * \param           Prs_r32   The input precision
 ***************************************************************************************************
 */
 #if (SRVF_ISEQUAL_R32_R32_B_LOCATION != SRVF_LOCATION_INLINE)
bool SrvF_IsEqual_R32_R32_B(real32 X_r32, real32 Y_r32, real32 Prs_r32)
{
    return (SrvF_IsEqual_R32_R32_B_inline(X_r32,Y_r32,Prs_r32));
}
/* SRVF_ISEQUAL_R32_R32_B_LOCATION != SRVF_LOCATION_INLINE */
#endif

