/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/



#include "Std_Types.h"
#include "FlashConfig.h"
#include "CBFlashBlock.h"
#include "CBFlashSubBlock.h"

#include "rba_MemLay.h"
#include "rba_CBConf.h"
#include "CBFlashTypeFls.h"
#include "CBVerifyEcuSecu.h"
#include "CBVerifyInternalCRC32.h"
#include "CBVerifyInfoBlock.h"
#include "rba_BootCtrl.h"










/**
 * List of all known flash Driver types
 */
FlashConfig_FlashDriverType_t FlashConfig_flashDriverTypes[]=
{
	{FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR},
	{FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING,NULL_PTR},

};

/**
 * List of all known validator Driver types
 */
FlashConfig_ValidatorTypes_t FlashConfig_validatorTypes[3]=
{
	{FLASHCONFIG_VALIDATOR_CBVERIFYCRC32,NULL_PTR},
	{FLASHCONFIG_VALIDATOR_CBVERIFYINFOBLOCK,NULL_PTR},
	{FLASHCONFIG_VALIDATOR_CBVERIFYECUSECU,NULL_PTR},

};



/*cbBlock : The ERASE Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t cbBlockSubEraseBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	
	{RBA_MEMLAY_CB_START,CALC_LENGTH(RBA_MEMLAY_CB_START,RBA_MEMLAY_CB_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,0,NULL_PTR,NULL_PTR},
	

};

/*cbBlock : The Programming Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t cbBlockSubProgramBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_CB_START,CALC_LENGTH(RBA_MEMLAY_CB_START,RBA_MEMLAY_CB_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING,NULL_PTR,NULL_PTR},
	
};

/*cbBlock : The Verification Sub blocks configared*/
CBFlashSubBlock_VerificationConfig_t cbBlockSubValidationBlocksCRC32[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_CB_START,CALC_LENGTH(RBA_MEMLAY_CB_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};

CBFlashSubBlock_VerificationConfig_t cbBlockSubValidationBlocksInfoBlock[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_CB_START,CALC_LENGTH(RBA_MEMLAY_CB_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};

CBFlashSubBlock_VerificationConfig_t cbBlockSubValidationBlocksHSM[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{0,CALC_LENGTH(0,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};


/*cbBlock : The VerificationList configared*/
CBFlashBlock_VerificationConfigList_t cbBlockValidations[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{cbBlockSubValidationBlocksCRC32, sizeof(cbBlockSubValidationBlocksCRC32) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYCRC32 },
	{cbBlockSubValidationBlocksInfoBlock, sizeof(cbBlockSubValidationBlocksInfoBlock) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYINFOBLOCK },
	{cbBlockSubValidationBlocksHSM, sizeof(cbBlockSubValidationBlocksHSM) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYECUSECU },
	
};

/*cbBlock : The Validation Marker configared*/
CBMarker_Marker_t cbBlockValidationMarker[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{(uint32)RBA_MEMLAY_CB_START+((uint32)(&rba_MemLay_PrologASW0_cst.rba_MemLay_InfoBlock_cst.xValidPattern_u32)-RBA_MEMLAY_ASW0_START),256,NULL_PTR,&cbBlockSubProgramBlocks[0]},
	
};
/*cbBlock : The Invalidation Marker configared*/
CBMarker_Marker_t cbBlockInvalidationMarker[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{

	{(uint32)RBA_MEMLAY_CB_START+((uint32)(&rba_MemLay_PrologASW0_cst.rba_MemLay_InfoBlock_cst.xInvalidPat_u32)-RBA_MEMLAY_ASW0_START),32,NULL_PTR,&cbBlockSubProgramBlocks[0]},
	
};
/*cb2Block : The ERASE Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t cb2BlockSubEraseBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	
	{RBA_MEMLAY_ASW1_START,CALC_LENGTH(RBA_MEMLAY_ASW1_START,RBA_MEMLAY_ASW1_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,0,NULL_PTR,NULL_PTR},
	

};

/*cb2Block : The Programming Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t cb2BlockSubProgramBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_BOOTCTRL_CB2START,CALC_LENGTH(RBA_BOOTCTRL_CB2START,(RBA_BOOTCTRL_CB2START+(CALC_LENGTH(RBA_MEMLAY_CB_START,RBA_MEMLAY_CB_END)-1))),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING,NULL_PTR,NULL_PTR},
	
};

/*cb2Block : The Verification Sub blocks configared*/
CBFlashSubBlock_VerificationConfig_t cb2BlockSubValidationBlocksInfoBlock[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_BOOTCTRL_CB2START,CALC_LENGTH(RBA_BOOTCTRL_CB2START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};


/*cb2Block : The VerificationList configared*/
CBFlashBlock_VerificationConfigList_t cb2BlockValidations[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{cb2BlockSubValidationBlocksInfoBlock, sizeof(cb2BlockSubValidationBlocksInfoBlock) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYINFOBLOCK },
	
};

/*cb2Block : The Validation Marker configared*/
/*cb2Block : The Invalidation Marker configared*/
/*aswBlock : The ERASE Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t aswBlockSubEraseBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	
	{RBA_MEMLAY_ASW0_START,CALC_LENGTH(RBA_MEMLAY_ASW0_START,RBA_MEMLAY_ASW0_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,0,NULL_PTR,NULL_PTR},
	{RBA_MEMLAY_ASW1_START,CALC_LENGTH(RBA_MEMLAY_ASW1_START,RBA_MEMLAY_ASW1_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,0,NULL_PTR,NULL_PTR},
	

};

/*aswBlock : The Programming Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t aswBlockSubProgramBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_ASW0_START,CALC_LENGTH(RBA_MEMLAY_ASW0_START,RBA_MEMLAY_ASW0_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING,NULL_PTR,NULL_PTR},
	{RBA_MEMLAY_ASW1_START,CALC_LENGTH(RBA_MEMLAY_ASW1_START,RBA_MEMLAY_ASW1_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING,NULL_PTR,NULL_PTR},
	
};

/*aswBlock : The Verification Sub blocks configared*/
CBFlashSubBlock_VerificationConfig_t aswBlockSubValidationBlocksCRC32[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_ASW0_START,CALC_LENGTH(RBA_MEMLAY_ASW0_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	{RBA_MEMLAY_ASW1_START,CALC_LENGTH(RBA_MEMLAY_ASW1_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};

CBFlashSubBlock_VerificationConfig_t aswBlockSubValidationBlocksInfoBlock[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_ASW0_START,CALC_LENGTH(RBA_MEMLAY_ASW0_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	{RBA_MEMLAY_ASW1_START,CALC_LENGTH(RBA_MEMLAY_ASW1_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};

CBFlashSubBlock_VerificationConfig_t aswBlockSubValidationBlocksHSM[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{0,CALC_LENGTH(0,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};


/*aswBlock : The VerificationList configared*/
CBFlashBlock_VerificationConfigList_t aswBlockValidations[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{aswBlockSubValidationBlocksCRC32, sizeof(aswBlockSubValidationBlocksCRC32) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYCRC32 },
	{aswBlockSubValidationBlocksInfoBlock, sizeof(aswBlockSubValidationBlocksInfoBlock) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYINFOBLOCK },
	{aswBlockSubValidationBlocksHSM, sizeof(aswBlockSubValidationBlocksHSM) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYECUSECU },
	
};

/*aswBlock : The Validation Marker configared*/
CBMarker_Marker_t aswBlockValidationMarker[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{(uint32)&rba_MemLay_PrologASW0_cst.rba_MemLay_InfoBlock_cst.xValidPattern_u32,256,NULL_PTR,&aswBlockSubProgramBlocks[0]},
	{(uint32)&rba_MemLay_PrologASW1_cst.rba_MemLay_InfoBlock_cst.xValidPattern_u32,256,NULL_PTR,&aswBlockSubProgramBlocks[1]},
	
};
/*aswBlock : The Invalidation Marker configared*/
CBMarker_Marker_t aswBlockInvalidationMarker[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{

	{(uint32)&rba_MemLay_PrologASW0_cst.rba_MemLay_InfoBlock_cst.xInvalidPat_u32,32,NULL_PTR,&aswBlockSubProgramBlocks[0]},
	{(uint32)&rba_MemLay_PrologASW1_cst.rba_MemLay_InfoBlock_cst.xInvalidPat_u32,32,NULL_PTR,&aswBlockSubProgramBlocks[1]},
	
};
/*dsBlock : The ERASE Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t dsBlockSubEraseBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	
	{RBA_MEMLAY_VDS_START,CALC_LENGTH(RBA_MEMLAY_VDS_START,RBA_MEMLAY_VDS_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,0,NULL_PTR,NULL_PTR},
	{RBA_MEMLAY_DS0_START,CALC_LENGTH(RBA_MEMLAY_DS0_START,RBA_MEMLAY_DS0_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,0,NULL_PTR,NULL_PTR},
	

};

/*dsBlock : The Programming Sub blocks configared*/
CBFlashSubBlock_ProgConfig_t dsBlockSubProgramBlocks[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_VDS_START,CALC_LENGTH(RBA_MEMLAY_VDS_START,RBA_MEMLAY_VDS_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING,NULL_PTR,NULL_PTR},
	{RBA_MEMLAY_DS0_START,CALC_LENGTH(RBA_MEMLAY_DS0_START,RBA_MEMLAY_DS0_END),FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS,NULL_PTR,FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING,NULL_PTR,NULL_PTR},
	
};

/*dsBlock : The Verification Sub blocks configared*/
CBFlashSubBlock_VerificationConfig_t dsBlockSubValidationBlocksCRC32[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_DS0_START,CALC_LENGTH(RBA_MEMLAY_DS0_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	{RBA_MEMLAY_VDS_START,CALC_LENGTH(RBA_MEMLAY_VDS_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};

CBFlashSubBlock_VerificationConfig_t dsBlockSubValidationBlocksInfoBlock[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{RBA_MEMLAY_VDS_START,CALC_LENGTH(RBA_MEMLAY_VDS_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	{RBA_MEMLAY_DS0_START,CALC_LENGTH(RBA_MEMLAY_DS0_START,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};

CBFlashSubBlock_VerificationConfig_t dsBlockSubValidationBlocksHSM[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{0,CALC_LENGTH(0,0),NULL_PTR,(void*)FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED},
	
};


/*dsBlock : The VerificationList configared*/
CBFlashBlock_VerificationConfigList_t dsBlockValidations[]  __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{dsBlockSubValidationBlocksCRC32, sizeof(dsBlockSubValidationBlocksCRC32) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYCRC32 },
	{dsBlockSubValidationBlocksInfoBlock, sizeof(dsBlockSubValidationBlocksInfoBlock) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYINFOBLOCK },
	{dsBlockSubValidationBlocksHSM, sizeof(dsBlockSubValidationBlocksHSM) / sizeof(CBFlashSubBlock_VerificationConfig_t), -1 , FLASHCONFIG_VALIDATOR_CBVERIFYECUSECU },
	
};

/*dsBlock : The Validation Marker configared*/
CBMarker_Marker_t dsBlockValidationMarker[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{(uint32)&rba_MemLay_PrologVDS_cst.rba_MemLay_InfoBlock_cst.xValidPattern_u32,256,NULL_PTR,&dsBlockSubProgramBlocks[0]},
	{(uint32)&rba_MemLay_PrologDS0_cst.rba_MemLay_InfoBlock_cst.xValidPattern_u32,256,NULL_PTR,&dsBlockSubProgramBlocks[1]},
	
};
/*dsBlock : The Invalidation Marker configared*/
CBMarker_Marker_t dsBlockInvalidationMarker[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{

	{(uint32)&rba_MemLay_PrologVDS_cst.rba_MemLay_InfoBlock_cst.xInvalidPat_u32,32,NULL_PTR,&dsBlockSubProgramBlocks[0]},
	{(uint32)&rba_MemLay_PrologDS0_cst.rba_MemLay_InfoBlock_cst.xInvalidPat_u32,32,NULL_PTR,&dsBlockSubProgramBlocks[1]},
	
};


uint32	optionalVerificationParameterUnused __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0;
uint8	AswVersionInfo[] __attribute__ ((asection(".FlashConfigAll","f=aw")))= {0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20};
uint8	SupportOfCompression __attribute__ ((asection(".FlashConfigAll","f=aw")))= 1;
uint8	CBPwr_EnableMonitoringModuleInCB __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0;
uint32	CBPwr_QspiHwUnitBaseAddress __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF0001F00;
uint32	CBPwr_QspiGlobalconRegValue __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x1200000;
uint32	CBPwr_QspiSSOCRegValue __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xE50000;
uint32	CBPwr_QspiBaconRegValue __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x27B258C3;
uint32	CBPwr_QspiEconRegValue __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x1431;
uint32	CBPwr_QspiPiselRegValue __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x2;
uint32	CBPwr_Port01Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A114;
uint32	CBPwr_Port01Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xFFFF07FF;
uint32	CBPwr_Port01Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x0;
uint32	CBPwr_Port02Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A140;
uint32	CBPwr_Port02Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xFF0FFFFF;
uint32	CBPwr_Port02Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x900000;
uint32	CBPwr_Port03Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A114;
uint32	CBPwr_Port03Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xFF07FFFF;
uint32	CBPwr_Port03Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xA00000;
uint32	CBPwr_Port04Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A140;
uint32	CBPwr_Port04Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF0FFFFFF;
uint32	CBPwr_Port04Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x0;
uint32	CBPwr_Port05Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A114;
uint32	CBPwr_Port05Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x7FFFFFF;
uint32	CBPwr_Port05Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xA0000000;
uint32	CBPwr_Port06Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A140;
uint32	CBPwr_Port06Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xFFFFFFF;
uint32	CBPwr_Port06Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x0;
uint32	CBPwr_Port07Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A210;
uint32	CBPwr_Port07Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xFFFF07FF;
uint32	CBPwr_Port07Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x9800;
uint32	CBPwr_Port08Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xF003A240;
uint32	CBPwr_Port08Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0xFFFFFF0F;
uint32	CBPwr_Port08Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x0;
uint32	CBPwr_Port09Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port09Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port09Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port10Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port10Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port10Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port11Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port11Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port11Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port12Address __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port12Mask __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_Port12Value __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0x00;
uint32	CBPwr_ChipType __attribute__ ((asection(".FlashConfigAll","f=aw")))= 0;

FlashConfig_UserConfigItem_t  FlashConfig_AllUserConfigurationItems[] __attribute__ ((asection(".FlashConfigAll","f=aw")))=
{
	{FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED,sizeof(optionalVerificationParameterUnused),sizeof(optionalVerificationParameterUnused)/sizeof(uint32),(void*)&optionalVerificationParameterUnused},
	{FLASHCONFIG_USERTYPES_ASWVERSIONINFO,sizeof(AswVersionInfo),sizeof(AswVersionInfo)/sizeof(uint8),(void*)&AswVersionInfo},
	{FLASHCONFIG_USERTYPES_SUPPORTOFCOMPRESSION,sizeof(SupportOfCompression),sizeof(SupportOfCompression)/sizeof(uint8),(void*)&SupportOfCompression},
	{FLASHCONFIG_USERTYPES_CBPWR_ENABLEMONITORINGMODULEINCB,sizeof(CBPwr_EnableMonitoringModuleInCB),sizeof(CBPwr_EnableMonitoringModuleInCB)/sizeof(uint8),(void*)&CBPwr_EnableMonitoringModuleInCB},
	{FLASHCONFIG_USERTYPES_CBPWR_QSPIHWUNITBASEADDRESS,sizeof(CBPwr_QspiHwUnitBaseAddress),sizeof(CBPwr_QspiHwUnitBaseAddress)/sizeof(uint32),(void*)&CBPwr_QspiHwUnitBaseAddress},
	{FLASHCONFIG_USERTYPES_CBPWR_QSPIGLOBALCONREGVALUE,sizeof(CBPwr_QspiGlobalconRegValue),sizeof(CBPwr_QspiGlobalconRegValue)/sizeof(uint32),(void*)&CBPwr_QspiGlobalconRegValue},
	{FLASHCONFIG_USERTYPES_CBPWR_QSPISSOCREGVALUE,sizeof(CBPwr_QspiSSOCRegValue),sizeof(CBPwr_QspiSSOCRegValue)/sizeof(uint32),(void*)&CBPwr_QspiSSOCRegValue},
	{FLASHCONFIG_USERTYPES_CBPWR_QSPIBACONREGVALUE,sizeof(CBPwr_QspiBaconRegValue),sizeof(CBPwr_QspiBaconRegValue)/sizeof(uint32),(void*)&CBPwr_QspiBaconRegValue},
	{FLASHCONFIG_USERTYPES_CBPWR_QSPIECONREGVALUE,sizeof(CBPwr_QspiEconRegValue),sizeof(CBPwr_QspiEconRegValue)/sizeof(uint32),(void*)&CBPwr_QspiEconRegValue},
	{FLASHCONFIG_USERTYPES_CBPWR_QSPIPISELREGVALUE,sizeof(CBPwr_QspiPiselRegValue),sizeof(CBPwr_QspiPiselRegValue)/sizeof(uint32),(void*)&CBPwr_QspiPiselRegValue},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT01ADDRESS,sizeof(CBPwr_Port01Address),sizeof(CBPwr_Port01Address)/sizeof(uint32),(void*)&CBPwr_Port01Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT01MASK,sizeof(CBPwr_Port01Mask),sizeof(CBPwr_Port01Mask)/sizeof(uint32),(void*)&CBPwr_Port01Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT01VALUE,sizeof(CBPwr_Port01Value),sizeof(CBPwr_Port01Value)/sizeof(uint32),(void*)&CBPwr_Port01Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT02ADDRESS,sizeof(CBPwr_Port02Address),sizeof(CBPwr_Port02Address)/sizeof(uint32),(void*)&CBPwr_Port02Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT02MASK,sizeof(CBPwr_Port02Mask),sizeof(CBPwr_Port02Mask)/sizeof(uint32),(void*)&CBPwr_Port02Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT02VALUE,sizeof(CBPwr_Port02Value),sizeof(CBPwr_Port02Value)/sizeof(uint32),(void*)&CBPwr_Port02Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT03ADDRESS,sizeof(CBPwr_Port03Address),sizeof(CBPwr_Port03Address)/sizeof(uint32),(void*)&CBPwr_Port03Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT03MASK,sizeof(CBPwr_Port03Mask),sizeof(CBPwr_Port03Mask)/sizeof(uint32),(void*)&CBPwr_Port03Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT03VALUE,sizeof(CBPwr_Port03Value),sizeof(CBPwr_Port03Value)/sizeof(uint32),(void*)&CBPwr_Port03Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT04ADDRESS,sizeof(CBPwr_Port04Address),sizeof(CBPwr_Port04Address)/sizeof(uint32),(void*)&CBPwr_Port04Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT04MASK,sizeof(CBPwr_Port04Mask),sizeof(CBPwr_Port04Mask)/sizeof(uint32),(void*)&CBPwr_Port04Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT04VALUE,sizeof(CBPwr_Port04Value),sizeof(CBPwr_Port04Value)/sizeof(uint32),(void*)&CBPwr_Port04Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT05ADDRESS,sizeof(CBPwr_Port05Address),sizeof(CBPwr_Port05Address)/sizeof(uint32),(void*)&CBPwr_Port05Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT05MASK,sizeof(CBPwr_Port05Mask),sizeof(CBPwr_Port05Mask)/sizeof(uint32),(void*)&CBPwr_Port05Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT05VALUE,sizeof(CBPwr_Port05Value),sizeof(CBPwr_Port05Value)/sizeof(uint32),(void*)&CBPwr_Port05Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT06ADDRESS,sizeof(CBPwr_Port06Address),sizeof(CBPwr_Port06Address)/sizeof(uint32),(void*)&CBPwr_Port06Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT06MASK,sizeof(CBPwr_Port06Mask),sizeof(CBPwr_Port06Mask)/sizeof(uint32),(void*)&CBPwr_Port06Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT06VALUE,sizeof(CBPwr_Port06Value),sizeof(CBPwr_Port06Value)/sizeof(uint32),(void*)&CBPwr_Port06Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT07ADDRESS,sizeof(CBPwr_Port07Address),sizeof(CBPwr_Port07Address)/sizeof(uint32),(void*)&CBPwr_Port07Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT07MASK,sizeof(CBPwr_Port07Mask),sizeof(CBPwr_Port07Mask)/sizeof(uint32),(void*)&CBPwr_Port07Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT07VALUE,sizeof(CBPwr_Port07Value),sizeof(CBPwr_Port07Value)/sizeof(uint32),(void*)&CBPwr_Port07Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT08ADDRESS,sizeof(CBPwr_Port08Address),sizeof(CBPwr_Port08Address)/sizeof(uint32),(void*)&CBPwr_Port08Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT08MASK,sizeof(CBPwr_Port08Mask),sizeof(CBPwr_Port08Mask)/sizeof(uint32),(void*)&CBPwr_Port08Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT08VALUE,sizeof(CBPwr_Port08Value),sizeof(CBPwr_Port08Value)/sizeof(uint32),(void*)&CBPwr_Port08Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT09ADDRESS,sizeof(CBPwr_Port09Address),sizeof(CBPwr_Port09Address)/sizeof(uint32),(void*)&CBPwr_Port09Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT09MASK,sizeof(CBPwr_Port09Mask),sizeof(CBPwr_Port09Mask)/sizeof(uint32),(void*)&CBPwr_Port09Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT09VALUE,sizeof(CBPwr_Port09Value),sizeof(CBPwr_Port09Value)/sizeof(uint32),(void*)&CBPwr_Port09Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT10ADDRESS,sizeof(CBPwr_Port10Address),sizeof(CBPwr_Port10Address)/sizeof(uint32),(void*)&CBPwr_Port10Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT10MASK,sizeof(CBPwr_Port10Mask),sizeof(CBPwr_Port10Mask)/sizeof(uint32),(void*)&CBPwr_Port10Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT10VALUE,sizeof(CBPwr_Port10Value),sizeof(CBPwr_Port10Value)/sizeof(uint32),(void*)&CBPwr_Port10Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT11ADDRESS,sizeof(CBPwr_Port11Address),sizeof(CBPwr_Port11Address)/sizeof(uint32),(void*)&CBPwr_Port11Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT11MASK,sizeof(CBPwr_Port11Mask),sizeof(CBPwr_Port11Mask)/sizeof(uint32),(void*)&CBPwr_Port11Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT11VALUE,sizeof(CBPwr_Port11Value),sizeof(CBPwr_Port11Value)/sizeof(uint32),(void*)&CBPwr_Port11Value},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT12ADDRESS,sizeof(CBPwr_Port12Address),sizeof(CBPwr_Port12Address)/sizeof(uint32),(void*)&CBPwr_Port12Address},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT12MASK,sizeof(CBPwr_Port12Mask),sizeof(CBPwr_Port12Mask)/sizeof(uint32),(void*)&CBPwr_Port12Mask},
	{FLASHCONFIG_USERTYPES_CBPWR_PORT12VALUE,sizeof(CBPwr_Port12Value),sizeof(CBPwr_Port12Value)/sizeof(uint32),(void*)&CBPwr_Port12Value},
	{FLASHCONFIG_USERTYPES_CBPWR_CHIPTYPE,sizeof(CBPwr_ChipType),sizeof(CBPwr_ChipType)/sizeof(uint32),(void*)&CBPwr_ChipType},

} ;

FlashConfig_Config_t FlashConfig_AllSoftwareBlocks  __attribute__ ((asection(".FlashConfigStart","f=aw")))={
			4,
			47,
			&FlashConfig_AllUserConfigurationItems[0],
			{
				 {
				  cbBlockValidations,
				  sizeof( cbBlockValidations) / sizeof(CBFlashBlock_VerificationConfigList_t),
				  cbBlockSubEraseBlocks,
				  sizeof( cbBlockSubEraseBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  cbBlockSubProgramBlocks,
				  sizeof( cbBlockSubProgramBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  cbBlockInvalidationMarker,
				  sizeof( cbBlockInvalidationMarker) / sizeof(CBMarker_Marker_t),
				  cbBlockValidationMarker,
				  sizeof( cbBlockValidationMarker) / sizeof(CBMarker_Marker_t),
				  CBFLASHBLOCK_CB,
				  CBFLASHBLOCK_UNKNOWN,
				  NULL_PTR,
				  0,
				  0
				 },
				 {
				  cb2BlockValidations,
				  sizeof( cb2BlockValidations) / sizeof(CBFlashBlock_VerificationConfigList_t),
				  cb2BlockSubEraseBlocks,
				  sizeof( cb2BlockSubEraseBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  cb2BlockSubProgramBlocks,
				  sizeof( cb2BlockSubProgramBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  NULL_PTR,
				  0,
				  NULL_PTR,
				  0,
				  CBFLASHBLOCK_CB2,
				  CBFLASHBLOCK_UNKNOWN,
				  NULL_PTR,
				  0,
				  0
				 },
				 {
				  aswBlockValidations,
				  sizeof( aswBlockValidations) / sizeof(CBFlashBlock_VerificationConfigList_t),
				  aswBlockSubEraseBlocks,
				  sizeof( aswBlockSubEraseBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  aswBlockSubProgramBlocks,
				  sizeof( aswBlockSubProgramBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  aswBlockInvalidationMarker,
				  sizeof( aswBlockInvalidationMarker) / sizeof(CBMarker_Marker_t),
				  aswBlockValidationMarker,
				  sizeof( aswBlockValidationMarker) / sizeof(CBMarker_Marker_t),
				  CBFLASHBLOCK_ASW,
				  CBFLASHBLOCK_UNKNOWN,
				  NULL_PTR,
				  0,
				  0
				 },
				 {
				  dsBlockValidations,
				  sizeof( dsBlockValidations) / sizeof(CBFlashBlock_VerificationConfigList_t),
				  dsBlockSubEraseBlocks,
				  sizeof( dsBlockSubEraseBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  dsBlockSubProgramBlocks,
				  sizeof( dsBlockSubProgramBlocks) / sizeof(CBFlashSubBlock_ProgConfig_t),
				  dsBlockInvalidationMarker,
				  sizeof( dsBlockInvalidationMarker) / sizeof(CBMarker_Marker_t),
				  dsBlockValidationMarker,
				  sizeof( dsBlockValidationMarker) / sizeof(CBMarker_Marker_t),
				  CBFLASHBLOCK_DAT,
				  CBFLASHBLOCK_UNKNOWN,
				  NULL_PTR,
				  0,
				  0
				 },
			}
		};


/*******************************************************************************************************************************/




