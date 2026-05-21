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
 * Reads a bit value
 *
 * \param       SigNum      Signalnumber
 * \return      Returns the value of the bit variable.
 *
 ***************************************************************************************************
 */
 
#if (SIGNALS_BIT_DATATYPE_SUPPORTED==1)
uint32 Signals_GetBit(Signals_Num_t SigNum)
{
    uint32 retVal_u32;    
    
    /*temporary function pointer to hold the address of call back function*/
    typedef uint8 (*func_p)(void);             
    func_p bit_p;
    
    /*Get the address of the callback function*/
    bit_p = (func_p)Signals_GetMsgPtr(SigNum);            
    
    /*call to callback function*/
    retVal_u32 = (uint32)(bit_p());     
    
    return (retVal_u32);
}
#endif

