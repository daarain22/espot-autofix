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

#ifndef DSCHED_COEOM_SY
    #error >>>> 'DSCHED_COEOM_SY' undefined!
#endif

#ifndef DSCHED_FTI_SY
    #error >>>> 'DSCHED_FTI_SY' undefined!
#endif

#ifndef DSCHED_PRIODFCSTLDF_SY
    #error >>>> 'DSCHED_PRIODFCSTLDF_SY' undefined!
#endif

#ifndef DSCHED_PRIODFCSTTST_SY
    #error >>>> 'DSCHED_PRIODFCSTTST_SY' undefined!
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

#if (DSCHED_WTT_SY != 0)
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
uint16 DSCHED_idxWTTAct;        /* actual working index of windows time table */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
#endif


/**
 ***************************************************************************************************
 *  Process special priority requests Window Time Table and diagnostic tester request.
 *
 *  The Window Time Table is a list of entries, each entry will
 *  contain an absolute time (from start of driving cycle), an
 *  fid and an action code (start/stop). There will be three
 *  indexes, one to the start of the data, one to the end and
 *  the third holding the current position.
 *
 *  On each call the function will continue to process from the
 *  current position until the next time is later than real
 *  time, or the end pointer is reached.
 *
 *  For each entry the function will set or cancel the "W-flag" (Time window)
 *  for the given fid. To set or to clear is defined by
 *  the action field in each entry.
 *
 *  Furthermore during connection of a service tester all FId contained in a calibration list
 *  will be raised in priority by setting the tester flag.
 *
 *
 * \param        void
 * \return       void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_TstReq(void)
{
#if ((DSCHED_WTT_SY != 0)  || (DSCHED_FTI_SY != 0))
    uint idxFId;                                   /* loop variable for function identifiers */
#endif
#if (((DSCHED_PRIODFCSTTST_SY != 0) || (DSCHED_PRIODFCSTLDF_SY != 0)) && (DSCHED_WTT_SY !=0))
    uint idxDFC;                                       /* loop variable for fault checks          */
#endif
#if (DSCHED_FTI_SY != 0)
    uint idxFctTab;                                    /* loop variable for function test table   */
#endif

#if (DSCHED_WTT_SY != 0)
    /**********************************************************************************************/
    /* calculation of window priority */
    /**********************************************************************************************/

    /* WTT is only applied after engine has started */
    if( DSMAUX_stStrtEnd > 0u)
    {
        /* if all active entries have been processed, reset all tester requests to be sure against
           entries which have not assigned a stop to a start */
        if ( DSCHED_idxWTTAct > (uint16)DSCHED_GetWTTEnd())
        {
            for ( idxFId = 1; idxFId < DSCHED_numFIdMaxNoAckn; idxFId++)
            {
                DSCHED_resetWind (idxFId);
            }
        }
        else
        {
            /* There are still entries to process */
            while ( DSCHED_GetWTTTi(DSCHED_idxWTTAct) <=  getDcyTime())
            {
                idxFId = DSCHED_GetWTTFId(DSCHED_idxWTTAct);
                /* if mode is  SET */
                if ( DSCHED_GetWTTMode(DSCHED_idxWTTAct) > 0u )
                {
#if ((DSCHED_PRIODFCSTTST_SY != 0) || (DSCHED_PRIODFCSTLDF_SY != 0))
                    idxDFC = (uint)DSCHED_GetAsgnCheck(idxFId);
                    if (    ( idxDFC == (uint) DFC_NO_DFC)
                         || ( (DFC_st[idxDFC] & DSM_ST_CHECK_INT_TST_MSK) == 0u))
#endif
                    {
                        DSCHED_setWind(idxFId);
                        DSCHED_resetSleep(idxFId);
                    }
                }
                else
                {
                    DSCHED_resetWind(idxFId);
                }

                DSCHED_idxWTTAct++;

                if ( DSCHED_idxWTTAct > (uint16)DSCHED_GetWTTEnd())
                {
                    /* MISRA RULE 58 VIOLATION: migrated GS code contains break here, realisation
                                                without break would cause a lot of overhead    */
                    break;
                }
            }
        }
    }
#endif

#if (DSCHED_FTI_SY != 0)
    /**********************************************************************************************/
    /* process  function tester request (swift test) */
    /**********************************************************************************************/
    /* reset swift bit of dynamic priority for each fid */
    for (idxFId = 1; idxFId < DSCHED_numFIdMaxNoAckn; idxFId++)
    {
        DSCHED_resetSwift(idxFId);
    }

    /* if function tester is connected */
    if (DSCHED_GetStFuncTst() > 0u)
    {
    #if (DSCHED_COEOM_SY != 0)
        uint8    stTmp;
        stTmp = 0;
    #endif

        for (idxFctTab = 0; idxFctTab < DSCHED_numFktTst; idxFctTab++)
        {
            DSCHED_setSwift((uint)DSCHED_xFctTstFId_CA[idxFctTab]);
            DSCHED_resetSleep((uint)DSCHED_xFctTstFId_CA[idxFctTab]);
    #if (DSCHED_COEOM_SY != 0)
            if(DSCHED_getReady((uint)DSCHED_xFctTstFId_CA[idxFctTab]) > 0u)
            {
                stTmp = 1;
            }
    #endif
        }

    #if (DSCHED_COEOM_SY != 0)
        DSCHED_SetStFuncTst(stTmp);
    #endif
    }
    #if (DSCHED_COEOM_SY != 0)
    else
    {
        DSCHED_SetStFuncTst( 0u );
    }
    #endif
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

