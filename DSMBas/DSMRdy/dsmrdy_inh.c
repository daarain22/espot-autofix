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
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dsmrdy_inf.h"


#ifndef DSMRDY_INHP41_SY
    #error >>>> 'DSMRDY_INHP41_SY' not defined!
#endif


#if (DSMRDY_INHP41_SY > 0)

/* to simplify the configuration this subroutine is (conditionally) called from DSMRdy_ScanProc
   instead of the OS itself (easy configuration by system constant  DSMRDY_INHP41_SY  only    */

/**
 ***************************************************************************************************
 *
 * DSMRdy_Inh41     sets (PID41)disable for all, by tester visible faults inhibited DFCs
 *
 *                  This function scanns all fids, which compute a DFC
 *                  If the FId is inhibited by a tester visible fault the final flag (PID41 disable)
 *                  is set.
 *
 * \param           void
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_Inh41(void)
{
    static uint16 P41_idxEntry;     /* Index of FID list, which calculate (at least) a DFCs      */
    uint   numDFC;                  /* DFC number /index; type calling DSMRdy_Disable()          */

    /*********************************************************************************************/
    /* even if DSM_ctRelFIDCalcDFC == 0 no illegal value is used - no action on setting to 0 */

    if(P41_idxEntry < DSM_ctRelFIDCalcDFC)
    {
        /* if FId is inhibited by a mode 7 visible entry                     */
        if (DINH_GetFIdSrv7Visibility(DSM_CalcByFID[P41_idxEntry]) > 0u)
        {
            /* announce calculated DFC as disabled   */
            numDFC = DSM_CalcedDFC[P41_idxEntry];
            DSMRdy_Disable(numDFC);
        }
        P41_idxEntry ++;
    }
    else
    {
        P41_idxEntry = 0;
    }

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#endif
