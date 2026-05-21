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
#ifndef __CBFLASHSUBBLOCK_H__
#define __CBFLASHSUBBLOCK_H__

#include "CBFlashType.h"
#include "CBVerify.h"

/**
 * The general return type for functions provided for a SubBlock operation.
 */
typedef enum
{
  CBFLASHSUBBLOCK_SUCCESS,/*!<  The operation was finished successfully.*/
  CBFLASHSUBBLOCK_PENDING,/*!<  The operation takes more time to process.*/
  CBFLASHSUBBLOCK_ERROR
/*!<  An error occurred during the processing.*/
} CBFlashSubBlock_Result_t;

/**
 * A type for configuration of a memory area that can be used for flashing or erasing.
 * Here a start address and a length is specified on which a flash driver can be used. The
 * configuration can be used in the erase block configuration and in the program block configuration.
 * The same configuration object can be used for erasing and programming if the accessible memory areas are matching.
 * Otherwise two different instances of this type need to be created.
 * With outer words: The same type of configuration can be reused for erasing and programming but does not need to
 * be reused. It depends on the context.
 */
typedef struct
{
  /**
   * The start address for programming or erasing
   */
  uint32 address;
  /**
   * The length for programming or erasing
   */
  uint32 length;
  /**
   * The link to the flash driver to use.
   */
  uint32 flashTypeIndex;
  CBFlashType_Flash_t* flashType;
  /**
   * The link to the decompressing flash driver
   */
  uint32 flashTypeDecompressingIndex;
  CBFlashType_Flash_t* flashTypeDecompressing;
  /**
   * active flash type
   */
  CBFlashType_Flash_t* activeFlashType;
} CBFlashSubBlock_ProgConfig_t;

/*
 * For the following function prototypes the documentation is included in the c-code file.
 */
boolean CBFlashSubBlock_IncludesAddress(CBFlashSubBlock_ProgConfig_t* subBlock, uint32 address, uint32 length);
boolean CBFlashSubBlock_IncludesExactAddressRange(CBFlashSubBlock_ProgConfig_t* subBlock, uint32 address, uint32 length);
CBFlashSubBlock_Result_t CBFlashSubBlock_EraseStart(CBFlashSubBlock_ProgConfig_t* subBlock);
CBFlashSubBlock_Result_t CBFlashSubBlock_EraseDo(CBFlashSubBlock_ProgConfig_t* subBlock);

CBFlashSubBlock_Result_t CBFlashSubBlock_ProgStart(struct CBFlashBlock_Config_s *block, CBFlashSubBlock_ProgConfig_t* subBlock, boolean withValidMarkerFilter);
CBFlashSubBlock_Result_t CBFlashSubBlock_ProgStartWithAddress(struct CBFlashBlock_Config_s *block, CBFlashSubBlock_ProgConfig_t* subBlock, uint32 address, uint32 length, boolean withValidMarkerFilter);
CBFlashSubBlock_Result_t CBFlashSubBlock_ProgDo(CBFlashSubBlock_ProgConfig_t* subBlock, uint8* data, uint32 len);
CBFlashSubBlock_Result_t CBFlashSubBlock_ProgEnd(CBFlashSubBlock_ProgConfig_t* subBlock);

CBFlashSubBlock_Result_t CBFlashSubBlock_DecompressingProgStart(struct CBFlashBlock_Config_s *block, CBFlashSubBlock_ProgConfig_t* subBlock, boolean withValidMarkerFilter);
CBFlashSubBlock_Result_t CBFlashSubBlock_DecompressingProgStartWithAddress(struct CBFlashBlock_Config_s *block, CBFlashSubBlock_ProgConfig_t* subBlock, uint32 address, uint32 length, boolean withValidMarkerFilter);

/**
 * A type for the configuration of a validation.
 * With this configuration a start address and length can be specified on which a validation algorithm referenced by the validationType shall be executed.
 *
 */
typedef struct
{
  /**
   * The start address of the validation
   */
  uint32 address;
  /**
   * The length of the validation to perform
   */
  uint32 length;
  /**
   * The link to the algorithm for the specified range in the memory.
   */
  CBVerify_Verify_t* validationType;
  /**
   * A pointer to optional data. This can be used by the validation algorithm as an additional
   * input parameter (offset for CB Info Block validation in CB2 position) or as a comparison value
   * in a CRC32 or signature calculation.
   */
  void* pointerToOptionalParameters;
} CBFlashSubBlock_VerificationConfig_t;

/*
 * For the following function prototypes the documentation is included in the c-code file.
 */

CBFlashSubBlock_Result_t CBFlashSubBlock_ValidateInitialise(CBFlashSubBlock_VerificationConfig_t* subBlock);
CBFlashSubBlock_Result_t CBFlashSubBlock_ValidateStart(CBFlashSubBlock_VerificationConfig_t* subBlock);
CBFlashSubBlock_Result_t CBFlashSubBlock_ValidateDo(CBFlashSubBlock_VerificationConfig_t* subBlock);
CBFlashSubBlock_Result_t CBFlashSubBlock_ValidateMarkValid(CBFlashSubBlock_VerificationConfig_t* subBlock);

#endif
