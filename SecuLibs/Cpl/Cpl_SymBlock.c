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
 * $Name______:Cpl_SymBlock$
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

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */
/**
 ***********************************************************************************************************************
 * Cpl_SymEncryptStart
 *
 * \brief
 *
 * Restrictions:
 * -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   const void*              cfgPtr
 * \param   Cal_SymEncryptBlockCtxBufType contextBuffer
 * \param   const Cal_SymKeyType*    keyPtr
 * \param   const uint8*             InitVectorPtr
 * \param   uint32                   InitVectorLength
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/

#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_SymBlockEncryptStart(const void * cfgPtr, 
                                                Cal_SymBlockEncryptCtxBufType contextBuffer,
                                                const Cal_SymKeyType* keyPtr)
{
    Cal_ReturnType           returnType = CAL_E_NOT_OK;
    const Cpl_SymBlockConfigType *data  = (const Cpl_SymBlockConfigType *) cfgPtr;   

    /* Check the key length */
    if ((keyPtr->length) == (Cal_AlignType) data->rba_BCL_SymKey_l)
    {
        /* 
        Initialisation of th key schedule:
        the second parameter of the function rba_BCL_Blkc_Aes128v21_KeySchedule holds the primitive key : 16 bytes
        the first parameter is used for storing the result of the key refactoring: 44 bytes
        */
        /* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
        rba_BCL_Blkc_Aes128v21_KeySchedule((rba_BCL_Blkc_Aes128v21_Ctx_st*) &contextBuffer[BCLCTX_POS], (const uint8*) &((*keyPtr).data[0]));        
                                        
        returnType = CAL_E_OK;
        
    }
    return (returnType);
}
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_SymEncryptUpdate
 *
 * \brief
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   const void*              cfgPtr
 * \param   Cal_SymEncryptBlockCtxBufType contextBuffer
 * \param   const uint8*             plainTextPtr
 * \param   uint32                   plainTextLength
 * \param   uint8*                   cipherTextPtr
 * \param   uint32*                  cipherTextLengthPtr
 * \return  Cpl_ReturnType
 *
 ***********************************************************************************************************************
*/
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_SymBlockEncryptUpdate(const void * cfgPtr, 
                                                      Cal_SymBlockEncryptCtxBufType contextBuffer,
                                                      const uint8* plainTextPtr, uint32 plainTextLength, 
                                                      uint8* cipherTextPtr, uint32* cipherTextLengthPtr)
{
    Cal_ReturnType         returnType  = CAL_E_NOT_OK;
    const Cpl_SymBlockConfigType *data = (const Cpl_SymBlockConfigType *) cfgPtr;
    uint32                        i;

    if (plainTextLength > (*cipherTextLengthPtr))
    {
        returnType = CAL_E_SMALL_BUFFER;
    }
    else
    {   
        *cipherTextLengthPtr = 0;
        for (i = 0; i < (plainTextLength / data->rba_BCL_SymBlock_l); i++)
        {
            /* Encryption */
            /* MISRA RULE 11.4, 11.5 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
            rba_BCL_Blkc_Aes128v21_Encrypt(((rba_BCL_Blkc_Aes128v21_Ctx_st*) &contextBuffer[BCLCTX_POS]), &plainTextPtr[i * data->rba_BCL_SymBlock_l], 
                                       &cipherTextPtr[i * data->rba_BCL_SymBlock_l]);
        
            
        }
        *cipherTextLengthPtr = (*cipherTextLengthPtr) + (i * data->rba_BCL_SymBlock_l);

        /* decryption is finished */
        returnType = CAL_E_OK;
    }            
    return (returnType);
}
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_SymEncryptFinish
 *
 * \brief
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   - 
 *
 * Resources:
 *   -
 * Remarks: 
 * - status of the Cal Context buffer is handeled in the calling Cal funtion!
 *
 * \param   const void*              cfgPtr
 * \param   Cal_SymEncryptBlockCtxBufType contextBuffer
 * \param   uint8*                   cipherTextPtr
 * \param   uint32*                  cipherTextLengthPtr
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/

#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

/* MISRA RULE 16.7 VIOLATION: functional interface (including arguments) are explicitly defined in Autosar */
Cal_ReturnType Cpl_SymBlockEncryptFinish(const void * cfgPtr, 
                                                     Cal_SymBlockEncryptCtxBufType contextBuffer)
{
    /* Parameters cfgPtr and contextBuffer are not required for the selection of the hash function */
    CPL_PARAM_UNUSED(cfgPtr);
    CPL_PARAM_UNUSED(contextBuffer);

    
    /* Nothing to do, check for valid config is in Cal_SymBlock.c */
    return (CAL_E_OK);
}
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_SymDecryptStart
 *
 * \brief
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   const void* cfgPtr
 * \param   Cal_SymDecryptBlockCtxBufType contextBuffer
 * \param   const Cal_SymKeyType* keyPtr
 * \param   const uint8* InitVectorPtr*
 * \param   uint32 InitVectorLength
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_SymBlockDecryptStart(const void * cfgPtr, 
                                                Cal_SymBlockDecryptCtxBufType contextBuffer, 
                                                const Cal_SymKeyType* keyPtr)
{
    Cal_ReturnType           returnType = CAL_E_NOT_OK;
    const Cpl_SymBlockConfigType *data        = (const Cpl_SymBlockConfigType *) cfgPtr;
    
    /* Check the key length */
    if ((keyPtr->length) == (Cal_AlignType) data->rba_BCL_SymKey_l)
    {
        /* 
        Initialisation of th key schedule:
        the second parameter of the function rba_BCL_Blkc_Aes128v21_KeySchedule holds the primitive key : 16 bytes
        the first parameter is used for storing the result of the key refactoring: 44 bytes
        */
        /* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
        rba_BCL_Blkc_Aes128v21_KeySchedule(((rba_BCL_Blkc_Aes128v21_Ctx_st*) &contextBuffer[BCLCTX_POS]), (const uint8*) &((*keyPtr).data[0]));
                                
        returnType = CAL_E_OK;
    
    }
    
    return (returnType);
}
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_SymDecryptUpdate
 *
 * \brief
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   const void* cfgPtr
 * \param   Cal_SymDecryptBlockCtxBufType contextBuffer
 * \param   const uint8* cipherTextPtr
 * \param   uint32 cipherTextLength
 * \param   uint8* plainTextPtr
 * \param   uint32* plainTextLengthPtr
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_SymBlockDecryptUpdate(const void * cfgPtr, Cal_SymBlockDecryptCtxBufType contextBuffer,
                                                const uint8* cipherTextPtr, uint32 cipherTextLength,
                                                uint8* plainTextPtr, uint32* plainTextLengthPtr)
{
    Cal_ReturnType         returnType = CAL_E_NOT_OK;
    const Cpl_SymBlockConfigType *data      = (const Cpl_SymBlockConfigType *) cfgPtr;
    uint32                i;

            
    if (cipherTextLength > (*plainTextLengthPtr))
    {
        returnType = CAL_E_SMALL_BUFFER;
    }
    else
    {   
        *plainTextLengthPtr = 0;
        for (i = 0; i < (cipherTextLength / data->rba_BCL_SymBlock_l); i++)
        {
            /* Encryption */
            /* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
            rba_BCL_Blkc_Aes128v21_Decrypt(((rba_BCL_Blkc_Aes128v21_Ctx_st*) &contextBuffer[BCLCTX_POS]), &cipherTextPtr[i * data->rba_BCL_SymBlock_l], 
                                    &plainTextPtr[i * data->rba_BCL_SymBlock_l]);
        }
        *plainTextLengthPtr = (*plainTextLengthPtr) + (i * data->rba_BCL_SymBlock_l);
        /* decryption is finished */
        returnType = CAL_E_OK;
    }     
    return (returnType);
}
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_SymDecryptFinish
 *
 * \brief
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   const void* cfgPtr
 * \param   Cal_SymDecryptBlockCtxBufType contextBuffer
 * \param   uint8* plainTextPtr
 * \param   uint32* plainTextLengthPtr
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

/* MISRA RULE 16.7 VIOLATION: functional interface (including arguments) are explicitly defined in Autosar */
Cal_ReturnType Cpl_SymBlockDecryptFinish(const void * cfgPtr, Cal_SymBlockDecryptCtxBufType contextBuffer)
{
    /* Parameters cfgPtr and contextBuffer are not required for the selection of the hash function */
    CPL_PARAM_UNUSED(cfgPtr);
    CPL_PARAM_UNUSED(contextBuffer);
    
    /* Nothing to do, check for valid config is in Cal_SymBlock.c */
    return (CAL_E_OK);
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
 *   Adaptation to new rba_BCL for Cpl release AR40.6.0.0.
 *   Also datatypes in Update function are changed for SymBlock.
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
 *   Cryptographic primitive library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
