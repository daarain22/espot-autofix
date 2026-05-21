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
* $Name______:DcmDspUds_Seca_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_SECA_PRIV_H
#define _DCMDSPUDS_SECA_PRIV_H



/**
 ***************************************************************************************************
            SECA service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)

/* Definitions of States of SECA service */
typedef enum
{
    DCM_DSP_SECA_REQUEST,                          /* Tester Request state (Seed / Key) */
    DCM_DSP_SECA_GENSEED,                         /* State in which seed is sent to Tester */
    DCM_DSP_SECA_COMPAREKEY ,                       /* State to compare the key */
    DCM_DSP_SECA_PENDING,						/*State in which NvM update is going on*/
    DCM_DSP_SECA_PROCESSING						/*Once the NVM updation is done,seca will move to this state and processes the request further*/
}Dcm_Dsp_SecaStates_ten;

#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_Dsp_SecaStates_ten,DCM_VAR) Dcm_DspSecaStatus_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(boolean, DCM_VAR) Dcm_DspChgSecLevel_b;
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint8,  DCM_VAR) Dcm_DspSecTabIdx_u8;
extern VAR(uint8,  DCM_VAR) Dcm_DspSecAccType_u8;
extern VAR(boolean, DCM_VAR)  newvariable;      /* Security Access type requested */
extern VAR (Dcm_OpStatusType, DCM_VAR) Dcm_DspSecaOpStatus_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#endif   /* _DCMDSPUDS_SECA_PRIV_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.8.0.0; 0     14.07.2014 GET1COB
*   CSCRM00677323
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
* AR40.6.0.0; 1     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.6.0.0; 0     15.02.2013 GET1COB
*   CSCRM00382205
* 
* AR40.5.0.0; 1     30.10.2012 GIN9COB
*   CSCRM00445869
* 
* AR40.5.0.0; 0     16.10.2012 MER3KOR
*   AR40.5.0.0
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
