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
 * $Name______:Cpl_Sym$
 * $Variant___:AR40.3.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CPL_SYM_H
#define CPL_SYM_H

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

extern Cal_ReturnType Cpl_SymEncryptStart(const void * cfgPtr, Cal_SymEncryptCtxBufType contextBuffer,
                                                const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr,
                                                uint32 InitVectorLength);
extern Cal_ReturnType Cpl_SymEncryptUpdate(const void * cfgPtr, Cal_SymEncryptCtxBufType contextBuffer,
                                                 const uint8* plainTextPtr, uint32 plainTextLength,
                                                 uint8* cipherTextPtr, uint32* cipherTextLengthPtr);
extern Cal_ReturnType Cpl_SymEncryptFinish(const void * cfgPtr, Cal_SymEncryptCtxBufType contextBuffer,
                                                 uint8* cipherTextPtr,uint32* cipherTextLengthPtr);
extern Cal_ReturnType Cpl_SymDecryptStart(const void * cfgPtr, Cal_SymDecryptCtxBufType contextBuffer,
                                                const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr,
                                                uint32 InitVectorLength);
extern Cal_ReturnType Cpl_SymDecryptUpdate(const void * cfgPtr, Cal_SymDecryptCtxBufType contextBuffer,
                                                 const uint8* cipherTextPtr, uint32 cipherTextLength,
                                                 uint8* plainTextPtr, uint32* plainTextLengthPtr);
extern Cal_ReturnType Cpl_SymDecryptFinish(const void * cfgPtr, Cal_SymDecryptCtxBufType contextBuffer,
                                                 uint8* plainTextPtr, uint32* plainTextLengthPtr);

#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/* CPL_SYM_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
 * 
 * AR40.1.0.0; 0     18.06.2012 SW84FE
 *   Cryptographic Primitive Library, API:
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cpl_Sym$
 **********************************************************************************************************************
</BASDKey>*/
