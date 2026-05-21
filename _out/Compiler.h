/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
</BASDKey>*/


/* COMPILER047: */
#ifndef COMPILER_H
#define COMPILER_H

/*
 **********************************************************************************************************************
 * Based on AUTOSAR_SWS_CompilerAbstraction.pdf; Document Version 3.2.0; AR4.0; Rev 3
 **********************************************************************************************************************
 */

/* COMPILER052 */
#include "Compiler_Cfg.h"

/*
 **********************************************************************************************************************
 * Types and Defines
 **********************************************************************************************************************
 */

/* COMPILER043: */
#define COMPILER_VENDOR_ID 6
#define COMPILER_MODULE_ID 198
#define COMPILER_SW_MAJOR_VERSION 3
#define COMPILER_SW_MINOR_VERSION 1
#define COMPILER_SW_PATCH_VERSION 0
#define COMPILER_AR_RELEASE_MAJOR_VERSION 4
#define COMPILER_AR_RELEASE_MINOR_VERSION 0
#define COMPILER_AR_RELEASE_REVISION_VERSION 3

/*
 **********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************
 */

/* COMPILER046: Memory class AUTOMATIC is provided as empty definition for local declarations                        */
#define AUTOMATIC

/* COMPILER059: This memory class shall be used within type definitions, where no memory qualifier can be specified  */
#define TYPEDEF

/* COMPILER051: Definition of NULL pointer                                                                           */
#ifndef NULL_PTR
 #define NULL_PTR  ((void *)0)
#endif

/* COMPILER057: Inline keyword                                                                                       */
#define INLINE  inline

/* COMPILER060: Local inline keyword                                                                                 */
#define LOCAL_INLINE   static inline __attribute__ ((always_inline))

/*
 **********************************************************************************************************************
 * Macros for Functions
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * COMPILER001: Macro for declaration and definition of functions.
 *
 * \param       rettype:  Return type of the function
 * \param       memclass: Classification of the function itself
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define FUNC(rettype, memclass)  rettype

/**
 **********************************************************************************************************************
 * COMPILER061: Macro for declaration and definition of functions returning a pointer to a constant.
 *
 * \param       rettype:   Return type of the function
 * \param       ptrclass:  Defines the classification of the pointer's distance
 * \param       memclass:  Classification of the function itself
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define FUNC_P2CONST(rettype, ptrclass, memclass)  const rettype *

/**
 **********************************************************************************************************************
 * COMPILER063: Macro for declaration and definition of functions returning a pointer to a variable.
 *
 * \param       rettype:   Return type of the function
 * \param       ptrclass:  Defines the classification of the pointer's distance
 * \param       memclass:  Classification of the function itself
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define FUNC_P2VAR(rettype, ptrclass, memclass)  rettype *

/*
 **********************************************************************************************************************
 * Macros for Pointers
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * COMPILER006: Macro for Declaration and definition of pointers in RAM, pointing to Variables.
 *
 * \param       ptrtype:  Type of the referenced variable
 * \param       memclass: Classification of the pointer's variable itself
 * \param       ptrclass: Defines the classification of the pointer's distance
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define P2VAR(ptrtype, memclass, ptrclass)  ptrtype *

/**
 **********************************************************************************************************************
 * COMPILER013: Macro for Declaration and definition of pointers in RAM, pointing to Constants.
 *
 * \param       ptrtype:  Type of the referenced constant
 * \param       memclass: Classification of the pointer's variable itself
 * \param       ptrclass: Defines the classification of the pointer's distance
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define P2CONST(ptrtype, memclass, ptrclass)  const ptrtype *

/**
 **********************************************************************************************************************
 * COMPILER031: Macro for Declaration and definition of constant pointers accessing variables.
 *
 * \param       ptrtype:  Type of the referenced variable
 * \param       memclass: Classification of the pointer's constant itself
 * \param       ptrclass: Defines the classification of the pointer's distance
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define CONSTP2VAR(ptrtype, memclass, ptrclass)  ptrtype * const

/**
 **********************************************************************************************************************
 * COMPILER032: Macro for Declaration and definition of constant pointers accessing constants.
 *
 * \param       ptrtype:  Type of the referenced variable
 * \param       memclass: Classification of the pointer's constant itself
 * \param       ptrclass: Defines the classification of the pointer's distance
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define CONSTP2CONST(ptrtype, memclass, ptrclass)  const ptrtype * const

/**
 **********************************************************************************************************************
 * COMPILER039: Macro for type definition of pointers to function.
 *
 * \param       rettype:  Return type of the function
 * \param       ptrclass: Defines the classification of the pointer's distance
 * \param       fctname:  Function name respectively name of the defined type
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define P2FUNC(rettype, ptrclass, fctname)  rettype (*fctname)


/*
 **********************************************************************************************************************
 * Keywords for constants
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * COMPILER023: Macro for declaration and definition of constants.
 *
 * \param       consttype: Type of the constant
 * \param       memclass:  Classification of the constant itself
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define CONST(type, memclass)  const type

/*
 **********************************************************************************************************************
 * Keywords for variables
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * COMPILER026: Macro for declaration and definition of variables.
 *
 * \param       vartype:   Type of the variable
 * \param       memclass:  Classification of the variable itself
 * \return      None
 **********************************************************************************************************************
 */
/* MISRA RULE 19.10 VIOLATION: Here it is not possible to use brackets from conceptional reasons. */
#define VAR(type, memclass)  type

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * ARXY.3.1.0; 0     27.02.2014 AFL8FE
 *   support of new AR4.1.1
 * 
 * ARXY.3.0.0; 0     17.12.2013 AFL8FE
 *   CSCRM00609313	file header update
 *   
 * 
 * ARXY.2.0.0; 0     09.07.2013 VKA2FE
 *   Common Compiler Interfaces (Compiler Abstraction Concept)
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Compiler_h$
 **********************************************************************************************************************
</BASDKey>*/

/* COMPILER047 */
/* COMPILER_H */
#endif

