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
 * $Name______:Cpl_Sym$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
*********************************************************************************************************
</BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "Cpl.h"

#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_SymEncryptStart
 *
 * \brief
 *
 * Restrictions:
 * Encryption function is restricted to padding schemes without random number. Thus the transition parameter for the
 * random values in the BCL functions is a NULL_PTR pointer: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR
 * This has to be replaced, if a padding scheme with random number is provided!!!
 *
 *
 * \param   const void*              cfgPtr
 * \param   Cal_SymEncryptCtxBufType contextBuffer
 * \param   const Cal_SymKeyType*    keyPtr
 * \param   const uint8*             InitVectorPtr
 * \param   uint32                   InitVectorLength
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SymEncryptStart(const void * cfgPtr, Cal_SymEncryptCtxBufType contextBuffer,
                                   const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr, uint32 InitVectorLength)
{
    rba_BCL_Ret_t   rba_BCL_Ret;
    Cal_ReturnType   returnType = CAL_E_NOT_OK;
	const Cpl_SymConfigType *data      = (const Cpl_SymConfigType *) cfgPtr;

    /*
     * Initialization of  the rba_BCL context buffer for specific symmetric cipher function
     * uses the information from the Cpl_HashConfigType
    */
	/* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
    rba_BCL_Ret = rba_BCL_Nae_Cal_Factory(((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS]), (const rba_BCL_Cal_Id_t)(data->rba_BCL_SymId), ((rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR));
    /* NOTE: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR is only allowed when no random padding is used via NAE interface!!!!! */
    /* In the current configurations only zero and pkcs5 padding are available!!! */

    /* Key initialization  */
    if (rba_BCL_Ret == rba_BCL_RET_OK)
    {
        /* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
		rba_BCL_Ret = rba_BCL_Nae_Cal_SetupKey ((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS], (const size_t) (keyPtr->length), (const uint8*) &((*keyPtr).data[0]));
    }

    if  (rba_BCL_Ret == rba_BCL_RET_OK)
    {
        returnType =  rba_BCL_Ret_2_Cal_ReturnType_Prv
                      (
						  /* MISRA RULE 11.3, 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces is not required */
						  rba_BCL_Nae_Cal_EncryptStart((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS],
						                       (const size_t) InitVectorLength, InitVectorPtr, 0)
                      );

        /* Set the remainder of the input stream for update function  to zero */
        contextBuffer[SYM_REMAINDER_L] = (Cal_AlignType)0;
    }

    return (returnType);
}


/**
 ***********************************************************************************************************************
 * Cpl_SymEncryptUpdate
 *
 * \brief
 *
 * Restrictions:
 * Encryption function is restricted to padding schemes without random number. Thus the transition parameter for the
 * random values in the BCL functions is a NULL_PTR pointer: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR
 * This has to be replaced, if a padding scheme with random number is provided!!!
 *
 *
 * \param   const void*              cfgPtr
 * \param   Cal_SymEncryptCtxBufType contextBuffer
 * \param   const uint8*             plainTextPtr
 * \param   uint32                   plainTextLength
 * \param   uint8*                   cipherTextPtr
 * \param   uint32*                  cipherTextLengthPtr
 * \return  Cpl_ReturnType
 *
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SymEncryptUpdate(const void * cfgPtr, Cal_SymEncryptCtxBufType contextBuffer,
        const uint8* plainTextPtr, uint32 plainTextLength, uint8* cipherTextPtr, uint32* cipherTextLengthPtr)
{
    Cal_ReturnType    returnType        = CAL_E_NOT_OK;

	const Cpl_SymConfigType *data             = (const Cpl_SymConfigType *) cfgPtr;
    uint32            remainderL;
    uint32            cipherL_Out;
    uint32            bufferFillLen_u32 = 0;
    uint32            offBufferCalcLen_u32 = 0;
    uint32            plainLen_u32 = plainTextLength;
    /* MISRA RULE 11.5 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
	uint8*            dataPtr =  (uint8 *) plainTextPtr;


    /* control the storage for the cipher text */
    if ((*cipherTextLengthPtr) < (plainLen_u32 + (data->rba_BCL_SymBlock_l)))
    {
        returnType        = CAL_E_SMALL_BUFFER;
    }
    else
    {
        /* filled cipher buffer */
        cipherL_Out = 0;
        
        /*
         The length of the complete remainder is calculated. This is the length of the remainder that will be remaining AFTER this function call.
         Therefore the remainder length of the CURRENT remainder is taken (contextBuffer[SYM_REMAINDER_L]) and summed with the length of the
         new input (plainLen_u32). This is now the complete length. The complete REMAINDER length is: (Complete length) % BlockLength
         */ 
        remainderL = (plainLen_u32 + (const size_t)(contextBuffer[SYM_REMAINDER_L])) % (data->rba_BCL_SymBlock_l);

        /*
         remainderL shall hold the amount of bytes that are added to the contextBuffer, at the end of this function call.
         Currently, remainderL holds the complete remainder length. Often this is similar but it also can include data,
         already added to the contextBuffer by former calls. In this case remainderL is greater than plainLen_u32 but should equal plainLen_u32.
         This is why a second step may be required to get the aimed information into remainderL (This is done in following calculation). Example:
         BlockLen = 16 bytes. Input1 = 6 bytes. Input2 = 5 bytes. The aimed remainder length is 5. Without further manipulation it would be 6 + 5 = 11.
         After the following step, remainderL correctly holds the amount of NEW bytes for the contextBuffer (in the example above: 5).
        */
		if (remainderL > plainLen_u32)
        {
            remainderL = plainLen_u32;
        }
        
        /*
         If plainLen_u32 is greater 0, at least one block can be calculated. Example:
         BlockLength = 16 bytes. Input 1 = 9 bytes. Input2 = 10 bytes. remainderL = 3. plainLen_u32 = 9 - 3. (9 - 3) > 0.
         Also another reason for the previous calculation (remainderL = plainLen_u32.) is seen here. Example:
         BlockLength = 16 bytes. Input 1 = 7 bytes. Input2 = 5 bytes. WITH the previous calculation remainderL = plainLen_u32.
         After the following calculation, plainLen_u32 = 0. WITHOUT the previous calculation it would be: remainderL = 12.
         plainLen_u32 = 5 - 12 = -7. And plainLen_u32 would be negative and this is NOT wanted.
        */
        plainLen_u32 -= remainderL;
        
        /*
         Following, one calculation step with InputLength = BlockLength is performed. This is done on the contextBuffer memory.
         Therefore, the contextBuffer is filled exactly to one BlockLength.
         */
        if(plainLen_u32 > 0)
        {
            bufferFillLen_u32 = (data->rba_BCL_SymBlock_l - (const size_t)(contextBuffer[SYM_REMAINDER_L]));         //Amount of bytes required to fill the conextBuffer to one BlockLength.
            Cpl_Prv_UpdateRemainder(SYM_REMAINDER_L, bufferFillLen_u32 , dataPtr, (Cal_AlignType *) contextBuffer);  //Filling the contextBuffer to one BlockLength
            
            /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
            rba_BCL_Nae_Cal_EncryptUpdate((rba_BCL_Nae_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], data->rba_BCL_SymBlock_l,
                    (uint8*) (&contextBuffer[SYM_REMAINDER_L + 1]), (size_t *) (cipherTextLengthPtr), &cipherTextPtr[cipherL_Out]); //Calculating one block
            
            contextBuffer[SYM_REMAINDER_L] = (Cal_AlignType)0;  //The amount of bytes in the contextBuffer is changed to 0.
            dataPtr += bufferFillLen_u32;                       //The input pointer is incremented by the amount of bytes that was added to fill the contextBuffer to one BlockLength.
            cipherL_Out += *cipherTextLengthPtr;                //The amount of calculated input bytes is increased accordingly
        }
        
        /*
         The inputLength can be way greater than one BlockLength. In this case the calculation is directly done on the memory where dataPtr shows to.
         An additional step of putting the data into the contextBuffer firstly, is unnecessary and skipped.
         In one calculation, all the input, integer dividable by the blockLength, is calculated.
        */
        if(plainLen_u32 > data->rba_BCL_SymBlock_l)
        {
            offBufferCalcLen_u32 = (plainLen_u32 -  bufferFillLen_u32);      //Amount of bytes to calculate, so just one final rest remains
            /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
            rba_BCL_Nae_Cal_EncryptUpdate((rba_BCL_Nae_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], offBufferCalcLen_u32,
                (uint8*) dataPtr, (size_t *) (cipherTextLengthPtr), &cipherTextPtr[cipherL_Out]);
            dataPtr += offBufferCalcLen_u32;
            cipherL_Out += *cipherTextLengthPtr;
        }
        
       /*
         At the end, the contextBuffer is filled again with remainderL bytes. remainderL already holds the amount of bytes that will be added to the contextBuffer.
         If in this function-call at least one CMAC calculation took place, the contextBuffer is filled (NOT totally full) completely new. Otherwise,
         the contextBuffer already might hold a remainder. If so, the new data is added to the existing.
        */
        Cpl_Prv_UpdateRemainder(SYM_REMAINDER_L, remainderL, dataPtr, (Cal_AlignType *) contextBuffer);

		*cipherTextLengthPtr = cipherL_Out;     //The value of the pointer is updated

		/* set the error value to encryption passed */
		returnType = CAL_E_OK;
	}
    
    return (returnType);
}


/**
 ***********************************************************************************************************************
 * Cpl_SymEncryptFinish
 *
 * \brief
 *
 * Restrictions:
 * Encryption function is restricted to padding schemes without random number. Thus the transition parameter for the
 * random values in the BCL functions is a NULL_PTR pointer: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR
 * This has to be replaced, if a padding scheme with random number is provided!!!
 *
 * Remarks:
 * - status of the Cal Context buffer is handled in the calling Cal function!
 *
 * \param   const void*              cfgPtr
 * \param   Cal_SymEncryptCtxBufType contextBuffer
 * \param   uint8*                   cipherTextPtr
 * \param   uint32*                  cipherTextLengthPtr
 * \return  Cal_ReturnType
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SymEncryptFinish(const void * cfgPtr, Cal_SymEncryptCtxBufType contextBuffer,
                                    uint8* cipherTextPtr, uint32* cipherTextLengthPtr)
{
    Cal_ReturnType    returnType = CAL_E_NOT_OK;
	const Cpl_SymConfigType *data      = (const Cpl_SymConfigType *) cfgPtr;


    /* remaining rest from update function has to be smaller than the blocksize ,  cipherTextPtr has to be of blocksize length */
    if ( *cipherTextLengthPtr < data->rba_BCL_SymBlock_l)
    {
        returnType = CAL_E_SMALL_BUFFER;
    }
    else
    {
        /*
         Finishing the encryption. If there is still data in the contextBuffer, a last calculation is included.
         */
		returnType =  rba_BCL_Ret_2_Cal_ReturnType_Prv
					  (
						/* MISRA RULE 9.1, 11.3, 11.4, 11.5 VIOLATION: Cpl layer hw specific, linked interfaces not required or identical  mem layout */
						rba_BCL_Nae_Cal_EncryptFinish((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS],
                                              (const size_t) contextBuffer[SYM_REMAINDER_L],
                                              (uint8*) (&contextBuffer[SYM_REMAINDER_L + 1]),
											  (size_t *) cipherTextLengthPtr, cipherTextPtr)
                       );

	}
    
    return (returnType);
}


/**
 ***********************************************************************************************************************
 * Cpl_SymDecryptStart
 *
 * \brief
 *
 * Restrictions:
 * Encryption function is restricted to padding schemes without random number. Thus the transition parameter for the
 * random values in the BCL functions is a NULL_PTR pointer: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR
 * This has to be replaced, if a padding scheme with random number is provided!
 *
 *
 * \param   const void* cfgPtr
 * \param   Cal_SymDecryptCtxBufType contextBuffer
 * \param   const Cal_SymKeyType* keyPtr
 * \param   const uint8* InitVectorPtr*
 * \param   uint32 InitVectorLength
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SymDecryptStart(const void   * cfgPtr, Cal_SymDecryptCtxBufType contextBuffer,
                                                const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr,
                                                uint32 InitVectorLength)
{
    rba_BCL_Ret_t   rba_BCL_Ret;
    Cal_ReturnType   returnType = CAL_E_NOT_OK;
    const Cpl_SymConfigType *data      = (const Cpl_SymConfigType *) cfgPtr;

    /*
    * Initialization of  the rba_BCL context buffer for specific symetric plain function
    * uses the information from the Cpl_HashConfigType
    */

	/* MISRA RULE 11.3, 11.4 VIOLATION: Cpl layer hw specific, linked interfaces not required or same mem layout*/
	rba_BCL_Ret = rba_BCL_Nae_Cal_Factory (((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS]), (const rba_BCL_Cal_Id_t)(data->rba_BCL_SymId), ((rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR));
    /* NOTE: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR is only allowed when no random padding is used via Dem interface!!!!! */
    /* In the current configurations only zero and pkcs5 padding is available!!! */

    /* Key initialization  */
    if (rba_BCL_Ret == rba_BCL_RET_OK)
    {
        /* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
		rba_BCL_Ret = rba_BCL_Nae_Cal_SetupKey ((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS], (const size_t) (keyPtr->length), (const uint8*) &((*keyPtr).data[0]));
    }

    if  (rba_BCL_Ret == rba_BCL_RET_OK)
    {
        returnType =  rba_BCL_Ret_2_Cal_ReturnType_Prv
                      (
                          /* MISRA RULE 11.3, 11.4 VIOLATION: Cpl layer hw specific, linked interfaces not required or identical  mem layout */
						  rba_BCL_Nae_Cal_DecryptStart((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS],
						                       (const size_t) InitVectorLength, InitVectorPtr, 0)
                      );

        /* Set the remainder of the input stream for update function  to zero */
        contextBuffer[SYM_REMAINDER_L] = (Cal_AlignType) 0;
    }

    return (returnType);
}


/**
 ***********************************************************************************************************************
 * Cpl_SymDecryptUpdate
 *
 * \brief
 *
 * Restrictions:
 * Encryption function is restricted to padding schemes without random number. Thus the transition parameter for the
 * random values in the BCL functions is a NULL_PTR pointer: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR
 * This has to be replaced, if a padding scheme with random number is provided!
 *
 *
 * \param   const void* cfgPtr
 * \param   Cal_SymDecryptCtxBufType contextBuffer
 * \param   const uint8* cipherTextPtr
 * \param   uint32 cipherTextLength
 * \param   uint8* plainTextPtr
 * \param   uint32* plainTextLengthPtr
 * \return  Cal_ReturnType
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SymDecryptUpdate(const void * cfgPtr, Cal_SymDecryptCtxBufType contextBuffer,
                                                const uint8* cipherTextPtr, uint32 cipherTextLength,
                                                uint8* plainTextPtr, uint32* plainTextLengthPtr)
{
    Cal_ReturnType    returnType        = CAL_E_NOT_OK;
	const Cpl_SymConfigType *data             = (const Cpl_SymConfigType *) cfgPtr;
    uint32            remainderL;
    uint32            plainL_Out;
    uint32            bufferFillLen_u32 = 0;
    uint32            offBufferCalcLen_u32 = 0;
    uint32            cipherLen_u32 = cipherTextLength;
    /* MISRA RULE 11.5 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
	uint8*            dataPtr =  (uint8 *) cipherTextPtr;


    /* control the storage for the plain text */
    if ((*plainTextLengthPtr) < (cipherLen_u32 + (data->rba_BCL_SymBlock_l)))
    {
        returnType        = CAL_E_SMALL_BUFFER;
    }
    else
    {
        /* filled plain buffer */
        plainL_Out = 0;

        /*
         The length of the complete remainder is calculated. This is the length of the remainder that will be remaining AFTER this function call.
         Therefore the remainder length of the CURRENT remainder is taken (contextBuffer[SYM_REMAINDER_L]) and summed with the length of the
         new input (cipherLen_u32). This is now the complete length. The complete REMAINDER length is: (Complete length) % BlockLength
         */ 
        remainderL = (cipherLen_u32 + (const size_t)(contextBuffer[SYM_REMAINDER_L])) % (data->rba_BCL_SymBlock_l);
        
        /*
         remainderL shall hold the amount of bytes that are added to the contextBuffer, at the end of this function call.
         Currently, remainderL holds the complete remainder length. Often this is similar but it also can include data,
         already added to the contextBuffer by former calls. In this case remainderL is greater than cipherLen_u32 but should equal cipherLen_u32.
         This is why a second step may be required to get the aimed information into remainderL (This is done in following calculation). Example:
         BlockLen = 16 bytes. Input1 = 6 bytes. Input2 = 5 bytes. The aimed remainder length is 5. Without further manipulation it would be 6 + 5 = 11.
         After the following step, remainderL correctly holds the amount of NEW bytes for the contextBuffer (in the example above: 5).
        */
		if (remainderL > cipherLen_u32)
        {
            remainderL = cipherLen_u32;
        }
        
        /*
         If cipherLen_u32 is greater 0, at least one block can be calculated. Example:
         BlockLength = 16 bytes. Input 1 = 9 bytes. Input2 = 10 bytes. remainderL = 3. cipherLen_u32 = 9 - 3. (9 - 3) > 0.
         Also another reason for the previous calculation (remainderL = cipherLen_u32.) is seen here. Example:
         BlockLength = 16 bytes. Input 1 = 7 bytes. Input2 = 5 bytes. WITH the previous calculation remainderL = cipherLen_u32.
         After the following calculation, cipherLen_u32 = 0. WITHOUT the previous calculation it would be: remainderL = 12.
         cipherLen_u32 = 5 - 12 = -7. And cipherLen_u32 would be negative and this is NOT wanted.
        */
        cipherLen_u32 -= remainderL;
        
        /*
         Following, one calculation step with InputLength = BlockLength is performed. This is done on the contextBuffer memory.
         Therefore, the contextBuffer is filled exactly to one BlockLength.
         */
        if(cipherLen_u32 > 0)
        {
            bufferFillLen_u32 = (data->rba_BCL_SymBlock_l - (const size_t)(contextBuffer[SYM_REMAINDER_L]));         //Amount of bytes required to fill the conextBuffer to one BlockLength.
            Cpl_Prv_UpdateRemainder(SYM_REMAINDER_L, bufferFillLen_u32 , dataPtr, (Cal_AlignType *) contextBuffer);  //Filling the contextBuffer to one BlockLength
            
            /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
            rba_BCL_Nae_Cal_DecryptUpdate((rba_BCL_Nae_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], data->rba_BCL_SymBlock_l,
                    (uint8*) (&contextBuffer[SYM_REMAINDER_L + 1]), (size_t *) (plainTextLengthPtr), &plainTextPtr[plainL_Out]);    //Calculating one block
                    
            contextBuffer[SYM_REMAINDER_L] = (Cal_AlignType)0;  //The amount of bytes in the contextBuffer is changed to 0.
            dataPtr += bufferFillLen_u32;                       //The input pointer is incremented by the amount of bytes that was added to fill the contextBuffer to one BlockLength.
            plainL_Out += *plainTextLengthPtr;                  //The amount of calculated input bytes is increased accordingly
        }
        
        /*
         The inputLength can be way greater than one BlockLength. In this case the calculation is directly done on the memory where dataPtr shows to.
         An additional step of putting the data into the contextBuffer firstly, is unnecessary and skipped.
         In one calculation, all the input, integer dividable by the blockLength, is calculated.
        */
        if(cipherLen_u32 > data->rba_BCL_SymBlock_l)
        {
            offBufferCalcLen_u32 = (cipherLen_u32 -  bufferFillLen_u32);      //Amount of bytes to calculate, so just one final rest remains
            /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
            rba_BCL_Nae_Cal_DecryptUpdate((rba_BCL_Nae_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], offBufferCalcLen_u32,
                (uint8*) dataPtr, (size_t *) (plainTextLengthPtr), &plainTextPtr[plainL_Out]);
            dataPtr += offBufferCalcLen_u32;
            plainL_Out += *plainTextLengthPtr;
        }
        
       /*
         At the end, the contextBuffer is filled again with remainderL bytes. remainderL already holds the amount of bytes that will be added to the contextBuffer.
         If in this function-call at least one CMAC calculation took place, the contextBuffer is filled (NOT totally full) completely new. Otherwise,
         the contextBuffer already might hold a remainder. If so, the new data is added to the existing.
        */
        Cpl_Prv_UpdateRemainder(SYM_REMAINDER_L, remainderL, dataPtr, (Cal_AlignType *) contextBuffer);

        *plainTextLengthPtr = plainL_Out; //The value of the pointer is updated

		/* set the error value to decryption passed */
		returnType = CAL_E_OK;
	}
    
    return (returnType);
}


/**
 ***********************************************************************************************************************
 * Cpl_SymDecryptFinish
 *
 * \brief
 *
 * Restrictions:
 * Decryption function is restricted to padding schemes without random number. Thus the transition parameter for the
 * random values in the BCL functions is a NULL_PTR pointer: (rba_BCL_Drbg_Cal_Ctx_ut *) NULL_PTR
 * This has to be replaced, if a padding scheme with random number is provided!
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   const void* cfgPtr
 * \param   Cal_SymDecryptCtxBufType contextBuffer
 * \param   uint8* plainTextPtr
 * \param   uint32* plainTextLengthPtr
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
Cal_ReturnType Cpl_SymDecryptFinish(const void * cfgPtr, Cal_SymDecryptCtxBufType contextBuffer,
                                                 uint8* plainTextPtr, uint32* plainTextLengthPtr)
{
    Cal_ReturnType    returnType = CAL_E_NOT_OK;
	const Cpl_SymConfigType *data      = (const Cpl_SymConfigType *) cfgPtr;


    /* remaining rest from update function has to be smaller than the blocksize ,  plainTextPtr has to be of blocksize length */
    if (* plainTextLengthPtr < data->rba_BCL_SymBlock_l)
    {
        returnType = CAL_E_SMALL_BUFFER;
    }
    else
    {
        /*
         Finishing the decryption. If there is still data in the contextBuffer, a last calculation is included.
         */
		returnType =  rba_BCL_Ret_2_Cal_ReturnType_Prv
					  (
						/* MISRA RULE 9.1, 11.3, 11.4, 11.5 VIOLATION: Cpl layer hw specific, linked interfaces not required or identical  mem layout */
						rba_BCL_Nae_Cal_DecryptFinish((rba_BCL_Nae_Cal_Ctx_ut * ) &contextBuffer[BCLCTX_POS],
                                              (const size_t) contextBuffer[SYM_REMAINDER_L],
                                              (uint8*) (&contextBuffer[SYM_REMAINDER_L+ 1]),
											  (size_t *) plainTextLengthPtr, plainTextPtr)
                       );
	}
    
    return (returnType);
}


#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     21.11.2014 BRH4ABT
 *   Adaptation to new rba_BCL for Cpl release AR40.6.0.0
 * 
 * AR40.5.1.0; 4     17.09.2014 BRH4ABT
 *   Fix of findings of Review14_2815_Cpl_SRC_AR40_5_1_0_0
 * 
 * AR40.5.1.0; 3     15.09.2014 BRH4ABT
 *   Fix, considering  misra check.
 * 
 * AR40.5.1.0; 2     15.08.2014 BRH4ABT
 *   Improved prototype
 * 
 * AR40.5.1.0; 1     06.06.2014 SW84FE
 *   correction for compilation ability
 * 
 * AR40.5.1.0; 0     27.05.2014 SW84FE
 *   Prototype for Buffered CMAC
 * 
 * AR40.4.1.0; 0     10.03.2014 SSL2ABT
 *   Fixes after BCL update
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
 * $
 **********************************************************************************************************************
</BASDKey>
*/
