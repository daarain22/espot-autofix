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
 *             DSM - Legacy interface: Get information about DFES entry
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
 * Clear request for fault path?
 *
 * Returns TRUE if the mentioned fault path shall be reset (result was cleared) - else FALSE.
 *
 * param            fault path number
 * \return          boolean: clear request
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool dfp_GetClf(uint numPath)
{
    uint        ctTyp;                  /* counter for type loop                                  */
    uint        numCheck;               /* number of the assigned check                           */
    bool        retval;                 /* return value                                           */
    
    retval = FALSE;

    for(ctTyp = 0; ctTyp < 4u; ctTyp++)  /* scan all assigned checks                              */
    {
        /* get the assigned check number for type */
        numCheck = DSM_DfpToDFC[(numPath * 4u) + ctTyp];
        if(numCheck > 0u)                /* only if really a check is assigned                    */
        {
            /* if DFC is requested to clear internal states */
            if (DFES_DFCClrListEntry( numCheck) != FALSE)
            {
                retval = TRUE;
                break;
            }
        }
    }
    /* MISRA RULE 82 VIOLATION: more than one return path, to reduce runtime requirements */
    return(retval);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
