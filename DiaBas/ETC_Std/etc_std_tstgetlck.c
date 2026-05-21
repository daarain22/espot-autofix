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
 * Returns whether two tests are locked any may not run together.
 *
 * Extract the locking information for two given tests.
 *
 * \param       TstID_1     Pointer to the test ID #1
 * \param       TstID_1     Pointer to the test ID #2
 * \return      Returns whether those two tests are locked against each other or if they are
 *              allowed to run together
 * \retval      TRUE        Both tests may run together
 * \retval      FALSE       Those two tests are not allowed to run together
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
bool Etc_TstGetLck(uint8 TstID1_u8, uint8  TstID2_u8)
{
    uint32  BitPos_u32;     /* Bitposition of matrix entry for given tests                        */
    bool    retVal_b;       /* Return value                                                       */

    /* Calculate the bit position in the locking matrix                                           */
    BitPos_u32 = (uint32)((TstID1_u8 - 1) + (Etc_NumTst_u8 * (TstID2_u8 - 1)));

    /* Read locking information at this bit position                                              */
    /* MISRA RULE 44 VIOLATION: Redundat cast is due to SrvB macro...                             */
    retVal_b = SrvB_GetBit(Etc_LockingMatrix_ca[BitPos_u32 >> 5UL], (31UL - (BitPos_u32 % 32UL)));

    return(retVal_b);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
