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
 * Checks whether a test with given ID is currently running or not.
 *
 * Checks whether a test with given ID is currently running or not
 *
 * \param               TstId   Pointer to test ID
 * \return              Returns 3 possible values
 * \retval              ETC_TST_ACTV_OK_U8 ->  Test is actually running or allowed to run
 * \retval              ETC_TST_ACTV_NA_U8 ->  Test is actually not running or not allowed to run
 * \retval              ETC_TST_ACTV_NS_U8 ->  Not supported, i.e. wrong ID
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint8 Etc_TstIsActv(const Etc_TstId_t *TstId)
{
    uint8   retVal_u8;      /* Return value                                                       */

    /* Check whether the requested test "TstId" is supported. */
    if( (Etc_NumTst_u8 < TstId->id) || (0 == TstId->id) )
    {
        /* Requested test is not supported */
        retVal_u8 = ETC_TST_ACTV_NS_U8;
    }
    else
    {
        if(Etc_TstCurRun_a[TstId->id] != FALSE)
        {
            retVal_u8 = ETC_TST_ACTV_OK_U8;
        }
        else
        {
            retVal_u8 = ETC_TST_ACTV_NA_U8;
        }
    }
    return(retVal_u8);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
