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
#include "signals_auto_confpriv.h"


/**
 ***************************************************************************************************
 *
 * Reads an array value
 * \param    SigNum             Signal number
 * \param    SizeBufferInBytes      size of the destination buffer in bytes
 * \param    ptBuffer           pointer to the destination buffer
 * Return Value: SIGNALS_GET_I_SUCCEEDED_E ---> Array has been read
 *               SIGNALS_GET_E_ERROR_E ---> Buffer size is less than required OR signal number is
 *               invalid or target buffer is not provided
 *
 *
 ***************************************************************************************************
 */
uint8 Signals_GetArrayValue(Signals_Num_t SigNum, uint16 SizeBufferInBytes, uint8* ptBuffer)
 {

   /**variable to hold return value*/
   uint8 RetVal;

   /**check if the signal number is for a valid array signal*/
   if((SigNum > SIGNALS_MAXUSEDSIGNUMADVVIRT) && (SigNum <= SIGNALS_MAXUSEDSIGNUMARRAY))
   {
        if(NULL!=ptBuffer)
        {
            /**check if the size of the destination buffer is not 0*/
            if(SizeBufferInBytes !=0)
            {
                /**call the auto generated call back function*/
                RetVal = Signals_Callback_ArrMapCur(SigNum,SizeBufferInBytes,ptBuffer);
            }
            else
            {
                /**Destination buffer size is 0*/
                RetVal = SIGNALS_GET_E_ERROR_E;
            }
        }
        else
        {
            /**Target Buffer not provided*/
            RetVal = SIGNALS_GET_E_ERROR_E;
        }
   }
   else
   {
        /**Signal number provided is out of range*/
        RetVal = SIGNALS_GET_E_ERROR_E;
   }
   return(RetVal);
 }
