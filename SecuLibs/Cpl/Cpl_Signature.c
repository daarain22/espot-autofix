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
 * $Namespace_:\Comp\Cpl$
 * $Class_____:C$
 * $Name______:Cpl_Signature$
 * $Variant___:AR40.6.0.0$
 * $Revision__:1$
*********************************************************************************************************
</BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Cpl.h"
#include "Cpl_Signature_Prv.h"
#include "rba_BCL_Core_common.h"


/*
 **********************************************************************************************************************
 * Local prototypes
 **********************************************************************************************************************
 */
#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)

static rba_BCL_Ret_t rba_BCL_Cpl_SigPkcs1GenerateStart(
		const Cpl_SignatureConfigType* cfgPtr,
		Sig_Pkcs1v1d5Calv00_GenerateCtx_st* contextBuffer,
		const Cal_AsymPrivateKeyType* keyPtr);

static rba_BCL_Ret_t rba_BCL_Cpl_SigPkcs1GenerateUpdate(
        const Cpl_SignatureConfigType* cfgPtr,
        Sig_Pkcs1v1d5Calv00_GenerateCtx_st* contextBuffer,
        const uint8* dataPtr, uint32 dataLength);

static rba_BCL_Ret_t rba_BCL_Cpl_SigPkcs1GenerateFinish(
        const Cpl_SignatureConfigType* cfgPtr,
        Sig_Pkcs1v1d5Calv00_GenerateCtx_st* contextBuffer,
        uint8* resultPtr, uint32* resultLengthPtr);

#endif  /* (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1) */

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"
/**
 ***********************************************************************************************************************
 * \brief Initializes the context buffer \a contextBuffer.
 *
 * \param   cfgPtr              defines the cryptographic primitive which is called by the abstract interface
 *
 * \param   contextBuffer       holds the pointer to the buffer in which the context of this service is stored.
 *
 * \param   keyPtr              holds a pointer to the public key necessary for the signature verification.
 *
 * \return  Result of the function call:
 *                              - CAL_E_NOT_OK: an error occurred, request failed
 *                              - CAL_E_OK    : request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SignatureVerifyStart(const void * cfgPtr, Cal_SignatureVerifyCtxBufType contextBuffer, const Cal_AsymPublicKeyType* keyPtr)
{
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    rba_BCL_Sig_Cal_VerifyCtx_ut *ctxSig = (rba_BCL_Sig_Cal_VerifyCtx_ut*)&contextBuffer[BCLCTX_POS];
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    Sig_Cal_privVerifyCtx_st *ctxprivSig = (Sig_Cal_privVerifyCtx_st*)&contextBuffer[CAL_POS_PRIV_CTX];
    rba_BCL_PkC_Cal_PubKey_ut *pubKey = (rba_BCL_PkC_Cal_PubKey_ut*)&ctxprivSig->pubKey_u;
    Cal_ReturnType output = CAL_E_NOT_OK;


    /* initialize internal state */
    ctxprivSig->state_u8 = rba_BCL_SIG_PKCS1_STATE_FAIL;

    /* check if given digest length is equal the expected one */
    if ( (((const Cpl_SignatureConfigType *)cfgPtr)->rba_BCL_HashDigestLen) == (ctxprivSig->hash_length_u8) )
    {
        /*
         * convert the public key to internal format (modulus and exponent),
         * set internal key type to PkC_Cal_KEYTYPE_RSA_PUB
         */
        /* MISRA RULE 11.4 VIOLATION: key must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
        rba_BCL_Ret = rba_BCL_PkC_Rsa_PubKeyFromRawKey (keyPtr->length, (const uint8*)(keyPtr->data), (rba_BCL_PkC_Rsa_PubKey_ut*)(pubKey));

        /*
         * Initialization of the context buffer for signature verification
         */
        if (rba_BCL_Ret == rba_BCL_RET_OK)
        {
            rba_BCL_Ret = rba_BCL_Sig_Cal_VerifyFactoryPrepare ( ctxSig,
                    (const rba_BCL_PkC_Cal_PubKey_ut*)(pubKey),
                    (const rba_BCL_Cal_Id_t)(((const Cpl_SignatureConfigType *) cfgPtr)->rba_BCL_SignatureId) );

            if (rba_BCL_Ret == rba_BCL_RET_OK)
            {
                ctxprivSig->state_u8 = rba_BCL_SIG_PKCS1_STATE_FACTORY;
            }
        }
    }
    
    output = rba_BCL_Ret_2_Cal_ReturnType_Prv(rba_BCL_Ret);

    return (output);
}


/**
 ***********************************************************************************************************************
 * \brief  After initialization of the context buffer this function feed the signature verification service with the input data.
 *
 * \param   cfgPtr              defines the cryptographic primitive which is called by the abstract interface
 *
 * \param   contextBuffer       holds the pointer to the buffer where the context of this service is stored.
 *
 * \param[in]   dataPtr             holds the pointer to the input data for the signature verification
 *
 * \param[in]   dataLength          holds the length of the data in bytes
 *
 * \return  Result of the function call:
 *                              - CAL_E_NOT_OK: an error occurred, request failed
 *                              - CAL_E_OK    : request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SignatureVerifyUpdate( const void * cfgPtr, Cal_SignatureVerifyCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength, uint8* cplState)
{
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    rba_BCL_Sig_Cal_VerifyCtx_ut *ctxSig = (rba_BCL_Sig_Cal_VerifyCtx_ut*)&contextBuffer[BCLCTX_POS];
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    Sig_Cal_privVerifyCtx_st *ctxprivSig = (Sig_Cal_privVerifyCtx_st*)&contextBuffer[CAL_POS_PRIV_CTX];
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;
    Cal_ReturnType output = CAL_E_NOT_OK;


    *cplState = (uint8)(rba_BCL_SIG_PKCS1_STATE_FAIL);

    switch (ctxprivSig->state_u8)
    {
        case rba_BCL_SIG_PKCS1_STATE_FACTORY:
            /* call rba_BCL_Sig_Cal_VerifyFactoryRun about 2110 cycles */
            rba_BCL_Ret = rba_BCL_Sig_Cal_VerifyFactoryRun (ctxSig );

            if (rba_BCL_Ret == rba_BCL_RET_OK)
            {
                ctxprivSig->state_u8 = rba_BCL_SIG_PKCS1_STATE_VERIFYPREP;
                *cplState = (uint8)(rba_BCL_SIG_PKCS1_CPL_AGAIN);
            }
            if (rba_BCL_Ret == rba_BCL_RET_AGAIN)
            {
                *cplState = (uint8)(rba_BCL_SIG_PKCS1_CPL_AGAIN);
            }

            break;

        case rba_BCL_SIG_PKCS1_STATE_VERIFYPREP:
            /* prepare signature verification */
            rba_BCL_Ret = rba_BCL_Sig_Cal_VerifyPrepare ( ctxSig,
                                             (size_t) (((const Cpl_SignatureConfigType *) cfgPtr)->rba_BCL_HashDigestLen),
                                             ctxprivSig->hash_pau8,
                                             dataLength,
                                             dataPtr );

            if (rba_BCL_Ret == rba_BCL_RET_OK)
            {
                ctxprivSig->state_u8 = rba_BCL_SIG_PKCS1_STATE_VERIFYRUN;
                *cplState = (uint8)(rba_BCL_SIG_PKCS1_CPL_AGAIN);
            }

            break;


        case rba_BCL_SIG_PKCS1_STATE_VERIFYRUN :
            /* call rba_BCL_Sig_Cal_VerifyRun  to verify the signature (about 6110 cycles) */
            rba_BCL_Ret = rba_BCL_Sig_Cal_VerifyRun  ( ctxSig );

            if (rba_BCL_Ret == rba_BCL_RET_AGAIN)
            {
                *cplState = (uint8)(rba_BCL_SIG_PKCS1_CPL_AGAIN);
            }
            if (rba_BCL_Ret == rba_BCL_RET_OK)
            {
                *cplState = (uint8)(rba_BCL_SIG_PKCS1_CPL_FINISHED);
                ctxprivSig->state_u8 = rba_BCL_SIG_PKCS1_CPL_FINISHED;
            }

            break;

        case rba_BCL_SIG_PKCS1_CPL_FINISHED :
            rba_BCL_Ret = rba_BCL_RET_OK;
            *cplState = (uint8)(rba_BCL_SIG_PKCS1_CPL_FINISHED);
            break;

        default:
            rba_BCL_Ret = rba_BCL_ERR;
            break;
    }
    
    output = rba_BCL_Ret_2_Cal_ReturnType_Prv(rba_BCL_Ret);

    return  (output);
}


/**
 ***********************************************************************************************************************
 * \brief Finishes the signature verification and stores the result
 *
 * \param       cfgPtr              defines the cryptographic primitive which is called by the abstract interface
 *
 * \param       contextBuffer       holds the pointer to the buffer where the context of this service is stored.
 *
 * \param[in]   signaturePtr        holds a pointer to the memory location which holds the signature to be verified.
 *
 * \param[in]   signatureLength     holds the length of the signature to be verified.
 *
 * \param[out]  resultPtr           holds a pointer to the memory location which will hold the result of the signature verification.
 *
 * \return  Result of the function call:
 *                              - CAL_E_OK    : request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SignatureVerifyFinish(const void * cfgPtr, Cal_SignatureVerifyCtxBufType contextBuffer, const uint8* signaturePtr,
                      uint32 signatureLength, Cal_VerifyResultType* resultPtr)
{
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    rba_BCL_Sig_Cal_VerifyCtx_ut *ctxSig = (rba_BCL_Sig_Cal_VerifyCtx_ut*)&contextBuffer[BCLCTX_POS];


    boolean   resultVrfy = FALSE;

    /* some parameters are not used here */
    CPL_PARAM_UNUSED(cfgPtr);
    CPL_PARAM_UNUSED(signaturePtr);
    CPL_PARAM_UNUSED(signatureLength);

    *resultPtr = CAL_E_VER_NOT_OK;

    /* get result of signature verification */
    resultVrfy = rba_BCL_Sig_Cal_VerifyGetResult ( ctxSig );

    if (resultVrfy != FALSE)
    {
       *resultPtr = CAL_E_VER_OK;
    }

    return (CAL_E_OK);
}


/**
 **********************************************************************************************************************
 * \brief Initializes the context buffer \a contextBuffer for the signature generation service.
 *
 *
 * \param   cfgPtr              pointer to the cryptographic primitive configuration which is used
 *                              during the signature generation.
 *
 * \param   contextBuffer       holds the pointer to the buffer in which the context of this service is stored.
 *                              The first byte of the context buffer stores the status ACTIVE or IDLE.
 *                              Initialisation of status parameter is required by the user:
 *                              contextBuffer[0] = CAL_SERVICE_IDLE
 *                              This could be omitted when the context buffer is reused from a correct
 *                              Cal_SignatureGenerateFinish function.
 *
 * \param   keyPtr              holds a pointer to the private key necessary for the signature generation
 *
 * \return  Result of the function call:
 *                              - CAL_E_NOT_OK: an error occurred, request failed
 *                              - CAL_E_OK    : request successful
 **********************************************************************************************************************
*/
Cal_ReturnType Cpl_SignatureGenerateStart(const void* cfgPtr,
        Cal_SignatureGenerateCtxBufType contextBuffer, const Cal_AsymPrivateKeyType* keyPtr)
{
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;
    const Cpl_SignatureConfigType* cfgSig = (const Cpl_SignatureConfigType*) cfgPtr;
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    Sig_Cal_GenerateCtx_ut *ctx = (Sig_Cal_GenerateCtx_ut*) &contextBuffer[BCLCTX_POS];

#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)

    if (rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 == (cfgSig->rba_BCL_SignatureId & rba_BCL_Cal_ID_MASK_SIG))
    {
        rba_BCL_Ret = rba_BCL_Cpl_SigPkcs1GenerateStart(cfgSig, &ctx->ctx_Pkcs1v1d5Calv00_s, keyPtr);
    }

#endif

    return rba_BCL_Ret_2_Cal_ReturnType_Prv(rba_BCL_Ret);
}


/**
 ***********************************************************************************************************************
 * \brief  Feeds the signature generation service with the input data.
 *
 * Before calling this function for the first time, the function \a Cpl_SignatureGenerateStart
 * has to be called to initialize the context of this service.
 *
 * The function has to be called repeatedly until \a cplState is set to rba_BCL_SIG_PKCS1_CPL_FINISHED.
 * Afterwards \a Cpl_SignatureGenerateFinish can be called to finish the service and retrieve the
 * signature.
 *
 * The parameters \a cfgId and \a contextBuffer from the Cpl_SignatureGenerateStart function
 * have to be used here.
 *
 * \param   cfgPtr               pointer to the cryptographic primitive configuration which is used
 *                               during the signature generation.
 *
 * \param[in,out] contextBuffer  holds the pointer to the buffer where the context of this service is stored.
 *
 * \param[in]  dataPtr           holds a pointer to the input data that shall be signed
 *
 * \param      dataLength        contains the length of the data to be signed in bytes
 *
 * \param[out] cplState          internal state of the service; either rba_BCL_SIG_PKCS1_CPL_AGAIN or
 *                               rba_BCL_SIG_PKCS1_CPL_FINISHED
 *
 * \return  Result of the function call:
 *                             - CAL_E_NOT_OK: an error occurred, request failed
 *                             - CAL_E_OK    : request successful
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SignatureGenerateUpdate(const void* cfgPtr,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        const uint8* dataPtr, uint32 dataLength,
        uint8* cplState)
{
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;
    const Cpl_SignatureConfigType* cfgSig = (const Cpl_SignatureConfigType*) cfgPtr;
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    Sig_Cal_GenerateCtx_ut *ctx = (Sig_Cal_GenerateCtx_ut*) &contextBuffer[BCLCTX_POS];
    Cal_ReturnType output = CAL_E_NOT_OK;


#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)

    if (rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 == (cfgSig->rba_BCL_SignatureId & rba_BCL_Cal_ID_MASK_SIG))
    {
        rba_BCL_Ret = rba_BCL_Cpl_SigPkcs1GenerateUpdate(cfgSig,
                                            &ctx->ctx_Pkcs1v1d5Calv00_s,
                                            dataPtr,
                                            dataLength);

        *cplState = (uint8)((rba_BCL_RET_AGAIN == rba_BCL_Ret) ? rba_BCL_SIG_PKCS1_CPL_AGAIN : rba_BCL_SIG_PKCS1_CPL_FINISHED);
    }

#endif

    output = rba_BCL_Ret_2_Cal_ReturnType_Prv(rba_BCL_Ret);
    
    return (output);
}


/**
 ***********************************************************************************************************************
 * \brief Finishes the signature generation service and returns the result
 *
 * The functions \a Cal_SignatureGenerateStart and \a Cal_SignatureGenerateUpdate have
 * to be called first.
 *
 * \param   cfgPtr              pointer to the cryptographic primitive configuration which is used
 *                              during the signature generation.
 *
 * \param   contextBuffer       holds the pointer to the buffer where the context of this service is stored.
 *
 * \param[out]   resultPtr      holds a pointer to the memory location where the result of the signature
 *                              generation will be stored
 *
 * \param[in,out] resultLengthPtr  in: contains the size of the buffer provided by \a resultPtr,
 *                                 out: actual length of the computed signature
 *
 * \return  Result of the function call:
 *                 - CAL_E_NOT_OK: an error occurred, request failed
 *                 - CAL_E_OK: request successful
 *                 - CAL_E_SMALL_BUFFER: result buffer is to small to store the result of the signature generation
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SignatureGenerateFinish(const void* cfgPtr,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        uint8* resultPtr, uint32* resultLengthPtr)
{
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;

    const Cpl_SignatureConfigType* cfgSig = (const Cpl_SignatureConfigType*) cfgPtr;
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    Sig_Cal_GenerateCtx_ut *ctx = (Sig_Cal_GenerateCtx_ut*) &contextBuffer[BCLCTX_POS];
    Cal_ReturnType output = CAL_E_NOT_OK;

#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)

    if (rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 == (cfgSig->rba_BCL_SignatureId & rba_BCL_Cal_ID_MASK_SIG))
    {
        rba_BCL_Ret = rba_BCL_Cpl_SigPkcs1GenerateFinish(cfgSig, &ctx->ctx_Pkcs1v1d5Calv00_s,
                                            resultPtr, resultLengthPtr);
    }

#endif

/* Currently not supported 
#if (rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00 == 1)

    if (Cal_ID_SIG_RsaSsaPssMgf1 == (cfgSig->rba_BCL_SignatureId & rba_BCL_Cal_ID_MASK_SIG))
    {
        result = CAL_E_NOT_OK;
    }

#endif
*/
    
    output = rba_BCL_Ret_2_Cal_ReturnType_Prv(rba_BCL_Ret);

    return (output);
}

#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)
/**
 **********************************************************************************************************************
 * \brief Initializes the context buffer \a contextBuffer for the signature generation service
 *        according to the signature scheme RSASSA-PKCS-v1_5
 *
 *
 * \param   cfgPtr              pointer to the cryptographic primitive configuration which is used
 *                              during the signature generation.
 *
 * \param   contextBuffer       holds the pointer to the buffer in which the context of this service is stored.
 *
 * \param   keyPtr              holds a pointer to the private key necessary for the signature generation
 *
 * \return  Result of the function call:
 *                              - CAL_E_NOT_OK: an error occurred, request failed
 *                              - CAL_E_OK    : request successful
 **********************************************************************************************************************
*/
static rba_BCL_Ret_t rba_BCL_Cpl_SigPkcs1GenerateStart(
		const Cpl_SignatureConfigType* cfgPtr,
		Sig_Pkcs1v1d5Calv00_GenerateCtx_st* contextBuffer,
		const Cal_AsymPrivateKeyType* keyPtr)
{
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;
    

    CPL_PARAM_UNUSED(cfgPtr);

    /* prepare private key */
    /* MISRA RULE 11.4 VIOLATION: key must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    rba_BCL_Ret = rba_BCL_PkC_Cal_PrivKeyFromRawKey(
            keyPtr->length, (const uint8*) keyPtr->data,
            &contextBuffer->privKey_u);

    /*
     * Initialize the context buffer of the RSA algorithm
     * which is part of the signature context buffer.
     */
    if (rba_BCL_RET_OK == rba_BCL_Ret)
    {
        rba_BCL_Ret = rba_BCL_PkC_Rsa_Sp1InitPrepare(
                &contextBuffer->sp1Ctx_s,
                contextBuffer->tmp1_u.sp1Tmp_aL,
                &contextBuffer->privKey_u.rsa_u);
    }

    if (rba_BCL_RET_OK == rba_BCL_Ret)
    {
        contextBuffer->state_u8 = rba_BCL_SIG_PKCS1_STATE_START;
    }

    return (rba_BCL_Ret);
}


/**
 ***********************************************************************************************************************
 * \brief Generates the signature according to the signature scheme RSASSA-PKCS-v1_5
 *
 * \param   cfgPtr              pointer to the cryptographic primitive configuration which is used
 *                              during the signature generation.
 *
 * \param[in,out] contextBuffer holds the pointer to the buffer where the context of this service is stored.
 *
 * \param         dataPtr       holds the pointer to the hash value that shall be signed
 *
 * \param         dataLength    contains the length of the hash in bytes
 *
 * \return  BCL result code of the function call:
 *                 - rba_BCL_ERR: an error occurred, request failed
 *                 - rba_BCL_RET_AGAIN: operation not finished yet, function needs to be called again
 *                 - rba_BCL_RET_OK: request finished successfully
 ***********************************************************************************************************************
 */
static rba_BCL_Ret_t rba_BCL_Cpl_SigPkcs1GenerateUpdate(
            const Cpl_SignatureConfigType* cfgPtr,
            Sig_Pkcs1v1d5Calv00_GenerateCtx_st* contextBuffer,
            const uint8* dataPtr, uint32 dataLength)
{
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;
    rba_BCL_PkC_Mpi_Limb_t* sigOrEm_paL = &contextBuffer->tmp0_u.sigOrEm_aL[0];
    uint8* em;                                /* pointer to encoded message */
    uint16 modLenBits;                        /* number of bits in modulus */

    /*
     * 1. EMSA-PKCS1-v1_5 encoding: EM = EmsaPkcs1v1d5Encode()
     *
     * 2. RSA signature:
     *     a. m = OS2IP(EM)   : rba_BCL_PkC_Mpi_FromOS()
     *     b. s = RSASP1(K, m): rba_BCL_PkC_Rsa_Sp1DoPrepare(), rba_BCL_PkC_Rsa_Sp1DoRun()
     *     c. S = I2OSP(s, k) : rba_BCL_PkC_Mpi_ToOS()
     *
     * 3. Output of the signature S (done in rba_BCL_Cpl_SigPkcs1GenerateFinish)
     */
    if (cfgPtr->rba_BCL_HashDigestLen == dataLength)
    {
        switch (contextBuffer->state_u8)
        {
            case rba_BCL_SIG_PKCS1_STATE_START:
                rba_BCL_Ret = rba_BCL_PkC_Rsa_Sp1InitRun(&contextBuffer->sp1Ctx_s);
                if (rba_BCL_RET_OK == rba_BCL_Ret)
                {
                    contextBuffer->state_u8 = rba_BCL_SIG_PKCS1_STATE_EMSA;
                    rba_BCL_Ret = rba_BCL_RET_AGAIN;         /* call again to process next state */
                }
                break;

            case rba_BCL_SIG_PKCS1_STATE_EMSA:
                em = contextBuffer->tmp1_u.em_au8;
                modLenBits = (uint16) rba_BCL_PkC_Rsa_Sp1GetModulusLenBits(&contextBuffer->sp1Ctx_s);
                contextBuffer->emLen_u16 = rba_BCL_Core_DIVRI_U(modLenBits, 8);
                if (Sig_EmsaPkcs1v1d5Encode((cfgPtr->rba_BCL_SignatureId & (~rba_BCL_Cal_ID_MASK_SIG)),
                                             dataLength, dataPtr,
                                             contextBuffer->emLen_u16, em))
                {
                    rba_BCL_Ret = rba_BCL_PkC_Mpi_FromOS(rba_BCL_PkC_Mpi_LIMBS_PER_GIGA, contextBuffer->emLen_u16, em, sigOrEm_paL);
                    if (rba_BCL_RET_OK == rba_BCL_Ret)
                    {
                        rba_BCL_Ret = rba_BCL_PkC_Rsa_Sp1DoPrepare(&contextBuffer->sp1Ctx_s, sigOrEm_paL, sigOrEm_paL);
                        if (rba_BCL_RET_OK == rba_BCL_Ret)
                        {
                            contextBuffer->state_u8 = rba_BCL_SIG_PKCS1_STATE_RSA;
                            rba_BCL_Ret = rba_BCL_RET_AGAIN;         /* call again to process next state */
                        }
                        else
                        {
                            contextBuffer->state_u8 = rba_BCL_SIG_PKCS1_STATE_FAIL;
                        }
                    }
                }
                break;

            case rba_BCL_SIG_PKCS1_STATE_RSA:
                rba_BCL_Ret = rba_BCL_PkC_Rsa_Sp1DoRun(&contextBuffer->sp1Ctx_s, sigOrEm_paL, sigOrEm_paL);
                if (rba_BCL_RET_AGAIN != rba_BCL_Ret)
                {
                    contextBuffer->state_u8 = (uint8)((rba_BCL_RET_OK == rba_BCL_Ret) ? rba_BCL_SIG_PKCS1_STATE_FINISH
                                                                         : rba_BCL_SIG_PKCS1_STATE_FAIL);
                }
                break;

            case rba_BCL_SIG_PKCS1_STATE_FINISH:
                rba_BCL_Ret = rba_BCL_RET_OK;
                break;

            case rba_BCL_SIG_PKCS1_STATE_FAIL:      /* fall through */
            default:
                contextBuffer->state_u8 = rba_BCL_SIG_PKCS1_STATE_FAIL;
                rba_BCL_Ret = rba_BCL_ERR;
                break;
        }
    }

    return (rba_BCL_Ret);
}


/**
 ***********************************************************************************************************************
 * \brief Finishes the signature generation service according to the signature scheme RSASSA-PKCS-v1_5
 *        and returns the result
 *
 * \param   cfgPtr              pointer to the cryptographic primitive configuration which is used
 *                              during the signature generation.
 *
 * \param   contextBuffer       holds the pointer to the buffer where the context of this service is stored.
 *
 * \param[out]   resultPtr      holds a pointer to the memory location where the result of the signature
 *                              generation will be stored
 *
 * \param[in,out] resultLengthPtr  in: contains the size of the buffer provided by \a resultPtr,
 *                                 out: actual length of the computed signature
 *
 * \return  BCL result code of the function call:
 *                 - rba_BCL_ERR: an error occurred, request failed
 *                 - rba_BCL_RET_OK: request completed successfully
 *                 - rba_BCL_ERR_BUFSIZE: result buffer is to small to store the result of the signature generation
 ***********************************************************************************************************************
*/
static rba_BCL_Ret_t rba_BCL_Cpl_SigPkcs1GenerateFinish(
        const Cpl_SignatureConfigType* cfgPtr,
        Sig_Pkcs1v1d5Calv00_GenerateCtx_st* contextBuffer,
        uint8* resultPtr, uint32* resultLengthPtr)
{
    rba_BCL_Ret_t rba_BCL_Ret = rba_BCL_ERR;

    CPL_PARAM_UNUSED(cfgPtr);

    if (*resultLengthPtr < contextBuffer->emLen_u16)
    {
        rba_BCL_Ret = rba_BCL_ERR_BUFSIZE;
    }
    else
    {
        rba_BCL_Ret = rba_BCL_PkC_Mpi_ToOS(rba_BCL_PkC_Mpi_LIMBS_PER_GIGA, &contextBuffer->tmp0_u.sigOrEm_aL[0],
                              contextBuffer->emLen_u16, resultPtr);
        contextBuffer->state_u8 = rba_BCL_SIG_PKCS1_STATE_FINISH;
    }
    if (rba_BCL_RET_OK == rba_BCL_Ret)
    {
        *resultLengthPtr = contextBuffer->emLen_u16;
    }
    else
    {
        *resultLengthPtr = 0;
    }

    return (rba_BCL_Ret);
}

#endif  /* rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 */

#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"


/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 1     02.12.2014 BRH4ABT
 *   Fix of findings of review Review14_3662_Cpl_SRC_AR40_6_0_0_0
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL for Cpl release AR40.6.0.0
 * 
 * AR40.4.1.0; 1     03.03.2014 SSL2ABT
 *   Fixes review
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
