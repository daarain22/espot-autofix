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

#ifndef _CBCONF_H
#define _CBCONF_H

/**
 ***************************************************************************************************
 * \moduledescription
 *           Header file which contains CB configuration
 *
 *
 * \scope    API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/***********************************/
/* Test the configuration validity */
/***********************************/
#ifndef LINK_RUN
#include "gnu_pragma_conf.h"
#endif

#include "rba_CBConf_Cfg.h"

/* The test needs to be checked at least once in a source file */

#define MDG1CPUVENDOR_SC_IFX 1
#define MDG1CPUVENDOR_SC_JDP 2

#ifndef LINK_RUN

#define PARAM_UNUSED(param) if ((param) != 0) {}

/** local inline keyword */
#define CPU_INLINE              static __inline__

/* force inlining independent from compiler settings */
#define CPU_INLINE_ALWAYS       __attribute__ (( always_inline ))
#define CPU_INLINE_PROTOTYPE    CPU_INLINE  CPU_INLINE_ALWAYS

/**
 ***************************************************************************************************
 * Maximum of two variables
 *
 * Returns the maximum of two variables
 *
 * \param   x_s32    First value for compare
 * \param   y_s32    Second value for comparebase
 * \return  Maximum value
 ***************************************************************************************************
 */
#define SrvB_Min(x_s32, y_s32)                              \
({                                                          \
    typeof(x_s32) _x=(x_s32);                               \
    typeof(y_s32) _y=(y_s32);                               \
    (((_y) > (_x)) ? (_x) : (_y));                          \
})


/**
 ***************************************************************************************************
 * Minimum of two variables
 *
 * Returns the minimum of two variables
 *
 * \param   x_s32    First value for compare
 * \param   y_s32    Second value for comparebase
 * \return  Minimum value
 ***************************************************************************************************
 */
#define SrvB_Max(x_s32, y_s32)                              \
({                                                          \
    typeof(x_s32) _x=(x_s32);                               \
    typeof(y_s32) _y=(y_s32);                               \
    (((_x) > (_y)) ? (_x) : (_y));                          \
})


#endif

/* _CB_CONF_H */
#endif
