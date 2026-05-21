
#ifndef _DELIB_STDACTRLIB_INF_H
#define _DELIB_STDACTRLIB_INF_H

#include "delib_glbdef.h"
#include "delib_glbsrvsnsrseln.h"


/**************************************** module_stOLCnf ********************************************/
#define DELIB_STDACTR_OL_STANDBY      0x01
#define DELIB_STDACTR_OL_ACTV         0x02
#define DELIB_STDACTR_OL_CONFIRMED    0x03


#if (COL_DIAFADEOUT_FEAT)
typedef struct
{
uint8 ActrElec_ctOLCnf;
uint8 ActrElec_stOLCnf;
uint8 ActrElec_stOLActv;
bool  ActrElec_stFidOlActv;
sint16 ActrElec_rpsOld;
sint16 ActrElec_tiSwtOff;
uint32 ActrElec_stMon;
sint16 rps_curr;
uint16 DevLib_stPwrStgEnaCond_loc;
DELib_Snsr_Info *diafadeout_snsrInfo;

} DELIB_DIAFADOUTMSG_IMPL;
#endif

typedef struct
{
DSM_DFCType ActrElec_SCB;
DSM_DFCType ActrElec_SCG;
DSM_DFCType ActrElec_Ol;
DSM_DFCType ActrElec_OlTmp;
DSM_FIdType FidPwrStgReEnaDis;
DSM_FIdType Fid_ActrElecOLActv;
}DELIB_STDDIAG_IMPL;
typedef struct
{
    sint16 Desired;
    sint16 Out;
    bool OnReq;
    bool OffReq;
    bool  stOff;
    bool  stRun;
    sint16 rMin;
    DELib_Snsr_Info *minRun_snsrInfo;

}DELIB_MINRUNTIME_MSG_IMPL;
#if ((COL_PWMOUTCAL_FEAT ==1))
typedef struct
{
sint16 ActrElec_rDesValOld;
sint16 ActrElec_rDesVal;
sint16 ActrElec_rMin;
sint16 ActrElec_rMax;
sint16 Epm_nEng_loc;
DELib_Snsr_Info *snsr_Info;
}DELIB_HLDMSG_IMPL;
#endif


#endif
