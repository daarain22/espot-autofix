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
* $Name______:DcmDspUds_Iocbi_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


#ifndef _DCMDSPUDS_IOCBI_PRIV_H
#define _DCMDSPUDS_IOCBI_PRIV_H


/**
 ***************************************************************************************************
            Input Output Control by Identifier Service  (IOCBI) service
 ***************************************************************************************************
 */

#if (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF)

/* Minimum request length of IOCBI service excluding SID */
/* 2 bytes - DID; 1 byte - InputOutputControlParameter */
#define DSP_IOCBI_MINREQLEN            0x03u

/* Definition of IOCBI service state machine values */
typedef enum
{
    DCM_IOCBI_IDLE = 1,          /* IOCBI service is IDLE, not processing any request   */
    DCM_IOCBI_CHKSUPPORT,
    DCM_IOCBI_CHKCOND,
    DCM_IOCBI_RUNNING,           /* IOCBI service is running, processing a request      */
    DCM_IOCBI_READSTREC
}Dcm_DspIOCBIStates_ten;

#define DCM_IOCBI_RETURNCONTROLTOECU  0x0u
#define DCM_IOCBI_RESETTODEFAULT      0x1u
#define DCM_IOCBI_FREEZECURRENTSTATE  0x2u
#define DCM_IOCBI_SHORTTERMADJUSTMENT 0x3u

#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR (uint16,DCM_VAR) Dcm_ReadSignalLength_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern FUNC (Std_ReturnType,DCM_CODE) Dcm_GetLengthOfSignal (P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA)	dataSigLength_u16);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif /* #if (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF) */

#endif /* #ifndef _DCMDSPUDS_IOCBI_PRIV_H */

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
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     16.09.2013 GIN9COB
*   CSCRM00557085:Clarify parameter ControlOptionRecord in API 
*   ShortTermAdjustment
* 
* AR40.7.0.0; 0     13.09.2013 GIN9COB
*   CSCRM00538420:IOCBI: correct position for session check / support of 
*   variable length signals
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.3.0.0; 2     12.12.2011 OPI2KOR
*   AR40.3.0.0 Code Freeze
* 
* AR40.3.0.0; 1     25.11.2011 AMN2KOR
*   DGS Pre Release AR40.1.1.0
* 
* AR40.3.0.0; 0     17.11.2011 SSI2KOR
*   Creation of AR40.3.0.0 branch
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
