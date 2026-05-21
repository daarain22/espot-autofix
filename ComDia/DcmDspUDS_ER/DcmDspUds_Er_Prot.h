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
* $Name______:DcmDspUds_Er_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_ER_PROT_H
#define _DCMDSPUDS_ER_PROT_H

#define DCM_NO_RESET                           0x00u
#define DCM_ENABLE_RAPID_POWER_SHUTDOWN_RESET  0x04u
#define DCM_DISABLE_RAPID_POWER_SHUTDOWN_RESET 0x05u

#if (DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF)
/* Definition of ECU reset service state machine values */
typedef enum
{
    DCM_ECURESET_IDLE=1,        /* Ecu Reset service is IDLE, not processing any resets */
    DCM_ECURESET_REQPERMISSION, /* State to check for reset permissions and send response */
#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
    DCM_ECURESET_WAIT,          /* State to jumpt o bootloader */
#endif
    DCM_ECURESET_SENDRESPONSE,  /* State to send ecu reset response */
    DCM_ECURESET_ERROR          /* Some error occurred during processing of Service */
}Dcm_EcuResetStateType_ten;

/**
 * @ingroup  DCMDSP_UDS_EXTENDED
 * Dcm_ResetForBootType:\n
 * DCM_RESET_NO_BOOT = 0,    This reset Type doesn't allow to jump to Bootloader \n
 * DCM_RESET_SYS_BOOT,       This reset Type allows to jump to OEM Bootloader \n
 * DCM_SYS_BOOT,             This reset Type allows to jump to System Supplier Bootloader \n
 * DCM_RESET_DRIVE_TO_DRIVE  This reset Type allows to jump from Drive to Drive
 */
typedef enum
{
    DCM_RESET_NO_BOOT = 0, /* This reset Type doesn't allow to jump to Bootloader */
    DCM_RESET_OEM_BOOT,    /* This reset Type allows to jump to OEM Bootloader */
    DCM_RESET_SYS_BOOT,     /* This reset Type allows to jump to System Supplier Bootloader */
    DCM_RESET_DRIVE_TO_DRIVE /* This reset Type allows to jump from Drive to Drive */
}Dcm_ResetForBootType;

#define DCM_START_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_EcuResetStateType_ten,       DCM_VAR  ) Dcm_stEcuResetState_en; /*State machine control variable for ECU Reset service*/
#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_INIT_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint8            ,           DCM_VAR  ) Dcm_dataEcuRType_u8;     /* Variable to store the received reset type */
#define DCM_STOP_SEC_VAR_INIT_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
typedef struct
{
#if((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_1_4))
	uint8 dataResetMode_u8;   /* RTE Mode for DcmEcuReset */
#endif
    uint8 dataResetLevel_u8;        /* Ecu Reset Type     */
    Dcm_ResetForBootType  resetForBoot;
}
Dcm_DspEcuReset_tst;
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern CONST(Dcm_DspEcuReset_tst, DCM_CONST)Dcm_DspEcuResetType_cast[DCM_CFG_DSP_NUMRESETTYPE];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED == DCM_PRV_AR_3_1_4))
#if(DCM_CFG_DSP_ECURESET_RTE_ENABLED != DCM_CFG_OFF)
#if(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)
typedef P2FUNC(Std_ReturnType,TYPEDEF,Dcm_Rte_EcuResetCtl) (
		                                       VAR(uint8, AUTOMATIC) resetType,
		                                       CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode
                                             );
#else
typedef P2FUNC(Std_ReturnType,TYPEDEF,Dcm_Rte_EcuResetCtl) (
		                                       VAR(uint8, AUTOMATIC) ResetType,
		                                       CONSTP2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode
                                             );
#endif
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_Rte_EcuResetCtl,DCM_CONST) Dcm_Dsp_EcuRPorts_a[DCM_CFG_DSP_ECUR_NUM_PORTS];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif
#endif
#endif /* #ifndef _DCMDSPUDS_ER_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00688177
* 
* AR40.7.0.0; 3     12.12.2013 GET1COB
*   CSCRM00602901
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
* AR40.6.0.0; 2     12.06.2013 GET1COB
*   CSCRM00514702: Misra Warnings Removal
* 
* AR40.6.0.0; 1     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 4     15.01.2013 GET1COB
*   CSCRM00487872
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
