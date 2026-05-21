/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef DELIB_ELECACTRTEST_H_
#define DELIB_ELECACTRTEST_H_

#if(COL_ETCACTROFSLRN_FEAT ||  COL_ETCACTRTST_FEAT)

typedef struct
{

  sint16 MaxSetpt;
  sint16 rTstrOfsLrn;
  const sint16 *rTstrOfsLrnCur;
  uint16 stOfsLrnEnvCond;
  uint16 TstrOfsLrnAbrt;
  DSM_FIdType tstrOfsLrn;
  DSM_FIdType tstrOfsLrnSysErr;
  DSM_FIdType tstrOfsLrnCmpl;
  bool stTstOfsLrnActv;
  uint8 stOfsLrnRet;
  uint8  t15_st;
  uint8  stTstrOfsLrn;
  Etc_TstId_t const *etcidOfsLrn;
}DELIB_ELECACTR_ETCOFSLRNMSG_IMPL;


typedef struct
{
  SrvB_SWTmrS16 tmrOfsLrn;
}DELIB_ELECACTR_ETCOFSLRNSTAT_IMPL;


typedef struct
{
  sint16 tiTstrOfsLrn_mp;
  uint8   stETCOfsRslt_mp;
}DELIB_ELECACTR_ETCOFSLRNMP_IMPL;

typedef struct
{
    DSM_FIdType ETCTstErr;
    DSM_FIdType Tst0;
    DSM_FIdType Tst1;
    DSM_FIdType Tst2;
    DSM_FIdType Tst3;
    DSM_FIdType NotAllTstcmpl;
    uint32 AbrtRsn;
    uint16 stTst;
    sint16 rTst_loc;
    const sint16 *rTstActr_Cur;
    const sint16 *rTstPs_Cur;
    uint16 stOfsLrnEnvCond;
    uint8 stMonRlsEnvCond;
    uint8 stmsg;
    uint8 stTstactv;
    uint8 TstRslt;
    Etc_TstId_t const *ETC_id;
}DELIB_ETCMSG_IMPL;

typedef struct
{
 SrvB_SWTmrS16 tmrETC;
}DELIB_ELECACTR_TSTSTAT_T_IMPL;

typedef struct
{
  sint16 tiOpnldC;
  sint16 tiTotActrTstC;
  sint16 tiTotPsTstC;
}DELIB_ELECACTR_TITSTCAL_T_IMPL;

typedef struct
{
   sint16 tiETCtmr_mp;
   uint8   stETCRslt_mp;
}DELIB_ELECACTR_TITST_MP_IMPL;

#endif /*(COL_ETCACTROFSLRN_FEAT ||  COL_ETCACTRTST_FEAT)*/

#endif /* DELIB_ELECACTRTST_H_ */
