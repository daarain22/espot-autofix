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
 * $Namespace_:\Comp\Ifx$
 * $Class_____:H$
 * $Name______:Ifx_Types$
 * $Variant___:AR40.9.1.1$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef IFX_TYPES_H
#define IFX_TYPES_H


/*
 **********************************************************************************************************************
 * Specific data types
 **********************************************************************************************************************
 */

/* This attribute is tested only in hightec compiler. Compatibility is not verified for other compilers*/
#define Ifx_AlignWord __attribute__ ((aligned (4)))

/* 64 bit integer data types */
typedef signed long long   Ifx_sint64;


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
 */

/* Structure used for data point search for index and ratio */
typedef struct
{
    uint16 Index;            /* Data point index */
    uint16 Ratio;            /* Data point ratio */
} Ifx_DPResultU16_Type Ifx_AlignWord;



typedef union
{
    uint32 Tmp_u32;
    Ifx_DPResultU16_Type Tmp_st;
}  Ifx_DPResultVarU16_Type_U;

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.1; 0     30.06.2015 NDI1COB
 *   To provide atomicity while accessing global structures
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifx_Types$
 **********************************************************************************************************************
</BASDKey>*/

/* IFX_TYPES_H */
#endif
