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
 * $Namespace_:\Comp\Cpl$
 * $Class_____:H$
 * $Name______:Cpl_Mac$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/



#ifndef CPL_MAC_H
#define CPL_MAC_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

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

    /*
     **********************************************************************************************************************

    Prototypes for Cpl routines
    These routines are for exclusive use of Cal routines (Private interfaces)
    The interfaces of these routines should not be exported!

     **********************************************************************************************************************
     */ 

#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"

extern Cal_ReturnType Cpl_MacGenerateStart(const void * cfgPtr, Cal_MacGenerateCtxBufType contextBuffer, const Cal_SymKeyType* keyPtr);
extern Cal_ReturnType Cpl_MacGenerateUpdate(const void * cfgPtr, Cal_MacGenerateCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength);
extern Cal_ReturnType Cpl_MacGenerateFinish(const void * cfgPtr, Cal_MacGenerateCtxBufType contextBuffer, uint8* resultPtr, uint32* resultLengthPtr, boolean TruncationIsAllowed);
extern Cal_ReturnType Cpl_MacVerifyStart(const void * cfgPtr, Cal_MacVerifyCtxBufType contextBuffer, const Cal_SymKeyType* keyPtr);
extern Cal_ReturnType Cpl_MacVerifyUpdate(const void * cfgPtr, Cal_MacVerifyCtxBufType contextBuffer, const uint8* dataPtr, uint32 dataLength);
extern Cal_ReturnType Cpl_MacVerifyFinish(const void * cfgPtr, Cal_MacVerifyCtxBufType contextBuffer, const uint8* MacPtr, uint32 MacLength,
                                          Cal_VerifyResultType* resultPtr);

#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/* CPL_MAC_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   MAC interface as described in the Autosar Specification of Crypto 
 *   Abstraction Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cpl_Mac$
 **********************************************************************************************************************
</BASDKey>*/
