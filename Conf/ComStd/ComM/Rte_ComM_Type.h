//<BASDKey>
//-----------------------------------------------------------------------------
// COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of its contents to
// others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
//-----------------------------------------------------------------------------
// Administrative Information (automatically filled in)
// $Domain____:BASD$
// $Namespace_:\Comp\ComM$
// $Class_____:H_TPL$
// $Name______:Rte_ComM_Type$
// $Variant___:AR40.9.0.0$
// $Revision__:0$
//-----------------------------------------------------------------------------
//</BASDKey>

#ifndef  RTE_COMM_TYPE_H
#define  RTE_COMM_TYPE_H

// ---- Includes --------------------------------------------------------------
#include "Std_Types.h"

/* The macro RTE_COMM_MAX_CHANNEL_REQUESTERS is defined for the software build to go through, when RTE is absent.
 * When RTE is not used, the typedef ComM_UserHandleArrayType is also unused. Hence this macro is only for compilation purpose */
/* If ComM_UserHandleArrayType is desired to be used, please update proper value to macro RTE_COMM_MAX_CHANNEL_REQUESTERS */
/* If macro RTE_COMM_MAX_CHANNEL_REQUESTERS is desired to be used, please use the value defined in macro COMM_MAX_CHANNEL_REQUESTERS */
//#define RTE_COMM_MAX_CHANNEL_REQUESTERS		17

/***************************************************************************************/
/*                                      Typedefs                                       */
/***************************************************************************************/
typedef uint8 ComM_InhibitionStatusType;

typedef uint8 ComM_UserHandleType;

typedef uint8 ComM_ModeType;
/*
typedef struct
{

	uint8 numberOfRequesters;
	ComM_UserHandleType handleArray[RTE_COMM_MAX_CHANNEL_REQUESTERS];

}ComM_UserHandleArrayType;
*/
#endif

// -------- END OF FILE -------------------------------------------------------