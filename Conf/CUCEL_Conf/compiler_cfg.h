/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Development\Dev_MVC_B$
 * $Class_____:H$
 * $Name______:Compiler_Cfg$
 * $Variant___:14.09.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* COMPILER047: */
#ifndef COMPILER_CFG_H
#define COMPILER_CFG_H

/*
 **********************************************************************************************************************
 * Based on AUTOSAR_SWS_CompilerAbstraction.pdf; Document Version 3.1.0; AR4.0; Rev 2
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Types and Defines
 **********************************************************************************************************************
 */

/* COMPILER043: */
/* No special module ID is defined for Compiler_Cfg header. COMPILER_CFG is chosen. */
#define COMPILER_CFG_VENDOR_ID 6
#define COMPILER_CFG_SW_MAJOR_VERSION 4
#define COMPILER_CFG_SW_MINOR_VERSION 0
#define COMPILER_CFG_SW_PATCH_VERSION 0
#define COMPILER_CFG_AR_RELEASE_MAJOR_VERSION 4
#define COMPILER_CFG_AR_RELEASE_MINOR_VERSION 0
#define COMPILER_CFG_AR_RELEASE_REVISION_VERSION 2

// manually added by mor2abt (22.11.2011) to solve integration problem CUCEL <-> Mcu
//#define STD_TYPES_AR_MAJOR_VERSION STD_TYPES_AR_RELEASE_MAJOR_VERSION
//#define STD_TYPES_AR_MINOR_VERSION STD_TYPES_AR_RELEASE_MINOR_VERSION

/*******************************************************************************
**                      RB specific Macros                                    **
*******************************************************************************/
/* COMPILER_RB_PARAMUNUSED to flag unused parameters */
#ifndef COMPILER_RB_PARAMUNUSED
#define COMPILER_RB_PARAMUNUSED(x) ((void)(x))
#endif


/* COMPILER_RB_GCC_VERSION is defined (other than 0) if GNU GCC compiler is used */
#ifdef __GNUC__
#  define COMPILER_RB_GCC_VERSION (__GNUC__ * 10000 + __GNUC_MINOR__ * 100)
#else
#  define COMPILER_RB_GCC_VERSION (0)
#endif

/* COMPILER_RB_NORETURN to flag non-returning functions  */
#ifndef COMPILER_RB_NORETURN
#  if (COMPILER_RB_GCC_VERSION >= 20500)
#    define COMPILER_RB_NORETURN __attribute__ ((__noreturn__))
#  else
#    define COMPILER_RB_NORETURN
#  endif
#endif


/* COMPILER_RB_STATICASSERTGLOBAL for simulating static assertions in global scope    */
/* \param cond shall be a statically evaluable conditional-expression                 */
/* \param msg  shall be an identifier specifying the kind of static condition check   */
#ifndef COMPILER_RB_ASSERT_GLOBAL
#define COMPILER_RB_ASSERT_GLOBAL(cond, msg)  extern const uint8 Compiler_Rb_AssertGlobal_##msg[(cond)?1:-1];
#endif

/* COMPILER_RB_STATICASSERTLOCAL for simulating static assertions in local scope      */
/* \param cond shall be a statically evaluable conditional-expression                 */
/* \param msg  shall be an identifier specifying the kind of static condition check   */
#ifndef COMPILER_RB_ASSERT_LOCAL
/* MISRA RULE 19.4 VIOLATION: This statement block is used to simulate static assertions. */
#define COMPILER_RB_ASSERT_LOCAL(cond, msg)                        \
{                                                                  \
    static const uint8 Compiler_Rb_AssertLocal_##msg[(cond)?1:-1]; \
    (void)Compiler_Rb_AssertLocal_##msg[0];                        \
}
#endif

/*
 **********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************
 */

/* COMPILER040: The shortcut "MSN"’ means "module abbreviation of BSW module".                                       */
/* <MSN> has to be replaced by the prefix of the BSW module.                                                         */
/* Definition of memory classes (memclass) and pointer classes (ptrclass)                                            */

/* To be used for code */

#define OS_CONST
#define OS_APPL_CODE

// TODO: to be removed here?
//Review ID: 446583//#define CONSTP2FUNC(rettype, ptrclass, fctname)  rettype (*const fctname)

// TODO: to be removed here?
#ifndef PARAM_UNUSED
#define PARAM_UNUSED(param) COMPILER_RB_PARAMUNUSED(param);
#endif


#define RTE_DATA


/* COMPILER_CFG_H */
#endif
