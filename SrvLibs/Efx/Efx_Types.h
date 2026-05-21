/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Efx$
 * $Class_____:H$
 * $Name______:Efx_Types$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_TYPES_H
#define EFX_TYPES_H


/*
 **********************************************************************************************************************
 * Specific data types
 **********************************************************************************************************************
 */

/* 64 bit integer data types */
typedef unsigned long long Efx_uint64;
typedef signed long long   Efx_sint64;

/* union for internal access to 64 bit integer values */
typedef struct
{
  #if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))
   sint32 h;
   uint32 l;
  #else
   uint32 l;
   sint32 h;
  #endif
} Efx_sint64s;

/* MISRA RULE 18.4 VIOLATION: Unions are still needed. Can be removed later. */
typedef union
{
   Efx_sint64  s64;
   Efx_sint64s s64s;
} Efx_sint64u;


typedef struct
{
    #if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))
    uint32 h;
    uint32 l;
    #else
    uint32 l;
    uint32 h;
    #endif
} Efx_uint64s;

/* MISRA RULE 18.4 VIOLATION: Unions are still needed. Can be removed later. */
typedef union
{
    Efx_uint64  u64;
    Efx_uint64s u64s;
} Efx_uint64u;


/* union for internal access to 32 bit integer values */
typedef struct
{
  #if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))
   sint16 h;
   uint16 l;
  #else
   uint16 l;
   sint16 h;
  #endif
} Efx_sint32s;

/* MISRA RULE 18.4 VIOLATION: Unions are still needed. Can be removed later. */
typedef union
{
   sint32      s32;
   Efx_sint32s s32s;
} Efx_sint32u;


typedef struct
{
    #if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))
    uint16 h;
    uint16 l;
    #else
    uint16 l;
    uint16 h;
    #endif
} Efx_uint32s;

/* MISRA RULE 18.4 VIOLATION: Unions are still needed. Can be removed later. */
typedef union
{
    uint32      u32;
    Efx_uint32s u32s;
} Efx_uint32u;


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
 */

/* Structure definition for Dead Time routine */
typedef struct
{
    sint32 dsintStatic;      /* Time since the last pack was written */
    sint16* lszStatic;       /* Pointer to actual buffer position */
    sint16* dtbufBegStatic;  /* Pointer to begin of buffer */
    sint16* dtbufEndStatic;  /* Pointer to end of buffer */
} Efx_DeadTimeParam_Type;

/*********************************************************************************************************************/

/* Structure definition for Debouncing parameters */
typedef struct
{
    sint16 TimeHighLow;      /* Time for a High to Low transition, given in 10ms steps */
    sint16 TimeLowHigh;      /* Time for a Low to High transition, given in 10ms steps */
} Efx_DebounceParam_Type;

/*********************************************************************************************************************/

/* Structure definition for Debouncing state variables */
typedef struct
{
    boolean XOld;            /* Old input value from last call */
    sint32 Timer;            /* Timer for internal state */
} Efx_DebounceState_Type;

/*********************************************************************************************************************/

/* Controller limit value structure */
typedef struct
{
    sint32 Min_C;            /* Minimum limit value */
    sint32 Max_C;            /* Maximum limit value */
} Efx_Limits_Type;

/*********************************************************************************************************************/

/* Structure definition for sliding average routine for sint16 input value */
typedef struct
{
    sint32 sum;              /* Sum of array elements */
    sint32 n;                /* Size of an array */
    sint16* p_beg;           /* Pointer to the first array element */
    sint16* p_end;           /* Pointer to the last array element */
    sint16* p_act;           /* Pointer to the oldest entry array element */
} Efx_MovingAvrgS16_Type;

/*********************************************************************************************************************/

/* Structure definition for sliding average routine for sint32 input value */
typedef struct
{
    Efx_sint64 sum;          /* Sum of array elements */
    sint32 n;                /* Size of an array */
    sint32* p_beg;           /* Pointer to the first array element */
    sint32* p_end;           /* Pointer to the last array element */
    sint32* p_act;           /* Pointer to the oldest entry array element */
} Efx_MovingAvrgS32_Type;

/*********************************************************************************************************************/

/* System and Time equivalent parameter Structure for PD controller routine */
typedef struct
{
    sint32 K_C;              /* Amplification factor */
    sint32 Tv_C;             /* Lead time */
} Efx_ParamPD_Type;

/*********************************************************************************************************************/

/* System and Time equivalent parameter Structure for PI additive (Type 1 and Type 2) controller routine */
typedef struct
{
    sint32 K_C;              /* Amplification factor */
    sint32 Tnrec_C;          /* Tnrec_C Reciprocal follow up time (1/Tn) */
} Efx_ParamPI_Type;

/*********************************************************************************************************************/

/* System and Time equivalent parameter Structure for PID additive (Type 1 and Type 2) controller routine */
typedef struct
{
    sint32 K_C;              /* Amplification factor */
    sint32 Tv_C;             /* Lead time */
    sint32 Tnrec_C;          /* Reciprocal follow up time (1/Tn) */
} Efx_ParamPID_Type;

/*********************************************************************************************************************/

/* Structure definition for Ramp routine */
typedef struct
{
    uint32 SlopePos;         /* Positive slope for ramp in absolute value */
    uint32 SlopeNeg;         /* Negative slope for ramp in absolute value */
} Efx_ParamRamp_Type;

/*********************************************************************************************************************/

/* System State Structure for DT1-Type1 controller routine */
typedef struct
{
    sint32 X1;               /* Input value, one time step before */
    sint32 X2;               /* Input value, two time steps before */
    sint32 Y1;               /* Output value, one time step before */
} Efx_StateDT1Typ1_Type;

/*********************************************************************************************************************/

/* System State Structure for DT1-Type2 controller routine */
typedef struct
{
    sint32 X1;               /* Input value, one time step before */
    sint32 Y1;               /* Output value, one time step before */
} Efx_StateDT1Typ2_Type;

/*********************************************************************************************************************/

/* System State Structure for I controller routine */
typedef struct
{
    sint32 X1;               /* Input value, one time step before */
    sint32 Y1;               /* Output value, one time step before */
} Efx_StateI_Type;

/*********************************************************************************************************************/

/* System State Structure for PD controller routine */
typedef struct
{
    sint32 X1;               /* Input value, one time step before */
    sint32 Y1;               /* Output value, one time step before */
} Efx_StatePD_Type;

/*********************************************************************************************************************/

/* System State Structure for PI additive (Type 1 and Type 2) controller routine */
typedef struct
{
    sint32 X1;               /* Input value, one time step before */
    sint32 Y1;               /* Output value, one time step before */
} Efx_StatePI_Type;

/*********************************************************************************************************************/

/* System State Structure for PID additive (Type 1 and Type 2) controller routine */
typedef struct
{
    sint32 X1;               /* Input value, one time step before */
    sint32 X2;               /* Input value, two time steps before */
    sint32 Y1;               /* Output value, one time step before */
} Efx_StatePID_Type;

/*********************************************************************************************************************/

/* System State Structure for PT1 controller routine */
typedef struct
{
    sint32 X1;               /* Input value, one time step before */
    sint32 Y1;               /* Output value, one time step before */
} Efx_StatePT1_Type;

/*********************************************************************************************************************/

/* Structure definition for Ramp routine */
typedef struct
{
    sint32 State;            /* State of the ramp */
    sint8 Dir;               /* Ramp direction */
    sint8 Switch;            /* Position of switch */
} Efx_StateRamp_Type;

/*********************************************************************************************************************/


/*
 **********************************************************************************************************************
 * Hash defines, symbols
 **********************************************************************************************************************
 */

/* Defines for data type limits */
#define EFX_MAXUINT8_U        (0xffu)
#define EFX_MAXUINT8          (0xff)
#define EFX_MINUINT8_U        (0x0u)
#define EFX_MINUINT8          (0x0)
#define EFX_MAXSINT8          (0x7f)
#define EFX_MINSINT8          (-(EFX_MAXSINT8) - 1)
#define EFX_MAXUINT16         (0xffff)
#define EFX_MAXUINT16_U       (0xffffu)
#define EFX_MINUINT16         (0x0)
#define EFX_MINUINT16_U       (0x0u)
#define EFX_MAXSINT16         (0x7fff)
#define EFX_MINSINT16         (-(EFX_MAXSINT16) - 1)
#define EFX_MAXUINT32         (0xffffffffuL)
#define EFX_MINUINT32         (0x0uL)
#define EFX_MAXSINT32         (0x7fffffffL)
#define EFX_MINSINT32         (-(EFX_MAXSINT32)- 1L)
#define EFX_MAXSINT64         (0x7FFFFFFFFFFFFFFFLL)
#define EFX_MINSINT64         (-(EFX_MAXSINT64)- 1LL)


/* Defines for ramp functionality */
#define EFX_RAMPDIR_RISING    (1)             /* Definition for a rising ramp                             */
#define EFX_RAMPDIR_FALLING   (-1)            /* Definition for a falling ramp                            */
#define EFX_RAMPDIR_END       (0)             /* Definition for a ramp that has reached its end value     */
#define EFX_RAMPSWITCH_XA     (1)             /* Definition for switch functionality: Use target A        */
#define EFX_RAMPSWITCH_XB     (-1)            /* Definition for switch functionality: Use target B        */

#define EFX_PI_NEG_S32  EFX_MINSINT32
#define EFX_PI_HALF_S32 (0x40000000L)
#define EFX_KAPPA_S64   (0x26DD3B69CLL)
#define EFX_KAPPA_S32   (0x4DB9DB5FL)

/* Special data types limits for controller */
#define EFX_MINS16SHL16       EFX_MINSINT32   /* EFX_MINSINT16, (SH)ifted (L)eft by (16) positions         */
                                              /* Normally this is 0x80000000, but creates MISRA warnings   */
                                              /* EFX_MINSINT32 is a MISRA conform definition of 0x80000000 */
#define EFX_MAXS16SHL16       (0x7FFF0000L)   /* EFX_MAXSINT16, (SH)ifted (L)eft by (16) positions         */
#define EFX_MAXS8SHL16        (0x007F0000L)   /* EFX_MAXSINT8,  (SH)ifted (L)eft by (16) positions         */
                                              /* EFX_MINSINT8,  (SH)ifted (L)eft by (16) positions         */
#define EFX_MINS8SHL16        (-(EFX_MAXS8SHL16) - 0x10000L)     /* = 0xFF800000 */


/* Tables for elementary functions */
extern const uint32 Efx_ATanTable_u32[];
extern const sint32 Efx_ATanTable_s32[];

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.0.0; 0     27.01.2015 MRE1COB
 *   Macro code change for suffix
 * 
 * AR40.5.0.0; 1     07.01.2013 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Efx_Types$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_TYPES_H */
#endif
