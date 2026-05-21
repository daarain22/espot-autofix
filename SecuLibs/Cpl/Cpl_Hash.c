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
 * $Name______:Cpl_Hash$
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
 * Cpl_HashStart
 *
 * \brief  Initializes the context of the Sha1:
 * - initialises the values of the 5 calculation variables
 * -  sets the length parameter to zero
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
 * \param   Cal_ConfigIdType    cfgId
 * \param   Cal_HashCtxBufType  contextBuffer
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_HashStart(const void * cfgPtr, Cal_HashCtxBufType contextBuffer)
{
    Cal_ReturnType   returnType = CAL_E_NOT_OK;


    /* convert the return type from the rba_BLC function into the return type from the Cal function */
    returnType = rba_BCL_Ret_2_Cal_ReturnType_Prv
                 (
                    /*
                    * Initialize the context buffer for specific hash function
                    * uses the information from the Cpl_HashConfigType, here the component
                    * rba_BCL_HashId, describing the BCL identifier for the corresponent hash funtion
                    */

					/* MISRA RULE 11.5, 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
                    rba_BCL_Hash_Cal_Factory( (rba_BCL_Hash_Cal_Ctx_ut*) (&contextBuffer[BCLCTX_POS]), (const rba_BCL_Cal_Id_t)(((const Cpl_HashConfigType *) cfgPtr)->rba_BCL_HashId))
                 );

    if (returnType == CAL_E_OK)
    {
        /* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
        rba_BCL_Hash_Cal_Start((rba_BCL_Hash_Cal_Ctx_ut*) (&contextBuffer[BCLCTX_POS]));
    }

    return (returnType);
}
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_HashUpdate
 *
 * \brief  Updates the Calculation:
 *
 * Restrictions:
 *
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   Cal_ConfigIdType    cfgId
 * \param   Cal_HashCtxBufType  contextBuffer
 * \param   const uint8 * dataPtr
 * \param   uint32 dataLength
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_HashUpdate(const void* cfgPtr, Cal_HashCtxBufType contextBuffer,
                                           const uint8* const dataPtr, uint32 dataLength)
{
    Cal_ReturnType  returnType = CAL_E_NOT_OK;

    /* Parameter cfgPtr is not required for the selection of the hash function */
    CPL_PARAM_UNUSED(cfgPtr);

    /* abstract hash function */
    /* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
	rba_BCL_Hash_Cal_Update( (rba_BCL_Hash_Cal_Ctx_ut*) (&contextBuffer[BCLCTX_POS]), dataLength, &dataPtr[0]);

    /* hash calculation is finished */
    returnType = CAL_E_OK;

    return (returnType);
}
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 ***********************************************************************************************************************
 * Cpl_HashFinish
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
 * \param   Cal_ConfigIdType      cfgId
 * \param   Cal_HashCtxBufType  contextBuffer
 * \param   uint8 *             resultPtr
 * \param   uint32 *            resultLengthPtr
 * \param   boolean             TruncationIsAllowed
 * \return  Cal_ReturnType
 *
 ***********************************************************************************************************************
*/
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

Cal_ReturnType Cpl_HashFinish(const void* cfgPtr, Cal_HashCtxBufType contextBuffer,
                                           uint8* const resultPtr, uint32* const resultLengthPtr,
                                           boolean TruncationIsAllowed)
{
    Cal_ReturnType returnType = CAL_E_NOT_OK;


    /* Declaration of local variable for Hash update */
    rba_BCL_Ret_t  Bcl_Return;
	/* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
    uint32     digestLen = (uint32) rba_BCL_Hash_Cal_GetDigestLen((rba_BCL_Hash_Cal_Ctx_ut*) (&contextBuffer[BCLCTX_POS]));


    /* Parameter cfgPtr is not required for the selection of the hash function */
    CPL_PARAM_UNUSED(cfgPtr);


    if( ((*resultLengthPtr < digestLen) && (TruncationIsAllowed == FALSE)))
    {
        returnType = CAL_E_SMALL_BUFFER;
    }
    else
    {
        /* correct the size to the length of the hash digest */
        if( *resultLengthPtr > digestLen)
        {
            *resultLengthPtr = digestLen;
        }
        /* Calculate the final result of the hash function */
		/* MISRA RULE 11.4 VIOLATION: Cpl layer is hardware specific, linked interfaces have identical memory layout */
        Bcl_Return =  rba_BCL_Hash_Cal_Finish( (rba_BCL_Hash_Cal_Ctx_ut*) (&contextBuffer[BCLCTX_POS]), (const size_t) *resultLengthPtr, resultPtr);

        if (Bcl_Return == rba_BCL_RET_OK )
        {

            returnType = CAL_E_OK;
        }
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
 * AR40.2.0.0; 1     13.06.2013 BRH4ABT
 *   Git BASD consulidation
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
