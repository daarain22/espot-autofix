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


/**
 ***************************************************************************************************
 * \moduledescription
 *             DSM - Legacy interface: Stores PID 41 information
 *
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfp_inf.h"

/*
 ***************************************************************************************************
 * Interface functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Stores PID 41 information - no test result for pault path expected.
 *
 * For all diagnostic fault checks mapped to this fault path the Final state is set.
 *
 * \param            fault path number
 * \return           void
 * \retval           void
 * \retval
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_pid41(uint numPath)
{
    uint        ctTyp;                  /* counter for type loop                                  */
    uint        numCheck;               /* number of the assigned check                           */


    for(ctTyp = 0; ctTyp < 4u; ctTyp++)  /* scan all assigned checks                              */
    {
        /* get the assigned check number for type */
        numCheck = DSM_DfpToDFC[(numPath * 4u) + ctTyp];
        if(numCheck > 0u)                /* only if really a check is assigned                    */
        {
            /* copy of the content of DSM_SetDFCFinal() (dfc_final.c) - speed up and without *.id */
            DSM_LCK_START();
            DFC_setStFinal(numCheck);
            DSM_LCK_END();
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
