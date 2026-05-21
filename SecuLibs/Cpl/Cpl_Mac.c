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
 * $Name______:Cpl_Mac$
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

/**
 ***********************************************************************************************************************
 * Cpl_MacGenerateStart
 *
 * \brief Initialises the context buffer "contextBuffer" of type Cal_MacCtxBufType
 *
 * Restrictions:
 *
 * Dependencies:                As this function initialises the context of the MAC generation, it has to be called first.
 *                              After the call of the function, the functions Cal_MacGenerateUpdate and/or Cal_MacGenerateFinish
 *                              could be called.
 *
 * Resources:
 *
 * \param   const void*         cfgPtr
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType   contextBuffer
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
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_MacGenerateStart(const void * cfgPtr, Cal_MacGenerateCtxBufType contextBuffer, const Cal_SymKeyType* keyPtr)
{
    rba_BCL_Ret_t   rba_BCL_Ret;
    Cal_ReturnType   returnType = CAL_E_NOT_OK;
	const Cpl_MacConfigType *data     = (const Cpl_MacConfigType *) cfgPtr;

    /*
    * Initialization of  the rba_BCL context buffer for a specific MAC type
    * uses the information from the Cpl_MacConfigType
    */
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    rba_BCL_Ret = rba_BCL_Mac_Cal_Factory((rba_BCL_Mac_Cal_Ctx_ut*) &contextBuffer[BCLCTX_POS], (const rba_BCL_Cal_Id_t) data->rba_BCL_MacId);

    /* Key initialization  */
    if (rba_BCL_Ret == rba_BCL_RET_OK)
    {
        returnType =  rba_BCL_Ret_2_Cal_ReturnType_Prv
            (
                /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
                rba_BCL_Mac_Cal_SetupKey((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], (const size_t) (keyPtr->length), (const uint8*) &((*keyPtr).data[0]))
            );

        if (returnType == CAL_E_OK)
        {
            /* supply context buffer and total fixed length of message (if length is variable then 0 is used) */
            /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
            rba_BCL_Mac_Cal_Start((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], 0);
        }

        /* Set the remainder of the input stream for update function  to zero */
        contextBuffer[CMAC_REMAINDER_L] = (Cal_AlignType)0;
    }

    return (returnType);
}

/**
 ***********************************************************************************************************************
 * Cpl_MacGenerateUpdate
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
 * \param   const void*         cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType   context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              calculation values for the mac generation
 *
 * \param   const uint8*        dataPtr
 *                              holds the pointer to the input data for the mac generation
 *
 * \param   uint32              dataLength
 *                              holds the length of the data in bytes
 *
 * \return  Cal_ReturnType      Evaluates the work-flow of the function call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
 */

Cal_ReturnType Cpl_MacGenerateUpdate(const void * cfgPtr, Cal_MacGenerateCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength)
{
    /* rba_BCL_Mac_Cal_Update has void return type so always return OK */
    Cal_ReturnType          returnType   = CAL_E_OK;
	const Cpl_MacConfigType *data        = (const Cpl_MacConfigType *) cfgPtr;
	uint32                  remainderL; //Shall hold the amount of bytes, supposed to be added to the contextBuffer
    uint32                  bufferFillLen_u32 = 0;
    uint32                  offBufferCalcLen_u32 = 0;
    uint32                  dataLen_u32 = dataLength;


    /*
     The length of the complete remainder is calculated. This is the length of the remainder that will be remaining AFTER this function call.
     Therefore the remainder length of the CURRENT remainder is taken (contextBuffer[CMAC_REMAINDER_L]) and summed with the length of the
     new input (dataLen_u32). This is now the complete length. The complete REMAINDER length is: (Complete length) % BlockLength
     */   
    remainderL = (dataLen_u32 + (const size_t)(contextBuffer[CMAC_REMAINDER_L])) % (data->rba_BCL_MacBlock_l);

    /*
     remainderL shall hold the amount of bytes that are added to the contextBuffer, at the end of this function call.
     Currently, remainderL holds the complete remainder length. Often this is similar but it also can include data,
     already added to the contextBuffer by former calls. In this case remainderL is greater than dataLen_u32 but should equal dataLen_u32.
     This is why a second step may be required to get the aimed information into remainderL (This is done in following calculation). Example:
     BlockLen = 16 bytes. Input1 = 6 bytes. Input2 = 5 bytes. The aimed remainder length is 5. Without further manipulation it would be 6 + 5 = 11.
     After the following step, remainderL correctly holds the amount of NEW bytes for the contextBuffer (in the example above: 5).
    */
    if(remainderL > dataLen_u32)
    {
        remainderL = dataLen_u32;
    }

    /*
     If dataLen_u32 is greater 0, at least one block can be calculated. Example:
     BlockLength = 16 bytes. Input 1 = 9 bytes. Input2 = 10 bytes. remainderL = 3. dataLen_u32 = 9 - 3. (9 - 3) > 0.
     Also another reason for the previous calculation (remainderL = dataLen_u32.) is seen here. Example:
     BlockLength = 16 bytes. Input 1 = 7 bytes. Input2 = 5 bytes. WITH the previous calculation remainderL = dataLen_u32.
     After the following calculation, dataLen_u32 = 0. WITHOUT the previous calculation it would be: remainderL = 12.
     dataLen_u32 = 5 - 12 = -7. And dataLen_u32 would be negative and this is NOT wanted.
    */
    dataLen_u32 -= remainderL;

    /*
     Following, one calculation step with InputLength = BlockLength is performed. This is done on the contextBuffer memory.
     Therefore, the contextBuffer is filled exactly to one BlockLength.
     */
    if(dataLen_u32 > 0)
    {
        bufferFillLen_u32 = (data->rba_BCL_MacBlock_l - (const size_t)(contextBuffer[CMAC_REMAINDER_L])); //Amount of bytes required to fill the conextBuffer to one BlockLength.
        Cpl_Prv_UpdateRemainder(CMAC_REMAINDER_L, bufferFillLen_u32 , dataPtr, (Cal_AlignType *) contextBuffer); //Filling the contextBuffer to one BlockLength
        
        /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
        rba_BCL_Mac_Cal_Update((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], data->rba_BCL_MacBlock_l,
                (uint8*) (&contextBuffer[CMAC_REMAINDER_L + 1])); //Calculating one block
                
        contextBuffer[CMAC_REMAINDER_L] = (Cal_AlignType)0; //The amount of bytes in the contextBuffer is changed to 0.
        dataPtr += bufferFillLen_u32; //The input pointer is incremented by the amount of bytes that was added to fill the contextBuffer to one BlockLength.
    }
    
    /*
     The inputLength can be way greater than one BlockLength. In this case the calculation is directly done on the memory where dataPtr shows to.
     An additional step of putting the data into the contextBuffer firstly, is unnecessary and skipped.
     In one calculation, all the input, integer dividable by the blockLength, is calculated.
    */
    if(dataLen_u32 > data->rba_BCL_MacBlock_l)
    {
        offBufferCalcLen_u32 = (dataLen_u32 -  bufferFillLen_u32);      //Amount of bytes to calculate, so just one final rest remains
        /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
        rba_BCL_Mac_Cal_Update((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], offBufferCalcLen_u32, (const uint8*) dataPtr);
        dataPtr += offBufferCalcLen_u32;
    }
    
    /*
     At the end, the contextBuffer is filled again with remainderL bytes. remainderL already holds the amount of bytes that will be added to the contextBuffer.
     If in this function-call at least one CMAC calculation took place, the contextBuffer is filled (NOT totally full) completely new. Otherwise,
     the contextBuffer already might hold a remainder. If so, the new data is added to the existing.
    */
    Cpl_Prv_UpdateRemainder(CMAC_REMAINDER_L, remainderL, dataPtr, (Cal_AlignType *) contextBuffer);

    return (returnType);
}

/**
 ***********************************************************************************************************************
 * Cpl_MacGenerateFinish
 *
 * \brief Finishes the mac generation and stores the result
 *
 * Restrictions:
 *
 * Dependencies:                Either the functions Cal_MacGenerateStart or Cal_MacGenerateUpdate has to be called before
 *
 * Resources:
 *
 * \param   const void*         cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType   contextBuffer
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

/* MISRA RULE 16.7 VIOLATION: Parameter types defined by Autosar and cannot be changed */
Cal_ReturnType Cpl_MacGenerateFinish(const void * cfgPtr, Cal_MacGenerateCtxBufType contextBuffer,
                                     uint8* resultPtr, uint32* resultLengthPtr, boolean TruncationIsAllowed)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    uint32         tagLen     = (uint32)rba_BCL_Mac_Cal_GetTagLen((rba_BCL_Mac_Cal_Ctx_ut*) (&contextBuffer[BCLCTX_POS]));

    
    /* Parameter cfgPtr is not required for the rba_BCL function */
    CPL_PARAM_UNUSED(cfgPtr);

    if( ((*resultLengthPtr < tagLen) && (TruncationIsAllowed == FALSE)))
    {
        returnType = CAL_E_SMALL_BUFFER;
    }
    else
    {
        /*
         If there is still data in the contextBuffer, a last calculation step is required.
         */
	    if ((const size_t)(contextBuffer[CMAC_REMAINDER_L]) > 0)
	    {
            /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
		    rba_BCL_Mac_Cal_Update((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], (const size_t) (contextBuffer[CMAC_REMAINDER_L]), (uint8*) (&contextBuffer[CMAC_REMAINDER_L + 1]));
	    }
        
        returnType =  rba_BCL_Ret_2_Cal_ReturnType_Prv
            (
             /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
             rba_BCL_Mac_Cal_Finish((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], (const size_t) *resultLengthPtr, resultPtr, TRUE)
            );
    }

    return (returnType);
}

/**
***********************************************************************************************************************
* Cpl_MacVerifyStart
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
 * \param   const void*         cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType   contextBuffer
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
 * \return  Cal_ReturnType      Evaluates the work-flow of the function call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/

Cal_ReturnType Cpl_MacVerifyStart(const void * cfgPtr, Cal_MacVerifyCtxBufType contextBuffer, const Cal_SymKeyType* keyPtr)
{
    rba_BCL_Ret_t   rba_BCL_Ret;
    Cal_ReturnType   returnType = CAL_E_NOT_OK;
    const Cpl_MacConfigType *data     = (const Cpl_MacConfigType *) cfgPtr;
    

    /*
    * Initialization of  the rba_BCL context buffer for a specific MAC type
    * uses the information from the Cpl_MacConfigType
    */
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
    rba_BCL_Ret = rba_BCL_Mac_Cal_Factory((rba_BCL_Mac_Cal_Ctx_ut*) &contextBuffer[BCLCTX_POS], (const rba_BCL_Cal_Id_t) data->rba_BCL_MacId);

    /* Key initialization  */
    if (rba_BCL_Ret == rba_BCL_RET_OK)
    {
        returnType =  rba_BCL_Ret_2_Cal_ReturnType_Prv
            (
                /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
                rba_BCL_Mac_Cal_SetupKey((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], (const size_t) (keyPtr->length), (const uint8*) &((*keyPtr).data[0]))
            );

        if (returnType == CAL_E_OK)
        {
            /* supply context buffer and total fixed length of message (if length is variable then 0 is used) */
            /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
            rba_BCL_Mac_Cal_Start((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], 0);
        }

        /* Set the remainder of the input stream for update function  to zero */
        contextBuffer[CMAC_REMAINDER_L] = (Cal_AlignType)0;
    }

    return (returnType);
}

/**
 ***********************************************************************************************************************
 * Cpl_MacVerifyUpdate
 *
 * \brief  After initialisation of the context buffer this function feed the Mac verification with the input data.
 *
 * Restrictions:
 *
 * Dependencies:                This function is the main calculation function.
 *                              Before calling this function the first time, the function Cal_MacVerifyStart has to be called
 *                              to initialise the context buffer of the mac verification.
 *                              The call of this function could be repeated or the function Cal_MacVerifyFinish
 *                              could be called to finish the mac verification.
 *                              The parameters cfgId and contextBuffer from the Cal_MacVerifyStart function
 *                              have to be used in the Cal_MacVerifyUpdate function.
 *
 * Resources:
 *
 * \param   const void*         cfgId
 *                              defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType   context
 *                              holds the pointer to the contextBuffer
 *                              This parameter holds the context for the calculation.
 *                              In the current version it is designed to hold:
 *                              status: ACTIVE or IDLE
 *                              calculation values for the mac verification
 *
 * \param   const uint8*        dataPtr
 *                              holds the pointer to the input data for the mac verification
 *
 * \param   uint32              dataLength
 *                              holds the length of the data in bytes
 *
 * \return  Cal_ReturnType      Evaluates the work-flow of the function call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : o.k.
 *
 ***********************************************************************************************************************
*/

Cal_ReturnType Cpl_MacVerifyUpdate(const void * cfgPtr, Cal_MacVerifyCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength)
{
    /* rba_BCL_Mac_Cal_Update has void return type so always return OK */
    Cal_ReturnType          returnType   = CAL_E_OK;
	const Cpl_MacConfigType *data        = (const Cpl_MacConfigType *) cfgPtr;
	uint32                  remainderL; //Shall hold the amount of bytes, supposed to be added to the contextBuffer
    uint32                  bufferFillLen_u32 = 0;
    uint32                  offBufferCalcLen_u32 = 0;
    uint32                  dataLen_u32 = dataLength;


    /*
     The length of the complete remainder is calculated. This is the length of the remainder that will be remaining AFTER this function call.
     Therefore the remainder length of the CURRENT remainder is taken (contextBuffer[CMAC_REMAINDER_L]) and summed with the length of the
     new input (dataLen_u32). This is now the complete length. The complete REMAINDER length is: (Complete length) % BlockLength
     */   
    remainderL = (dataLen_u32 + (const size_t)(contextBuffer[CMAC_REMAINDER_L])) % (data->rba_BCL_MacBlock_l);

    /*
     remainderL shall hold the amount of bytes that are added to the contextBuffer, at the end of this function call.
     Currently, remainderL holds the complete remainder length. Often this is similar but it also can include data,
     already added to the contextBuffer by former calls. In this case remainderL is greater than dataLen_u32 but should equal dataLen_u32.
     This is why a second step may be required to get the aimed information into remainderL (This is done in following calculation). Example:
     BlockLen = 16 bytes. Input1 = 6 bytes. Input2 = 5 bytes. The aimed remainder length is 5. Without further manipulation it would be 6 + 5 = 11.
     After the following step, remainderL correctly holds the amount of NEW bytes for the contextBuffer (in the example above: 5).
    */
    if(remainderL > dataLen_u32)
    {
        remainderL = dataLen_u32;
    }

    /*
     If dataLen_u32 is greater 0, at least one block can be calculated. Example:
     BlockLength = 16 bytes. Input 1 = 9 bytes. Input2 = 10 bytes. remainderL = 3. dataLen_u32 = 9 - 3. (9 - 3) > 0.
     Also another reason for the previous calculation (remainderL = dataLen_u32.) is seen here. Example:
     BlockLength = 16 bytes. Input 1 = 7 bytes. Input2 = 5 bytes. WITH the previous calculation remainderL = dataLen_u32.
     After the following calculation, dataLen_u32 = 0. WITHOUT the previous calculation it would be: remainderL = 12.
     dataLen_u32 = 5 - 12 = -7. And dataLen_u32 would be negative and this is NOT wanted.
    */
    dataLen_u32 -= remainderL;

    /*
     Following, one calculation step with InputLength = BlockLength is performed. This is done on the contextBuffer memory.
     Therefore, the contextBuffer is filled exactly to one BlockLength.
     */
    if(dataLen_u32 > 0)
    {
        bufferFillLen_u32 = (data->rba_BCL_MacBlock_l - (const size_t)(contextBuffer[CMAC_REMAINDER_L]));         //Amount of bytes required to fill the conextBuffer to one BlockLength.
        Cpl_Prv_UpdateRemainder(CMAC_REMAINDER_L, bufferFillLen_u32 , dataPtr, (Cal_AlignType *) contextBuffer); //Filling the contextBuffer to one BlockLength

        /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
        rba_BCL_Mac_Cal_Update((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS],  data->rba_BCL_MacBlock_l,
                (uint8*) (&contextBuffer[CMAC_REMAINDER_L + 1])); //Calculating one block
        
        contextBuffer[CMAC_REMAINDER_L] = (Cal_AlignType)0; //The amount of bytes in the contextBuffer is changed to 0.
        dataPtr += bufferFillLen_u32;                   //The input pointer is incremented by the amount of bytes that was added to fill the contextBuffer to one BlockLength.
    }
    
    /*
     The inputLength can be way greater than one BlockLength. In this case the calculation is directly done on the memory where dataPtr shows to.
     An additional step of putting the data into the contextBuffer firstly, is unnecessary and skipped.
     In one calculation, all the input, integer dividable by the blockLength, is calculated.
    */
    if(dataLen_u32 > data->rba_BCL_MacBlock_l)
    {
        offBufferCalcLen_u32 = (dataLen_u32 -  bufferFillLen_u32);      //Amount of bytes to calculate, so just one final rest remains
        /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
        rba_BCL_Mac_Cal_Update((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], offBufferCalcLen_u32, (const uint8*) dataPtr);
        dataPtr += offBufferCalcLen_u32;
    }
    
    /*
     At the end, the contextBuffer is filled again with remainderL bytes. remainderL already holds the amount of bytes that will be added to the contextBuffer.
     If in this function-call at least one CMAC calculation took place, the contextBuffer is filled (NOT totally full) completely new. Otherwise,
     the contextBuffer already might hold a remainder. If so, the new data is added to the existing.
    */
    Cpl_Prv_UpdateRemainder(CMAC_REMAINDER_L, remainderL, dataPtr, (Cal_AlignType *) contextBuffer);

    return (returnType);
}

/**
 ***********************************************************************************************************************
 * Cpl_MacVerifyFinish
 *
 * \brief Finishes the mac verification and stores the result
 *
 * Restrictions:
 *
 * Dependencies:
 * Either the functions Cal_MacVerifyStart or Cal_MacVerifyUpdate has to be called before
 *
 * Resources:
 *
 *
 * \param   const void*         cfgId
 *                              This parameter defines the Crypto primitive which is called by the abstract interface
 *
 * \param   Cal_MacCtxBufType   contextBuffer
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
 * \param Cal_VerifyResultType* resultPtr
 *                              holds a pointer to the memory location which will hold the result of the Mac
 *                              verification.
 *                              CAL_E_VER_OK    : the supplied MAC matches that calculated by the BCL
 *                              CAL_E_VER_NOT_OK: the supplied MAC does not match that calculated by the BCL
 *
 * \return  Cal_ReturnType      Evaluates the work-flow of the function call.
 *                              CAL_E_NOT_OK: An error occurred
 *                              CAL_E_OK    : The BCL call was successful (Cal_VerifyResultType contains the result)
 *                              CAL_E_SMALL_BUFFER: result buffer is to small to generate Mac
 *
 ***********************************************************************************************************************
*/

Cal_ReturnType Cpl_MacVerifyFinish(const void * cfgPtr, Cal_MacVerifyCtxBufType contextBuffer, const uint8* MacPtr, uint32 MacLength,
                                   Cal_VerifyResultType* resultPtr)
{
    rba_BCL_Ret_t rba_BCL_Return_Value;
    Cal_ReturnType returnType = CAL_E_NOT_OK;

    
    /* Parameter cfgPtr is not required for the rba_BCL function */
    CPL_PARAM_UNUSED(cfgPtr);
    
    *resultPtr = CAL_E_VER_NOT_OK;

    /*
     If there is still data in the contextBuffer, a last calculation step is required.
     */
    if ((const size_t)(contextBuffer[CMAC_REMAINDER_L]) != 0)
    {
        /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
        rba_BCL_Mac_Cal_Update((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], (const size_t) (contextBuffer[CMAC_REMAINDER_L]), (uint8*) (&contextBuffer[CMAC_REMAINDER_L + 1]));
    }

    /* MISRA RULE 11.4, 11.5 VIOLATION: Context buffer must be defined with a different type
     * (Cal_AlignType) because of Autosar restrictions and MacPtr type is defined by BCL as non-const */
    rba_BCL_Return_Value = rba_BCL_Mac_Cal_Finish((rba_BCL_Mac_Cal_Ctx_ut *) &contextBuffer[BCLCTX_POS], (size_t)MacLength, (uint8 *)MacPtr, FALSE);
    if (rba_BCL_RET_OK == rba_BCL_Return_Value)
    {
        *resultPtr = CAL_E_VER_OK;
        returnType = CAL_E_OK;
    }
    else if (rba_BCL_ERR_VERIFICATION_FAIL == rba_BCL_Return_Value)
    {
        *resultPtr = CAL_E_VER_NOT_OK;
        returnType = CAL_E_OK;
    }
    else
    {
        /* NOK statuses set as default */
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
 * AR40.5.1.0; 0     05.06.2014 SW84FE
 *   Buffered CMAC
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
