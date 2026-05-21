/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  __
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *  C O R E
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "etc_inf.h"
#include "etc_priv.h"
#include "etc_auto_confpriv.h"

/*
 **************************************************************************************************
 * List of all Test IDs
 ***************************************************************************************************
*/
const Etc_TstId_t EtcId_CamPhaActrIntk_cs = {2};
const Etc_TstId_t EtcId_CamsftFineAdpnIntk_cs = {3};
const Etc_TstId_t EtcId_Etc_DfltTest_cs = {0};
const Etc_TstId_t EtcId_UEGO_EOL_TST_cs = {1};



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/** Number of configured tests that are used for ETC                                              */
const uint8 Etc_NumTst_u8 = 3;

/** Number of configured tests with use case Legacy that are used for ETC                                              */
const uint8 Etc_NumTstLegacy_u8 = 2;

/** Number of configured tests with use case Normal  that are used for ETC                                              */
const uint8 Etc_NumTstNormal_u8 = 2;

/** Size of the argument buffer                                                                   */
const uint8 Etc_ArgBuf_Size_cu8 = 1;

/** Argument buffer for dynamical test                                                            */
uint8 Etc_ArgBuf_a[1];

/** Size of the return value buffer                                                               */
const uint8 Etc_RetValBuf_Size_cu8 = 1;

/** Return value buffer                                                                           */
uint8 Etc_RetValBuf_a[1];

/** Array for requested tests                                                                     */
uint16 Etc_ReqTstId_a[4];

/** Array with currently running tests                                                            */
bool  Etc_TstCurRun_a[4];

#if(DIABAS_ETCINTSTATE_SC != 0)
/** Array with status of all requested tests                                                      */
bool  Etc_ReqTstStat_a[4];
#endif

/** Array with the return value pointer for each test                                             */
Etc_RetValBuf_t  Etc_RetValBufLst_a[4];

/** Buffer for storing the test IDs for the dynamical test                                        */
Etc_TstId_t Etc_DynTstIds_a[4];

/** Array carrying all tests that are requested for the dynamical test                            */
Etc_DynTstReq_t Etc_DynTstReqLst_a[4];

/** Legacy:                                                                                       */
/** 2                                                                                             */
/** Normal:                                                                                       */
/** 2                                                                                             */
/** ALL:                                                                                          */
/** 3                                                                                             */
/** Test data table, contains all configured engine tests with use case Legacy                    */
const Etc_TstDat_t Etc_TstDatTab_ca[2] = 
{
	//  TstStrt_pfn,                              TstStop_pfn,                              TstGetSt_pfn,                           TstGetAbrtReason_pfn, numPar_u8, numRetVal_u8, numRetValInst_u8 
	{ NULL,                                     NULL,                                     NULL,                                   NULL,                 0,         0,            0			},
	{ &UEGO_SRVTESTCLASS_IMPL_UEGO_GetStrtPerm, &UEGO_SRVTESTCLASS_IMPL_UEGO_GetStopPerm, &UEGO_SRVTESTCLASS_IMPL_UEGO_GetStatus, NULL,                 0,         0,            0			}
};
/** Test data table, contains all configured engine tests with use case Normal                    */
const Etc_TstDatNormal_t Etc_TstDatNormalTab_ca[2] = 
{
	//  TstStrt_pu16,                             TstStMsg_pu16,                      TstAbrtReason_pu16,                        
	{ &GEVCtl_stCamPhaActrIntk_StrtPermMsg,     &GEVCtl_stCamPhaActrIntk_StMsg,     &GEVCtl_stCamPhaActrIntk_AbrtReasonMsg			},
    { &GEVCtl_stCamsftFineAdpnIntk_StrtPermMsg, &GEVCtl_stCamsftFineAdpnIntk_StMsg, &GEVCtl_stCamsftFineAdpnIntk_AbrtReasonMsg }
};


/**  The below array gives information if the engine tests are to be stopped on broken
    communication                                                                                 */
/**  0: Test acts torque increasing and must be stopped on Communication Broken                   */
/**  1: Test acts not torque increasing and must be stopped on Communication Broken               */
/**  2: Test acts not torque increasing and must not be stopped on Communication Broken           */
/**  Index of array and engine test ID is one to one                                              */
const uint8 Etc_TstComBrkn_a[] = 
{
	1,
	1,
	1,
	1
};


/** Locking matrix for storing locking information of tests                                       */
const uint32 Etc_LockingMatrix_ca[] =
{
    0x88800000UL
};




