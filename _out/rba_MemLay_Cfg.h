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


#ifndef _RBA_MEMLAY_CFG_H
#define _RBA_MEMLAY_CFG_H

#include "rba_MemLay_Prv.h"

typedef unsigned long long   rba_MemLay_uint64_t;

#define RBA_MEMLAY_MAKE_ENVIRONMENT ASW
/*----------------------------------------*/
/* Sub IDs for Infoblocks  (Lower 8bit of BlockID)*/
/* Attention: For changes must be take care for consistence with BootCtrl etc. */

#define RBA_MEMLAY_IB_BOOTCTRL_SUBID    0x10    /* Info Block Startup Block ID                  */
#define RBA_MEMLAY_IB_ECUSECUSRV0_SUBID    0x20    /* Info Block ECU Security Services Block #0 ID */
#define RBA_MEMLAY_IB_ECUSECUSRV1_SUBID    0x21    /* Info Block ECU Security Services Block #1 ID */
#define RBA_MEMLAY_IB_ECUSECUSRV2_SUBID    0x22    /* Info Block ECU Security Services Block #2 ID */
#define RBA_MEMLAY_IB_HSM0_SUBID    0x30    /* Info Block HSM0 ID                           */
#define RBA_MEMLAY_IB_HSM1_SUBID    0x31    /* Info Block HSM1 ID                           */
#define RBA_MEMLAY_IB_HSM2_SUBID    0x32    /* Info Block HSM2 ID                           */
#define RBA_MEMLAY_IB_CTP_SUBID    0x40    /* Info Block Customer Tuning protection ID     */
#define RBA_MEMLAY_IB_CB0_SUBID    0x50    /* Info Block customer Block #0 ID              */
#define RBA_MEMLAY_IB_CB1_SUBID    0x51    /* Info Block customer Block #1 ID              */
#define RBA_MEMLAY_IB_ASW0_SUBID    0x60    /* Info Block Application software #0 ID        */
#define RBA_MEMLAY_IB_ASW1_SUBID    0x61    /* Info Block Application software #1 ID        */
#define RBA_MEMLAY_IB_ASW2_SUBID    0x62    /* Info Block Application software #2 ID        */
#define RBA_MEMLAY_IB_ASW3_SUBID    0x63    /* Info Block Application software #3 ID        */
#define RBA_MEMLAY_IB_ASW4_SUBID    0x64    /* Info Block Application software #4 ID        */
#define RBA_MEMLAY_IB_DS0_SUBID    0x70    /* Info Block Dataset #0 ID                     */
#define RBA_MEMLAY_IB_DS1_SUBID    0x71    /* Info Block Dataset #1 ID                     */
#define RBA_MEMLAY_IB_VDS_SUBID    0x80    /* Info Block Variant dataset ID                */
#define RBA_MEMLAY_IB_CUST_SUBID    0x90    /* Info Block Customer specific ID              */

/* Define an epilog */
/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */
typedef struct
{
    rba_MemLay_uint64_t xReserve_u64;           /* xReserve_u64 */
    rba_MemLay_uint64_t CompId_u64;             /* CompId_u64 */
    uint32 SigLen_u32;                          /* Signature length */
    uint32 CertLen_u32;                         /* Certificate length  */
    uint8  xSignatur_u8[256];                   /* Signatur */
    uint8  xZertifikat_u8[1024];                /* Zertifikat */
    uint32 CaVal0_u32;                          /* CsVal0 */
/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */
    uint32 Fill_u32;                            /* Fill to 0x520 */
}rba_MemLay_IB_Epilog_tst;


/* Define a type for checksum-data */
/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */
typedef struct
{
    uint32*         adrCSStart_pu32;                   /* adrCSStart_pu32 */
    uint32          adrCSEnd_u32;                      /* adrCSEnd_u32 */
    uint16          flgCSCalcTime_u16;                 /* Checksum block flags */
    uint8           xReserve_u8;                       /* xReserve_u8 */
    uint8           idxCSAlgo_u8;                      /* idxCSAlgo_u8 */
    uint32          adrCSVal_u32;                      /* adrCSVal_u32 */
/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */
} rba_MemLay_IB_CSBlkTab_tst;


/* define a type for info-block */
/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */
typedef struct
{
    uint32          xValidPattern_u32[64];             /* xValidPattern */
    uint32          flgBlkID_u32;                      /* dBlkID */
    uint32          adrPtEpilog_u32;                   /* adPtEpilog */
    uint32          adrNextInfoBlk_u32;                /* adNextInfoBlk */
    uint32          adrInfoTab_u32;                    /* Address of the info-table  */
    uint8           swtEpilogVariant_u8;               /* Variant of Epilog  */
    uint8           stBlockInfo_u8;                    /* Flag0 set=check block during RTTD */
    uint8           nrInfoTab_u8;                      /* Number of entries in infotable  */
    uint8           nrCSEntries_u8;                    /* nrCSEntries_u8 */
    uint32          adrCompIDRef_u32;                  /* adBlkIDRef */
    rba_MemLay_uint64_t  CompRef_u64;                  /* xCompRef */
    uint32          xInvalidPat_u32[8];                /* xInvalidPat */
    uint32          adrCompID_u32;                     /* adrCompID_u32 */
    uint8           TTNr_u8[10];                       /* 10 Byte SW-Typ-Teile-Nummer in ASCII */
    uint16          flgInfoBlk;                        /* Info block Flags */
/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */
}  rba_MemLay_IB_InfoBlk_tst;

#if  defined(__arm__)
extern const uint32 rba_MemLay_ASW0_CycChk_cau32[1]  __attribute__ ((section(".ASW0_SecCycChkAry"))); 
#elif defined (__TASKING__)
extern const uint32 rba_MemLay_ASW0_CycChk_cau32[1]  __attribute__ ((section(".ASW0_SecCycChkAry","f=a"))); 
#else
extern const uint32 rba_MemLay_ASW0_CycChk_cau32[1]  __attribute__ ((asection(".ASW0_SecCycChkAry","f=a"))); 
#endif
#if  defined(__arm__)
extern const uint32 rba_MemLay_DS0_CycChk_cau32[1]  __attribute__ ((section(".DS0_SecCycChkAry"))); 
#elif defined (__TASKING__)
extern const uint32 rba_MemLay_DS0_CycChk_cau32[1]  __attribute__ ((section(".DS0_SecCycChkAry","f=a"))); 
#else
extern const uint32 rba_MemLay_DS0_CycChk_cau32[1]  __attribute__ ((asection(".DS0_SecCycChkAry","f=a"))); 
#endif
#if  defined(__arm__)
   extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW1_cst __attribute__ ((section(".ASW1_epilog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW1_cst __attribute__ ((section(".ASW1_epilog","f=a")));
#else
    extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW1_cst __attribute__ ((asection(".ASW1_epilog","f=a")));
#endif

typedef struct
{
    rba_MemLay_IB_InfoBlk_tst        rba_MemLay_InfoBlock_cst;
    rba_MemLay_IB_CSBlkTab_tst       rba_MemLay_InfoCSTab_cst[1];
    uint32 CS1;
    uint32 CS2;
}   rba_MemLay_PrologASW1_cst_t;  

#if  defined(__arm__) 
    extern const rba_MemLay_PrologASW1_cst_t rba_MemLay_PrologASW1_cst  __attribute__ ((section(".ASW1_prolog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_PrologASW1_cst_t rba_MemLay_PrologASW1_cst  __attribute__ ((section(".ASW1_prolog","f=a")));
#else 
    extern const rba_MemLay_PrologASW1_cst_t rba_MemLay_PrologASW1_cst  __attribute__ ((asection(".ASW1_prolog","f=a")));
#endif 
#if  defined(__arm__)
   extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW0_cst __attribute__ ((section(".ASW0_epilog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW0_cst __attribute__ ((section(".ASW0_epilog","f=a")));
#else
    extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW0_cst __attribute__ ((asection(".ASW0_epilog","f=a")));
#endif

typedef struct
{
    rba_MemLay_IB_InfoBlk_tst        rba_MemLay_InfoBlock_cst;
    rba_MemLay_IB_CSBlkTab_tst       rba_MemLay_InfoCSTab_cst[2];
    uint32 CS1;
    uint32 CS2;
}   rba_MemLay_PrologASW0_cst_t;  

#if  defined(__arm__) 
    extern const rba_MemLay_PrologASW0_cst_t rba_MemLay_PrologASW0_cst  __attribute__ ((section(".ASW0_prolog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_PrologASW0_cst_t rba_MemLay_PrologASW0_cst  __attribute__ ((section(".ASW0_prolog","f=a")));
#else 
    extern const rba_MemLay_PrologASW0_cst_t rba_MemLay_PrologASW0_cst  __attribute__ ((asection(".ASW0_prolog","f=a")));
#endif 
#define RBA_MEMLAY_START_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"
extern uint32 __MONITOR_CODE_START[];
extern uint32 __MONITOR_CODE_END[];
#define RBA_MEMLAY_STOP_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"
#if  defined(__arm__)
   extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW2_cst __attribute__ ((section(".ASW2_epilog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW2_cst __attribute__ ((section(".ASW2_epilog","f=a")));
#else
    extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW2_cst __attribute__ ((asection(".ASW2_epilog","f=a")));
#endif

typedef struct
{
    rba_MemLay_IB_InfoBlk_tst        rba_MemLay_InfoBlock_cst;
    rba_MemLay_IB_CSBlkTab_tst       rba_MemLay_InfoCSTab_cst[1];
    uint32 CS1;
    uint32 CS2;
}   rba_MemLay_PrologASW2_cst_t;  

#if  defined(__arm__) 
    extern const rba_MemLay_PrologASW2_cst_t rba_MemLay_PrologASW2_cst  __attribute__ ((section(".ASW2_prolog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_PrologASW2_cst_t rba_MemLay_PrologASW2_cst  __attribute__ ((section(".ASW2_prolog","f=a")));
#else 
    extern const rba_MemLay_PrologASW2_cst_t rba_MemLay_PrologASW2_cst  __attribute__ ((asection(".ASW2_prolog","f=a")));
#endif 
#if  defined(__arm__)
   extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogDS0_cst __attribute__ ((section(".DS0_epilog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogDS0_cst __attribute__ ((section(".DS0_epilog","f=a")));
#else
    extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogDS0_cst __attribute__ ((asection(".DS0_epilog","f=a")));
#endif

typedef struct
{
    rba_MemLay_IB_InfoBlk_tst        rba_MemLay_InfoBlock_cst;
    rba_MemLay_IB_CSBlkTab_tst       rba_MemLay_InfoCSTab_cst[2];
    uint32 CS1;
    uint32 CS2;
}   rba_MemLay_PrologDS0_cst_t;  

#if  defined(__arm__) 
    extern const rba_MemLay_PrologDS0_cst_t rba_MemLay_PrologDS0_cst  __attribute__ ((section(".DS0_prolog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_PrologDS0_cst_t rba_MemLay_PrologDS0_cst  __attribute__ ((section(".DS0_prolog","f=a")));
#else 
    extern const rba_MemLay_PrologDS0_cst_t rba_MemLay_PrologDS0_cst  __attribute__ ((asection(".DS0_prolog","f=a")));
#endif 
#define RBA_MEMLAY_START_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"
extern uint32 __MO_DATACYCLICCHECK_START[];
extern uint32 __MO_DATACYCLICCHECK_END[];
#define RBA_MEMLAY_STOP_SEC_LABEL_ONLY
#include "rba_MemLay_MemMap.h"
#if  defined(__arm__)
   extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogVDS_cst __attribute__ ((section(".VDS_epilog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogVDS_cst __attribute__ ((section(".VDS_epilog","f=a")));
#else
    extern const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogVDS_cst __attribute__ ((asection(".VDS_epilog","f=a")));
#endif

typedef struct
{
    rba_MemLay_IB_InfoBlk_tst        rba_MemLay_InfoBlock_cst;
    rba_MemLay_IB_CSBlkTab_tst       rba_MemLay_InfoCSTab_cst[1];
    uint32 CS1;
    uint32 CS2;
}   rba_MemLay_PrologVDS_cst_t;  

#if  defined(__arm__) 
    extern const rba_MemLay_PrologVDS_cst_t rba_MemLay_PrologVDS_cst  __attribute__ ((section(".VDS_prolog")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_PrologVDS_cst_t rba_MemLay_PrologVDS_cst  __attribute__ ((section(".VDS_prolog","f=a")));
#else 
    extern const rba_MemLay_PrologVDS_cst_t rba_MemLay_PrologVDS_cst  __attribute__ ((asection(".VDS_prolog","f=a")));
#endif 

#if  defined(__arm__)
   extern const rba_MemLay_InfoTable_tst ASW0_InfoTable[3] __attribute__ ((section(".Section_ASW0_InfoTable")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_InfoTable_tst ASW0_InfoTable[3] __attribute__ ((section(".Section_ASW0_InfoTable","f=a")));
#else
   extern const rba_MemLay_InfoTable_tst ASW0_InfoTable[3] __attribute__ ((asection(".Section_ASW0_InfoTable","f=a")));
#endif

#if  defined(__arm__)
   extern const rba_MemLay_InfoTable_tst DS0_InfoTable[2] __attribute__ ((section(".Section_DS0_InfoTable")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_InfoTable_tst DS0_InfoTable[2] __attribute__ ((section(".Section_DS0_InfoTable","f=a")));
#else
   extern const rba_MemLay_InfoTable_tst DS0_InfoTable[2] __attribute__ ((asection(".Section_DS0_InfoTable","f=a")));
#endif

#if  defined(__arm__)
   extern const rba_MemLay_InfoTable_tst VDS_InfoTable[3] __attribute__ ((section(".Section_VDS_InfoTable")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_InfoTable_tst VDS_InfoTable[3] __attribute__ ((section(".Section_VDS_InfoTable","f=a")));
#else
   extern const rba_MemLay_InfoTable_tst VDS_InfoTable[3] __attribute__ ((asection(".Section_VDS_InfoTable","f=a")));
#endif

#if  defined(__arm__)
   extern const rba_MemLay_InfoTable_tst ASW1_InfoTable[2] __attribute__ ((section(".Section_ASW1_InfoTable")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_InfoTable_tst ASW1_InfoTable[2] __attribute__ ((section(".Section_ASW1_InfoTable","f=a")));
#else
   extern const rba_MemLay_InfoTable_tst ASW1_InfoTable[2] __attribute__ ((asection(".Section_ASW1_InfoTable","f=a")));
#endif

#if  defined(__arm__)
   extern const rba_MemLay_InfoTable_tst ASW2_InfoTable[2] __attribute__ ((section(".Section_ASW2_InfoTable")));
#elif defined (__TASKING__) 
 extern const rba_MemLay_InfoTable_tst ASW2_InfoTable[2] __attribute__ ((section(".Section_ASW2_InfoTable","f=a")));
#else
   extern const rba_MemLay_InfoTable_tst ASW2_InfoTable[2] __attribute__ ((asection(".Section_ASW2_InfoTable","f=a")));
#endif
#define RBA_MEMLAY_ETKS_OVERLAY_SIZE 0x10000uL
#define RBA_MEMLAY_ETKS_OVERLAY_START 0xBF000000uL
extern const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutArr_cas[1]; 
extern const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutDataArr_cas[1];  
#define RBA_MEMLAY_START_LINKCHAIN 0x80000020uL
#define RBA_MEMLAY_NUM_CSA_CPU0         0x46
extern rba_MemLay_CSA_tun rba_MemLay_CSA_CPU0_un[RBA_MEMLAY_NUM_CSA_CPU0]; 
#define RBA_MEMLAY_NUM_CSA_CPU1         0x3C
extern rba_MemLay_CSA_tun rba_MemLay_CSA_CPU1_un[RBA_MEMLAY_NUM_CSA_CPU1]; 
#define RBA_MEMLAY_NUM_CSA_CPU2         0x3C
extern rba_MemLay_CSA_tun rba_MemLay_CSA_CPU2_un[RBA_MEMLAY_NUM_CSA_CPU2]; 
#define RBA_MEMLAY_STACK_CPU0   2048
#define RBA_MEMLAY_STACK_CPU1   2048
#define RBA_MEMLAY_STACK_CPU2   2048
LOCAL_INLINE void rba_MemLay_RamSetInit_SW_Reset(void);
extern const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_SW_Reset_cas[6];
LOCAL_INLINE void rba_MemLay_RamSetInit_PorstRam(void);
extern const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_PorstRam_cas[1];
LOCAL_INLINE void rba_MemLay_RamCopyReIni(void);
extern const rba_MemLay_RamInit_tst rba_MemLay_RamCopyReIni_cas[10];
LOCAL_INLINE void rba_MemLay_RamSetReIni(void);
extern const rba_MemLay_RamSet_tst rba_MemLay_RamSetReIni_cas[10];
LOCAL_INLINE void rba_MemLay_RamCopyInitLoad(void);
extern const rba_MemLay_RamInit_tst rba_MemLay_RamCopyInitLoad_cas[17];
LOCAL_INLINE void rba_MemLay_RamSetInit_TmpRam(void);
extern const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_TmpRam_cas[1];
LOCAL_INLINE void rba_MemLay_RamSetInit_ProtRam(void);
extern const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_ProtRam_cas[11];

#include "rba_BswSrv.h" 

/* Function to RamInit fixed value */
/* Attention:  Function must be Inline because may used before CSA is active !!!*/
LOCAL_INLINE void rba_MemLay_RamSetInit_SW_Reset(void)
{
    uint32 cntr_u32;
    const rba_MemLay_RamSet_tst*         rba_MemLay_RamSet_pcst;

    rba_MemLay_RamSet_pcst = &rba_MemLay_RamSetInit_SW_Reset_cas[0];
    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamSetInit_SW_Reset_cas)/sizeof(rba_MemLay_RamSetInit_SW_Reset_cas[0])); cntr_u32++)
    {
        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */
        rba_BswSrv_MemSet64((void*)rba_MemLay_RamSet_pcst->adrDestination_pu32, rba_MemLay_RamSet_pcst->xPattern_u32, rba_MemLay_RamSet_pcst->nrData_u32);
        rba_MemLay_RamSet_pcst++;
    }
}

/* Function to RamInit fixed value */
/* Attention:  Function must be Inline because may used before CSA is active !!!*/
LOCAL_INLINE void rba_MemLay_RamSetInit_PorstRam(void)
{
    uint32 cntr_u32;
    const rba_MemLay_RamSet_tst*         rba_MemLay_RamSet_pcst;

    rba_MemLay_RamSet_pcst = &rba_MemLay_RamSetInit_PorstRam_cas[0];
    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamSetInit_PorstRam_cas)/sizeof(rba_MemLay_RamSetInit_PorstRam_cas[0])); cntr_u32++)
    {
        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */
        rba_BswSrv_MemSet64((void*)rba_MemLay_RamSet_pcst->adrDestination_pu32, rba_MemLay_RamSet_pcst->xPattern_u32, rba_MemLay_RamSet_pcst->nrData_u32);
        rba_MemLay_RamSet_pcst++;
    }
}

/* Function to RamInit variable value */
/* Attention:  Function must be Inline because may used before CSA is active !!!*/
LOCAL_INLINE void rba_MemLay_RamCopyReIni(void)
{
    uint32 cntr_u32;
    const rba_MemLay_RamInit_tst* rba_MemLay_RamInit_pcst;

    rba_MemLay_RamInit_pcst = &rba_MemLay_RamCopyReIni_cas[0];
    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamCopyReIni_cas)/sizeof(rba_MemLay_RamCopyReIni_cas[0])); cntr_u32++)
    {
        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */
        rba_BswSrv_MemCopy64((void*)rba_MemLay_RamInit_pcst->adrDestination_pu32, (void*)rba_MemLay_RamInit_pcst->adrSource_pu32, rba_MemLay_RamInit_pcst->nrData_u32);
        rba_MemLay_RamInit_pcst++;
    }
}

/* Function to RamInit fixed value */
/* Attention:  Function must be Inline because may used before CSA is active !!!*/
LOCAL_INLINE void rba_MemLay_RamSetReIni(void)
{
    uint32 cntr_u32;
    const rba_MemLay_RamSet_tst*         rba_MemLay_RamSet_pcst;

    rba_MemLay_RamSet_pcst = &rba_MemLay_RamSetReIni_cas[0];
    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamSetReIni_cas)/sizeof(rba_MemLay_RamSetReIni_cas[0])); cntr_u32++)
    {
        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */
        rba_BswSrv_MemSet64((void*)rba_MemLay_RamSet_pcst->adrDestination_pu32, rba_MemLay_RamSet_pcst->xPattern_u32, rba_MemLay_RamSet_pcst->nrData_u32);
        rba_MemLay_RamSet_pcst++;
    }
}

/* Function to RamInit variable value */
/* Attention:  Function must be Inline because may used before CSA is active !!!*/
LOCAL_INLINE void rba_MemLay_RamCopyInitLoad(void)
{
    uint32 cntr_u32;
    const rba_MemLay_RamInit_tst* rba_MemLay_RamInit_pcst;

    rba_MemLay_RamInit_pcst = &rba_MemLay_RamCopyInitLoad_cas[0];
    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamCopyInitLoad_cas)/sizeof(rba_MemLay_RamCopyInitLoad_cas[0])); cntr_u32++)
    {
        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */
        rba_BswSrv_MemCopy64((void*)rba_MemLay_RamInit_pcst->adrDestination_pu32, (void*)rba_MemLay_RamInit_pcst->adrSource_pu32, rba_MemLay_RamInit_pcst->nrData_u32);
        rba_MemLay_RamInit_pcst++;
    }
}

/* Function to RamInit fixed value */
/* Attention:  Function must be Inline because may used before CSA is active !!!*/
LOCAL_INLINE void rba_MemLay_RamSetInit_TmpRam(void)
{
    uint32 cntr_u32;
    const rba_MemLay_RamSet_tst*         rba_MemLay_RamSet_pcst;

    rba_MemLay_RamSet_pcst = &rba_MemLay_RamSetInit_TmpRam_cas[0];
    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamSetInit_TmpRam_cas)/sizeof(rba_MemLay_RamSetInit_TmpRam_cas[0])); cntr_u32++)
    {
        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */
        rba_BswSrv_MemSet64((void*)rba_MemLay_RamSet_pcst->adrDestination_pu32, rba_MemLay_RamSet_pcst->xPattern_u32, rba_MemLay_RamSet_pcst->nrData_u32);
        rba_MemLay_RamSet_pcst++;
    }
}

/* Function to RamInit fixed value */
/* Attention:  Function must be Inline because may used before CSA is active !!!*/
LOCAL_INLINE void rba_MemLay_RamSetInit_ProtRam(void)
{
    uint32 cntr_u32;
    const rba_MemLay_RamSet_tst*         rba_MemLay_RamSet_pcst;

    rba_MemLay_RamSet_pcst = &rba_MemLay_RamSetInit_ProtRam_cas[0];
    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamSetInit_ProtRam_cas)/sizeof(rba_MemLay_RamSetInit_ProtRam_cas[0])); cntr_u32++)
    {
        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */
        rba_BswSrv_MemSet64((void*)rba_MemLay_RamSet_pcst->adrDestination_pu32, rba_MemLay_RamSet_pcst->xPattern_u32, rba_MemLay_RamSet_pcst->nrData_u32);
        rba_MemLay_RamSet_pcst++;
    }
}



#endif
