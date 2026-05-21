/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

#ifndef _COMMON_PROJECT_H
#define _COMMON_PROJECT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *           Common_project header file
 *
 * \scope    INTERN
 ***************************************************************************************************
 */

/*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */

/*--------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------
 */

/* Start: Es ist noch in der Klärung bei Codingbord */


/*
 ***************************************************************************************************
 * Macro to initialize a global / static RAM variable with a constant value.
 *
 * This macro must only be used to initialize RAM variables with a constant value.
 * If [val] is zero, no initialization code is generated (as uninitialized variables are set to zero
 * during ECU startup by default).
 *
 * pseudo code:    IF (val != 0)
 *                 {
 *                     *x = val;
 *                 }
 *                 ELSE
 *                 {
 *                     *x = *x;   -> This will be optimized to "nothing" by compiler!
 *                 }
 *
 * Usage:       initValueRAM( 0,    &myGlobVar   );    -> no code is generated
 *              initValueRAM( 1234, &myStaticVar );    -> init code is generated
 *
 * Parameters:  val - constant value
 *              x   - address of variable in RAM (static or global)
 *
 ***************************************************************************************************
 */
#define initValueRAM(val, x)      ( *(x) = ((val) ? (val) : *(x)) )

/* Ende auf compiler.h */

#include "esc.h"           /* To access DT parameter (#define DT ESC_tiSampling) include hier oder in commoncelprj.h */
#include "tprot_pub.h"
//#include "cpu.h"

/* Start: anstatt cpu.h nur defines */
#define Cpu_ResumeInt               RBA_BSWSRV_RELEASE_LOCK_COMMON
#define Cpu_SuspendInt              RBA_BSWSRV_GET_LOCK_COMMON
#define STD_RESUME_INTERRUPTS       Cpu_ResumeInt();
#define STD_SUSPEND_INTERRUPTS      Cpu_SuspendInt();
#define Cpu_DisableInt()            Cpu_SuspendInt()
#define Cpu_EnableInt()             Cpu_ResumeInt()
#define CPU_SET_SEQUENCE_POINT()    RBA_BSWSRV_SET_SEQUENCE_POINT()
/* Ende: anstatt cpu.h nur defines */

#include "gnu_pragma_conf.h"

typedef unsigned char  bit;
/* folgende Module haben Problem mit typedef unsigned char  bit;
Es soll mit der ersten Migrationsschritt gelöst werden
ACCI_Gov
ACCI_State
ActMod_TrqCalc
ADPATS
AEKP
InjSyG
...
*/

/* Ende: Es ist noch in der Klärung bei Codingbord */

#include "medc_axispoints_ds_gs_dat.h"
#include "medc_axispoints_custom_dat.h"

#include "adapt.h"


#endif /* _COMMON_PROJECT_H */
