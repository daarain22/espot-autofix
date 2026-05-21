/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:H$
* $Name______:DcmDspUds_Rdbi_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RDBI_PROT_H
#define _DCMDSPUDS_RDBI_PROT_H


/**
 ***************************************************************************************************
            Read Data By Identifier (RDBI) service
 ***************************************************************************************************
 */

#if (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)

#define DCM_RDBI_SIZE_DID            (0x02u) /* Minimum length of request for RDBI */

/* Definitions of states of RDBI service */
typedef enum
{
    DCM_RDBI_IDLE,                      /* Idle state */
    DCM_RDBI_NEG_RESP,
    DCM_RDBI_PROCESS_NEW_DID,           /* "process new DID"  state */
    DCM_RDBI_CHECK_READACCESS,          /* "Check read access" state */
    DCM_RDBI_CHECK_CONDITIONS,          /* "Check conditions" state */
    DCM_RDBI_GET_LENGTH,                /* "Get length" state */
    DCM_RDBI_GET_DATA                   /* "Get data" state */
}Dcm_StRdbi_ten;
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint16             ,DCM_VAR) Dcm_RdbiReqDidNb_u16; /* Number of requested DIDs          */
extern VAR(uint16             ,DCM_VAR) Dcm_NumOfIndices_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_StRdbi_ten     ,DCM_VAR) Dcm_stRdbi_en;           /* State of RDBI state machine        */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR (uint32            ,DCM_VAR) Dcm_TotalLength_u32;
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* Condition Check Read Function Pointer Types */



typedef enum {
  DCM_LENCALC_RETVAL_OK,
  DCM_LENCALC_RETVAL_ERROR,
  DCM_LENCALC_RETVAL_PENDING
}
Dcm_LenCalcRet_ten;

typedef enum {
  DCM_LENCALC_STATUS_INIT,
  DCM_LENCALC_STATUS_GETINDEX,
  DCM_LENCALC_STATUS_GETLENGTH,
  DCM_LENCALC_STATUS_GETSUPPORT
}
Dcm_LenCalc_ten;
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_LenCalc_ten, DCM_VAR) Dcm_StLenCalc_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern P2VAR(uint8,DCM_VAR,DCM_INTERN_DATA) Dcm_IdxList_pu8;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint32 ,DCM_VAR)  Dcm_NumberOfBytesInResponse_u32;
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint16 ,DCM_VAR)  Dcm_NumberOfProcessedDIDs_u16;
extern VAR(uint16 ,DCM_VAR)  Dcm_NumberOfAcceptedDIDs_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR (Dcm_OpStatusType, DCM_VAR) Dcm_DspReadDidOpStatus_u8;	/* Variable to store the opstatus*/
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Dcm_LenCalcRet_ten,DCM_CODE) Dcm_DspGetTotalLengthOfDIDs_en(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) adrSourceIds_pu8,
                                                             VAR(uint16,AUTOMATIC) nrDids_u16,
                                                             P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) adrNumOfIndices_pu16,
                                                             P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) adrTotalLength_pu32,
                                                             P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
typedef enum
  {
    DCM_GETDATA_RETVAL_OK,
    DCM_GETDATA_RETVAL_INTERNALERROR,
    DCM_GETDATA_RETVAL_PENDING,
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
    DCM_GETDATA_PAGED_BUFFER_TX,
#endif
    DCM_GETDATA_RETVAL_INVALIDCONDITIONS
  } Dcm_GetDataRet_ten;

#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
  /**
   * @ingroup DCM_H
   * This macro will be RDBI service for paged buffer handling and used to transmit data available within the current page
   *
   *
   * DCM_E_REQUEST_PROCESS_COMPLETED\n
   *
   *
   */
  #ifndef DCM_E_DATA_PAGE_FILLED
  #define DCM_E_DATA_PAGE_FILLED  45u
  #endif
#endif

typedef enum
  {
    DCM_GETDATA_STATUS_INIT,
    DCM_GETDATA_STATUS_GETLENGTH,
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
    DCM_GETDATA_STATUS_TRANSMITPAGE,
#endif
    DCM_GETDATA_STATUS_GETDATA
  } Dcm_GetData_ten;
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_GetData_ten, DCM_VAR) Dcm_GetDataState_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint16 ,DCM_VAR)  Dcm_GetDataNumOfIndex_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint32 ,DCM_VAR)  Dcm_GetDataTotalLength_u32;
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
FUNC(Dcm_GetDataRet_ten,DCM_CODE) Dcm_GetData_en(P2CONST(uint8, AUTOMATIC,DCM_INTERN_CONST) adrIdBuffer_pcu8,
                                            P2VAR(uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8,
                                            VAR(uint16,DCM_INTERN_DATA) nrIndex_u16,
                                            P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8
                                            );
#else
FUNC(Dcm_GetDataRet_ten,DCM_CODE) Dcm_GetData_en(P2CONST(uint8, AUTOMATIC,DCM_INTERN_CONST) adrIdBuffer_pcu8,
                                            P2VAR(uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8,
                                            VAR(uint16,DCM_INTERN_DATA) nrIndex_u16,
                                            P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8,
                                            VAR(uint32,DCM_INTERN_DATA) adrTotalLength_pu32);

#endif
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif


#endif   /* _DCMDSPUDS_RDBI_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.9.0.0; 0     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.8.0.0; 0     21.02.2014 PJR4KOR
*   CSCRM00615687
* 
* AR40.7.0.0; 5     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 4     13.11.2013 GIN9COB
*   CSCRM00588368
* 
* AR40.7.0.0; 3     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 2     18.09.2013 PJR4KOR
*   CSCRM00516378
* 
* AR40.7.0.0; 1     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.7.0.0; 0     19.08.2013 PJR4KOR
*   CSCRM00555750_CSCRM00537883
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
