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
#include "common.h"         /* Project definitions */
#include "dsched_inf.h"

/*
 ***************************************************************************************************
 * ==> Scheduler interfaces
 ***************************************************************************************************
 */

/**
 **************************************************************************************************
 * This method will return the current ready bit of the scheduler state for the given FID.
 * \param        FId Name / Reference (type protected)
 * \return       ready state (false if ready was reset else true)
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSCHED_getReadyPub(DSM_FIdType fid)
{
    uint retval;

    if((fid).id < DSCHED_numFIdMaxNoAckn)
    {
        retval = (((DSCHED_St[(fid).id] & (DSCHED_StType)DSCHED_PHY_MSK) != (DSCHED_StType)0) ? 1u : 0u);
    }
    else
    {
        /* mode C (inhibit only) is treated as always ready */
        retval = 1u;
    }

    return (retval);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will return the current active bit of the scheduler state for the given FID.
 * \param        FId Name / Reference (type protected)
 * \return       active state (true if active else false)
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSCHED_getActivePub(DSM_FIdType fid)
{
    uint retval;

    if((fid).id < DSCHED_numFIdMaxAckn)
    {
        retval = (((DSCHED_St[(fid).id] & (DSCHED_StType)DSCHED_ACT_MSK) != (DSCHED_StType)0) ? 1u : 0u);
    }
    else
    {
        /* mode B, C (inhibit only) are always not active - only mode A might be active  */
        retval = 0u;
    }

    return(retval);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 *  This method will set the ready bit in the scheduler status, for the given FID.
 * \param        FId Name / Reference (type protected)
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_setReady(DSM_FIdType fid)
{
    if((fid).id < DSCHED_numFIdMaxNoAckn)
    {
        /* MISRA RULE 43 VIOLATION: direct bit operation */
        DSM_LCK_START(); /* begin atomic (interrupt lock) */
        DSCHED_St[(fid).id] = (uint8)(DSCHED_St[(fid).id] | DSCHED_PHY_MSK);
        DSM_LCK_END(); /* end atomic (interrupt lock) */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will cancel the ready bit in the scheduler status, for the given FID.
 * Also clear scd (scheduler enable)  and zol (scheduler raw enable) bit.
 * \param        FId Name / Reference (type protected)
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_resetReady(DSM_FIdType fid)
{
    if((fid).id < DSCHED_numFIdMaxNoAckn)
    {
        /* MISRA RULE 37 VIOLATION: direct bit operation */
        DSM_LCK_START(); /* begin atomic (interrupt lock) */
        DSCHED_St [(fid).id] = (DSCHED_St [(fid).id] & (DSCHED_StType)(~DSCHED_PHY_MSK));
        /* reset the scheduled bit directly without additional inline or macro to avoid the
           visibility of the interface for public use */
        DSCHED_St[(fid).id] = (DSCHED_St[(fid).id] & (DSCHED_StType)(~DSCHED_SCD_ZOL_MSK));
        DSM_LCK_END(); /* end atomic (interrupt lock) */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will set the active bit in the scheduler state for the given FID.
 * \param        FId Name / Reference (type protected)
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_setActive(DSM_FIdType fid)
{
    if((fid).id < DSCHED_numFIdMaxNoAckn)
    {
        DSM_LCK_START(); /* begin atomic (interrupt lock) */
        DSCHED_St[(fid).id] = ((DSCHED_St[(fid).id]) | DSCHED_ACT_MSK);
        DSM_LCK_END(); /* end atomic (interrupt lock) */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will cancel the active bit in the scheduler state for the given FID.
 * \param        FId Name / Reference (type protected)
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_resetActive(DSM_FIdType fid)
{
    if((fid).id < DSCHED_numFIdMaxNoAckn)
    {
        /* MISRA RULE 37 VIOLATION: direct bit operation */
        DSM_LCK_START(); /* begin atomic (interrupt lock) */
        DSCHED_St[(fid).id] = ((DSCHED_St[(fid).id]) & (DSCHED_StType)~(DSCHED_ACT_MSK));
        DSM_LCK_END(); /* end atomic (interrupt lock) */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will set the sleep bit in the scheduler state for the given FID.
 * \param        FId Name / Reference (type protected)
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_setSleep(DSM_FIdType fid)
{
    if((fid).id < DSCHED_numFIdMaxNoAckn)
    {
        DSM_LCK_START(); /* begin atomic (interrupt lock) */
        DSCHED_St [(fid).id] = ((DSCHED_St[(fid).id]) | DSCHED_LCK_MSK);
        DSM_LCK_END(); /* end atomic (interrupt lock) */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will cancel the sleep bit in the scheduler state for the given FID.
 * \param        FId number
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_resetSleep(uint fid)
{
    /* MISRA RULE 37 VIOLATION: direct bit operation */
    DSM_LCK_START(); /* begin atomic (interrupt lock) */
    DSCHED_St [fid] = ((DSCHED_St [fid]) & (DSCHED_StType)~(DSCHED_LCK_MSK));
    DSM_LCK_END(); /* end atomic (interrupt lock) */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will set the zol bit (= raw Scheduling) in the scheduler status, for the given FID.
 *
 * \param        FId number
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_setSched(uint fid)
{
    DSM_LCK_START(); /* begin atomic (interrupt lock) */
    DSCHED_St[fid] = (DSCHED_St[fid] | DSCHED_ZOL_MSK);
    DSM_LCK_END(); /* end atomic (interrupt lock) */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will reset the zol (raw scheduler status and the scd bit in the scheduler status,
 * for the given FID.
 *
 * \param        FId number
 * \return       Raw scheduling status
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_resetSched(uint fid)
{
    /* MISRA RULE 37 VIOLATION: direct bit manipulation */
    DSM_LCK_START(); /* begin atomic (interrupt lock) */
    DSCHED_St[fid] = (DSCHED_St[fid] & (DSCHED_StType)~(DSCHED_SCD_ZOL_MSK));
    DSM_LCK_END(); /* end atomic (interrupt lock) */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will set the scd bit in the scheduler status, for the given FID.
 * \param        FId number
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_setPermission(uint fid)
{
    DSM_LCK_START(); /* begin atomic (interrupt lock) */
    DSCHED_St[fid] = (DSCHED_St[fid] | DSCHED_SCD_MSK);
    DSM_LCK_END(); /* end atomic (interrupt lock) */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 **************************************************************************************************
 * This method will reset the scd bit in the scheduler status, for the given FID.
 * \param        FId number
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_resetPermission(uint fid)
{
    /* MISRA RULE 37 VIOLATION: direct bit manipulation */
    DSM_LCK_START(); /* begin atomic (interrupt lock) */
    DSCHED_St [fid] = (DSCHED_St [fid] & (DSCHED_StType)~(DSCHED_SCD_MSK));
    DSM_LCK_END(); /* end atomic (interrupt lock) */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 **************************************************************************************************
 * This method will return TRUE if the inhibit bit is set
 * in the status of the given FID. Otherwise it will return FALSE.
 *
 * The same function but with fid as simple uint parameter is provided
 * within the protected file for quick internal use.
 * \param        FId Name / Reference (type protected)
 * \return       True if fid is inhibited, otherwise false
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSCHED_getInhib(DSM_FIdType fid)
{
    uint16  numFId;
    uint16  stFId;
   
    numFId = fid.id;                    /* Get the FId number */
    stFId = DINH_stFId[numFId];         /* Get the inhibit status */
    /* return true in case of FID is locked by DINH*/
    return ((stFId != (stFId | ( DINH_TRIPPRM_MSK | DINH_CTINHSRCPRM_MSK))) ? 1u : 0u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
