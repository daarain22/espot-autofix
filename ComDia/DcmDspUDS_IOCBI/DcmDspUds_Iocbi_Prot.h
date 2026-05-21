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
* $Name______:DcmDspUds_Iocbi_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_IOCBI_PROT_H
#define _DCMDSPUDS_IOCBI_PROT_H


/**
 ***************************************************************************************************
            Input Output Control By Identifier (IOCBI) service
 ***************************************************************************************************
 */

#if (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF)
typedef P2FUNC(Std_ReturnType,TYPEDEF,ReturnControlEcuAR32_pfct) (
										P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
										P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlEnableMaskRecord,
                                        P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlStatusRecord,
                                        P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                          );
typedef P2FUNC(Std_ReturnType,TYPEDEF,ResetToDefaultAR32_pfct) (
										P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
										P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlEnableMaskRecord,
                                        P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlStatusRecord,
                                        P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                          );
typedef P2FUNC(Std_ReturnType,TYPEDEF,FreezeCurrentStateAR32_pfct) (
										P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
										P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlEnableMaskRecord,
                                        P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlStatusRecord,
                                        P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                          );
typedef P2FUNC(Std_ReturnType,TYPEDEF,ShortTermAdjustmentAR32_pfct) (
                                        P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
                                        P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlEnableMaskRecord,
                                        P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlStatusRecord,
                                        P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                          );
typedef P2FUNC(Std_ReturnType,TYPEDEF,ReturnControlEcu1_pfct)
		                     (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
typedef P2FUNC(Std_ReturnType,TYPEDEF,ReturnControlEcu2_pfct)
		                     (VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
		                      P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);

typedef P2FUNC(Std_ReturnType,TYPEDEF, ResetToDefault1_pfct)
                             (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
typedef P2FUNC(Std_ReturnType,TYPEDEF, ResetToDefault2_pfct)
                             (VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
                              P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);

typedef P2FUNC(Std_ReturnType,TYPEDEF,FreezeCurrentState1_pfct)
                             (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
typedef P2FUNC(Std_ReturnType,TYPEDEF,FreezeCurrentState2_pfct)
                             (VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
                              P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);

typedef P2FUNC(Std_ReturnType,TYPEDEF,ShortTermAdjustment1_pfct)
                             (P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
                              P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
typedef P2FUNC(Std_ReturnType,TYPEDEF,ShortTermAdjustment2_pfct)
                             (P2CONST(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
                              VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
                              P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);

typedef P2FUNC(Std_ReturnType,TYPEDEF,ShortTermAdjustment3_pfct)
                             (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
                              P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);
typedef P2FUNC(Std_ReturnType,TYPEDEF,ShortTermAdjustment4_pfct)
                             (P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) ControlOptionRecord,
                              VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
                              P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode);

/* Definitions of states of IOCBI service */
typedef enum
{
    DCM_IOCBI_IDLESTATE,              		        /* Idle state */
    DCM_IOCBI_FCS_ACTIVE,						/* Freeze current state for a DID is active */
    DCM_IOCBI_FCS_PENDING,						/* Freeze current state for a DID is pending */
    DCM_IOCBI_RTD_ACTIVE,						/* Reset to default state for a DID is active */
    DCM_IOCBI_RTD_PENDING,         				/* Reset to default state for a DID is pending*/
    DCM_IOCBI_STA_ACTIVE,          				/* Short term adjustment for a DID is active */
    DCM_IOCBI_STA_PENDING,             			/* Short term adjustment for a DID is pending */
    DCM_IOCBI_RCE_ACTIVE,              			/* Return Control To Ecu for a DID is active*/
    DCM_IOCBI_RCE_PENDING,             			/* Return Control To Ecu for a DID is pending*/
    DCM_IOCBI_RCE_CANCEL                		/* Return Control To Ecu for a DID is cancelled*/
}Dcm_Dsp_IocbiDidStatus_ten;

/*Structure to store the index of IOCBI DIDs and their status*/
typedef struct
{
	uint16    	idxindex_u16;
	Dcm_Dsp_IocbiDidStatus_ten IocbiStatus_en;
} Dcm_Dsp_IocbiStatusType_tst;


/**
 **********************************************************************************************************************
		Array for storing Active IOCBI DIDs and their active status
 **********************************************************************************************************************
**/
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_Dsp_IocbiStatusType_tst,DCM_VAR) DcmDsp_IocbiStatus_array[DCM_CFG_NUM_IOCBI_DIDS];
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(void,DCM_CODE) Dcm_ResetActiveIoCtrl(VAR (uint32,AUTOMATIC) dataSessionMask_u32,
												 VAR (uint32,AUTOMATIC) dataSecurityMask_u32,
												 VAR (boolean,AUTOMATIC) flgSessChkReqd_b);

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif   /* _DCMDSPUDS_IOCBI_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.9.0.0; 0     30.12.2014 GET1COB
*   CSCRM00724044
* 
* AR40.8.0.0; 1     15.04.2014 GET1COB
*   CSCRM00652504
* 
* AR40.8.0.0; 0     04.04.2014 GIN9COB
*   CSCRM00644938
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00596919
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 4     17.05.2013 PJR4KOR
*   CSCRM00515022
*   After review and merger from cscrm to main branch
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
