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
 * \rba_comp rba_Etks
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"
#if (RBA_ETKS_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "rba_Etks_Prv.h"

#ifdef RBA_ETKS_ENABLE
/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */


/*
 *********************************************************************
 * used functions
 *********************************************************************
 */



#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"
/**
 ***************************************************************************************************
 * rba_Etks_OmdIsValid -  function checks, if Omd_pst is valid
 *
 * Check, ....
 * - if Omd_pst structure is identical to definition in A2L-File.
 * - checksum_u32
 * Must only be called, if rba_Etks_Prv_stActive_u8 is not 0.
 *
 * \param   rba_Etks_Omd_tst* Omd_pst  -> OMD that shall be checked
 * \return  uint32 OmdIsValid_u32
 * \retval  0 -> Omd is NOT valid
 * \retval  1 -> Omd is valid
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Etks_OmdIsValid(rba_Etks_Omd_tst* Omd_pst)
{
    uint32 OmdIsValid_u32  = 0x0uL;

    /* Check, if OMD is configured for the code, that is available in ECU
       Therefore Inca has written rba_Etks_CodeCheckPatternWp_vu64 to ECU */
    if (rba_Etks_CodeCheckPatternWp_vu64 == rba_MemLay_CompIdDs0Ref_u64)
    {
        uint32 AvailableEmuHandles_u32;
        /* The overlay-Handles 0 .. RBA_MEMLAY_NUM_OVERLAY_ETKS-1 are reserved for ETK-S */

        #if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)

        #if RBA_MEMLAY_NUM_OVERLAY_CAL != 32
        AvailableEmuHandles_u32 = ((1ul << (uint32)RBA_MEMLAY_NUM_OVERLAY_CAL)-1u );
        #else
        /* 1<<32 is undefined, therefore it is set explicitly to -1 */
        AvailableEmuHandles_u32 = 0xFFFFFFFFuL;
        #endif

        if(    (Omd_pst->OmdBodyLen_u32 <= sizeof(rba_Etks_OmdBody_tst))
            && (Omd_pst->Cid_u32        == RBA_ETKS_OMD_CID)
            && (Omd_pst->Version_u32    == RBA_ETKS_OMD_VERSION)
            && (Omd_pst->OmdBody_st.NumEmuHandles_u32 <= RBA_MEMLAY_NUM_OVERLAY_CAL)
            && (Omd_pst->OmdBody_st.AvailableEmuHandles_u32 == AvailableEmuHandles_u32)
          )
        #else

        #if RBA_MEMLAY_NUM_OVERLAY_ETKS != 32
        AvailableEmuHandles_u32 = (uint32)((1uL << (uint32)RBA_MEMLAY_NUM_OVERLAY_ETKS)-1u );
        #else
        /* 1<<32 is undefined, therefore it is set explicitly to -1 */
        AvailableEmuHandles_u32 = 0xFFFFFFFFuL;
        #endif
        #if RBA_MEMLAY_NUM_OVERLAY_ETKS_START > 0
        AvailableEmuHandles_u32 &= (uint32)(~((1uL << (uint32)RBA_MEMLAY_NUM_OVERLAY_ETKS_START)-1u));
        #endif

        if(    (Omd_pst->OmdBodyLen_u32 == sizeof(rba_Etks_OmdBody_tst) )
            && (Omd_pst->Cid_u32        == 0x01uL)
            && (Omd_pst->Version_u32    == 0x00uL)
            && (Omd_pst->OmdBody_st.NumEmuHandles_u32 == RBA_MEMLAY_NUM_OVERLAY_ETKS)
            && (Omd_pst->OmdBody_st.AvailableEmuHandles_u32 == AvailableEmuHandles_u32)
          )
        #endif

        {
            /* calculate Omd checksum */
            uint32 * Src_pu32;
            uint32 Checksum_u32;
            uint32 ctMax_u32;
            uint32 ct_u32;

            Src_pu32     = (uint32*)&Omd_pst->OmdBodyLen_u32; /* checksum is calculated over size AND omd_body */
            Checksum_u32 = Omd_pst->Checksum_u32;

            /* Checksum is calculated over OMD-Body and OmdBodyLen_u32 */
            #if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)
            ctMax_u32 = (Omd_pst->OmdBodyLen_u32 + sizeof(uint32))/ 4uL;
            #else
            ctMax_u32 = (sizeof(rba_Etks_OmdBody_tst)+sizeof(uint32))/ 4uL;
            #endif
            for(ct_u32 = 0uL; ct_u32 < ctMax_u32; ct_u32++)
            {
                Checksum_u32 ^= *Src_pu32;
                Src_pu32++;
            }

            if(Checksum_u32 == 0uL)
            {
                OmdIsValid_u32 = 1uL;
            }
        }
    }

    return OmdIsValid_u32;
}

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* RBA_ETKS_ENABLE */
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
