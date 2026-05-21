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
 * $Filename$ 
 * 
 * $Author$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name$ 
 * $Variant___:$ 
 * $Revision$ 
 * $Typ$ 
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
#include "dsched_inf.h"


/*
 ***************************************************************************************************
 *                 Check of system constants used in this module
 ***************************************************************************************************
*/

#ifndef DSCHED_PRIOACTVJMP_SY
    #error >>>> 'DSCHED_PRIOACTVJMP_SY' undefined!
#endif

#ifndef DSCHED_PRIOPHYSURGENCY_SY
    #error >>>> 'DSCHED_PRIOPHYSURGENCY_SY' undefined!
#endif

#ifndef DSCHED_PRIORMPCALC_SY
    #error >>>> 'DSCHED_PRIORMPCALC_SY' undefined!
#endif

#ifndef DSCHED_RATECALC_SY
    #error >>>> 'DSCHED_RATECALC_SY' undefined!
#endif

#ifndef DSCHED_WTT_SY
    #error >>>> 'DSCHED_WTT_SY' undefined!
#endif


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
 * Initialise scheduler.
 *
 * purpose :   This process will initialise all the required scheduler data.
 *
 *             The functionality to copy the old tested flags is not contained, because
 *             this flags are not available. If the flags are really needed, additional storage
 *             must be created for the EEPROM handler.
 *
 * notes   :   ??????? The reset monitor has the default setting of external (normal)
 *             reset. Any other detectable reset will overwrite this setting.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void  DSCHED_Init ( void)
{
    uint     fid;      /* loop variable for FId access */

    /* init pointers to calibration */
    DSCHED_SetCalPt();

    /* reset all scheduler state flags */
    for ( fid = 1; fid < DSCHED_numFIdMaxNoAckn; fid++)
    {
        DSM_LCK_START(); /* begin atomic (interrupt lock) */
        DSCHED_St[fid] = DSCHED_RESET;
        DSM_LCK_END(); /* end atomic (interrupt lock) */

#if (DSCHED_PRIOPHYSURGENCY_SY != 0)
        /* Clear physical priority */
        DSCHED_PhysPrio [ fid ] = 0;
#endif

#if ((DSCHED_PRIORMPCALC_SY != 0) && (DSCHED_PRIOACTVJMP_SY != 0))
        /* Clear ramp priority */
        DSCHED_RmpPrio [ fid ] = DSCHED_GetRmpIniPrio(fid);
#endif

        /* Clear dynamic priority */
        DSCHED_DynPrio [ fid ] = 0;

#if (DSCHED_RATECALC_SY != 0)
        /* init active and passive rate times */
        DSCHED_TiPas[fid] = DSCHED_GetSetPointRatePas(fid);
        DSCHED_TiActv[fid] = DSCHED_GetSetPointRateActv(fid);
#endif
    }


#if (DSCHED_WTT_SY != 0)
    /* init window time table handling */
    if ( DSCHED_GetWTTStrt() < DSCHED_GetWTTEnd())    /* set current pointer */
    {
        /* there are entries to process, set start index */
        DSCHED_idxWTTAct = (uint16)DSCHED_GetWTTStrt();
    }
    else
    {
        /* set index behind end to suppress wtt handling */
        DSCHED_idxWTTAct = (uint16)((uint16)DSCHED_GetWTTEnd() + 1);
    }
    DSCHED_tiWTT = 0;   /* reset driving cycle counter */
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
