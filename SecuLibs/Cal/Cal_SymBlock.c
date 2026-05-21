/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Cal$
 * $Class_____:C$
 * $Name______:Cal_SymBlock$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
*********************************************************************************************************
</BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "Cal.h"
#include "Cpl.h"



/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/**
 ***********************************************************************************************************************
 * Cal_SymBlockEncryptStart
 *
 * \brief  Initialization of asymmetric block cipher service
 *
 * AES128: Schedules the key and set the status to SERVICE_ACTIVE
 * For comparison with NIST stnadard test vectors you have to respect the byte ENDIANESS of your machine.
 * Example: NIST key is uint8 Nist_key[16]= {0x10, 0xa5, 0x88, 0x69, 0xd7, 0x4b, 0xe5, 0xa3, 0x74, 0xcf, 0x86, 0x7c, 0xfb, 0x47, 0x38, 0x59}
 * than you have to use for BIGENDIAN byte order
 *
 * Restrictions:
 *
 * Resources:
 *
 * Example:                     Cal_SymBlockEncryptCtxBufType  contextBuffer;
 *                              Cal_ConfigIdType               cfgId = RBA_BCL_AES128_V21;
 *                              Cal_ReturnType                 SymBlockEncryptOK;
 *                              Cal_SymKeyType                 key;
 *
 *                              SymBlockEncryptOK = Cal_SymBlockEncryptStart(cfgId, contextBuffer, &key);
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              The parameter defines the configuration
 *
 * \param   Cal_SymBlockEncryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to a struct with the components
 *                              uint32         length;
 *                              Cal_AlignType  data[CAL_SYM_KEY_MAX_SIZE];
 *                              data array is as great as the longest key for symmetric block ciphers
 *                              as the key length is given in bytes and stored in dwords, the declared data range is
 *                              CAL_SYM_KEY_MAX_SIZE
 *                              parameter length is the number of array elements, evaluated in the specific block cipher
 *                              For comparison with NIST standard test vectors you have to respect the byte ENDIANESS of your machine.
 *                              Example: NIST key is uint8 Nist_key[16]= {0x10, 0xa5, 0x88, 0x69, 0xd7, 0x4b, 0xe5, 0xa3, 0x74, 0xcf, 0x86, 0x7c, 0xfb, 0x47, 0x38, 0x59}
 *                              BIG ENDIAN byte order:       key.length = 16;
 *                                                           key.data[0] = 0x10a58869;
 *                                                           key.data[1] = 0xd74be5a3;
 *                                                           key.data[2] = 0x74cf867c;
 *                                                           key.data[3] = 0xfb473859;
 *                              LITTLE ENDIAN byte order:    key.length = 16;
 *                                                           key.data[0] = 0x6988a510;
 *                                                           key.data[1] = 0xa3e54bd7;
 *                                                           key.data[2] = 0x7c86cf74;
 *                                                           key.data[3] = 0x593847fb;
 *
 *
 *
 * \return  Cal_ReturnType            Evaluates the workflow of the fuction call.
 *                                    CAL_E_NOT_OK: An error occurs
 *                                    CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymBlockEncryptStart(Cal_ConfigIdType cfgId, Cal_SymBlockEncryptCtxBufType contextBuffer,
                                        const Cal_SymKeyType* keyPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

	
    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR))
    {
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_IDLE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType) CPL_SYMBLOCK_CONFIGS))
            {
				returnType = Cpl_SymBlockEncryptStart((const void*) (&Cpl_SymBlock_2_rbaBCL[cfgId]), contextBuffer, keyPtr);

                if(returnType == CAL_E_OK)
                {
                    contextBuffer[CAL_STATUS_POS] = ((Cal_AlignType)CAL_SERVICE_ACTIVE);
                }    
            }
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_SymBlockEncryptUpdate
 *
 *  * \brief Enctryptes blockwise plain text into cipher text
 *
 * Restrictions:
 *
 * Dependencies:
 * Has to be called after Cal_SymBlockEncryptStart and could be called multiple times
 * The parameters cfgId and contextBuffer from the Cal_SymBlockEncryptStart function have to be used in the Cal_SymBlockEncryptUpdate function.
 *
 * Resources:
 *
 * Example:                     Cal_ReturnType                 SymBlockEncryptOK;
 *                              uint8                          plainText[32] = {0xFF, ...};
 *                              uint8                          cipherText[32];
 *                              uint32                         plainTextLength = 32;
 *                              uint32                         cipherTextLength;
 *
 *                              SymBlockEncryptOK = Cal_SymBlockEncryptUpdate(configId, contextBuffer, &plainText, plainTextLength, &cipherText, cipherTextLength);
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              The parameter defines the configuration
 *                              There exists only a valid configuration for AES128, ECB mode without any padding.
 *                              The idenfier for the configuration is "RBA_BCL_AES128_V21", in all other cases are not valid.
 *
 * \param   Cal_SymBlockEncryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the required context variables for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to the key
 *
 * \param   const uint8*        plainTextPtr
 *                              Pointer to the plain text
 *
 * \param   const uint32        plainTextLength
 *                              Length of the plain text, given in bytes
 *
 * \param   const uint8*        cipherTextPtr
 *                              pointer to the storage for the cipher text
 *                              The user is responsible to provide enough stroarge for the result of the encryption
 *
 * \param   const uint32*       cipherTextLengthPtr
 *                              Length of the cipher text, given in bytes
 *
 * \return  Cal_ReturnType
 *                              Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymBlockEncryptUpdate(Cal_ConfigIdType cfgId, Cal_SymBlockEncryptCtxBufType contextBuffer,
                                    const uint8* plainTextPtr, uint32 plainTextLength, uint8* cipherTextPtr,
                                    uint32* cipherTextLengthPtr)
{
    Cal_ReturnType            returnType = CAL_E_NOT_OK;


    if ((contextBuffer != NULL_PTR) && (plainTextPtr != NULL_PTR) && (cipherTextPtr != NULL_PTR) && (cipherTextLengthPtr != NULL_PTR))
    {
        if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType) CPL_SYMBLOCK_CONFIGS))
            {
                
				returnType = Cpl_SymBlockEncryptUpdate((const void*)(&Cpl_SymBlock_2_rbaBCL[cfgId]), contextBuffer, plainTextPtr, 
                                                       plainTextLength, cipherTextPtr, cipherTextLengthPtr);
            }    
        }
    }
    return (returnType);
}

#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_SymBlockEncryptFinish
 *
 * \brief Ends the service of the decryption function
 *
 * Dependencies:
 * Cal_SymBlockEncryptStart or Cal_SymBlockEncryptUpdate has to be called before.
 * The parameters cfgId and contextBuffer from the Cal_SymBlockEncryptStart and as necessary the Cal_SymBlockEncryptUpdate
 * function has to be used in the Cal_SymBlockEncryptFinish functions.
 * The functions only sets the service  state from CAL_SERVICE_ACTIVE to CAL_SERVICE_IDLE.
 *
 * Resources:
 *
 * Example:                     Cal_ReturnType                 SymBlockEncryptOK;
 *
 *                              SymBlockEncryptOK = Cal_SymBlockEncryptFinish(RBA_BCL_AES128_V21, contextBuffer);
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              The parameter defines the configuration
 *                              There exists only a valid configuration for AES128, ECB mode without any padding.
 *                              The idenfier for the configuration is "RBA_BCL_AES128_V21", in all other cases are not valid.
 *
 * \param   Cal_SymBlockEncryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *
 * \return  Cal_ReturnType
 *                              Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymBlockEncryptFinish( Cal_ConfigIdType cfgId, Cal_SymBlockEncryptCtxBufType contextBuffer)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if (contextBuffer != NULL_PTR)
    {
        if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType) CPL_SYMBLOCK_CONFIGS))
            {
				returnType = Cpl_SymBlockEncryptFinish((const void*)(&Cpl_SymBlock_2_rbaBCL[cfgId]), contextBuffer);

                if(returnType == CAL_E_OK)
                {
                    contextBuffer[CAL_STATUS_POS] = (Cal_AlignType) CAL_SERVICE_IDLE;
                }
            }    
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"
/**
 ***********************************************************************************************************************
 * Cal_SymBlockDecryptStart
 *
 * \brief Initializes the context buffer of the symmetrical block cipher
 *
 * Restrictions:
 *
 * Dependencies:
 * Has to be called before Cal_SymBlockDecryptUpdate and/or CalSymBlockDecryptFinish
 *
 * Resources:
 *   -
 *
 * Example:                     Cal_SymBlockDecryptCtxBufType  contextBuffer;
 *                              Cal_ConfigIdType               cfgId = RBA_BCL_AES128_V21;
 *                              Cal_ReturnType                 SymBlockDecryptOK;
 *                              Cal_SymKeyType                 key;
 *
 *                              SymBlockDecrypt = Cal_SymBlockDecryptStart(cfgId, contextBuffer, &key);
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              The parameter defines the configuration
 *                              There exists only a valid configuration for AES128, ECB mode without any padding.
 *                              The idenfier for the configuration is "RBA_BCL_AES128_V21", in all other cases are not valid.
 *
 * \param   Cal_SymBlockEncryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to a struct with the components
 *                              uint32         length;
 *                              Cal_AlignType  data[CAL_SYM_KEY_MAX_SIZE];
 *                              data array is as great as the longest key for symmetric block ciphers
 *                              as the key length is given in bytes and stored in dwords, the declared data range is
 *                              CAL_SYM_KEY_MAX_SIZE
 *                              parameter length is the number of array elements, evaluated in the specific block cipher
 *                              For comparison with NIST standard test vectors you have to respect the byte ENDIANESS of your machine.
 *                              Example: NIST key is uint8 Nist_key[16]= {0x10, 0xa5, 0x88, 0x69, 0xd7, 0x4b, 0xe5, 0xa3, 0x74, 0xcf, 0x86, 0x7c, 0xfb, 0x47, 0x38, 0x59}
 *                              BIG ENDIAN byte order:       key.length = 16;
 *                                                           key.data[0] = 0x10a58869;
 *                                                           key.data[1] = 0xd74be5a3;
 *                                                           key.data[2] = 0x74cf867c;
 *                                                           key.data[3] = 0xfb473859;
 *                              LITTLE ENDIAN byte order:    key.length = 16;
 *                                                           key.data[0] = 0x6988a510;
 *                                                           key.data[1] = 0xa3e54bd7;
 *                                                           key.data[2] = 0x7c86cf74;
 *                                                           key.data[3] = 0x593847fb;
 **
 *
 * \return  Cal_ReturnType            Evaluates the workflow of the fuction call.
 *                                    CAL_E_NOT_OK: An error occurs
 *                                    CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymBlockDecryptStart(Cal_ConfigIdType cfgId, Cal_SymBlockDecryptCtxBufType contextBuffer,
                                        const Cal_SymKeyType* keyPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR))
    {
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_IDLE))
        {
            
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYMBLOCK_CONFIGS))
            {
				returnType = Cpl_SymBlockDecryptStart((const void*)(&Cpl_SymBlock_2_rbaBCL[cfgId]), contextBuffer, keyPtr);

                if(returnType == CAL_E_OK)
                {
                    contextBuffer[CAL_STATUS_POS] = ((Cal_AlignType)CAL_SERVICE_ACTIVE);
                }    
            }
        }
    }
    return (returnType);
}

#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_SymBlockDecryptUpdate
 *
 * \brief Decryption functions of symmetric block ciphers
 *
 * Dependencies:
 * Has to be called after Cal_SymBlockDecryptStart and could be called multiple times
 * The parameters cfgId and contextBuffer from the Cal_SymBlockDecryptStart function have to be used in the Cal_SymBlockDecryptUpdate function.
 *
 * Resources:
 *   -
  * Example:                    Cal_ReturnType                 SymBlockDecryptOK;
 *                              uint8                          cipherText[32] = {0xFF, ...};
 *                              uint8                          plainText[32];
 *                              uint32                         cipherTextLength = 32;
 *                              uint32                         plainTextLength;
 *
 *                              SymBlockDecryptOK = Cal_SymBlockDecryptUpdate(cfgId, contextBuffer, &cipherText, cipherTextLength, &plainText, &plainTextLength);
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              The parameter defines the configuration
 *                              There exists only a valid configuration for AES128, ECB mode without any padding.
 *
 * \param   Cal_SymBlockDecryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to the key
 *                              AES128: key is of 128 bit length given in 4 dwords
 *
 * \param   const uint8*        cipherTextPtr
 *                              Pointer to the cipher text
 *
 * \param   const uint32        cipherTextLength
*                               Length of the cipher text, given in bytes
 *                              For the configuration "Blkc_Aes128v21": The cipher text length has to be an integer multiple of 16 bytes
 *                              When this restriction is not hold, the encryption is not complete
 *
 * \param   const uint8*        plainTextPtr
 *                              pointer to the storage for the plain text
 *                              The user is responsible to provide enough stroarge for the result of the decryption
 *
 * \param   const uint32*       plainTextLengthPtr
 *                             Configuration "RBA_BCL_AES128_V21": The lengthis calculated during the decryption. It is given by the following equation:
 *                              *plainTextLengthPtr = cipherTextLength - (cipherTextLength % 16)
 * \return  Cal_ReturnType
 *                              Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymBlockDecryptUpdate(Cal_ConfigIdType cfgId, Cal_SymBlockDecryptCtxBufType contextBuffer,
                                    const uint8* cipherTextPtr, uint32 cipherTextLength, uint8* plainTextPtr,
                                    uint32* plainTextLengthPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if ((contextBuffer != NULL_PTR) && (cipherTextPtr != NULL_PTR) && (plainTextPtr != NULL_PTR) && (plainTextLengthPtr != NULL_PTR))
    {
        if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYMBLOCK_CONFIGS))
            {
				returnType = Cpl_SymBlockDecryptUpdate((const void*)( &Cpl_SymBlock_2_rbaBCL[cfgId]), contextBuffer, cipherTextPtr, cipherTextLength,
                                                       plainTextPtr, plainTextLengthPtr);
            }    
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_SymBlockDecryptFinish
 *
 * \brief Ends the service of the decryption function
 *
 * Dependencies:
 * Cal_SymBlockDecryptStart or Cal_SymBlockDecryptUpdate has to be called before.
 * The parameters cfgId and contextBuffer from the Cal_SymBlockDecryptStart and as necessary the Cal_SymBlockDecryptUpdate
 * function has to be used in the Cal_SymBlockDecryptFinish functions.
 * The functions only sets the service  state from CAL_SERVICE_ACTIVE to CAL_SERVICE_IDLE.
 *
 * Resources:
 *
 * Example:                     Cal_ReturnType                 SymBlockDecryptOK;
 *
 *                              SymBlockDecryptOK = Cal_SymBlockDecryptFinish(cfgId, contextBuffer);
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              The parameter defines the configuration
 *
 * \param   Cal_SymBlockDecryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *
 * \return  Cal_ReturnType
 *                              Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymBlockDecryptFinish(Cal_ConfigIdType cfgId, Cal_SymBlockDecryptCtxBufType contextBuffer)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if (contextBuffer != NULL_PTR)
    {
        if ( contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYMBLOCK_CONFIGS))
            {
				returnType = Cpl_SymBlockDecryptFinish((const void*)(&Cpl_SymBlock_2_rbaBCL[cfgId]), contextBuffer);

                if(returnType == CAL_E_OK)
                {
                    contextBuffer[CAL_STATUS_POS] = (Cal_AlignType) CAL_SERVICE_IDLE;
                }
            }    
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Alignment checks of update function are removed for SymBlock.
 *   It is not required anymore.
 * 
 * AR40.5.1.0; 0     15.09.2014 BRH4ABT
 *   Alignment-check is added. Pointer to plainText
 *   and to chipherText must point to address that
 *   is integer dividable by 4.
 * 
 * AR40.4.0.0; 1     11.12.2013 BRH4ABT
 *   CSCRM00482668: Review findings for CMAC
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.3.1.0; 1     04.10.2013 WWA2ABT
 *   corrections for comments, syntax and warnings
 * 
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
 * 
 * AR40.2.0.0; 2     13.06.2013 BRH4ABT
 *   Git BASD consulidation
 * 
 * AR40.2.0.0; 1     26.11.2012 SW84FE
 *   changes after review
 * 
 * AR40.2.0.0; 0     06.11.2012 SW84FE
 *   .
 * 
 * AR40.1.0.0; 0     18.06.2012 SW84FE
 *   Cryptographic abstraction library
 *   
 *   Cryptographic abstraction library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
