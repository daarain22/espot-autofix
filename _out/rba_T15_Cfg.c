/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/
/**
 * \rba_comp rba_T15_Cfg
 * \ingroup rba_T15
 * \brief PreCompile configuration of T15
 *  @{
 */


/*
***********************************************************************************************************************
* Includes
***********************************************************************************************************************
*/


#include "rba_T15.h"
#include "rba_T15_Prv.h"
#include "rba_T15_Cfg_SchM.h"


/*
***********************************************************************************************************************
* Variables
***********************************************************************************************************************
*/




/*
***********************************************************************************************************************
* Callouts
***********************************************************************************************************************
*/

#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"


/**
 * @brief Validation of terminal 15 debug stage
 * @return Validity of terminal 15 debug stage
 * The validity of the debug stage is calculated out of the input signal(s).
 * Only if all input signals have a valid state the complete validity of the debug stage is set to valid.
 */
FUNC(rba_T15_Signal_StatusValid_ten, AUTOMATIC) rba_T15_Signal_GetDbgValidity(void)
{

    /* Validity of debug T15 signal */
    rba_T15_Signal_StatusValid_ten retval;

    retval = rba_T15_Signal_InValid_e;


    return retval;
}


FUNC(void, AUTOMATIC) rba_T15_Signal_GetDbg(rba_T15_Signal_Pair_tst* pair_pst)
{

	/* debugger support disabled */
     pair_pst->valid  = rba_T15_Signal_InValid_e;
     pair_pst->signal = rba_T15_Signal_Off_e;

}



#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"


//! @}

