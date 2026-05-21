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
 * $Name______:Cal_Signature$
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

#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
/**
 ***********************************************************************************************************************
 * \brief Initializes the context buffer \a contextBuffer" of type Cal_SignatureVerifyCtxBufType
 *        The service state is set to CAL_SERVICE_ACTIVE if the initialization succeeds.
 *
 * The state of the service (i.e. the first byte of the context buffer) needs to be
 * CAL_SERVICE_IDLE. Otherwise the function will return with CAL_E_NOT_OK.
 * The digest and the digest length in the context buffer must be set before this function can be called.
 * The function Cal_InitContext can be used to set the state of the service and to initialize the digest.
 *
 * As this function initializes the context of the signature verify service, it has to be called first.
 * Afterwards the functions Cal_SignatureVerifyUpdate and/or Cal_SignatureVerifyFinish
 * could be called.
 *
 * \param   cfgId      defines the crypto primitive which is to be used for the signature verification
 *
 * \param   contextBuffer   holds the pointer to the buffer in which the context of this service
 *                          is stored. The first byte holds the current state of the service which can be
 *                          ACTIVE or IDLE.
 *
 * \param   keyPtr          holds a pointer to the public key necessary for the signature verification.
 *
 * \return  Cal_ReturnType
 *                         - CAL_E_NOT_OK: an error occurred, request failed
 *                         - CAL_E_OK: request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cal_SignatureVerifyStart(Cal_ConfigIdType cfgId, Cal_SignatureVerifyCtxBufType contextBuffer, const Cal_AsymPublicKeyType* keyPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if (contextBuffer[CAL_STATUS_POS] == (Cal_AlignType)CAL_SERVICE_IDLE)
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_SIGNATURE_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_SignatureVerifyStart((const void*) &Cpl_Sig_2_rbaBCL[cfgId], contextBuffer, keyPtr);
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


/**
 ***********************************************************************************************************************
 * \brief  Feeds the signature verification service with the input data.
 *
 * The service state given by the context buffer needs to be ALIVE; i.e.
 * Cal_SignatureVerifyStart has to be called to initialize the context buffer of the service.
 * This function may be called repeatedly. The service is terminated by calling
 * Cal_SignatureVerifyFinish.
 * The parameters cfgId and contextBuffer from the Cal_SignatureVerifyStart function
 * have to be used in this function.
 *
 * \param   cfgId            defines the crypto primitive which is to be used for the signature verification
 *
 * \param   contextBuffer    holds the pointer to the buffer in which the context of this service is stored
 *
 * \param   dataPtr          holds the pointer to the input data for the signature verification
 *
 * \param   dataLength       holds the length of the data in bytes
 *
 * \return  Cal_ReturnType
 *                         - CAL_E_NOT_OK: an error occurred, request failed
 *                         - CAL_E_OK: request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cal_SignatureVerifyUpdate( Cal_ConfigIdType cfgId, Cal_SignatureVerifyCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;
    uint32_least i;
    uint8 cplState = rba_BCL_SIG_PKCS1_CPL_AGAIN;


    /* return no error if no data is given, but do not call the cpl function */
    if ((dataPtr == NULL_PTR) && (dataLength == 0) && (contextBuffer != NULL_PTR))
    {
        returnType = CAL_E_OK;
    }
    else
    {
        /* NULL_PTR check is performed here */
        if ((contextBuffer != NULL_PTR) && (dataPtr != NULL_PTR))
        {
            /* No configuration check required as check is automatically done with typdef enum */
            /* Service status check is performed here */
            if ( (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
               ||(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_AGAIN)) )
            {
                if (cfgId < ((Cal_ConfigIdType) CPL_SIGNATURE_CONFIGS))
                {
                    /* call Cpl function */
                    for (i = 0; (i < CAL_SIGNATURE_INTLOOPCNT) && (rba_BCL_SIG_PKCS1_CPL_AGAIN == cplState); i++)
                    {
                        returnType = Cpl_SignatureVerifyUpdate ((const void*) &Cpl_Sig_2_rbaBCL[cfgId], contextBuffer, dataPtr, dataLength, &cplState);
                        if (CAL_E_OK != returnType)
                        {
                            /* terminate loop in case of error */
                            break;
                        }
                    }
                    if (returnType == CAL_E_OK)
                    {
                        /* check if update function must be called again and set the service status accordingly */
                        if (rba_BCL_SIG_PKCS1_CPL_AGAIN == cplState)
                        {
                            contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_AGAIN;
                        }
                        else
                        {
                            contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_ACTIVE;
                        }
                    }
                    else
                    {
                        /* reset service state */
                        contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_ACTIVE;
                    }
                }
            }
        }
    }
    return (returnType);
}


/**
 ***********************************************************************************************************************
 * \brief Finishes the signature verification and stores the result
 *        The service state is set to CAL_SERVICE_IDLE if the function returns successfully.
 *
 * The functions Cal_SignatureVerifyStart and Cal_SignatureVerifyUpdate have to be called before.
 *
 * \param   cfgId       defines the crypto primitive which is to be used for the signature verification
 *
 * \param   contextBuffer    holds the pointer to the buffer in which the context of this service is stored
 *
 * \param   signaturePtr     holds a pointer to the memory location which holds the signature to be verified.
 *
 * \param   signatureLength  holds the length of the signature to be verified.
 *
 * \param[out]  resultPtr    holds a pointer to the memory location which will hold the result of the signature verification.
 *
 * \return  Cal_ReturnType
 *                         - CAL_E_NOT_OK: an error occurred, request failed
 *                         - CAL_E_OK: request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cal_SignatureVerifyFinish(Cal_ConfigIdType cfgId, Cal_SignatureVerifyCtxBufType contextBuffer, const uint8* signaturePtr,
                      uint32 signatureLength, Cal_VerifyResultType* resultPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (resultPtr != NULL_PTR) && (signaturePtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if (contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_SIGNATURE_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_SignatureVerifyFinish ((const void*) &Cpl_Sig_2_rbaBCL[cfgId], contextBuffer,
                                                        signaturePtr, signatureLength, resultPtr);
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


/**
 ***********************************************************************************************************************
 * \brief Initializes the context buffer \a contextBuffer of type Cal_SignatureGenerateCtxBufType.
 *        The service state is set to CAL_SERVICE_ACTIVE if the initialization succeeds.
 *
 * The state of the service (i.e. the first byte of the context buffer) needs to be
 * CAL_SERVICE_IDLE. Otherwise the function will return with CAL_E_NOT_OK.
 *
 * As this function initializes the context of the signature service, it has to be called first.
 * Afterwards the functions Cal_SignatureGenerateUpdate and/or Cal_SignatureGenerateFinish
 * could be called.
 *
 * \param   cfgId     defines the cryptographic method which is to be used for the signature generation
 *
 * \param   contextBuffer   holds the pointer to the buffer in which the context of this service
 *                          is stored. The first byte holds the current state of the service which can be
 *                          ACTIVE or IDLE.
 *
 * \param   keyPtr          holds a pointer to the private key necessary for the signature generation
 *
 * \return  Cal_ReturnType
 *                         - CAL_E_NOT_OK: an error occurred, request failed
 *                         - CAL_E_OK: request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cal_SignatureGenerateStart(
        Cal_ConfigIdType cfgId,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        const Cal_AsymPrivateKeyType* keyPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    /* NULL_PTR check is performed here */
    if ((contextBuffer != NULL_PTR) && (keyPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == (Cal_AlignType)CAL_SERVICE_IDLE)
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_SIGNATURE_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_SignatureGenerateStart((const void*) &Cpl_Sig_2_rbaBCL[cfgId], contextBuffer, keyPtr);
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


/**
 ***********************************************************************************************************************
 * \brief  Feeds the signature generation service with the input data.
 *
 * The service state given by the context buffer needs to be ALIVE; i.e.
 * \a Cal_SignatureGenerateStart has to be called to initialize the context buffer of the service.
 * This function has to be be called repeatedly. The service is terminated by calling
 * \a Cal_SignatureGenerateFinish.
 *
 * The parameters \a cfgId and \a contextBuffer from the Cal_SignatureGenerateStart function
 * have to be used in this function.
 *
 * \note The data provided to this function is supposed to be a hash of the message to be signed!
 *
 * \note Signature generation takes some time! The function has to be called repeatedly until the
 *       state given by the context buffer equals \a CAL_SERVICE_ACTIVE.
 *
 * \param   cfgId     defines the cryptographic method which is to be used for the signature generation
 *
 * \param[in, out] contextBuffer  holds the pointer to the buffer in which the context of this service is stored.
 *
 * \param          dataPtr        holds a pointer to the data (i.e. the hash of the data) that shall be signed.
 *
 * \param          dataLength     contains the length of the data to be signed in bytes
 *
 * \return  Cal_ReturnType
 *                         - CAL_E_NOT_OK: an error occurred, request failed
 *                         - CAL_E_OK: request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cal_SignatureGenerateUpdate(
        Cal_ConfigIdType cfgId,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        const uint8* dataPtr,
        uint32 dataLength)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;
    uint32_least i;
    uint8 cpl_state = rba_BCL_SIG_PKCS1_CPL_AGAIN;

	
    /* NULL_PTR check is performed here */
    if (contextBuffer != NULL_PTR)
    {
        if ((dataPtr != NULL_PTR) && (dataLength > 0))
        {
            /* No configuration check required as check is automatically done with typdef enum */
            /* Service status check is performed here */
            if((contextBuffer[CAL_STATUS_POS] == (Cal_AlignType)CAL_SERVICE_ACTIVE) ||
               (contextBuffer[CAL_STATUS_POS] == (Cal_AlignType)CAL_SERVICE_AGAIN))
            {
                if (cfgId < ((Cal_ConfigIdType) CPL_SIGNATURE_CONFIGS))
                {
                    /* call Cpl function */
                    for (i = 0; (i < CAL_SIGNATURE_INTLOOPCNT) && (rba_BCL_SIG_PKCS1_CPL_AGAIN == cpl_state); i++)
                    {
                        returnType = Cpl_SignatureGenerateUpdate(
                                (const void*) &Cpl_Sig_2_rbaBCL[cfgId],
                                contextBuffer,
                                dataPtr,
                                dataLength,
                                &cpl_state);
                                
                        if (CAL_E_OK != returnType)
                        {
                            /* terminate loop in case of error */
                            break;
                        }
                    }
                    if ((rba_BCL_SIG_PKCS1_CPL_AGAIN == cpl_state) && (CAL_E_OK == returnType))
                    {
                        contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_AGAIN;
                    }
                    else
                    {
                        contextBuffer[CAL_STATUS_POS] = CAL_SERVICE_ACTIVE;
                    }
                }
            }
        }
        else
        {
            if (0 == dataLength)
            {
                returnType = CAL_E_OK;   /* return OK if no data is given */
            }
        }
    }
    return (returnType);
}


/**
 ***********************************************************************************************************************
 * \brief Finishes the signature generation and returns the result.
 *        The service state is set to CAL_SERVICE_IDLE if the function returns successfully.
 *
 * The functions Cal_SignatureGenerateStart and Cal_SignatureGenerateUpdate have to be called beforehand.
 *
 * \param   cfgId     defines the cryptographic method which is to be used for the signature generation
 *
 * \param[in,out] contextBuffer  holds the pointer to the buffer in which the context of this service is stored
 *
 * \param         resultPtr      pointer to the memory location which holds the result of the signature generation
 *
 * \param[in,out] resultLengthPtr  in: size of the buffer provided by \a resultPtr,
 *                                 out: actual length of the computed signature
 *
 * \return  Cal_ReturnType
 *                         - CAL_E_NOT_OK: an error occurred, request failed
 *                         - CAL_E_OK: request successful
 *                         - CAL_E_SMALL_BUFFER: result buffer is too small, signature cannot be stored
 ***********************************************************************************************************************
*/
Cal_ReturnType Cal_SignatureGenerateFinish(
        Cal_ConfigIdType cfgId,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        uint8* resultPtr, uint32* resultLengthPtr)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;

	
    if ((contextBuffer != NULL_PTR) && (resultPtr != NULL_PTR) && (resultLengthPtr != NULL_PTR))
    {
        /* No configuration check required as check is automatically done with typdef enum */
        /* Service status check is performed here */
        if(contextBuffer[CAL_STATUS_POS] == ((Cal_AlignType)CAL_SERVICE_ACTIVE))
        {
            if (cfgId < ((Cal_ConfigIdType) CPL_SIGNATURE_CONFIGS))
            {
                /* call Cpl function */
                returnType = Cpl_SignatureGenerateFinish(
                        (const void*) &Cpl_Sig_2_rbaBCL[cfgId], contextBuffer,
                        resultPtr, resultLengthPtr);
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
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL.
 *   Cal release AR40.6.0.0.
 * 
 * AR40.4.1.0; 1     28.02.2014 SSL2ABT
 *   Fixes after review
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
