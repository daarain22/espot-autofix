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

#ifndef _FLASHCONFIG_H_
#define _FLASHCONFIG_H_

#include "flashConfig_cfg.h"




/**
 * Optional data definition for the verification algorithms: Dummy value
 * */
extern uint32 optionalVerificationParameterUnused;


/**
 * General marker definitions
 */

extern uint32 flashConfigInvalidMarker[];
extern uint32 flashConfigValidMarker[];
extern FlashConfig_Config_t*   flashConfig_Globalptr;
extern boolean flashConfig_reini_flag;

/*
 * The ini-process for the flash configuration
 */
void FlashConfig_ini(void);
void FlashConfigAppl_ini(void);
/*
 * The re-ini function for the flash configuration and the stae machines.
 * This shall be used for events like broken communication or similar.
 */
void FlashConfig_reini(void);
void FlashConfigAppl_reini(void);
void FlashConfig_reini_bg_proc(void);
/*
 * Returns the pointer to the flash block structure based on the index in the FlashConfig_AllSoftwareBlocks.
 */

CBFlashBlock_Config_t* FlashConfig_getFlashBlockByIndex(uint32 blockIndex);
/*
 * Returns the pointer to the Flash driver structure based on the unique id.
 * The unique id is enum of type FlashConfig_FlashTypes_t.
 */
CBFlashType_Flash_t* FlashConfig_getFlashTypeByUniqeID(uint32 uniqueID_u32);
/*
 * Returns the pointer to the Flash driver structure based on the unique id.
 * The unique id is enum of type FlashConfig_ValidatorType_t.
 */
CBVerify_Verify_t* FlashConfig_getValidatorTypeByUniqeID(uint32 uniqueID_u32);
/*
 * Returns the pointer to the user configuration item structure based on the unique id.
 * The unique id is enum of type FlashConfig_UserConfigItem_e.
 */
FlashConfig_UserConfigItem_t* FlashConfig_getUserConfigItemByUniqeID(uint32 uniqueID_u32);
/*
 * Returns the pointer to the flash block structure based on the logical type.
 * The logical type is enum of type CBFlashBlock_LogicalType_t.
 */
CBFlashBlock_Config_t* FlashConfig_getFlashBlockByLogicalType(CBFlashBlock_LogicalType_t logType);
/*
 * Returns the arraysize to the user configuration item structure in the ram based on the item address.
 */
uint32 FlashConfig_getUserconfigItemArraySizeUsingAddress(uint32 address_u32);

/*
 * Copies the Flash configuration structures data from Flash area(CB or CB2) to the Ram location and
 * initializes all the pointers to ram location.
 */
void FlashConfig_copyConfigToRam(void);


#endif /* FLASHCONFIG_H_ */
