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


/*
 ***************************************************************************************************
 * global variables
 ***************************************************************************************************
 */
#if(RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_ETK_ENABLE == 1)


#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

#if (RBA_SVBB_HBB64_SUPPORTED == 1)

/**
 ***************************************************************************************************
 * rba_SvbbEtk_GetHbbValue64
 *
 * rba_SvbbEtk_GetHbbValue64 is a callback function which is called from an Intervention Point (from Hook Based Bypass)
 * An 64bit value is read from a buffer. the buffer is specified via Vector and Channel
 *
 * \param   const uint32 SP_cu32      - Channel/Sp-Number
 * \param   const uint32 Vector_cu32  - Offset inside Buffer with Stimuli-values
 * \param   uint64 Value_u64          - Return value, if buffer is not available
 * \return  Stimvalue
 ***************************************************************************************************
 */
rba_Svbb_uint64 rba_SvbbEtk_GetHbbValue64(const uint32 SP_cu32, const uint32 Vector_cu32, rba_Svbb_uint64 Value_u64)
{
    uint32 ctRaster_u32 = rba_SvbbEtk_SrvPtResId_KWB[SP_cu32];

    if (ctRaster_u32 != 0uL)
    {
        const rba_SvbbEtk_ServicePointDescriptor_tst* ThisServicePointDescriptor_pcst; /* Pointer to current Service Point */
        rba_SvbbEtk_StimuliHeader_tst*                DatTabToEcuPre_pst;              /* Pointer to stimuli-values */

        ctRaster_u32 --;

        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
        /* Stimdata received at least one time for this raster ? */
        if  (rba_SvbbEtk_StimDataReceived_au8[ctRaster_u32] != 0)
        #endif
        {
            ThisServicePointDescriptor_pcst = &rba_SvbbEtk_ServicePointDescriptor_cast[ctRaster_u32];
            DatTabToEcuPre_pst              = ThisServicePointDescriptor_pcst->DatTabToEcuPre_pst;
            if (DatTabToEcuPre_pst != NULL_PTR)
            {
                uint32 adStimDat_u32;

                /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
                adStimDat_u32  = (uint32) &DatTabToEcuPre_pst->adStimDat_au32[0];
                // -4 is needed, because *_bypass.vector uses &BypassRevPOre00 DAQ as base-adress and not the first stim value as base adress, wqhich is inside DatTabToEcuPre_pst->adStimDat_au32[0].
                adStimDat_u32 += Vector_cu32-4uL;

                /* second stimuli-buffer is used, if current counter is an even number */
                if ( (rba_SvbbEtk_State_st.Raster_ast[ctRaster_u32].ctStimPreLastStep_u8 & 1u) == 0u)
                {
                    /* add offset for second buffer, the adress is aligned to 4 */
                    adStimDat_u32 += DatTabToEcuPre_pst->TableLength_u16;
                }

                /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
                Value_u64 = *((rba_Svbb_uint64*)adStimDat_u32);
            }
        }
    }

    return Value_u64;
}

/* (RBA_SVBB_HBB64_SUPPORTED == 1) */
#endif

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
