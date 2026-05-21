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
* $Name______:DcmDspUds_CC_Pub$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_CC_PUB_H
#define _DCMDSPUDS_CC_PUB_H


/**
 ***************************************************************************************************
            Communication Control service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF)
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Dcm_Dsld_SpecificSubnetInfo:Structure contains information about the specific subnets supported by DCM.\n
 * P2FUNC(Std_ReturnType,TYPEDEF,switch_fp)	(VAR(Dcm_CommunicationModeType,AUTOMATIC)); Function pointer to the Schm_switch function.\n
 * P2FUNC(boolean,TYPEDEF,checkmode_fp)	(void);Pointer to function to check whether the ComMCahnnel is in the default mode.\n
 * NetworkHandleType 	SpecificSubNetId_u8; Subnet ID\n
 * uint8   				SpecificComMChannelId; ComM channel ID of the subnet
 */
typedef struct
{
#if((DCM_CFG_RTESUPPORT_ENABLED!=DCM_CFG_OFF) && ((DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4)))
	P2FUNC(Std_ReturnType,TYPEDEF,switch_fp)	(VAR(Dcm_CommunicationModeType,AUTOMATIC));
	P2FUNC(boolean,TYPEDEF,checkmode_fp)	(void);
#endif
	NetworkHandleType 						SpecificSubNetId_u8;
	uint8   								SpecificComMChannelId;
}Dcm_Dsld_SpecificSubnetInfo;

/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Dcm_Dsld_AllChannelsInfoType:Structure contains information about ComMChannels supported by DCM.\n
 * P2FUNC(Std_ReturnType,TYPEDEF,switch_fp)	(VAR(Dcm_CommunicationModeType,AUTOMATIC)); Function pointer to the Schm_switch function.\n
 * P2FUNC(boolean,TYPEDEF,checkmode_fp)	(void);Pointer to function to check whether the ComMCahnnel is in the default mode.\n
 * uint8   				AllComMChannelId; ComM channel ID
 */
typedef struct
{
#if((DCM_CFG_RTESUPPORT_ENABLED!=DCM_CFG_OFF) && ((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4)))
	P2FUNC(Std_ReturnType,TYPEDEF,switch_fp)	(VAR(Dcm_CommunicationModeType,AUTOMATIC));
	P2FUNC(boolean,TYPEDEF,checkmode_fp)	(void);
#endif

	uint8   AllComMChannelId;
}Dcm_Dsld_AllChannelsInfoType;

#if ( DCM_CFG_NUM_SPECIFIC_SUBNETS != 0 )
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Stucture array to store specific subent info.
 */
extern CONST (Dcm_Dsld_SpecificSubnetInfo, DCM_CONST) Dcm_specific_subnet_table[DCM_CFG_NUM_SPECIFIC_SUBNETS];
#define DCM_STOP_SEC_CONST_UNSPECIFIED/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Stucture array to store  ComM channels info which are referred in DCM.
 */
extern CONST(Dcm_Dsld_AllChannelsInfoType, DCM_CONST) Dcm_AllChannels_ForModeInfo[DCM_CFG_NUM_ALLCHANNELS_MODE_INFO];
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if(DCM_CFG_DSP_MODERULEFORCC != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Pointer to the function which checks whether the mode rule is failed or not.
 */
extern P2FUNC(boolean,DCM_APPL_CODE,Dcm_ComMReEnableModeRuleRef) (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8);

#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Pointer to the user function which checks whether the mode rule is failed or not.
 */
extern P2FUNC(Std_ReturnType,DCM_APPL_CODE,Dcm_ComMUserReEnableModeRuleRef) (void);
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif   /* _DCMDSPUDS_CC_PUB_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.8.0.0; 4     19.05.2014 GET1COB
*   CSCRM00653655
* 
* AR40.8.0.0; 3     15.04.2014 GET1COB
*   CSCRM00656134
* 
* AR40.8.0.0; 2     03.04.2014 GET1COB
*   CSCRM00642841
* 
* AR40.8.0.0; 1     02.04.2014 GIN9COB
*   CSCRM00644930
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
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
* AR40.6.0.0; 4     12.06.2013 GET1COB
*   CSCRM00514702: Misra Warnings Removal
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
