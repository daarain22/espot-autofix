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
 * $Namespace_:\Comp\Ifl$
 * $Class_____:H$
 * $Name______:Ifl_Types$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef IFL_TYPES_H
#define IFL_TYPES_H


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
 */

/* This attribute is tested only in hightec compiler. Compatibility is not verified for other compilers*/
#define Ifl_AlignDoubleWord __attribute__ ((aligned (8)))

typedef unsigned long long Ifl_uint64;

/* Structure used for data point search for index and ratio */
typedef struct
{
    uint32 Index;            /* Data point index */
    float32 Ratio;           /* Data point ratio */
} Ifl_DPResultF32_Type Ifl_AlignDoubleWord;

/* Union definition to overcome aliasing problem */
/* MISRA RULE 12.12 VIOLATION: Float is used in union to extract bit pattern. */
typedef union
{
    Ifl_uint64 temp_u64;
    Ifl_DPResultF32_Type dpResultCopy;
}Ifl_DPResultF32_U;

/*********************************************************************************************************************/

/* Union definition to overcome aliasing problem */
/* MISRA RULE 12.12 VIOLATION: Float is used in union to extract bit pattern. */
typedef union
{
    float32 f32;            /* Float value */
    uint32 u32;             /* Bit representation of float */
} Ifl_f32u32u;


/* MISRA RULE 18.4 VIOLATION: Unions are still needed. Can be removed later. */
typedef struct
{
    #if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))
    uint32 h;
    uint32 l;
    #else
    uint32 l;
    uint32 h;
    #endif
} Ifl_uint64s;

/* MISRA RULE 18.4 VIOLATION: Unions are still needed. Can be removed later. */
typedef union
{
    Ifl_uint64  u64;
    Ifl_uint64s u64s;
} Ifl_uint64u;

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   updated the fix for Err4773 
 *   
 * 
 * AR40.9.1.1; 0     30.06.2015 NDI1COB
 *   To provide atomicity while accessing global structures
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   modified for approx. index algorithm
 * 
 * AR40.7.0.0; 0     24.12.2013 MRE1COB
 *   check-in
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifl_Types$
 **********************************************************************************************************************
</BASDKey>*/


/* IFL_TYPES_H */
#endif
