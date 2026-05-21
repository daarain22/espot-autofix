/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

/** \internal
    \addtogroup IGNDD_PRIV
    @{
*/

#ifndef IGNDD_PRIV_H
#define IGNDD_PRIV_H

#include "common.h"
#include "cpu.h"

#define IGNDD_PRIV_TEST             FALSE   /* should be false */
#ifdef DOXYGEN
    #define IGNDD_PRIV_TEST             FALSE   /* should be false */

    #define RAM_SBSS_FAST(x) x
    #define RAM_SBSS_FAST8(x) x
    #define RAM_SBSS_SLOW(x) x
    #define RAM_SBSS_SLOW8(x) x

    #define CODE_FAST(x) x
    #define CODE_NORM(x) x
    #define CODE_SLOW(x) x


    #define CDRV_INLINE     static inline
    #define CDRV_ALWAYS_INLINE(x)   static inline x
#endif

/* Macros for multicore locks ... */
/* IGNORE WARNING "Multicore-Cpu_SuspendInt changes its semantic for Multicore. Check implementation.":
   Code prepared for single core, Mx17 (SC) and multi core (MC) environment. In SC this expands to interrupt lock,
   in MC this expands to common MC lock. */
#define IGNDD_GET_LOCK Cpu_SuspendInt()
/* IGNORE WARNING "Multicore-Cpu_SuspendInt changes its semantic for Multicore. Check implementation.":
   Code prepared for single core, Mx17 (SC) and multi core (MC) environment. In SC this expands to interrupt lock,
   in MC this expands to common MC lock. */
#define IGNDD_RELEASE_LOCK Cpu_ResumeInt()

/** Till this revolution threshold ignition calculation of the HW driver should
    take place on every tooth [0.5 1/min /inc]. */
/*#define IGNDD_REV_THRES_TOOTH_INT   (2000/0.5)*/


/* **************************************************************** */
/*  function prototypes                                             */
/* **************************************************************** */


/* **************************************************************** */
/*  variables                                                       */
/* **************************************************************** */
#ifdef IGNDD_ModId
    #undef  REFORNOT
    #define REFORNOT
#else   /* IGNDD_ModId */
    #undef  REFORNOT
    #define REFORNOT    extern
#endif  /* IGNDD_ModId */



/* **************************************************************** */
/*  static/inline functions                                         */
/* **************************************************************** */


#endif  /* IGNDD_PRIV_H */

/** @} */
/* end of private functions ******************************* */
