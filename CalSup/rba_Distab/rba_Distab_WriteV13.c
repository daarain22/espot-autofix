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
#include "rba_Etks.h"
#include "rba_BswSrv.h"
#include "rba_Reg.h" /* required by rba_Distab_Prv.h */
#include "Mcu.h" /* required by rba_Distab_Prv.h */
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

#define RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)
/**
 ***************************************************************************************************
 * rba_Distab_WriteV13 - copy measurement data
 *
 * copy measurement data
 *
 * \param   const rba_Distab_Info_tst* Distab_Info_pcst   pointer to Distab Info structure
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Distab_WriteV13(const rba_Distab_Info_tst* Distab_Info_pcst)
{
    const rba_Distab_V13_tst *Distab_V13_pcst;
    uint8 stValid_u8;

    Distab_V13_pcst = Distab_Info_pcst->Distab_Info_pcst;
    stValid_u8     = *(Distab_Info_pcst->stValid_pu8);

    if(stValid_u8)
    {
        if(Distab_V13_pcst->stActive_u8 != 0u)
        {
            /* Display table measurement: copy data */
            /* Triggered direct measurement: all numElement = 0 */
            uint32  numElement64_u32;
            uint32  numElement32_u32;
            uint32  numElement16_u32;
            uint32  numElement8_u32;
            uint32  numPointer_u32;
            uint32  numChannelBytes_u32;

            numElement64_u32 = Distab_V13_pcst->numElement64_u8;
            numElement32_u32 = Distab_V13_pcst->numElement32_u8;
            numElement16_u32 = Distab_V13_pcst->numElement16_u8;
            numElement8_u32  = Distab_V13_pcst->numElement8_u8;

            numPointer_u32      = numElement64_u32 + numElement32_u32 +
                                  numElement16_u32 + numElement8_u32;
            numChannelBytes_u32 = (numElement64_u32 * 8uL) + (numElement32_u32 * 4uL) +
                                  (numElement16_u32 * 2uL) +  numElement8_u32;

            /* process distab only if it is valid */
            if((numPointer_u32      <= (uint32)(Distab_Info_pcst->numPointer_u16)) &&
               (numChannelBytes_u32 <= (uint32)(Distab_Info_pcst->numChannelBytes_u16)))
            {
                const uint32* adMeasure_pcu32;   /* pointer to current measure address */
                uint32        adChannel_u32;    /* current channel address */

                /* MR12 RULE 11.4 VIOLATION: cast of address */
                adMeasure_pcu32 = &(Distab_V13_pcst->adMeasure_au32[0]);
                adChannel_u32   = (uint32)(Distab_Info_pcst->Channel_pu8);

                /* 64 Bit Data */
                while(numElement64_u32 > 0uL)
                {
                    /* MR12 RULE 11.4 VIOLATION: cast of address */
                    *(rba_Distab_uint64*)adChannel_u32 = *(rba_Distab_uint64*)*adMeasure_pcu32;
                    adChannel_u32 += 8uL;
                    adMeasure_pcu32++;
                    numElement64_u32--;
                }

                /* 32 Bit Data */
                while(numElement32_u32 > 0uL)
                {
                    /* MR12 RULE 11.4 VIOLATION: cast of address */
                    *(uint32*)adChannel_u32 = *(uint32*)*adMeasure_pcu32;
                    adChannel_u32 += 4uL;
                    adMeasure_pcu32++;
                    numElement32_u32--;
                }

                /* 16 Bit Data */
                while(numElement16_u32 > 0uL)
                {
                    /* MR12 RULE 11.4 VIOLATION: cast of address */
                    *(uint16*)adChannel_u32 = *(uint16*)*adMeasure_pcu32;
                    adChannel_u32 += 2uL;
                    adMeasure_pcu32++;
                    numElement16_u32--;
                }

                /* 8 Bit Data */
                while(numElement8_u32 > 0uL)
                {
                    /* MR12 RULE 11.4 VIOLATION: cast of address */
                    *(uint8*)adChannel_u32 = *(uint8*)*adMeasure_pcu32;
                    adChannel_u32 += 1uL;
                    adMeasure_pcu32++;
                    numElement8_u32--;
                }
            }
            else
            {
                /* distab content invalid, invalidate table */
                stValid_u8 = 0u;
                /* write back validation state */
                *(Distab_Info_pcst->stValid_pu8) = stValid_u8;
            }
        }
        else
        {
            /* Table not active, invalidate table */
            stValid_u8 = 0u;
            /* write back validation state */
            *(Distab_Info_pcst->stValid_pu8) = stValid_u8;
        }
    }

    if(stValid_u8)
    {
        rba_Etks_Trigger(Distab_Info_pcst->Trigger_u8);
    }
    return;
}

/* (RBA_DISTAB_TYPE == RBA_DISTAB_V13) */
# endif

#define RBA_DISTAB_STOP_SEC_CODE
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
