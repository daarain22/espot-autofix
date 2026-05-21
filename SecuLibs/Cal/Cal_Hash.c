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
 * $Name______:Cal_Hash$
 * $Variant___:AR40.4.0.0$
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
 * Cal_HashStart
 *
 * \brief Initializes the context Buffer "contextBuffer" of type Cal_HashCtxBufType
 *
 * Restrictions:
 *
 * Dependencies:                As this function initializes the context of the hash calculation, it has to be called first.
 *                              After the call of the function, the funtions Cal_HashUpdate and/or Cal_HashFinish
 *                              could be called.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *                              In the current version the valid cfgId is "RBA_BCL_SHA1_160_V21" for a SHA1 implemention
 *
 * \param   Cal_HashCtxBufType  contextBuffer
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              Length parameters:  already processed bytes
 *                              calculation values: for the Hash algorithm
 *                              message buffer: for the hash algorithm
 *                              Initialisation of status parameter is required by the user:
 *                              contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_IDLE
 *                              This could be omitted when the context buffer is recycled from a correct Cal_HashFinish function.
 *
 * \return  Cal_ReturnType      Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_HashStart(Cal_ConfigIdType cfgId, Cal_HashCtxBufType contextBuffer)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    if (contextBuffer != NULL_PTR)
    {
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_IDLE))
        {
            
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_HASH_CONFIGS))
            {
				returnType = Cpl_HashStart((const void*)(&Cpl_Hash_2_rbaBCL[cfgId]), contextBuffer);

                if(returnType == CAL_E_OK)
                {
                    contextBuffer[CAL_STATUS_POS] = 
                    ((Cal_AlignType)CAL_SERVICE_ACTIVE);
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
 * Cal_HashUpdate
 *
 * \brief After initialization of the context of the hash calcualtion this fuction calcualtes the hash value.
 *
 * Restrictions:
 *
 * Dependencies:                This function is the main calculation function.
 *                              Before calling this function the first time, the function Cal_HashStart has to be called
 *                              to initialize the context of the calculation.
 *                              The call of this function could be repeated or the funtion Cal_HashFinish
 *                              could be called to finish the calcualtion of the hash value.
 *                              The parameters cfgId and contextBuffer from the Cal_HashStart function
 *                              have to be used in the Cal_HashUpdate function.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *                              In the current version the valid cfgId is "RBA_BCL_SHA1_160_V21" for a SHA1 implementation
 *
 * \param   Cal_HashCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calcualtion.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                                 lenght parameters:  already processed bytes
 *                              calculation values for the SHA1 algorithm
 *
 * \param   const uint8*       dataPtr
 *                             holds the pointer to the input data for the hash value
 *
 * \param   uint32             dataLength
 *                             holds the number of bytes to be hashed
 *
 * \return  Cal_ReturnType      Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_HashUpdate(Cal_ConfigIdType cfgId, Cal_HashCtxBufType contextBuffer, const uint8 * const dataPtr,
                              uint32 dataLength)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if ((contextBuffer != NULL_PTR) && (dataPtr != NULL_PTR))
    {
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_HASH_CONFIGS))
            {
                /* Cpl_HashUpdate updates the result with respect to the given dataLength */
                returnType = Cpl_HashUpdate((const void*)(&Cpl_Hash_2_rbaBCL[cfgId]), contextBuffer, dataPtr, dataLength);
            }    
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_HashFinish
 *
 * \brief Finshes the hash calculation of the result and stores the result
 *
 * Restrictions:
 *
 * Dependencies:                Either the functions Cal_HashStart or Cal_HashUpdate has to be called before
 *
 * Resources:
 *
 * Example:                     uint32                   resultLength = 20;
 *                              uint8                    result[20];
 *                              Cal_ReturnType           HashOK;
 *
 *                              HashOK = Cal_HashFinish(cfgId, contextBuffer, &result[0], &resultLength, FALSE);
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_HashCtxBufType  contextBuffer
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              lenght parameters:  already processed bytes
 *                              calculation values for the hash algorithm
 *
 * \param   uint8*              resultPtr
 *                              holds a pointer to the memory for storing the hash result
 *
 * \param   uint32*             resultLengthPtr
 *                              gives the number of bytes which are reserved for storing the hash result:
 *                                  if the number of bytes is bigger than required for the hash result,
 *                                  the result is stored, starting at the given address
 *                                  additionally the function Cal_Hash_Finish corrects the
 *                                  length value at the address of resultLengthPtr
 *                                if the number of bytes is to small to store the result and the parameter
 *                                  TruncationIsAllowed is set to TRUE,  and the the function returns CAL_E_NOT_OK
 *                                  to signal a non-valid result.
 *                                if the number of bytes is to small to store the result and the parameter
 *                                  TruncationIsAllowed is set to TRUE, and the number of bytes is smaller than the
 *                                   minimum of allowed result length, the function returns CAL_E_SMALL_BUFFER
 *                                   to indicate the the result will be non-functional.
 *                                if the number of bytes is to small to store the result and the parameter
 *                                  TruncationIsAllowed is set to TRUE, and the resultlength is bigger or eval as
 *                                  the minimum allowed length, the first resultLengthPtr bytes of
 *                                  the result are stored and the rest of the result is discharded
 *
 * \param   boolean             TruncationIsAllowed
 *                              defines if the result of the hash computation could be truncated to
 *                              If TruncationIsAllowed is TRUE, the minimum length given by the value of the resultLengthPtr
 *
 * \return  Cal_ReturnType      Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurs
 *                              CAL_E_OK    : o.k.
 *                              CAL_E_SMALL_BUFFER: result buffer is to small to get a hash reasonable value when
 *                                                  truncation of the hash value is allowed
 *
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_HashFinish(Cal_ConfigIdType cfgId, Cal_HashCtxBufType contextBuffer, uint8 * const resultPtr,
                              uint32 * const resultLengthPtr, boolean TruncationIsAllowed)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    if ((contextBuffer != NULL_PTR) && (resultPtr != NULL_PTR) && (resultLengthPtr != NULL_PTR))
    {
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            /* Check if configuration is valid before call */
            if (cfgId < ((Cal_ConfigIdType)CPL_HASH_CONFIGS))
            {
                /* Cpl_HashFinish checks the length of the resultPtr and returns the result */
                returnType = Cpl_HashFinish((const void*)(&Cpl_Hash_2_rbaBCL[cfgId]), contextBuffer, resultPtr, resultLengthPtr, TruncationIsAllowed);

                if(returnType == CAL_E_OK)
                {
                    contextBuffer[CAL_STATUS_POS] = ((Cal_AlignType)CAL_SERVICE_IDLE);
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
 * AR40.4.0.0; 0     11.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.3.1.0; 1     04.10.2013 WWA2ABT
 *   corrections for comments, syntax and warnings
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
