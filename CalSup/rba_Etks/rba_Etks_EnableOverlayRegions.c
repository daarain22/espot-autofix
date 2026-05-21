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
#include "Mcu.h"
#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_OVC_H
#include RBA_REG_SCU_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_PFLASH_H /* contains cal remap = overlay registers */
#endif

#if (RBA_ETKS_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#include "rba_Etks_Prv.h"

#ifdef RBA_ETKS_ENABLE

/* Workaround for Dev3 A-Step removed, therefore build has to stop */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
# if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
#  error IFX Dev3 A-Step is not supported anymore!
# endif
#endif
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
 * rba_Etks_EnableOverlayRegions - Overlay-register are set
 *
 * - The given Parameter is written to OSEL-register. Olda-Overlay-register is observed.
 * - DCache is invalidated
 * - Osel is set for all CPU
 * - JDP and IFX uC family are supported
 *
 * Must only be called, if rba_Etks_Prv_stActive_u8 is not 0.
 *
 * \param   uint32 regOsel_u32  -> RegisterValue that shall be set
 * \return  none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_EnableOverlayRegions(uint32 regOsel_u32)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    uint32 regOVCCON_u32 = 0;

    #ifdef RBA_MEMLAY_OVERLAY_OLDA
    /* Overlay area for OLDA is active: keep corresponding enable bits active */
    /* No interrupt locking is required, as overlay for OLDA is only changed at init time. */
    if((OVC0.OVR[RBA_MEMLAY_OVERLAY_OLDA].RABR & (1uL << RBA_REG_OVC_RABRx_OVEN_POS)) != 0uL)
    {
        /* enable OLDA-area*/
        regOsel_u32 |= (uint32) (1uL << (uint32)RBA_MEMLAY_OVERLAY_OLDA);
    }
    #endif

    /* set start flag if at least one overlay area can be active */
    regOVCCON_u32 |= (uint32) 1uL << RBA_REG_SCU_OVCCON_OVSTRT_POS;

    /* set DCACHE invalidation flag */
    regOVCCON_u32 |= (uint32) 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

    /* set CPU select flags for all CPUs. */
    regOVCCON_u32 |= (uint32) (1uL << (uint32)MCU_RB_NR_OF_AVL_CORES) - 1u;

    /* enable/disable overlay areas */
    /*  OVC.OSEL
    -------------
    | 31  -   0 |
    |  SHOVENx  |
    -------------
    */
    RBA_ETKS_SET_ALL_OVC(OSEL, regOsel_u32);

    /* Set OVCCON */
    SCU.OVCCON = regOVCCON_u32;

    return;
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    uint32 regOvlEnable_u32 = 0;
    uint32 ctr_u32;

    /* swap order of enable bits as required by hardware */
    /* swap content of upper and lower 16 bit bitwise */
    for(ctr_u32 = 0uL; ctr_u32 < 16uL; ctr_u32++)
    {
        regOvlEnable_u32 <<= 1uL;
        regOvlEnable_u32 |= regOsel_u32 & 0x00010001uL;
        regOsel_u32  >>= 1uL;
    }
    /* swap upper and lower 16 bit  */
    regOvlEnable_u32 = (regOvlEnable_u32 << 16uL) |
                       (regOvlEnable_u32 >> 16uL);

    /* enable/disable overlay areas. JDP requires no Overlay area for OLDA */
    /*    PFLASH.PFCRDE
    -------------
    | 0  -   31 |
    |  CRDxEN   |
    -------------
    */
    RBA_ETKS_SET_ALL_PFLASH(PFCRDE, regOvlEnable_u32);

    /* only invalidate data cache, cache size is not 0  */
    /* MISRA RULE 9.1,1.1 VIOLATION: Misra checker doesn't know assembler */
    /* MR RULE 1.2, 9.1 VIOLATION: Misra checker doesn't know assembler */
    if((RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CFG0_MXSPR_OFFSET) & 0x7FFuL) != 0uL)
    {
        uint32 regL1Csr0_u32;

        /* MISRA RULE 9.1,1.1 VIOLATION: Misra checker doesn't know assembler */
        /* MR RULE 1.2 VIOLATION: Misra checker doesn't know assembler */
        regL1Csr0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CSR0_MXSPR_OFFSET);

        /* Set data cache invalidate bit. This only invalidates cache on local core */
        /* Todo: check, if synchronous invalidate for all cores is necessary */
        /* MISRA RULE 9.1,1.1 VIOLATION: Misra checker doesn't know assembler */
        /* MR RULE 1.2, 9.1 VIOLATION: Misra checker doesn't know assembler */
        RBA_BSWSRV_JDP_MTSPR(RBA_REG_SPR_L1CSR0_MXSPR_OFFSET, regL1Csr0_u32 | 0x02uL);
        do /* wait until invalidate has finished */
        {
            /* MR RULE 1.2, 9.1 VIOLATION: Misra checker doesn't know assembler */
            regL1Csr0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CSR0_MXSPR_OFFSET);
        } while((regL1Csr0_u32 & 0x02uL) != 0uL);
    }

    return;
}
#else
#error "Machine family not supported"
#endif

#if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)

/**
 ***************************************************************************************************
 * rba_Etks_SetOverlayRegions - Overlay-register are set
 *
 * - The given parameter OmdEmuHandle_pst is written overlay register set with the number ctOmdEmuHandle_u32
 * - JDP and IFX uC family are supported
 *
 * Must only be called, if rba_Etks_Prv_stActive_u8 is not 0.
 *
 * \param   rba_Etks_OmdEmuHandle_tst *OmdEmuHandle_pst  -> Pointer to EmuHandle provided by ETK-S
 * \param   uint32 ctOmdEmuHandle_u32                    -> Number of Overlay register set
 * \return  none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_SetOverlayRegions(const rba_Etks_OmdEmuHandle_tst *OmdEmuHandle_cpst, uint32 ctOmdEmuHandle_u32)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    uint32 regOtar_u32;
    uint32 regOmask_u32;
    uint32 regRabr_u32;
    /* calculate register values for OMASK and OTAR */
    /*
    OVC.OTARx (x=0-31)
    ----------------------------
    | 31 - 28 | 27 - 5 | 4 - 0 |
    |    0    |  TBASE |   0   |
    ----------------------------
    0 should be written with 0
    */
    regOtar_u32  = ( OmdEmuHandle_cpst->VirtualAddress_u32 & 0x0FFFFFE0uL );
    /* calculate Size of Overlay region */
    /*
    OVC.OMASKx (x=0-31)
    --------------------------------------
    | 31 - 28 | 27 - 17 | 16 - 5 | 4 - 0 |
    |    0    |    1    |  OMASK |   0   |
    --------------------------------------
    */
    regOmask_u32 = ( 0x10000000uL - OmdEmuHandle_cpst->Size_u32  );
    /* calculate Address in ED-RAM of Overlay region */
    /*
    OVC.RABRx (x=0-31)
    ---------------------------------------------------
    | 31   | 30 - 27 | 26-24 | 23 22 | 21 - 5 | 4 - 0 |
    | OVEN |    0    | OMEM  |   0   | OBASE  |   0   |
    ---------------------------------------------------
    RBA_REG_OVC_RABRx_OMEM_POS = 24 (rba_Reg_ovc_Ifx_Dev3.h)
    0 should be written with 0
    */
    regRabr_u32  = (7uL << RBA_REG_OVC_RABRx_OMEM_POS) | ( OmdEmuHandle_cpst->PhysicalAddress_u32 & 0x003FFFE0uL );

    RBA_ETKS_SET_ALL_OVC(OVR[ctOmdEmuHandle_u32].RABR,  regRabr_u32);
    RBA_ETKS_SET_ALL_OVC(OVR[ctOmdEmuHandle_u32].OTAR,  regOtar_u32);
    RBA_ETKS_SET_ALL_OVC(OVR[ctOmdEmuHandle_u32].OMASK, regOmask_u32);
    return;
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    uint32 regWORD0_u32;
    uint32 regWORD1_u32;
    uint32 regWORD2_u32;
    /* JDP: set the ovl registers */

    /* write of any WORD* register deactivates the corresponding register set */
    /* flash start address */
    /*
    (PFCRDn.Word0)
    ------------------------
    |   0 - 27   | 28 - 32 |
    | LSTARTADDR |    0    |
    ------------------------
    */
    regWORD0_u32 = OmdEmuHandle_cpst->VirtualAddress_u32;

    /* calibration overlay RAM address */
    /*
    (PFCRDn.Word1)
    ------------------------
    |   0 - 27   | 28 - 32 |
    | PSTARTADDR |    0    |
    ------------------------
    */
    regWORD1_u32 = OmdEmuHandle_cpst->PhysicalAddress_u32;

    /*
    (PFCRDn.Word2)
    ------------------------------
    | 0 - 15 | 16 - 26 | 27 -31  |
    |  MxEN  |    0    | CRDSize |
    ------------------------------
    CRDSize bit coded region size
    00000   1 Byte
    00001   2 Byte
    00010   4 Byte
    00011   8 Byte
    00100  16 Byte
    00101  32 Byte
    00110  64 Byte
    00111 128 Byte
    01000 256 Byte
    01001 512 Byte
    01010   1 KByte
    01011   2 KByte
    01100   4 KByte
    01101   8 KByte
    01110  16 KByte
    01111  32 KByte
    10000  64 KByte
    10001 128 KByte
    10010 256 KByte
    10011 512 KByte
    10100   1 MByte
    10101   2 MByte
    10110   4 MByte
    10111   8 MByte
    */
    /* bus master enable and overlay size */
    regWORD2_u32 = 0xFFFF0000uL | (32uL - rba_BswSrv_CountLeadingZero32(OmdEmuHandle_cpst->Size_u32 - 1uL));

    RBA_ETKS_SET_ALL_PFLASH(PFCRD[ctOmdEmuHandle_u32].WORD0, regWORD0_u32);
    RBA_ETKS_SET_ALL_PFLASH(PFCRD[ctOmdEmuHandle_u32].WORD1, regWORD1_u32);
    RBA_ETKS_SET_ALL_PFLASH(PFCRD[ctOmdEmuHandle_u32].WORD2, regWORD2_u32);
    return;
}
#else
#error "Machine family not supported"
#endif
/* (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2) */
#endif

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
