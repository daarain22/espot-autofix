/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Cal$
 * $Class_____:C$
 * $Name______:Cal_Sym$
 * $Variant___:AR40.4.0.0$
 * $Revision__:1$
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
 * Cal_SymEncryptStart
 *
 * \brief  Initialization of a symmetric cipher service for encryption
 *
 * Prepares the context and schedules the key and set the status to CAL_SERVICE_ACTIVE
 *
 * Restrictions:
 * The following actions ahve to be performed before calling the fuction Cal_SymEncryptStart by the user:
 * 1. Set the status to CAL_SERVICE ACTIVE, element 0 of the context buffer 
 * 2. Give the total length of the input data stream, element 1 of the context buffer 
 * 3. Give the pointer to the start of the input data stream, element 2 of the context buffer
 * 4. Define the InitVector 
 * 5. Define the the InitVectorLength (for ECB mode it is zero when no init vector is used, for CBC mode, it is the length of the random number)
 * 6. Initialize the key length
 * 7. Initialize the key data
 *
 * Dependencies:
 * Has to be called before Cal_SymEncryptUpdate and/or CalSymEncryptFinish
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *                              The function Cal_SymEncryptStart will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   Cal_SymEncryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to a struct with the components
 *                              uint32         length;
 *                              Cal_AlignType  data[CAL_SYM_KEY_MAX_SIZE];
 *                                data array is as great as the longest key for symmetric block ciphers
 *                                as the key length is given in bytes and stored in dwords, the declared data range is
 *                                CAL_SYM_KEY_MAX_SIZE
 *                                parameter length is the number of array elements, evaluated in the specific block cipher
 *                              If the provided key length does not comply with these requirements from the configuration,
 *                              The function Cal_SymEncryptStart will return the error value CAL_E_NOT_OK.
 *
 * \param   const uint8*        InitVectorPtr
 *
 * \param   uint32              InitVectorLength
 *
 * \return  Cal_ReturnType            Evaluates the workflow of the fuction call.
 *                                    CAL_E_NOT_OK: An error occurs
 *                                    CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymEncryptStart(Cal_ConfigIdType cfgId, Cal_SymEncryptCtxBufType contextBuffer,
                                        const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr,
                                        uint32 InitVectorLength)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR) && (InitVectorPtr != NULL_PTR))
    {
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_IDLE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYM_CONFIGS))
            {
				returnType = Cpl_SymEncryptStart((const void*)&Cpl_Sym_2_rbaBCL[cfgId], contextBuffer, keyPtr, InitVectorPtr, InitVectorLength);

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
 * Cal_SymEncryptUpdate
 *
 * \brief Encrypts a plain text into cipher text using an algorythm for symmetric cipher functionality
 *
 * Restrictions:
 * The function Cal_SymEncryptStart has to be called before the first time the function Cal_SymEncryptUpdate is called
 * Then the function Cal_SymEncryptUpdate could be called multiple times
 * The plainTextLength has to be an integer multiple of the blocklength, for the configuration
 * The cipherTextLength has to have at minimum the size of the plainTextLength to guarantee the correct encryption
 *
 * Dependencies:
 * Has to be called after Cal_SymEncryptStart and could be called multiple times
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *                              The function Cal_SymEncryptUpdate will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   Cal_SymEncryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation. 
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to the key
 *
 * \param   const uint8*        plainTextPtr
 *                              Pointer to the plain text
 *
 * \param   const uint32        plainTextLength
 *                              Length of the plain text, given in bytes
 *                              The plainTextLength has NOT to be an integer multiple of the blocklength, for the configuration
 *                              during update the remainder is hold and transported with the implementation specific  structure 
 *                              Cpl_SymBlockConfigType Cpl_SymBlock_2_rbaBCL[]; via pointer *cfgPtr
 *                              As a consequence the storage for the cipher text has to be bigger than the storage for the plain text
 *
 * \param   const uint8*        cipherTextPtr
 *                              pointer to the storage for the cipher text
 
 * \param   const uint32        cipherTextLength
 *                              Length of the cipher text, given in bytes
 *                              The function Cal_SymEncryptStart will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *                              The cipherTextLength variable is processed in the Cal_SymEncryptUpdate function, 
 *                              it will be set to the size of the cipherText elements, filled with the encrypted data.  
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
Cal_ReturnType Cal_SymEncryptUpdate(Cal_ConfigIdType cfgId, Cal_SymEncryptCtxBufType contextBuffer,
                                    const uint8* plainTextPtr, uint32 plainTextLength, uint8* cipherTextPtr,
                                    uint32* cipherTextLengthPtr)
{
    Cal_ReturnType            returnType = CAL_E_NOT_OK;
    

    if ((contextBuffer != NULL_PTR) && (plainTextPtr != NULL_PTR) && (cipherTextPtr != NULL_PTR) && (cipherTextLengthPtr != NULL_PTR))
    {
        /* Check if configuration is valid before call */
        if (cfgId < ((Cal_ConfigIdType)CPL_SYM_CONFIGS))
        {
            if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
            {
				returnType = Cpl_SymEncryptUpdate((const void*) &Cpl_Sym_2_rbaBCL[cfgId], contextBuffer, plainTextPtr, plainTextLength,
                                                  cipherTextPtr, cipherTextLengthPtr);
            }
        }    
    }
    return (returnType);
}

#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_SymEncryptFinish
 *
 * \brief Ends the service of the symmetric encryption function
 *
 * Restrictions:
 * Cal_SymEncryptFinish expects a remainding rest for encryption, smaller as the block length
 * cipherTextLenght has to have as minimum the size of the block length
 
 * Dependencies:
 * Cal_SymEncryptStart or Cal_SymEncryptUpdate has to be called before.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *                              The function Cal_SymEncryptFinish will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   Cal_SymEncryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              context[0] holding the status is set to CAL_SERVICE_IDLE with the Cal_SYmEncryptFinish function
 *
 * \param   const uint8*        cipherTextPtr
 *                              cipherTextLength ahs to ahve at minimum one block size
 *                              The function Cal_SymEncryptFinish will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   const uint32*       cipherTextLength
 *                              Length of the cipher text, given in bytes
 *                              The function Cal_SymEncryptFinish will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 * \return  Cal_ReturnType
 *                              Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymEncryptFinish( Cal_ConfigIdType cfgId, Cal_SymEncryptCtxBufType contextBuffer,
                                     uint8* cipherTextPtr, uint32* cipherTextLengthPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if ((contextBuffer != NULL_PTR) && (cipherTextPtr != NULL_PTR) && (cipherTextLengthPtr != NULL_PTR))
    {
        if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYM_CONFIGS))
            {
				returnType = Cpl_SymEncryptFinish((const void*) &Cpl_Sym_2_rbaBCL[cfgId], 
                                                   contextBuffer, cipherTextPtr, cipherTextLengthPtr);
            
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
 * Cal_SymDecryptStart
 *
 * \brief  Initialization of a symmetric plain service for decryption , 
 *         Prepares the context and schedules the key and set the status to CAL_SERVICE_ACTIVE
 *
 *
 * Restrictions:
 * The following actions ahve to be performed before calling the fuction Cal_SymDecryptStart by the user:
 * 1. Set the status to CAL_SERVICE ACTIVE, element 0 of the context buffer 
 * 2. Give the total length of the input data stream, element 1 of the context buffer 
 * 3. Give the pointer to the start of the input data stream, element 2 of the context buffer
 * 4. Define the InitVector 
 * 5. Define the the InitVectorLength (for ECB mode it is zero when no init vector is used, for CBC mode, it is the length of the random number)
 * 6. Initialize the key length
 * 7. Initialize the key data
 *
 * Dependencies:
 * Has to be called before Cal_SymDecryptUpdate and/or CalSymDecryptFinish
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *                              The function Cal_SymDecryptStart will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   Cal_SymDecryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to a struct with the components
 *                              uint32         length;
 *                              Cal_AlignType  data[CAL_SYM_KEY_MAX_SIZE];
 *                                data array is as great as the longest key for symmetric block plains
 *                                as the key length is given in bytes and stored in dwords, the declared data range is
 *                                CAL_SYM_KEY_MAX_SIZE
 *                                parameter length is the number of array elements, evaluated in the specific block plain
 *                              If the provided key length does not comply with these requirements from the configuration,
 *                              The function Cal_SymDecryptStart will return the error value CAL_E_NOT_OK.
 *
 * \param   const uint8*        InitVectorPtr
 *
 * \param   uint32              InitVectorLength
 *
 * \return  Cal_ReturnType            Evaluates the workflow of the fuction call.
 *                                    CAL_E_NOT_OK: An error occurs
 *                                    CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_SymDecryptStart(Cal_ConfigIdType cfgId, Cal_SymDecryptCtxBufType contextBuffer,
                                        const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr,
                                        uint32 InitVectorLength)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR) && (InitVectorPtr != NULL_PTR))
    {
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_IDLE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYM_CONFIGS))
            {
				returnType = Cpl_SymDecryptStart(((const void*) &Cpl_Sym_2_rbaBCL[cfgId]), contextBuffer, keyPtr, InitVectorPtr, InitVectorLength);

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
 * Cal_SymDecryptUpdate
 *
 * \brief Decrypts a cipher text into plain text using an algorythm for symmetric plain functionality
 *
 *
 * Restrictions:
 * The function Cal_SymDecryptStart has to be called before the first time the function Cal_SymDecryptUpdate is called
 * Then the function Cal_SymDecryptUpdate could be called multiple times
 * The cipherTextLength has to be an integer multiple of the blocklength, for the configuration
 * The plainTextLength has to have at minimum the size of the cipherTextLength to guarantee the correct decryption
 *
 * Dependencies:
 * Has to be called after Cal_SymDecryptStart and could be called multiple times
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *                              The function Cal_SymDecryptUpdate will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   Cal_SymDecryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation. 
 *
 * \param   const Cal_SymKeyType*     keyPtr
 *                              holds the pointer to the key
 *
 * \param   const uint8*        cipherTextPtr
 *                              Pointer to the cipher text
 *
 * \param   const uint32        cipherTextLength
 *                              Length of the cipher text, given in bytes
 *                              The cipherTextLength has to be an integer multiple of the blocklength, for the configuration
 *                              The function Cal_SymDecryptUpdate will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   const uint8*        plainTextPtr
 *                              pointer to the storage for thhe plain text
 
 * \param   const uint32        plainTextLength
 *                              Length of the plain text, given in bytes
 *                              The function Cal_SymDecryptStart will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *                              The plainTextLength variable is processed in the Cal_SymDecryptUpdate function, 
 *                              it will be set to the size of the plainText elements, filled with the decrypted data.  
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
Cal_ReturnType Cal_SymDecryptUpdate(Cal_ConfigIdType cfgId, Cal_SymDecryptCtxBufType contextBuffer,
                                    const uint8* cipherTextPtr, uint32 cipherTextLength, uint8* plainTextPtr,
                                    uint32* plainTextLengthPtr)
{
    Cal_ReturnType            returnType = CAL_E_NOT_OK;
   

    if ((contextBuffer != NULL_PTR) && (cipherTextPtr != NULL_PTR) && (plainTextPtr != NULL_PTR) && (plainTextLengthPtr != NULL_PTR))
    {
        if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYM_CONFIGS))
            {
				returnType = Cpl_SymDecryptUpdate(((const void*) &Cpl_Sym_2_rbaBCL[cfgId]), contextBuffer, cipherTextPtr, cipherTextLength,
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
 * Cal_SymDecryptFinish
 *
 * \brief Ends the service of the symmetric decryption function
 *
 * Restrictions:
 * Cal_SymDecryptFinish expects a remainding rest for decryption, smaller as the block length
 * plainTextLenght has to have as minimum the size of the block length
 
 * Dependencies:
 * Cal_SymDecryptStart or Cal_SymDecryptUpdate has to be called before.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *                              The function Cal_SymDecryptFinish will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   Cal_SymDecryptCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              context[0] holding the status is set to CAL_SERVICE_IDLE with the Cal_SYmDecryptFinish function
 *
 * \param   const uint8*        plainTextPtr
 *                              plainTextLength ahs to ahve at minimum one block size
 *                              The function Cal_SymDecryptFinish will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *
 * \param   const uint32*       plainTextLength
 *                              Length of the plain text, given in bytes
 *                              The function Cal_SymDecryptFinish will return the error value CAL_E_NOT_OK, when this requirement does not hold.
 *             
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
Cal_ReturnType Cal_SymDecryptFinish( Cal_ConfigIdType cfgId, Cal_SymDecryptCtxBufType contextBuffer,
                                     uint8* plainTextPtr, uint32* plainTextLengthPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if ((contextBuffer != NULL_PTR) && (plainTextPtr != NULL_PTR) && (plainTextLengthPtr != NULL_PTR))
    {
        if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
                    /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_SYM_CONFIGS))
            {
				returnType = Cpl_SymDecryptFinish(((const void*) &Cpl_Sym_2_rbaBCL[cfgId]), 
                                                   contextBuffer, plainTextPtr, plainTextLengthPtr);
        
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
 * AR40.4.0.0; 1     11.12.2013 BRH4ABT
 *   CSCRM00482668: Review findings for CMAC
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.3.1.0; 2     04.10.2013 WWA2ABT
 *   corrections for comments, syntax and warnings
 * 
 * AR40.3.1.0; 1     23.09.2013 WWA2ABT
 *   compiler warning for const cast removed
 * 
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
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

