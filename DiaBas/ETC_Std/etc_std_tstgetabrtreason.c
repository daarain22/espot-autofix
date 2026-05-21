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
 * Returns the reason for a test abortion.
 *
 * Returns the reason why a test has been aborted. If the test itself supports the GetAbortReason
 * function, then the answer of this will be returned. If the test doesn't do that, then a default
 * answer will be returned.
 *
 * \param           TstId   Pointer to test ID structure
 * \return          Returns the abort reason
 * \retval          If the test supports the function _GetAbrtReason, then the test's answer is
 *                  returned
 * \retval          If the test doesn't support the function _GetAbrtReason, then a default answer
 *                  is given: ETC_TST_ABORT_REASON_DEFAULT_U8
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint16 Etc_TstGetAbrtReason(const Etc_TstId_t *TstId)
{
    uint32      idxTstDatTab_u32;           /* To the test "TstId_u8" correspondig array index    */
    uint16      stTstGetAbrtReason_u16;     /* Return value                                       */

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;

    if(TstId->id != 0)
    {
        /*
         *******************************************************************************************
            Normal test
         *******************************************************************************************
         */
        if(TstId->id > Etc_NumTst_u8)
        {
            /* Not supported ID                                                                   */
            stTstGetAbrtReason_u16 = ETC_TST_ABORT_CNCL_ID_NS_U8;
        }
        else
        {
            idxTstDatTab_u32 = TstId->id;
            /* ID is supported, now check if a GetAbrtReaon function is available                 */
            /* Tests with use case LEGACY could have a pointer to a Abort reason function, tests  */
            /* with use case Normal could */
            /* have pointer to abort reasons */
            if( (idxTstDatTab_u32 < Etc_NumTstLegacy_u8)
                && (Etc_TstDatTab_ca[idxTstDatTab_u32].TstGetAbrtReason_pfn != NULL) )
            {
                stTstGetAbrtReason_u16 = Etc_TstDatTab_ca[idxTstDatTab_u32].TstGetAbrtReason_pfn();
            }
            /* index "-Etc_NumTstLegacy_u8" because tests with use case LEGACY get the first ids. */
            /* The following ids will be assigned */
            /* to tests with use case Normal but the data table for use case Normal starts with index 0*/
            else if ( (idxTstDatTab_u32 >= Etc_NumTstLegacy_u8)
                    && (Etc_TstDatNormalTab_ca[idxTstDatTab_u32-Etc_NumTstLegacy_u8].TstAbrtReason_pu16 != NULL) )
            {
                stTstGetAbrtReason_u16
                = *Etc_TstDatNormalTab_ca[idxTstDatTab_u32-Etc_NumTstLegacy_u8].TstAbrtReason_pu16;
            }
            else
            {
                /* No GetAbrtReason function is available -> return default value                 */
                stTstGetAbrtReason_u16 = ETC_TST_ABORT_REASON_DEFAULT_U8;
            }
        }
    }
    else
    {
        /*
         *******************************************************************************************
            Dynamical test, the tester has to fetch the abort reason for each test by itself.
         *******************************************************************************************
        */
        stTstGetAbrtReason_u16 = ETC_TST_ABORT_DYNTEST_U8;
    }
    return(stTstGetAbrtReason_u16);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
