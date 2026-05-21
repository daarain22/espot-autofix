/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_DMA_H
#define RBA_DMA_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Std_Types.h"
// this re-export is not needed for rba_Dma public interfaces, but DMA users will need it -> don't remove
#include "rba_Reg.h"
#include RBA_REG_DMA_H
#include "rba_Dma_PBcfg.h"

/* Vendor and module identification */
#define RBA_DMA_VENDOR_ID   (6)
#define RBA_DMA_MODULE_ID   (254)
#define RBA_DMA_INSTANCE_ID (34)

/* Autosar version information */
#define RBA_DMA_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_DMA_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_DMA_AR_RELEASE_REVISION_VERSION (2)

/* Module version information */
#define RBA_DMA_SW_MAJOR_VERSION (4)
#define RBA_DMA_SW_MINOR_VERSION (22)
#define RBA_DMA_SW_PATCH_VERSION (0)

// Det macros
#define RBA_DMA_PRV_APIID_INIT        (0)
#define RBA_DMA_PRV_APIID_ERR_ISR     (1)
#define RBA_DMA_PRV_ERRID_PENDING_ERR (0)

//  IFX access protection registers (also used in ITF)
//  0: CPU0 DMI.NonSafe
//  1 CPU0 DMI.Safe
//  2: CPU1 DMI.NonSafe
//  3 CPU1 DMI.Safe
//  4: CPU2 DMI.NonSafe
//  5: CPU2 DMI.Safe
//  6: DMA Ressource Partition 0
//  7: DMA Ressource Partition 1
//  8: DMA Ressource Partition 2
//  9: DMA Ressource Partition 3
// 10: Cerberus
// 11: HSSL
// 12: Ethernet
// 13: HSM
// 14: Reserved
// 15: Reserved
// 16: CPU0 PMI
// 17: CPU1 PMI
// 18: CPU2 PMI
// 24: DAM
// 28: Cerberus (ED)
// 29: EMEM (ED)
// 30: CIF (ED)
#define RBA_DMA_PRV_IFX_ACCENx0_INIT  (   (1uL << RBA_REG_DMA_ACCEN00_EN0_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN1_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN2_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN3_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN4_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN5_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN6_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN7_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN8_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN9_POS)                  \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN10_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN11_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN12_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN13_POS)                 \
                                       |  (0uL << RBA_REG_DMA_ACCEN00_EN14_POS)                 \
                                       |  (0uL << RBA_REG_DMA_ACCEN00_EN15_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN16_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN17_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN18_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN24_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN28_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN29_POS)                 \
                                       |  (1uL << RBA_REG_DMA_ACCEN00_EN30_POS)                 \
                                      )

// JDP DMA control and status register, initialise group priorities
#define RBA_DMA_PRV_JDP_CR_INIT  ( (3uL << RBA_REG_DMA_CR_GRP3PRI_POS)     \
                                 | (2uL << RBA_REG_DMA_CR_GRP2PRI_POS)     \
                                 | (1uL << RBA_REG_DMA_CR_GRP1PRI_POS)     \
                                 | (0uL << RBA_REG_DMA_CR_GRP0PRI_POS)     \
                                 )

#define RBA_DMA_GETCHSTS_ID_ERR_POS         0uL
#define RBA_DMA_GETCHSTS_RSLV_ERR_POS       1uL
#define RBA_DMA_GETCHSTS_CHACTV_ERR_POS     4uL
#define RBA_DMA_GETCHSTS_REQLOST_ERR_POS    8uL
#define RBA_DMA_GETCHSTS_SER_ERR_POS       16uL
#define RBA_DMA_GETCHSTS_DER_ERR_POS       17uL
#define RBA_DMA_GETCHSTS_FPIER_ERR_POS     20uL
#define RBA_DMA_GETCHSTS_SRIER_ERR_POS     21uL
#define RBA_DMA_GETCHSTS_PERER_ERR_POS     22uL

#define RBA_DMA_SETUPCH_ID_ERR_POS           0uL
#define RBA_DMA_SETUPCH_RSLV_ERR_POS         1uL
#define RBA_DMA_SETUPCH_SWTSIZE_ERR_POS      2uL
#define RBA_DMA_SETUPCH_SWTCHTRIG_ERR_POS    3uL
#define RBA_DMA_SETUPCH_NUMMOVES_ERR_POS     4uL
#define RBA_DMA_SETUPCH_LINKCH_ERR_POS       5uL
#define RBA_DMA_SETUPCH_NUMTRIG_ERR_POS      6uL
#define RBA_DMA_SETUPCH_CHNOTREADY_ERR_POS  16uL
#define RBA_DMA_SETUPCH_SRCBUFSIZE_ERR_POS  17uL
#define RBA_DMA_SETUPCH_DESTBUFSIZE_ERR_POS 18uL

#define RBA_DMA_SETUPCH_NO_TRG              0u
#define RBA_DMA_SETUPCH_ENBL_HW_TRG_POS     0u
#define RBA_DMA_SETUPCH_ENBL_HW_TRG_MSK     1u
#define RBA_DMA_SETUPCH_IMDT_TRG_POS        1u
#define RBA_DMA_SETUPCH_IMDT_TRG_MSK        2u
#define RBA_DMA_SETUPCH_TRG_LINK_INNER_POS  2u
#define RBA_DMA_SETUPCH_TRG_LINK_INNER_MSK  0x4u
#define RBA_DMA_SETUPCH_TRG_LINK_OUTER_POS  3u
#define RBA_DMA_SETUPCH_TRG_LINK_OUTER_MSK  0x8u
#define RBA_DMA_SETUPCH_LINK_TARGET_POS     4u
#define RBA_DMA_SETUPCH_LINK_TARGET_MSK     0x10u
#define RBA_DMA_SETUPCH_KEEP_HWTRIGGER_POS  5u
#define RBA_DMA_SETUPCH_KEEP_HWTRIGGER_MSK  (1u << RBA_DMA_SETUPCH_KEEP_HWTRIGGER_POS)
#define RBA_DMA_SETUPCH_ENA_RING_BUF_POS    6u
#define RBA_DMA_SETUPCH_ENA_RING_BUF_MSK    (1u << RBA_DMA_SETUPCH_ENA_RING_BUF_POS)

#define RBA_DMA_SETUPCH_TRG_LINK_ANY_MSK   (RBA_DMA_SETUPCH_TRG_LINK_INNER_MSK | RBA_DMA_SETUPCH_TRG_LINK_OUTER_MSK)


/**
 ***************************************************************************************************
 * \brief Function to trigger a DMA transfer
 *
 * This function triggers a DMA transaction at the selected DMA channel. The function parameters are not checked
 * for valid contents so the user has to take care that rba_Dma_TrgCh() is only called with properly initialised
 * module and channel indices.
 *
 * \param[in]   uint8 idxUnit_u8  DMA unit number
 * \param[in]   uint8 idxCh_u8    DMA channel number
 *
 * \return      void
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void AnyFunction(void)
 * {
 *      uint8 idxUnit_u8;
 *      uint8 idxCh_u8;
 *
 *      if ( E_OK = rba_Dma_GetIdx(<myChannelId>, &idxUnit_u8, &idxCh_u8) )
 *      {
 *          // trigger DMA
 *          rba_Dma_TrgCh(idxUnit_u8, idxCh_u8);
 *      }
 * }
 * \endcode
 *
 * \attention [Optional remove tag if not needed] Will be marked with a red marker in the output
 *
 * \note [Optional remove tag if not needed] Will be marked with a yellow marker in the output
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Dma_TrgCh(uint8 idxUnit_u8, uint8 idxCh_u8)
{
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    DMA.CH[idxCh_u8].CHCSR |= 1 << RBA_REG_DMA_CHCSRx_SCH_POS;
    (void) idxUnit_u8;
#endif
#if ( MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1 )
    eDMA_PTR(idxUnit_u8)->SSRT = (uint8)idxCh_u8;
#endif
}

/**
 ***************************************************************************************************
 * \brief Function to set source and destination address
 *
 * This function sets the source and destination address registers of a selected DMA channel to the values passed
 * via the two interface parameters adrSrc_pv and adrDest_pv. In case a NULL_PTR is given the address
 * register is not changed.
 *
 * \param[in]   uint8 idxUnit_u8  DMA unit number
 * \param[in]   uint8 idxCh_u8    DMA channel number
 * \param[in]   void* adrSrc_pv   source address
 * \param[in]   void* adrDest_pv  destination address
 *
 * \return      void
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void AnyFunction(void)
 * {
 *      uint8 idxUnit_u8;
 *      uint8 idxCh_u8;
 *
 *      if ( E_OK = rba_Dma_GetIdx(<myChannelId>, &idxUnit_u8, &idxCh_u8) )
 *      {
 *          // trigger DMA
 *          rba_Dma_SetAdr(idxUnit_u8, idxCh_u8, mySrcAddress, myDestAddress);
 *      }
 * }
 * \endcode
 *
 * \attention [Optional remove tag if not needed] Will be marked with a red marker in the output
 *
 * \note [Optional remove tag if not needed] Will be marked with a yellow marker in the output
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Dma_SetAdr(uint8 idxUnit_u8, uint8 idxCh_u8, const void* const adrSrc_cpcv, const void* const adrDest_cpcv)
{
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    /* MISRA RULE 11.3 VIOLATION: initialising hardware registers with an address */
    // set source address (skip if it is a NULL_PTR)
    if (adrSrc_cpcv != NULL_PTR)
    {
        DMA.CH[idxCh_u8].SADR = (uint32)adrSrc_cpcv;
    }
    // set destination address (skip if it is a NULL_PTR)
    if (adrDest_cpcv != NULL_PTR)
    {
        DMA.CH[idxCh_u8].DADR = (uint32)adrDest_cpcv;
    }
    (void)idxUnit_u8;
#endif
#if ( MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1 )
    /* MISRA RULE 11.3 VIOLATION: initialising hardware registers with an address */
    // set source address (skip if it is a NULL_PTR)
    if (adrSrc_cpcv != NULL_PTR)
    {
        eDMA_PTR(idxUnit_u8)->TCD[idxCh_u8].SADDR = (uint32)adrSrc_cpcv;
    }
    if (adrDest_cpcv != NULL_PTR)
    {
        eDMA_PTR(idxUnit_u8)->TCD[idxCh_u8].DADDR = (uint32)adrDest_cpcv;
    }
#endif
}


typedef struct
{
    void*   adrSrc_pv;                 // source address
    void*   adrDest_pv;                // destination address
    uint32  numTrig_u32;               // number of triggers
    uint32  numMoves_u32;              // number of data moves per trigger
    uint8   swtSize_u8;                // data transfer size?
    boolean swtIncSrc_b;               // increment source address?
    boolean swtIncDest_b;              // increment destination address?
    boolean swtEnaReq_b;               // enable service request trigger after last trigger
    uint8   swtChTrig_u8;              // transfer options
    uint16  numSrcBuf_u16;             // source buffer size for wrap-around buffer
    uint16  numDestBuf_u16;            // target buffer size for wrap-around buffer
} rba_Dma_SetUpCh_tst;


#define RBA_DMA_START_SEC_CODE_NORMAL
#include "rba_Dma_MemMap.h"
extern Std_ReturnType rba_Dma_GetIdx     (rba_Dma_Id_ten const idChan_cen,
                                          uint8*         const ptrUnitVal_cpu8,
                                          uint8*         const ptrChVal_cpu8);
extern Std_ReturnType rba_Dma_GetUnitNr  (rba_Dma_Id_ten const idChan_cen,
                                          uint8*         const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Dma_GetChNr    (rba_Dma_Id_ten const idChan_cen,
                                          uint8*         const ptrIdxVal_cpu8);
extern Std_ReturnType rba_Dma_EnblCh     (rba_Dma_Id_ten const idChan_cen);
extern Std_ReturnType rba_Dma_DsblCh     (rba_Dma_Id_ten const idChan_cen);
extern Std_ReturnType rba_Dma_RstCh      (rba_Dma_Id_ten const idChan_cen);
extern uint8_least    rba_Dma_GetUnitNum (rba_Dma_Id_ten const idChan_cen);
extern uint8_least    rba_Dma_GetChanNum (rba_Dma_Id_ten const idChan_cen);
extern Std_ReturnType rba_Dma_GetChSts   (rba_Dma_Id_ten const idChan_cen,
                                          uint32 *       const stErr_pu32);
extern Std_ReturnType rba_Dma_SetUpCh    (rba_Dma_Id_ten              const idChan_cen,
                                          rba_Dma_SetUpCh_tst const * const adrConfig_cpcst,
                                          uint32                    * const stErr_cpu32);
extern Std_ReturnType rba_Dma_SwtMux     (rba_Dma_Id_ten const idChan_cen,
                                          boolean        const swtOnOff_cb);
extern void           rba_Dma_Shutdown   (void);
#define RBA_DMA_STOP_SEC_CODE_NORMAL
#include "rba_Dma_MemMap.h"

#define RBA_DMA_START_SEC_CODE_FAST
#include "rba_Dma_MemMap.h"
extern Std_ReturnType rba_Dma_AckIrq  (rba_Dma_Id_ten const idChan_cen);
extern void           rba_Dma_Error_Isr (void);
#define RBA_DMA_STOP_SEC_CODE_FAST
#include "rba_Dma_MemMap.h"

#define RBA_DMA_START_SEC_CODE_SLOW
#include "rba_Dma_MemMap.h"
extern void           rba_Dma_Init       (rba_Dma_ConfigType  const * const argPbVar_cpc);
#define RBA_DMA_STOP_SEC_CODE_SLOW
#include "rba_Dma_MemMap.h"

#define RBA_DMA_START_SEC_VAR_FAST_CLEARED_ENUM
#include "rba_Dma_MemMap.h"
extern rba_Dma_ConfigType rba_Dma_idxPbVar;
#define RBA_DMA_STOP_SEC_VAR_FAST_CLEARED_ENUM
#include "rba_Dma_MemMap.h"

/* RBA_DMA_H */
#endif

/* <BASDKey>
*********************************************************************************************************
* $History__:$
*********************************************************************************************************
</BASDKey>*/
