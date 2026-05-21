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

#ifndef __CBFLASHBLOCK_H__
#define __CBFLASHBLOCK_H__

#include "CBFlashSubBlock.h"
#include "CBMarker.h"

/**
 * A macro for the calculation of the length of a block based on start- and end-address
 */
/* MISRA RULE 19.7 VIOLATION: The Misra Warning is wrong. Functions cannot be used in static declarations. */
#define CALC_LENGTH(start,end) (((end)+1ul)-(start))
/**
 * A macro definition to calculate the end-address based on start-address and length
 */
/* MISRA RULE 19.7 VIOLATION: The Misra Warning is wrong. Functions cannot be used in static declarations. */
#define CALC_END(start,len)    (((start)+(len))-1ul)

/**
 * The general return type for functions provided by this FC.
 */
typedef enum
{
  CBFLASHBLOCK_SUCCESS, /*!< operation terminated successfully */
  CBFLASHBLOCK_PENDING, /*!< The operation requires more time to perform the task. Call again with same arguments. */
  CBFLASHBLOCK_ERROR    /*!<The operation was performed and found an error.  */
} CBFlashBlock_Result_t;

/**
 * Type for the definition of the dynamic memory status
 */
typedef enum
{
  /** When the block was successfully checked by some kind of validation algorithm the state can be set to this state by the user */
  CBFLASHBLOCK_VALID,
  /** When the block status is not known (default state after initialization in init) */
  CBFLASHBLOCK_UNKNOWN,
  /** During the erase process */
  CBFLASHBLOCK_ERASE_IN_PROGRESS,
  /** When the block was successfully erased */
  CBFLASHBLOCK_ERASED,
  /** When the block was erased and started to be programmed */
  CBFLASHBLOCK_PARTLY_ERASED,
  /** When the block was programmed and HSM checked*/
  CBFLASHBLOCK_PROGRAMMED_HSM_OK,
  /** When the any part of the block was successfully programmed but not Validated. */
  CBFLASHBLOCK_VALIDATION_TO_BE_PERFORMED,
  /** When the any part of the block was successfully programmed and Validated but not marked valid. */
  CBFLASHBLOCK_VALIDATION_PERFORMED_SUCCESSFULLY,
  /** When the block was validated with negative result. */
  CBFLASHBLOCK_INVALID
} CBFlashBlock_Status_t;

/**
 * Type for configuration of the different logical memory types.
 */
typedef enum
{
    /** Startup Block */
    CBFLASHBLOCK_SB,

    /** Customer Boot Block */
    CBFLASHBLOCK_CB,
    /** Application software */
    CBFLASHBLOCK_ASW,
    /** Application software */
    CBFLASHBLOCK_ASW0,
    /** Application software */
    CBFLASHBLOCK_ASW1,
    /** Application software */
    CBFLASHBLOCK_ASW2,
    /** Application software */
    CBFLASHBLOCK_ASW3,
    /** Application software */
    CBFLASHBLOCK_ASW4,
    /** Application software */
    CBFLASHBLOCK_ASW5,
    /** Application software */
    CBFLASHBLOCK_ASW6,
    /** Application software */
    CBFLASHBLOCK_ASW7,
    /** Application software */
    CBFLASHBLOCK_ASW8,
    /** Application software */
    CBFLASHBLOCK_ASW9,

    /** Data area */
    CBFLASHBLOCK_DAT,
    /** Data area */
    CBFLASHBLOCK_DAT0,
    /** Data area */
    CBFLASHBLOCK_DAT1,
    /** Data area */
    CBFLASHBLOCK_DAT2,
    /** Data area */
    CBFLASHBLOCK_DAT3,
    /** Data area */
    CBFLASHBLOCK_DAT4,
    /** Data area */
    CBFLASHBLOCK_DAT5,
    /** Data area */
    CBFLASHBLOCK_DAT6,
    /** Data area */
    CBFLASHBLOCK_DAT7,
    /** Data area */
    CBFLASHBLOCK_DAT8,
    /** Data area */
    CBFLASHBLOCK_DAT9,

    /** Variant Data area */
    CBFLASHBLOCK_VDS,
    /** Volcano data block */
    CBFLASHBLOCK_VOLCANO,
    /** CB Backup Block */
    CBFLASHBLOCK_CB2,

    /** CB Pimary BootLoader Block original position*/
    CBFLASHBLOCK_CB_PBL,
    /** CB Secondory BootLoader Block original position*/
    CBFLASHBLOCK_CB_SBL,

    /** HSM1 Block orig position*/
    CBFLASHBLOCK_HSM1,
    /** HSM2 Block orig position*/
    CBFLASHBLOCK_HSM2,

    /** HSM1 Block backup position*/
    CBFLASHBLOCK_HSM1_BACKUP,

    /** HSM2 Backup Block */
    CBFLASHBLOCK_HSM2_BACKUP,
    /** TPROT memory block */
    CBFLASHBLOCK_TPROT,
    /** TPROT memory backup block */
    CBFLASHBLOCK_TPROT_BACKUP,
	/** SVK Backup History Block */
    CBFLASHBLOCK_SVK,
    /** User defined block 0*/
    CBFLASHBLOCK_USER_BLOCK0,
    /** User defined block 1*/
    CBFLASHBLOCK_USER_BLOCK1,
    /** User defined block 2*/
    CBFLASHBLOCK_USER_BLOCK2,
    /** User defined block 3*/
    CBFLASHBLOCK_USER_BLOCK3,
    /** User defined block 4*/
    CBFLASHBLOCK_USER_BLOCK4,
    /** User defined block 5*/
    CBFLASHBLOCK_USER_BLOCK5,
    /** User defined block 6*/
    CBFLASHBLOCK_USER_BLOCK6,
    /** User defined block 7*/
    CBFLASHBLOCK_USER_BLOCK7,
    /** User defined block 8*/
    CBFLASHBLOCK_USER_BLOCK8,
    /** User defined block 9*/
    CBFLASHBLOCK_USER_BLOCK9,
    /** User defined block 10*/
    CBFLASHBLOCK_USER_BLOCK10,
    /** User defined block 11*/
    CBFLASHBLOCK_USER_BLOCK11,
    /** User defined block 12*/
    CBFLASHBLOCK_USER_BLOCK12,
    /** User defined block 13*/
    CBFLASHBLOCK_USER_BLOCK13,
    /** User defined block 14*/
    CBFLASHBLOCK_USER_BLOCK14,
    /** User defined block 15*/
    CBFLASHBLOCK_USER_BLOCK15,
    /** User defined block 16*/
    CBFLASHBLOCK_USER_BLOCK16,
    /** User defined block 17*/
    CBFLASHBLOCK_USER_BLOCK17,
    /** User defined block 18*/
    CBFLASHBLOCK_USER_BLOCK18,
    /** User defined block 19*/
    CBFLASHBLOCK_USER_BLOCK19,
    /** User defined block 20*/
    CBFLASHBLOCK_USER_BLOCK20,
    /** User defined block 21*/
    CBFLASHBLOCK_USER_BLOCK21,
    /** User defined block 22*/
    CBFLASHBLOCK_USER_BLOCK22,
    /** User defined block 23*/
    CBFLASHBLOCK_USER_BLOCK23,
    /** User defined block 24*/
    CBFLASHBLOCK_USER_BLOCK24,

} CBFlashBlock_LogicalType_t;

/**
 * Type to configure several validation operations.
 *
 * A single validation operation gets configured in a configuration object of type \ref CBFlashSubBlock_VerificationConfig_t.
 * Since in some use-cases more than one validation needs to be performed using the same algorithm on different areas of one memory block
 * this configuration object hold an array of type CBFlashSubBlock_VerificationConfig_t.
 * So the normal use case for this array referenced by \ref CBFlashBlock_VerificationConfigList_t#subBlockVerificationConfigs is to hold
 * one or more configurations of type \ref CBFlashSubBlock_VerificationConfig_t <b>using the same algorithm</b>.
 *
 * In contrast to this on the block level (\ref CBFlashBlock_Config_t#verificationConfigs) several different objects of
 * this type (\ref CBFlashBlock_VerificationConfigList_t) can be configured to hold different algorithms for the validation.
 *
 * Example:
 *
 * Assume one physical memory block of 256KByte (which can only be erased as a whole) holds VariantDataSet (VDS) and DataSet (DS).
 * In this case two blocks of CRC32 check get configured in \ref CBFlashSubBlock_VerificationConfig_t. Both together are used
 * for validation of the complete 256KByte block and therefore both are put into one array to which  subBlockVerificationConfigs points.
 *
 */
typedef struct
{
    /**
     * The pointer to the array of different memory areas using (normally) the same algorithm for the verification.
     */
    CBFlashSubBlock_VerificationConfig_t *subBlockVerificationConfigs;
    /**
     * The number of entries in the array to which  \ref subBlockVerificationConfigs points to.
     */
    uint8 numOfSubBlockVerificationConfigs;
    /** <b>Internal usage only:</b> The current block validated. This needs to be set to -1 in initialization. Used during the processing of validation.  */
    sint8 verificationBlock;
    /** The Validator algo type  */
    uint16 validatorType;
} CBFlashBlock_VerificationConfigList_t;

/**
 * The root type for the configuration of a memory block. It is designed for flexibility in the hope that it can express all
 * relevant configuration requirements.
 *
 * Basically any software block shall have an instance of this type holding all relevant information on the
 * configuration. The configuration has several parts which need to be configured to include all relevant
 * information. Some informations are redundant to ensure flexibility and wide possibility of usage. This
 * might seem to be a weakness of the concept but other approaches limited the flexibility too much.  Moreover
 * the structure consists of parts which need to be configured and which are used in a static way while other
 * parts are used during runtime and have a dynamic behaviour.
 *
 * The instances of this configurations are passed to the functions defined also in this file to allow easy
 * usage in a global customer specific state machine for flash re-programming.
 *
 * The configuration of a CBFlashBlock_Config_t consists of
 * -# subProgramBlocks (\ref CBFlashBlock_Config_t#subProgramBlocks and \ref CBFlashBlock_Config_t#numOfSubProgramBlocks)
 *      - This item configures one or more memory areas which belong to the complete block. To each of the sub-blocks a sequence
 *        of commands \ref CBFlashBlock_FlashProgStart, \ref CBFlashBlock_FlashProgDo and \ref CBFlashBlock_FlashProgEnd
 *        can be send.
 *      - The commands on the upper level cannot go beyond the size of the areas defined for the sub-block. However the start address
 *        and length of the command on upper layer will be compared to the defined SubBlocks (\ref CBFlashSubBlock_ProgConfig_t) and will go the
 *        the required block. With other words: On one block having several subBlocks the main control state
 *        machine can program the blocks without knowledge about handling of the sub blocks. The arguments to the functions are always only referring to the top-level block
 *        configuration and do not have to care about the sub-blocks.
 *      - Take care: TPROT does not handle gaps and non-transfered areas
 *      - The TPROT interface is implemented for TriCore flash type. For details refer \ref
 *        CBFlashTypeTriCore. Please also remember that TPROT will only work if the TPROT verification algorithm
 *        gets initialized before.
 * -# subEraseBlocks (\ref CBFlashBlock_Config_t#subEraseBlocks and \ref CBFlashBlock_Config_t#numOfSubEraseBlocks)
 *      - This item configures one or more memory areas which get erased when the function \ref CBFlashBlock_FlashEraseStart and
 *         \ref CBFlashBlock_FlashEraseDo are called
 *      - This will internally execute an invalidation of the block by writing the invalidationMarker(s) (\ref
 *         CBFlashBlock_Config_t#invalidationMarker) to the flash before erasing the memory.
 *      - Take care that the configured \ref CBFlashBlock_Config_t#subEraseBlocks need to match to physical erasable memory.
 * -# verificationConfigs (\ref CBFlashBlock_Config_t#verificationConfigs and CBFlashBlock_Config_t#numOfVerificationConfigs)
 *      - This item configures one or more memory areas to validate with a verification algorithm.
 *      - This item has one indirection level more than the configurations before. This enables to configure different algorithms
 *        to run on one or more memory areas. Example: TPROT verification, CRC32 verification and InfoBlcok verification can be configured for the
 *        same memory area. InfoBlock verification algorithm is used on system startup to get the initial \ref blockStatus. TPROT verification
 *        algorithm is used during the programming of the block and after this is successful CRC32 verification is additionally performed.
 *      - The different configured algorithms are configured in an array of \ref CBFlashBlock_VerificationConfigList_t and the index of the verification configuration
 *        is passed as an argument to the validation functions \ref CBFlashBlock_ValidateInitialise, \ref CBFlashBlock_ValidatePerform and \ref CBFlashBlock_ValidateMarkValidOnValidatorLevel
 *      - The call to the functions \ref CBFlashBlock_ValidateInitialise, \ref CBFlashBlock_ValidatePerform and \ref CBFlashBlock_ValidateMarkValidOnValidatorLevel and the usage depends on the individual
 *        verification algorithm. This is especially important for the "mark valid" step. Basically "mark valid" can run on verification algorithm level
 *        (\ref CBFlashBlock_ValidateMarkValidOnValidatorLevel) or on the block level (\ref CBFlashBlock_ProgramValidationMarkersOnBlockLevel).
 * -# invalidationMarker (\ref CBFlashBlock_Config_t#invalidationMarker and CBFlashBlock_Config_t#numOfInvalidationMarker)
 *      - This item configures 0..n invalidation markers.
 *      - Any invalidation marker configured here will be written to flash directly before the configured erase blocks (\ref CBFlashBlock_Config_t#subEraseBlocks)
 *        get erased.
 *      - The configured invalidation markers shall be located in such a way that the startup InfoBlock check includes them in the
 *        CRC32 check. Otherwise this feature might not work (except a customer defined extra check is implemented).
 * -# validationMarker (\ref CBFlashBlock_Config_t#validationMarker and CBFlashBlock_Config_t#numOfValidationMarker)
 *      - In this item 0..n validation markers can be configured.
 *      - any configured validation marker will be filtered out during the programming phase
 *      - Preferable the end marker (aka. DEADBEEF marker) shall be configured here were the location is chosen in such a way that the marker is located on the
 *        beginning of a 256byte page (for TriCore internal Flash). Strictly speaking the requirement is that the marker can be written to the flash without
 *        side effects.
 *      - The validation marker can be programmed using the function \ref CBFlashBlock_ProgramValidationMarkersOnBlockLevel. This shall normally be triggered after all verifications on
 *        a software block and the checks that all blocks match together (this is often customer specific) are performed. The validation marker shall
 *        be checked during the ECU startup.
 * -# logicalType (\ref CBFlashBlock_Config_t#logicalType and \ref CBFlashBlock_LogicalType_t)
 *      - The logical type of the block. This is provided for convenience and not used within the utility methods.
 *      - Different logical types are provided. It depends on the main state machines requirements which set of values to use.
 * -# blockStatus (\ref CBFlashBlock_Config_t#blockStatus and \ref CBFlashBlock_Status_t)
 *      - The status of the block is represented in this. It will be updated during the processing partly automatically (refer documentation in \ref CBFlashBlock_Status_t).
 *      - The users state machine shall set this state to CBFlashBlock_Status_t#CBFLASHBLOCK_VALID when an appropriate check on the block was performed.
 * -# <b>Internal usage only:</b>eraseBlockNumber (\ref CBFlashBlock_Config_t#eraseBlockNumber)
 *      - Used during the erase process. -1 is inactive; otherwise the index of the erase area just erasing
 * -# <b>Internal usage only:</b>invalidationBlockNumber ( \ref CBFlashBlock_Config_t#invalidationBlockNumber)
 *      - Used during the invalidation process. -1 is inactive; otherwise the index of the invalidation area just invalidating
 * -# <b>Internal usage only:</b>invalidateState (\ref CBFlashBlock_Config_t#invalidateState)
 * -# <b>Internal usage only:</b>lastProgrammingBlock (\ref CBFlashBlock_Config_t#lastProgrammingBlock)
 * -# <b>Internal usage only:</b>transferAddress (\ref CBFlashBlock_Config_t#transferAddress)
 * -# <b>Internal usage only:</b>transferLen (\ref CBFlashBlock_Config_t#transferLen)
 */
typedef struct CBFlashBlock_Config_s
{
  /**
   * The validation configurations for this block
   */
  CBFlashBlock_VerificationConfigList_t* verificationConfigs;
  /**
   * The number of different validation configurations for this block
   */
  uint8 numOfVerificationConfigs;

  /**
   * The erase sub-blocks configured for this block.
   */
  CBFlashSubBlock_ProgConfig_t* subEraseBlocks;
  /**
   * The number of sub-erase blocks configured in \ref CBFlashBlock_Config_t#subEraseBlocks
   */
  uint8 numOfSubEraseBlocks;

  /**
   * The program sub-blocks configured for this block.
   */
  CBFlashSubBlock_ProgConfig_t* subProgramBlocks;
  /**
   * The number of sub-program blocks configured in \ref CBFlashBlock_Config_t#subProgramBlocks
   */
  uint8 numOfSubProgramBlocks;

  /**
   * The invalidation markers configured for this block.
   */
  CBMarker_Marker_t* invalidationMarker;
  /**
   * The number of CBMarkers configured in \ref CBFlashBlock_Config_t#invalidationMarker
   */
  uint8 numOfInvalidationMarker;

  /**
   * The validation markers configured for this block.
   */
  CBMarker_Marker_t* validationMarker;
  /**
   * The number of CBMarkers configured in \ref CBFlashBlock_Config_t#validationMarker
   */
  uint8 numOfValidationMarker;

  /**
   * The logical type of the block. \ref CBFlashBlock_LogicalType_t
   */
  CBFlashBlock_LogicalType_t logicalType;

  /** The status of the block. It will be updated during the processing partly automatically (refer documentation in \ref CBFlashBlock_Status_t).
   *  The users state machine shall set this state to CBFlashBlock_Status_t#CBFLASHBLOCK_VALID when an appropriate check on the block was performed. Will be set to CBFLASHBLOCK_UNKNOWN in the function \ref CBFlashBlock_BlockFinishInit. */
  CBFlashBlock_Status_t blockStatus;

  /** <b>Internal usage only:</b> The last block to which a program command went. Used for internal optimization. Will be set to NULL in the function \ref CBFlashBlock_BlockFinishInit. */
  CBFlashSubBlock_ProgConfig_t* lastProgrammingBlock;

  /** <b>Internal usage only:</b> The transfer address during the programming phase. Required for the calculation of the validation marker filtering. Will be set to 0 in the function \ref CBFlashBlock_BlockFinishInit. */
  uint32 transferAddress;
  /** <b>Internal usage:</b> The number of bytes still to be transfered in the current transfer phase. Required for the calculation of the validation marker filtering. Will be set to 0 in the function \ref CBFlashBlock_BlockFinishInit. */
  uint32 transferLen;

} CBFlashBlock_Config_t;

/**
 * @fn CBFlashBlock_BlockFinishInit
 * Convenience function to set all internal variables in the CBFlashBlock_Config_t to correct initial values.
 *
 * Normal usage is to configure the relevant entries as described in the \ref CBFlashBlock_Config_t and the to call this function.
 * @param block The block configuration to use.
 */
void CBFlashBlock_BlockFinishInit(CBFlashBlock_Config_t* block);

/**
 * @fn
 * The initialisation function for all included state machines. This is to be called in the ini and in
 * case the complete system shall be re-initialised. This might be the case when a Communication get broken.
 */
void CBFlashBlock_ini(void);

/**
 * @fn CBFlashBlock_FlashEraseStart
 * Function to start the erase process on a configured memory block (\ref CBFlashBlock_Config_t).
 * This function will first set the \ref CBFlashBlock_Config_t#blockStatus to \ref CBFLASHBLOCK_INVALID, then invalidate the block
 * as per the invalidation configuration and after this erase the memory. Finally it will set the
 * block status \ref CBFlashBlock_Config_t#blockStatus to \ref CBFLASHBLOCK_ERASED
 * @param block The block configuration to use.
 * @return
 * - CBFLASHBLOCK_SUCCESS in case of successful start of the erase process. Next operation needs to be to call  \ref CBFlashBlock_FlashEraseDo.
 * - CBFLASHBLOCK_ERROR in case of an error. The operation could not be initiated.
 * @remarks This function will not return CBFLASHBLOCK_PENDING.
 */
CBFlashBlock_Result_t CBFlashBlock_FlashEraseStart(CBFlashBlock_Config_t* block);
/**
 * @fn CBFlashBlock_FlashEraseDo
 * This function polls the status of the already running erase process. The block which was passed to the
 * prior  \ref CBFlashBlock_FlashEraseStart is used.
 * @return
 * - CBFLASHBLOCK_SUCCESS in case of successful completion of the erase process.
 * - CBFLASHBLOCK_ERROR in case of an error during the erase process.
 * - CBFLASHBLOCK_PENDING in case the function needs more time to operate. Call again.
 */
CBFlashBlock_Result_t CBFlashBlock_FlashEraseDo(void);

/**
 * @fn CBFlashBlock_FlashProgStart
 * Function to start the programming process on a configured memory block (\ref CBFlashBlock_Config_t).
 * This function will first find the correct sub-block for the programming address and length and
 * then set the \ref CBFlashBlock_Config_t#blockStatus to \ref CBFLASHBLOCK_INVALID and remember the addresses.
 *
 * Please remember that for the \ref CBFlashTypeTriCore the TPROT validation shall be initialized before (\ref CBFlashBlock_ValidateInitialise)
 * @param block The block configuration to use.
 * @param address The address to program to.
 * @param The number of bytes expected overall for this transfer.
 * @param decompressing TRUE, in case decompressing shall be used, FALSE for normal transfer
 * @return
 * - CBFLASHBLOCK_SUCCESS in case of successful start of the programming process. Next operation needs to be to call \ref CBFlashBlock_FlashProgDo.
 * - CBFLASHBLOCK_ERROR in case of an error. The operation could not be initiated.
 * - CBFLASHBLOCK_PENDING in case the function needs more time to operate. Call again with same parameters. Remark: For \ref CBFlashTypeTriCore
 *      this function is guaranteed not to return CBFLASHBLOCK_PENDING.
 */
CBFlashBlock_Result_t CBFlashBlock_FlashProgStart(CBFlashBlock_Config_t* block, uint32 address, uint32 length, boolean decompressing);

/**
 * @CBFlashBlock_FlashProgDo
 * This function performs the programming process on the memory block. The function \ref CBFlashBlock_FlashProgStart
 * had to be called before a call to this function. The data passed will be filtered in such a way that validation markers
 * do not get written to flash by the usage of this function. For the \ref CBFlashTypeTriCore all the data will be copied to an internal
 * buffer which shall be big enough to hold the maximum number of bytes that can be transfered within one message on the network layer
 * (depends on the configuration of the message buffer). This value shall be defined in \ref COMMUNICATIONBUFFERSIZE. For this setup
 * under normal CAN transfer rates of 500KBaud without compression this function will simply return successfully. Only for higher transfer rates
 * pending will appear as a return value.
 *
 * @param block The block configuration to use.
 * @param data The data to program
 * @param length The number of bytes in the array to which data points.
 * @return
 * - CBFLASHBLOCK_SUCCESS: The data were successfully copied to the internal buffer and are scheduled for programming.
 * - CBFLASHBLOCK_ERROR: The data could not be accepted. An Error happened when the data were copied to the internal buffer or
 *      data passed earlier to this function could not be programmed.
 * - CBFLASHBLOCK_PENDING: Data passed to this function earlier were not programmed to flash completely before. Call again with the same arguments.
 */
CBFlashBlock_Result_t CBFlashBlock_FlashProgDo(CBFlashBlock_Config_t* block, uint8* data, uint32 len);

/**
 * @fn CBFlashBlock_FlashProgEnd
 * This function needs to be called on the end of a transfer to the memory.
 *
 * It will check that all expected bytes were transfered and will write the remaining bytes in RAM to Flash.
 * (Remember: only a multiplicative of 256 bytes can be written to flash and there shall never be two programming
 * requests to the same address. Because of this at the end of a transfer phase some bytes may still be left in the
 * internal buffer of this flash driver).
 * It will inform the TPROT that the block was completed.
 * @param block The block configuration to use.
 * @return
 * - CBFLASHBLOCK_SUCCESS: The block was completed successfully.
 * - CBFLASHBLOCK_ERROR: An error happened. Not all data were written to flash or TPROT reported a problem.
 * - CBFLASHBLOCK_PENDING: More time is required to finish the block.
 */
CBFlashBlock_Result_t CBFlashBlock_FlashProgEnd(CBFlashBlock_Config_t* block);

/**
 * @fn CBFlashBlock_ProgramValidationMarkersOnBlockLevel
 * This function writes the ValidationMarker on Block Level to the flash.
 *
 * This function shall be used to write the configured validation markers to the flash. The validation markers
 * get filtered out of the transfered data as described in the \ref CBFlashBlock_FlashProgDo function. If a
 * marker was already written to flash before this will be detected and a second write access will be prohibited.
 *
 * @param block The block configuration to use.
 * @return
 * - CBFLASHBLOCK_SUCCESS: The validation markers were written successfully.
 * - CBFLASHBLOCK_ERROR: An error happened. The markers were not written to flash.
 * - CBFLASHBLOCK_PENDING: More time is required to write the markers.
 */
CBFlashBlock_Result_t CBFlashBlock_ProgramValidationMarkersOnBlockLevel(CBFlashBlock_Config_t* block);

/**
 * @fn CBFlashBlock_ValidateInitialise
 * Initiate the validation of a block as per the configuration referenced by the block and the index of the validation in the block.
 *
 * This function is called to initialize the validation as per the specification given in the \ref CBFlashBlock_Config_t#verificationConfigs.
 * The configuration entry verificationConfigs holds a reference to an array of different validation configurations. The parameter validationConfigNumber
 * of this function is used to select the configurations which shall be used.
 *
 * @remarks
 * - The \ref CBVerifyTProt needs to be initialized with this function before the download process is started
 *   (that is before \ref CBFlashBlock_FlashProgStart gets called).
 *   This is required to pass all downloaded data to TPROT before they get programmed to flash. This is a special handling required due to
 *   TPROT system.
 * - Some verification algorithms might not define an initialization. It is still safe and recommended to call
 *   this function to process any verification in the same manner.
 *
 * @param block The block configuration to use.
 * @param validationConfigNumber The index of the validation configuration in the blocks verificationConfigs
 * @return
 * - CBFLASHBLOCK_SUCCESS: The initialization was successful.
 * - CBFLASHBLOCK_ERROR: An error happened. The algorithm could not be initialized.
 * - CBFLASHBLOCK_PENDING: More time is required to initialize the algorithm. Currently this return value is not used.
 *      Please refer to the used algorithms if this return value would create extra checks in the software or can be ignored.
 *
 */
CBFlashBlock_Result_t CBFlashBlock_ValidateInitialise(CBFlashBlock_Config_t* block, uint32 validationConfigNumber);

/**
 * @fn CBFlashBlock_ValidatePerform
 * This function is called to poll the status of the validation.
 *
 * @param block The block configuration to use.
 * @param validationConfigNumber The index of the validation configuration in the blocks verificationConfigs
 * @return
 * - CBFLASHBLOCK_SUCCESS: The validation was completed successfully.
 * - CBFLASHBLOCK_ERROR: An error happened. The validation was not successful.
 * - CBFLASHBLOCK_PENDING: More time is required to validate.
 *
 * @remarks
 * This function does not check if the initialization function \ref CBFlashBlock_ValidateInitialise
 * was called before. The user has to ensure the correct order of commands.
 */
CBFlashBlock_Result_t CBFlashBlock_ValidatePerform(CBFlashBlock_Config_t* block, uint32 validationConfigNumber);

/**
 * @fn CBFlashBlock_ValidateMarkValidOnValidatorLevel
 *  This function can be used to write markers which are present on validator level to flash.
 *
 *  This kind of marker is usually the TPROT mechanism to hold back the Prolog of the InfoBlock structures during the
 *  download process. This has nothing to do with the markers configured for the block (!).
 *
 * @param block The block configuration to use.
 * @param validationConfigNumber The index of the validation configuration in the blocks verificationConfigs
 * @return
 * - CBFLASHBLOCK_SUCCESS: The marker(s) was/were written successfully to flash.
 * - CBFLASHBLOCK_ERROR: An error happened. The marker(s) was/were not written.
 * - CBFLASHBLOCK_PENDING: More time is required to write the marker(s).
 */
CBFlashBlock_Result_t CBFlashBlock_ValidateMarkValidOnValidatorLevel(CBFlashBlock_Config_t* block, uint32 validationConfigNumber);

/**
 * @fn CBFlashBlock_ProgramBlockIncludesRange
 * This function can be used to get the information if an address range is included in the configured program blocks.
 * @param block The block configuration to use.
 * @param address The start address of the range to check for
 * @param length The length of the range
 * @return
 * - TRUE: The requested range is included in the configured program blocks
 * - FALSE: The requested range is not included in the configured program blocks
 */
boolean CBFlashBlock_ProgramBlockIncludesRange(CBFlashBlock_Config_t* block, uint32 address, uint32 length);

/**
 * @fn CBFlashBlock_GetSubProgramBlockIncludesRange
 * This function can be used to get the subProgramming block if an address range is included in the configured program blocks.
 * @param block The block configuration to use.
 * @param address The start address of the range to check for
 * @param length The length of the range
 * @param exactRange TRUE,sub block memory range is exactly matching to the memory range given as Arguments FALSE,sub block memory range includes the memory range given as Arguments
 * @return
 * - Pointer to CBFlashSubBlock_ProgConfig_t: Pointer to the sub programming block which includes the requested address range.
 * - NULL_PTR: The requested range is not included in the configured program blocks
 */
CBFlashSubBlock_ProgConfig_t* CBFlashBlock_GetSubProgramBlockIncludesRange(CBFlashBlock_Config_t* block, uint32 address, uint32 length, boolean exactRange);

/**
 * @fn CBFlashBlock_GetSubEraseBlockIncludesRange
 * This function can be used to get the suberase block if an address range is included in the configured erase blocks.
 * @param block The block configuration to use.
 * @param address The start address of the range to check for
 * @param length The length of the range
 * @param exactRange TRUE,sub block memory range is exactly matching to the memory range given as Arguments FALSE,sub block memory range includes the memory range given as Arguments
 * @return
 * - Pointer to CBFlashSubBlock_ProgConfig_t: Pointer to the sub erase block which includes the requested address range.
 * - NULL_PTR: The requested range is not included in the configured erase sub blocks.
 */
CBFlashSubBlock_ProgConfig_t* CBFlashBlock_GetSubEraseBlockIncludesRange(CBFlashBlock_Config_t* block, uint32 address, uint32 length, boolean exactRange);



/**
 * @fn CBFlashBlock_proc
 * The process for the CBFlashBlock handling.
 */
void CBFlashBlock_proc(void);

#endif
