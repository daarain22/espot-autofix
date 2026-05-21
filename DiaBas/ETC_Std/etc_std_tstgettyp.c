/*<RBHead>
 *************************************************************************
 * *
 * ROBERT BOSCH GMBH *
 * STUTTGART *
 * *
 * Alle Rechte vorbehalten - All rights reserved *
 * *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 * Administrative Information (automatically filled in by eASEE) *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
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
 * Function for inquiring the Test Type of an ETC element
 *
 * Checks for the configured tpye of the test and returns the same on a specific type
 *
 * \param           TstId           Pointer to test ID structure
 * \return          Returns the testtype of requested element
 * \retval          ETC_NORMAL      ETC is of configuration type "Normal"
 * \retval          ETC_LEGACY      ETC was configured as "Legacy"
 * \retval          ETC_NOTSUPP     Requested Id was not in valid range
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
ETC_TestUseCase_t Etc_TstGetTyp(const Etc_TstId_t *TstId)
{

    ETC_TestUseCase_t localTestType = ETC_NOTSUPP;  /* Initialise to Not Supported */

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;

    /* Check if ETC Id is in range of a legacy Usecase */
    if((0 != TstId->id)&&(TstId->id <Etc_NumTstLegacy_u8))
    {
        localTestType = ETC_LEGACY;
    }
    /* Check if ETC Id is in range of a normal usecase */
    /* hint: Etc_NumTst_u8 does not include the default case, Etc_NumTstLegacy_u8 does*/
    else if ((Etc_NumTstLegacy_u8 <= TstId->id) && (TstId->id <= Etc_NumTst_u8))
    {
        localTestType = ETC_NORMAL;
    }
    else
    {
        localTestType = ETC_NOTSUPP;
    }

    return localTestType;

}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
