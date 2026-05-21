/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#include "Std_Types.h"



#include "FlashConfig.h"
#if FLASHCONFIG_IN_ASW!=TRUE
#include "CBFlashBlock.h"
#include "CBFlashSubBlock.h"
#include "CBFlashTypeFls.h"
#include "CBVerifyInternalCRC32.h"
#include "cbverifyecusecu.h"
#include "CBVerifyInfoBlock.h"
#include "rba_MemLay.h"
#include "rba_memlay_ibchk.h"
#include "rba_BootCtrl.h"
#include "rba_CBConf.h"
#include "rba_bswsrv.h"
#include "cbmemman.h"
#include "cbmemman_layout.h"
#include "cpu.h"




/**
 * General marker definitions
 */

uint32 flashConfigInvalidMarker[] = {0x55555555,0xAAAAAAAA,0x55555555,0xAAAAAAAA,0x55555555,0xAAAAAAAA,0x55555555,0xAAAAAAAA};
uint32 flashConfigValidMarker[] =RBA_MEMLAY_IB_VALID_VAL;



static void FlashConfig_initCBFlashSubBlockPointers(void);
static void FlashConfig_initAllPointers(uint32 adOffset_u32);
static boolean FlashConfig_chkValidFlashAdr(uint32 adrCheckVal_u32);

/*
 * Returns the pointer to the Flash driver structure based on the unique id.
 * The unique id is enum of type FlashConfig_FlashTypes_t.
 * @param uniqueID_u32 -enum of type FlashConfig_FlashTypes_t.
 * @return The matching \ref CBFlashType_Flash_t else NULL_PTR
 */

CBFlashType_Flash_t* FlashConfig_getFlashTypeByUniqeID(uint32 uniqueID_u32)
{
    uint32 i=0;
    CBFlashType_Flash_t* retVal=NULL_PTR;
    /*search in the all flash driver types */
    for(i=0;i<(sizeof(FlashConfig_flashDriverTypes)/sizeof(FlashConfig_FlashDriverType_t));i++)
    {
        /*Check for the uniqueID */
        if (FlashConfig_flashDriverTypes[i].uniqueID==uniqueID_u32)
         {
             retVal=FlashConfig_flashDriverTypes[i].flashType;
             break;
         }
    }
    if(i>=(sizeof(FlashConfig_flashDriverTypes)/sizeof(FlashConfig_FlashDriverType_t)))
    {

        /*Report Det error*/
    }
    return retVal;
}

/*
 * Returns the pointer to the Flash Validator type(verfication algo) structure based on the unique id.
 * The unique id is enum of type FlashConfig_ValidatorType_t.
 * @param uniqueID_u32 -enum of type FlashConfig_ValidatorType_t.
 * @return The matching \ref CBVerify_Verify_t else NULL_PTR
 */

CBVerify_Verify_t* FlashConfig_getValidatorTypeByUniqeID(uint32 uniqueID_u32)
{
    uint32 i=0;
    CBVerify_Verify_t* retVal=NULL_PTR;
    /*search in the all flash validator types */
    for(i=0;i<(sizeof(FlashConfig_validatorTypes)/sizeof(FlashConfig_ValidatorTypes_t));i++)
    {
        /*Check for the uniqueID */
        if (FlashConfig_validatorTypes[i].uniqueID==uniqueID_u32)
         {
             retVal=FlashConfig_validatorTypes[i].validationType;
             break;
         }
    }
    if(i>=(sizeof(FlashConfig_validatorTypes)/sizeof(FlashConfig_ValidatorTypes_t)))
    {
                /*Report Det error*/
    }
    return retVal;
}

/**
 ***************************************************************************************************
 * @fn static boolean FlashConfig_chkValidFlashAdr(uint32 adrCheckVal_u32)
 * Check the address is with in the range of flash config address area or not
 *
 * \return  TRUE if address is valid, FALSE if it is not valid
 ***************************************************************************************************
 */

static boolean FlashConfig_chkValidFlashAdr(uint32 adrCheckVal_u32)
{
    boolean  RetVal=FALSE;
    /*Check the address is with in the range of flash config address area or not*/
    if((adrCheckVal_u32>=CBMEMMAN_FLASHCONFIG_FLASH_START) &&(adrCheckVal_u32<=CBMEMMAN_FLASHCONFIG_FLASH_END))
    {
        RetVal=TRUE;
    }
    return(RetVal);
}

/*
 * This function copies the Flashconfig data from Flash(CBMEMMAN_FLASHCONFIG_FLASH_START) to Ram (CBMEMMAN_FLASHCONFIG_RAM_START).
 * While copying it checks the CB execution location and adjusts the Flash area start address to CB or CB2 location.
 * After coping of the config data the function adjust the all flash pointers to Ram locations.
 * It is recommended to call this function in the Ini.
 * @param None.
 * @return None
 */
void FlashConfig_copyConfigToRam(void)
{
    uint32 adOffset_u32;

    rba_MemLay_IbChk_ResultTable_tst rba_MemLay_IbChk_TableEntry_st;
    rba_MemLay_IbChk_TableEntry_st.adrTestBlkStart_u32=RBA_MEMLAY_CB_START;
    rba_MemLay_IbChk_TableEntry_st.flgTestBlkID_u32=0;
    rba_MemLay_IbChk_TableEntry_st.flgTestBlkError_u32=0;
    rba_MemLay_IbChk_TableEntry_st.flgTestBlkState_u32=0;
    /* First check if the Infoblock has any ECC error */
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the Flash Area data in structure format .*/
    if(rba_MemLay_IbChk_ChkEcc((const rba_MemLay_IB_InfoBlk_tst *)RBA_MEMLAY_CB_START, 0) == E_OK)
	{
		/* Check if an offset must be added (when starting in the CB2) */
	    if(rba_MemLay_IbChkBlk(&rba_MemLay_IbChk_TableEntry_st,RBA_MEMLAY_CHK_INI) == E_OK)
	    {

	        adOffset_u32 = 0ul;
	    }
	    else
	    {
	        adOffset_u32 = RBA_BOOTCTRL_CB2START - RBA_MEMLAY_CB_START;
	    }
	}
	else
	{
		adOffset_u32 = RBA_BOOTCTRL_CB2START - RBA_MEMLAY_CB_START;
	}

    /* Copy flash config data from flash to Ram*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to avoid compiler warning .*/
    rba_BswSrv_MemCopy32((uint32*) CBMEMMAN_FLASHCONFIG_RAM_START,(uint32*) (CBMEMMAN_FLASHCONFIG_FLASH_START + adOffset_u32), CBMEMMAN_FLASHCONFIG_RAM_SIZE);
    /*Adjust the Flash config pointer to Ram location*/
    FlashConfig_initAllPointers(adOffset_u32);


}


/*
 * This Function Adjusts all the Flash block pointers,user configuartion pointers and sub blocks pointers to Ram location.
 * @param adOffset_u32 if CB is valid value should be 0 if CB2 is valid value should be RBA_BOOTCTRL_CB2START - RBA_MEMLAY_CB_START.
 * @return None
 */

static void FlashConfig_initAllPointers(uint32 adOffset_u32)
{
    FlashConfig_Config_t*   flashConfig_Ram_ptr;
    FlashConfig_Config_t*   flashConfig_Flash_ptr;
    uint32 i;

    /*Pointer for  Flah config in RAM location*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the Ram Area data in structure format .*/
    flashConfig_Ram_ptr=(FlashConfig_Config_t*)CBMEMMAN_FLASHCONFIG_RAM_START;
    /*Pointer for  Flah config in Flash location with offset correction*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the Flash Area data in structure format .*/
    flashConfig_Flash_ptr=(FlashConfig_Config_t*)(CBMEMMAN_FLASHCONFIG_FLASH_START+adOffset_u32);

    /*First correct the user configuration pointers*/
    /*Check for NULL pointer*/
    if (flashConfig_Flash_ptr->allUserConfiguration_ptr!=NULL_PTR)
    {
        /*check the flash address for valid range*/
		/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
        if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_Flash_ptr->allUserConfiguration_ptr))
        {
            uint32 itemIndex=0;
            /*Adjust the RAM allUserConfiguration_ptr*/
			/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to avoid compiler warning .*/
            flashConfig_Ram_ptr->allUserConfiguration_ptr=(FlashConfig_UserConfigItem_t*)((uint32)flashConfig_Flash_ptr->allUserConfiguration_ptr+CBMEMMAN_FLASHCONFIG_OFFSET);
            /*Adjust the pointers of all the user configurestion items*/
            for(itemIndex=0;itemIndex<flashConfig_Ram_ptr->numUserConfigItems;itemIndex++)
            {
                FlashConfig_UserConfigItem_t* userConfigItem=NULL_PTR;
                /*pointer to each user config item*/
				/*allUserConfiguration_ptr contains the address of the Flash(CB) where all user configuration  data is stored.So if CB is started from CB2 an offset should be add to this pointer to point correct location in CB2  */
				/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to avoid compiler warning .*/
                userConfigItem=&((FlashConfig_UserConfigItem_t*)((uint32)(flashConfig_Flash_ptr->allUserConfiguration_ptr)+adOffset_u32))[itemIndex];
                /*Check  user config item address for NULL pointer*/
                if(userConfigItem!=NULL_PTR)
                {

                        if(userConfigItem->address!=NULL_PTR)
						{
                        	/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                        	if(FlashConfig_chkValidFlashAdr((uint32)(userConfigItem->address)))
							{
                        		/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                        		flashConfig_Ram_ptr->allUserConfiguration_ptr[itemIndex].address=(void*)((uint32)(userConfigItem->address)+CBMEMMAN_FLASHCONFIG_OFFSET);
							}
							else
							{
							   /*Report Det error*/
							}
						}
						else
						{
							/*Report Det error*/
						}

                }
            }
        }
        else
        {
            /*Report Det error*/
        }
    }

    /*Adjust the each flash block pointers to RAM locations*/
    for (i=0;i<flashConfig_Flash_ptr->numFlashBlocks;i++)
    {
        /*Adjust the validation markers pointers*/
        /*Check validation markers pointer for NULL  */
        if(flashConfig_Flash_ptr->allBlocks[i].validationMarker!=NULL_PTR)
        {
            /*Check validation markers pointer for Vlaid flash range */
            /* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
            if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_Flash_ptr->allBlocks[i].validationMarker))
            {
                /*Adjust the Ram pointer*/
                /* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                flashConfig_Ram_ptr->allBlocks[i].validationMarker=(CBMarker_Marker_t*)((uint32)flashConfig_Flash_ptr->allBlocks[i].validationMarker+CBMEMMAN_FLASHCONFIG_OFFSET);
            }
            else
            {
                /*Report Det error*/
            }
        }
        /*Adjust the invalidation markers pointers*/
        /*Check invalidation markers pointer for NULL  */
        if(flashConfig_Flash_ptr->allBlocks[i].invalidationMarker!=NULL_PTR)
        {
            /*Check invalidation markers pointer for Vlaid flash range */
            /* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
            if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_Flash_ptr->allBlocks[i].invalidationMarker))
            {
                /* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                flashConfig_Ram_ptr->allBlocks[i].invalidationMarker=(CBMarker_Marker_t*)((uint32)flashConfig_Flash_ptr->allBlocks[i].invalidationMarker+CBMEMMAN_FLASHCONFIG_OFFSET);
            }
            else
            {
                /*Report Det error*/
            }
        }
        /*Adjust the Erase sub blocks pointers*/
        /*Check Erase sub blocks pointer for NULL  */
        if(flashConfig_Flash_ptr->allBlocks[i].subEraseBlocks!=NULL_PTR)
        {
            /*Check Erase sub blocks  pointer for Vlaid flash range */
			/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
            if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_Flash_ptr->allBlocks[i].subEraseBlocks))
            {
                /* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                flashConfig_Ram_ptr->allBlocks[i].subEraseBlocks=(CBFlashSubBlock_ProgConfig_t*)((uint32)flashConfig_Flash_ptr->allBlocks[i].subEraseBlocks+CBMEMMAN_FLASHCONFIG_OFFSET);
            }
            else
            {
                /*Report Det error*/
            }
        }
        /*Adjust the programming sub blocks pointers*/
        /*Check Programming sub blocks pointer for NULL  */
        if(flashConfig_Flash_ptr->allBlocks[i].subProgramBlocks!=NULL_PTR)
        {
            /*Check programming sub blocks  pointer for Vlaid flash range */
			/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
            if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_Flash_ptr->allBlocks[i].subProgramBlocks))
            {
                /* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                flashConfig_Ram_ptr->allBlocks[i].subProgramBlocks=(CBFlashSubBlock_ProgConfig_t*)((uint32)flashConfig_Flash_ptr->allBlocks[i].subProgramBlocks+CBMEMMAN_FLASHCONFIG_OFFSET);
            }
            else
            {
                /*Report Det error*/
            }
        }
        /*Adjust the Verfication config pointers*/
        /*Check Verfication config pointer for NULL  */
        if(flashConfig_Flash_ptr->allBlocks[i].verificationConfigs!=NULL_PTR)
        {
            /*Check Verfication config  pointer for Vlaid flash range */
			/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
            if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_Flash_ptr->allBlocks[i].verificationConfigs))
            {
                /* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                flashConfig_Ram_ptr->allBlocks[i].verificationConfigs=(CBFlashBlock_VerificationConfigList_t*)((uint32)flashConfig_Flash_ptr->allBlocks[i].verificationConfigs+CBMEMMAN_FLASHCONFIG_OFFSET);
            }
            else
            {
                /*Report Det error*/
            }
        }
    }

    /*Adjust the subblock pointers*/
	FlashConfig_initCBFlashSubBlockPointers();
	/*set all internal variables in the CBFlashBlock_Config_t to correct initial values*/
	for (i=0;i<flashConfig_Flash_ptr->numFlashBlocks;i++)
    {
	 CBFlashBlock_BlockFinishInit(&flashConfig_Ram_ptr->allBlocks[i]);

	}

}


/*
 * This Function Adjusts all the sub block pointersto Ram location.
 * @param None.
 * @return None
 */

static void FlashConfig_initCBFlashSubBlockPointers(void)
{
    FlashConfig_Config_t*   flashConfig_p;
    uint32 i;
    /*Pointer for  Flah config in RAM location*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the RAM Area data in structure format .*/
    flashConfig_p=((FlashConfig_Config_t*)(CBMEMMAN_FLASHCONFIG_RAM_START));
    /*Adjust each sub block's pointers*/
    for (i=0;i<flashConfig_p->numFlashBlocks;i++)
    {
        uint32 j=0;
        /*Adjust belongingSubBlock,pattern pointers for each invalidation marker */
        for (j=0;j<flashConfig_p->allBlocks[i].numOfInvalidationMarker;j++)
        {
            /*Check for NULL pointer*/
            if(flashConfig_p->allBlocks[i].invalidationMarker[j].belongingSubBlock!=NULL_PTR)
            {
                /*Check for Valid flash address range*/
				/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_p->allBlocks[i].invalidationMarker[j].belongingSubBlock))
                {
                    /*Adjust the belonging SubBlock pointer*/
					/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                    flashConfig_p->allBlocks[i].invalidationMarker[j].belongingSubBlock=(CBFlashSubBlock_ProgConfig_t*)((uint32)flashConfig_p->allBlocks[i].invalidationMarker[j].belongingSubBlock+CBMEMMAN_FLASHCONFIG_OFFSET);
                }
                else
                {
                    /*Report Det error*/
                }
            }
            /*Adjust the Invalidation pattern data pointer
             * currently the data is fixed to the array flashConfigInvalidMarker*/
            flashConfig_p->allBlocks[i].invalidationMarker[j].pattern=(uint8*)((void*)&flashConfigInvalidMarker[0]);
        }
        /*Adjust belongingSubBlock,pattern pointers for each validation marker */
        for (j=0;j<flashConfig_p->allBlocks[i].numOfValidationMarker;j++)
        {
            /*Check for NULL pointer*/
            if(flashConfig_p->allBlocks[i].validationMarker[j].belongingSubBlock!=NULL_PTR)
            {
                /*Check for Valid flash address range*/
				/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_p->allBlocks[i].invalidationMarker[j].belongingSubBlock))
                {
                    /*Adjust the belonging SubBlock pointer*/
                    /* MISRA RULE 11.3 VIOLATION:  conversion is required to access a known memory location with an offset .*/
                    flashConfig_p->allBlocks[i].validationMarker[j].belongingSubBlock=(CBFlashSubBlock_ProgConfig_t*)((uint32)flashConfig_p->allBlocks[i].validationMarker[j].belongingSubBlock+CBMEMMAN_FLASHCONFIG_OFFSET);
                }
                else
                {
                    /*Report Det error*/
                }

            }
            /*Adjust the Validation pattern data pointer
             * currently the data is fixed to the array flashConfigValidMarker*/
            flashConfig_p->allBlocks[i].validationMarker[j].pattern=(uint8*)((void*)&flashConfigValidMarker[0]);
        }
        /*Adjust flashType pointer of each Erase sub block */
        for (j=0;j<flashConfig_p->allBlocks[i].numOfSubEraseBlocks;j++)
        {
            /*Check for NULL pointer*/
            if(flashConfig_p->allBlocks[i].subEraseBlocks!=NULL_PTR)
            {
                flashConfig_p->allBlocks[i].subEraseBlocks[j].flashType=FlashConfig_getFlashTypeByUniqeID(flashConfig_p->allBlocks[i].subEraseBlocks[j].flashTypeIndex);
            }
        }
        /*Adjust flashType,flashTypeDecompressing pointers of each Programming sub block */
        for (j=0;j<flashConfig_p->allBlocks[i].numOfSubProgramBlocks;j++)
        {
            /*Check for NULL pointer*/
            if(flashConfig_p->allBlocks[i].subProgramBlocks!=NULL_PTR)
            {

                flashConfig_p->allBlocks[i].subProgramBlocks[j].flashType=FlashConfig_getFlashTypeByUniqeID(flashConfig_p->allBlocks[i].subProgramBlocks[j].flashTypeIndex);
                flashConfig_p->allBlocks[i].subProgramBlocks[j].flashTypeDecompressing=FlashConfig_getFlashTypeByUniqeID(flashConfig_p->allBlocks[i].subProgramBlocks[j].flashTypeDecompressingIndex);
            }
        }
        /* Adjust subBlockVerificationConfigspointers of each Verfication Configuration and
         * Adjust the validationType of each sub block verfication config item*/
        for (j=0;j<flashConfig_p->allBlocks[i].numOfVerificationConfigs;j++)
        {
            /*Check for NULL pointer*/
            if(flashConfig_p->allBlocks[i].verificationConfigs!=NULL_PTR)
            {

                if(flashConfig_p->allBlocks[i].verificationConfigs[j].subBlockVerificationConfigs!=NULL_PTR)
                {
                    /*Check for Valid flash address range*/
					/* MISRA RULE 11.3 VIOLATION: Pointer to integer conversion is required to avoid compiler warning .*/
                    if(FlashConfig_chkValidFlashAdr((uint32)flashConfig_p->allBlocks[i].verificationConfigs[j].subBlockVerificationConfigs))
                    {
                        uint32 k=0;
						/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the data in structure format .*/
                        flashConfig_p->allBlocks[i].verificationConfigs[j].subBlockVerificationConfigs=(CBFlashSubBlock_VerificationConfig_t*)((uint32)flashConfig_p->allBlocks[i].verificationConfigs[j].subBlockVerificationConfigs+CBMEMMAN_FLASHCONFIG_OFFSET);
                        for(k=0;k<flashConfig_p->allBlocks[i].verificationConfigs[j].numOfSubBlockVerificationConfigs;k++)
                        {
							FlashConfig_UserConfigItem_t* userConfigItem=NULL_PTR;
							uint32 userConfigEnumValueOfOptionalParameter=0;
							flashConfig_p->allBlocks[i].verificationConfigs[j].subBlockVerificationConfigs[k].validationType=FlashConfig_getValidatorTypeByUniqeID(flashConfig_p->allBlocks[i].verificationConfigs[j].validatorType);
							/* MISRA RULE 11.3 VIOLATION:  conversion is required to avoid compiler warning .*/
							userConfigEnumValueOfOptionalParameter=(uint32)(flashConfig_p->allBlocks[i].verificationConfigs[j].subBlockVerificationConfigs[k].pointerToOptionalParameters);
							/*ENum is generated using CRC16 so the value should be smaller than 0x10000*/
							if(userConfigEnumValueOfOptionalParameter<0x10000)
							{
								/*get the Optional Parameter's userconfig item*/
								/*generated code contiens the ENUM value in the location of pointerToOptionalParameters. and use this value to find the actual address of the OptionalParameter */
								userConfigItem = FlashConfig_getUserConfigItemByUniqeID(userConfigEnumValueOfOptionalParameter);
								if(userConfigItem!=NULL_PTR)
								{
									flashConfig_p->allBlocks[i].verificationConfigs[j].subBlockVerificationConfigs[k].pointerToOptionalParameters= userConfigItem->address;
								}
								else
								{
									/*Report Det error*/
								}
							}
							else
							{
								/*Report Det error*/
							}
                        }
                    }
                    else
                    {
                        /*Report Det error*/
                    }
                }

            }
        }

    }

}
/*
 * Returns the arraysize to the user configuration item structure in the ram based on the item address.
 * This function should be called only after FlashConfig_copyConfigToRam
 * @param address_u32 -address of the user config item element.
 * @return if address is found arraySize else 0
 */

uint32 FlashConfig_getUserconfigItemArraySizeUsingAddress(uint32 address_u32)
{
    uint32 i=0;
    FlashConfig_Config_t*   flashConfig_ptr;
    uint32 retVal=0;
    /*Pointer to Flash config in RAM location*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the RAM Area data in structure format .*/
    flashConfig_ptr=(FlashConfig_Config_t*)CBMEMMAN_FLASHCONFIG_RAM_START;
    /*search in the all user config items */
    for(i=0;i<flashConfig_ptr->numUserConfigItems;i++)
    {
         /*Check for address*/
         /* MISRA RULE 11.3 VIOLATION: conversion is required to avoid compiler warning .*/
         if ((uint32)flashConfig_ptr->allUserConfiguration_ptr[i].address==address_u32)
         {
             retVal=flashConfig_ptr->allUserConfiguration_ptr[i].arraySize;
             break;
         }
    }
    return retVal;
}
/*
 * Returns the pointer to the Flash Block structure in the ram based on the Logical type.
 * The Logical type is enum of type CBFlashBlock_LogicalType_t.
 * This function should be called only after FlashConfig_copyConfigToRam
 * @param logType -enum of type CBFlashBlock_LogicalType_t.
 * @return The matching \ref CBFlashBlock_Config_t else NULL_PTR
 */

CBFlashBlock_Config_t* FlashConfig_getFlashBlockByLogicalType(CBFlashBlock_LogicalType_t logType)
{
    FlashConfig_Config_t*   flashConfig_ptr;
    CBFlashBlock_Config_t* ret_FlashBlock_Ptr=NULL_PTR;
    uint32 i;
    /*Pointer to Flash config in RAM location*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the RAM Area data in structure format .*/
    flashConfig_ptr=(FlashConfig_Config_t*)CBMEMMAN_FLASHCONFIG_RAM_START;
    for (i=0;i<flashConfig_ptr->numFlashBlocks;i++)
    {
      if(flashConfig_ptr->allBlocks[i].logicalType==logType)
      {
          ret_FlashBlock_Ptr= (CBFlashBlock_Config_t*)(&flashConfig_ptr->allBlocks[i]);
      }
    }
    return ret_FlashBlock_Ptr;
}

/*
 * Returns the pointer to the Flash Block structure in the ram based on the Index.
 * This function should be called only after FlashConfig_copyConfigToRam
 * @param blockIndex -index for the flash block.
 * @return The matching \ref CBFlashBlock_Config_t else NULL_PTR
 */

CBFlashBlock_Config_t* FlashConfig_getFlashBlockByIndex(uint32 blockIndex)
{
    FlashConfig_Config_t*   flashConfig_ptr;
    CBFlashBlock_Config_t* ret_FlashBlock_Ptr=NULL_PTR;

    /*Pointer to Flash config in RAM location*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the RAM Area data in structure format .*/
    flashConfig_ptr=(FlashConfig_Config_t*)CBMEMMAN_FLASHCONFIG_RAM_START;
    /*Check the range of index*/
	if(blockIndex<=flashConfig_ptr->numFlashBlocks)
	{
		ret_FlashBlock_Ptr= (CBFlashBlock_Config_t*)(&flashConfig_ptr->allBlocks[blockIndex]);
	}
    return ret_FlashBlock_Ptr;
}

/*
 * Returns the pointer to the user configuration item structure in the ram based on the unique id.
 * The unique Id is enum of type CBFlashBlock_LogicalType_t.
 * This function should be called only after FlashConfig_copyConfigToRam
 * @param logType -enum of type CBFlashBlock_LogicalType_t.
 * @return The matching \ref FlashConfig_UserConfigItem_t else NULL_PTR
 */

FlashConfig_UserConfigItem_t* FlashConfig_getUserConfigItemByUniqeID(uint32 uniqueID_u32)
{
    uint32 i=0;
    FlashConfig_Config_t*   flashConfig_ptr;
    FlashConfig_UserConfigItem_t* retVal=NULL_PTR;
    /*Pointer to Flash config in RAM location*/
	/* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the RAM Area data in structure format .*/
    flashConfig_ptr=(FlashConfig_Config_t*)CBMEMMAN_FLASHCONFIG_RAM_START;
    /*search in the all user config items */
    for(i=0;i<flashConfig_ptr->numUserConfigItems;i++)
    {
         /*Check for unique id*/
         if (flashConfig_ptr->allUserConfiguration_ptr[i].uniqueID==uniqueID_u32)
         {
             retVal=&flashConfig_ptr->allUserConfiguration_ptr[i];
             break;
         }
    }
    return retVal;
}

/**************************************************************************************************/

/**
 * The ini process for initization of the flash configuration.
 * It is recommended to call this function in the Ini.
 */
void FlashConfig_ini(void)
{
  CBFlashBlock_Config_t * cbFlashBlock_ptr=NULL_PTR;
  uint32 i=0;
  FlashConfig_copyConfigToRam();
  CBFlashBlock_ini();
  FlashConfigAppl_ini();
  CBFlashTypeFls_ini();
  /*Initialization  of all the flash blocks*/
  for(i=0;i<FlashConfig_NumOfSoftwareBlocks();i++)
  {
	 cbFlashBlock_ptr=FlashConfig_getFlashBlockByIndex(i);
	 if(cbFlashBlock_ptr!=NULL_PTR)
	 {
		CBFlashBlock_BlockFinishInit(cbFlashBlock_ptr);
	 }
  }
}


FlashConfig_Config_t*   flashConfig_Globalptr;
/*flag to reini the flashinteface states*/
boolean flashConfig_reini_flag=FALSE;

/**
 * The reini function for initization of the CBFlashInterfaces
 * this function can be used to reset the Flash programming states in the case of failure  of Flash sequence or S3 timeout ect.
 * to keep constancy  of the code execution and data the reset of the CBFlashInterfaces modules are actually  done in a Bg process.
 */
void FlashConfig_reini(void)
{
    flashConfig_reini_flag=TRUE;
}
/**
 * The Background  process for reinitization of cbflashintefaces modules.
 *
 */
void FlashConfig_reini_bg_proc(void)
{
  if(flashConfig_reini_flag)
  {
      CBFlashBlock_Config_t * cbFlashBlock_ptr=NULL_PTR;
      uint32 i=0;
      flashConfig_reini_flag=FALSE;
      CBFlashBlock_ini();
      FlashConfigAppl_reini();
      CBFlashTypeFls_reini();

      /*Initialization  of all the flash blocks*/
      for(i=0;i<FlashConfig_NumOfSoftwareBlocks();i++)
      {
         cbFlashBlock_ptr=FlashConfig_getFlashBlockByIndex(i);
         if(cbFlashBlock_ptr!=NULL_PTR)
         {
            CBFlashBlock_BlockFinishInit(cbFlashBlock_ptr);
         }
      }
      flashConfig_Globalptr=((FlashConfig_Config_t*)(CBMEMMAN_FLASHCONFIG_RAM_START));
  }
}

/**
 * @fn FlashConfig_NumOfSoftwareBlocks
 * @return The number of elements in \ref FlashConfig_SoftwareBlocks
 */
uint32 FlashConfig_NumOfSoftwareBlocks(void)
{
   FlashConfig_Config_t*   flashConfig_ptr;
   /* MISRA RULE 11.3 VIOLATION: Pointer conversion is required to access the Flash Area data in structure format .*/
   flashConfig_ptr=(FlashConfig_Config_t*)CBMEMMAN_FLASHCONFIG_RAM_START;
   return flashConfig_ptr->numFlashBlocks;
}

#endif

