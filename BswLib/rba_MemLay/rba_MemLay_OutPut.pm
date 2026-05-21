#<RBHead>
#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************
#</RBHead>

####################################################################################################
# Script for generating configuration files
#
# Author: CDG-SMT/ESA Witowski
####################################################################################################
package rba_MemLay_OutPut_Process;


use strict;


sub Out_CFGEXP_LINK_OFFSET{
    return (
                       "    <CFGEXP_LINK_OFFSET>\n"
                      ."      <CFGEXP_START>REPLACE_START</CFGEXP_START>\n"
                      ."      <CFGEXP_END>REPLACE_END</CFGEXP_END>\n"
                      ."      <CFGEXP_MAP>REPLACE_MAP</CFGEXP_MAP>\n"
                      ."    </CFGEXP_LINK_OFFSET>\n"
                      )
}

sub Out_CFGEXP_MEMLINK {
    return(
                       "    <CFGEXP_MEMLINK>\n"
                      ."      <CFGEXP_IBNAME>REPLACE_IBNAME</CFGEXP_IBNAME>\n"
                      ."      <CFGEXP_IBNEXT>REPLACE_IBNEXT</CFGEXP_IBNEXT>\n"
                      ."    </CFGEXP_MEMLINK>\n"
                      )
}

sub Out_CFGEXP_MEMCOMP{
    return(
                       "    <CFGEXP_COMPABILITY>\n"
                      ."      <CFGEXP_CSNAME>REPLACE_CSNAME</CFGEXP_CSNAME>\n"
                      ."      <CFGEXP_DEPENDENCY>REPLACE_DEPENDENCY</CFGEXP_DEPENDENCY>\n"
                      ."    </CFGEXP_COMPABILITY>\n"
                      )
}

sub Out_C_Typedef_IB{
    return(          "\ntypedef struct\n"
                    . "{\n"
                    . "    rba_MemLay_IB_InfoBlk_tst        rba_MemLay_InfoBlock_cst;\n"
                    . "    rba_MemLay_IB_CSBlkTab_tst       rba_MemLay_InfoCSTab_cst[Replace_CsNum];\n"
                    . "    uint32 CS1;\n"
                    . "    uint32 CS2;\n"
                    . "}   rba_MemLay_PrologReplace_Name_cst_t;  \n"
                    . "\n"
					. "#if  defined(__arm__) \n"
                    . "    extern const rba_MemLay_PrologReplace_Name_cst_t rba_MemLay_PrologReplace_Name_cst  __attribute__ ((section(\".Replace_Name_prolog\")));\n"
                    .  "#elif defined (__TASKING__) \n"
				    .  " extern const rba_MemLay_PrologReplace_Name_cst_t rba_MemLay_PrologReplace_Name_cst  __attribute__ ((section(\".Replace_Name_prolog\",\"f=a\")));\n"                                          
                    . "#else \n"
                    . "    extern const rba_MemLay_PrologReplace_Name_cst_t rba_MemLay_PrologReplace_Name_cst  __attribute__ ((asection(\".Replace_Name_prolog\",\"f=a\")));\n"
                    . "#endif \n"
	)
}

sub Out_C_Basis_IB{
    return(          "const rba_MemLay_PrologReplace_Name_cst_t rba_MemLay_PrologReplace_Name_cst =\n"
                    . "{\n"
                    . "    {\n"
                    . "        RBA_MEMLAY_IB_VALID_VAL,                                   /* xValidPattern_u32 */\n"
                    . "        (uint32) Replace_Id,                                       /* flgBlkID_u32 */\n"
                    . "        (uint32) &rba_MemLay_EpilogReplace_Name_cst.xReserve_u64,  /* adrPtEpilog_u32 */\n"
                    . "        Replace_NextPtr,                                           /* adrNextInfoBlk_u32 */\n"
                    . "        (uint32) Replace_InfoTab,                                  /* adrInfoTab_u32 */\n"
                    . "        Replace_EpiVar,                                            /* swtEpilogVariant_u8 */\n"
                    . "        Replace_BlockInf,                                          /* stBlockInfo_u8 */\n"
                    . "        (uint8)(Replace_NumTab),                                            /* nrInfoTab_u8 */\n"
                    . "        Replace_CsNum,                                             /* nrCSEntries_u8 */\n"
                    . "        RBA_MEMLAY_IB_PATTERN,                                     /* adrCompIDRef_u32 */\n"
                    . "        RBA_MEMLAY_IB_VALID_COMP,                                  /* CompRef_u64 */\n"
                    . "        RBA_MEMLAY_IB_INVALID_VAL,                                 /* xInvalidPat_u32 */\n"
                    . "        (uint32) &rba_MemLay_EpilogReplace_Name_cst.CompId_u64,    /* adrCompID_u32 */\n"
                    . "        Replace_TTNr,                                              /* TTNr_u8 (SW-Typ-Teile-Nummer)  */\n"
                    . "        (uint16) Replace_Flags,                                    /* flgInfoBlk */\n"
                    . "    },\n"
            )
}

sub Out_C_CheckSum_IB{
    return(              "        {\n"
                    . "            Replace_Start,                     /* adrCSStart_pu32 */\n"
                    . "            Replace_End,                       /* adrCSEnd_u32 */\n"
                    . "            (uint16)Replace_CsFlag,            /* flgCSCalcTime_u16 */\n"
                    . "            (uint8)   0x0,                     /* xReserve_u8 */\n"
                    . "            (uint8) Replace_CsAlgo,            /* idxCSAlgo_u8 */\n"
                    . "            (uint32) &Replace_CsAddress        /* adrCSVal_u32 */\n"
                    . "        },\n"
            )
}
sub Out_C_CheckSum_IB_SC0{
    return(              "        {\n"
                    . "            Replace_Start,                     /* adrCSStart_pu32 */\n"
                    . "#if defined (__TASKING__) \n"
                    . "            Replace_End_Tasking,                       /* adrCSEnd_u32 */\n"
                    . "#else\n"
                    . "            Replace_End,                       /* adrCSEnd_u32 */\n"
                    . "#endif\n"
                    . "            (uint16)Replace_CsFlag,            /* flgCSCalcTime_u16 */\n"
                    . "            (uint8)   0x0,                     /* xReserve_u8 */\n"
                    . "            (uint8) Replace_CsAlgo,            /* idxCSAlgo_u8 */\n"
                    . "            (uint32) &Replace_CsAddress        /* adrCSVal_u32 */\n"
                    . "        },\n"
            )
}


sub Out_C_Prolog{
    return(              "/* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */\n"
                        . "const rba_MemLay_IB_Epilog_tst  rba_MemLay_EpilogReplace_Name_cst =\n"
                        . "{\n"
                        . "    RBA_MEMLAY_IB_VALID_COMP,              /* xReserve_u64 */\n"
                        . "    RBA_MEMLAY_IB_VALID_COMP,              /* CompId_u64 */\n"
                        . "    256,                                   /* SigLen_u32 */\n"
                        . "    1024,                                  /* CertLen_u32 */\n"
                        . "    RBA_MEMLAY_IB_DUMMY_SIGNATURE,         /* xSignatur_u8 */\n"
                        . "    RBA_MEMLAY_IB_DUMMY_ZERTIFIKAT,        /* xZertifikat_u8 */\n"
                        . "    RBA_MEMLAY_IB_PATTERN,                 /* CaVal0_u32 */\n"
                        . "    0,                                     /* Fill_u32 */\n"
                        . "};\n"
            )
}

sub Out_RamInitCopy{
    return(                 "/* Function to RamInit variable value */\n"
                        ."/* Attention:  Function must be Inline because may used before CSA is active !!!*/\n"
                        ."LOCAL_INLINE void rba_MemLay_RamCopyReplace_Name(void)\n"
                        . "{\n"
                        . "    uint32 cntr_u32;\n"
                        . "    const rba_MemLay_RamInit_tst* rba_MemLay_RamInit_pcst;\n\n"
                        . "    rba_MemLay_RamInit_pcst = &rba_MemLay_RamCopyReplace_Name_cas[0];\n"
                        . "    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamCopyReplace_Name_cas)/sizeof(rba_MemLay_RamCopyReplace_Name_cas[0])); cntr_u32++)\n"
                        . "    {\n"
                        . "        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */\n"
                        . "        rba_BswSrv_MemCopy64((void*)rba_MemLay_RamInit_pcst->adrDestination_pu32, (void*)rba_MemLay_RamInit_pcst->adrSource_pu32, rba_MemLay_RamInit_pcst->nrData_u32);\n"
                        . "        rba_MemLay_RamInit_pcst++;\n"
                        . "    }\n"
                        . "}\n\n"
            )
}

sub Out_RamInitSet{
    return(                "/* Function to RamInit fixed value */\n"
                        ."/* Attention:  Function must be Inline because may used before CSA is active !!!*/\n"
                        ."LOCAL_INLINE void rba_MemLay_RamSetReplace_Name(void)\n"
                        . "{\n"
                        . "    uint32 cntr_u32;\n"
                        . "    const rba_MemLay_RamSet_tst*         rba_MemLay_RamSet_pcst;\n\n"
                        . "    rba_MemLay_RamSet_pcst = &rba_MemLay_RamSetReplace_Name_cas[0];\n"
                        . "    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_RamSetReplace_Name_cas)/sizeof(rba_MemLay_RamSetReplace_Name_cas[0])); cntr_u32++)\n"
                        . "    {\n"
                        . "        /* MR12 RULE 11.5 VIOLATION: void ponter is needed */\n"
                        . "        rba_BswSrv_MemSet64((void*)rba_MemLay_RamSet_pcst->adrDestination_pu32, rba_MemLay_RamSet_pcst->xPattern_u32, rba_MemLay_RamSet_pcst->nrData_u32);\n"
                        . "        rba_MemLay_RamSet_pcst++;\n"
                        . "    }\n"
                        . "}\n\n"
            )
}

sub Out_InfoBlock_Epilog_V1{
return("\n"
       ."/* Define an epilog */\n"
       ."/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */\n"
       ."typedef struct\n"
       ."{\n"
       ."    rba_MemLay_uint64_t xReserve_u64;           /* xReserve_u64 */\n"
       ."    rba_MemLay_uint64_t CompId_u64;             /* CompId_u64 */\n"
       ."    uint32 SigLen_u32;                          /* Signature length */\n"
       ."    uint32 CertLen_u32;                         /* Certificate length  */\n"
       ."    uint8  xSignatur_u8[256];                   /* Signatur */\n"
       ."    uint8  xZertifikat_u8[1024];                /* Zertifikat */\n"
       ."    uint32 CaVal0_u32;                          /* CsVal0 */\n"
       ."/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */\n"
       ."    uint32 Fill_u32;                            /* Fill to 0x520 */\n"
       ."}rba_MemLay_IB_Epilog_tst;\n\n"
       )
}

sub Out_InfoBlock_CheckData{
return("\n"
       ."/* Define a type for checksum-data */\n"
       ."/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */\n"
."typedef struct\n"
."{\n"
."    uint32*         adrCSStart_pu32;                   /* adrCSStart_pu32 */\n"
."    uint32          adrCSEnd_u32;                      /* adrCSEnd_u32 */\n"
."    uint16          flgCSCalcTime_u16;                 /* Checksum block flags */\n"
."    uint8           xReserve_u8;                       /* xReserve_u8 */\n"
."    uint8           idxCSAlgo_u8;                      /* idxCSAlgo_u8 */\n"
."    uint32          adrCSVal_u32;                      /* adrCSVal_u32 */\n"
."/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */\n"
."} rba_MemLay_IB_CSBlkTab_tst;\n\n"
       )
}

sub Out_InfoBlock_BasisBlock{
return("\n"
       ."/* define a type for info-block */\n"
       ."/* <<<< TSWCOM_CHECK_START >>>> (Do not remove this comment) */\n"
."typedef struct\n"
."{\n"
."    uint32          xValidPattern_u32[64];             /* xValidPattern */\n"
."    uint32          flgBlkID_u32;                      /* dBlkID */\n"
."    uint32          adrPtEpilog_u32;                   /* adPtEpilog */\n"
."    uint32          adrNextInfoBlk_u32;                /* adNextInfoBlk */\n"
."    uint32          adrInfoTab_u32;                    /* Address of the info-table  */\n"
."    uint8           swtEpilogVariant_u8;               /* Variant of Epilog  */\n"
."    uint8           stBlockInfo_u8;                    /* Flag0 set=check block during RTTD */\n"
."    uint8           nrInfoTab_u8;                      /* Number of entries in infotable  */\n"
."    uint8           nrCSEntries_u8;                    /* nrCSEntries_u8 */\n"
."    uint32          adrCompIDRef_u32;                  /* adBlkIDRef */\n"
."    rba_MemLay_uint64_t  CompRef_u64;                  /* xCompRef */\n"
."    uint32          xInvalidPat_u32[8];                /* xInvalidPat */\n"
."    uint32          adrCompID_u32;                     /* adrCompID_u32 */\n"
."    uint8           TTNr_u8[10];                       /* 10 Byte SW-Typ-Teile-Nummer in ASCII */\n"
."    uint16          flgInfoBlk;                        /* Info block Flags */\n"
."/* <<<< TSWCOM_CHECK_END >>>> (Do not remove this comment) */\n"
."}  rba_MemLay_IB_InfoBlk_tst;\n\n"
       )
}

sub SectionIds {

        my @SectionDef = (
         # ID           MEMTYPE        32Bit Address     size
         {NAME=>"RBA_MEMLAY_IB_BOOTCTRL_SUBID",    ID=>0x10, COMMENT=>"/* Info Block Startup Block ID                  */"},
         {NAME=>"RBA_MEMLAY_IB_ECUSECUSRV0_SUBID", ID=>0x20, COMMENT=>"/* Info Block ECU Security Services Block #0 ID */"},
         {NAME=>"RBA_MEMLAY_IB_ECUSECUSRV1_SUBID", ID=>0x21, COMMENT=>"/* Info Block ECU Security Services Block #1 ID */"},
         {NAME=>"RBA_MEMLAY_IB_ECUSECUSRV2_SUBID", ID=>0x22, COMMENT=>"/* Info Block ECU Security Services Block #2 ID */"},
         {NAME=>"RBA_MEMLAY_IB_HSM0_SUBID",        ID=>0x30, COMMENT=>"/* Info Block HSM0 ID                           */"},
         {NAME=>"RBA_MEMLAY_IB_HSM1_SUBID",        ID=>0x31, COMMENT=>"/* Info Block HSM1 ID                           */"},
         {NAME=>"RBA_MEMLAY_IB_HSM2_SUBID",        ID=>0x32, COMMENT=>"/* Info Block HSM2 ID                           */"},
         {NAME=>"RBA_MEMLAY_IB_CTP_SUBID",         ID=>0x40, COMMENT=>"/* Info Block Customer Tuning protection ID     */"},
         {NAME=>"RBA_MEMLAY_IB_CB0_SUBID",         ID=>0x50, COMMENT=>"/* Info Block customer Block #0 ID              */"},
         {NAME=>"RBA_MEMLAY_IB_CB1_SUBID",         ID=>0x51, COMMENT=>"/* Info Block customer Block #1 ID              */"},
         {NAME=>"RBA_MEMLAY_IB_ASW0_SUBID",        ID=>0x60, COMMENT=>"/* Info Block Application software #0 ID        */"},
         {NAME=>"RBA_MEMLAY_IB_ASW1_SUBID",        ID=>0x61, COMMENT=>"/* Info Block Application software #1 ID        */"},
         {NAME=>"RBA_MEMLAY_IB_ASW2_SUBID",        ID=>0x62, COMMENT=>"/* Info Block Application software #2 ID        */"},
         {NAME=>"RBA_MEMLAY_IB_ASW3_SUBID",        ID=>0x63, COMMENT=>"/* Info Block Application software #3 ID        */"},
         {NAME=>"RBA_MEMLAY_IB_ASW4_SUBID",        ID=>0x64, COMMENT=>"/* Info Block Application software #4 ID        */"},
         {NAME=>"RBA_MEMLAY_IB_DS0_SUBID",         ID=>0x70, COMMENT=>"/* Info Block Dataset #0 ID                     */"},
         {NAME=>"RBA_MEMLAY_IB_DS1_SUBID",         ID=>0x71, COMMENT=>"/* Info Block Dataset #1 ID                     */"},
         {NAME=>"RBA_MEMLAY_IB_VDS_SUBID",         ID=>0x80, COMMENT=>"/* Info Block Variant dataset ID                */"},
         {NAME=>"RBA_MEMLAY_IB_CUST_SUBID",        ID=>0x90, COMMENT=>"/* Info Block Customer specific ID              */"},
        );
	return 	(@SectionDef);
}

# anonymous function
{
  1;
}
