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
#include "dsmaux_inf.h"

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
 * Triggerhandling for postdrive.
 *
 * This function sets trigger HLC driving cycle if engine start has happened before. Besides, this
 * will also compute the new status of DSMAUX_stDCy (The regular update of DSMAUX_stDCy is done
 * within BG task by DSMAUX_Proc. So, an immediate update even without BG task run is forced this
 * way)
 *
 * \param       void
 * \return      void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Postdrive(void)
{
    if(DSMAUX_stStrtEnd != FALSE)
    {
        DSM_SetTrigger(DTRG_DrivingCycleHLC);
        DSM_SetTrigger(DTRG_SimilarCondHLC);
    }

    /* DSMAUX_DCY_NEW: Waiting for Engine Start/ Ready for Driving
     * Engine start never occurred this DCY,continue unqualified driving cycle */
    if(DSMAUX_stDCy == DSMAUX_DCY_NEW)
    {
        /* The cycle ended without qualification by engine start,
         * It is an operation cycle. The following reinit continues the current OBD DCY */
        DSMAUX_stDCy = DSMAUX_DCY_OPCYC;
    }
    /* DSMAUX_DCY_QUALIFIED: engine start occurred but no DCy-end, bookkeeping continue DCY
     * in case of reset - prevent start of new DCy */
    else if(DSMAUX_stDCy == DSMAUX_DCY_QUALIFIED)
    {
        /* first DSM Postdrive stage completed, so consider also DCy as completed.
         * go to DSMAUX_DCY_COMPLETE to wait for next DSM reinit.
         * Remark: If a DSM ReInit or a Reset comes now or later (intended reset with T15 On
         * (SYC_T15POSTPREDRV_SWRST_SY==1 or recovery reset) then a New DCy is started.
         * In contrast a recovery reset from SYC_DRIVE state will not trigger a New DCy */
        DSMAUX_stDCy = DSMAUX_DCY_COMPLETE;

    }
    else
    {
        /* satisfy MISRA */
    }

    /* Update output message */
    DSMAUX_MsgCopy();
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
