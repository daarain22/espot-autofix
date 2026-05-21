/*********************************************************************************************
 *   This is an automatically generated file! D o  n o t   e d i t ! 
 *   
 *   The file is created by the DSM scripts based on the information given by the
 *   MSR modul definition files.
 *  
 *********************************************************************************************/
/* definition of status array and help variables */
#include "common.h"
#include "dfp_inf.h"

const uint16 DSM_ctCfgDFPMax = 116 ;

/* One constant definition per DFP Element */
/*const DSM_DfpType DFP_AAA = { 0 };*/ 
/*const DSM_DfpType DFP_ATKR = { 1 };*/ 
/*const DSM_DfpType DFP_ATS = { 2 };*/ 
/*const DSM_DfpType DFP_BKS = { 3 };*/ 
/*const DSM_DfpType DFP_BKSE = { 4 };*/ 
/*const DSM_DfpType DFP_BREMS = { 5 };*/ 
/*const DSM_DfpType DFP_CIF = { 6 };*/ 
/*const DSM_DfpType DFP_DK = { 7 };*/ 
/*const DSM_DfpType DFP_DK1P = { 8 };*/ 
/*const DSM_DfpType DFP_DK2P = { 9 };*/ 
/*const DSM_DfpType DFP_DKVS = { 10 };*/ 
/*const DSM_DfpType DFP_DSBKV = { 11 };*/ 
/*const DSM_DfpType DFP_DSKV = { 12 };*/ 
/*const DSM_DfpType DFP_DSKVR = { 13 };*/ 
/*const DSM_DfpType DFP_DSKVS = { 14 };*/ 
/*const DSM_DfpType DFP_DSL = { 15 };*/ 
/*const DSM_DfpType DFP_DSU = { 16 };*/ 
/*const DSM_DfpType DFP_DVEE = { 17 };*/ 
/*const DSM_DfpType DFP_DVEF = { 18 };*/ 
/*const DSM_DfpType DFP_DVEFO = { 19 };*/ 
/*const DSM_DfpType DFP_DVEL = { 20 };*/ 
/*const DSM_DfpType DFP_DVEN = { 21 };*/ 
/*const DSM_DfpType DFP_DVER = { 22 };*/ 
/*const DSM_DfpType DFP_DVEU = { 23 };*/ 
/*const DSM_DfpType DFP_DVEUB = { 24 };*/ 
/*const DSM_DfpType DFP_DVEUW = { 25 };*/ 
/*const DSM_DfpType DFP_DYLSU = { 26 };*/ 
/*const DSM_DfpType DFP_EGFE = { 27 };*/ 
/*const DSM_DfpType DFP_ENWS = { 28 };*/ 
/*const DSM_DfpType DFP_ENWSE = { 29 };*/ 
/*const DSM_DfpType DFP_FRA = { 30 };*/ 
/*const DSM_DfpType DFP_FTDLA = { 31 };*/ 
/*const DSM_DfpType DFP_HDR = { 32 };*/ 
/*const DSM_DfpType DFP_HDRKH = { 33 };*/ 
/*const DSM_DfpType DFP_HDRPL = { 34 };*/ 
/*const DSM_DfpType DFP_HEV00 = { 35 };*/ 
/*const DSM_DfpType DFP_HEV01 = { 36 };*/ 
/*const DSM_DfpType DFP_HEV02 = { 37 };*/ 
/*const DSM_DfpType DFP_HEV03 = { 38 };*/ 
/*const DSM_DfpType DFP_HEVE0 = { 39 };*/ 
/*const DSM_DfpType DFP_HEVE1 = { 40 };*/ 
/*const DSM_DfpType DFP_HFM = { 41 };*/ 
/*const DSM_DfpType DFP_HFM1E = { 42 };*/ 
/*const DSM_DfpType DFP_HFME = { 43 };*/ 
/*const DSM_DfpType DFP_HFMR = { 44 };*/ 
/*const DSM_DfpType DFP_HFMV = { 45 };*/ 
/*const DSM_DfpType DFP_HSH = { 46 };*/ 
/*const DSM_DfpType DFP_HSHE = { 47 };*/ 
/*const DSM_DfpType DFP_HSVE = { 48 };*/ 
/*const DSM_DfpType DFP_ICLSU = { 49 };*/ 
/*const DSM_DfpType DFP_KAT = { 50 };*/ 
/*const DSM_DfpType DFP_KPESE = { 51 };*/ 
/*const DSM_DfpType DFP_KS1 = { 52 };*/ 
/*const DSM_DfpType DFP_LASH = { 53 };*/ 
/*const DSM_DfpType DFP_LBK = { 54 };*/ 
/*const DSM_DfpType DFP_LBKE = { 55 };*/ 
/*const DSM_DfpType DFP_LBKO = { 56 };*/ 
/*const DSM_DfpType DFP_LBKP = { 57 };*/ 
/*const DSM_DfpType DFP_LDRR = { 58 };*/ 
/*const DSM_DfpType DFP_LLRH = { 59 };*/ 
/*const DSM_DfpType DFP_LLRKH = { 60 };*/ 
/*const DSM_DfpType DFP_LM = { 61 };*/ 
/*const DSM_DfpType DFP_LSH = { 62 };*/ 
/*const DSM_DfpType DFP_LSUIA = { 63 };*/ 
/*const DSM_DfpType DFP_LSUUN = { 64 };*/ 
/*const DSM_DfpType DFP_LSUVM = { 65 };*/ 
/*const DSM_DfpType DFP_LSV = { 66 };*/ 
/*const DSM_DfpType DFP_LSVV = { 67 };*/ 
/*const DSM_DfpType DFP_MD = { 68 };*/ 
/*const DSM_DfpType DFP_MDB = { 69 };*/ 
/*const DSM_DfpType DFP_MSVE = { 70 };*/ 
/*const DSM_DfpType DFP_MTRE = { 71 };*/ 
/*const DSM_DfpType DFP_NWKWE = { 72 };*/ 
/*const DSM_DfpType DFP_NWS = { 73 };*/ 
/*const DSM_DfpType DFP_NWSE = { 74 };*/ 
/*const DSM_DfpType DFP_ORA = { 75 };*/ 
/*const DSM_DfpType DFP_PBKVE = { 76 };*/ 
/*const DSM_DfpType DFP_PBKVR = { 77 };*/ 
/*const DSM_DfpType DFP_PHE = { 78 };*/ 
/*const DSM_DfpType DFP_PLLSU = { 79 };*/ 
/*const DSM_DfpType DFP_PSRE = { 80 };*/ 
/*const DSM_DfpType DFP_PU = { 81 };*/ 
/*const DSM_DfpType DFP_PUE = { 82 };*/ 
/*const DSM_DfpType DFP_PUPL = { 83 };*/ 
/*const DSM_DfpType DFP_PUR = { 84 };*/ 
/*const DSM_DfpType DFP_PVD = { 85 };*/ 
/*const DSM_DfpType DFP_PVD1 = { 86 };*/ 
/*const DSM_DfpType DFP_PVDE = { 87 };*/ 
/*const DSM_DfpType DFP_PVDR = { 88 };*/ 
/*const DSM_DfpType DFP_STHDR = { 89 };*/ 
/*const DSM_DfpType DFP_SUV = { 90 };*/ 
/*const DSM_DfpType DFP_SUVR = { 91 };*/ 
/*const DSM_DfpType DFP_TA = { 92 };*/ 
/*const DSM_DfpType DFP_TABKOM = { 93 };*/ 
/*const DSM_DfpType DFP_TACS = { 94 };*/ 
/*const DSM_DfpType DFP_TANKL = { 95 };*/ 
/*const DSM_DfpType DFP_TASREADC = { 96 };*/ 
/*const DSM_DfpType DFP_TASRPRC = { 97 };*/ 
/*const DSM_DfpType DFP_TASRR = { 98 };*/ 
/*const DSM_DfpType DFP_TES = { 99 };*/ 
/*const DSM_DfpType DFP_TEVE = { 100 };*/ 
/*const DSM_DfpType DFP_TM = { 101 };*/ 
/*const DSM_DfpType DFP_TMCS = { 102 };*/ 
/*const DSM_DfpType DFP_TME = { 103 };*/ 
/*const DSM_DfpType DFP_TMP = { 104 };*/ 
/*const DSM_DfpType DFP_TUM = { 105 };*/ 
/*const DSM_DfpType DFP_TUM3C = { 106 };*/ 
/*const DSM_DfpType DFP_TUME = { 107 };*/ 
/*const DSM_DfpType DFP_TUMR = { 108 };*/ 
/*const DSM_DfpType DFP_UB = { 109 };*/ 
/*const DSM_DfpType DFP_UBR = { 110 };*/ 
/*const DSM_DfpType DFP_ULSU = { 111 };*/ 
/*const DSM_DfpType DFP_UVSE = { 112 };*/ 
/*const DSM_DfpType DFP_VAR = { 113 };*/ 
/*const DSM_DfpType DFP_VFZ = { 114 };*/ 
/*const DSM_DfpType DFP_ZZZ = { 115 };*/ 


/* constant array with Dfp (type) to DFC number translation:*/
const uint16 DSM_DfpToDFC[] = {
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,16, 146,   
     0 ,299, 0 ,0 ,  
     0 ,0 ,0 ,431,   
     605, 612, 0 ,606,   
     607, 608, 0 ,609,   
     430, 0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     437, 438, 0 ,439,   
     432, 433, 435, 434,   
     0 ,0 ,436, 0 ,  
     440, 0 ,0 ,0 ,  
     441, 0 ,0 ,0 ,  
     610, 602, 599, 611,   
     603, 604, 0 ,0 ,  
     600, 601, 0 ,0 ,  
     591, 0 ,0 ,0 ,  
     596, 598, 595, 597,   
     592, 0 ,0 ,0 ,  
     587, 0 ,0 ,0 ,  
     588, 0 ,0 ,0 ,  
     589, 590, 0 ,0 ,  
     0 ,536, 0 ,0 ,  
     443, 444, 0 ,0 ,  
     0 ,0 ,480, 479,   
     103, 104, 102, 0 ,  
     473, 474, 0 ,0 ,  
     475, 476, 0 ,0 ,  
     485, 486, 0 ,0 ,  
     481, 482, 0 ,0 ,  
     483, 484, 0 ,0 ,  
     497, 0 ,0 ,0 ,  
     498, 0 ,0 ,0 ,  
     499, 0 ,0 ,0 ,  
     500, 0 ,0 ,0 ,  
     501, 0 ,0 ,0 ,  
     502, 0 ,0 ,0 ,  
     512, 0 ,0 ,0 ,  
     503, 504, 505, 0 ,  
     506, 0 ,0 ,0 ,  
     507, 508, 510, 509,   
     511, 0 ,0 ,0 ,  
     0 ,0 ,0 ,491,   
     492, 493, 494, 0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,586, 0 ,0 ,  
     122, 123, 120, 0 ,  
     519, 520, 0 ,0 ,  
     446, 447, 0 ,0 ,  
     529, 530, 0 ,531,   
     521, 522, 523, 0 ,  
     524, 0 ,526, 525,   
     527, 528, 0 ,0 ,  
     532, 533, 0 ,0 ,  
     389, 390, 0 ,391,   
     392, 393, 0 ,394,   
     534, 0 ,0 ,0 ,  
     487, 488, 490, 489,   
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,535,   
     537, 0 ,0 ,0 ,  
     538, 0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     544, 545, 546, 0 ,  
     468, 0 ,0 ,0 ,  
     553, 0 ,0 ,0 ,  
     552, 0 ,0 ,0 ,  
     554, 555, 0 ,0 ,  
     259, 260, 0 ,257,   
     261, 262, 0 ,258,   
     466, 467, 465, 0 ,  
     565, 566, 568, 567,   
     279, 280, 281, 278,   
     569, 0 ,0 ,0 ,  
     118, 119, 0 ,0 ,  
     0 ,0 ,338, 0 ,  
     336, 337, 334, 335,   
     577, 0 ,0 ,0 ,  
     570, 0 ,0 ,0 ,  
     571, 572, 0 ,0 ,  
     573, 574, 576, 575,   
     578, 0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,579,   
     517, 518, 0 ,514,   
     515, 516, 0 ,0 ,  
     513, 0 ,0 ,0 ,  
     580, 581, 0 ,0 ,  
     582, 583, 584, 0 ,  
     585, 0 ,0 ,0 ,  
     418, 419, 0 ,0 ,  
     422, 423, 424, 0 ,  
     0 ,420, 0 ,421,   
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,98, 460,   
     463, 464, 461, 462,   
     185, 186, 0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     0 ,0 ,0 ,0 ,  
     627, 628, 629, 0 ,  
     0 ,0 ,0 ,630,   
     289, 632, 634, 143,   
     0 ,0 ,0 ,0 ,  
};

