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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "signals_inf.h"


/**
 ***************************************************************************************************
 * Returns the length of a signal in Bits.
 *
 *
 * Returns the length of a signal in Bits or zero, depending whether the signal exists
 *
 * \param       SigNum  Signal number
 * \param       Norm    Normalization or scale set selector. Selects which scale set is used
 * \return      Returns the number of Bits for this signals if it's valid
 * \retval      Length of the signal in Bits, if valid
 * \retval      0 if the signal number is not valid
 ***************************************************************************************************
 */
uint32 Signals_GetLngthExtnd(Signals_Num_t SigNum, Signals_NormType_t Norm)
{
    uint32 retVal;
    uint8 datatype;
    if(((Signals_SigNumValid(SigNum)) == (FALSE)) || (Signals_NormValid(Norm) == (FALSE)))
    {
        /* Unsupported signal number or normalization value                                       */
        retVal = (uint8)Signals_SigNotSupported;
    }
    else if(Signals_SigNumArray(SigNum)) /*Array signals are handled seperately*/
    {
	    /* Returns number of indices in the Array Signals */
        retVal  = Signals_SigArrStructure[((SigNum)-(SIGNALS_MAXUSEDSIGNUMADVVIRT+1))].length_arr;
		/* Findout the datatype of Array to calculate the Array length in bits */
        datatype = Signals_SigArrStructure[((SigNum)-(SIGNALS_MAXUSEDSIGNUMADVVIRT+1))].SigType ;
        switch(datatype)
        {
            case SIGNALS_UINT8:
            case SIGNALS_SINT8:retVal*=8;  break;/* multiply with 8  if  the datatype is UINT8 or SINT8*/
            case SIGNALS_UINT16:
            case SIGNALS_SINT16:retVal*=16;break;/* multiply with 16 if the datatype is UINT16 or SINT16*/
            case SIGNALS_UINT32:
            case SIGNALS_SINT32:retVal*=32;break;/* multiply with 32 if the datatype is UINT32 or SINT32*/
			default : retVal = (uint8)Signals_SigNotSupported; break; /*Wrong Type*/
        }
    }
    else
    {
        /* Everything is valid... This handles the Standard , Bit Combiner and Virtual Signals                                                                */
        retVal = Signals_GetSigLngth(SigNum, Norm);
    }
    return(retVal);
}

/**
 ***************************************************************************************************
 * Returns the length of a signal in Bits. This interface can handle signals less than 255 bits. For
 * longer signals use Signals_GetLngthExtnd
 *
 * Returns the length of a signal in Bits or zero, depending wether the signal exists
 *
 * \param       SigNum  Signal number
 * \param       Norm    Normalization or scale set selector. Selects which scale set is used
 * \return      Returns the number of Bits for this signals if it's valid
 * \retval      Length of the signal in Bits, if valid
 * \retval      0 if the signal number is not valid
 *
 * \seealso		Signals_GetLngthExtnd
 ***************************************************************************************************
 */

uint8 Signals_GetLngth(Signals_Num_t SigNum, Signals_NormType_t Norm)
{
    uint8 retVal = (uint8) Signals_GetLngthExtnd(SigNum,Norm) ;
    return(retVal);
}
