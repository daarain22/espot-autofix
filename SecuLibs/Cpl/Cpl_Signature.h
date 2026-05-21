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
 * $Class_____:H$
 * $Name______:Cpl_Signature$
 * $Variant___:AR40.4.1.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CPL_SIGNATURE_H
#define CPL_SIGNATURE_H

/**
 * \rba_comp SecuLibs
 * \defgroup CPL  Cryptographic Primitive Library
 * \ingroup SecuLibs
 * @{
 */


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_BCL_Hash_calhash.h"
#include "rba_BCL_Pkc_calpkc_Priv.h"
#include "Cpl_Signature_Prv.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

extern Cal_ReturnType Cpl_SignatureGenerateStart(
        const void * cfgPtr,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        const Cal_AsymPrivateKeyType* keyPtr);

extern Cal_ReturnType Cpl_SignatureGenerateUpdate(
        const void * cfgPtr,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        const uint8* dataPtr,
        uint32 dataLength,
        uint8* cplState);

extern Cal_ReturnType Cpl_SignatureGenerateFinish(
        const void * cfgPtr,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        uint8* resultPtr,
        uint32* resultLengthPtr);

extern Cal_ReturnType Cpl_SignatureVerifyStart(
        const void * cfgPtr, 
		Cal_SignatureVerifyCtxBufType contextBuffer,
		const Cal_AsymPublicKeyType* keyPtr);
		
extern Cal_ReturnType Cpl_SignatureVerifyUpdate(
        const void * cfgPtr,
		Cal_SignatureVerifyCtxBufType contextBuffer,
		const uint8* dataPtr,
		uint32 dataLength,
		uint8* cplState);
		
extern Cal_ReturnType Cpl_SignatureVerifyFinish(
        const void * cfgPtr,
		Cal_SignatureVerifyCtxBufType contextBuffer,
		const uint8* signaturePtr,
        uint32 signatureLength,
		Cal_VerifyResultType* resultPtr);

#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/**
 * @}
 */

/* CPL_SIGNATURE_H */
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.4.1.0; 1     28.02.2014 SSL2ABT
 *   fixes after review
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cpl_Signature$
 **********************************************************************************************************************
</BASDKey>*/
