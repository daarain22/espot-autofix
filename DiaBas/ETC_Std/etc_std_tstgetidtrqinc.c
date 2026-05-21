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
 *
 *************************************************************************
 </RBHead>*/

/*
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */

#include "common.h"
#include "etc_inf.h"
#include "etc_priv.h"

/**
 **************************************************************************************************
 * Etc_TstGetIdTrqInc - This function will be used by the ETC monitoring function
 * The purpose of this function is to provide the engine test ID
 * if a Torque increasing engine test is running a valid engine test ID will be returned
 * if no Torque increasing engine test is running then the engine test ID returned is 0xffff
 * 
 * \param           void
 * \return          unit16 {engine test ID}
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__etc__NormalSpeed__START

uint16 Etc_TstGetIdTrqInc(void)
{
	
	//Etc_TstId_t TstId;
	uint16      tstId; /* Engine test ID {return value 											 */		
	uint8 		i;
	uint8 		id;
	uint8 		numTst;
	bool 		st_TrqIncrTst_b; /*status of any torque increasing test running					 */
   		
	/** intialise the variables																     */
	tstId = 0xffff;
	/** number of ETC tests = numTst + 1 dynamic test 											 */
	numTst = Etc_NumTst_u8+1;

	st_TrqIncrTst_b = TRUE;

	/**Loop over all the engine tests 															 */
	/** Check if the test is currently running 				 	 								 */
	for(i = 0; ((i < numTst) && (st_TrqIncrTst_b)) ; i++)
	{
		id = i;
		if(Etc_TstCurRun_a[id] != FALSE)
		{
		
			if (ETC_TST_TRQ_INCRSNG == Etc_TstComBrkn_a[id])
			{

			 	st_TrqIncrTst_b = FALSE;
				tstId = (uint16)(id);
			 	
			}
			else
			{
				st_TrqIncrTst_b = TRUE;
			
			}

			
		}
		else
		{
			
			/*The test is not running									 					  */
		
		}

	 

	}


	return tstId ;

}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
