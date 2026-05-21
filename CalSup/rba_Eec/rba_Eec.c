/*<RBHead>
*************************************************************************
*                                                                       *
*                          ROBERT BOSCH GMBH                            *
*                              STUTTGART                                *
*                                                                       *
*              Alle Rechte vorbehalten - All rights reserved            *
*                                                                       *
*************************************************************************
*
*   __   __   ___  ___
*  /_ / /  / /__  /    /__/
* /__/ /__/ __ / /__  /  /
*
*
*************************************************************************
* Administrative Information (automatically filled in by eASEE)         *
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
*
*************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_Eec
 *  @{
 */
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Eec.h"

#include "Mcu.h"
#include "rba_BswSrv.h"
#include "rba_MemLay.h"
#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#  include RBA_REG_SCU_H
#  include RBA_REG_EMEM_H
#  include RBA_REG_MTU_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  include RBA_REG_SIUL2_H
#  include RBA_REG_PFLASH_H
#  include RBA_REG_DMA_H
   /* add missing defines */
#  ifndef RBA_REG_PFLASH_PFCR3_BDRM_POS
#    define RBA_REG_PFLASH_PFCR3_BDRM_POS                                 RBA_REG_PFLASH_UL(20)
#    define RBA_REG_PFLASH_PFCR3_BDRM_LEN                                 RBA_REG_PFLASH_UL(1)
#  endif
#  ifndef RBA_REG_PFLASH_0_PFCR3_BDRM_POS
#    define RBA_REG_PFLASH_0_PFCR3_BDRM_POS                               RBA_REG_PFLASH_PFCR3_BDRM_POS
#    define RBA_REG_PFLASH_0_PFCR3_BDRM_LEN                               RBA_REG_PFLASH_PFCR3_BDRM_LEN
#  endif
#  ifndef RBA_REG_PFLASH_1_PFCR3_BDRM_POS
#    define RBA_REG_PFLASH_1_PFCR3_BDRM_POS                               RBA_REG_PFLASH_PFCR3_BDRM_POS
#    define RBA_REG_PFLASH_1_PFCR3_BDRM_LEN                               RBA_REG_PFLASH_PFCR3_BDRM_LEN
#  endif
#endif

#include "rba_Eec_Cfg.h"
#include "rba_Eec_Prv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#ifdef RBA_MEMLAY_EDRAM_START
#  define RBA_EEC_START_SEC_VAR_CLEARED_32
#  include "rba_Eec_MemMap.h"
#  ifdef RBA_EEC_LOG
uint32 rba_Eec_tiCheck_u32;
uint32 rba_Eec_tiInit_u32;
#  endif
#  define RBA_EEC_STOP_SEC_VAR_CLEARED_32
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_PROTRAM_8
#  include "rba_Eec_MemMap.h"
volatile uint8 rba_Eec_stProtRamValid_vu8;
#  define RBA_EEC_STOP_SEC_PROTRAM_8
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_VAR_PORST_CLEARED_8
#  include "rba_Eec_MemMap.h"
volatile uint8 rba_Eec_stEdRam_vu8;
#  if RBA_EEC_CFG_SHUTDOWN_CHECK
volatile uint8 rba_Eec_stPorstRamValid_vu8;
#  endif
#  define RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_8
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_VAR_PORST_CLEARED_32
#  include "rba_Eec_MemMap.h"
#  ifdef RBA_EEC_LOG
uint32 rba_Eec_ctBootPorst_u32;
uint32 rba_Eec_ctFailPorst_u32;
#  endif
#  define RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_32
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_EDRAM_CLEAR
#  include "rba_Eec_MemMap.h"
volatile uint32 rba_Eec_EdRamCheck_vu32;
#  if RBA_EEC_CFG_SHUTDOWN_CHECK
volatile uint32 rba_Eec_EdRamShutdownDone_vau32[4]; /* variable is cleared at boot after evaluation */
#  endif
#  define RBA_EEC_STOP_SEC_EDRAM_CLEAR
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_EDRAM_POWERFAIL
#  include "rba_Eec_MemMap.h"
uint32 rba_Eec_adAllocatedCalRamStart_u32;
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/* on IFX target only the memory which is not allocated by trace can be tested and cleared */
uint32 rba_Eec_adClearedCalRamStart_u32;
#  endif
rba_MemLay_uint64_t rba_Eec_CompRefEdram_u64;
#  ifdef RBA_EEC_LOG
uint32 rba_Eec_ctBootEdRam_u32;
#  endif
#  define RBA_EEC_STOP_SEC_EDRAM_POWERFAIL
#  include "rba_Eec_MemMap.h"

/* endif RBA_MEMLAY_EDRAM_START */
#endif

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

#define RBA_EEC_START_SEC_CODE
#include "rba_Eec_MemMap.h"
/**
 ***************************************************************************************************
 * rba_Eec_CheckPowerfail: check for EDRAM power fail
 *
 * This function checks if the EDRAM is valid by checking for ECC errors
 *
 * \param[in]           uint32 adStart_u32 - start address of check
 * \retval error state: 0 if no uncorrectable error was detected
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RBA_MEMLAY_EDRAM_START
uint32 rba_Eec_CheckPowerfail(uint32 adStart_u32)
{
    uint32 Result_u32 = 0;
    #ifdef RBA_EEC_LOG
    uint32 tiCheckStart_u32 = Mcu_Rb_GetSysTicks();
    #endif

    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    {
        uint32 ctArea_u32;
        rba_Reg_MTU_Conf_tst* regMc_pst;

        #if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)
        uint32 stMtuClc_u32 = MTU.CLC;
        Mcu_Rb_ResetEndInit();
        MTU.CLC = 0; /* enable MTU clock */
        Mcu_Rb_SetEndInit();
        #endif

        /* get start area */
        ctArea_u32 = (adStart_u32 - RBA_MEMLAY_EDRAM_START) / 0x10000u; /* each area is 64 kbytes */

        /* get pointer to MTU register set for first checked EMEM tile */
        regMc_pst = &(MTU.MC[(32u + RBA_REG_MTU_MEMTEST1_EMEML0EN_POS) + ctArea_u32]);

        RBA_BSWSRV_IFX_DSYNC();
        /* check EMEM tiles  */
        do
        {
            Mcu_Rb_ResetEndInitSfty();
            /* enable MBIST Controller */
            #if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
            if((ctArea_u32 + RBA_REG_MTU_MEMTEST1_EMEML0EN_POS) >= 32u)
            {
                MTU.MEMTEST[2] = (0x01uL << ((ctArea_u32 + RBA_REG_MTU_MEMTEST1_EMEML0EN_POS) - 32u));
                /* wait until Controller has been enabled. No timeout required */
                /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
                while (MTU.MEMTEST[2] != (0x01uL << ((ctArea_u32 + RBA_REG_MTU_MEMTEST1_EMEML0EN_POS) - 32u))) {}
            }
            else
            #endif
            {
                MTU.MEMTEST[1] = (0x01uL << (ctArea_u32 + RBA_REG_MTU_MEMTEST1_EMEML0EN_POS));
                /* wait until Controller has been enabled. No timeout required */
                /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
                while (MTU.MEMTEST[1] != (0x01uL << (ctArea_u32 + RBA_REG_MTU_MEMTEST1_EMEML0EN_POS))) {}
            }

            regMc_pst->ECCD      = 0;       // reset error flags
            regMc_pst->ECCS      = 0x0016u; // ECCS ECC Safety Register: Tracking Enable,
                                            // Address Error Notification Enable,
                                            // Uncorrectable Error Notification Enable,
                                            // Correctable Error Notification Disable
            regMc_pst->RANGE     = 0x8000u | 0x0F80u; // enable; range is 10000h

            #if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
            regMc_pst->CONFIG[0] = 0x10FFu; //CONFIG0.NUMACCS := 1;//CONFIG0.ACCSTYPE := 0xFF (read once);
            regMc_pst->CONFIG[1] = 0x0800u; /* linear lowest -> highest address. Pattern = 0x00 */
            regMc_pst->MCONTROL  = 0x4201u; /* dump errors + start. Bit 14 must be set because of errata MTU_TC.H002 */
            #elif (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)  || \
                  (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL)  || \
                  (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
            regMc_pst->CONFIG[0] = 0x1001u; /* CONFIG0.NUMACCS := 1; CONFIG0.ACCSTYPE := 0x01 (read once) */
            regMc_pst->CONFIG[1] = 0x0000u; /* linear address generation. Pattern = 0x00 */
            regMc_pst->MCONTROL  = 0x4009u; /* start, lowest -> highest address. Bit 14 must be set because of errata MTU_TC.H002 */
            regMc_pst->MCONTROL  = 0x4008u; /* reset start bit. Bit 14 must be set because of errata MTU_TC.H002 */
            #else
            #  error "IFX Machine Type not supported"
            #endif
            Mcu_Rb_SetEndInitSfty();

            /* wait until check has finished. No timeout required */
            /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
            while((regMc_pst->MSTATUS  & 0x0001u) == 0u) {}

            /* Read ECCD Memory ECC Detection Register */
            Result_u32 = (regMc_pst->ECCD & (1uL << RBA_REG_MTU_MCx_ECCD_SERR_POS)); // collect errors.

            Mcu_Rb_ResetEndInitSfty();
            /* Leave memory test mode */
            regMc_pst->ECCD = 0;       // reset error flags
            regMc_pst->ECCS = 0x000E;  // ECCS ECC Safety Register: Error Correction Enable,
                                       // Address Error Notification Enable,
                                       // Uncorrectable Error Notification Enable,
                                       // Correctable Error Notification Disable
            /* disable MBIST Controller */
            #if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
            if((ctArea_u32 + RBA_REG_MTU_MEMTEST1_EMEML0EN_POS) >= 32u)
            {
                MTU.MEMTEST[2] = 0;
                /* wait until Controller has been disabled. No timeout required */
                /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
                while (MTU.MEMTEST[2] != 0u) {}
            }
            else
            #endif
            {
                MTU.MEMTEST[1] = 0;
                /* wait until Controller has been disabled. No timeout required */
                /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
                while (MTU.MEMTEST[1] != 0u) {}
            }
            Mcu_Rb_SetEndInitSfty();
            regMc_pst++;
            ctArea_u32++;
        } while ((Result_u32 == 0u) &&
        #if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)
                 (ctArea_u32 < 8u));  /* 512 kByte EDRAM - Check 8 areas 64 kbytes each */
        #elif (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL)
                 (ctArea_u32 < 16u)); /* 1 MByte EDRAM - Check 16 areas 64 kbytes each */
        #elif (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
                 (ctArea_u32 < 32u)); /* 2 MByte EDRAM - Check 32 areas 64 kbytes each distributed to MTU.MEMTEST[1] and MTU.MEMTEST[2]*/
        #else
        #  error "IFX Machine Type not supported"
        #endif

        #if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)
        /* restore previous MTU clock state */
        Mcu_Rb_ResetEndInit();
        MTU.CLC = stMtuClc_u32 & 0x01u;
        Mcu_Rb_SetEndInit();
        #endif

    }
    #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    {
        uint32 ctNop_u32;
        volatile uint32 rba_Eec_DmaDummyBuffer_vau32[1]; /* usage of stack variable is possible in this case, as function waits for end of DMA Transfer */

        // set pointer to TCD of RX channel. It is possible to use DMA channel without initialisation in early initialisation.
        rba_Reg_DMA_Tcd_Reg_tst * xTcd_pst = &eDMA_0.TCD[0];

        // setup constant parameter of RX DMA channel
        xTcd_pst->SADDR = adStart_u32;
        xTcd_pst->ATTR  = (uint16)
            ((0uL << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)      // source: no circular buffer
           | (2uL << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS)     // source: 2 = 32Bit, 3 = 64Bit, 5 = 32-Byte burst
           | (0uL << RBA_REG_DMA_TCDx_ATTR_DMOD_POS)      // destination: no circular buffer
           | (2uL << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS));   // destination: 2 = 32Bit, 3 = 64Bit, 5 = 32-Byte burst
        xTcd_pst->SOFF          = 8;    // change source address in minor loop: ECC is checked on 64 bit data even if only 32 bit are read -> 8 byte increment.
        xTcd_pst->SLAST         = 0;    // do not change source address after completion of the major loop
        xTcd_pst->DADDR         = (uint32)&rba_Eec_DmaDummyBuffer_vau32[0];   // Destination
        xTcd_pst->CITER_ELINKX  = 1;    // 1*Minor in major loop, no channel linking
        xTcd_pst->DOFF          = 0;    // no destination offset
        xTcd_pst->DLASTSGA      = 0;    // do not change destination address after completion of the major loop
        xTcd_pst->BITER_ELINKX  = 1;    // 1*Minor in major loop, no channel linking

        /* ECC is checked on 64 bit data even if only 32 bit are read -> divide NBYTES by 2. */
        xTcd_pst->NBYTES_MLX    = ((RBA_MEMLAY_EDRAM_END + 1u) - adStart_u32) / 2u;

        xTcd_pst->CSR = (uint16)((1uL << RBA_REG_DMA_TCDx_CSR_DREQ_POS)    // disable requests after major loop
                               | (1uL << RBA_REG_DMA_TCDx_CSR_START_POS)); // channel start

        /* wait until DMA copy has finished. No timeout required */
        /* check for "ACTIVE" is required to catch end due to ECC errors. DMA suspend is not possible in this case */
        do
        {
            /* reduce bus load while waiting */
            for (ctNop_u32 = 0;ctNop_u32 < 256u ; ctNop_u32++)
            {
                RBA_BSWSRV_NOP();
            }
            /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
        } while ( (xTcd_pst->CSR & (1uL << RBA_REG_DMA_TCDx_CSR_ACTIVE_POS)) != 0u);

        /* If an uncorrectable ECC error occurs, the access is terminated with a bus error.
        The occurrence of an uncorrectable ECC error during an eDMA engine read causes the eDMA
        engine to stop the active channel immediately. The ECC error and channel number are recorded in the
        eDMA's Error Status register. */
        Result_u32 = eDMA_0.ERRL & (1uL << 0u); /* mask error of used DMA channel 0 */
        eDMA_0.CERR = 0; /* clear error of used DMA channel 0 */

        /* restore reset values of DMA channel */
        /* MISRA RULE 11.4 VIOLATION: cast is required by function */
        rba_BswSrv_MemSet32((uint32*)xTcd_pst, 0u, sizeof(*xTcd_pst));
    }
    #else
    #  error "Machine family not supported"
    #endif

    #ifdef RBA_EEC_LOG
    rba_Eec_tiCheck_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - tiCheckStart_u32);
    #endif

    return(Result_u32);     //return error state: 0 if no uncorrectable error was detected
}
/* endif RBA_MEMLAY_EDRAM_START */
#endif

/**
 ***************************************************************************************************
 * rba_Eec_UnlockEdram: Unlocking of Edram
 *
 * This function unlocks the standby mode of the ED Ram.
 *
 * \param none
 * \retval none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Eec_UnlockEdram(void);
LOCAL_INLINE uint32 rba_Eec_UnlockEdram(void)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    uint32 stError_u32 = 0;

    /* wait until clock has been enabled */
    Mcu_Rb_ResetEndInit();
    EMEM.CLC = 0;
    do
    {
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
    } while(EMEM.CLC != 0u);
    Mcu_Rb_SetEndInit();

    /* write unlock pattern */
    EMEM.SBRCTR = 0x02uL;
    EMEM.SBRCTR = 0x06uL;
    EMEM.SBRCTR = 0x0EuL;

    /* read back and check lock state */
    if ((EMEM.SBRCTR & (1uL << RBA_REG_EMEM_SBRCTR_STBLOCK_POS)) == 0u)
    {
        RBA_BSWSRV_DEBUG_HALT(); /* unlock not successful */
        stError_u32 = 1;
    }
    RBA_BSWSRV_SET_SEQUENCE_POINT(); /* prohibit reordering of memory accesses because of inline */
    return stError_u32;
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    /* JDP: unlock EDRAM */
#  if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    rba_Reg_SetBit(PFLASH_0, PFCR3, PFCR3_BDRM);
    rba_Reg_SetBit(PFLASH_1, PFCR3, PFCR3_BDRM);
#  else
    rba_Reg_SetBit(PFLASH, PFCR3, PFCR3_BDRM);
#  endif
    RBA_EEC_DATA_SYNC();

    return 0;
}
#else
#  error "Machine family not supported"
#endif

/**
 ***************************************************************************************************
 * rba_Eec_FirstInit: Initialisation of Emulation Device
 *
 * This function unlocks the standby mode of the ED Ram and initializes EDRAM.
 *
 * \param none
 * \retval none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Eec_FirstInit(void)
{
    /* Init is only done, if EDRAM is configured and present */
    #ifdef RBA_MEMLAY_EDRAM_START
    /* rba_Eec_stEdRam_vu8: next state after a trap   */
    /* stEdRam_u32: next state at end of function    */
    uint32 stEdRam_u32 = rba_Eec_stEdRam_vu8;
    #  ifdef RBA_EEC_LOG
    uint32 tiFirstInitStart_u32 = Mcu_Rb_GetSysTicks();
    #  endif

    /* EDRAM was ignored before last reset, force full initialisation of RAM this time */
    if (stEdRam_u32 == RBA_EEC_ST_EDRAM_IGNORE_ONCE)
    {
        stEdRam_u32 = RBA_EEC_ST_EDRAM_INIT_ONCE;
        rba_Eec_stEdRam_vu8 = (uint8)stEdRam_u32; /* write back EDRAM fail state for rba_Eec_EdRamAvailable() */
    }

    if(rba_Eec_EdRamAvailable() != 0u)
    {
        uint32 numTraceRam_u32;

        /* EDRAM is disabled till next PowerOn if there is a trap in the following code */
        rba_Eec_stEdRam_vu8 = RBA_EEC_ST_EDRAM_IGNORE_PERMANENT;
        RBA_BSWSRV_SET_SEQUENCE_POINT(); /* prohibit reordering of memory accesses */

        if(rba_Eec_UnlockEdram() != 0u)
        {
            stEdRam_u32 = RBA_EEC_ST_EDRAM_IGNORE_PERMANENT; /* unlock failed. retry after next PowerOn */
        }

        /* Ignore EDRAM till next PowerOn if static part of ED-RAM (FIX_CAL + FIX_VAR) is not available (e.g. used by trace) at boot time. */
        numTraceRam_u32 = rba_Eec_GetNumTraceRam();
        if(numTraceRam_u32 > ((RBA_MEMLAY_EDRAM_DYN_END + 1u) - RBA_MEMLAY_EDRAM_START))
        {
            stEdRam_u32 = RBA_EEC_ST_EDRAM_IGNORE_PERMANENT;
        }

        /* only use EDRAM if it is not ignored */
        if(stEdRam_u32 < RBA_EEC_ST_EDRAM_IGNORE_ONCE)
        {
            uint32 AvailableEdRamStart_u32;
            #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            /* Make EDRAM tiles available for RAM check. */
            uint32 TileState_u32 = EMEM.TILESTATE; /* remember previous state */
            EMEM.TILECONFIG = 0x0; /* EDRAM tiles reserved for trace are kept unchanged by hardware */
            #  if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
            EMEM.TILECONFIGXM = EMEM.TILESTATEXM & (~0x03uL); /* clear XCM0 bits: extended area is always used by static part of ED-RAM. */
            #  endif
            #endif

            AvailableEdRamStart_u32 = RBA_MEMLAY_EDRAM_START + numTraceRam_u32;

            /* check EDRAM if protected RAM was cleared */
            if (rba_Eec_stProtRamValid_vu8 == 0u)
            {
                /* Check for EDRAM Power fail is only required, if Protected RAM is lost */
                /* This is intended, as the trap could also be caused by a ECC Error in EDRAM which must be excluded by the check */
                if(rba_Eec_CheckPowerfail(AvailableEdRamStart_u32) != 0u)
                {
                    /* Power fail detected: initialize part of EDRAM */
                    /* MR12 RULE 11.4,11.6 VIOLATION: cast is required by function */
                    rba_BswSrv_MemSet64((rba_BswSrv_uint64*)RBA_EEC_EDRAM_FAST_CHECK_START, 0u, ((RBA_MEMLAY_EDRAM_END + 1u) - RBA_EEC_EDRAM_FAST_CHECK_START));

                    /* repeat a small and fast check to detect if EDRAM is really powered. */
                    if(rba_Eec_CheckPowerfail(RBA_EEC_EDRAM_FAST_CHECK_START) != 0u)
                    {
                        /* EDRAM is still not readable: ignore it permanently */
                        stEdRam_u32 = RBA_EEC_ST_EDRAM_IGNORE_PERMANENT;
                    }
                    else
                    {
                        /* initialize remaining part of EDRAM */
                        /* MR12 RULE 11.4,11.6 VIOLATION: cast is required by function */
                        rba_BswSrv_MemSet64((rba_BswSrv_uint64*)AvailableEdRamStart_u32, 0u, (RBA_EEC_EDRAM_FAST_CHECK_START - AvailableEdRamStart_u32));

                        stEdRam_u32 = RBA_EEC_ST_EDRAM_CLEARED;
                    }
                }
                else
                {
                    /* EDRAM is valid after loss of protected RAM */
                    #if RBA_EEC_CFG_SHUTDOWN_CHECK
                    /* Check for trap or proper shutdown */
                    if((rba_Eec_stPorstRamValid_vu8 == 0u) &&
                       ((rba_Eec_EdRamShutdownDone_vau32[0] != 1u) ||
                        (rba_Eec_EdRamShutdownDone_vau32[1] != 0u) ||
                        (rba_Eec_EdRamShutdownDone_vau32[2] != RBA_EEC_RAM_DETECT_PATTERN) ||
                        (rba_Eec_EdRamShutdownDone_vau32[3] != 0u)
                       )
                      )
                    {
                         stEdRam_u32 = RBA_EEC_ST_EDRAM_INIT_ONCE;
                    }
                    else
                    #endif
                    {
                        /* EDRAM is still valid but protected RAM has to be cleared */
                        /* Double initialisation in case of later init request is considered not to be critical because protected EDRAM area is quite small */
                        /* MR12 RULE 11.4,11.5,11.6 VIOLATION: cast and void pointer is required by function */
                        rba_BswSrv_MemSet64((rba_BswSrv_uint64*)(void*)__EDRAM_PROTECTED_START, 0u, (uint32)__EDRAM_PROTECTED_SIZE);
                    }
                }
            }

            if(stEdRam_u32 == RBA_EEC_ST_EDRAM_AVAILABLE)
            {
                /* Also clear EDRAM if:                          */
                /*  - More memory allocated than available       */
                /*  - Less memory allocated than statically used */
                /*  - Check for compatibility failed             */
                if((rba_Eec_adAllocatedCalRamStart_u32 < AvailableEdRamStart_u32) ||
                   (rba_Eec_adAllocatedCalRamStart_u32 > (RBA_MEMLAY_EDRAM_DYN_END + 1u)) ||
                   (rba_Eec_CompRefEdram_u64 != rba_MemLay_CompRefDs0_u64))
                {
                     stEdRam_u32 = RBA_EEC_ST_EDRAM_INIT_ONCE;
                }
            }

            if(stEdRam_u32 == RBA_EEC_ST_EDRAM_INIT_ONCE)
            {
                /* initialize available EDRAM */
                /* MR12 RULE 11.4,11.6 VIOLATION: cast is required by function */
                rba_BswSrv_MemSet64((rba_BswSrv_uint64*)AvailableEdRamStart_u32, 0u, ((RBA_MEMLAY_EDRAM_END + 1u) - AvailableEdRamStart_u32));

                stEdRam_u32 = RBA_EEC_ST_EDRAM_CLEARED;
            }

            if(stEdRam_u32 == RBA_EEC_ST_EDRAM_CLEARED)
            {
                /* Initialize some variables after EDRAM has been cleared */
                /* set compatibility reference in EDRAM */
                rba_Eec_CompRefEdram_u64 = rba_MemLay_CompRefDs0_u64;

                /* minimum EDRAM allocation */
                rba_Eec_adAllocatedCalRamStart_u32 = RBA_MEMLAY_EDRAM_DYN_END + 1u;
                #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                /* on IFX target only the memory which is not allocated by trace can be tested and cleared */
                rba_Eec_adClearedCalRamStart_u32 = AvailableEdRamStart_u32;
                #endif

                #ifdef RBA_EEC_LOG
                rba_Eec_ctFailPorst_u32++;
                #endif

                stEdRam_u32 = RBA_EEC_ST_EDRAM_AVAILABLE;
            }
            else if(stEdRam_u32 == RBA_EEC_ST_EDRAM_AVAILABLE)
            {
                /* EDRAM content is still valid: initialize RAM depending on memory type */
                /* initialize Clear area in any case */
                /* MR12 RULE 11.4,11.5,11.6 VIOLATION: cast and void pointer is required by function */
                rba_BswSrv_MemSet64((rba_BswSrv_uint64*)(void*)__EDRAM_CLEAR_START, 0, (uint32)__EDRAM_CLEAR_SIZE);

                /* initialize OLDA area if configured */
                #ifdef RBA_MEMLAY_MPRAM_AREA_OLDA
                /* MR12 RULE 11.4,11.5,11.6 VIOLATION: cast and void pointer is required by function */
                rba_BswSrv_MemSet64((rba_BswSrv_uint64*)(void*)__EDRAM_OLDA_START, 0, (uint32)__EDRAM_OLDA_SIZE);
                #endif

                /* Todo move to EEC: __EDRAM_STANDBY and __EDRAM_FIXCAL are initialized by rba_Dme in case of a trap */
            }
            else
            {
                /* EDRAM not available */
            }

            /* final check if static memory is available */
            if(stEdRam_u32 == RBA_EEC_ST_EDRAM_AVAILABLE)
            {
                /* check EDRAM function */
                rba_Eec_EdRamCheck_vu32 = RBA_EEC_RAM_DETECT_PATTERN;
                RBA_EEC_DATA_SYNC();
                /* content is not stored, if EDRAM is not supplied */
                if(rba_Eec_EdRamCheck_vu32 != RBA_EEC_RAM_DETECT_PATTERN)
                {
                    /* EDRAM is present, but not supplied. This is a hardware problem. */
                    stEdRam_u32 = RBA_EEC_ST_EDRAM_IGNORE_ONCE;  /* memory is temporarily not usable */
                }
                else
                {
                    /* configure EDRAM for calibration after reset */
                    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                    /* only IFX target supports allocation in hardware. */
                    /* allocate only currently used EDRAM tiles. rba_Eec_AllocateCalRam is not used because it does not free tiles. */
                    /* write accesses to EDRAM are definitely completed at this point due to previous DATA_SYNC and read back of rba_Eec_EdRamCheck_vu32 */

                    /* Calculate number of tiles not to allocate. This calculation is independent of the EDRAM size */
                    uint32 numTileNotToAllocate_u32 = (rba_Eec_adAllocatedCalRamStart_u32 - RBA_MEMLAY_EDRAM_START) / RBA_EEC_EDRAM_TILE_SIZE;
                    /* Allocate EDRAM tiles for calibration. Restore configuration for not allocated tiles. */
                    /* Two bits describe one tile. Lowest 2 bit control the tile with the lowest address */
                    #if ((((RBA_MEMLAY_EDRAM_DYN_END + 1u) - RBA_MEMLAY_EDRAM_START) / RBA_EEC_EDRAM_TILE_SIZE) > 16u)
                    if(numTileNotToAllocate_u32 >= 16u)
                    {
                        EMEM.TILECONFIG = TileState_u32; /* shift by 32 is not supported by C language */
                    }
                    else
                    #endif
                    {
                        EMEM.TILECONFIG = TileState_u32 & ~(0xFFFFFFFFuL << (2u * numTileNotToAllocate_u32));
                    }
                    RBA_BSWSRV_SET_SEQUENCE_POINT(); /* prevent any memory access before tile configuration is written (even if inlined!) */
                    rba_Eec_adAllocatedCalRamStart_u32 = rba_Eec_GetCalRamStart();
                    #endif

                    #ifdef RBA_EEC_LOG
                    rba_Eec_ctBootEdRam_u32++;
                    #endif

                }
            }

            if(stEdRam_u32 == RBA_EEC_ST_EDRAM_AVAILABLE)
            {
                rba_Eec_stProtRamValid_vu8 = 1; /* mark protected EDRAM as valid */
            }
            else
            {
                /* IFX only: EDRAM tiles are not released from calibration use, because there is no save method to prevent traps
                             caused by delayed accesses to EDRAM. EDRAM is not usable anyway. */
                rba_Eec_stProtRamValid_vu8 = 0; /* mark protected EDRAM as invalid */
            }
        }
        else
        {
            /* no action. EDRAM is ignored because hardware is not available. */
            rba_Eec_stProtRamValid_vu8 = 0; /* mark protected EDRAM as invalid */
        }

        #ifdef RBA_EEC_LOG
        rba_Eec_tiInit_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks() - tiFirstInitStart_u32);
        rba_Eec_ctBootPorst_u32++;
        #endif

        rba_Eec_stEdRam_vu8 = (uint8)stEdRam_u32; /* write back EDRAM Fail state */
        #if RBA_EEC_CFG_SHUTDOWN_CHECK
        rba_Eec_stPorstRamValid_vu8 = 1;          /* mark Power On Reset RAM as valid */
        #endif
    }
    /* endif RBA_MEMLAY_EDRAM_START */
    #endif

    return;
}

/**
 ***************************************************************************************************
 * rba_Eec_Shutdown: Function to lock ED Ram
 *
 * This function locks the standby mode of the ED Ram.
 *
 * \param none
 * \retval none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Eec_Shutdown(void)
{
    /* Shutdown is only done, if EDRAM is configured */
    #ifdef RBA_MEMLAY_EDRAM_START
    if(rba_Eec_EdRamAvailable() != 0u)
    {
        #if RBA_EEC_CFG_SHUTDOWN_CHECK
        /* remember that shutdown of EDRAM access was successful */
        rba_Eec_EdRamShutdownDone_vau32[0] = 1;
        /* Use sync write for last write to ensure that EDRAM has been written before it is locked */
        rba_BswSrv_SyncWrite32(&rba_Eec_EdRamShutdownDone_vau32[2], RBA_EEC_RAM_DETECT_PATTERN);
        #endif

        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        /* write lock pattern */
        EMEM.SBRCTR = 0x90uL;
        /* read back lock state */
        (void)EMEM.SBRCTR;
        #elif (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
        /* JDP: lock EDRAM */
        rba_Reg_ClrBit(PFLASH_0, PFCR3, PFCR3_BDRM);
        rba_Reg_ClrBit(PFLASH_1, PFCR3, PFCR3_BDRM);
        #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        /* JDP: lock EDRAM */
        rba_Reg_ClrBit(PFLASH, PFCR3, PFCR3_BDRM);
        #else
        #  error "Machine family not supported"
        #endif
    }
    #endif

    return;
}

/**
 ***************************************************************************************************
 * rba_Eec_GetNumTraceRam - get number of bytes which are used by trace
 *
 * Get number of bytes which are used by trace and therefore not usable by calibration.
 * Function is only defined if EDRAM is present in memory layout.
 * Function must not be called if rba_Eec_EdRamAvailable() returns 0.
 *
 * \param   void
 * \return  number of bytes which are used by trace
 * \retval  uint32
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RBA_MEMLAY_EDRAM_START
uint32 rba_Eec_GetNumTraceRam(void)
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    uint32 numTraceRam_u32 = 0;
    uint32 regTileState_u32;

    /* in any TILESTATE register two bits contain the information for one EDRAM tile: */
    /*  00 calibration mode */
    /*  01 BBB mode         */
    /*  10 trace mode       */
    /*  11 unused           */

    #if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    /* read extended tile state */
    regTileState_u32 = EMEM.TILESTATEXM;

    /* memory is not usable for calibration if bits are 01 (reserved) or 10 (Trace Mode) */
    regTileState_u32 = (regTileState_u32 ^ (regTileState_u32 >> 1u)) & 0x01u;
    if (regTileState_u32 != 0u)
    {
        numTraceRam_u32 = (RBA_MEMLAY_EDRAM_END + 1u) - RBA_MEMLAY_EDRAM_START;
    }
    else
    #endif
    {
        /* read EDRAM tile state: last bit controls tile with lowest address */
        /* Device 2 only has 512kByte EDRAM: upper 16 unused bits are 0 by specification */
        regTileState_u32 = EMEM.TILESTATE;
        /* two bits contain the information for one tile */
        /* memory is not usable for calibration if bits are 01 (reserved) or 10 (Trace Mode) */
        regTileState_u32 = (regTileState_u32 ^ (regTileState_u32 >> 1u)) & 0x55555555u;

        /* Increase numTraceRam_u32 until there is no more trace tile */
        while (regTileState_u32 != 0u)
        {
            numTraceRam_u32 += RBA_EEC_EDRAM_TILE_SIZE;
            regTileState_u32 >>= 2u; /* two bits describe one tile */
        }
    }

    return numTraceRam_u32;
}
#  elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    /* JDP hardware provides no usable information about usage of EDRAM: return value from previous allocation */
    /* Registers visible only on JTAG: NAR_TBALO, NAR_TCR */

    return 0;
}
#  else
#    error "Machine family not supported"
#  endif
/* endif RBA_MEMLAY_EDRAM_START */
#endif

/**
 ***************************************************************************************************
 * rba_Eec_GetCalRamStart - get the address where the EDRAM usable for calibration starts
 *
 * Get the address where the EDRAM usable for calibration starts.
 * Function is only defined if EDRAM is present in memory layout.
 * Function must not be called if rba_Eec_EdRamAvailable() returns 0.
 *
 * \param   void
 * \return  start address of available EDRAM
 * \retval  uint32
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RBA_MEMLAY_EDRAM_START
uint32 rba_Eec_GetCalRamStart(void)
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    uint32 adCalRamStart_u32 = RBA_MEMLAY_EDRAM_START;
    uint32 regTileState_u32;

    /* in any TILESTATE register two bits contain the information for one tile: */
    /*  00 calibration mode */
    /*  01 BBB mode         */
    /*  10 trace mode       */
    /*  11 unused           */

    #if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    /* read extended tile state */
    regTileState_u32 = EMEM.TILESTATEXM;

    /* memory is usable for calibration if tile state bits are 0 */
    if ((regTileState_u32 & 0x03u) != 0u)
    {
        /* extended tile is not in calibration mode: return address after EDRAM end */
        adCalRamStart_u32 = RBA_MEMLAY_EDRAM_END + 1u;
    }
    else
    #endif
    {
        /* read EDRAM tile state: last bit controls tile with lowest address. */
        /* Device 2 only has 512kByte EDRAM: upper unused bits are 0 by specification */
        regTileState_u32 = EMEM.TILESTATE;

        /* Increase adCalRamStart_u32 until there are only calibration tiles left */
        while (regTileState_u32 != 0u)
        {
            adCalRamStart_u32 += RBA_EEC_EDRAM_TILE_SIZE;
            regTileState_u32 >>= 2u; /* two bits describe one tile */
        }
    }

    /* it is not required to check rba_Eec_adClearedCalRamStart_u32 again because tile allocation is already limited */
    rba_Eec_adAllocatedCalRamStart_u32 = adCalRamStart_u32;

    return adCalRamStart_u32;
}
#  elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    /* JDP hardware provides no usable information about usage of EDRAM: return value from previous allocation */
    return rba_Eec_adAllocatedCalRamStart_u32;
}
#  else
#    error "Machine family not supported"
#  endif
/* endif RBA_MEMLAY_EDRAM_START */
#endif

/**
 ***************************************************************************************************
 * rba_Eec_AllocateCalRam - allocate EDRAM for calibration
 *
 * Function reserves EDRAM for calibration starting at given address till end of EDRAM.
 * It may reserve less or more memory depending on an active debugger trace or hardware memory granularity.
 * Start of really reserved memory is returned.
 * Function is only defined if EDRAM is present in memory layout.
 * Function must not be called if rba_Eec_EdRamAvailable() returns 0.
 *
 * \param   uint32 adStart_u32          start address of EDRAM to be reserved
 * \return  start address of EDRAM reserved for calibration.
 * \retval  uint32
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#ifdef RBA_MEMLAY_EDRAM_START
uint32 rba_Eec_AllocateCalRam(uint32 adStart_u32)
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    /* Two bits contain the information for one memory tile: */
    /*  00 calibration mode */
    /*  01 BBB mode         */
    /*  10 trace mode       */
    /*  11 unused           */

    if(adStart_u32 <= RBA_MEMLAY_EDRAM_END)
    {
        uint32 numTileNotToAllocate_u32;
        if(adStart_u32 < rba_Eec_adClearedCalRamStart_u32)
        {
            adStart_u32 = rba_Eec_adClearedCalRamStart_u32;
        }

        #if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
        /* Extended tile is required for minimum allocation: clear XCM0 bits */
        EMEM.TILECONFIGXM = EMEM.TILESTATEXM & (~0x03uL);
        #endif

        /* Calculate number of EDRAM tiles not to allocate. This calculation is independent of the EDRAM size */
        numTileNotToAllocate_u32 = (adStart_u32 - RBA_MEMLAY_EDRAM_START) / RBA_EEC_EDRAM_TILE_SIZE;

        /* Allocate EDRAM tiles for calibration. Keep configuration for not allocated tiles. */
        /* Two bits describe one tile. Lowest 2 bit control the tile with the lowest address */
        EMEM.TILECONFIG = EMEM.TILESTATE & ~(0xFFFFFFFFuL << (2u * numTileNotToAllocate_u32));
        RBA_BSWSRV_SET_SEQUENCE_POINT(); /* prevent any memory access before tile configuration is written (even if inlined!) */
    }

    /* return start address of memory available for calibration */
    return rba_Eec_GetCalRamStart();
}
#  elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    if(adStart_u32 < RBA_MEMLAY_EDRAM_START)
    {
        adStart_u32 = RBA_MEMLAY_EDRAM_START;
    }

    if(adStart_u32 < rba_Eec_adAllocatedCalRamStart_u32)
    {
        /* JDP hardware provides no usable information about usage of EDRAM, so EDRAM is allocated without further action */
        rba_Eec_adAllocatedCalRamStart_u32 = adStart_u32;
    }
    return rba_Eec_adAllocatedCalRamStart_u32;
}
#  else
#    error "Machine family not supported"
#  endif
/* endif RBA_MEMLAY_EDRAM_START */
#endif

/**
 ***************************************************************************************************
 * rba_Eec_EdRamAvailable - get state of EDRAM availability
 *
 * get state of EDRAM availability. EDRAM is only available, if EDRAM is configured and present
 *
 * \param   void
 * \return  state of EDRAM availability: 0 = not present, else = present
 * \retval  uint32
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Eec_EdRamAvailable(void)
#ifdef RBA_MEMLAY_EDRAM_START
{
    uint32 stAvailable_u32;

    /* MR12 RULE 10.3 VIOLATION: conversion is required to keep the same interface */
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    stAvailable_u32 = rba_Reg_GetBit(SCU, CHIPID, CHIPID_EEA);
    #elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4)
    stAvailable_u32 = 1; /* ED presence flag is currently not available: try to activate and ignore RAM if it cannot be initialized */
    #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    stAvailable_u32 = rba_Reg_GetBit(SIUL2_PD, MIDR1, MIDR1_ED);
    #else
    #  error "Machine family not supported"
    #endif

    if (rba_Eec_stEdRam_vu8 >= RBA_EEC_ST_EDRAM_IGNORE_ONCE)
    {
        stAvailable_u32 = 0;
    }

    return stAvailable_u32;
}
#else
{
    return (0u);
}
#endif

#define RBA_EEC_STOP_SEC_CODE
#include "rba_Eec_MemMap.h"

/*<RBHead>
*************************************************************************
* List Of Changes
*
* $History$
*
*************************************************************************
</RBHead>*/
