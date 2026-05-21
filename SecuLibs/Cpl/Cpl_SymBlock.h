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
 * $Name______:Cpl_SymBlock$
 * $Variant___:AR40.3.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CPL_SYMBLOCK_H
#define CPL_SYMBLOCK_H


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
#define CPL_START_SEC_CODE
#include "Cpl_MemMap.h"
extern Cal_ReturnType Cpl_SymBlockEncryptStart(const void * cfgPtr, 
                                                     Cal_SymBlockEncryptCtxBufType contextBuffer,
                                                     const Cal_SymKeyType* keyPtr);
                                                     
extern Cal_ReturnType Cpl_SymBlockEncryptUpdate(const void * cfgPtr, 
                                                      Cal_SymBlockEncryptCtxBufType contextBuffer,
                                                      const uint8* plainTextPtr, uint32 plainTextLength,
                                                      uint8* cipherTextPtr, uint32* cipherTextLengthPtr);
                                                      
extern Cal_ReturnType Cpl_SymBlockEncryptFinish(const void * cfgPtr, 
                                                      Cal_SymBlockEncryptCtxBufType contextBuffer);

extern Cal_ReturnType Cpl_SymBlockDecryptStart(const void * cfgPtr, 
                                                     Cal_SymBlockDecryptCtxBufType contextBuffer,
                                                     const Cal_SymKeyType* keyPtr);
                                                     
extern Cal_ReturnType Cpl_SymBlockDecryptUpdate(const void * cfgPtr, 
                                                      Cal_SymBlockDecryptCtxBufType contextBuffer,
                                                      const uint8* cipherTextPtr, uint32 cipherTextLength,
                                                      uint8* plainTextPtr, uint32* plainTextLengthPtr);
                                                      
extern Cal_ReturnType Cpl_SymBlockDecryptFinish(const void * cfgPtr, 
                                                      Cal_SymBlockDecryptCtxBufType contextBuffer);
#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/* CPL_SYMBLOCK_H */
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
 *   Cryptographic Primitive Library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cpl_SymBlock$
 **********************************************************************************************************************
</BASDKey>*/
