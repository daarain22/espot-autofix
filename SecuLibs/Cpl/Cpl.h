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
 * $Name______:Cpl$
 * $Variant___:AR40.5.1.0$
 * $Revision__:3$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CPL_H
#define CPL_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

/* Library of Cryptographic Primitives Bcl */
#include "rba_BCL.h"

/* Data types of abstract and publich Cal interfaces */
#include "Cal_Types.h"

/* Data types of  private general Cpl interfaces and general functions for conversion from Bcl to Cal  datatypes */
#include "Cpl_Types.h"

/* Data types of private hash Cpl interfaces and  functions for conversion from Bcl to Cal  hash datatypes */
#include "Cpl_Hash.h"

/* Data types of private symmetric block cipher Cpl interfaces and  functions for conversion from Bcl to Cal  private symmetric block cipher  datatypes */
#include "Cpl_SymBlock.h"

/* Data types of private symmetric block cipher Cpl interfaces and  functions for conversion from Bcl to Cal  private symmetric block cipher  datatypes */
#include "Cpl_Sym.h"

/* Data types of private Cpl interfaces and functions for conversion from Bcl to
 * Cal datatypes for NIST's CMAC, as defined in "SP800-38B: The CMAC mode for
 * Authentication.", National Institute of Standards and Technology, 2005 */
#include "Cpl_Mac.h"

/* Data types of signature verification and generation Cpl interfaces and functions for conversion from Bcl to Cal signature datatypes */
#include "Cpl_Signature.h"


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
#define CPL_START_SEC_CONST_32
#include "Cpl_MemMap.h"
extern const Cpl_HashConfigType        Cpl_Hash_2_rbaBCL[CPL_HASH_CONFIGS];
extern const Cpl_SymBlockConfigType    Cpl_SymBlock_2_rbaBCL[CPL_SYMBLOCK_CONFIGS];
extern const Cpl_SymConfigType         Cpl_Sym_2_rbaBCL[CPL_SYM_CONFIGS];
extern const Cpl_MacConfigType         Cpl_Mac_2_rbaBCL[CPL_MAC_CONFIGS];
extern const Cpl_SignatureConfigType   Cpl_Sig_2_rbaBCL[CPL_SIGNATURE_CONFIGS];
#define CPL_STOP_SEC_CONST_32
#include "Cpl_MemMap.h"

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
*/
LOCAL_INLINE void Cpl_Prv_UpdateRemainder(uint32 posRemainderL, uint32 dataLen, const uint8 * dataPtr, Cal_AlignType * contextBuffer);

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
*/

/**
 ***********************************************************************************************************************
 * Cpl_Prv_UpdateRemainder
 *
 * \brief Fills the context buffer
 *
 * Restrictions:
 *
 * Dependencies:                
 *
 * Resources:
 *
 * \param   uint32              posRemainderL
 *                              Holds the position in the context-buffer.
 *
 * \param   uint32              dataLen
 *                              Holds the number of bytes that should be added to the context buffer
 *
 * \param   uint8*              dataPtr
 *                              holds a pointer to the data that should be put to the context buffer
 *
 * \param   Cal_AlignType*      contextBuffer
 *                              holds a pointer to the context buffer that should be filled
 *
 * \return  Cal_ReturnType      void
 *
 ***********************************************************************************************************************
*/
LOCAL_INLINE void Cpl_Prv_UpdateRemainder(uint32 posRemainderL, uint32 dataLen, const uint8 * dataPtr, Cal_AlignType * contextBuffer)
{
    uint32              dataLength_u32 = dataLen;
    uint8*              remainderPtr;
	
	
	/* Set the pointer to the start of the remainder buffer */
    /* MISRA RULE 11.4 VIOLATION: Context buffer must be defined with a different type (Cal_AlignType) because of Autosar restrictions */
	remainderPtr = (uint8*) (&(contextBuffer[posRemainderL + 1]));
	
	/* Set the pointer to the first empty buffer element */
	remainderPtr +=  (const size_t)contextBuffer[posRemainderL];
	
	/* Fill the Remainder */
	while (dataLength_u32 > 0)
	{
        /* Fill the Remainder */
		*remainderPtr = *dataPtr;
		
		/* increase the position of the remainder element */
		remainderPtr++;
		
		/* increase the position of the data pointer */
		dataPtr++;
		
		/* decrease the amount of the resting data */
		dataLength_u32--;
	}
    
    /* update the remainder length */
    contextBuffer[posRemainderL] += dataLen;	
}



/* CPL_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.1.0; 3     17.09.2014 BRH4ABT
 *   Fix of findings of Review14_2815_Cpl_SRC_AR40_5_1_0_0
 * 
 * AR40.5.1.0; 2     15.08.2014 BRH4ABT
 *   Improved prototype
 * 
 * AR40.5.1.0; 1     06.06.2014 SW84FE
 *   correction for compilation ability
 * 
 * AR40.5.1.0; 0     27.05.2014 SW84FE
 *   Prototype implemantation for buffered CMAC
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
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
 * AR40.1.0.0; 0     18.06.2012 SW84FE
 *   Cryptographic primitive library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cpl$
 **********************************************************************************************************************
</BASDKey>*/
