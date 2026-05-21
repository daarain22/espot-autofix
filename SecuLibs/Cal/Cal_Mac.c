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
 * $Name______:Cal_Mac$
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

#include "Cal_Mac.h"

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/**
 ***********************************************************************************************************************
 * Cal_MacGenerateStart
 *
 * \brief Initializes the context buffer "contextBuffer" of type Cal_MacCtxBufType
 *
 * Restrictions:
 *
 * Dependencies:                As this function initialises the context of the MAC generation, it has to be called first.
 *                              After the call of the function, the functions Cal_MacGenerateUpdate and/or Cal_MacGenerateFinish
 *                              could be called.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType  contextBuffer
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              Initialisation of status parameter is required by the user:
 *                              contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_IDLE
 *                              This could be omitted when the context buffer is recycled from a correct Cal_MacGenerateFinish function.
 *
 * \param   Cal_SymKeyType*     keyPtr
 *                              holds a pointer to the key necessary for the MAC generation
 *
 * \return  Cal_ReturnType      Evaluates the work-flow of the function call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_MacGenerateStart(Cal_ConfigIdType cfgId, Cal_MacGenerateCtxBufType contextBuffer, const Cal_SymKeyType* keyPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_IDLE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_MAC_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_MacGenerateStart ((const void*) &Cpl_Mac_2_rbaBCL[cfgId], contextBuffer, keyPtr);
            }

            /* check returnType */
            if(returnType == CAL_E_OK)
            {
                contextBuffer[CAL_STATUS_POS] = ((Cal_AlignType)CAL_SERVICE_ACTIVE);
            }
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"


/**
 ***********************************************************************************************************************
 * Cal_MacGenerateUpdate
 *
 * \brief  After initialisation of the context buffer this function feed the MAC generation with the input data.
 *
 * Restrictions:
 *
 * Dependencies:                This function is the main calculation function.
 *                              Before calling this function the first time, the function Cal_MacGenerateStart has to be called
 *                              to initialise the context buffer of the mac generation.
 *                              The call of this function could be repeated or the function Cal_MacGenerateFinish
 *                              could be called to finish the mac generation.
 *                              The parameters cfgId and contextBuffer from the Cal_MacGenerateStart function
 *                              have to be used in the Cal_MacGenerateUpdate function.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              calculation values for the mac generation
 *
 * \param   const uint8*       dataPtr
 *                             holds the pointer to the input data for the mac generation
 *
 * \param   uint32             dataLength
 *                             holds the length of the data in bytes
 *
 * \return  Cal_ReturnType      Evaluates the work-flow of the function call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_MacGenerateUpdate(Cal_ConfigIdType cfgId, Cal_MacGenerateCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (dataPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_MAC_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_MacGenerateUpdate ((const void*) &Cpl_Mac_2_rbaBCL[cfgId], contextBuffer, dataPtr, dataLength);
            }
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_MacGenerateFinish
 *
 * \brief Finishes the mac generation and stores the result
 *
 * Restrictions:
 *
 * Dependencies:                Either the functions Cal_MacGenerateStart or Cal_MacGenerateUpdate has to be called before
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType  contextBuffer
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              calculation values for the Mac generation
 *
 * \param   uint8*              resultPtr
 *                              holds a pointer to the memory location which will hold the result of the signature verification.
 *
 * \param   uint32*             resultLengthPtr
 *                              holds a pointer to the memory location in which the length information is stored
 *                              On calling this function this parameter shall contain the size of the buffer provided by resultPtr.
 *                              On returning from this function the actual length of the computed Mac shall be stored.
 *
 * \param   boolean             TruncationIsAllowed
 *                              This parameter states whether a truncation of the result is allowed or not.
 *                              TRUE: Truncation is allowed. FALSE: Truncation is not allowed
 *
 * \return  Cal_ReturnType      Evaluates the work-flow of the function call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *                              CAL_E_SMALL_BUFFER: result buffer is to small to generate Mac
 *
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_MacGenerateFinish(Cal_ConfigIdType cfgId, Cal_MacGenerateCtxBufType contextBuffer, uint8* resultPtr, uint32* resultLengthPtr,
                      boolean TruncationIsAllowed)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (resultPtr != NULL_PTR) && (resultLengthPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_MAC_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_MacGenerateFinish ((const void*) &Cpl_Mac_2_rbaBCL[cfgId], contextBuffer,
                                                       resultPtr, resultLengthPtr, TruncationIsAllowed);
            }

            /* check returnType */
            if(returnType == CAL_E_OK)
            {
                contextBuffer[CAL_STATUS_POS] = ((Cal_AlignType)CAL_SERVICE_IDLE);
            }
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"


/**
 ***********************************************************************************************************************
 * Cal_MacVerifyStart
 *
 * \brief Initialises the context buffer "contextBuffer" of type Cal_MacCtxBufType
 *
 * Restrictions:
 *
 * Dependencies:                As this function initialises the context of the MAC verification, it has to be called first.
 *                              After the call of the function, the functions Cal_MacVerifyUpdate and/or Cal_MacVerifyFinish
 *                              could be called.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType  contextBuffer
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              Initialisation of status parameter is required by the user:
 *                              contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_IDLE
 *                              This could be omitted when the context buffer is recycled from a correct Cal_MacVerifyFinish function.
 *
 * \param   Cal_SymKeyType*     keyPtr
 *                              holds a pointer to the key necessary for the Mac verification
 *
 * \return  Cal_ReturnType      Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_MacVerifyStart(Cal_ConfigIdType cfgId, Cal_MacVerifyCtxBufType contextBuffer, const Cal_SymKeyType* keyPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_IDLE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_MAC_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_MacVerifyStart ((const void*) &Cpl_Mac_2_rbaBCL[cfgId], contextBuffer, keyPtr);
            }

            /* check returnType */
            if(returnType == CAL_E_OK)
            {
                contextBuffer[CAL_STATUS_POS] = ((Cal_AlignType)CAL_SERVICE_ACTIVE);
            }
        }
    }
    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"


/**
 ***********************************************************************************************************************
 * Cal_MacVerifyUpdate
 *
 * \brief  After initialization of the context buffer this function feed the Mac verification with the input data.
 *
 * Restrictions:
 *
 * Dependencies:                This function is the main calculation function.
 *                              Before calling this function the first time, the function Cal_MacVerifyStart has to be called
 *                              to initialize the context buffer of the mac verification.
 *                              The call of this function could be repeated or the funtion Cal_MacVerifyFinish
 *                              could be called to finish the mac verification.
 *                              The parameters cfgId and contextBuffer from the Cal_MacVerifyStart function
 *                              have to be used in the Cal_MacVerifyUpdate function.
 *
 * Resources:
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType  context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calcualtion.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              calculation values for the mac verification
 *
 * \param   const uint8*       dataPtr
 *                             holds the pointer to the input data for the mac verification
 *
 * \param   uint32             dataLength
 *                             holds the length of the data in bytes
 *
 * \return  Cal_ReturnType      Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_MacVerifyUpdate( Cal_ConfigIdType cfgId, Cal_MacVerifyCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (dataPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_MAC_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_MacVerifyUpdate ((const void*) &Cpl_Mac_2_rbaBCL[cfgId], contextBuffer, dataPtr, dataLength);
            }
        }
    }

    return (returnType);
}
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cal_MacVerifyFinish
 *
 * \brief Finshes the mac verification and stores the result
 *
 * Restrictions:
 *
 * Dependencies:                
 * Either the functions Cal_MacVerifyStart or Cal_MacVerifyUpdate has to be called before
 *
 * Resources:
 *
 *
 * \param   Cal_ConfigIdType    cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType  contextBuffer
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              calculation values for the Mac verification
 *
 * \param   uint8*              MacPtr
 *                              holds a pointer to the memory location which will hold the Mac to verify
 *
 * \param   uint32              MacLength
 *                              holds the length of the Mac to be verified.
 *
 * \param   Cal_VerifyResultType*    resultPtr
 *                              holds a pointer to the memory location which will hold the result of the Mac verification. 
 *                              CAL_E_VER_OK    : the supplied MAC matches that calculated by the BCL
 *                              CAL_E_VER_NOT_OK: the supplied MAC does not match that calculated by the BCL
 *
 * \return  Cal_ReturnType      Evaluates the workflow of the fuction call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : The BCL call was successful (Cal_VerifyResultType contains the result)
 *                              CAL_E_SMALL_BUFFER: result buffer is to small to generate Mac
 *
 *
 ***********************************************************************************************************************
*/
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
Cal_ReturnType Cal_MacVerifyFinish(Cal_ConfigIdType cfgId, Cal_MacVerifyCtxBufType contextBuffer, const uint8* MacPtr, uint32 MacLength,
                      Cal_VerifyResultType* resultPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (MacPtr != NULL_PTR) && (resultPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_MAC_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_MacVerifyFinish ((const void*) &Cpl_Mac_2_rbaBCL[cfgId], contextBuffer, MacPtr, MacLength, resultPtr);
            }

            /* check returnType */
            if(returnType == CAL_E_OK)
            {
                contextBuffer[CAL_STATUS_POS] = ((Cal_AlignType)CAL_SERVICE_IDLE);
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
 * $
 **********************************************************************************************************************
</BASDKey>
*/
