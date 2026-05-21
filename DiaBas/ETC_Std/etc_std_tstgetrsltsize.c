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
#include "etc_inf.h"
#include "etc_priv.h"
/**
 ***************************************************************************************************
 * Etc_TstGetRsltSize - Get the number of return bytes.
 *
 * Returns the number of bytes of the return value for a given test.
 *
 * \param           TstId Pointer to test id
 * \return          numPar_u8 Number of return bytes
 * \retval          0   if the given test ID isn't supported
 * \retval          Number of configured bytes if the ID is supported
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint8 Etc_TstGetRsltSize(const Etc_TstId_t *TstId)
{
    uint8   numRslt_8;                       /* Number of parameter bytes for the test "TstId_u8" */

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;

    /* Initialize it to zero.Returns zero for all requests which is not for
    a valid legacy engine test*/
    numRslt_8 = 0;

    if((0 != TstId->id)&&(TstId->id <Etc_NumTstLegacy_u8))
    {
        /* - Requested test "TstId->id" is supported                                              */
        /* Get the number of return bytes for the test "TstId.id"                                 */
        numRslt_8 = Etc_TstDatTab_ca[TstId->id].numRetVal_u8;
    }
    return (numRslt_8);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
