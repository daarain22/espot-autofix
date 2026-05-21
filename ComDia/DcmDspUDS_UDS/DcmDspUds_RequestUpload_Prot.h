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
* $Name______:DcmDspUds_RequestUpload_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_REQUESTUPLOAD_PROT_H
#define _DCMDSPUDS_REQUESTUPLOAD_PROT_H


/**
 ***************************************************************************************************
            RequestUpload (RequestUpload) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if (DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)

typedef struct
{
	uint32 dataRequestUploadMemoryRangeLow_u32;		 /*Lower memory address range allowed*/
	uint32 dataRequestUploadMemoryRangeHigh_u32;	 /*High memory address range allowed*/
	uint32 dataAllowedSec_u32;                  /* Allowed security*/
	uint8  dataMemoryValue_u8;				         /*Value of Memory Identifier to select the desired memory device*/
} Dcm_RequestUploadConfig_tst;

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern CONST(Dcm_RequestUploadConfig_tst, DCM_CONST) Dcm_RequestUploadConfig_cast [];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(uint16,DCM_CODE) Dcm_RequestUploadCalculateTableSize_u16(void);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#endif


#endif   /* _DCMDSPUDS_REQUESTUPLOAD_PROT_H */
#endif
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
