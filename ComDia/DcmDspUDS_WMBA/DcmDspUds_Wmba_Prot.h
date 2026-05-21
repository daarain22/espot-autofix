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
* $Name______:DcmDspUds_Wmba_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_WMBA_PROT_H
#define _DCMDSPUDS_WMBA_PROT_H


/**
 ***************************************************************************************************
            Write Memory By Address (WMBA) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if (DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)

#include "DcmDspUds_Memaddress_Calc_Prot.h"

typedef struct
{
	uint32 dataWriteMemoryRangeLow_u32;		/*Lower memory address range allowed for writing*/
	uint32 dataWriteMemoryRangeHigh_u32;	/*High memory address range allowed for writing*/
	uint32 dataAllowedSecWrite_u32;         /* Allowed security levels(for writing) */
	uint32 dataAllowedSessWrite_u32;        /* Allowed session (for writing)*/
	P2FUNC(Std_ReturnType,TYPEDEF,adrUserMemWriteModeRule_pfct)(P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8,VAR(uint32,AUTOMATIC) adrMemoryAddress_u32,VAR(uint32,AUTOMATIC) dataDataLength_u32,VAR(Dcm_Direction_t,AUTOMATIC) dataDirection_en); /* User Mode rule check function pointer */
#if (DCM_CFG_DSP_MODERULEFORWRITEMEMORY != DCM_CFG_OFF)
	P2FUNC(boolean,TYPEDEF,addrWmbaModeRuleChkFnc_pfct)(P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8); /* Mode rule check function pointer */
#endif
	uint8 dataMemoryValue_u8;				/*Value of Memory Identifier to select the desired memory device*/
} Dcm_WMBAConfig_tst;
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern CONST(Dcm_WMBAConfig_tst, DCM_CONST) Dcm_WMBAConfig_cast [];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC(uint16,DCM_CODE) Dcm_WmbacalculateTableSize_u16(void);

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#endif


#endif   /* _DCMDSPUDS_WMBA_PROT_H */
#endif
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     12.05.2015 SUL8KOR
*   CSCRM00848543
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.8.0.0; 1     19.05.2014 GET1COB
*   CSCRM00653655
* 
* AR40.8.0.0; 0     14.02.2014 GET1COB
*   CSCRM00600136
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     14.11.2013 GIN9COB
*   CSCRM00586062
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 1     17.04.2013 CRA4KOR
*   CSCRM00510364
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
