/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_ComScl$
 * $Class_____:H$
 * $Name______:rba_ComScl_FixedPointArth$
 * $Variant___:AR40.16.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/
#ifndef COMSCL_APPL_FIXEDPOINTARTH_H
#define COMSCL_APPL_FIXEDPOINTARTH_H
/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Nds_CommonSettings.h"
#include "Std_Types.h"
/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/** Macro bounds value to min and max.
*    value_min: minimal boundary
*    value: value to be compare with the boundaries
*    value_max: maximal boundary
*/
#define rba_ComScl_Bound(value_min, value, value_max) \
    ( \
        /* value < value_min */ \
        ((value) < (value_min)) ? ( \
            /* ==> value_min */ \
            value_min \
        ): ( \
            /* value > value_max */ \
            ((value) > (value_max)) ? ( \
               /* ==> value_max */ \
                value_max \
            ): ( \
               /* ==> value */ \
                value \
            ) \
        ) \
    )

/** Macro to perform the calculation from Network to out Application.
*   outValue = (A + B * inputValue) / (C + D * inputValue)
*   The input macros for the function rba_ComScl_ConvertIn2Out_Intern are generated as parameter
*   inputValue: raw signal to be converted
*   formulaName: identifier of the Signal
*   in: input NET
*   out: output APP
*/
#define rba_ComScl_ConvertIn2Out(inputValue, formulaName, in, out)\
        rba_ComScl_ConvertIn2Out_Intern \
            (   \
                (inputValue),                                              \
                S_ShiftFactor_##formulaName##_Rx, \
                S_AFactor_##formulaName##_Rx, \
                S_BFactor_##formulaName##_Rx, \
                S_CFactor_##formulaName##_Rx, \
                S_DFactor_##formulaName##_Rx, \
                S_Minimum_##out##_##formulaName##_Rx, \
                S_Maximum_##out##_##formulaName##_Rx, \
				S_##in##_Type_##formulaName##_Rx, S_##out##_Type_##formulaName##_Rx\
            )

/** Macro to perform the calculation from Network to out Application.
*   outValue = (A + B * inputValue)
*   The input macros for the function rba_ComScl_ConvertIn2Out_Intern_AB are generated as parameter
*   inputValue: raw signal to be converted
*   formulaName: identifier of the Signal
*   in: input NET
*   out: output APP
*/
#define rba_ComScl_ConvertIn2Out_AB(inputValue, formulaName, in, out)\
        rba_ComScl_ConvertIn2Out_Intern_AB \
            (   \
                (inputValue),                      \
                S_ShiftFactor_##formulaName##_Rx, \
                S_AFactor_##formulaName##_Rx, \
                S_BFactor_##formulaName##_Rx, \
                S_Minimum_##out##_##formulaName##_Rx, \
                S_Maximum_##out##_##formulaName##_Rx, \
				S_##in##_Type_##formulaName##_Rx, S_##out##_Type_##formulaName##_Rx\
            )

/** Macro to perform the calculation from Application to out Network.
*   outValue = (A + B * inputValue) / (C + D * inputValue)
*   The input macros for the function rba_ComScl_ConvertIn2Out_Intern are generated as parameter
*   inputValue: raw signal to be converted
*   formulaName: identifier of the Signal
*   in: input APP
*   out: output NET
*/
#define rba_ComScl_ConvertIn2Out_Tx(inputValue, formulaName, in, out)\
        rba_ComScl_ConvertIn2Out_Intern \
            (   \
                (inputValue),                                              \
                S_ShiftFactor_##formulaName##_Tx, \
                S_AFactor_##formulaName##_Tx, \
                S_BFactor_##formulaName##_Tx, \
                S_CFactor_##formulaName##_Tx, \
                S_DFactor_##formulaName##_Tx, \
                S_Minimum_##out##_##formulaName##_Tx, \
                S_Maximum_##out##_##formulaName##_Tx, \
				S_##in##_Type_##formulaName##_Tx, S_##out##_Type_##formulaName##_Tx\
            )

/** Macro to perform the calculation from Application to out Network.
*   outValue = (A + B * inputValue)
*   The input macros for the function rba_ComScl_ConvertIn2Out_Intern_AB are generated as parameter
*   inputValue: raw signal to be converted
*   formulaName: identifier of the Signal
*   in: input APP
*   out: output NET
*/
#define rba_ComScl_ConvertIn2Out_AB_Tx(inputValue, formulaName, in, out)\
        rba_ComScl_ConvertIn2Out_Intern_AB \
            (   \
                (inputValue),                      \
                S_ShiftFactor_##formulaName##_Tx, \
                S_AFactor_##formulaName##_Tx, \
                S_BFactor_##formulaName##_Tx, \
                S_Minimum_##out##_##formulaName##_Tx, \
                S_Maximum_##out##_##formulaName##_Tx, \
				S_##in##_Type_##formulaName##_Tx, S_##out##_Type_##formulaName##_Tx\
            )

/** Unshift the input in shiftFactor and rounds to the closest integer
*   type: type of the input (uint32...)
*   input: value to shift
*   shiftFactor: factor to use in the shift
*/  
#define rba_Nds_UnshiftToNearest(type, input, shiftFactor) \
	((shiftFactor) > 1) && (((input) - (((input) >> (shiftFactor)) << (shiftFactor))) >= (1 << ((shiftFactor) - 1)))? (	\
		((input) >> (shiftFactor)) + 1 \
	): ( \
		(input) >> (shiftFactor) \
	)


#define D_sint32_MAX	0x7FFFFFFF
#define D_sint16_MAX	0x7FFF
#define D_sint8_MAX		0x7F
#define D_uint32_MAX	0xFFFFFFFF
#define D_uint16_MAX	0xFFFF
#define D_uint8_MAX		0xFF

#define D_sint32_MIN	(sint32)0x80000000
#define D_sint16_MIN	0x8000
#define D_sint8_MIN		0x80
#define D_uint32_MIN	0x0
#define D_uint16_MIN	0x0
#define D_uint8_MIN		0x0

/** Return the division nom/den rounding to the closest integer.
*   If den = 0 (division by 0) the maximum value of the outType is returned.
*   num: numerator
*   den: denominator
*   outType: type of the result
*/
#define rba_Nds_DivRoundToNearest(nom, den, outType) \
    ( \
        /* DivRoundToNearest 1. nom == 0 */ \
        (nom) == 0) ? ( \
            /* DivRoundToNearest 1.1--> 0 */ \
            0 \
        ) : ( \
            /* DivRoundToNearest 1.2 den == 0 */ \
            (den) == 0 ? ( \
                /* DivRoundToNearest 1.2.1 nom > 0 */ \
                (nom) > 0 ? ( \
                    /* DivRoundToNearest 1.2.1.1 --> D_##outType##_MAX */ \
                    D_##outType##_MAX \
                ): ( \
                    /* DivRoundToNearest 1.2.1.2 --> D_##outType##_MAX */ \
                    D_##outType##_MIN \
                ) \
            ): ( \
                /* DivRoundToNearest 1.2.2 --> nom/den + ((nom % den) << 1) / den */ \
                (    (nom) / \
                     (den) \
                 + \
                 (   (   (nom) % \
                         (den))\
                     << 1) \
                 / (den) \
                 ) \
		    ) \
	)



/** Macro to perform the calculation from in (Network/Application) to out (Application/Network).
*   outValue = (A + B * inputValue) / (C + D * inputValue)
*   The result boundaries are checked.
*   In case of division by 0, the maximum of the outType is returned.
*   input: input value
*   shiftFactor: shift factor to be used (maximizes accuracy without overflow)
*   a, b, c, d: A, B, C, D factor
*   min: minimal output boundary
*   max: maximal output boundary
*   inType: input type
*   outType: output type
*/
#define rba_ComScl_ConvertIn2Out_Intern(input, shiftFactor, a, b, c, d, min, max, inType, outType) \
	     rba_ComScl_Bound((min), (outType)rba_Nds_DivRoundToNearest((a) + (input) * (b), (c) + (input) * (d), outType), (max))

/** Macro to perform the calculation from in (Network/Application) to out (Application/Network).
*   outValue = (A + B * inputValue)
*   The result boundaries are checked.
*   input: input value
*   shiftFactor: shift factor to be used (maximizes accuracy without overflow)
*   a, b: A, B factor
*   min: minimal output boundary
*   max: maximal output boundary
*   inType: input type
*   outType: output type
*/
#define rba_ComScl_ConvertIn2Out_Intern_AB(input, shiftFactor, a, b, min, max, inType, outType) \
    rba_ComScl_Bound((min), (outType)rba_Nds_UnshiftToNearest((outType), (a) + (input) * (b), (shiftFactor)), (max))


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#endif /* COMSCL_APPL_FIXEDPOINTARTH_H */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.16.0.0; 0     13.01.2015 BSH4KOR
 *   CSCRM00755955	[ComStd][rba_Nds]AEEE-Pro 2014.2.0 tool compatibility changes
 *    required in ComStd modules
 *   CSCRM00766259	[ComStd]Integrate rba_Nds and rba_ComScl components into 
 *   PAC:ComStd AR40.16.0.0
 *   CSCRM00769996	[ComVeh] - Make BSW able to be processed with EcuWorX2014.2.1
 * 
 * AR40.3.0.0; 0     03.12.2014 BSH4KOR
 *   CSCRM00753081	[ComStd]Integration activities for AR40.15.10.0
 * 
 * AR40.3.0; 0     25.11.2014 BSH4KOR
 *   CSCRM00753081	[ComStd]Integration activities for AR40.15.10.0
 * 
 * AR40.2.0.2; 0     07.10.2014 BSH4KOR
 *   CSCRM00717786	[rba_ComScl][rba_Nds] Missing information in Delivery note
 *   CSCRM00723108	[ComStd]Integration activities for AR40.14.0.2
 * 
 * AR40.2.0.1; 0     22.08.2014 BSH4KOR
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_ComScl_FixedPointArth$
 **********************************************************************************************************************
</BASDKey>*/
