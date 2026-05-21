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


/*
 ***************************************************************************************************
 *    Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "accprappl_inf.h"
#include "accprappl_priv.h"


/*
 ***************************************************************************************************
 *    Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *    Functions
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * AccPrAppl_ExternalFunctionDemo
 *
 * This function demonstrates the external function interface of the MDG1 Access Protection.
 * The function is simplified and does not use the start address and length of the requested
 * memory area (1st and 2nd parameter). Instead it inspects the type of access (3rd parameter)
 * and generally denies any write access request and does not further restrict any read access
 * request.
 *
 * Note: The return value of this function (calculated permission level) will only be used
 * within MDG1 Access Protection to *further restrict* (bitwise AND) the temporary permission
 * level (calculated in AccPr_ChkAccPermExt()). This means such an external function cannot
 * be used to expand the access decision within AccPr_ChkAccPermExt().
 *
 * \param       arg_adStart_u32     a pointer to memory area, i.e. the start address
 * \param       arg_size_u32        the length of the memory area (in bytes)
 * \param       arg_direction_u8    type of access (read or write)
 * \retval      _stRetVal_u16       calculated permission level
 *
 ***************************************************************************************************
 */

uint16 AccPrAppl_ExternalFunctionDemo(
		uint32 arg_adStart_u32,
		uint32 arg_size_u32,
		uint8  arg_direction_u8)
{
	uint16 _stRetVal_u16;

	PARAM_UNUSED(arg_adStart_u32); // suppress compiler warning
	PARAM_UNUSED(arg_size_u32);    // suppress compiler warning

	if (arg_direction_u8 == ACCPR_ST_WRITE)
	{
		_stRetVal_u16 = 0x0000;    // any write access request will be denied
	}
	else if (arg_direction_u8 == ACCPR_ST_READ)
	{
		_stRetVal_u16 = 0xFFFF;    // any read access request will not be further restricted
	}
	else
	{
		// Undefined type of access (should not happen with previous check in AccPr_ChkAccPermExt)
		_stRetVal_u16 = 0x0000;    // deny access because of undefined parameter
	}

	return _stRetVal_u16;
}
