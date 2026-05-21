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


#ifndef _FLASHCONFIG_CFG_H_
#define _FLASHCONFIG_CFG_H_

#include "Std_Types.h"
#include "rba_CBConf.h"
#include "CBFlashBlock.h"
#include "CBFlashSubBlock.h"


#define FLASHCONFIG_IN_ASW TRUE


#define FLASHCONFIG_CBPWR_PORT_INIT_MANUAL FALSE


/*
 * The list of all blocks used in normal operation
 */
extern CBFlashBlock_Config_t* FlashConfig_SoftwareBlocks[];

typedef enum
{
	FLASHCONFIG_USERTYPES_OPTIONALVERIFICATIONPARAMETERUNUSED = 24596,
	FLASHCONFIG_USERTYPES_ASWVERSIONINFO = 17212,
	FLASHCONFIG_USERTYPES_SUPPORTOFCOMPRESSION = 3225,
	FLASHCONFIG_USERTYPES_CBPWR_ENABLEMONITORINGMODULEINCB = 22693,
	FLASHCONFIG_USERTYPES_CBPWR_QSPIHWUNITBASEADDRESS = 64475,
	FLASHCONFIG_USERTYPES_CBPWR_QSPIGLOBALCONREGVALUE = 26378,
	FLASHCONFIG_USERTYPES_CBPWR_QSPISSOCREGVALUE = 59232,
	FLASHCONFIG_USERTYPES_CBPWR_QSPIBACONREGVALUE = 52445,
	FLASHCONFIG_USERTYPES_CBPWR_QSPIECONREGVALUE = 6918,
	FLASHCONFIG_USERTYPES_CBPWR_QSPIPISELREGVALUE = 35444,
	FLASHCONFIG_USERTYPES_CBPWR_PORT01ADDRESS = 38393,
	FLASHCONFIG_USERTYPES_CBPWR_PORT01MASK = 42453,
	FLASHCONFIG_USERTYPES_CBPWR_PORT01VALUE = 3507,
	FLASHCONFIG_USERTYPES_CBPWR_PORT02ADDRESS = 38649,
	FLASHCONFIG_USERTYPES_CBPWR_PORT02MASK = 38863,
	FLASHCONFIG_USERTYPES_CBPWR_PORT02VALUE = 7992,
	FLASHCONFIG_USERTYPES_CBPWR_PORT03ADDRESS = 38905,
	FLASHCONFIG_USERTYPES_CBPWR_PORT03MASK = 34374,
	FLASHCONFIG_USERTYPES_CBPWR_PORT03VALUE = 7865,
	FLASHCONFIG_USERTYPES_CBPWR_PORT04ADDRESS = 37113,
	FLASHCONFIG_USERTYPES_CBPWR_PORT04MASK = 58226,
	FLASHCONFIG_USERTYPES_CBPWR_PORT04VALUE = 10790,
	FLASHCONFIG_USERTYPES_CBPWR_PORT05ADDRESS = 37369,
	FLASHCONFIG_USERTYPES_CBPWR_PORT05MASK = 62203,
	FLASHCONFIG_USERTYPES_CBPWR_PORT05VALUE = 11175,
	FLASHCONFIG_USERTYPES_CBPWR_PORT06ADDRESS = 37625,
	FLASHCONFIG_USERTYPES_CBPWR_PORT06MASK = 49377,
	FLASHCONFIG_USERTYPES_CBPWR_PORT06VALUE = 14636,
	FLASHCONFIG_USERTYPES_CBPWR_PORT07ADDRESS = 37881,
	FLASHCONFIG_USERTYPES_CBPWR_PORT07MASK = 53608,
	FLASHCONFIG_USERTYPES_CBPWR_PORT07VALUE = 14509,
	FLASHCONFIG_USERTYPES_CBPWR_PORT08ADDRESS = 40056,
	FLASHCONFIG_USERTYPES_CBPWR_PORT08MASK = 6785,
	FLASHCONFIG_USERTYPES_CBPWR_PORT08VALUE = 16539,
	FLASHCONFIG_USERTYPES_CBPWR_PORT09ADDRESS = 40312,
	FLASHCONFIG_USERTYPES_CBPWR_PORT09MASK = 2824,
	FLASHCONFIG_USERTYPES_CBPWR_PORT09VALUE = 16666,
	FLASHCONFIG_USERTYPES_CBPWR_PORT10ADDRESS = 34160,
	FLASHCONFIG_USERTYPES_CBPWR_PORT10MASK = 46557,
	FLASHCONFIG_USERTYPES_CBPWR_PORT10VALUE = 7482,
	FLASHCONFIG_USERTYPES_CBPWR_PORT11ADDRESS = 33904,
	FLASHCONFIG_USERTYPES_CBPWR_PORT11MASK = 42068,
	FLASHCONFIG_USERTYPES_CBPWR_PORT11VALUE = 7355,
	FLASHCONFIG_USERTYPES_CBPWR_PORT12ADDRESS = 34672,
	FLASHCONFIG_USERTYPES_CBPWR_PORT12MASK = 38478,
	FLASHCONFIG_USERTYPES_CBPWR_PORT12VALUE = 3632,
	FLASHCONFIG_USERTYPES_CBPWR_CHIPTYPE = 34249,

} FlashConfig_UserConfigItem_e;

typedef struct rba_UserConfigItem
{
	 uint32 					uniqueID;
	 uint32                     length;
	 uint32                     arraySize;
	 void*     	                address;

} FlashConfig_UserConfigItem_t;


extern FlashConfig_UserConfigItem_t FlashConfig_AllUserConfigurationItems[]  __attribute__ ((asection(".FlashConfigAll","f=aw")));






typedef struct FlashConfig_Config_s
{
	 uint32 					numFlashBlocks;
	 uint32 					numUserConfigItems;
	 FlashConfig_UserConfigItem_t*	allUserConfiguration_ptr;
	 CBFlashBlock_Config_t     	allBlocks[4];

} FlashConfig_Config_t;

typedef struct FlashConfig_ValidatorTypes_s
{
	 uint32 					uniqueID;
	 CBVerify_Verify_t*     	validationType;

} FlashConfig_ValidatorTypes_t;

typedef struct FlashConfig_FlashDriverType_s
{
	 uint32 					uniqueID;
	 CBFlashType_Flash_t*     	flashType;

} FlashConfig_FlashDriverType_t;


extern FlashConfig_ValidatorTypes_t FlashConfig_validatorTypes[3];
extern FlashConfig_FlashDriverType_t FlashConfig_flashDriverTypes[2];

/**
 * enum for flash Drivers
 */
typedef enum
{
	FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLS = 62568 ,
	FLASHCONFIG_FLASHDRIVERTYPE_CBFLASHTYPEFLSDECOMPRESSING = 28686 ,

} FlashConfig_FlashTypes_t;

/**
 * enum for Validators
 */
typedef enum
{
	FLASHCONFIG_VALIDATOR_CBVERIFYCRC32 = 57801,
	FLASHCONFIG_VALIDATOR_CBVERIFYINFOBLOCK = 4646,
	FLASHCONFIG_VALIDATOR_CBVERIFYECUSECU = 34019,

} FlashConfig_ValidatorType_t;




extern FlashConfig_Config_t FlashConfig_AllSoftwareBlocks  __attribute__ ((asection(".FlashConfigStart","f=aw")));

/**
 * defines for TPROT configuration: FLASHCONFIG_TPROT_FIREWALL_CONFIG and FLASHCONFIG_TPROT_FIREWALL_IS_ENABLED definitions
 * for the CBFlashInterface
 */

#define FLASHCONFIG_TPROT_FIREWALL_DISABLED 1 /* TPROT Firewall is not active */
#define FLASHCONFIG_TPROT_FIREWALL_FULL     2 /* TPROT Firewall is active, with full buffersize => up to 10(?) InfoBLocks can be programmed at a time */
#define FLASHCONFIG_TPROT_FIREWALL_LIMITED  3 /* TPROT Firewall is active, with lean buffersize => only 1 InfoBLock can be programmed at a time */



#define FLASHCONFIG_TPROT_FIREWALL_CONFIG     FLASHCONFIG_TPROT_FIREWALL_FULL

#define FLASHCONFIG_TPROT_FIREWALL_IS_ENABLED (FLASHCONFIG_TPROT_FIREWALL_CONFIG != FLASHCONFIG_TPROT_FIREWALL_DISABLED)
#define FLASHCONFIG_ECUSECU_IS_ENABLED 	 FLASHCONFIG_TPROT_FIREWALL_IS_ENABLED

/**
 * defines for Flash driver debugging or error reason calculation in CBFlashTypeFls
 */

#define FLASHDRIVER_ERROR_REASON_SUPPORTED TRUE

/**
 * define for deCompression is supported by the Flash driver or not
 */

#define FLASHDRIVER_DECOMPRESSING_SUPPORT TRUE

/**
 * define for Customer specific Signature check is Supported or not
 */


#define FLASHDRIVER_CUSTOMER_SIGNATURE_SUPPORT     FALSE





/**************************************************************************************************************************************/







/*
 * The nuber of blocks in the array FlashConfig_SoftwareBlocks
 */
uint32 FlashConfig_NumOfSoftwareBlocks(void);






/* _FLASHCONFIG_CFG_H_ */
#endif

