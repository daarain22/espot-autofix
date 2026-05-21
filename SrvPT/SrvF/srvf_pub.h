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

#ifndef _SRVF_PUB_H                                  /* protect multiple includes              */
#define _SRVF_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      Public file for floating service library
 *
 * \scope               CONF
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

#define ZERO_R32  0.0F
#define ONE_R32   1.0F
#define TWO_R32   2.0F
#define SRVF_PI           3.14159265F
#define SRVF_2PI          (2*SRVF_PI)
#define SRVF_PI_HALF      1.5707963F
#define SRVF_PI_HALF_NEG -1.5707963F
#define SRVF_PLUS_INFINITY           10           
#define SRVF_MINUS_INFINITY          20
#define SRVF_POSITIVE_ZERO           30
#define SRVF_NEGATIVE_ZERO           40
#define SRVF_POSITIVE_DENORMAL_VALUE 50 
#define SRVF_NEGATIVE_DENORMAL_VALUE 60
#define SRVF_POSITIVE_NORMAL_VALUE   70 
#define SRVF_NEGATIVE_NORMAL_VALUE   80
#define SRVF_SIGNALING_NAN           90
#define SRVF_QUIET_NAN               100

/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */

/* Structure typedef for ramp functionality */
typedef struct
{
    real32 State;              /* Internal state value                 */
    sint8  Dir;                /* State for jump functionality         */
    sint8  Switch;             /* State for switch functionality       */
} SrvF_StateRamp_t;


/* Structure typedef for slope parameters   */
typedef struct
{
    real32 SlopePos_C;       /* Slope if the ramp has to be increased  */
    real32 SlopeNeg_C;       /* Slope if the ramp has to be decreased  */
} SrvF_ParamRamp_t;

/* Structure typedef for controller limits                             */
typedef struct
{
    real32 Min_C;
    real32 Max_C;
} SrvF_Limits_t;

/* Structure typedefs for controller state structures                  */
typedef struct
{
    real32 X1;
    real32 Y1;
} SrvF_StatePT1_t;

typedef struct
{
    real32 X1;
    real32 X2;
    real32 Y1;
} SrvF_StateDT1Typ1_t;

typedef struct
{
    real32 X1;
    real32 Y1;
} SrvF_StateDT1Typ2_t;

typedef struct
{
    real32 X1;
    real32 Y1;
} SrvF_StatePD_t;

typedef struct
{
    real32 X1;
    real32 Y1;
} SrvF_StateI_t;

typedef struct
{
    real32 X1;
    real32 Y1;
} SrvF_StatePI_t;

typedef struct
{
    real32 X1;
    real32 X2;
    real32 Y1;
} SrvF_StatePID_t;

/* Structure typedefs for controller parameter structures              */
typedef struct
{
    real32 Kp_C;
    real32 Tv_C;
} SrvF_ParamPD_t;

typedef struct
{
    real32 Kp_C;
    real32 Tn_C;
} SrvF_ParamPI_t;

typedef struct
{
    real32 Kp_C;
    real32 Tv_C;
    real32 Tn_C;
} SrvF_ParamPID_t;


/* SRVF_PUB_H */
#endif
