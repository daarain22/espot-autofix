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
 * $Name______:Cal_Sym$
 * $Variant___:AR40.3.1.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CAL_SYM_H
#define CAL_SYM_H
/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
    /*
     **********************************************************************************************************************
     * Includes: Required includes are done via the sequence in the mmosudle header private symmetric block cipher l.h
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
#define CAL_START_SEC_CODE
#include "Cal_MemMap.h" 
extern Cal_ReturnType Cal_SymEncryptStart(Cal_ConfigIdType cfgId, Cal_SymEncryptCtxBufType contextBuffer,
                                        const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr,
                                        uint32 InitVectorLength);

extern Cal_ReturnType Cal_SymEncryptUpdate(Cal_ConfigIdType cfgId, Cal_SymEncryptCtxBufType contextBuffer,
                                    const uint8* plainTextPtr, uint32 plainTextLength, uint8* cipherTextPtr,
                                    uint32* cipherTextLengthPtr);
                                    
extern Cal_ReturnType Cal_SymEncryptFinish( Cal_ConfigIdType cfgId, Cal_SymEncryptCtxBufType contextBuffer,
                                     uint8* cipherTextPtr,uint32* cipherTextLengthPtr);
                                     
extern Cal_ReturnType Cal_SymDecryptStart(Cal_ConfigIdType cfgId, Cal_SymDecryptCtxBufType contextBuffer,
                                        const Cal_SymKeyType* keyPtr, const uint8* InitVectorPtr,
                                        uint32 InitVectorLength);
                                        
extern Cal_ReturnType Cal_SymDecryptUpdate(Cal_ConfigIdType cfgId, Cal_SymDecryptCtxBufType contextBuffer,
                                    const uint8* cipherTextPtr, uint32 cipherTextLength, uint8* plainTextPtr,
                                    uint32* plainTextLengthPtr);
                                    
extern Cal_ReturnType Cal_SymDecryptFinish(Cal_ConfigIdType cfgId, Cal_SymDecryptCtxBufType contextBuffer,
                                    uint8* plainTextPtr, uint32* plainTextLengthPtr);

#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"

/* CAL_SYM_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.3.1.0; 1     04.10.2013 WWA2ABT
*   corrections for comments, syntax and warnings
* 
* AR40.3.1.0; 0     08.08.2013 BRH4ABT
*   Added specific MemMaps.
*   Changed Header-Structure like it is required.
* 
* AR40.1.1.0; 1     22.08.2012 SW84FE
*   editorial correction
* 
* AR40.1.1.0; 0     22.08.2012 SW84FE
*   correction of buffer type in extern declaration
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
* End of header file: $Name______:Cal_Sym$
**********************************************************************************************************************
</BASDKey>*/
