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
 * $Name______:Cpl_Hash$
 * $Variant___:AR40.3.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CPL_HASH_H
#define CPL_HASH_H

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

extern Cal_ReturnType Cpl_HashStart (const void * cfgPtr, Cal_HashCtxBufType contextBuffer);

extern Cal_ReturnType Cpl_HashUpdate(const void * cfgPtr, Cal_HashCtxBufType contextBuffer,
                                           const uint8* const dataPtr, uint32 dataLength);

extern Cal_ReturnType Cpl_HashFinish(const void * cfgPtr, Cal_HashCtxBufType contextBuffer,
                                           uint8* const resultPtr, uint32* const resultLengthPtr,
                                           boolean TruncationIsAllowed);

#define CPL_STOP_SEC_CODE
#include "Cpl_MemMap.h"

/* CPL_HASH_H */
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
 *   Cryptographic primitive library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cpl_Hash$
 **********************************************************************************************************************
</BASDKey>*/
