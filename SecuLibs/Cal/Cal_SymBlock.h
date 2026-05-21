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
 * $Namespace_:\Comp\Cal$
 * $Class_____:H$
 * $Name______:Cal_SymBlock$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/



#ifndef CAL_SYMBLOCK_H
#define CAL_SYMBLOCK_H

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


 /* are declared in Cal_Types.h as they are needed for the declaration of the Cpl functions AND
        the Cpl functions are needed for the definition of the Cal functions
        to avoid a circular redefinition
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
extern Cal_ReturnType Cal_SymBlockEncryptStart(Cal_ConfigIdType cfgId, Cal_SymBlockEncryptCtxBufType contextBuffer,
                                          const Cal_SymKeyType* keyPtr);
extern Cal_ReturnType Cal_SymBlockEncryptUpdate(Cal_ConfigIdType cfgId, Cal_SymBlockEncryptCtxBufType contextBuffer,
                                           const uint8* plainTextPtr, uint32 plainTextLength, uint8* cipherTextPtr,
                                           uint32* cipherTextLengthPtr);
extern Cal_ReturnType Cal_SymBlockEncryptFinish(Cal_ConfigIdType cfgId, Cal_SymBlockEncryptCtxBufType contextBuffer);
extern Cal_ReturnType Cal_SymBlockDecryptStart(Cal_ConfigIdType cfgId, Cal_SymBlockDecryptCtxBufType contextBuffer,
                                          const Cal_SymKeyType* keyPtr);
extern Cal_ReturnType Cal_SymBlockDecryptUpdate(Cal_ConfigIdType cfgId, Cal_SymBlockDecryptCtxBufType contextBuffer,
                                           const uint8* cipherTextPtr, uint32 cipherTextLength, uint8* plainTextPtr,
                                           uint32* plainTextLengthPtr);
extern Cal_ReturnType Cal_SymBlockDecryptFinish(Cal_ConfigIdType cfgId, Cal_SymBlockDecryptCtxBufType contextBuffer);
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/* CAL_SYMBLOCK_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
 * 
 * AR40.1.0.0; 0     18.06.2012 SW84FE
 *   Cryptographic abstraction library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cal_SymBlock$
 **********************************************************************************************************************
</BASDKey>*/
