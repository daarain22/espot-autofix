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
 * \rba_comp rba_Distab
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Distab.h"
#include "rba_BswSrv.h"
#include "Mcu.h" /* required by rba_Distab_Prv.h */
#include "rba_Reg.h" /* required by rba_Distab_Prv.h */
#include "rba_Distab_Prv.h"

#ifdef RBA_DISTAB_ENABLE

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/

#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V17)
#  if ((RBA_DISTAB_ASMCOPY_ENABLE == STD_OFF) || (RBA_DISTAB_TESTCOMPILE == STD_ON) )
/**
 ***************************************************************************************************
 * rba_Distab_CopyV17 - copy measurement data
 *
 * copy measurement data
 *
 * \param   const uint32   Index to Event config in Event list
 * \return  void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Distab_CopyV17(const rba_Distab_EvtCfgV17_tst* EvtCfgStackV17_pcst, const uint32* adMeasure_pcu32,
                        uint32 adChannel_u32)
{
    /* Check EvtCfgStackV17_pcst and adChannel_u32 is not NULL is done before */

    /* Display table measurement: copy data */
    /* Triggered direct measurement: all numElement = 0 */
    uint32 numElement64_u32 = EvtCfgStackV17_pcst->numElement64_u16;
    uint32 numElement32_u32 = EvtCfgStackV17_pcst->numElement32_u16;
    uint32 numElement16_u32 = EvtCfgStackV17_pcst->numElement16_u16;
    uint32 numElement8_u32  = EvtCfgStackV17_pcst->numElement8_u16;

    /* 64 Bit Data */
    while(numElement64_u32 > 0uL)
    {
        /* MISRA RULE 11.3 VIOLATION: Cast must place here.
         * MR12 RULE 11.4 VIOLATION: Cast must place here.
         * Address is stored as value to move address forward for different datatypes after copy action. */
        *(rba_Distab_uint64*)adChannel_u32 = *(rba_Distab_uint64*)*adMeasure_pcu32;
        adChannel_u32 += 8uL;
        adMeasure_pcu32++;
        numElement64_u32--;
    }

    /* 32 Bit Data */
    while(numElement32_u32 > 0uL)
    {
        /* MISRA RULE 11.3 VIOLATION: Cast must place here.
         * MR12 RULE 11.4 VIOLATION: Cast must place here.
         * Address is stored as value to move address forward for different datatypes after copy action. */
        *(uint32*)adChannel_u32 = *(uint32*)*adMeasure_pcu32;
        adChannel_u32 += 4uL;
        adMeasure_pcu32++;
        numElement32_u32--;
    }

    /* 16 Bit Data */
    while(numElement16_u32 > 0uL)
    {
        /* MISRA RULE 11.3 VIOLATION: Cast must place here.
         * MR12 RULE 11.4 VIOLATION: Cast must place here.
         * Address is stored as value to move address forward for different datatypes after copy action. */
        *(uint16*)adChannel_u32 = *(uint16*)*adMeasure_pcu32;
        adChannel_u32 += 2uL;
        adMeasure_pcu32++;
        numElement16_u32--;
    }

    /* 8 Bit Data */
    while(numElement8_u32 > 0uL)
    {
        /* MISRA RULE 11.3 VIOLATION: Cast must place here.
         * MR12 RULE 11.4 VIOLATION: Cast must place here.
         * Address is stored as value to move address forward for different datatypes after copy action. */
        *(uint8*)adChannel_u32 = *(uint8*)*adMeasure_pcu32;
        adChannel_u32 += 1uL;
        adMeasure_pcu32++;
        numElement8_u32--;
    }

    return;
}
/* ((RBA_DISTAB_ASMCOPY_ENABLE == STD_OFF) || (RBA_DISTAB_TESTCOMPILE == STD_ON) ) */
#  endif
/* (RBA_DISTAB_TYPE == RBA_DISTAB_V17) */
# endif

#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* RBA_DISTAB_ENABLE */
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
