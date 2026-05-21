/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/**
 ***********************************************************************************************************************
 * \moduledescription
 *              Dynamic memory emulation driver
 *
 * \scope           API
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_Dme.h"

#include "rba_BswSrv.h" /* required by rba_Dme_Prv.h */
#include "rba_MemLay.h" /* required by rba_Dme_Prv.h */
#include "rba_Reg.h"    /* required by rba_Dme_Prv.h */

#ifdef RBA_MEMLAY_EDRAM_START
#  include "rba_Eec.h"
#endif
#ifdef RBA_DME_CFG_ETKS_ENABLE
#  include "rba_Etks.h"
#endif

#include "rba_Dme_Prv.h"

/* Copy to flash requires sorted PTA/DSERAP vector table */
#ifndef RBA_DME_CFG_UNSORTED_VECTTAB
/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

#ifdef RBA_DME_OVL
#define RBA_DME_NUM_OVERLAY_LOCAL RBA_MEMLAY_NUM_OVERLAY_CAL
#else
#define RBA_DME_NUM_OVERLAY_LOCAL 0
#endif

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/* Interface structures for copy to flash done in CB.                       */
/* Any structure layout change requires changing the value of ctVersion_u8. */
#define RBA_DME_START_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"
static rba_Dme_CopyFlash_tst rba_Dme_CopyFlash_st;
#if (RBA_DME_NUM_OVERLAY_LOCAL > 0)
static rba_Dme_CopyFlashRedirect_tst rba_Dme_CopyFlashRedirect_ast[RBA_DME_NUM_OVERLAY_LOCAL];
#endif
#define RBA_DME_STOP_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 *********************************************************************
 * rba_Dme_CopyFlashPrepare - make preparations for copy to flash.
 *
 * Make preparations for copy to flash.
 * Copy to Flash is not possible, if EmulationDevice is used for calibration
 * Only internal Overlay is supported. No ETK-S, and no ED.
 * It is not recomended to use copy to flash, if a variant dataset is configured.
 *
 * \param   uint32 ctCalPage_u32 - calibration page number to copy
 * \return  pointer to Copy Flash info table required by rba_Dme_CopyFlashRead.
 * \retval    NULL_PTR: copy to flash is not possible
 * \retval    else: pointer to rba_Dme_CopyFlash_tst
 * \seealso
 * \usedresources
 *********************************************************************
 */
rba_Dme_CopyFlash_tst* rba_Dme_CopyFlashPrepare(uint32 ctCalPage_u32)
{
    rba_Dme_CopyFlash_tst* CopyFlash_pst = &rba_Dme_CopyFlash_st;

    /* check, if copy to flash is allowed */
    /* MR12 RULE 13.5 VIOLATION: side effects of conditional call is well defined and intended  */
    if((ctCalPage_u32 < (uint32)RBA_DME_NUM_PAGE)
       #ifdef RBA_MEMLAY_EDRAM_START
        &&(rba_Eec_EdRamAvailable() == 0u)
       #endif
       #ifdef RBA_DME_CFG_ETKS_ENABLE
        && (rba_Etks_IsActive() == 0u)
       #endif
      )
    {
        #if (RBA_DME_NUM_OVERLAY_LOCAL > 0)
        rba_Dme_CopyFlashRedirect_tst *Redirect_pst;

        Redirect_pst                = &rba_Dme_CopyFlashRedirect_ast[0];
        CopyFlash_pst->Redirect_pst = &rba_Dme_CopyFlashRedirect_ast[0];
        #else
        CopyFlash_pst->Redirect_pst = NULL_PTR;
        #endif

        CopyFlash_pst->ctVersion_u8 = 0x10; /* update this number if interface structure changes */

        /* store informations for first table driven redirection: link offset */
        CopyFlash_pst->numRedirectPre_u8 = 0; /* warn: unused */

        /* store informations for PTA/DSERAP redirection */
        #ifdef RBA_DME_PTA_READ
        {
            CopyFlash_pst->numVectTabElement_u16    = (uint16)rba_Dme_PtaConfig_cst.numVectTabElement_u32;
            CopyFlash_pst->adrVectTabFlash_pu32     = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32;
            CopyFlash_pst->adrVectTabCopy_pu32      = rba_Dme_pst->Pta_st.adrPage_apu32[ctCalPage_u32];
        }
        #else
        {
            CopyFlash_pst->numVectTabElement_u16    = 0;
            CopyFlash_pst->adrVectTabFlash_pu32     = NULL_PTR;
            CopyFlash_pst->adrVectTabCopy_pu32      = NULL_PTR;
        }
        #endif

        /* store informations for second table driven redirection: overlay */
        #if (RBA_DME_NUM_OVERLAY_LOCAL > 0)
        {
            rba_Dme_OvlSet_tst* OvlSet_pst;
            uint32 stOvlEnable_u32;
            uint32 numRedirectPost_u32;

            OvlSet_pst      = &(rba_Dme_pst->Ovl_st.OvlSet_st);
            stOvlEnable_u32 = rba_Dme_pst->Ovl_st.stOvlEnable_au32[ctCalPage_u32];
            numRedirectPost_u32 = 0;

            /* It is guaranteed, that <= RBA_MEMLAY_NUM_OVERLAY_CAL bits are set */
            /* Loop over allocated overlay sets. First set is always present */
            do
            {
                /* add ative redirections */
                if((stOvlEnable_u32 & 1u) != 0u)
                {
                    Redirect_pst->adrOffset_u32 = OvlSet_pst->adrRedirect_u32 - OvlSet_pst->adrTarget_u32;
                    Redirect_pst->adrStart_u32  = OvlSet_pst->adrTarget_u32;
                    /* subtract inverted value instead of adding */
                    Redirect_pst->adrLimit_u32  = OvlSet_pst->adrTarget_u32 - OvlSet_pst->Mask_u32;
                    Redirect_pst++;
                    numRedirectPost_u32++;
                }
                OvlSet_pst = OvlSet_pst->Next_pst;
                stOvlEnable_u32 >>= 1u;
            } while(OvlSet_pst != NULL_PTR);

            CopyFlash_pst->numRedirectPost_u8 = (uint8)numRedirectPost_u32;
        }
        #else
        CopyFlash_pst->numRedirectPost_u8 = 0;
        #endif
    }
    else
    {
        /* copy to flash is not allowed */
        CopyFlash_pst = NULL_PTR;
    }

    return CopyFlash_pst;
}
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/* Copy to flash requires sorted PTA/DSERAP vector table */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
