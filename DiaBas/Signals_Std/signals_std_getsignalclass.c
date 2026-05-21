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
 * Returns the class of a Signal.
 *
 * Returns the class of a Signal.
 *
 * \param       SigNumInt  Internal Signal number
 * \return      Returns the class of the Signal as a value of type Signals_SignalClass_t
 * \retval      Signals_Class_Std:      The Signal is a standard Signal
 * \retval      Signals_Class_MCSP      The Signal is an MCSP Signal
 * \retval      Signals_Class_Virtual   The Signal is a virtual Signal
 * \retval      Signals_Class_AdvVirtual The Signal is a Advanced Virtual Signal.
 * \retval      Signals_Class_FId      The Signal is a FId Signal
 * \retval      Signals_Class_Invalid   The Signal is invalid
 ***************************************************************************************************
 */
Signals_SignalClass_t Signals_GetSignalClass(Signals_Num_t SigNumInt)
{
    Signals_SignalClass_t retVal;

    /* First, check if the Signal number is within the allowed range                              */
    if((SigNumInt > 0) && (SigNumInt <= SIGNALS_MAXUSEDSIGNUMFID))
    {
        /* Yes, it is - now check the class                                                       */
        if(SigNumInt <= SIGNALS_MAXUSEDSIGNUM_DNSC)
        {
            retVal = Signals_Class_Std;         /* Standard Signal                                */
        }
        else
        {
            if(SigNumInt <= SIGNALS_MAXUSEDSIGNUMBITCOMBINE)
            {
                retVal = Signals_Class_MCSP;    /* MCSP Signal                                    */
            }
			else if(SigNumInt <= SIGNALS_MAXUSEDSIGNUMVIRT)
            {
                retVal = Signals_Class_Virtual; /* Virtual Signal                                 */
            }
			else if(SigNumInt <= SIGNALS_MAXUSEDSIGNUMADVVIRT)
            {
                retVal = Signals_Class_AdvVirtual; /* Virtual Signal                                 */
            }
            else if(SigNumInt <= SIGNALS_MAXUSEDSIGNUMARRAY)
			{
				retVal = Signals_Class_Array; /* Array Signal                                 */
			}
            else if((SigNumInt <= SIGNALS_MAXUSEDSIGNUMFID))
            {
                retVal = Signals_Class_FId;/*Fid Signal                        */
            }
            else
            {
                retVal = Signals_Class_Invalid; /* Invalid Signal                                 */
            }
        }
    }
    else
    {
        /* Signal number is either < 1 or > the maximum used number                               */
        retVal = Signals_Class_Invalid;
    }

    return(retVal);
}
