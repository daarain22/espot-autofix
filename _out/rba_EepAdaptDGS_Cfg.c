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

#include "Eep.h"
#include "rba_EepAdaptDGS_Prv.h"

#if (EEP_ADAPTER_USED == 1)
/* Add RAM-Mirror for old Mx17 Eep-Adapter */
#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    Eep_Ram_t Eep_Ram_s;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"
    /* array contains block status for all blocks */
    uint16 Eep_stBlk[EEP_NUM_MX17_BLOCKS];
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_32
#include "rba_EepAdaptDGS_MemMap.h"
    /* 4 Bytes will always be added and these bytes will contain the BlockContent-Hash-Value which is used by migration */
    uint32 Eep_BlkBuf_au32[(EEP_SIZE_BIGGEST_BLOCK+4)/4];
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_32
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CONST_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
/* First init value list, typedefinition is generated in file Eep_Cfg.h */
static const Eep_FIR_Airbg_t Eep_FirstInitList_Airbg_cs = {0,0,0,0,0xbbd1}; /* Airbg */
/* static const Eep_UStbyDia_t Eep_FirstInitList_UStbyDia_cs = {0,{0,0,0},0x7208};  UStbyDia has replacevalues as firstinitivalues! */
/* static const Eep_BRKDD_t Eep_FirstInitList_BRKDD_cs = {0,0,0x4fb9};  BRKDD has replacevalues as firstinitivalues! */
static const Eep_FIR_CLTHAUTOSTRT_t Eep_FirstInitList_CLTHAUTOSTRT_cs = {0,{0,0,0},0x53a3}; /* CLTHAUTOSTRT */
static const Eep_FIR_CoVeh_t Eep_FirstInitList_CoVeh_cs = {0,{0,0},0,0x8474}; /* CoVeh */
/* static const Eep_EnvramState_t Eep_FirstInitList_EnvramState_cs = {0,0,0,0,0,0x66b7};  EnvramState has replacevalues as firstinitivalues! */
static const Eep_FIR_CBData2_t Eep_FirstInitList_CBData2_cs = {0,{0,0,0},0xf26a}; /* CBData2 */
static const Eep_FIR_I15031_t Eep_FirstInitList_I15031_cs = {{0,0,0,0},{0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0},0x4d24}; /* I15031 */
static const Eep_FIR_Diag_Data_t Eep_FirstInitList_Diag_Data_cs = {{0,0,0,0,0,0},{3,0,0,0},{1,5,0,12,24,7,0,32},0,0,{0,0,0,0},0,0,0x4212}; /* Diag_Data */
static const Eep_FIR_DRVPRGSWT_t Eep_FirstInitList_DRVPRGSWT_cs = {1,{0,0,0},0xcaf5}; /* DRVPRGSWT */
static const Eep_FIR_RunIn_t Eep_FirstInitList_RunIn_cs = {0,0,0,0xa8e5}; /* RunIn */
static const Eep_FIR_EngECU_t Eep_FirstInitList_EngECU_cs = {0,0xf3d9}; /* EngECU */
static const Eep_FIR_FCACTKHEP_t Eep_FirstInitList_FCACTKHEP_cs = {0,{0,0,0},0xa172}; /* FCACTKHEP */
static const Eep_FIR_QSCACTREEP_t Eep_FirstInitList_QSCACTREEP_cs = {0,0x5cab}; /* QSCACTREEP */
/* static const Eep_GlbDa_Block_t Eep_FirstInitList_GlbDa_Block_cs = {0,0xadff};  GlbDa_Block has replacevalues as firstinitivalues! */
static const Eep_FIR_SLmpCtl_Oil_t Eep_FirstInitList_SLmpCtl_Oil_cs = {0,0,0,0,0,0,0,-8000,0,8000,0,0,0,0,0,{0,0},0x4393}; /* SLmpCtl_Oil */
static const Eep_FIR_SLmpCtl_OilStatic_t Eep_FirstInitList_SLmpCtl_OilStatic_cs = {0,0,0,{0,0,0},0x6c9b}; /* SLmpCtl_OilStatic */
static const Eep_FIR_SSwtSDat_t Eep_FirstInitList_SSwtSDat_cs = {0,{0,0,0},0x64b5}; /* SSwtSDat */
/* static const Eep_SupplyMem_t Eep_FirstInitList_SupplyMem_cs = {{0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0},0xdd40};  SupplyMem has replacevalues as firstinitivalues! */
static const Eep_FIR_AvsNoPostDrive_t Eep_FirstInitList_AvsNoPostDrive_cs = {0,0,{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},0x1312}; /* AvsNoPostDrive */
/* static const Eep_DFES_Clear_t Eep_FirstInitList_DFES_Clear_cs = {0,0,0,0,0,{0,0},0x29ad};  DFES_Clear has replacevalues as firstinitivalues! */


/* Replace value list, typedefinition is generated in file Eep_Cfg.h */
static const Eep_FIR_Airbg_t Eep_RepList_Airbg_cs = {0,0,0,0,0xbbd1};
static const Eep_FIR_UStbyDia_t Eep_RepList_UStbyDia_cs = {0,{0,0,0},0x7208};
static const Eep_FIR_BRKDD_t Eep_RepList_BRKDD_cs = {0,0,0x4fb9};
static const Eep_FIR_BRKVD_t Eep_RepList_BRKVD_cs = {0,0,0,0,0x8340};
static const Eep_FIR_CLTHAUTOSTRT_t Eep_RepList_CLTHAUTOSTRT_cs = {0,{0,0,0},0x53a3};
static const Eep_FIR_CoVeh_t Eep_RepList_CoVeh_cs = {0,{0,0},0,0x8474};
static const Eep_FIR_EnvramState_t Eep_RepList_EnvramState_cs = {0,0,0,0,0,0x66b7};
static const Eep_FIR_CBData2_t Eep_RepList_CBData2_cs = {0,{0,0,0},0xf26a};
static const Eep_FIR_I15031_t Eep_RepList_I15031_cs = {{0,0,0,0},{0,0,0,0},{1,2,3,4,5,6,7,8,9,1,2,3,4,5,6,7},{1,2,3,4,5,6,7,8,9,1,2,3,4,5,6,7,8},{0,0,0},0x4d24};
static const Eep_FIR_Diag_Data_t Eep_RepList_Diag_Data_cs = {{0,0,0,0,0,0},{3,0,0,0},{255,255,255,255,255,255,255,255},0,600,{0,0,0,0},0,0,0x4212};
static const Eep_FIR_DynTst_Dia_t Eep_RepList_DynTst_Dia_cs = {0,0,0,0,{0,0},0xde66};
static const Eep_FIR_DRVPRGSWT_t Eep_RepList_DRVPRGSWT_cs = {1,{0,0,0},0xcaf5};
static const Eep_FIR_RunIn_t Eep_RepList_RunIn_cs = {0,0,0,0xa8e5};
static const Eep_FIR_FCACTKHEP_t Eep_RepList_FCACTKHEP_cs = {0,{0,0,0},0xa172};
static const Eep_FIR_QSCACTREEP_t Eep_RepList_QSCACTREEP_cs = {0,0x5cab};
static const Eep_FIR_GlbDa_Block_t Eep_RepList_GlbDa_Block_cs = {0,0xadff};
static const Eep_FIR_SLmpCtl_Oil_t Eep_RepList_SLmpCtl_Oil_cs = {0,0,0,0,0,0,0,-8000,0,8000,0,0,0,0,0,{0,0},0x4393};
static const Eep_FIR_SLmpCtl_OilStatic_t Eep_RepList_SLmpCtl_OilStatic_cs = {0,0,0,{0,0,0},0x6c9b};
static const Eep_FIR_ThrVlv_OffsLrn_t Eep_RepList_ThrVlv_OffsLrn_cs = {0,0,0,0,0,0,0,0,0,{0,0},0xcfed};
static const Eep_FIR_TrbCh_OffsLrn_t Eep_RepList_TrbCh_OffsLrn_cs = {0,0,0,0,0,{0,0},0x63ad};
static const Eep_FIR_SupplyMem_t Eep_RepList_SupplyMem_cs = {{0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0},0xdd40};
static const Eep_FIR_AvsNoPostDrive_t Eep_RepList_AvsNoPostDrive_cs = {0,0,{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},0x1312};
static const Eep_FIR_DFES_Clear_t Eep_RepList_DFES_Clear_cs = {0,0,0,0,0,{0,0},0x29ad};


const Eep_BlkProp_t Eep_BlkProp_cas[] =
{
 /* FirstInitCallBackFkt                              , Pointer 2 Firstinitvalues                         , Pointer 2 Replacementvalues                        , Pointer 2 Migrationvalues                         , Pointer 2 Eepram                                   ,Len , Flags , Fee Access blocknr                                 */
 /* MISRA RULE 11.4 VIOLATION: Type cast neccessary, cause of generic uint8 pointer in configuration structure */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_Airbg_cs)       , (const uint8*)&Eep_RepList_Airbg_cs                , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.Airbg_s                         ,4   , 0x0006, 0xBBD1, FeeConf_FeeBlockConfiguration_Airbg               }, /* Configuration of block Airbg                          */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , NULL_PTR                                           , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.APP_s                           ,8   , 0x00E9, 0xE040, FeeConf_FeeBlockConfiguration_APP                 }, /* Configuration of block APP                            */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_UStbyDia_cs             , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.UStbyDia_s                      ,4   , 0x0024, 0x7208, FeeConf_FeeBlockConfiguration_UStbyDia            }, /* Configuration of block UStbyDia                       */
  { NULL_PTR                                          , NULL_PTR                                          , NULL_PTR                                           , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.BGFETH_FLDEV_s                  ,24  , 0x0009, 0xC6CD, FeeConf_FeeBlockConfiguration_BGFETH_FLDEV        }, /* Configuration of block BGFETH_FLDEV                   */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_BRKDD_cs                , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.BRKDD_s                         ,4   , 0x0024, 0x4FB9, FeeConf_FeeBlockConfiguration_BRKDD               }, /* Configuration of block BRKDD                          */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_BRKVD_cs                , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.BRKVD_s                         ,8   , 0x0024, 0x8340, FeeConf_FeeBlockConfiguration_BRKVD               }, /* Configuration of block BRKVD                          */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_CLTHAUTOSTRT_cs), (const uint8*)&Eep_RepList_CLTHAUTOSTRT_cs         , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.CLTHAUTOSTRT_s                  ,4   , 0x0004, 0x53A3, FeeConf_FeeBlockConfiguration_CLTHAUTOSTRT        }, /* Configuration of block CLTHAUTOSTRT                   */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_CoVeh_cs)       , (const uint8*)&Eep_RepList_CoVeh_cs                , (const uint8*)&(Eep_FirstInitList_CoVeh_cs)       , NULL_PTR                                           ,8   , 0x0005, 0x8474, FeeConf_FeeBlockConfiguration_CoVeh               }, /* Configuration of block CoVeh                          */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , NULL_PTR                                           , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.CrCData_s                       ,4   , 0x0024, 0x402E, FeeConf_FeeBlockConfiguration_CrCData             }, /* Configuration of block CrCData                        */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_EnvramState_cs          , Eep_DefaultValues_cau8                            , NULL_PTR                                           ,16  , 0x00E5, 0x66B7, FeeConf_FeeBlockConfiguration_EnvramState         }, /* Configuration of block EnvramState                    */
  { NULL_PTR                                          , NULL_PTR                                          , NULL_PTR                                           , NULL_PTR                                          , (uint8*)&Eep_Ram_s.FactoryData_s                   ,188 , 0x00CC, 0x1324, FeeConf_FeeBlockConfiguration_FactoryData         }, /* Configuration of block FactoryData                    */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_CBData2_cs)     , (const uint8*)&Eep_RepList_CBData2_cs              , NULL_PTR                                          , (uint8*)&Eep_Ram_s.CBData2_s                       ,4   , 0x0002, 0xF26A, FeeConf_FeeBlockConfiguration_CBData2             }, /* Configuration of block CBData2                        */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_I15031_cs)      , (const uint8*)&Eep_RepList_I15031_cs               , (const uint8*)&(Eep_FirstInitList_I15031_cs)      , (uint8*)&Eep_Ram_s.I15031_s                        ,44  , 0x00C0, 0x4D24, FeeConf_FeeBlockConfiguration_I15031              }, /* Configuration of block I15031                         */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_Diag_Data_cs)   , (const uint8*)&Eep_RepList_Diag_Data_cs            , (const uint8*)&(Eep_FirstInitList_Diag_Data_cs)   , (uint8*)&Eep_Ram_s.Diag_Data_s                     ,28  , 0x00C0, 0x4212, FeeConf_FeeBlockConfiguration_Diag_Data           }, /* Configuration of block Diag_Data                      */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_DynTst_Dia_cs           , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.DynTst_Dia_s                    ,8   , 0x0024, 0xDE66, FeeConf_FeeBlockConfiguration_DynTst_Dia          }, /* Configuration of block DynTst_Dia                     */
  { NULL_PTR                                          , NULL_PTR                                          , NULL_PTR                                           , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.Veh_Swt_s                       ,60  , 0x00C4, 0x5020, FeeConf_FeeBlockConfiguration_Veh_Swt             }, /* Configuration of block Veh_Swt                        */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_DRVPRGSWT_cs)   , (const uint8*)&Eep_RepList_DRVPRGSWT_cs            , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.DRVPRGSWT_s                     ,4   , 0x00C4, 0xCAF5, FeeConf_FeeBlockConfiguration_DRVPRGSWT           }, /* Configuration of block DRVPRGSWT                      */
  { NULL_PTR                                          , NULL_PTR                                          , NULL_PTR                                           , NULL_PTR                                          , NULL_PTR                                           ,112 , 0x0000, 0x7906, FeeConf_FeeBlockConfiguration_EEPData2            }, /* Configuration of block EEPData2                       */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_RunIn_cs)       , (const uint8*)&Eep_RepList_RunIn_cs                , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.RunIn_s                         ,4   , 0x00C6, 0xA8E5, FeeConf_FeeBlockConfiguration_RunIn               }, /* Configuration of block RunIn                          */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_EngECU_cs)      , NULL_PTR                                           , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.EngECU_s                        ,4   , 0x0007, 0xF3D9, FeeConf_FeeBlockConfiguration_EngECU              }, /* Configuration of block EngECU                         */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_FCACTKHEP_cs)   , (const uint8*)&Eep_RepList_FCACTKHEP_cs            , (const uint8*)&(Eep_FirstInitList_FCACTKHEP_cs)   , (uint8*)&Eep_Ram_s.FCACTKHEP_s                     ,4   , 0x00C9, 0xA172, FeeConf_FeeBlockConfiguration_FCACTKHEP           }, /* Configuration of block FCACTKHEP                      */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_QSCACTREEP_cs)  , (const uint8*)&Eep_RepList_QSCACTREEP_cs           , (const uint8*)&(Eep_FirstInitList_QSCACTREEP_cs)  , (uint8*)&Eep_Ram_s.QSCACTREEP_s                    ,4   , 0x00C8, 0x5CAB, FeeConf_FeeBlockConfiguration_QSCACTREEP          }, /* Configuration of block QSCACTREEP                     */
  { NULL_PTR                                          , (const uint8*)&(Eep_RepList_GlbDa_Block_cs)       , (const uint8*)&Eep_RepList_GlbDa_Block_cs          , (const uint8*)&Eep_RepList_GlbDa_Block_cs         , (uint8*)&Eep_Ram_s.GlbDa_Block_s                   ,4   , 0x00C6, 0xADFF, FeeConf_FeeBlockConfiguration_GlbDa_Block         }, /* Configuration of block GlbDa_Block                    */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_SLmpCtl_Oil_cs) , (const uint8*)&Eep_RepList_SLmpCtl_Oil_cs          , (const uint8*)&(Eep_FirstInitList_SLmpCtl_Oil_cs) , (uint8*)&Eep_Ram_s.SLmpCtl_Oil_s                   ,32  , 0x00C5, 0x4393, FeeConf_FeeBlockConfiguration_SLmpCtl_Oil         }, /* Configuration of block SLmpCtl_Oil                    */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_SLmpCtl_OilStatic_cs), (const uint8*)&Eep_RepList_SLmpCtl_OilStatic_cs    , (const uint8*)&(Eep_FirstInitList_SLmpCtl_OilStatic_cs), (uint8*)&Eep_Ram_s.SLmpCtl_OilStatic_s             ,8   , 0x00C9, 0x6C9B, FeeConf_FeeBlockConfiguration_SLmpCtl_OilStatic   }, /* Configuration of block SLmpCtl_OilStatic              */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_ThrVlv_OffsLrn_cs       , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.ThrVlv_OffsLrn_s                ,20  , 0x002E, 0xCFED, FeeConf_FeeBlockConfiguration_ThrVlv_OffsLrn      }, /* Configuration of block ThrVlv_OffsLrn                 */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_TrbCh_OffsLrn_cs        , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.TrbCh_OffsLrn_s                 ,12  , 0x002E, 0x63AD, FeeConf_FeeBlockConfiguration_TrbCh_OffsLrn       }, /* Configuration of block TrbCh_OffsLrn                  */
  { NULL_PTR                                          , (const uint8*)&(Eep_FirstInitList_SSwtSDat_cs)    , NULL_PTR                                           , (const uint8*)&(Eep_FirstInitList_SSwtSDat_cs)    , (uint8*)&Eep_Ram_s.SSwtSDat_s                      ,4   , 0x00C6, 0x64B5, FeeConf_FeeBlockConfiguration_SSwtSDat            }, /* Configuration of block SSwtSDat                       */
  { NULL_PTR                                          , Eep_DefaultValues_cau8                            , (const uint8*)&Eep_RepList_SupplyMem_cs            , Eep_DefaultValues_cau8                            , NULL_PTR                                           ,16  , 0x00E4, 0xDD40, FeeConf_FeeBlockConfiguration_SupplyMem           }, /* Configuration of block SupplyMem                      */
  { &Avs_EepInitValue_AvsNoPostDrive                  , (const uint8*)&(Eep_FirstInitList_AvsNoPostDrive_cs), (const uint8*)&Eep_RepList_AvsNoPostDrive_cs       , Eep_DefaultValues_cau8                            , (uint8*)&Eep_Ram_s.AvsNoPostDrive_s                ,40  , 0x0000, 0x1312, FeeConf_FeeBlockConfiguration_AvsNoPostDrive      }, /* Configuration of block AvsNoPostDrive                 */
  { NULL_PTR                                          , (const uint8*)&(Eep_RepList_DFES_Clear_cs)        , (const uint8*)&Eep_RepList_DFES_Clear_cs           , (const uint8*)&Eep_RepList_DFES_Clear_cs          , NULL_PTR                                           ,16  , 0x0001, 0x29AD, FeeConf_FeeBlockConfiguration_DFES_Clear          }, /* Configuration of block DFES_Clear                     */
  { &rba_EepAdaptDGS_EnvRamCB                         , NULL_PTR                                          , NULL_PTR                                           , NULL_PTR                                          , NULL_PTR                                           ,10240, 0x00C1, 0xD00F, FeeConf_FeeBlockConfiguration_Envram              } /* Configuration of block Envram                         */
};

#define RBA_EEPADAPTDGS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CONST_8
#include "rba_EepAdaptDGS_MemMap.h"
const uint8 Eep_DefaultValues_cau8[192]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}; /* Flash array containing defaultvalues for transparent access */
#define RBA_EEPADAPTDGS_STOP_SEC_CONST_8
#include "rba_EepAdaptDGS_MemMap.h"


#define RBA_EEPADAPTDGS_START_SEC_CONST_32
#include "rba_EepAdaptDGS_MemMap.h"
    /* Global Hash value over the whole layout. Normaly no flash constant is needed, because the generated define could also
 * be used in code, but for debugging I like constants in flash. */
    const uint32 Eep_GlobalLayoutHs_cu32 = 0xf1ee1d74ul;

    /* Pointer for diagnosis callback function */
    void (* const Eep_DiagClbck_pfct)(uint16 xBlkIdx_u16, uint8 xMode_e, uint8 stOrder_u8) = NULL_PTR;

#define RBA_EEPADAPTDGS_STOP_SEC_CONST_32
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
boolean rba_EepAdaptDGS_EnvRamCB(void)
{
    uint8 stReturn_u8;
    boolean flgRetval=TRUE;
    stReturn_u8 = Eep_PlaceOrder(EEP_ENVRAM, NULL_PTR, &Eep_OrderStat_u8, EEP_MODE_INVALIDATE);
    if ((stReturn_u8==EEP_MB_ACCEPTED)&&(Eep_OrderStat_u8==EEP_ORDSTAT_I_SUCCEEDED))
    {
        flgRetval = FALSE;
    }
    return flgRetval;
}
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
#endif
