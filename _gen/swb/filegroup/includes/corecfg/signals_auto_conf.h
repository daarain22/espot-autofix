
#ifndef _SIGNALS_AUTO_CONF_H
#define _SIGNALS_AUTO_CONF_H


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
typedef uint8 Signals_BitCombine_Struct_t;

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Maximum used external signal number */
#define SIGNALS_MAXUSEDSIGNUMEXT 65

/* Verbal conversions of signal name to internal signal numbers                                   */
#define SIGNALS_Signals_Default                     0   
#define SIGNALS_APP1_uRaw_s                         1   
#define SIGNALS_APP_rUnFlt                          2   
#define SIGNALS_AbsLdCom8Bit_PID43h                 3   
#define SIGNALS_BattU_uRaw_s                        4   
#define SIGNALS_BrkP_uRaw_s                         5   
#define SIGNALS_DFES_numDFC_0__s                    6   
#define SIGNALS_DFES_stChk_0__s                     7   
#define SIGNALS_EngDa_tEng_s                        8   
#define SIGNALS_EnvT_uRaw_s                         9   
#define SIGNALS_EpmCaS_phiDiffCal2AdapEqAvg_0       10  
#define SIGNALS_EpmCaS_phiOfsCorr                   11  
#define SIGNALS_Epm_nEng                            12  
#define SIGNALS_Epm_nEngAct                         13  
#define SIGNALS_Epm_nEng_s                          14  
#define SIGNALS_Epm_stOpMode                        15  
#define SIGNALS_Epm_stSync                          16  
#define SIGNALS_Epm_tiSegRaw_mp_s                   17  
#define SIGNALS_Epm_tiSpd2Zero_s                    18  
#define SIGNALS_OilP_p_s                            19  
#define SIGNALS_PID01h                              20  
#define SIGNALS_PID03h_0                            21  
#define SIGNALS_PID03h_1                            22  
#define SIGNALS_PID04h                              23  
#define SIGNALS_PID05h                              24  
#define SIGNALS_PID06h_0                            25  
#define SIGNALS_PID07h_0                            26  
#define SIGNALS_PID0Dh                              27  
#define SIGNALS_PID0Eh                              28  
#define SIGNALS_PID0Fh                              29  
#define SIGNALS_PID0bh_PIntkVUs_pRawObd             30  
#define SIGNALS_PID11h_ThrVlv_ratActSens1AbsltB1_u8 31  
#define SIGNALS_PID13h                              32  
#define SIGNALS_PID15h_0                            33  
#define SIGNALS_PID15h_1                            34  
#define SIGNALS_PID1Fh_CoEng_tiNormalOBD            35  
#define SIGNALS_PID21h                              36  
#define SIGNALS_PID2Eh                              37  
#define SIGNALS_PID30h                              38  
#define SIGNALS_PID31h                              39  
#define SIGNALS_PID33h_PEnv_pRaw                    40  
#define SIGNALS_PID34h_0                            41  
#define SIGNALS_PID34h_1                            42  
#define SIGNALS_PID3Ch                              43  
#define SIGNALS_PID41h                              44  
#define SIGNALS_PID42h                              45  
#define SIGNALS_PID43h                              46  
#define SIGNALS_PID44h                              47  
#define SIGNALS_PID45h_ThrVlv_ratActSens1RelB1_u8   48  
#define SIGNALS_PID46h                              49  
#define SIGNALS_PID47h_ThrVlv_ratActSens2AbsltB1_u8 50  
#define SIGNALS_PID49h                              51  
#define SIGNALS_PID4ah                              52  
#define SIGNALS_PID51h_PID51_stFuTyp                53  
#define SIGNALS_PID52h                              54  
#define SIGNALS_PID56h_0                            55  
#define SIGNALS_PID70h_A                            56  
#define SIGNALS_PID70h_BC                           57  
#define SIGNALS_PID70h_DE                           58  
#define SIGNALS_PID70h_FG                           59  
#define SIGNALS_PID70h_HI                           60  
#define SIGNALS_PID70h_J                            61  
#define SIGNALS_PID75h_tcas2sva                     62  
#define SIGNALS_PID75h_tcas2svb                     63  
#define SIGNALS_PID75h_tcas2svc                     64  
#define SIGNALS_PID75h_tcas2svde                    65  
#define SIGNALS_PID75h_tcas2svfg                    66  
#define SIGNALS_PID76h_tcbs2sva                     67  
#define SIGNALS_PID76h_tcbs2svb                     68  
#define SIGNALS_PID76h_tcbs2svc                     69  
#define SIGNALS_PID76h_tcbs2svde                    70  
#define SIGNALS_PID76h_tcbs2svfg                    71  
#define SIGNALS_SIGNALS_FILLSIG_1BITNZ              72  
#define SIGNALS_SIGNALS_FILLSIG_1BYTENZ             73  
#define SIGNALS_SIGNALS_FILLSIG_2BITNZ              74  
#define SIGNALS_SIGNALS_FILLSIG_2BYTENZ             75  
#define SIGNALS_SIGNALS_FILLSIG_3BITNZ              76  
#define SIGNALS_SIGNALS_FILLSIG_4BITNZ              77  
#define SIGNALS_SIGNALS_FILLSIG_4BYTENZ             78  
#define SIGNALS_SIGNALS_FILLSIG_5BITNZ              79  
#define SIGNALS_SIGNALS_FILLSIG_6BITNZ              80  
#define SIGNALS_SIGNALS_FILLSIG_7BITNZ              81  
#define SIGNALS_Signals_FillSig_1Bit                82  
#define SIGNALS_Signals_FillSig_1Byte               83  
#define SIGNALS_Signals_FillSig_2Bit                84  
#define SIGNALS_Signals_FillSig_2Byte               85  
#define SIGNALS_Signals_FillSig_3Bit                86  
#define SIGNALS_Signals_FillSig_4Bit                87  
#define SIGNALS_Signals_FillSig_4Byte               88  
#define SIGNALS_Signals_FillSig_5Bit                89  
#define SIGNALS_Signals_FillSig_6Bit                90  
#define SIGNALS_Signals_FillSig_7Bit                91  
#define SIGNALS_SyC_stPostDrv_s                     92  
#define SIGNALS_SyC_stPreDrv_s                      93  
#define SIGNALS_SyC_stSub_s                         94  
#define SIGNALS_SyC_tiBoot_mp_s                     95  
#define SIGNALS_SyC_tiDrv_s                         96  
#define SIGNALS_SyC_tiIniEnd_mp_s                   97  
#define SIGNALS_SyC_tiPreDrv_s                      98  
#define SIGNALS_TECU_t_s                            99  
#define SIGNALS_vfzg_s                              100 

/* Verbal conversions of signal name to internal signal numbers for virtual signals               */
#define SIGNALS_Virtual_bitfield_1003 101 

/* Verbal conversions for pid numbers to internal signal numbers                                  */
#define SIGNALS_PID_1_0   SIGNALS_PID01h                              
#define SIGNALS_PID_3_0   SIGNALS_PID03h_0                            
#define SIGNALS_PID_3_1   SIGNALS_PID03h_1                            
#define SIGNALS_PID_4_0   SIGNALS_PID04h                              
#define SIGNALS_PID_5_0   SIGNALS_PID05h                              
#define SIGNALS_PID_6_0   SIGNALS_PID06h_0                            
#define SIGNALS_PID_7_0   SIGNALS_PID07h_0                            
#define SIGNALS_PID_11_0  SIGNALS_PID0bh_PIntkVUs_pRawObd             
#define SIGNALS_PID_12_0  SIGNALS_Epm_nEng                            
#define SIGNALS_PID_13_0  SIGNALS_PID0Dh                              
#define SIGNALS_PID_14_0  SIGNALS_PID0Eh                              
#define SIGNALS_PID_15_0  SIGNALS_PID0Fh                              
#define SIGNALS_PID_17_0  SIGNALS_PID11h_ThrVlv_ratActSens1AbsltB1_u8 
#define SIGNALS_PID_19_0  SIGNALS_PID13h                              
#define SIGNALS_PID_21_0  SIGNALS_PID15h_0                            
#define SIGNALS_PID_21_1  SIGNALS_PID15h_1                            
#define SIGNALS_PID_31_0  SIGNALS_PID1Fh_CoEng_tiNormalOBD            
#define SIGNALS_PID_33_0  SIGNALS_PID21h                              
#define SIGNALS_PID_46_0  SIGNALS_PID2Eh                              
#define SIGNALS_PID_48_0  SIGNALS_PID30h                              
#define SIGNALS_PID_49_0  SIGNALS_PID31h                              
#define SIGNALS_PID_51_0  SIGNALS_PID33h_PEnv_pRaw                    
#define SIGNALS_PID_52_0  SIGNALS_PID34h_0                            
#define SIGNALS_PID_52_1  SIGNALS_PID34h_1                            
#define SIGNALS_PID_60_0  SIGNALS_PID3Ch                              
#define SIGNALS_PID_65_0  SIGNALS_PID41h                              
#define SIGNALS_PID_66_0  SIGNALS_PID42h                              
#define SIGNALS_PID_67_0  SIGNALS_PID43h                              
#define SIGNALS_PID_68_0  SIGNALS_PID44h                              
#define SIGNALS_PID_69_0  SIGNALS_PID45h_ThrVlv_ratActSens1RelB1_u8   
#define SIGNALS_PID_70_0  SIGNALS_PID46h                              
#define SIGNALS_PID_71_0  SIGNALS_PID47h_ThrVlv_ratActSens2AbsltB1_u8 
#define SIGNALS_PID_73_0  SIGNALS_PID49h                              
#define SIGNALS_PID_74_0  SIGNALS_PID4ah                              
#define SIGNALS_PID_81_0  SIGNALS_PID51h_PID51_stFuTyp                
#define SIGNALS_PID_82_0  SIGNALS_PID52h                              
#define SIGNALS_PID_86_0  SIGNALS_PID56h_0                            
#define SIGNALS_PID_112_0 SIGNALS_PID70h_A                            
#define SIGNALS_PID_112_1 SIGNALS_PID70h_BC                           
#define SIGNALS_PID_112_2 SIGNALS_PID70h_DE                           
#define SIGNALS_PID_112_3 SIGNALS_PID70h_FG                           
#define SIGNALS_PID_112_4 SIGNALS_PID70h_HI                           
#define SIGNALS_PID_112_5 SIGNALS_PID70h_J                            
#define SIGNALS_PID_117_0 SIGNALS_PID75h_tcas2sva                     
#define SIGNALS_PID_117_1 SIGNALS_PID75h_tcas2svb                     
#define SIGNALS_PID_117_2 SIGNALS_PID75h_tcas2svc                     
#define SIGNALS_PID_117_3 SIGNALS_PID75h_tcas2svde                    
#define SIGNALS_PID_117_4 SIGNALS_PID75h_tcas2svfg                    
#define SIGNALS_PID_118_0 SIGNALS_PID76h_tcbs2sva                     
#define SIGNALS_PID_118_1 SIGNALS_PID76h_tcbs2svb                     
#define SIGNALS_PID_118_2 SIGNALS_PID76h_tcbs2svc                     
#define SIGNALS_PID_118_3 SIGNALS_PID76h_tcbs2svde                    
#define SIGNALS_PID_118_4 SIGNALS_PID76h_tcbs2svfg                    

/* Verbal conversion external signal number to internal signal numbers                            */
#define SIGNALS_EXT_1  20 
#define SIGNALS_EXT_33 36 
#define SIGNALS_EXT_49 39 
#define SIGNALS_EXT_65 44 

/* Verbal conversion of internal signal number to external signal number                          */
#define SIGNALS_INT2EXT_20 1  
#define SIGNALS_INT2EXT_36 33 
#define SIGNALS_INT2EXT_39 49 
#define SIGNALS_INT2EXT_44 65 

/* Length of all Signals for DIA and CAN                                                          */
#define SIGNALS_LENGTH_Signals_Default_DIA                     0  
#define SIGNALS_LENGTH_Signals_Default_CAN                     0  
#define SIGNALS_LENGTH_APP1_uRaw_s_DIA                         16 
#define SIGNALS_LENGTH_APP1_uRaw_s_CAN                         16 
#define SIGNALS_LENGTH_APP_rUnFlt_DIA                          8  
#define SIGNALS_LENGTH_APP_rUnFlt_CAN                          8  
#define SIGNALS_LENGTH_AbsLdCom8Bit_PID43h_DIA                 8  
#define SIGNALS_LENGTH_AbsLdCom8Bit_PID43h_CAN                 8  
#define SIGNALS_LENGTH_BattU_uRaw_s_DIA                        16 
#define SIGNALS_LENGTH_BattU_uRaw_s_CAN                        16 
#define SIGNALS_LENGTH_BrkP_uRaw_s_DIA                         16 
#define SIGNALS_LENGTH_BrkP_uRaw_s_CAN                         16 
#define SIGNALS_LENGTH_DFES_numDFC_0__s_DIA                    16 
#define SIGNALS_LENGTH_DFES_numDFC_0__s_CAN                    16 
#define SIGNALS_LENGTH_DFES_stChk_0__s_DIA                     8  
#define SIGNALS_LENGTH_DFES_stChk_0__s_CAN                     8  
#define SIGNALS_LENGTH_EngDa_tEng_s_DIA                        16 
#define SIGNALS_LENGTH_EngDa_tEng_s_CAN                        16 
#define SIGNALS_LENGTH_EnvT_uRaw_s_DIA                         16 
#define SIGNALS_LENGTH_EnvT_uRaw_s_CAN                         16 
#define SIGNALS_LENGTH_EpmCaS_phiDiffCal2AdapEqAvg_0_DIA       16 
#define SIGNALS_LENGTH_EpmCaS_phiDiffCal2AdapEqAvg_0_CAN       16 
#define SIGNALS_LENGTH_EpmCaS_phiOfsCorr_DIA                   16 
#define SIGNALS_LENGTH_EpmCaS_phiOfsCorr_CAN                   16 
#define SIGNALS_LENGTH_Epm_nEng_DIA                            16 
#define SIGNALS_LENGTH_Epm_nEng_CAN                            16 
#define SIGNALS_LENGTH_Epm_nEngAct_DIA                         16 
#define SIGNALS_LENGTH_Epm_nEngAct_CAN                         16 
#define SIGNALS_LENGTH_Epm_nEng_s_DIA                          16 
#define SIGNALS_LENGTH_Epm_nEng_s_CAN                          16 
#define SIGNALS_LENGTH_Epm_stOpMode_DIA                        8  
#define SIGNALS_LENGTH_Epm_stOpMode_CAN                        8  
#define SIGNALS_LENGTH_Epm_stSync_DIA                          8  
#define SIGNALS_LENGTH_Epm_stSync_CAN                          8  
#define SIGNALS_LENGTH_Epm_tiSegRaw_mp_s_DIA                   32 
#define SIGNALS_LENGTH_Epm_tiSegRaw_mp_s_CAN                   32 
#define SIGNALS_LENGTH_Epm_tiSpd2Zero_s_DIA                    16 
#define SIGNALS_LENGTH_Epm_tiSpd2Zero_s_CAN                    16 
#define SIGNALS_LENGTH_OilP_p_s_DIA                            16 
#define SIGNALS_LENGTH_OilP_p_s_CAN                            16 
#define SIGNALS_LENGTH_PID01h_DIA                              32 
#define SIGNALS_LENGTH_PID01h_CAN                              32 
#define SIGNALS_LENGTH_PID03h_0_DIA                            8  
#define SIGNALS_LENGTH_PID03h_0_CAN                            8  
#define SIGNALS_LENGTH_PID03h_1_DIA                            8  
#define SIGNALS_LENGTH_PID03h_1_CAN                            8  
#define SIGNALS_LENGTH_PID04h_DIA                              8  
#define SIGNALS_LENGTH_PID04h_CAN                              8  
#define SIGNALS_LENGTH_PID05h_DIA                              8  
#define SIGNALS_LENGTH_PID05h_CAN                              8  
#define SIGNALS_LENGTH_PID06h_0_DIA                            8  
#define SIGNALS_LENGTH_PID06h_0_CAN                            8  
#define SIGNALS_LENGTH_PID07h_0_DIA                            8  
#define SIGNALS_LENGTH_PID07h_0_CAN                            8  
#define SIGNALS_LENGTH_PID0Dh_DIA                              8  
#define SIGNALS_LENGTH_PID0Dh_CAN                              8  
#define SIGNALS_LENGTH_PID0Eh_DIA                              8  
#define SIGNALS_LENGTH_PID0Eh_CAN                              8  
#define SIGNALS_LENGTH_PID0Fh_DIA                              8  
#define SIGNALS_LENGTH_PID0Fh_CAN                              8  
#define SIGNALS_LENGTH_PID0bh_PIntkVUs_pRawObd_DIA             8  
#define SIGNALS_LENGTH_PID0bh_PIntkVUs_pRawObd_CAN             8  
#define SIGNALS_LENGTH_PID11h_ThrVlv_ratActSens1AbsltB1_u8_DIA 8  
#define SIGNALS_LENGTH_PID11h_ThrVlv_ratActSens1AbsltB1_u8_CAN 8  
#define SIGNALS_LENGTH_PID13h_DIA                              8  
#define SIGNALS_LENGTH_PID13h_CAN                              8  
#define SIGNALS_LENGTH_PID15h_0_DIA                            8  
#define SIGNALS_LENGTH_PID15h_0_CAN                            8  
#define SIGNALS_LENGTH_PID15h_1_DIA                            8  
#define SIGNALS_LENGTH_PID15h_1_CAN                            8  
#define SIGNALS_LENGTH_PID1Fh_CoEng_tiNormalOBD_DIA            16 
#define SIGNALS_LENGTH_PID1Fh_CoEng_tiNormalOBD_CAN            16 
#define SIGNALS_LENGTH_PID21h_DIA                              16 
#define SIGNALS_LENGTH_PID21h_CAN                              16 
#define SIGNALS_LENGTH_PID2Eh_DIA                              8  
#define SIGNALS_LENGTH_PID2Eh_CAN                              8  
#define SIGNALS_LENGTH_PID30h_DIA                              8  
#define SIGNALS_LENGTH_PID30h_CAN                              8  
#define SIGNALS_LENGTH_PID31h_DIA                              16 
#define SIGNALS_LENGTH_PID31h_CAN                              16 
#define SIGNALS_LENGTH_PID33h_PEnv_pRaw_DIA                    8  
#define SIGNALS_LENGTH_PID33h_PEnv_pRaw_CAN                    8  
#define SIGNALS_LENGTH_PID34h_0_DIA                            16 
#define SIGNALS_LENGTH_PID34h_0_CAN                            16 
#define SIGNALS_LENGTH_PID34h_1_DIA                            16 
#define SIGNALS_LENGTH_PID34h_1_CAN                            16 
#define SIGNALS_LENGTH_PID3Ch_DIA                              16 
#define SIGNALS_LENGTH_PID3Ch_CAN                              16 
#define SIGNALS_LENGTH_PID41h_DIA                              32 
#define SIGNALS_LENGTH_PID41h_CAN                              32 
#define SIGNALS_LENGTH_PID42h_DIA                              16 
#define SIGNALS_LENGTH_PID42h_CAN                              16 
#define SIGNALS_LENGTH_PID43h_DIA                              16 
#define SIGNALS_LENGTH_PID43h_CAN                              16 
#define SIGNALS_LENGTH_PID44h_DIA                              16 
#define SIGNALS_LENGTH_PID44h_CAN                              16 
#define SIGNALS_LENGTH_PID45h_ThrVlv_ratActSens1RelB1_u8_DIA   8  
#define SIGNALS_LENGTH_PID45h_ThrVlv_ratActSens1RelB1_u8_CAN   8  
#define SIGNALS_LENGTH_PID46h_DIA                              8  
#define SIGNALS_LENGTH_PID46h_CAN                              8  
#define SIGNALS_LENGTH_PID47h_ThrVlv_ratActSens2AbsltB1_u8_DIA 8  
#define SIGNALS_LENGTH_PID47h_ThrVlv_ratActSens2AbsltB1_u8_CAN 8  
#define SIGNALS_LENGTH_PID49h_DIA                              8  
#define SIGNALS_LENGTH_PID49h_CAN                              8  
#define SIGNALS_LENGTH_PID4ah_DIA                              8  
#define SIGNALS_LENGTH_PID4ah_CAN                              8  
#define SIGNALS_LENGTH_PID51h_PID51_stFuTyp_DIA                8  
#define SIGNALS_LENGTH_PID51h_PID51_stFuTyp_CAN                8  
#define SIGNALS_LENGTH_PID52h_DIA                              8  
#define SIGNALS_LENGTH_PID52h_CAN                              8  
#define SIGNALS_LENGTH_PID56h_0_DIA                            8  
#define SIGNALS_LENGTH_PID56h_0_CAN                            8  
#define SIGNALS_LENGTH_PID70h_A_DIA                            8  
#define SIGNALS_LENGTH_PID70h_A_CAN                            8  
#define SIGNALS_LENGTH_PID70h_BC_DIA                           16 
#define SIGNALS_LENGTH_PID70h_BC_CAN                           16 
#define SIGNALS_LENGTH_PID70h_DE_DIA                           16 
#define SIGNALS_LENGTH_PID70h_DE_CAN                           16 
#define SIGNALS_LENGTH_PID70h_FG_DIA                           16 
#define SIGNALS_LENGTH_PID70h_FG_CAN                           16 
#define SIGNALS_LENGTH_PID70h_HI_DIA                           16 
#define SIGNALS_LENGTH_PID70h_HI_CAN                           16 
#define SIGNALS_LENGTH_PID70h_J_DIA                            8  
#define SIGNALS_LENGTH_PID70h_J_CAN                            8  
#define SIGNALS_LENGTH_PID75h_tcas2sva_DIA                     8  
#define SIGNALS_LENGTH_PID75h_tcas2sva_CAN                     8  
#define SIGNALS_LENGTH_PID75h_tcas2svb_DIA                     8  
#define SIGNALS_LENGTH_PID75h_tcas2svb_CAN                     8  
#define SIGNALS_LENGTH_PID75h_tcas2svc_DIA                     8  
#define SIGNALS_LENGTH_PID75h_tcas2svc_CAN                     8  
#define SIGNALS_LENGTH_PID75h_tcas2svde_DIA                    16 
#define SIGNALS_LENGTH_PID75h_tcas2svde_CAN                    16 
#define SIGNALS_LENGTH_PID75h_tcas2svfg_DIA                    16 
#define SIGNALS_LENGTH_PID75h_tcas2svfg_CAN                    16 
#define SIGNALS_LENGTH_PID76h_tcbs2sva_DIA                     8  
#define SIGNALS_LENGTH_PID76h_tcbs2sva_CAN                     8  
#define SIGNALS_LENGTH_PID76h_tcbs2svb_DIA                     8  
#define SIGNALS_LENGTH_PID76h_tcbs2svb_CAN                     8  
#define SIGNALS_LENGTH_PID76h_tcbs2svc_DIA                     8  
#define SIGNALS_LENGTH_PID76h_tcbs2svc_CAN                     8  
#define SIGNALS_LENGTH_PID76h_tcbs2svde_DIA                    16 
#define SIGNALS_LENGTH_PID76h_tcbs2svde_CAN                    16 
#define SIGNALS_LENGTH_PID76h_tcbs2svfg_DIA                    16 
#define SIGNALS_LENGTH_PID76h_tcbs2svfg_CAN                    16 
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_1BITNZ_DIA              1  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_1BITNZ_CAN              1  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_1BYTENZ_DIA             8  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_1BYTENZ_CAN             8  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_2BITNZ_DIA              2  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_2BITNZ_CAN              2  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_2BYTENZ_DIA             16 
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_2BYTENZ_CAN             16 
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_3BITNZ_DIA              3  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_3BITNZ_CAN              3  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_4BITNZ_DIA              4  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_4BITNZ_CAN              4  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_4BYTENZ_DIA             32 
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_4BYTENZ_CAN             32 
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_5BITNZ_DIA              5  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_5BITNZ_CAN              5  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_6BITNZ_DIA              6  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_6BITNZ_CAN              6  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_7BITNZ_DIA              7  
#define SIGNALS_LENGTH_SIGNALS_FILLSIG_7BITNZ_CAN              7  
#define SIGNALS_LENGTH_Signals_FillSig_1Bit_DIA                1  
#define SIGNALS_LENGTH_Signals_FillSig_1Bit_CAN                1  
#define SIGNALS_LENGTH_Signals_FillSig_1Byte_DIA               8  
#define SIGNALS_LENGTH_Signals_FillSig_1Byte_CAN               8  
#define SIGNALS_LENGTH_Signals_FillSig_2Bit_DIA                2  
#define SIGNALS_LENGTH_Signals_FillSig_2Bit_CAN                2  
#define SIGNALS_LENGTH_Signals_FillSig_2Byte_DIA               16 
#define SIGNALS_LENGTH_Signals_FillSig_2Byte_CAN               16 
#define SIGNALS_LENGTH_Signals_FillSig_3Bit_DIA                3  
#define SIGNALS_LENGTH_Signals_FillSig_3Bit_CAN                3  
#define SIGNALS_LENGTH_Signals_FillSig_4Bit_DIA                4  
#define SIGNALS_LENGTH_Signals_FillSig_4Bit_CAN                4  
#define SIGNALS_LENGTH_Signals_FillSig_4Byte_DIA               32 
#define SIGNALS_LENGTH_Signals_FillSig_4Byte_CAN               32 
#define SIGNALS_LENGTH_Signals_FillSig_5Bit_DIA                5  
#define SIGNALS_LENGTH_Signals_FillSig_5Bit_CAN                5  
#define SIGNALS_LENGTH_Signals_FillSig_6Bit_DIA                6  
#define SIGNALS_LENGTH_Signals_FillSig_6Bit_CAN                6  
#define SIGNALS_LENGTH_Signals_FillSig_7Bit_DIA                7  
#define SIGNALS_LENGTH_Signals_FillSig_7Bit_CAN                7  
#define SIGNALS_LENGTH_SyC_stPostDrv_s_DIA                     8  
#define SIGNALS_LENGTH_SyC_stPostDrv_s_CAN                     8  
#define SIGNALS_LENGTH_SyC_stPreDrv_s_DIA                      8  
#define SIGNALS_LENGTH_SyC_stPreDrv_s_CAN                      8  
#define SIGNALS_LENGTH_SyC_stSub_s_DIA                         8  
#define SIGNALS_LENGTH_SyC_stSub_s_CAN                         8  
#define SIGNALS_LENGTH_SyC_tiBoot_mp_s_DIA                     32 
#define SIGNALS_LENGTH_SyC_tiBoot_mp_s_CAN                     32 
#define SIGNALS_LENGTH_SyC_tiDrv_s_DIA                         32 
#define SIGNALS_LENGTH_SyC_tiDrv_s_CAN                         32 
#define SIGNALS_LENGTH_SyC_tiIniEnd_mp_s_DIA                   16 
#define SIGNALS_LENGTH_SyC_tiIniEnd_mp_s_CAN                   16 
#define SIGNALS_LENGTH_SyC_tiPreDrv_s_DIA                      32 
#define SIGNALS_LENGTH_SyC_tiPreDrv_s_CAN                      32 
#define SIGNALS_LENGTH_TECU_t_s_DIA                            16 
#define SIGNALS_LENGTH_TECU_t_s_CAN                            16 
#define SIGNALS_LENGTH_vfzg_s_DIA                              8  
#define SIGNALS_LENGTH_vfzg_s_CAN                              8  
#define SIGNALS_LENGTH_Virtual_bitfield_1003                   8  

/**Index of last used Standard signal which doesn't limit external value, doesn't have unit
    conversion and has same DIA,CAN configuration                                                 */
#define SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DSC   100

/**Index of last used Standard signal which doesnt have unit conversion and have same DIA,CAN
    configuration                                                                                 */
#define SIGNALS_MAXUSEDSIGNUM_NOUNIT_DSC  100

/**Index of last used Standard signal which limit external value and have same DIA,CAN
    configuration                                                                                 */
#define SIGNALS_MAXUSEDSIGNUMLIM_DSC  100

/**Index of last used Standard signal having same DIA,CAN configuration                          */
#define SIGNALS_MAXUSEDSIGNUM_DSC 100

/**Index of last used Standard signal which doesn't limit external value, doesn't have unit
    conversion and does not has same DIA,CAN configuration.                                       */
#define SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DNSC  100

/**Index of last used Standard signal which doesnt have unit conversion and does not have same
    DIA,CAN configuration                                                                         */
#define SIGNALS_MAXUSEDSIGNUM_NOUNIT_DNSC  100

/**Index of last used Standard signal which limit external value and doesn't have same DIA,CAN
    configuration                                                                                 */
#define SIGNALS_MAXUSEDSIGNUMLIM_DNSC  100

/**Index of last used Standard signal not having same DIA,CAN configuration                      */
#define SIGNALS_MAXUSEDSIGNUM_DNSC 100

/**Index of last used bc signal                                                                  */
#define SIGNALS_MAXUSEDSIGNUMBITCOMBINE  100

/**Index of last used normal virtual signal                                                      */
#define SIGNALS_MAXUSEDSIGNUMVIRT  101

/**Offset for normal virtual signal numbers                                                      */
#define SIGNALS_OFSVIRTSIGNUM  101

/**Index of last used Advanced virtual signal                                                    */
#define SIGNALS_MAXUSEDSIGNUMADVVIRT  101

/**Offset for Advanced Virtual signal numbers                                                    */
#define SIGNALS_OFSADVVIRTSIGNUM  102

/**Index of last used array signal                                                               */
#define SIGNALS_MAXUSEDSIGNUMARRAY  101

/**Offset for Fid signal numbers                                                                 */
#define SIGNALS_OFSFIDSIGNUM  102

/**Index of last used Fid signal                                                                 */
#define SIGNALS_MAXUSEDSIGNUMFID  101

/*
****************************************************************************************************
 * Indices for conversion formulae
****************************************************************************************************
 */
/**Index of last used non- applicable linear conversion formula                                  */
#define SIGNALS_MAXLINCNVIDX  20

/**Index of last used non- applicable linear conversion formula for floating signals             */
#define SIGNALS_MAXLINCNVIDX_F  20

/**Index of last used non-applicable conversion formula                                          */
#define SIGNALS_MAXCNVIDXNONAPPL  21

/**Index of last used linear and applicable conversion formula                                   */
#define SIGNALS_MAXLINCNVIDXAPPL  21

/**Index of last used conversion formula                                                         */
#define SIGNALS_MAXBINCNVIDXAPPL  21

/**Index of last used conversion formula                                                         */
#define SIGNALS_MAXCNVIDX  21

/**Flag which is set to 1 when there is no signal with different Can and Dia                     */
#define SIGNALS_IS_DSC 1  






/*
 ***************************************************************************************************
 * External declarations
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Access macros for BC Signal attributes
 ***************************************************************************************************
 */
#define Signals_GetBCLength(SigNum) Signals_BitCombine_tab[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DNSC - 1)]


/*_SIGNALS_AUTO_CONF_H */
#endif
