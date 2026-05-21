/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014 All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Cal$
 * $Class_____:H$
 * $Name______:Cal_Signature$
 * $Variant___:AR40.4.1.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CAL_SIGNATURE_H
#define CAL_SIGNATURE_H

/**
 * \rba_comp SecuLibs
 * \defgroup CAL Crypto Abstraction Library
 * \ingroup SecuLibs
 * @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Cal_Types.h"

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
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"

extern Cal_ReturnType Cal_SignatureGenerateStart(
        Cal_ConfigIdType cfgId,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        const Cal_AsymPrivateKeyType* keyPtr);

extern Cal_ReturnType Cal_SignatureGenerateUpdate(
        Cal_ConfigIdType cfgId,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        const uint8* dataPtr,
        uint32 dataLength);

extern Cal_ReturnType Cal_SignatureGenerateFinish(
        Cal_ConfigIdType cfgId,
        Cal_SignatureGenerateCtxBufType contextBuffer,
        uint8* resultPtr,
        uint32* resultLengthPtr);

extern Cal_ReturnType Cal_SignatureVerifyStart(
        Cal_ConfigIdType cfgId,
		Cal_SignatureVerifyCtxBufType contextBuffer,
		const Cal_AsymPublicKeyType* keyPtr);
		
extern Cal_ReturnType Cal_SignatureVerifyUpdate(
        Cal_ConfigIdType cfgId,
		Cal_SignatureVerifyCtxBufType contextBuffer,
		const uint8* dataPtr,
		uint32 dataLength);
		
extern Cal_ReturnType Cal_SignatureVerifyFinish(
        Cal_ConfigIdType cfgId,
		Cal_SignatureVerifyCtxBufType contextBuffer,
		const uint8* signaturePtr,
        uint32 signatureLength,
		Cal_VerifyResultType* resultPtr);

#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/**
 * @}
 */

/* CAL_SIGNATURE_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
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
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cal_Signature$
 **********************************************************************************************************************
</BASDKey>*/
