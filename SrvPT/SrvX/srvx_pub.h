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

#ifndef _SRVX_PUB_H                                  /* protect multiple includes              */
#define _SRVX_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      Public file for extended service library
 *
 * \scope               CONF
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

/* Defines for ramp functionality           */
#define SRVX_RAMPDIR_RISING        (1)   /* Definition for a rising ramp                          */
#define SRVX_RAMPDIR_FALLING       (-1)  /* Definition for a fallin ramp                          */
#define SRVX_RAMPDIR_END           (0)   /* Definition for a ramp that has reached its end value  */

#define SRVX_RAMPSWITCH_XA         (1)   /* Definition for switch functionality: Use target A     */
#define SRVX_RAMPSWITCH_XB         (-1)  /* Definition for switch functionality: Use target B     */


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */

/* Search result for interpolation services */
typedef struct
{
    uint16 Index_u16;
    uint16 Ratio_u16;
}  SrvX_SearchResultU16_t __attribute__ ((aligned (4)));


/* Ramp functionality ***********************/

/* Structure typedef for ramp functionality */
typedef struct
{
    sint32 State;                 /* Internal state value                   */
    sint8  Dir;                   /* State for jump functionality           */
    sint8  Switch;                /* State for switch functionality         */
} SrvX_StateRamp_t;


/* Structure typedef for slope parameters   */
typedef struct
{
    uint32 SlopePos_C;            /* Slope if the ramp has to be increased  */
    uint32 SlopeNeg_C;            /* Slope if the ramp has to be decreased  */
} SrvX_ParamRamp_t;


/* SRVX_PUB_H */
#endif
