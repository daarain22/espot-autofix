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
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Etc_TstGetBufSize - Get the number of parameters in bytes
 *
 * Function returns number of parameter bytes. For TstId_u8 it is only allowed to use the auto
 * generated constants in etc_auto_conf.h. The function returns zero in the case that the test
 * has no parameters or the requested test is not supported.
 *
 * \param           TstId Pointer to test id
 * \return          numPar_u8 Number of parameter bytes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint8 Etc_TstGetBufSize(const Etc_TstId_t *TstId)
{
    uint32  idxTstDatTab_u32;               /* To the test "TstId_u8" corresponding array index */
    uint8   numPar_8;                       /* Number of parameter bytes for the test "TstId_u8" */

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;
	/* Initialize it to zero.Returns zero for all requests which is not for
	a valid legacy engine test*/
    numPar_8 = 0;

    if((0 != TstId->id)&&(TstId->id <Etc_NumTstLegacy_u8))
    {
        /* - Requested test "TstId->id" is supported */

        /* Compute the to the test TstId.id corresponding array index (TstId->id - 1) */
        idxTstDatTab_u32 = TstId->id;

        /* Get the number of parameter bytes for the test "TstId.id" */
        numPar_8 = Etc_TstDatTab_ca[idxTstDatTab_u32].numPar_u8;
    }
    return (numPar_8);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
