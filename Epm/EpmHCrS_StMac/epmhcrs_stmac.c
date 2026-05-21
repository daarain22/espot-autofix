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
  *    Administrative Information (automatically filled in by [N]estor)   *
  *************************************************************************
  *
  * $Filename__:$
  *
  * $Author____:$
  *
  * $Function__:$
  *
  *************************************************************************
  * $Repository:$
  * $User______:$
  * $Date______:$
  * $Class_____:$
  * $Name______:$
  * $Variant___:$
  * $Revision__:$
  * $Type______:$
  * $State_____:$
  *************************************************************************
  *
  * $FDEF______:$
  *
  *************************************************************************
  * Points to be taken into consideration when/if the C-module is modified:
  *
  * $LinkTo____:$
  *
  *************************************************************************
  * List Of Changes
  *
  * $History$
  *
  *************************************************************************
 </RBHead>*/


 /* Include Headerfiles                                                  */
 /* ===================                                                  */

#include "common.h"
#include "epmhcrs_stmac_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */



/*
****************************************************************************************************
 * EpmHCrS_KeepDGISync
 * This function triggers transition from/to state KEEPDGISYNC of state machine upon request
 * from upper layer
 *
 * \param           flag: TRUE  - enter state KEEPDGISYNC after next driver reset
 *                        FALSE - leave state KEEPDGISYNC (transition to GAPFOUND)
 * \return          none
****************************************************************************************************
*/

#if (EPM_KEEPDGISYNC_SC == 1)
void EpmHCrS_KeepDGISync (bool stKeepDGISync)
{
    EpmHCrS_stKeepDGISync = stKeepDGISync;
}
#endif

/*
 ***************************************************************************************************
 * EpmHCrS_DisblNewSync
 *
 * The function disables or enables the new synchronization for the crankshaft wheel
 *
 * \param           flag: TRUE  - new synchronization disabled
 *                        FALSE - new synchronization enabled
 * \return          none
 ***************************************************************************************************
 */
void EpmHCrS_DisblNewSync (bool stDisblNewSync)
{
    EpmHCrS_stDisblNewSync = stDisblNewSync;
}



/*
 ***************************************************************************************************
 * EpmHCrS_RstDrvSigErr
 *
 * This function is called when driver is reset because of signal error
 *
 *
 * \param           none
 * \retval          none
 ***************************************************************************************************
 */

void EpmHCrS_RstDrvSigErr (uint8 stSigErrPos, bool swtNewSetUp)
{
    // reset driver state to HALT
    EpmHCrS_stSigMode = HALT;
    // set request for reset of counters with absolute position reference
    if (Epm_SensTypCrS == DGI)
    {
        EpmHCrS_swtCntrPosRst = swtNewSetUp;
    }
    else
    {
        EpmHCrS_swtCntrPosRst = TRUE;
    }
    // set request for new setup of interrupts and DMA
    EpmHCrS_swtIntrptSetUp = swtNewSetUp;
    // indicate reason of driver reset
    EpmHCrS_stSigErr |= (uint16)(1 << stSigErrPos);
}
