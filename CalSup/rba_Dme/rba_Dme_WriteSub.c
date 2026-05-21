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
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SCU_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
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

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 *********************************************************************
 * rba_Dme_WriteCompare - called from rba_Dme_Background_Proc() or rba_Dme_Write().
 *
 * Compare data which is not yet in RAM
 *
 * \param   MemBlock_st:  data of copy action, Segment 8 only
 * \param   UserData_pst: data of user who requested copy action
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_WriteCompare(rba_Dme_MemoryBlock_tst MemBlock_st, rba_Dme_UserData_tst* UserData_pst)
{
    uint32 adrBlockData_u32;
    uint32 numBlockData_u32;
    uint32 stIsRAM_u32;
    uint32 numBytesProcessed_u32;
    uint32 stRequest_u32;

    adrBlockData_u32        = MemBlock_st.adrData_u32;
    numBlockData_u32        = MemBlock_st.numData_u16;
    stIsRAM_u32             = MemBlock_st.stIsRam_u16;
    numBytesProcessed_u32   = UserData_pst->numBytesProcessed_u32;
    stRequest_u32           = RBA_DME_ST_BUSY_WRITE_COMPARE;

    /* comparison is only done, when data is not in RAM */
    if(stIsRAM_u32 == 0u)
    {
        #ifdef RBA_DME_CYCLIC_CALIBRATION
        /* when cyclic calibration is requested: copy data to RAM in any case */
        if(UserData_pst->stRequestCyclicCal_u8)
        {
            /* #warn: cyclic calibration expects continuously allocated RAM.
               This is not guaranteed if more than one DSERAP or Overlay area is used for emulation */
            numBlockData_u32 = 0;
            stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COPY;
        }
        else
        #endif
        {
            uint32 numDifference_u32;
            uint8* Data1_pu8;
            uint8* Data2_pu8;
            #if defined(RBA_DME_OVL) && (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */
            uint32 stEnable_u32;
            #endif

            /* limit number of bytes to be compared */
            numBlockData_u32 = RBA_DME_MIN(numBlockData_u32, RBA_DME_NUM_MAX_COPY);

            #if defined(RBA_DME_OVL) && (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            adrBlockData_u32 = rba_Dme_TranslateToNonOvl(adrBlockData_u32);
            #endif

            /* MISRA RULE 11.3 VIOLATION: cast is required by function */
            Data1_pu8 = (uint8*)adrBlockData_u32;
            /* MR12 RULE 11.5 VIOLATION: cast from void pointer is required for universal buffer. State machine ensures proper type. */
            Data2_pu8 = (uint8*)UserData_pst->Buffer_pv + numBytesProcessed_u32;

            #if defined(RBA_DME_OVL) && (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            /* IFX: Disable all overlay areas of current core: it is guaranteed that memory is not yet emulated */
            SchM_Enter_rba_Dme_SetCalPage(); /* required to prevent race condition with other page switch actions */
            stEnable_u32 = Ram_cpst->stEnable_u8; /* stEnable has to be read under the same lock as rba_Dme_EnableOverlayAreaCurrentCore() */

            if((stEnable_u32 & RBA_DME_ENABLE_OVL) != 0u)
            {
                rba_Dme_OvlCalDisableCurrentCore();
            }
            #endif

            /* compare data */
            numDifference_u32 = numBlockData_u32;
            /* MR12 RULE 13.3,13.5 VIOLATION: side effects and ++ are required for optimized code */
            while((numDifference_u32 > 0u) && (*Data1_pu8++ == *Data2_pu8++))
            {
                numDifference_u32--;
            }

            #if defined(RBA_DME_OVL) && (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            /* Reenable all memory management units */
            if((stEnable_u32 & RBA_DME_ENABLE_OVL) != 0u)
            {
                rba_Dme_EnableOverlayAreaCurrentCore(Ram_cpst->Ovl_st.stOvlEnable_au32[Ram_cpst->ctCalPageEcu_u8]);
            }
            SchM_Exit_rba_Dme_SetCalPage();
            #endif

            /* Data is not completely equal */
            if(numDifference_u32 != 0u)
            {
                /* limit block to the size of equal data */
                numBlockData_u32 -= numDifference_u32;
                /* next action: copy different area to RAM */
                stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COPY;
            }
        }
    }

    /* set start address of next Block */
    numBytesProcessed_u32 += numBlockData_u32;


    if(numBytesProcessed_u32 >= UserData_pst->numBytes_u32)
    {
        /* All data is either equal or in RAM, overwrite data in RAM */
        numBytesProcessed_u32 = 0;
        stRequest_u32 = RBA_DME_ST_BUSY_WRITE_DO;
    }

    UserData_pst->numBytesProcessed_u32 = numBytesProcessed_u32;
    UserData_pst->stRequest_u8          = (uint8)stRequest_u32;

    return;
}

/**
 *********************************************************************
 * rba_Dme_WriteCopyPtaVectTab - copy vector table to RAM.
 *
 * Copy vector table to RAM. Called from rba_Dme_WriteCopy.
 * Must only be called from rba_Dme_Background_Proc().
 *
 * \param   stRequest_u32:  previous state of request
 * \param   ctCalPage_u32:  number of the calibration page
 * \return  state of request
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
#ifdef RBA_DME_PTA_WRITE
static uint32 rba_Dme_WriteCopyPtaVectTab(uint32 stRequest_u32, uint32 ctCalPage_u32)
{
    uint32 numAlloc_u32;
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    /* number of bytes to be copied */
    numAlloc_u32 = rba_Dme_PtaConfig_cst.numVectTabElement_u32 * 4u;

    if(Ram_cpst->CopyDestStart_pu32 == NULL_PTR)
    {
        /* copying not yet started, allocate memory */
        uint32 adrAlloc_u32;
        uint32* Alloc_pu32;

        Alloc_pu32   = rba_Dme_Alloc(numAlloc_u32);
        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
        adrAlloc_u32 = (uint32)Alloc_pu32;
        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        adrAlloc_u32 = rba_Dme_TranslateToNonCached(adrAlloc_u32);
        #endif

        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
        Ram_cpst->CopyDestStart_pu32 = (uint32*)adrAlloc_u32;
        Ram_cpst->numCopyDone_u32 = 0;
    }

    if(Ram_cpst->CopyDestStart_pu32 != NULL_PTR)
    {
        uint32* Dest_pu32;
        uint32* Src_pu32;
        uint32  numCopy_u32;

        /* allocation successful: copy elements which are not yet copied */
        numCopy_u32 = numAlloc_u32 - Ram_cpst->numCopyDone_u32;

        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
        Dest_pu32 = (uint32*)((uint32)Ram_cpst->CopyDestStart_pu32 + Ram_cpst->numCopyDone_u32);
        Src_pu32  = (uint32*)((uint32)Ram_cpst->Pta_st.adrVectTabReference_pu32 +
                              Ram_cpst->numCopyDone_u32);

        /* limit number of bytes to be copied (4 Bytes per loop) */
        numCopy_u32 = RBA_DME_MIN(numCopy_u32, RBA_DME_NUM_MAX_COPY);

        Ram_cpst->numCopyDone_u32 += numCopy_u32;

        /* copy vecttab to RAM */
        rba_BswSrv_MemCopy32(Dest_pu32, Src_pu32, numCopy_u32);

        /* check if all vectors are copied */
        if(Ram_cpst->numCopyDone_u32 >= numAlloc_u32)
        {
            /* update vector table pointer */
            Ram_cpst->Pta_st.adrPage_apu32[ctCalPage_u32] = Ram_cpst->CopyDestStart_pu32;

            SchM_Enter_rba_Dme_SetCalPage(); /* required to prevent race condition with other page switch actions */
            rba_Dme_SetCalPagePta(Ram_cpst, Ram_cpst->ctCalPageEcu_u8);
            SchM_Exit_rba_Dme_SetCalPage();

            /* invalidate global pointer */
            Ram_cpst->CopyDestStart_pu32 = NULL_PTR;
        }

        /* continue copying vector/data next time */
        stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COPY;
    }
    /* else: out of memory */

    return stRequest_u32;
}
#endif

/**
 *********************************************************************
 * rba_Dme_WriteCopyPtaData - Copy PTA-Structure.
 *
 * called from rba_Dme_WriteCopy. Vector table is in RAM.
 * Must only be called from rba_Dme_Background_Proc().
 *
 *
 * \param   stRequest_u32:  previous state of request
 * \param   ctCalPage_cu32:  number of the calibration page
 * \param   PtaGroup_cst:    information about pta-group
 * \return  state of request
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
#ifdef RBA_DME_PTA_WRITE
static uint32 rba_Dme_WriteCopyPtaData(uint32 stRequest_u32, const uint32 ctCalPage_cu32, const rba_Dme_PtaGroup_tst PtaGroup_cst)
{
    uint32 numAlloc_u32;
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    /* number of bytes to be copied */
    /* Start and End-Address are 32Bit aligned */
    numAlloc_u32 = ((PtaGroup_cst.adNextGroup_u32 + 3u) & ~3uL) -
                   (rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_cst.ctGroup_s32] & ~3uL);

    if(Ram_cpst->CopyDestStart_pu32 == NULL_PTR)
    {
        /* copying not yet started, allocate memory */
        /* rba_Dme_Alloc returns noncached LMU+EDRAM addresses */
        Ram_cpst->CopyDestStart_pu32 = rba_Dme_Alloc(numAlloc_u32);
        Ram_cpst->numCopyDone_u32 = 0;
    }

    if(Ram_cpst->CopyDestStart_pu32 != NULL_PTR)
    {
        uint32  numCopy_u32;
        uint32  adrDest_u32;
        uint32* Dest_pu32;
        uint32* Src_pu32;

        /* allocation successful: copy elements which are not yet copied */
        numCopy_u32 = numAlloc_u32 - Ram_cpst->numCopyDone_u32;
        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
        adrDest_u32 = (uint32)Ram_cpst->CopyDestStart_pu32 + Ram_cpst->numCopyDone_u32;
        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        /* Use NonCached addresses for write accesses, as write flush would be more complicated */
        adrDest_u32 = rba_Dme_TranslateToNonCached(adrDest_u32);
        #endif
        Dest_pu32   = (uint32*)adrDest_u32;
        /* Use 4 byte aligned addresses to allow fast copy. */
        Src_pu32    = (uint32*)((Ram_cpst->Pta_st.adrVectTabReference_pu32[PtaGroup_cst.ctGroup_s32] & ~3uL) +
                                Ram_cpst->numCopyDone_u32);

        /* limit number of bytes to be copied (4 Bytes per loop) */
        numCopy_u32 = RBA_DME_MIN(numCopy_u32, RBA_DME_NUM_MAX_COPY);

        Ram_cpst->numCopyDone_u32 += numCopy_u32;

        /* switch page and copy with interrupts suspended if any NOPTA emulation is configured */
        #ifdef RBA_DME_OVL
        /* #warning Todo: do not page switch other cores */
        SchM_Enter_rba_Dme_SetCalPage();
        rba_Dme_SetCalPageOvl(Ram_cpst, ctCalPage_cu32);
        /* Todo: only suspend local Core redirection and use "IsRam" for overlapping Overlay redirection */
        #endif

        /* copy data to RAM */
        rba_BswSrv_MemCopy32(Dest_pu32, Src_pu32, numCopy_u32);

        #ifdef RBA_DME_OVL
        rba_Dme_SetCalPageOvl(Ram_cpst, Ram_cpst->ctCalPageEcu_u8);
        SchM_Exit_rba_Dme_SetCalPage();
        #endif

        /* continue copying data next time */
        stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COPY;

        /* check if all data is copied */
        if(Ram_cpst->numCopyDone_u32 >= numAlloc_u32)
        {
            /* update vector, restore alignment offset */
            /* MISRA RULE 11.3 VIOLATION: cast is required by function */
            Ram_cpst->Pta_st.adrPage_apu32[ctCalPage_cu32][PtaGroup_cst.ctGroup_s32] =
                (uint32)Ram_cpst->CopyDestStart_pu32 +
                (Ram_cpst->Pta_st.adrVectTabReference_pu32[PtaGroup_cst.ctGroup_s32] & 3uL);

            /* PTA group is in RAM now, continue with compare */
            stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COMPARE;

            /* invalidate global pointer */
            Ram_cpst->CopyDestStart_pu32 = NULL_PTR;
        }
    }
    /* else: out of memory */

    return stRequest_u32;
}
#endif
/**
 *********************************************************************
 * rba_Dme_WriteCopy - Allocates Memory, when data is different in flash.
 *
 * Allocates Memory, when data is different in flash
 * Must only be called from rba_Dme_Background_Proc().
 *
 *
 * \param   UserData_pst: data of user who requested copy action
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_WriteCopy(rba_Dme_UserData_tst *UserData_pst)
{
    uint32 stRequest_u32;
    #ifdef RBA_DME_PTA_WRITE
    uint32 ctCalPage_u32;
    uint32 adrBlockData_u32;
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */
    #endif

    /* define default state if not successful */
    #ifdef RBA_DME_OVL
    stRequest_u32    = RBA_DME_ST_BUSY_WRITE_COPY_OVL;
    #else
    stRequest_u32    = RBA_DME_ST_OUT_OF_RAM;
    #endif

    #ifdef RBA_DME_PTA_WRITE
    ctCalPage_u32    = UserData_pst->ctCalPage_u8;
    adrBlockData_u32 = UserData_pst->adrRequest_u32 + UserData_pst->numBytesProcessed_u32;

    #ifdef RBA_DME_CYCLIC_CALIBRATION
    if(((Ram_cpst->stEnable_u8 & RBA_DME_ENABLE_PTA) != 0u) &&
       (Ram_cpst->stCyclicCalOvl_u8 == FALSE))
    #else
    if((Ram_cpst->stEnable_u8 & RBA_DME_ENABLE_PTA) != 0u)
    #endif
    {
        rba_Dme_PtaGroup_tst PtaGroup_st;

        PtaGroup_st = rba_Dme_GetPtaGroup(adrBlockData_u32);

        if((PtaGroup_st.ctGroup_s32 >= 0L) &&
           #ifdef RBA_MEMLAY_DS1_START
           /* additional vector for unused area between DS0 and DS1 must not be emulated */
           /* this vector is generated in locate.inv by LONG(__PTA_DATA0_END + 1) */
           (rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_st.ctGroup_s32] != ((uint32)__PTA_DATA0_END + 1u)) &&
           #endif
           (PtaGroup_st.ctGroup_s32 < (sint32)rba_Dme_PtaConfig_cst.numVectTabElement_u32))
        {
            /* index is a valid PTA group */
            if(Ram_cpst->Pta_st.adrPage_apu32[ctCalPage_u32] == Ram_cpst->Pta_st.adrVectTabReference_pu32)
            {
                /* Vector table is not yet in RAM: Copy it */
                stRequest_u32 = rba_Dme_WriteCopyPtaVectTab(stRequest_u32, ctCalPage_u32);
            }
            else
            {
                /* Vector table is in RAM: Copy Data-Structure */
                stRequest_u32 = rba_Dme_WriteCopyPtaData(stRequest_u32, ctCalPage_u32, PtaGroup_st);
            }
            #if defined(RBA_DME_CYCLIC_CALIBRATION) && defined(RBA_DME_OVL)
            /* Disable DSERAP up to next DME-reset if Overlay has to be used for DSERAP data */
            /* and ECU is in normal cyclic calibration mode */
            if((stRequest_u32 == RBA_DME_ST_BUSY_WRITE_COPY_OVL) &&
               (Ram_cpst->stCyclicCal_u8 != FALSE))
            {
                /* Repeat action with overlay only */
                Ram_cpst->stCyclicCalOvl_u8 = TRUE;
                /* MemBlock_st.stIsRam_u16 may change compared to previously executed rba_Dme_GetCurrentBlock(). */
                /* Therefore repeat Comparison */
                stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COMPARE;
            }
            #endif
        }
    }
    #endif

    #ifdef RBA_DME_DEBUG
    if(stRequest_u32 == RBA_DME_ST_OUT_OF_RAM)
    {
        RBA_BSWSRV_DEBUG_HALT();
    }
    #endif

    UserData_pst->stRequest_u8 = (uint8)stRequest_u32;

    return;
}

/**
 *********************************************************************
 * rba_Dme_WriteDo - called from rba_Dme_Background_Proc() or rba_Dme_Write().
 *
 * Actually writes changed data to calibration memory.
 * Is called by the background-process and by rba_Dme_Write in any process
 *
 * \param   UserData_pst: data of user who requested copy action
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_WriteDo(rba_Dme_UserData_tst *UserData_pst, rba_Dme_MemoryBlock_tst  MemBlock_st)
{
    uint32 adrBlockData_u32;
    uint32 numBlockData_u32;
    uint32 stIsRAM_u32;
    uint32 numBytesProcessed_u32;

    adrBlockData_u32        = MemBlock_st.adrData_u32;
    numBlockData_u32        = MemBlock_st.numData_u16;
    stIsRAM_u32             = MemBlock_st.stIsRam_u16;
    numBytesProcessed_u32   = UserData_pst->numBytesProcessed_u32;

    /* copy data, when destination is in RAM */
    if(stIsRAM_u32 != 0u)
    {
        #ifdef RBA_DME_CYCLIC_CALIBRATION
        /* write back calibration RAM pointer when cyclic calibration is requested */
        if(UserData_pst->stRequestCyclicCal_u8)
        {
            *(uint32*)(UserData_pst->Buffer_pv) = MemBlock_st.adrData_u32;
        }
        else
        #endif
        {
            /* Block is in RAM: write data */
            uint8* Src_pu8;

            /* limit number of bytes to be copied */
            numBlockData_u32 = RBA_DME_MIN(numBlockData_u32, RBA_DME_NUM_MAX_COPY);

            /* MR12 RULE 11.5 VIOLATION: cast from void pointer is required for universal buffer. State machine ensures proper type. */
            Src_pu8 = (uint8*)UserData_pst->Buffer_pv + numBytesProcessed_u32;

            /* Todo: collect data and write delayed on 32bit boundaries */
            /* even spinlocks don't help in a multicore environment as data is not read under lock */
            /* MISRA RULE 11.3 VIOLATION: cast is required by function */
            rba_BswSrv_MemCopy8((uint8*)adrBlockData_u32, Src_pu8, numBlockData_u32);

            /* Data can be used by Overlay: data cache is invalidated by rba_Dme_GetState() to make data active */
        }
    }
    /* else: Data is not changed. This was checked by the previous compare run. */

    /* next block */
    numBytesProcessed_u32 += numBlockData_u32;

    UserData_pst->numBytesProcessed_u32 = numBytesProcessed_u32;
    if(numBytesProcessed_u32 >= UserData_pst->numBytes_u32)
    {
        /* set state to FINISHED, poll with GetStatus to set state to IDLE */
        UserData_pst->stRequest_u8 = RBA_DME_ST_FINISHED;
    }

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
