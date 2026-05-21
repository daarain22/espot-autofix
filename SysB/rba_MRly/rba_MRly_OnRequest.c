/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/**
 * \rba_comp rba_MRly_OnRequest
 * \ingroup rba_MRly
 * \brief Main relay OnRequest
 * The subcomponent is responsible for prolonging the run state of the Ecu to ensure that
 * the main relay can be opened and the sticky diagnosis of the main relay is finished.
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_MRly.h"
#include "rba_MRly_Cfg_SchM.h"
#include "rba_MRly_PBcfg.h"
#include "rba_MRly_Prv.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/**
 * @brief Check if main relay has finished
 * The main relay has finished depends on the PostBuild configuration
 * of rba_MRly_Ctrl_SwitchBehaviour and is necessary to go further to shutdown.
 *
 */
FUNC(boolean, RBA_MRLY_CODE) rba_MRly_OnRequest_Finished(void)
{
    boolean retval = FALSE;
    rba_MRly_Ctrl_Cfg_SwitchBehaviour_ten SwitchBehaviour_en;

    /* Get MRly Switch behaviour information*/
    SwitchBehaviour_en = rba_MRly_Pbcfg_Get_Ctrl_SwitchBehaviour();
    /* check if main relay has finished */

    /* Configuration set to callout or OpenInPrepareShutdown or Wait*/

    if (( SwitchBehaviour_en == rba_MRly_Ctrl_Cfg_CallOut_e )||( SwitchBehaviour_en == rba_MRly_Ctrl_Cfg_OpenInWait_e )|| ( SwitchBehaviour_en == rba_MRly_Ctrl_Cfg_OpenInPrepareShutdown_e ))
    {
        rba_MRly_Ctrl_States_ten   rba_MRly_Ctrl_GetTemp = rba_MRly_Ctrl_Get();
        rba_MRly_Diag_StickyDiagStatus_ten rba_MRly_Diag_GetDiagStatusTemp = rba_MRly_Diag_GetDiagStatus();

        if ((rba_MRly_Ctrl_GetTemp == rba_MRly_Ctrl_Open_e) && (rba_MRly_Diag_GetDiagStatusTemp == rba_MRly_Diag_Finished_e))
        {
            retval = TRUE;
        }
        else
        {
            retval = FALSE;
        }
    }
    /* If configured to always on */
    else
    {
        retval = TRUE;
    }
    return retval;
}

#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

