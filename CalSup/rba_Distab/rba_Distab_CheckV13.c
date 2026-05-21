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
#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)
/**
 ***************************************************************************************************
 * rba_Distab_CheckV13 - check measurement pointer
 *
 * check address and allignment of measurement pointer to prevent a reset caused by an invalid
 * measurement configuration. Should only be called from rba_Distab_CheckProc.
 * Should only be called, if raster is labeled invalid.
 *
 * \param   const Distab_Info_t* Distab_Info_pcst pointer to Distab Info structure
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Distab_CheckV13(const rba_Distab_Info_tst* Distab_Info_pcst)
{
    const rba_Distab_V13_tst *Distab_V13_pcst;

    Distab_V13_pcst = Distab_Info_pcst->Distab_Info_pcst;

    if(Distab_V13_pcst->stActive_u8 != 0u)  /* Table activated? */
    {
        /* Display table measurement: check */
        /* Triggered direct measurement: all numElement = 0, no element of adMeasure_au32[] used */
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
            uint32 stInvalidType_u32;        /* OR-ed bits of all addresses */
            uint32 stInvalid_u32;            /* contains masked address bits which must not be set */

            adMeasure_pcu32     = &(Distab_V13_pcst->adMeasure_au32[0]);
            stInvalidType_u32   = 0uL;

            /* 64 Bit Data */
            while(numElement64_u32 > 0uL)
            {
                stInvalidType_u32 |= *adMeasure_pcu32;
                adMeasure_pcu32++;
                numElement64_u32--;
            }
            /*  processor is able to access 64bit data on 32bit aligned addresses */
            stInvalid_u32 = stInvalidType_u32 & (4uL - 1uL);

            /* 32 Bit Data */
            while(numElement32_u32 > 0uL)
            {
                stInvalidType_u32 |= *adMeasure_pcu32;
                adMeasure_pcu32++;
                numElement32_u32--;
            }
            /*  processor is able to access 32bit data on 16bit aligned addresses: same as 16bit data below */

            /* 16 Bit Data */
            while(numElement16_u32 > 0uL)
            {
                stInvalidType_u32 |= *adMeasure_pcu32;
                adMeasure_pcu32++;
                numElement16_u32--;
            }
            /*  processor is able to access 16bit data on 16bit aligned addresses */
            stInvalid_u32 |= stInvalidType_u32 & (2uL - 1uL);

            /* Configuration is valid: set flag. */
            if(stInvalid_u32 == 0uL)
            {
                *(Distab_Info_pcst->stValid_pu8) = 1u;
            }
        }
    }
    return;
}
/* (RBA_DISTAB_TYPE == RBA_DISTAB_V13) */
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
