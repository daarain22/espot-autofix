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

#if ATS_RCCACT_SC > 0
#ifdef ATS_RCC_SUPPORT
#if ATS_RCC_SUPPORT > 0
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Function Name        : ATS_RCC_Proc_Ini()                                                       *
 * Function description : This process checks the Remote Control activity in previous reset        *
 *                                                                                                 *
 * Input parameters     : Name                 Description                                         *
 *                                                                                                 *
 *                                                                                                 *
 * Return value         : Name                 Description                                         *
 *                        ATS_stRCCInit        Status of Remote Control activity in previous reset *
 *                                                                                                 *
 ***************************************************************************************************
 */

/* start of initialisation process */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_RCC_Proc_Ini(void)
{

    /* Remote Control was on in the previous driving cycle */
    ATS_stRCC = ATS_RCC_LOCK;

}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
/* end of initialisation process */

/**
 ***************************************************************************************************
 * ATS_RCC_Proc - This is the process for the RCC-Functionality
 *
 * This process calls the function ATS_SetIntvValEx
 * with the values from the corresponing calibration labels.
 *
 * \param   void
 * \retval  void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_RCC_Proc (void)
{

    switch(ATS_stRCC)
    {
        case ATS_RCC_LOCK:
            /* RCC is locked until main switch is off for one time */
            if(ATS_stRCCToolOn_C == 0)
            {
                ATS_stRCC = ATS_RCC_OFF;
            }
            break;
        default:
            /* Enable or disable RCC */
            if(ATS_stRCCToolOn_C == 0)
            {
                ATS_stRCC = ATS_RCC_OFF;
            }
            else
            {
                ATS_stRCC = ATS_RCC_ON;
            }
            break;
    }
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : ATS_RCC_Funk()                                                           *
 * Function description : Remote control Global Callback function                                  *
 *                                                                                                 *
 * Input parameters     : Name                 Description                                         *
 *                        numActrID                 actuator or sensor ID                               *
 *                                                                                                 *
 * Return value         : Name                 Description                                         *
 *                        stRCC                Enable RCC functionality                            *
 *                                                                                                 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint8 ATS_RCC_Funk(uint8 numActrID)
{
    uint8 stRCC;
    const ATS_RCCData_s* ptrRCCData;

    stRCC      = FALSE;
    ptrRCCData = ATS_GetRCCConfigByID(numActrID);

    /* check if RCC is enabled */
    if ((ATS_stRCC == ATS_RCC_ON) && (ptrRCCData->RCCEna_C != FALSE))
    {
        /* to the RCC intervention */
       (void) ATS_SetIntvValEx (ptrRCCData->RCCVal_C, TRUE, numActrID, FALSE);
        ATS_TstStatusRCC[numActrID] = ATS_ST_RCC_INTV_ON;
    }
    else
    {
        /* if RCC is disabeld but test intervention already active disable it */
        if(ATS_TstStatusRCC[numActrID] != ATS_ST_RCC_INTV_OFF)
        {
            /* switch RCC on if allowed */
            stRCC = ATS_SetIntvValEx (ptrRCCData->RCCVal_C, FALSE, numActrID, FALSE);
            ATS_TstStatusRCC[numActrID] = ATS_ST_RCC_INTV_OFF;
            stRCC = TRUE;
        }
    }

    return stRCC;
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#endif
#endif
#endif
