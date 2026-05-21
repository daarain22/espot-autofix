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
#ifndef __CBVERIFY_H__
#define __CBVERIFY_H__

/**
 * The general return type for validation functions.
 */
typedef enum
{
  CBVERIFY_SUCCESS,/*!< CBVERIFY_SUCCESS: validation terminated successfully  */
  CBVERIFY_PENDING,/*!< CBVERIFY_PENDING: The operation requires more time to perform the task. Call again with same arguments.  */
  CBVERIFY_ERROR
/*!< CBVERIFY_ERROR: The validation was performed and found an error. */
} CBVerify_Success_t;

/**
 * The main structure for a validation algorithm.
 *
 * @see CBFlashBlock_Config_t
 * @see CBVerifyTProt
 * @see CBVerifyCRC32
 * @see CBVerifyInfoBlock
 * @see CBVERIFY_SUCCESS
 * @see CBVERIFY_PENDING
 * @see CBVERIFY_ERROR
 *
 * A CBFlashBlock can have in its configuration several validation algorithms configured (\ref CBFlashBlock_Config_t#verificationConfigs).
 * This structure defines the functions which need to be implemented by a validation algorithm.
 *
 * There can be several validation algorithms installed in the CB. Typical examples are TPROT, CRC32
 * of InfoBlock or an algorithm verifying the checks defined for startup on the InfoBlock structure.
 * - \ref CBVerifyTProt
 * - \ref CBVerifyCRC32
 * - \ref CBVerifyInfoBlock
 *
 * An validation algorithm can also be customer specific and shall then follow the following conventions:
 * -# It can define an initialization command. The main control of the CB can then initialize the algorithm.
 *  Example usage is the TPROT which will register as a listener to the flash programming routines to get all data
 *  passed during the Flash programming of one or several blocks.
 * -# It shall define a function to inform about the position in memory and length of the check to be performed
 * (\ref CBVerify_Verify_t#flashVerificationStart). The address and length comes from the configuration
 * \ref CBFlashSubBlock_VerificationConfig_t. Preferably this function shall not return \ref CBVERIFY_PENDING.
 * -# It shall define a running function (\ref CBVerify_Verify_t#flashVerificationDo). This function shall poll the status
 * of the calculation - it shall not perform the calculation itself to ensure that it can be called from a
 * diagnostic tester service.This function shall return
 *      - \ref CBVERIFY_PENDING during the processing of the verification
 *      - \ref CBVERIFY_SUCCESS in case of good result
 *      - \ref CBVERIFY_ERROR in case of bad result
 * -# It can define a function to mark the memory block(s) valid (\ref CBVerify_Verify_t#flashVerificationMarkValid). Typical
 * application is TPROT which holds back prolog blocks during the download phase and only returns these if the signature
 * check is successful. Please note that this is one way to mark a block valid within the validation algorithm methods. The second
 * validation mechanism is on block level and independent of this method (\ref CBFlashBlock_Config_t#validationMarker).
 *
 */
typedef struct
{
  /** Function to initialize the validation algorithm.
   * @remark If one algorithm is configured multiple times for a block (\ref CBFlashBlock_VerificationConfigList_t#numOfSubBlockVerificationConfigs > 0) then the initialization function
   * for the same algorithm will be called multiple times. The function in the algorithm shall be prepared for this. */
  CBVerify_Success_t (*initialiseVerification)(void);
  /** Function to start the validation algorithm add start with length len */
  CBVerify_Success_t (*flashVerificationStart)(uint32 address, uint32 len, void* pointerToOptionalParameters);
  /** Function to poll the status during the processing returning also the final result. */
  CBVerify_Success_t (*flashVerificationDo)(void);
  /** Optional function to mark the block(s) valid. Typical use case is TPROT writing of Prologs. */
  CBVerify_Success_t (*flashVerificationMarkValid)(void);
} CBVerify_Verify_t;

#endif
