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
#include "ats_inf.h"
#include "ats_priv.h"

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
 * ATS_SubsVal - Substitutes the actuator value with the intervention value if the test is active
 *
 * The function checks whether the test is active and if so, it replaces the given actuator value
 * with the ATS intervention value which is stored in the ATS actuator value array.
 * In any case it writes the (new) actuator value into the ATS actuator value array.
 *
 * \param   sint16*   ActrVal       - pointer to actuator value which is to be substituted
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_SubsVal (sint16 *ActrVal, uint8 numActrID)
{
    /* If the test is active and TRUE condition from ASW, so we do the substitution */
    if (ATS_GetStatus(numActrID) == ATS_ST_ACT)
    {
	if (ATS_GetEnaCond(numActrID) != FALSE)
	{
		*ActrVal = ATS_IntvVal[numActrID];
	}
    }
    /* else the test is not active, leave the actuator value unchanged */

    /* write the actual actuator value into the internal array */
    ATS_UpdActrVal(*ActrVal, numActrID);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END


/**
 ***************************************************************************************************
 * ATS_SubsVal_ASCETS16 - Substitutes the actuator value with the intervention value if the test is active
 *
 * The function is used for codegeneration with ASCET
 * The function checks whether the test is active and if so, it replaces the given actuator value
 * with the ATS intervention value which is stored in the ATS actuator value array.
 * In any case it writes the (new) actuator value into the ATS actuator value array.
 *
 * \param   sint16    ActrVal       - value which is to be substituted
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
sint16 ATS_SubsVal_ASCETS16 (sint16 ActrVal, uint8 numActrID)
{

    /* If the test is active and TRUE condition from ASW, so we do the substitution */

    if (ATS_GetStatus(numActrID) == ATS_ST_ACT)
    {
	if (ATS_GetEnaCond(numActrID) != FALSE)
	{
		ActrVal = ATS_IntvVal[numActrID];
	}

    }

    /* else the test is not active, leave the actuator value unchanged */

    /* write the actual actuator value into the internal array */
    ATS_UpdActrVal(ActrVal, numActrID);

    /* return the value, that is written in internal array */
    return (ActrVal);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END


/**
 ***************************************************************************************************
 * ATS_SubsVal_ASCETU16 - Substitutes the actuator value with the intervention value if the test is active
 *
 * The function is used for codegeneration with ASCET
 * The function checks whether the test is active and if so, it replaces the given actuator value
 * with the ATS intervention value which is stored in the ATS actuator value array.
 * In any case it writes the (new) actuator value into the ATS actuator value array.
 *
 * \param   uint16    ActrVal       - value which is to be substituted
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint16 ATS_SubsVal_ASCETU16 (uint16 ActrVal, uint8 numActrID)
{
    return((uint16)ATS_SubsVal_ASCETS16 ((sint16)ActrVal, numActrID));
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END




#if ATS_U16_SUPPORT > 0

/**
 ***************************************************************************************************
 * ATS_SubsValu16 - Substitutes the actuator value with the intervention value
 * if the test is active
 *
 * The function checks whether the test is active and if so, it replaces the given actuator value
 * with the ATS intervention value which is stored in the ATS actuator value array.
 * In any case it writes the (new) actuator value into the ATS actuator value array.
 *
 * \param   uint16*   ActrVal       - pointer to actuator value which is to be substituted
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_SubsValu16 (uint16 *ActrVal, uint8 numActrID)
{
    void *tempActrval;
    sint16 *ActrVals16;
    tempActrval = ActrVal;
    ActrVals16 = tempActrval;
    ATS_SubsVal (ActrVals16, numActrID);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#endif
