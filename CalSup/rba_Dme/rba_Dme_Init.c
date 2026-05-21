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

#include "Mcu.h"
#include "rba_BswSrv.h" /* required by rba_Dme_Prv.h */
#include "rba_MemLay.h" /* required by rba_Dme_Prv.h */
#include "rba_Reg.h"    /* required by rba_Dme_Prv.h */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SCU_H
#include RBA_REG_LMU_H
#include RBA_REG_OVC_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_PFLASH_H /* contains cal remap = overlay registers */
#endif

#ifdef RBA_MEMLAY_EDRAM_START
#  include "rba_Eec.h"
#endif
#ifdef RBA_DME_CFG_ETKS_ENABLE
#  include "rba_Etks.h"
#endif
#ifdef RBA_DME_CFG_AMU_ENABLE
#  include "rba_Amu.h"
#endif

#include "rba_Dme_Prv.h"


/*
 *********************************************************************
 * Defines
 *********************************************************************
 */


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

/* Variables for EDRAM initialization */
#ifdef RBA_MEMLAY_EDRAM_START
#  define RBA_DME_START_SEC_PROTRAM_8
#  include "rba_Dme_MemMap.h"
uint8 rba_Dme_stEdProtRam_u8;
uint8 rba_Dme_stExtCalHwRequest_u8;        /* to remember a very early call of rba_Dme_ReserveExtCalHw() */
#  define RBA_DME_STOP_SEC_PROTRAM_8
#  include "rba_Dme_MemMap.h"
#  define RBA_DME_START_SEC_EDRAM_STANDBY
#  include "rba_Dme_MemMap.h"
uint32 rba_Dme_EdRamStandbyCs_u32;
#  define RBA_DME_STOP_SEC_EDRAM_STANDBY
#  include "rba_Dme_MemMap.h"
#endif

#ifdef RBA_MEMLAY_EDRAM_FIXCAL_START
#  define RBA_DME_START_SEC_EDRAM_FIXCAL
#  include "rba_Dme_MemMap.h"
uint32 rba_Dme_EdRamFixCalCs_u32;
#  define RBA_DME_STOP_SEC_EDRAM_FIXCAL
#  include "rba_Dme_MemMap.h"
#endif

#define RBA_DME_START_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"
volatile uint8 rba_Dme_stInit_vu8;         /* Wait until initialisation on Core 0 has finished */
#define RBA_DME_STOP_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"

#ifdef RBA_AMU_CFG_NUM_MODEL
#  define RBA_DME_START_SEC_VAR_CLEARED_32
#  include "rba_Dme_MemMap.h"
/* pointers to AMU data must be read before DSERAP is activated */
const uint32* rba_Dme_adAmuModelData_apcu32[RBA_AMU_CFG_NUM_MODEL];
uint32 rba_Dme_SizeAmuModelData_au32[RBA_AMU_CFG_NUM_MODEL];
#  define RBA_DME_STOP_SEC_VAR_CLEARED_32
#  include "rba_Dme_MemMap.h"
#endif

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 ***************************************************************************************************
 * rba_Dme_Enable -  enable calibration depending on tuning protection.
 *
 * Enable calibration depending on tuning protection. When there is no signature programmed, it
 * can be assumed that the ECU is not tuning protected.
 * Memories erased to 0xFF and 0x00 are supported.
 *
 * \param   no parameters used (void)
 * \return  enable state (uint32)
 * \retval  see rba_Dme_pst->stEnable_u8
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Dme_Enable(void);
LOCAL_INLINE uint32 rba_Dme_Enable(void)
{
    uint32 stEnable_u32 = 0;

    #ifdef RBA_DME_PTA_WRITE
    /* enable PTA/DSERAP calibration */
    stEnable_u32 |= RBA_DME_ENABLE_PTA;
    #endif

    /* Mask calibration method, if overlay is the only calibration method allowed. This feature   */
    /* is used for disabling calibration methods, which have large influence on runtime.          */
    /* Attention: not all configurations allow Overlay. In this case calibration will fail        */
    /* completely.                                                                                */
    if(rba_Dme_stOverlayMethodOnly_C)
    {
        stEnable_u32 = 0; /* RBA_DME_ENABLE_OVL bit is set afterwards */
    }

    #ifdef RBA_DME_OVL
    /* enable overlay calibration */
    stEnable_u32 |= RBA_DME_ENABLE_OVL;
    #endif

    #ifdef RBA_MEMLAY_EDRAM_START
    /* enable EDRAM if it is available */
    if(rba_Eec_EdRamAvailable() != 0u)
    {
        stEnable_u32 |= RBA_DME_ENABLE_EDRAM;
    }
    #endif

    #ifdef RBA_DME_CFG_ETKS_ENABLE
    /* Disable overlay and EDRAM if an ETK-S is detected as an ETK-S uses the same hardware resources */
    if(rba_Etks_IsActive() != 0u)
    {
        stEnable_u32 &= ~(uint32)(RBA_DME_ENABLE_OVL | RBA_DME_ENABLE_EDRAM);
        stEnable_u32 |= RBA_DME_ENABLE_EXT_CAL_HW;
        /* hint: a difference to the preserved stEnable_u8 causes a calibration data reset later in rba_Dme_Core0_Init() */
    }
    #endif

    #if defined(RBA_MEMLAY_EDRAM_START) || defined(RBA_DME_OVL)
    /* Overlay and EDRAM hardware resources were requested by rba_Dme_ReserveExtCalHw() */
    if(rba_Dme_stExtCalHwRequest_u8 != 0u)
    {
        stEnable_u32 &= ~(uint32)(RBA_DME_ENABLE_OVL | RBA_DME_ENABLE_EDRAM);
        stEnable_u32 |= RBA_DME_ENABLE_EXT_CAL_HW;
        /* hint: a difference to the preserved stEnable_u8 causes a calibration data reset later in rba_Dme_Core0_Init() */
    }
    #endif

    #ifdef RBA_DME_PTA_READ
    #  ifdef RBA_DME_CFG_UNSORTED_VECTTAB
    /* Unsorted DSERAP vector table supported: Disable DME calibration if the DSERAP vector table is outside PTA address range */
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        uint32 ctLoop_u32            = rba_Dme_PtaConfig_cst.numVectTabElement_u32;
        uint32* adrVectTabFlash_pu32 = &(rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[0]);
        uint32 adrDataStart_u32      = (uint32)__PTA_DATA_START;
        uint32 adrDataEnd_u32        = (uint32)__PTA_DATA_END;
        uint32 adrCurrentVector_u32;

        do
        {
            adrCurrentVector_u32 = *adrVectTabFlash_pu32;
            adrVectTabFlash_pu32++;

            if((adrCurrentVector_u32 < adrDataStart_u32) ||
               (adrCurrentVector_u32 > adrDataEnd_u32))
            {
                /* DSERAP vector table is not within valid range! Check linker command file! */
                RBA_BSWSRV_DEBUG_HALT();
                stEnable_u32 = 0;
            }
            ctLoop_u32--;
        } while(ctLoop_u32 > 0u);

        adrCurrentVector_u32 = *adrVectTabFlash_pu32;
        if(adrCurrentVector_u32 != (adrDataEnd_u32 + 1u))
        {
            /* PTA end vector mismatch! Check linker command file! */
            RBA_BSWSRV_DEBUG_HALT();
            stEnable_u32 = 0;
        }
    }
    #  else
    /* Sorted DSERAP vector table required: Disable DME calibration if the DSERAP vector table is not sorted or outside PTA address range */
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        uint32 ctLoop_u32            = rba_Dme_PtaConfig_cst.numVectTabElement_u32 + 1u; /* also check additional end vector */
        uint32* adrVectTabFlash_pu32 = &(rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[0]);
        uint32 adLastVector_u32      = (uint32)__PTA_DATA_START;
        uint32 adrCurrentVector_u32;

        do
        {
            adrCurrentVector_u32 = *adrVectTabFlash_pu32;
            adrVectTabFlash_pu32++;
            /* Change the addresses from cached to non-cached and check if the previous element is greater than the next element */
            if(adLastVector_u32 > adrCurrentVector_u32)
            {
                /* DSERAP vector table is not sorted! Check calibration data generation and sorting in linker command file! */
                RBA_BSWSRV_DEBUG_HALT();
                stEnable_u32 = 0;
            }
            adLastVector_u32 = adrCurrentVector_u32;
            ctLoop_u32--;
        } while(ctLoop_u32 > 0u);

        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        adrCurrentVector_u32 = ((uint32)__PTA_DATA_END) + 1u;
        if(adLastVector_u32 != adrCurrentVector_u32)
        {
            /* PTA end vector mismatch! Check linker command file! */
            RBA_BSWSRV_DEBUG_HALT();
            stEnable_u32 = 0;
        }
    }
    #  endif
    #endif

    #ifdef RBA_DME_CFG_DISABLE_BY_TPROT
    /* Disable DME calibration if tuning protection is active */
    {
        rba_MemLay_InfoTable_tst *MemLayInfoTable_pst;

        /* There is currently no define for GetEcuMode InfTabID interface 0x18 provided by EcuSecu */
        if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, 0x18, &MemLayInfoTable_pst) == 0u)
        {
            void* EcuSecuGetEcuMode_pv =  rba_MemLay_GetAddresPtrFromInfotableEntry(MemLayInfoTable_pst);
            if(EcuSecuGetEcuMode_pv != NULL_PTR)
            {
                uint32(*EcuSecuGetEcuMode_pfn)(void* Param_pv); /* currently no typedef available for EcuSecu interface. */
                /* MISRA RULE 11.1 VIOLATION: cast cannot be avoided here */
                EcuSecuGetEcuMode_pfn = (uint32(*)(void* Param_pv))EcuSecuGetEcuMode_pv;

                if(EcuSecuGetEcuMode_pfn(NULL_PTR) != 0u) /* RBA_ECUMODE_APPLICATION_E = 0 in EcuSecu TestCD */
                {
                    /* ECU is not in Application mode: disable calibration */
                    stEnable_u32 = 0;
                }
            }
            else
            {
                /* tuning protection check configured, but not available: disable calibration */
                stEnable_u32 = 0;
            }
        }
        #ifndef RBA_DME_CFG_TPROT_OPTIONAL
        else
        {
            /* tuning protection check configured, but not available: disable calibration */
            stEnable_u32 = 0;
        }
        #endif
    }
    #endif

    return stEnable_u32;
}

/**
 ***************************************************************************************************
 * rba_Dme_FirstInit - Initialize chipselects for ETK and initialize EDRAM memory areas
 *
 * This function is called from _main(). It initializes EDRAM memory areas and initializes the
 * flash chipselect. Else it is not possible to access NOSERAP data before rba_Dme_Core0_Init.
 * Setup of OLDA area.
 *
 * \param   no parameters used (void)
 * \return  no return (void)
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Dme_FirstInit(void)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    /* unlock write access to OLDA area */
    #ifdef RBA_MEMLAY_MPRAM_AREA_OLDA
    Mcu_Rb_ResetEndInit();
    LMU.MEMCON = (1uL << RBA_REG_LMU_MEMCON_OLDAEN_POS) | (1uL << RBA_REG_LMU_MEMCON_POLDAEN_POS);
    Mcu_Rb_SetEndInit();
    #endif

    /* activate Overlay for all cores */
    /* Todo: enable OVC conditionally on demand. */
    Mcu_Rb_ResetEndInitSfty();
    SCU.OVCENABLE = (1uL << MCU_RB_NR_OF_AVL_CORES) - 1u;
    Mcu_Rb_SetEndInitSfty();
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* JDP: OLDA is directly written to EDRAM */

    /* activate Overlay for all cores */
    /* Todo: enable Overlay conditionally on demand. */
#  if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    PFLASH_0.PFCRDE = 0;
    PFLASH_1.PFCRDE = 0;
    PFLASH_0.PFCRCR = (1uL << RBA_REG_PFLASH_PFCRCR_GRMEN_POS) |
                      (0uL << RBA_REG_PFLASH_PFCRCR_IRMEN_POS) |
                      (0uL << RBA_REG_PFLASH_PFCRCR_SAFE_CAL_POS);
    PFLASH_1.PFCRCR = (1uL << RBA_REG_PFLASH_PFCRCR_GRMEN_POS) |
                      (0uL << RBA_REG_PFLASH_PFCRCR_IRMEN_POS) |
                      (0uL << RBA_REG_PFLASH_PFCRCR_SAFE_CAL_POS);
#  else
    PFLASH.PFCRDE = 0u;
    PFLASH.PFCRCR = (1uL << RBA_REG_PFLASH_PFCRCR_GRMEN_POS) |
                    (0uL << RBA_REG_PFLASH_PFCRCR_IRMEN_POS) |
                    (0uL << RBA_REG_PFLASH_PFCRCR_SAFE_CAL_POS);
#  endif
#else
#error "Machine family not supported"
#endif

    #ifdef RBA_MEMLAY_EDRAM_START
    if(rba_Eec_EdRamAvailable() != 0u)
    {
        uint32 stInitRequired_u32 = 0;

        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        #ifdef RBA_MEMLAY_OVERLAY_OLDA
        /* Todo: move to EEC driver! */
        /* Map 32 kByte OLDA area to ED-RAM: overlapping is prevented in locate.inv */
        /* Early detection is required, to to get the same behavior as with internal RAM */
        /* Attention: Calibration must keep this overlay area active! */
        {
            /* Check requirements of overlay parameters. */
            #if (((RBA_MEMLAY_OLDA_END - RBA_MEMLAY_OLDA_START) + 1) & \
                 (RBA_MEMLAY_OLDA_END - RBA_MEMLAY_OLDA_START))
            #error "Size of RBA_MEMLAY_OLDA must be 2^n!"
            #endif
            #if (RBA_MEMLAY_OLDA_START & (RBA_MEMLAY_OLDA_END - RBA_MEMLAY_OLDA_START))
            #error "RBA_MEMLAY_OLDA_START must be aligned to its size"
            #endif

            uint32 regOMASK_u32 = ~(RBA_MEMLAY_OLDA_END - RBA_MEMLAY_OLDA_START); /* Mask */
            uint32 regOTAR_u32  = RBA_MEMLAY_OLDA_START;  /* Target address of OLDA area */
            /* redirected address in EDRAM */
            uint32 regRABR_u32  = RBA_MEMLAY_EDRAM_END - (RBA_MEMLAY_OLDA_END - RBA_MEMLAY_OLDA_START);

            /* read AREA values and modify them to fit to the register specification */
            regOMASK_u32 &= 0x0FFFFFFFu;
            regOTAR_u32  &= 0x0FFFFFFFu;
            /* set OMEM and Enable bits from EDRAM address: 0xBF -> 0x87 */
            regRABR_u32  &= 0x87FFFFFFu;

            /* use first Overlay area after Calibration Overlay areas */
            /* disable Overlay area */
            RBA_DME_SET_ALL_OVC(OVR[RBA_MEMLAY_OVERLAY_OLDA].RABR,  0);

            /* initialize and enable Overlay area */
            /* DCACHE invalidation is not required, as OLDA area is only accessed noncached */
            RBA_DME_SET_ALL_OVC(OVR[RBA_MEMLAY_OVERLAY_OLDA].OMASK, regOMASK_u32);
            RBA_DME_SET_ALL_OVC(OVR[RBA_MEMLAY_OVERLAY_OLDA].OTAR,  regOTAR_u32);
            RBA_DME_SET_ALL_OVC(OVR[RBA_MEMLAY_OVERLAY_OLDA].RABR,  regRABR_u32);
        }
        /* end #ifdef RBA_MEMLAY_OVERLAY_OLDA */
        #endif
        #else
        /* JDP: OLDA is written to EDRAM area without overlay */
        #endif

        /* check for power fail only if protected RAM is lost */
        if(rba_Dme_stEdProtRam_u8 != 0xFFu)
        {
            uint32 EdRamStandbyCs_u32;

            /* Request initialisation if checksum doesn't match. e.g. due to powerfail */
            EdRamStandbyCs_u32 = rba_Dme_EdRamStandbyCs_u32;
            rba_Dme_EdRamStandbyCs_u32 = 0;
            /* MISRA RULE 11.3 VIOLATION: cast necessary for import of linker label */
            stInitRequired_u32 |= (EdRamStandbyCs_u32 ^ rba_Dme_FastCheckSum32(__EDRAM_STANDBY_START,
                                                                               (uint32)__EDRAM_STANDBY_SIZE,
                                                                               0xFFFFFFFFu));

            #ifdef RBA_MEMLAY_EDRAM_FIXCAL_START
            {
                uint32 EdRamFixCalCs_u32;

                EdRamFixCalCs_u32 = rba_Dme_EdRamFixCalCs_u32;
                rba_Dme_EdRamFixCalCs_u32 = 0;
                /* MISRA RULE 11.3 VIOLATION: cast necessary for import of linker label */
                stInitRequired_u32 |= (EdRamFixCalCs_u32  ^ rba_Dme_FastCheckSum32(__EDRAM_FIXCAL_START,
                                                                                   (uint32)__EDRAM_FIXCAL_SIZE,
                                                                                   0xFFFFFFFFu));
            }
            #endif
        }

        /* clear EDRAM areas if requested */
        if(stInitRequired_u32 != 0u)
        {
            /* clear standby memory area */
            /* MR12 RULE 11.4,11.5,11.6 VIOLATION: void pointer and cast necessary for import of linker label */
            rba_BswSrv_MemSet64((void*)__EDRAM_STANDBY_START, 0, (uint32)__EDRAM_STANDBY_SIZE);

            #ifdef RBA_MEMLAY_EDRAM_FIXCAL_START
            /* clear FIXCAL memory area. Don't clear it, if ETKS is active. */
            /* In this case the ETKS driver has to clear it */
            #ifdef RBA_DME_CFG_ETKS_ENABLE
            if(rba_Etks_IsActive() == 0u)
            #endif
            {
                /* MR12 RULE 11.4,11.5,11.6 VIOLATION: void pointer and cast necessary for import of linker label */
                rba_BswSrv_MemSet64((void*)__EDRAM_FIXCAL_START, 0, (uint32)__EDRAM_FIXCAL_SIZE);
            }
            #endif
        }

        /* set non-check condition at end to make software reset proof */
        rba_Dme_stEdProtRam_u8 = 0xFF;
    }
    #endif

    return;
}

/**
 ***********************************************************************************************************************
 * rba_Dme_Core0_Init - Initialize DME driver with pta and ovl, dependent on ecu with emu-chip or not.
 *
 * This function first has to determine if there is a variant dataset table chosen or if the normal
 * flash table should be used as reference and stores the address of this table.
 * Then it detects if an emu-chip is onboard, and then it calls the initialization function
 * for the overlay functionality (ovl) and the dserap (pta) functionality.
 * After that, the start page for ecu and tool will be set to the reference page.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_Core0_Init(void)
{
    uint32 stReset_u32;
    uint32 stEnable_u32;
    rba_Dme_tst* Ram_pst;   /* Ram_pst is equivalent to rba_Dme_pst after initialization of rba_Dme_pst */

    rba_Dme_stInit_vu8 = 1;          /* initialisation has started */
    RBA_BSWSRV_SET_SEQUENCE_POINT(); /* ensure that write order is not changed by the compiler */

    /* get enable state of calibration */
    stEnable_u32 = rba_Dme_Enable();

    /* select memory */
    Ram_pst = rba_Dme_CalMemSelect();

    stReset_u32 = 0;

    /* check for RAM is only necessary after protected ram initialisation or
       changed availability of ED-RAM (due to ETK-S or Debugger-Trace) */
    if(rba_Dme_pst != Ram_pst)
    {
        rba_Dme_pst = Ram_pst;

        /* reset DME by default if protected RAM is lost */
        stReset_u32 = 1u;

        #ifdef RBA_DME_DATA_RETENTION_RAM
        /* check data retention in EDRAM */
        if((stEnable_u32 & RBA_DME_ENABLE_EDRAM) != 0u)
        {
            uint32  BlockChecksum_u32;
            uint32* Check_pu32;

            /* read checksum from permanently supplied memory */
            BlockChecksum_u32 = Ram_pst->BlockRetentionChecksum_u32;
            /* init checksum before checksum calculation */
            Ram_pst->BlockRetentionChecksum_u32 = 0u;
            /* first check, if rba_Dme_tst structure is valid */
            /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
            Check_pu32 = (uint32*)Ram_pst;
            if(BlockChecksum_u32 == rba_Dme_FastCheckSum32(Check_pu32, sizeof(rba_Dme_tst), 0xFFFFFFFFu))
            {
                /* static DME structure in EDRAM is valid */
                /* take over external calibration hardware request from EDRAM */
                if((Ram_pst->stEnable_u8 & RBA_DME_ENABLE_EXT_CAL_HW) != 0u)
                {
                    stEnable_u32 &= ~(uint32)(RBA_DME_ENABLE_OVL | RBA_DME_ENABLE_EDRAM);
                    stEnable_u32 |= RBA_DME_ENABLE_EXT_CAL_HW;
                }
                /* only calculate data retention checksum if EDRAM was really used before. */
                /* This provides compatibility to debugger trace and external calibration tools */
                if((Ram_pst->stEnable_u8 & RBA_DME_ENABLE_EDRAM) != 0u)
                {
                    if(Ram_pst->adrEdramAllocStart_u32 == rba_Eec_GetCalRamStart())
                    {
                        /* allocation is unchanged: compare checksum of allocated and permanently supplied memory */
                        uint32 numCheckBytes_u32 = (RBA_MEMLAY_EDRAM_DYN_END + 1u) - Ram_pst->adrEdramAllocStart_u32;
                        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
                        Check_pu32 = (uint32*)(Ram_pst->adrEdramAllocStart_u32);
                        if(Ram_pst->DataRetentionChecksum_u32 == rba_Dme_FastCheckSum32(Check_pu32, numCheckBytes_u32, 0xFFFFFFFFu))
                        {
                            /* Dynamic DME memory is used and valid */
                            stReset_u32 = 0;
                        }
                    }
                }
            }
            else
            {
                /* initialize rba_Dme_pst in case of invalid memory */
                rba_BswSrv_MemSet32(Check_pu32, 0u, sizeof(rba_Dme_tst));
            }
        }
        #endif
    }

    #ifdef RBA_DME_DATA_RETENTION_RAM
    /* Invalidate data retention until shutdown unconditionally. */
    /* Checksum calculation in rba_Dme_Shutdown() relies on this.    */
    /* This also prevents unsolvable Reset-Loops due to invalid calibration data. */
    Ram_pst->BlockRetentionChecksum_u32 = 0u;
    #endif

    /* Initialize some parts of the protected RAM for code size reasons */
    Ram_pst->CopyDestStart_pu32    = NULL_PTR;
    Ram_pst->numCopyDone_u32       = 0u;
    Ram_pst->numCopy_u32           = 0u;
    #ifdef RBA_DME_OVL
    Ram_pst->adrCopyFlashLimit_u32 = 0u;
    #endif

    #ifdef RBA_DME_PTA_INIT
    {
        uint32* adrVectTab_pu32;

        /* select reference page */
        #ifdef  RBA_MEMLAY_VDS_START
        /* Set active variant */
        adrVectTab_pu32 = rba_Dme_GetDataVariantVecTab();
        #else
        adrVectTab_pu32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32;
        #endif

        /* reset calibration data, if reference page has changed */
        if(Ram_pst->Pta_st.adrVectTabReference_pu32 != adrVectTab_pu32)
        {
            Ram_pst->stReset_u8 = 1u;
            RBA_BSWSRV_SET_SEQUENCE_POINT(); /* ensure that write order is not changed by the compiler */
            Ram_pst->Pta_st.adrVectTabReference_pu32 = adrVectTab_pu32;
        }
    }
    #endif

    /* Reset calibration data, if enable flags have changed or calibration is disabled */
    if((stEnable_u32 == 0u) || (Ram_pst->stEnable_u8 != stEnable_u32))
    {
        Ram_pst->stReset_u8 = 1u;
        RBA_BSWSRV_SET_SEQUENCE_POINT(); /* ensure that write order is not changed by the compiler */
        Ram_pst->stEnable_u8 = (uint8)stEnable_u32;
    }

    /********************************************************/
    /* reset calibration data, if necessary                 */
    /* else                                                 */
    /* all variables and calibrated data are still valid    */
    /* The marker in protected RAM contains a valid pattern */
    /********************************************************/
    if((stReset_u32                 != 0u) ||
       (Ram_pst->stReset_u8         != 0u))
    {
        /* It is not necessary to initialize rba_Dme_UserData_ast[] as it is cleared on each reset */
        Ram_pst->ctCalPageEcu_u8    = 0u;
        rba_Dme_ResetDo(); /* also calls rba_Dme_CalcMemFree() */
    }
    else
    {
        #if defined(RBA_DME_OVL) || defined(RBA_DME_PTA_WRITE)
        /* recalculate free RAM */
        rba_Dme_CalcMemFree(&(Ram_pst->RamFree_ast[0]));
        #endif
    }

    #ifdef RBA_AMU_CFG_NUM_MODEL
    /* pointers to AMU data must be read before DSERAP is activated */
    rba_Amu_GetModelDataList(&rba_Dme_adAmuModelData_apcu32[0] , &rba_Dme_SizeAmuModelData_au32[0]);
    #endif

    #ifdef RBA_DME_PTA_INIT
    rba_Dme_SetCalPagePta(Ram_pst, Ram_pst->ctCalPageEcu_u8);
    #endif

    #ifdef RBA_DME_OVL
    rba_Dme_SetAllOvlAreas(Ram_pst);
    rba_Dme_SetCalPageOvl(Ram_pst, Ram_pst->ctCalPageEcu_u8); /* also may invalidate the data cache */
    #endif

    rba_Dme_stInit_vu8 = 0xFF;

    return;
}

/**
 ***********************************************************************************************************************
 * rba_Dme_Core1_Init -
 *
 * This function is for initialisation of core local resources
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_Core1_Init(void)
{
    /* Wait until Dme Initialisation on Core 0 has finished */
    /* MR12 RULE 14.2 VIOLATION: global loop control variable is required by function */
    while(rba_Dme_stInit_vu8 != 0xFFu)
    {
        /* reduce bus load while waiting */
        Mcu_Rb_WaitNop(16);
    }

    #ifdef RBA_DME_PTA_INIT
    rba_Dme_SetCalPagePta(rba_Dme_pst, rba_Dme_pst->ctCalPageEcu_u8);
    #endif
}

/**
 ***********************************************************************************************************************
 * rba_Dme_Core2_Init -
 *
 * This function is for initialisation of core local resources
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_Core2_Init(void)
{
    rba_Dme_Core1_Init();
}

/**
 ***************************************************************************************************
 * rba_Dme_ReserveExtCalHw - reserve EDRAM+Overlay for external calibration hardware.
 *
 * Reserve EDRAM+Overlay resources for external calibration hardware.
 * If not yet reserved, a calibration data reset is issued.
 * Can be called at any time after RAM initialisation.
 *
 * \param   no parameters used (void)
 * \return  no return (void)
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Dme_ReserveExtCalHw(void)
{
    rba_Dme_stExtCalHwRequest_u8 = 1u; /* remember if called before rba_Dme initialisation has started */

    /* rba_Dme_pst is in protected RAM and therefore can be valid before EDRAM is available */
    /* rba_Dme_stInit_vu8 is written after EDRAM is available */
    if((rba_Dme_stInit_vu8 != 0u) && (rba_Dme_pst != NULL_PTR))
    {
        SchM_Enter_rba_Dme_SetCalPage(); /* Lock required to prevent a race condition with other page switch actions and rba_Dme_ResetDo() */

        /* There is no conflict, if neither EDRAM nor Overlay are enabled */
        if((rba_Dme_pst->stEnable_u8 & (RBA_DME_ENABLE_OVL | RBA_DME_ENABLE_EDRAM)) != 0u)
        {
            rba_Dme_pst->stEnable_u8 &= (uint8)~(RBA_DME_ENABLE_OVL | RBA_DME_ENABLE_EDRAM);
            rba_Dme_pst->stEnable_u8 |= RBA_DME_ENABLE_EXT_CAL_HW;

            rba_Dme_pst->stReset_u8 = 2u; /* retrigger reset if already active to ensure that updated stEnable_u8 is used */
            #ifdef RBA_DME_PTA_INIT
            rba_Dme_SetCalPagePta(rba_Dme_pst, 0u);
            #endif
            rba_Dme_EnableOverlayArea(0u);
        }
        SchM_Exit_rba_Dme_SetCalPage();
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_Dme_Reset - Start Reset Calibration Data.
 *
 * Request for resetting OVL and PTA Calibration Data in background
 *
 * \param   no parameters used (void)
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Dme_Reset(void)
{
    rba_Dme_pst->stReset_u8 = 1u;
    return;
}

/**
 ***************************************************************************************************
 * rba_Dme_ResetDo - Reset Calibration Data in Background.
 *
 * Reset OVL and PTA Calibration Data in background.
 *
 * \param   Reset state
 * \return  return Reset state (only 8 bit used)
 * \retval  uint32
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Dme_ResetDo(void)
{
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    Ram_cpst->stReset_u8 = 1u; /* a following write of value 2 indicates retrigger */
    RBA_BSWSRV_SET_SEQUENCE_POINT();

    #ifdef RBA_DME_CYCLIC_CALIBRATION
    /* disable global cyclic calibration flags */
    Ram_cpst->stCyclicCal_u8 = FALSE;
    Ram_cpst->stCyclicCalOvl_u8 = FALSE;
    #endif

    #ifdef RBA_DME_PTA_INIT
    Ram_cpst->Pta_st.adrPage_apu32[RBA_DME_PAGE_0] = Ram_cpst->Pta_st.adrVectTabReference_pu32;
    Ram_cpst->Pta_st.adrPage_apu32[RBA_DME_PAGE_1] = Ram_cpst->Pta_st.adrVectTabReference_pu32;
    #endif

    #ifdef RBA_DME_OVL
    /* initialize Overlay Table: clear enable flags */
    Ram_cpst->Ovl_st.stOvlEnable_au32[RBA_DME_PAGE_0] = 0;
    Ram_cpst->Ovl_st.stOvlEnable_au32[RBA_DME_PAGE_1] = 0;

    /* force order: clear enable flags before removing link chain to register settings */
    RBA_BSWSRV_SET_SEQUENCE_POINT();
    Ram_cpst->Ovl_st.OvlSet_st.Next_pst = NULL_PTR;
    #endif

    Ram_cpst->CopyDestStart_pu32 = NULL_PTR;
    Ram_cpst->numCopyDone_u32    = 0u;
    /* Attention: Overlay registers and PTA base address are set later in rba_Dme_Core0_10ms_Proc or rba_Dme_Core0_Init */

    /* free memory management is only required for Overlay and PTA calibration */
    #if defined(RBA_DME_OVL) || defined(RBA_DME_PTA_WRITE)
    /* make free memory available depending on enable flags */
    rba_Dme_CalMemInitList(&(Ram_cpst->RamFree_ast[0]), Ram_cpst->stEnable_u8);
    rba_Dme_CalcMemFree(&(Ram_cpst->RamFree_ast[0]));
    #endif

    SchM_Enter_rba_Dme_SetCalPage(); /* required to prevent a possible race condition with rba_Dme_ReserveExtCalHw() */

    #if defined(RBA_DME_OVL) && defined(RBA_DME_PTA_WRITE)
    /* disable PTA, if OVL is available and more effective: e.g. PTA vecttab does not fit into RAM */
    if(((Ram_cpst->stEnable_u8 & RBA_DME_ENABLE_OVL) != 0u) &&
       (rba_Dme_numBytesAvailable <
        ((rba_Dme_PtaConfig_cst.numVectTabElement_u32 * 4u) + (rba_Dme_numBytesAvailableOvl / 2u))))
    {
        Ram_cpst->stEnable_u8 &= (uint8)~RBA_DME_ENABLE_PTA;
    }
    #endif

    /* Reset is done: This must be the last action, as it enables writing again */
    RBA_BSWSRV_SET_SEQUENCE_POINT();
    if(Ram_cpst->stReset_u8 == 1u)
    {
        Ram_cpst->stReset_u8 = 0u;
    }
    // else: retrigger detected, repeat reset

    SchM_Exit_rba_Dme_SetCalPage();

    return;
}
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
