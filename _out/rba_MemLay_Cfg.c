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

#include "rba_MemLay.h"
#include "rba_MemLay_Prv.h"
#include "rba_MemLay_Prv_Cfg.h"


/* MISRA RULE 8.8 VIOLATION: only local usage */
#if defined (__TASKING__) 
const  __attribute__ ((section(".Section_ASW1_InfoTable","f=a"))) uint32 rba_MemLay_SecEndASW1_cu32= 0x802FFFFFu;
#else 
const  __attribute__ ((asection(".Section_ASW1_InfoTable","f=a"))) uint32 rba_MemLay_SecEndASW1_cu32= 0x802FFFFFu;
#endif 
#if defined (__TASKING__) 
const  __attribute__ ((section(".Section_ASW0_InfoTable","f=a"))) uint32 rba_MemLay_SecEndASW0_cu32= 0x801FFFFFu;
#else 
const  __attribute__ ((asection(".Section_ASW0_InfoTable","f=a"))) uint32 rba_MemLay_SecEndASW0_cu32= 0x801FFFFFu;
#endif 
#if defined (__TASKING__) 
const  __attribute__ ((section(".Section_ASW2_InfoTable","f=a"))) uint32 rba_MemLay_SecEndASW2_cu32= 0x8005FFFFu;
#else 
const  __attribute__ ((asection(".Section_ASW2_InfoTable","f=a"))) uint32 rba_MemLay_SecEndASW2_cu32= 0x8005FFFFu;
#endif 
#if defined (__TASKING__) 
const  __attribute__ ((section(".Section_DS0_InfoTable","f=a"))) uint32 rba_MemLay_SecEndDS0_cu32= 0x803FFFFFu;
#else 
const  __attribute__ ((asection(".Section_DS0_InfoTable","f=a"))) uint32 rba_MemLay_SecEndDS0_cu32= 0x803FFFFFu;
#endif 
#if defined (__TASKING__) 
const  __attribute__ ((section(".Section_VDS_InfoTable","f=a"))) uint32 rba_MemLay_SecEndVDS_cu32= 0x8033FFFFu;
#else 
const  __attribute__ ((asection(".Section_VDS_InfoTable","f=a"))) uint32 rba_MemLay_SecEndVDS_cu32= 0x8033FFFFu;
#endif 
const uint32 rba_MemLay_ASW0_CycChk_cau32[1];
const uint32 rba_MemLay_DS0_CycChk_cau32[1];
/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW1_cst =
{
    RBA_MEMLAY_IB_VALID_COMP,              /* xReserve_u64 */
    RBA_MEMLAY_IB_VALID_COMP,              /* CompId_u64 */
    256,                                   /* SigLen_u32 */
    1024,                                  /* CertLen_u32 */
    RBA_MEMLAY_IB_DUMMY_SIGNATURE,         /* xSignatur_u8 */
    RBA_MEMLAY_IB_DUMMY_ZERTIFIKAT,        /* xZertifikat_u8 */
    RBA_MEMLAY_IB_PATTERN,                 /* CaVal0_u32 */
    0,                                     /* Fill_u32 */
};
const rba_MemLay_PrologASW1_cst_t rba_MemLay_PrologASW1_cst =
{
    {
        RBA_MEMLAY_IB_VALID_VAL,                                   /* xValidPattern_u32 */
        (uint32) 0x2000061u,                                       /* flgBlkID_u32 */
        (uint32) &rba_MemLay_EpilogASW1_cst.xReserve_u64,  /* adrPtEpilog_u32 */
        RBA_MEMLAY_IB_PATTERN,                                           /* adrNextInfoBlk_u32 */
        (uint32) &ASW1_InfoTable ,                                  /* adrInfoTab_u32 */
        1,                                            /* swtEpilogVariant_u8 */
        1,                                          /* stBlockInfo_u8 */
        (uint8)((sizeof(ASW1_InfoTable )/sizeof(rba_MemLay_InfoTable_tst))),                                            /* nrInfoTab_u8 */
        1,                                             /* nrCSEntries_u8 */
        RBA_MEMLAY_IB_PATTERN,                                     /* adrCompIDRef_u32 */
        RBA_MEMLAY_IB_VALID_COMP,                                  /* CompRef_u64 */
        RBA_MEMLAY_IB_INVALID_VAL,                                 /* xInvalidPat_u32 */
        (uint32) &rba_MemLay_EpilogASW1_cst.CompId_u64,    /* adrCompID_u32 */
        {0x30,0x30,0x4D,0x47,0x31,0x43,0x53,0x30,0x30,0x31,},                                              /* TTNr_u8 (SW-Typ-Teile-Nummer)  */
        (uint16) 0,                                    /* flgInfoBlk */
    },
    {
        {
            (uint32*) 0x80200100u,                     /* adrCSStart_pu32 */
#if defined (__TASKING__) 
            (uint32)(((uint8*) &rba_MemLay_EpilogASW1_cst.CaVal0_u32)-1u),                       /* adrCSEnd_u32 */
#else
            ((uint32) &rba_MemLay_EpilogASW1_cst.CaVal0_u32)-1,                       /* adrCSEnd_u32 */
#endif
            (uint16)0x09,            /* flgCSCalcTime_u16 */
            (uint8)   0x0,                     /* xReserve_u8 */
            (uint8) RBA_MEMLAY_CRC32,            /* idxCSAlgo_u8 */
            (uint32) &rba_MemLay_EpilogASW1_cst.CaVal0_u32        /* adrCSVal_u32 */
        },
    },
    0xAFAFAFAFu,
    0xAFAFAFAFu,
};
/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW0_cst =
{
    RBA_MEMLAY_IB_VALID_COMP,              /* xReserve_u64 */
    RBA_MEMLAY_IB_VALID_COMP,              /* CompId_u64 */
    256,                                   /* SigLen_u32 */
    1024,                                  /* CertLen_u32 */
    RBA_MEMLAY_IB_DUMMY_SIGNATURE,         /* xSignatur_u8 */
    RBA_MEMLAY_IB_DUMMY_ZERTIFIKAT,        /* xZertifikat_u8 */
    RBA_MEMLAY_IB_PATTERN,                 /* CaVal0_u32 */
    0,                                     /* Fill_u32 */
};
const rba_MemLay_PrologASW0_cst_t rba_MemLay_PrologASW0_cst =
{
    {
        RBA_MEMLAY_IB_VALID_VAL,                                   /* xValidPattern_u32 */
        (uint32) 0x2000060u,                                       /* flgBlkID_u32 */
        (uint32) &rba_MemLay_EpilogASW0_cst.xReserve_u64,  /* adrPtEpilog_u32 */
        RBA_MEMLAY_IB_PATTERN,                                           /* adrNextInfoBlk_u32 */
        (uint32) &ASW0_InfoTable,                                  /* adrInfoTab_u32 */
        1,                                            /* swtEpilogVariant_u8 */
        1,                                          /* stBlockInfo_u8 */
        (uint8)((sizeof(ASW0_InfoTable)/sizeof(rba_MemLay_InfoTable_tst))),                                            /* nrInfoTab_u8 */
        2,                                             /* nrCSEntries_u8 */
        RBA_MEMLAY_IB_PATTERN,                                     /* adrCompIDRef_u32 */
        RBA_MEMLAY_IB_VALID_COMP,                                  /* CompRef_u64 */
        RBA_MEMLAY_IB_INVALID_VAL,                                 /* xInvalidPat_u32 */
        (uint32) &rba_MemLay_EpilogASW0_cst.CompId_u64,    /* adrCompID_u32 */
        {0x30,0x30,0x4D,0x47,0x31,0x43,0x53,0x30,0x30,0x31,},                                              /* TTNr_u8 (SW-Typ-Teile-Nummer)  */
        (uint16) 0,                                    /* flgInfoBlk */
    },
    {
        {
            (uint32*) 0x80080100u,                     /* adrCSStart_pu32 */
#if defined (__TASKING__) 
            (uint32)(((uint8*) &rba_MemLay_EpilogASW0_cst.CaVal0_u32)-1u),                       /* adrCSEnd_u32 */
#else
            ((uint32) &rba_MemLay_EpilogASW0_cst.CaVal0_u32)-1,                       /* adrCSEnd_u32 */
#endif
            (uint16)0x09,            /* flgCSCalcTime_u16 */
            (uint8)   0x0,                     /* xReserve_u8 */
            (uint8) RBA_MEMLAY_CRC32,            /* idxCSAlgo_u8 */
            (uint32) &rba_MemLay_EpilogASW0_cst.CaVal0_u32        /* adrCSVal_u32 */
        },
        {
            __MONITOR_CODE_START,                     /* adrCSStart_pu32 */
            (uint32) __MONITOR_CODE_END,                       /* adrCSEnd_u32 */
            (uint16)4,            /* flgCSCalcTime_u16 */
            (uint8)   0x0,                     /* xReserve_u8 */
            (uint8) 2,            /* idxCSAlgo_u8 */
            (uint32) &rba_MemLay_ASW0_CycChk_cau32[0]        /* adrCSVal_u32 */
        },
    },
    0xAFAFAFAFu,
    0xAFAFAFAFu,
};
/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogASW2_cst =
{
    RBA_MEMLAY_IB_VALID_COMP,              /* xReserve_u64 */
    RBA_MEMLAY_IB_VALID_COMP,              /* CompId_u64 */
    256,                                   /* SigLen_u32 */
    1024,                                  /* CertLen_u32 */
    RBA_MEMLAY_IB_DUMMY_SIGNATURE,         /* xSignatur_u8 */
    RBA_MEMLAY_IB_DUMMY_ZERTIFIKAT,        /* xZertifikat_u8 */
    RBA_MEMLAY_IB_PATTERN,                 /* CaVal0_u32 */
    0,                                     /* Fill_u32 */
};
const rba_MemLay_PrologASW2_cst_t rba_MemLay_PrologASW2_cst =
{
    {
        RBA_MEMLAY_IB_VALID_VAL,                                   /* xValidPattern_u32 */
        (uint32) 0x2000062u,                                       /* flgBlkID_u32 */
        (uint32) &rba_MemLay_EpilogASW2_cst.xReserve_u64,  /* adrPtEpilog_u32 */
        RBA_MEMLAY_IB_PATTERN,                                           /* adrNextInfoBlk_u32 */
        (uint32) &ASW2_InfoTable ,                                  /* adrInfoTab_u32 */
        1,                                            /* swtEpilogVariant_u8 */
        2,                                          /* stBlockInfo_u8 */
        (uint8)((sizeof(ASW2_InfoTable )/sizeof(rba_MemLay_InfoTable_tst))),                                            /* nrInfoTab_u8 */
        1,                                             /* nrCSEntries_u8 */
        RBA_MEMLAY_IB_PATTERN,                                     /* adrCompIDRef_u32 */
        RBA_MEMLAY_IB_VALID_COMP,                                  /* CompRef_u64 */
        RBA_MEMLAY_IB_INVALID_VAL,                                 /* xInvalidPat_u32 */
        (uint32) &rba_MemLay_EpilogASW2_cst.CompId_u64,    /* adrCompID_u32 */
        {0x30,0x30,0x4D,0x47,0x31,0x43,0x53,0x30,0x30,0x31,},                                              /* TTNr_u8 (SW-Typ-Teile-Nummer)  */
        (uint16) 0,                                    /* flgInfoBlk */
    },
    {
        {
            (uint32*) 0x80038100u,                     /* adrCSStart_pu32 */
#if defined (__TASKING__) 
            (uint32)(((uint8*) &rba_MemLay_EpilogASW2_cst.CaVal0_u32)-1u),                       /* adrCSEnd_u32 */
#else
            ((uint32) &rba_MemLay_EpilogASW2_cst.CaVal0_u32)-1,                       /* adrCSEnd_u32 */
#endif
            (uint16)0x09,            /* flgCSCalcTime_u16 */
            (uint8)   0x0,                     /* xReserve_u8 */
            (uint8) RBA_MEMLAY_CRC32,            /* idxCSAlgo_u8 */
            (uint32) &rba_MemLay_EpilogASW2_cst.CaVal0_u32        /* adrCSVal_u32 */
        },
    },
    0xAFAFAFAFu,
    0xAFAFAFAFu,
};
/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogDS0_cst =
{
    RBA_MEMLAY_IB_VALID_COMP,              /* xReserve_u64 */
    RBA_MEMLAY_IB_VALID_COMP,              /* CompId_u64 */
    256,                                   /* SigLen_u32 */
    1024,                                  /* CertLen_u32 */
    RBA_MEMLAY_IB_DUMMY_SIGNATURE,         /* xSignatur_u8 */
    RBA_MEMLAY_IB_DUMMY_ZERTIFIKAT,        /* xZertifikat_u8 */
    RBA_MEMLAY_IB_PATTERN,                 /* CaVal0_u32 */
    0,                                     /* Fill_u32 */
};
const rba_MemLay_PrologDS0_cst_t rba_MemLay_PrologDS0_cst =
{
    {
        RBA_MEMLAY_IB_VALID_VAL,                                   /* xValidPattern_u32 */
        (uint32) 0x2000070u,                                       /* flgBlkID_u32 */
        (uint32) &rba_MemLay_EpilogDS0_cst.xReserve_u64,  /* adrPtEpilog_u32 */
        RBA_MEMLAY_IB_PATTERN,                                           /* adrNextInfoBlk_u32 */
        (uint32) &DS0_InfoTable,                                  /* adrInfoTab_u32 */
        1,                                            /* swtEpilogVariant_u8 */
        2,                                          /* stBlockInfo_u8 */
        (uint8)((sizeof(DS0_InfoTable)/sizeof(rba_MemLay_InfoTable_tst))),                                            /* nrInfoTab_u8 */
        2,                                             /* nrCSEntries_u8 */
        RBA_MEMLAY_IB_PATTERN,                                     /* adrCompIDRef_u32 */
        RBA_MEMLAY_IB_VALID_COMP,                                  /* CompRef_u64 */
        RBA_MEMLAY_IB_INVALID_VAL,                                 /* xInvalidPat_u32 */
        (uint32) &rba_MemLay_EpilogDS0_cst.CompId_u64,    /* adrCompID_u32 */
        {0x30,0x30,0x4D,0x47,0x31,0x43,0x53,0x30,0x30,0x31,},                                              /* TTNr_u8 (SW-Typ-Teile-Nummer)  */
        (uint16) 0,                                    /* flgInfoBlk */
    },
    {
        {
            (uint32*) 0x80340100u,                     /* adrCSStart_pu32 */
#if defined (__TASKING__) 
            (uint32)(((uint8*) &rba_MemLay_EpilogDS0_cst.CaVal0_u32)-1u),                       /* adrCSEnd_u32 */
#else
            ((uint32) &rba_MemLay_EpilogDS0_cst.CaVal0_u32)-1,                       /* adrCSEnd_u32 */
#endif
            (uint16)0x09,            /* flgCSCalcTime_u16 */
            (uint8)   0x0,                     /* xReserve_u8 */
            (uint8) RBA_MEMLAY_CRC32,            /* idxCSAlgo_u8 */
            (uint32) &rba_MemLay_EpilogDS0_cst.CaVal0_u32        /* adrCSVal_u32 */
        },
        {
            __MO_DATACYCLICCHECK_START,                     /* adrCSStart_pu32 */
            (uint32) __MO_DATACYCLICCHECK_END,                       /* adrCSEnd_u32 */
            (uint16)4,            /* flgCSCalcTime_u16 */
            (uint8)   0x0,                     /* xReserve_u8 */
            (uint8) 2,            /* idxCSAlgo_u8 */
            (uint32) &rba_MemLay_DS0_CycChk_cau32[0]        /* adrCSVal_u32 */
        },
    },
    0xAFAFAFAFu,
    0xAFAFAFAFu,
};
/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogVDS_cst =
{
    RBA_MEMLAY_IB_VALID_COMP,              /* xReserve_u64 */
    RBA_MEMLAY_IB_VALID_COMP,              /* CompId_u64 */
    256,                                   /* SigLen_u32 */
    1024,                                  /* CertLen_u32 */
    RBA_MEMLAY_IB_DUMMY_SIGNATURE,         /* xSignatur_u8 */
    RBA_MEMLAY_IB_DUMMY_ZERTIFIKAT,        /* xZertifikat_u8 */
    RBA_MEMLAY_IB_PATTERN,                 /* CaVal0_u32 */
    0,                                     /* Fill_u32 */
};
const rba_MemLay_PrologVDS_cst_t rba_MemLay_PrologVDS_cst =
{
    {
        RBA_MEMLAY_IB_VALID_VAL,                                   /* xValidPattern_u32 */
        (uint32) 0x2000080u,                                       /* flgBlkID_u32 */
        (uint32) &rba_MemLay_EpilogVDS_cst.xReserve_u64,  /* adrPtEpilog_u32 */
        RBA_MEMLAY_IB_PATTERN,                                           /* adrNextInfoBlk_u32 */
        (uint32) &VDS_InfoTable,                                  /* adrInfoTab_u32 */
        1,                                            /* swtEpilogVariant_u8 */
        2,                                          /* stBlockInfo_u8 */
        (uint8)((sizeof(VDS_InfoTable)/sizeof(rba_MemLay_InfoTable_tst))),                                            /* nrInfoTab_u8 */
        1,                                             /* nrCSEntries_u8 */
        RBA_MEMLAY_IB_PATTERN,                                     /* adrCompIDRef_u32 */
        RBA_MEMLAY_IB_VALID_COMP,                                  /* CompRef_u64 */
        RBA_MEMLAY_IB_INVALID_VAL,                                 /* xInvalidPat_u32 */
        (uint32) &rba_MemLay_EpilogVDS_cst.CompId_u64,    /* adrCompID_u32 */
        {0x30,0x30,0x4D,0x47,0x31,0x43,0x53,0x30,0x30,0x31,},                                              /* TTNr_u8 (SW-Typ-Teile-Nummer)  */
        (uint16) 0,                                    /* flgInfoBlk */
    },
    {
        {
            (uint32*) 0x80300100u,                     /* adrCSStart_pu32 */
#if defined (__TASKING__) 
            (uint32)(((uint8*) &rba_MemLay_EpilogVDS_cst.CaVal0_u32)-1u),                       /* adrCSEnd_u32 */
#else
            ((uint32) &rba_MemLay_EpilogVDS_cst.CaVal0_u32)-1,                       /* adrCSEnd_u32 */
#endif
            (uint16)0x09,            /* flgCSCalcTime_u16 */
            (uint8)   0x0,                     /* xReserve_u8 */
            (uint8) RBA_MEMLAY_CRC32,            /* idxCSAlgo_u8 */
            (uint32) &rba_MemLay_EpilogVDS_cst.CaVal0_u32        /* adrCSVal_u32 */
        },
    },
    0xAFAFAFAFu,
    0xAFAFAFAFu,
};

/* MISRA RULE 11.3 VIOLATION: cast needed */
const rba_MemLay_InfoTable_tst ASW0_InfoTable[] =
{
    {(uint16) 0x0086,(uint16)4,(uint16)7,(uint16) 0,(void*)(uint32) &(rba_MemLay_GetVersionInfo)},
    {(uint16) 0x008A,(uint16)4,(uint16)5,(uint16) 0,(void*)(uint32) &(rba_MemLay_SecEndASW0_cu32)},
    {(uint16) 0x0002,(uint16)4,(uint16)7,(uint16) 0,(void*)(uint32) &(Core0_main)},
};

/* MISRA RULE 11.3 VIOLATION: cast needed */
const rba_MemLay_InfoTable_tst DS0_InfoTable[] =
{
    {(uint16) 0x0086,(uint16)4,(uint16)7,(uint16) 0,(void*)(uint32) &(rba_MemLay_GetVersionInfo)},
    {(uint16) 0x008A,(uint16)4,(uint16)5,(uint16) 0,(void*)(uint32) &(rba_MemLay_SecEndDS0_cu32)},
};

/* MISRA RULE 11.3 VIOLATION: cast needed */
const rba_MemLay_InfoTable_tst VDS_InfoTable[] =
{
    {(uint16) 0x0086,(uint16)4,(uint16)7,(uint16) 0,(void*)(uint32) &(rba_MemLay_GetVersionInfo)},
    {(uint16) 0x008A,(uint16)4,(uint16)5,(uint16) 0,(void*)(uint32) &(rba_MemLay_SecEndVDS_cu32)},
    {(uint16) 0x30,(uint16)37,(uint16)8,(uint16) 0,(void*)(uint32) &(rba_Dme_VariantInfoBlock_cst)},
};

/* MISRA RULE 11.3 VIOLATION: cast needed */
const rba_MemLay_InfoTable_tst ASW1_InfoTable[] =
{
    {(uint16) 0x0086,(uint16)4,(uint16)7,(uint16) 0,(void*)(uint32) &(rba_MemLay_GetVersionInfo)},
    {(uint16) 0x008A,(uint16)4,(uint16)5,(uint16) 0,(void*)(uint32) &(rba_MemLay_SecEndASW1_cu32)},
};

/* MISRA RULE 11.3 VIOLATION: cast needed */
const rba_MemLay_InfoTable_tst ASW2_InfoTable[] =
{
    {(uint16) 0x0086,(uint16)4,(uint16)7,(uint16) 0,(void*)(uint32) &(rba_MemLay_GetVersionInfo)},
    {(uint16) 0x008A,(uint16)4,(uint16)5,(uint16) 0,(void*)(uint32) &(rba_MemLay_SecEndASW2_cu32)},
};
const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutArr_cas[] = 
{
    {0x80000000u, 0x807FFFFFu},
};
const rba_MemLay_LayOutArr_tst rba_MemLay_LayOutDataArr_cas[] = 
{
    {0x80340000u, 0x803FFFFFu},
};
#if defined (__TASKING__) 
rba_MemLay_CSA_tun rba_MemLay_CSA_CPU0_un[RBA_MEMLAY_NUM_CSA_CPU0]   __attribute__ ((section(".userCSA_CPU0_a64")));
#else
rba_MemLay_CSA_tun rba_MemLay_CSA_CPU0_un[RBA_MEMLAY_NUM_CSA_CPU0]   __attribute__ ((asection(".userCSA_CPU0_a64")));
#endif
#if defined (__TASKING__) 
rba_MemLay_CSA_tun rba_MemLay_CSA_CPU1_un[RBA_MEMLAY_NUM_CSA_CPU1]   __attribute__ ((section(".userCSA_CPU1_a64")));
#else
rba_MemLay_CSA_tun rba_MemLay_CSA_CPU1_un[RBA_MEMLAY_NUM_CSA_CPU1]   __attribute__ ((asection(".userCSA_CPU1_a64")));
#endif
#if defined (__TASKING__) 
rba_MemLay_CSA_tun rba_MemLay_CSA_CPU2_un[RBA_MEMLAY_NUM_CSA_CPU2]   __attribute__ ((section(".userCSA_CPU2_a64")));
#else
rba_MemLay_CSA_tun rba_MemLay_CSA_CPU2_un[RBA_MEMLAY_NUM_CSA_CPU2]   __attribute__ ((asection(".userCSA_CPU2_a64")));
#endif

/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_SW_Reset_cas[] =
{
     {__SYSRAM_START,  0,  (uint32)__SYSRAM_SIZE  },
    {__PRAM0_START,  0,  (uint32)__PRAM0_SIZE  },
    {__PRAM1_START,  0,  (uint32)__PRAM1_SIZE  },
    {__PRAM2_START,  0,  (uint32)__PRAM2_SIZE  },
    {__RAM2_START,  0,  (uint32)__RAM2_SIZE  },
    {__RAM1_START,  0,  (uint32)__RAM1_SIZE  },
};

/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_PorstRam_cas[] =
{
     {__RAM_PORST_CLRD_START,  0,  (uint32)__PORSTRAM_SIZE  },
};

/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_RamInit_tst rba_MemLay_RamCopyReIni_cas[] =
{
    {__INITVAR0_SDATA_START,  __INITVAR0_SDATA_FLASH_START,  (uint32)__INITVAR_SDATA_REINI_VAR0_SIZE  },
    {__INITVAR1_SDATA_START,  __INITVAR1_SDATA_FLASH_START,  (uint32)__INITVAR_SDATA_REINI_VAR1_SIZE  },
    {__INITVAR2_SDATA_START,  __INITVAR2_SDATA_FLASH_START,  (uint32)__INITVAR_SDATA_REINI_VAR2_SIZE  },
    {__INITVAR0_DATA_START,  __INITVAR0_DATA_FLASH_START,  (uint32)__INITVAR0_DATA_REINI_VAR0_SIZE  },
    {__INITVAR1_DATA_START,  __INITVAR1_DATA_FLASH_START,  (uint32)__INITVAR1_DATA_REINI_VAR1_SIZE  },
    {__INITVAR2_DATA_START,  __INITVAR2_DATA_FLASH_START,  (uint32)__INITVAR2_DATA_REINI_VAR2_SIZE  },
    {__INITVARSYS_DATA_START,  __INITVARSYS_DATA_FLASH_START,  (uint32)__INITVARSYS_DATA_REINI_VARSYS_SIZE  },
    {__INITVAR0_ZDATA_START,  __INITVAR0_ZDATA_FLASH_START,  (uint32)__INITVAR_ZDATA_REINI_VAR0_SIZE  },
    {__INITVAR1_ZDATA_START,  __INITVAR1_ZDATA_FLASH_START,  (uint32)__INITVAR_ZDATA_REINI_VAR1_SIZE  },
    {__INITVAR2_ZDATA_START,  __INITVAR2_ZDATA_FLASH_START,  (uint32)__INITVAR_ZDATA_REINI_VAR2_SIZE  },
};

/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_RamSet_tst rba_MemLay_RamSetReIni_cas[] =
{
     {__REINI_SBSS_VAR0_START,  0,  (uint32)__REINI_SBSS_VAR0_SIZE  },
    {__REINI_BSS_VAR0_START,  0,  (uint32)__REINI_BSS_VAR0_SIZE  },
    {__REINI_SBSS_VAR1_START,  0,  (uint32)__REINI_SBSS_VAR1_SIZE  },
    {__REINI_BSS_VAR1_START,  0,  (uint32)__REINI_BSS_VAR1_SIZE  },
    {__REINI_SBSS_VAR2_START,  0,  (uint32)__REINI_SBSS_VAR2_SIZE  },
    {__REINI_BSS_VAR2_START,  0,  (uint32)__REINI_BSS_VAR2_SIZE  },
    {__REINI_BSS_VARSYS_START,  0,  (uint32)__REINI_BSS_VARSYS_SIZE  },
    {__REINI_ZBSS_VAR0_START,  0,  (uint32)__REINI_ZBSS_VAR0_SIZE  },
    {__REINI_ZBSS_VAR1_START,  0,  (uint32)__REINI_ZBSS_VAR1_SIZE  },
    {__REINI_ZBSS_VAR2_START,  0,  (uint32)__REINI_ZBSS_VAR2_SIZE  },
};

/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_RamInit_tst rba_MemLay_RamCopyInitLoad_cas[] =
{
    {__INITVAR0_SDATA_START,  __INITVAR0_SDATA_FLASH_START,  (uint32)__INITVAR0_SDATA_SIZE  },
    {__INITVAR1_SDATA_START,  __INITVAR1_SDATA_FLASH_START,  (uint32)__INITVAR1_SDATA_SIZE  },
    {__INITVAR2_SDATA_START,  __INITVAR2_SDATA_FLASH_START,  (uint32)__INITVAR2_SDATA_SIZE  },
    {__INITVAR0_DATA_START,  __INITVAR0_DATA_FLASH_START,  (uint32)__INITVAR0_DATA_SIZE  },
    {__INITVARSYS_DATA_START,  __INITVARSYS_DATA_FLASH_START,  (uint32)__INITVARSYS_DATA_SIZE  },
    {__INITVAR1_DATA_START,  __INITVAR1_DATA_FLASH_START,  (uint32)__INITVAR1_DATA_SIZE  },
    {__INITVAR2_DATA_START,  __INITVAR2_DATA_FLASH_START,  (uint32)__INITVAR2_DATA_SIZE  },
    {__INITVAR0_ZDATA_START,  __INITVAR0_ZDATA_FLASH_START,  (uint32)__INITVAR0_ZDATA_SIZE  },
    {__INITVAR1_ZDATA_START,  __INITVAR1_ZDATA_FLASH_START,  (uint32)__INITVAR1_ZDATA_SIZE  },
    {__INITVAR2_ZDATA_START,  __INITVAR2_ZDATA_FLASH_START,  (uint32)__INITVAR2_ZDATA_SIZE  },
    {__PRAM_FNC_0_START,  __PRAM_FNC_0_FLASH_START,  (uint32)__PRAM_FNC_0_SIZE  },
    {__PRAM0_START,  __PRAM_FNC_ALL_FLASH_START,  (uint32)__PRAM_FNC_ALL_SIZE  },
    {__PRAM1_START,  __PRAM_FNC_ALL_FLASH_START,  (uint32)__PRAM_FNC_ALL_SIZE  },
    {__PRAM2_START,  __PRAM_FNC_ALL_FLASH_START,  (uint32)__PRAM_FNC_ALL_SIZE  },
    {__PRAM_FNC_1_START,  __PRAM_FNC_1_FLASH_START,  (uint32)__PRAM_FNC_1_SIZE  },
    {__PRAM_FNC_2_START,  __PRAM_FNC_2_FLASH_START,  (uint32)__PRAM_FNC_2_SIZE  },
    {__DMA_INIT_BUFFER_START,  __INITDMA_DATA_FLASH_START,  (uint32)__INITDMA_DATA_SIZE  },
};

/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_TmpRam_cas[] =
{
     {__RAM0_START,  0,  (uint32)__RAM0_SIZE  },
};

/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
const rba_MemLay_RamSet_tst rba_MemLay_RamSetInit_ProtRam_cas[] =
{
     {__PROTSYSRAM_START,  0,  (uint32)__PROTSYSRAM_SIZE  },
    {__PROTRAM0_START,  0,  (uint32)__PROTRAM0_SIZE  },
    {__PROTRAM1_START,  0,  (uint32)__PROTRAM1_SIZE  },
    {__PROTRAM2_START,  0,  (uint32)__PROTRAM2_SIZE  },
    {__PRAM0_FREE_START,  0,  (uint32)__PRAM0_FREE_SIZE  },
    {__PRAM1_FREE_START,  0,  (uint32)__PRAM1_FREE_SIZE  },
    {__PRAM2_FREE_START,  0,  (uint32)__PRAM2_FREE_SIZE  },
    {__SYSRAM_FREE_START,  0,  (uint32)__SYSRAM_FREE_SIZE  },
    {__RAM0_FREE_START,  0,  (uint32)__RAM0_FREE_SIZE  },
    {__RAM1_FREE_START,  0,  (uint32)__RAM1_FREE_SIZE  },
    {__RAM2_FREE_START,  0,  (uint32)__RAM2_FREE_SIZE  },
};
