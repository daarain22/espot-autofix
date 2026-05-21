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

#ifndef RBA_MEMLAY_H_
#define RBA_MEMLAY_H_


#include "Std_Types.h"
#include "Mcu.h"
#include "rba_MemLay_Types.h"
#include "rba_MemLay_Defines.h"
#include "rba_MemLay_Cfg.h"
#include "rba_MemLay_Linker_Cfg.h"
#include "rba_MemLay_IbChk.h"
#include "rba_BswSrv.h"
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
#include "rba_Reset.h"

/* variables */
#define RBA_MEMLAY_START_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"
extern const rba_MemLay_uint64_t rba_MemLay_CompRefDs0_u64;
extern const rba_MemLay_uint64_t rba_MemLay_CompIdDs0Ref_u64;
extern const rba_MemLay_uint64_t rba_MemLay_CompIdLast_u64;
#define RBA_MEMLAY_STOP_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"
#endif

/* functions */
#define RBA_MEMLAY_START_SEC_CODE
#include "rba_MemLay_MemMap.h"

#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF
extern uint32 rba_MemLay_GetInfTabEntry(uint32 BlkId_u32, uint16 xInfTabID_u16, rba_MemLay_InfoTable_tst **rba_MemLay_InfTab_EntryPtr);
uint32 rba_MemLay_GetInfTabEntry_BaseFunc(const rba_MemLay_IB_InfoBlk_tst *adrInfoBlkPnt_pst, uint16 xInfTabID_u16, rba_MemLay_InfoTable_tst **rba_MemLay_InfTab_EntryPtr, uint32 PtrOffset_u32);
extern uint32 rba_MemLay_GetInfTabEntry_Address(uint32 BlkAddress_u32, uint16 xInfTabID_u16, rba_MemLay_InfoTable_tst **rba_MemLay_InfTab_EntryPtr, uint32 PtrOffset_u32);
#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)
extern uint16 rba_MemLay_GetContentIdFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr);
extern uint16 rba_MemLay_GetLengthFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr);
extern uint16 rba_MemLay_GetFormatIDFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr);
extern void* rba_MemLay_GetAddresPtrFromInfotableEntry(rba_MemLay_InfoTable_tst *rba_MemLay_InfTab_EntryPtr);
/*#ifndef RBA_MEMLAY_ECUSECU_HSM_ON_OFF*/
#endif
#endif
extern void rba_MemLay_GetVersionInfo(Std_VersionInfoType *VersionInfo);
extern void rba_MemLay_ValidateCB(void);
#if((RBA_MEMLAY_MAKE_ENVIRONMENT != ECUSECU) && (RBA_MEMLAY_MAKE_ENVIRONMENT != HSM_) && (RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL))
extern uint8_least rba_MemLay_AddrIsData(uint32 CheckAddress_u32);
/* #if((RBA_MEMLAY_MAKE_ENVIRONMENT != ECUSECU) && (RBA_MEMLAY_MAKE_ENVIRONMENT != HSM_)) */
#endif
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
extern void rba_MemLay_CacheInit(void);
extern void rba_MemLay_IMemDMemInit(void);
#endif
#define RBA_MEMLAY_STOP_SEC_CODE
#include "rba_MemLay_MemMap.h"



#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
/* Function to RamInit fixed value */
LOCAL_INLINE void rba_MemLay_RamInit(void)
{
    rba_Reset_RAMClrAreas_ten  rba_MemLay_RAMClrAreas_en;


    rba_MemLay_RAMClrAreas_en =rba_Reset_RAMInitInfo();
    switch(rba_MemLay_RAMClrAreas_en)
    {
        case RBA_RESET_SWR_AREA:
        {
            rba_MemLay_RamSetInit_SW_Reset();
            break;
        }
        case RBA_RESET_PORST_AREA:
        {
            rba_MemLay_RamSetInit_SW_Reset();
            break;
        }
        case RBA_RESET_PORST_SIMU_AREA:
        {
            rba_MemLay_RamSetInit_ProtRam();
            rba_MemLay_RamSetInit_SW_Reset();
            rba_MemLay_RamSetInit_PorstRam();
            break;
        }
        case RBA_RESET_TRAPHWR_AREA:
        {
            rba_MemLay_RamSetInit_ProtRam();
            rba_MemLay_RamSetInit_SW_Reset();
            break;
        }
        default:
        {
            rba_MemLay_RamSetInit_ProtRam();
            rba_MemLay_RamSetInit_SW_Reset();
            break;
        }
    }
    rba_Reset_ClrRAMInitInfo();
    /* Init global variables */
    rba_MemLay_RamCopyInitLoad();

}
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
LOCAL_INLINE uint32 rba_MemLay_TranslateToNonCached(uint32 adVar_u32)
{
    /* redirect segment 8/9 to segment A/B to enable cache or data read buffer */
    if ((adVar_u32 >> 29u) == 0x4u)
    {
        /* MR12 RULE 10.4 VIOLATION: must be without "u" because marco is used in linker */
        adVar_u32 += RBA_MEMLAY_OFFSET_NONCACHED;
    }

    return adVar_u32;
}

LOCAL_INLINE uint32 rba_MemLay_TranslateToCached(uint32 adVar_u32)
{
    /* redirect segment A/B to segment 8/9 to enable cache or data read buffer */
    if ((adVar_u32 >> 29u) == 0x5u)
    {
        /* MR12 RULE 10.4 VIOLATION: must be without "u" because marco is used in linker */
        adVar_u32 -= RBA_MEMLAY_OFFSET_NONCACHED;
    }

    return adVar_u32;
}
#endif

#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
#include "BCTL_Cpu.h"
#define RBA_MEMLAY_SERVE_WDT_NORMAL   Cpu_ServeWatchdog(CPU_NORMAL_WDT);
#define RBA_MEMLAY_SERVE_WDT_SAFETY   Cpu_ServeWatchdog(CPU_SAFETY_WDT);
#elif(RBA_MEMLAY_MAKE_ENVIRONMENT == ECUSECU)
#include "rba_Reprog.h"
#define RBA_MEMLAY_SERVE_WDT_NORMAL   rba_Reprog_ServeWatchdog();
#define RBA_MEMLAY_SERVE_WDT_SAFETY
#else
#define RBA_MEMLAY_SERVE_WDT_NORMAL
#define RBA_MEMLAY_SERVE_WDT_SAFETY
#endif

/* RBA_MEMLAY_H_ */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
