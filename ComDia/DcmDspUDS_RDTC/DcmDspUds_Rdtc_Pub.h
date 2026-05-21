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
* $Name______:DcmDspUds_Rdtc_Pub$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RDTC_PUB_H
#define _DCMDSPUDS_RDTC_PUB_H


/**
 ***************************************************************************************************
            Read DTC info (RDTC) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_READDTCINFORMATION_ENABLED != DCM_CFG_OFF)
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Dcm_Dsp_RDTCInfoType: Configuration of Read DTC Information\n
 * P2FUNC(void,TYPEDEF,SubFunc_fp) (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA)); Function pointer for the subfunction\n
 * uint8    SubFuncLevel_u8;        SubFunction Level
 */

typedef struct
{
    P2FUNC(void,TYPEDEF,SubFunc_fp) (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA));/* Function pointer for the subfunction             */
    uint8    SubFuncLevel_u8;                    /* SubFunction Level                                */
    boolean isDspRDTCSubFnc_b;				 	/* Is Dsp RDTC function or not*/
}Dcm_Dsp_RDTCInfoType;
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern CONST(Dcm_Dsp_RDTCInfoType,DCM_CONST) DcmDspRDTCInfo[DCM_CFG_NUMRDTCSUBFUNC];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if((DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RDTCPAGEDBUFFERSUPPORT != DCM_CFG_OFF) &&\
    ((DCM_CFG_DSP_RDTCSUBFUNC_0x02_ENABLED != DCM_CFG_OFF)||\
    (DCM_CFG_DSP_RDTCSUBFUNC_0x0A_ENABLED != DCM_CFG_OFF) || \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x15_ENABLED != DCM_CFG_OFF) ||\
    (DCM_CFG_DSP_RDTCSUBFUNC_0x08_ENABLED != DCM_CFG_OFF) ||\
	/* FC_VariationPoint_START */ \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x13_ENABLED != DCM_CFG_OFF)||\
	/* FC_VariationPoint_END */ \
    (DCM_CFG_DSP_RDTCSUBFUNC_0x0F_ENABLED != DCM_CFG_OFF)||\
    (DCM_CFG_DSP_RDTCSUBFUNC_0x14_ENABLED != DCM_CFG_OFF)))
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Dcm_Dsp_RDTCUpdatePage : This function is used to update the Page length and the Response buffer pointer .\n
 *
 * @param[in]       PageBufPtr    Pointer to response buffer\n
 * @param[in]       PageLen       Page length which can be filled\n
 *
 * @retval          None
 *
 */
extern FUNC(void,DCM_CODE) Dcm_Dsp_RDTCUpdatePage(
                                                    VAR(Dcm_MsgType,AUTOMATIC) PageBufPtr,
                                                    VAR(Dcm_MsgLenType,AUTOMATIC) PageLen
                                                 );
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Dcm_Dsp_RDTCFillZero      :Used in  paged buffering to fill the  free space in  page buffer with Zeros.\n
 * @param[in]  RemTotalResLen: Remaining response bytes \n
 */
extern FUNC(void,DCM_CODE) Dcm_Dsp_RDTCFillZero (VAR(Dcm_MsgLenType,AUTOMATIC) RemTotalResLen);
extern FUNC(boolean,DCM_CODE) Dcm_IsProtocolIPCanFD(void);

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#endif  /* End of DCM_CFG_DSP_READDTCINFORMATION_ENABLED */

#endif /* _DCMDSPUDS_RDTC_PUB_H  */
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     17.06.2015 GET1COB
*   CSCRM00765070
* 
* AR40.8.0.0; 0     03.04.2014 CRA4KOR
*   CSCRM00631437
* 
* AR40.7.0.0; 4     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 3     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 2     17.10.2013 GIN9COB
*   CSCRM00494647:Vendor Specific RDTC
* 
* AR40.7.0.0; 1     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.7.0.0; 0     16.08.2013 GIN9COB
*   CSCRM00472474 : Session Security Optimization
* 
* AR40.6.0.0; 4     12.06.2013 GET1COB
*   CSCRM00514702: Misra Warnings Removal
* 
* AR40.6.0.0; 3     24.05.2013 GET1COB
*   Integration fixes
* 
* AR40.6.0.0; 2     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
