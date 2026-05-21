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
 * $Name______:Cal_Hash$
 * $Variant___:AR40.3.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/



#ifndef CAL_HASH_H
#define CAL_HASH_H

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
extern Cal_ReturnType Cal_HashStart (Cal_ConfigIdType cfgId, Cal_HashCtxBufType contextBuffer);
extern Cal_ReturnType Cal_HashUpdate(Cal_ConfigIdType cfgId, Cal_HashCtxBufType contextBuffer,
                                     const uint8 * const dataPtr, uint32 dataLength);
extern Cal_ReturnType Cal_HashFinish(Cal_ConfigIdType cfgId, Cal_HashCtxBufType contextBuffer, uint8 * const resultPtr,
                                     uint32 * const resultLengthPtr, boolean TruncationIsAllowed);

#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/* CAL_HASH_H */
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
 *   Cryptographic abstraction library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cal_Hash$
 **********************************************************************************************************************
</BASDKey>*/
