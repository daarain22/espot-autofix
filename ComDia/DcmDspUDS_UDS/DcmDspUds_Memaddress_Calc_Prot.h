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
* $Name______:DcmDspUds_Memaddress_Calc_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_MEMADDRESS_CALC_PROT_H
#define _DCMDSPUDS_MEMADDRESS_CALC_PROT_H


/**
 *********************************************************************************************************************
           Used by Read Memory By Address (RMBA)/Write Memory By Address (RMBA) service/ RequestUpload Service (0x35)/TransferData Service (0x36)
 *********************************************************************************************************************
 */

#if ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && ((DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF) || \
													   (DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)|| \
                                                       (DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)       || \
                                                       (DCM_CFG_DSP_TRANSFERDATA_ENABLED !=DCM_CFG_OFF)))

#if (DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)
typedef struct
{
    uint32 dataMemoryAddress_u32;          /* Memory address requested by RequestUpload service from where the data has to be read */
    uint32 dataMemorySize_u32;         /* Memory size requested bu RequestUpload service */
    uint32 dataMaxBlockLength_u32;               /* The max block length returned for RequestUpload service from ECU */
    uint32 nrMaxBlockSequenceNum_u32;
    uint8  dataMemoryIdentifier_u8;          /* Memory identifier requested by requestUpload service */
    boolean isUploadStarted_b;                 /* Flag to indicate whether RequestUpload request is received before TransferData service request */
} Dcm_DataTransfer_tst;
extern VAR(Dcm_DataTransfer_tst,AUTOMATIC) Dcm_DataTransfer_st;
#endif

#if(DCM_CFG_DSP_TRANSFERDATA_ENABLED != DCM_CFG_OFF)
typedef struct
{
    uint32 dataUploadedDataLength_u32;             /* The variable to hold the total length of data uploaded to the client */
    uint32 nrCompletedTransfer_u32;                 /* Number of transfer data calls completed */
    uint32 cntCurrentBlockCount;

} Dcm_TransferData_tst;
extern VAR (Dcm_TransferData_tst,DCM_VAR) Dcm_TransferData_st;

#endif

#if (DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(void,DCM_CODE) Dcm_DspDeactivateRequestUploadPermission(void);
extern FUNC(void,DCM_CODE) Dcm_DspActivateRequestUploadPermission(void);
extern FUNC(boolean,DCM_CODE) Dcm_GetRequestUploadStatus(void);
extern FUNC(uint32,DCM_CODE) Dcm_GetMaxTranferRequestNumber(void);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(void,DCM_CODE) Dcm_GetMemoryInfo(VAR(uint8,AUTOMATIC) dataSize_u8,
											 P2CONST (uint8,AUTOMATIC,DCM_INTERN_DATA) adrReqBuf_pcu8,
											 P2VAR (uint32,AUTOMATIC,DCM_INTERN_DATA) adrMemAddrLength_pu32);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif

#endif   /* _DCMDSPUDS_MEMADDRESS_CALC_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 2     05.12.2012 PJR4KOR
*   QAC Warning fixes
* 
* AR40.5.0.0; 1     26.10.2012 PJR4KOR
*   CSCRM00433821------->After Review updated
* 
* AR40.5.0.0; 0     16.10.2012 PJR4KOR
*   CSCRM00433821
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
