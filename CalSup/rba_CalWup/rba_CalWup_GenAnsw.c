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
</RBHead>*/

/*!
 * \rba_comp rba_CalWup
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_CalWup.h"

#if (RBA_CALWUP_ENABLE == STD_ON)

#include "WdgIf.h"
#if (!defined(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGIF_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (WDGIF_TYPES_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_CalWup_Prv.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_CALWUP_WD_ANSWER_XOR_TAG                0xFFUL

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define  RBA_CALWUP_START_SEC_CONST_UNSPECIFIED
#include RBA_CALWUP_MEMMAP_H
static const uint32 rba_CalWup_PartResponse1_cu32[] =
{
    0x42894292UL, 0xED837D07UL, 0x179978E2UL, 0x9CB76353UL,
    0x0C466C32UL, 0x944C64A7UL, 0x1D161202UL, 0x83701CFBUL,
    0x99E90662UL, 0x01D30EC7UL, 0xF55905B2UL, 0x5E673E13UL,
    0xC0663F82UL, 0x4F1C2067UL, 0xB75627D2UL, 0xA050A04BUL
};
static const uint32 rba_CalWup_PartResponse2_cu32[] =
{
    0xBD86B26DUL, 0x5DC3C2B7UL, 0xFE809E0BUL, 0x3AE1CAF5UL,
    0x79C31647UL, 0xAE86519DUL, 0x7E857E61UL, 0xAFAC3FD7UL,
    0x4BCBDBB0UL, 0x9CBE9C5AUL, 0x316DCE76UL, 0xD51CBA98UL,
    0x98CE68DAUL, 0x58FB3870UL, 0xF9E8669CUL, 0xA1A1AE4AUL
};
#define  RBA_CALWUP_STOP_SEC_CONST_UNSPECIFIED
#include RBA_CALWUP_MEMMAP_H

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/**
 ***************************************************************************************************
 * \brief CalWup_PerformCorrAnsw - generates the answer to the CY327 question
 *
 * The complete answer is calculated by XOR - combination of part 1, part 2 and 0xFF
 * It is a requirement from the monitoring team that there is no table which contains the complete
 * answer list!
 *
 * \param   numQuery_ui: WD Query from CY327
 * \return             : answer to query
 *
 ***************************************************************************************************
*/
uint32 rba_CalWup_PerformCorrAnsw(uint32 numQuery_u32)
{
    uint32 QueryResponse_u32;

    /* initialize response to an invalid answer                                                   */
    QueryResponse_u32 = 0xFFFF0000UL;

    if(numQuery_u32 < 16U)
    {   /* get the correct answer for the current query                                           */
        QueryResponse_u32 = (rba_CalWup_PartResponse1_cu32[numQuery_u32] ^
                             rba_CalWup_PartResponse2_cu32[numQuery_u32] ^
                             ((uint32)RBA_CALWUP_WD_ANSWER_XOR_TAG)); // Changed from rba_CalWup_XorTag_u8
    }

    return  QueryResponse_u32;
}

#define  RBA_CALWUP_STOP_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/* (RBA_CALWUP_ENABLE == STD_ON) */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
