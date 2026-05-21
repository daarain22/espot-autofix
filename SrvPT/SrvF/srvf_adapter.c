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

#include "common.h"
#include "srvf_inf.h"


/*********************************************************************************************************************/
/*********************************************************************************************************************/
/* Old GS specific services ******************************************************************************************/
/*********************************************************************************************************************/
/*********************************************************************************************************************/

/*********************************************************************************/
/* Memory */
/*********************************************************************************/
real32 Accumulator_R32(real32 *memory, real32 in, real32 mn, real32 mx)
{
    *memory = SrvF_RangeLimiter_R32_inline(*memory + in, mn, mx);
    return (*memory);
}

/*********************************************************************************/
/* Integrator */
/*********************************************************************************/
real32 IntegratorK_R32(real32 *memory, real32 in, real32 K)
{
    *memory += (in * K);
    return *memory;
}

real32 IntegratorKLimited_R32(real32 *memory, real32 in, real32 K, real32 mn, real32 mx)
{
    *memory = SrvF_RangeLimiter_R32_inline(*memory + (in * K), mn, mx);
    return (*memory);
}

real32 IntegratorT_R32(real32 *memory, real32 in, real32 T)
{
    *memory += (in / T);
    return *memory;
}

real32 IntegratorTLimited_R32(real32 *memory, real32 in, real32 T, real32 mn, real32 mx)
{
    *memory = SrvF_RangeLimiter_R32_inline(*memory + (in / T), mn, mx);
    return (*memory);
}


/*********************************************************************************/
/* Lowpass */
/*********************************************************************************/
real32 LowPassK_R32(real32 *memory, real32 in, real32 K)
{
    *memory += ((in - *memory) * K);
    return *memory;
}

real32 LowPassT_R32(real32 *memory, real32 in, real32 T)
{
    *memory += ((in - *memory) / T);
    return *memory;
}

/*********************************************************************************/
/* MEDIAN5 */
/*********************************************************************************/
real32 Median5_R32(const real32 *array)
{
    real32 temp;

    real32 sortedArray_0 = array[0];
    real32 sortedArray_1 = array[1];
    real32 sortedArray_2 = array[2];
    real32 sortedArray_3 = array[3];
    real32 sortedArray_4 = array[4];

    /* Groesstes Element suchen und verwerfen */

    if (sortedArray_0 < sortedArray_1)
    {
        temp = sortedArray_0;
        sortedArray_0 = sortedArray_1;
        sortedArray_1 = temp;
    }
    if (sortedArray_0 < sortedArray_2)
    {
        temp = sortedArray_0;
        sortedArray_0 = sortedArray_2;
        sortedArray_2 = temp;
    }
    if (sortedArray_0 < sortedArray_3)
    {
        temp = sortedArray_0;
        sortedArray_0 = sortedArray_3;
        sortedArray_3 = temp;
    }
    if (sortedArray_0 < sortedArray_4)
    {
        sortedArray_4 = sortedArray_0;
    }

    /* Zweit-Groesstes Element suchen und verwerfen */

    if (sortedArray_1 < sortedArray_2)
    {
        temp = sortedArray_1;
        sortedArray_1 = sortedArray_2;
        sortedArray_2 = temp;
    }
    if (sortedArray_1 < sortedArray_3)
    {
        temp = sortedArray_1;
        sortedArray_1 = sortedArray_3;
        sortedArray_3 = temp;
    }
    if (sortedArray_1 < sortedArray_4)
    {
        sortedArray_4 = sortedArray_1;
    }

    /* Die beiden kleinsten Elemente suchen und verwerfen. Das
     * uebrigbleibende Element in sortedArray_2 ist der Median-Wert */

    if (sortedArray_2 < sortedArray_3)
    {
        sortedArray_2 = sortedArray_3;
    }
    if (sortedArray_2 < sortedArray_4)
    {
        sortedArray_2 = sortedArray_4;
    }

    return sortedArray_2;
}
