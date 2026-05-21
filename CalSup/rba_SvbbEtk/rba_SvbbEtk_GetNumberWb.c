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

#include "rba_Svbb.h"

#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"



#if (RBA_SVBB_ENABLE != 0)
#if (RBA_SVBB_ETK_ENABLE != 0)


#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"


#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
/**
 ***************************************************************************************************
 * rba_SvbbEtk_GetNumberWb
 *
 * Get total number of all active reverse Distabs (=Writebacks)
 * All SP are scanned, if receiption of stimulidata is expected
 * Function is only called, if Etks is available
 *
 * \param    no parameter
 * \return   uint32 ctActiveWb_u32
 ***************************************************************************************************
 */
uint32 rba_SvbbEtk_GetNumberWb(void)
{
    uint32 ctActiveWb_u32 = 0uL;          /* return value: Number of Writebacks */

    /* check, if valid Bypass config is existing */
    if (rba_SvbbEtk_SrvPtResId_KWB[0] == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
    {
        uint32 ct_u32;
        /* loop over all SP */
        for (ct_u32=1uL; ct_u32<=RBA_SVBB_ETK_NUM_SP; ct_u32++)
        {
            uint32 ctRaster_u32 = rba_SvbbEtk_SrvPtResId_KWB[ct_u32];
            /* Is this SP active ? */
            if (ctRaster_u32 != 0uL)
            {
                ctRaster_u32 --;
                /* Is this SP really active ? */
                if (rba_SvbbEtk_SrvPtEnabled_KWB[ctRaster_u32] == 1u)
                {
                    /* Get ServicePointDescriptor of current SP */
                    const rba_SvbbEtk_ServicePointDescriptor_tst* ThisServicePointDescriptor_pcst = &rba_SvbbEtk_ServicePointDescriptor_cast[ctRaster_u32];

                    /* check, if stim data is expected at Sp_Pre */
                    if(ThisServicePointDescriptor_pcst->AdrTabToEcuPre_pst != NULL_PTR)
                    {
                        ctActiveWb_u32 ++; /* increment number of configured Writebacks */
                    }

                    /* check, if stim data is expected at Sp_Post */
                    if(ThisServicePointDescriptor_pcst->AdrTabToEcuPost_pst != NULL_PTR)
                    {
                        ctActiveWb_u32 ++; /* increment number of configured Writebacks */
                    }

                    /* check, if stim data is expected for hooked Sp */
                    if(ThisServicePointDescriptor_pcst->DatTabToEcuPre_pst != NULL_PTR)
                    {
                        ctActiveWb_u32 ++; /* increment number of configured Writebacks */
                    }
                }
            }
        }
    }

    return ctActiveWb_u32;
}


/* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
#endif

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (EBA_SVBB_ETK_ENABLE == 1) */
#endif

/* (RBA_SVBB_ENABLE != 0) */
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
