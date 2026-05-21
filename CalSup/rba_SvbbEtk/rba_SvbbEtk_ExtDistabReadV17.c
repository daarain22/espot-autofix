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
 * \rba_comp rba_Svbb
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Svbb.h"
#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"
#include "rba_Svbb_Cfg_SchM.h"

/*
 ***************************************************************************************************
 * global variables
 ***************************************************************************************************
 */

#if(RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_ETK_ENABLE == 1)


#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"


/***************************************************************************************************
 * rba_SvbbEtk_RevExtDistabReadV17
 *
 * parses display table and copies the data at the addresses to output table
 * -
 * The reverse distab function for the service based bypass provides the
 * distab functionality for sending data from the bypass system to the Ecu.
 * The function parses the reverse distab address table, reads the results of
 * the bypass computation from the bypass return table and writes the data to
 * the corresponding addresses.
 * The distab mechanism has been extended to support packed bits.
 * For this, the addresses of the base data values are used in the distab and
 * the corresponding bit masks are appended to the distab.
 * Due to the dynamic set up of this struct at Ecu runtime, the address and size
 * information must be accesses by pointers or calculated at runtime.
 *
 * If no StimData is available, 0 is copied instead
 *
 *
 * \param const rba_SvbbEtk_ExtDistabHeader_tst* const AdrTabToEcu_cpcst  pointer to Distab Info structure
 * \param const uint32 CurrentCounter_cu32                                frozen counter to decide which
 *                                                                        table is used for double buffering
 * \param const uint32 StimValuesAvailable_cu32                           State, if stimulidata is available
 *                                                                        -> At least one time Stimulidate was received.
 *
 * \return  no return value
 *
 ***************************************************************************************************
 */
void rba_SvbbEtk_RevExtDistabReadV17 (const rba_SvbbEtk_ExtDistabHeader_tst* const AdrTabToEcu_cpcst,
                                      const uint32 CurrentCounter_cu32,
                                      const uint32 StimValuesAvailable_cu32
                                     )
{

    /* if ### (AdrTabToEcu_cpcst->stChange_u8) the change flag makes no sense, therefore it is not evaluated */
    {
        uint32  numBits32_u32;
        uint32  numBits16_u32;
        uint32  numBits8_u32;
        uint32  numElement64_u32;
        uint32  numElement32_u32;
        uint32  numElement16_u32;
        uint32  numElement8_u32;
        uint32  numPointer_u32;

        const uint32* adStimAdr_pcu32;  /* pointer to current measure address */
        uint32  adStimDat_u32;          /* current channel address */
        uint32  adBitMask_u32;          /* current bitmask address */

        numElement64_u32    = AdrTabToEcu_cpcst->numElement64_u16;
        numElement32_u32    = AdrTabToEcu_cpcst->numElement32_u16;
        numElement16_u32    = AdrTabToEcu_cpcst->numElement16_u16;
        numElement8_u32     = AdrTabToEcu_cpcst->numElement8_u16;
        numBits32_u32       = AdrTabToEcu_cpcst->numBits32_u16;
        numBits16_u32       = AdrTabToEcu_cpcst->numBits16_u16;
        numBits8_u32        = AdrTabToEcu_cpcst->numBits8_u16;

        /* calculate number of stimulivalues */
        numPointer_u32      = numBits32_u32 + numBits16_u32 + numBits8_u32 +
                              numElement64_u32 + numElement32_u32 +
                              numElement16_u32 + numElement8_u32;

        adStimAdr_pcu32      = &AdrTabToEcu_cpcst->adStimAdr_au32[0];
        /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
        /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
        adBitMask_u32       = (uint32) adStimAdr_pcu32 + (numPointer_u32 * sizeof(uint32*));
        adStimDat_u32       = (uint32) AdrTabToEcu_cpcst->adStimDat_u32;
        adStimDat_u32       += 4uL; // ToDo: Als Konstante ??? --> Offset

        /* second stimuli-buffer is used, if current counter is an even number */
        if ( (CurrentCounter_cu32 & 1uL) == 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            rba_SvbbEtk_StimuliHeader_tst * StimuliHeader_pst = (rba_SvbbEtk_StimuliHeader_tst*) AdrTabToEcu_cpcst->adStimDat_u32;

            /* add offset for second buffer, the adress is aligned to 4 */
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            adStimDat_u32 += StimuliHeader_pst->TableLength_u16;
        }


        /* 64 Bit Data */
        while(numElement64_u32 > 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            if (StimValuesAvailable_cu32 != 0uL)
            {
                *( (rba_Svbb_uint64*) (*adStimAdr_pcu32) ) = *((rba_Svbb_uint64*)adStimDat_u32);
            }
            else
            {
                *( (rba_Svbb_uint64*) (*adStimAdr_pcu32) ) = 0u;
            }

            adStimDat_u32 += sizeof(rba_Svbb_uint64);
            adStimAdr_pcu32++;
            numElement64_u32--;
        }

        /* 32 Bit Data */
        while(numElement32_u32 > 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            if (StimValuesAvailable_cu32 != 0uL)
            {
                *( (uint32*) (*adStimAdr_pcu32) ) = *((uint32*)adStimDat_u32);
            }
            else
            {
                *( (uint32*) (*adStimAdr_pcu32) ) = 0u;
            }

            adStimDat_u32 += sizeof(uint32);
            adStimAdr_pcu32++;
            numElement32_u32--;
        }

        /* 32 Bit-Packed Data */
        while(numBits32_u32 > 0uL)
        {
            SchM_Enter_rba_SvbbEtk_RevDistab();   /* Suspend interrupts */

            /* Clear all bit which are selected by bitmask */
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            *( (uint32*) (*adStimAdr_pcu32) ) =
                *( (uint32*) (*adStimAdr_pcu32) ) & ((uint32) ~(*((uint32*)adBitMask_u32)));

            if (StimValuesAvailable_cu32 != 0uL)
            {
                /* set Bits according to Bitmask */
                /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
                /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
                *( (uint32*) (*adStimAdr_pcu32) ) |=   ( (*((uint32*)adStimDat_u32)) & (*((uint32*)adBitMask_u32)) );
            }


            SchM_Exit_rba_SvbbEtk_RevDistab();   /* Resume interrupts */

            adStimDat_u32 += sizeof(uint32);
            adBitMask_u32 += sizeof(uint32);
            adStimAdr_pcu32++;
            numBits32_u32--;
        }

        /* 16 Bit Data */
        while(numElement16_u32 > 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            if (StimValuesAvailable_cu32 != 0uL)
            {
                *( (uint16*) (*adStimAdr_pcu32) ) = *((uint16*)adStimDat_u32);
            }
            else
            {
                *( (uint16*) (*adStimAdr_pcu32) ) = 0u;
            }

            adStimDat_u32 += sizeof(uint16);
            adStimAdr_pcu32++;
            numElement16_u32--;
        }

        /* 16 Bit-Packed Data */
        while(numBits16_u32 > 0uL)
        {

            SchM_Enter_rba_SvbbEtk_RevDistab();   /* Suspend interrupts */

            /* Clear all bit which are selected by bitmask */
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            *( (uint16*) (*adStimAdr_pcu32) ) =
                *( (uint16*) (*adStimAdr_pcu32) ) & ((uint16) ~(*((uint16*)adBitMask_u32)));

            if (StimValuesAvailable_cu32 != 0u)
            {
                /* set Bits according to Bitmask */
                /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
                /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
                *( (uint16*) (*adStimAdr_pcu32) ) |=   ( (*((uint16*)adStimDat_u32)) & (*((uint16*)adBitMask_u32)) );
            }

            SchM_Exit_rba_SvbbEtk_RevDistab();   /* Resume interrupts */

            adStimDat_u32 += sizeof(uint16);
            adBitMask_u32 += sizeof(uint16);
            adStimAdr_pcu32++;
            numBits16_u32--;
        }

        /* 8 Bit Data */
        while(numElement8_u32 > 0uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            if (StimValuesAvailable_cu32 != 0uL)
            {
                *( (uint8*) (*adStimAdr_pcu32) ) = *((uint8*)adStimDat_u32);
            }
            else
            {
                *( (uint8*) (*adStimAdr_pcu32) ) = 0u;
            }

            adStimDat_u32 += sizeof(uint8);
            adStimAdr_pcu32++;
            numElement8_u32--;
        }

        /* 8 Bit-Packed Data */
        while(numBits8_u32 > 0uL)
        {

            SchM_Enter_rba_SvbbEtk_RevDistab();   /* Suspend interrupts */

            /* Clear all bit which are selected by bitmask */
            /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
            /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
            *( (uint8*) (*adStimAdr_pcu32) )
                = *((uint8*) (*adStimAdr_pcu32)) & ((uint8) ~(*((uint8*)adBitMask_u32)));

            if (StimValuesAvailable_cu32 != 0u)
            {
                /* set Bits according to Bitmask */
                /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
                /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
                *( (uint8*) (*adStimAdr_pcu32) ) |=   ( (*((uint8*)adStimDat_u32)) & (*((uint8*)adBitMask_u32)) );
            }

            SchM_Exit_rba_SvbbEtk_RevDistab();   /* Resume interrupts */

            adStimDat_u32 += sizeof(uint8);
            adBitMask_u32 += sizeof(uint8);
            adStimAdr_pcu32++;
            numBits8_u32--;
        }
    }
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/* (SVBB_ETK_ENABLE == 1) */
#endif
/* (RBA_SVBB_ENABLE == 1) */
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
