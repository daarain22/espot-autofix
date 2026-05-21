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

#ifndef HESRV_HETYP_SY
    #error >>>> 'HESRV_HETYP_SY' not defined!
#else
  #ifndef HESRV_MASTERSLAVE
    #error >>>> 'HESRV_MASTERSLAVE' not defined!
  #endif
#endif

#ifndef DSCHED_COEOM_SY
    #error >>>> 'DSCHED_COEOM_SY' undefined!
#else
    #ifndef DSCHED_COEOMEXT_SC
        #error >>>> 'DSCHED_COEOMEXT_SC' undefined!
    #endif
#endif

#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' undefined!
#else
    #ifndef CMBTYP_DS
        #error >>>> 'CMBTYP_DS' undefined!
    #endif
#endif

#ifndef DSCHED_PRIOPHYSURGENCY_SY
    #error >>>> 'DSCHED_PRIOPHYSURGENCY_SY' undefined!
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
 * Assures GDI-Mode or drive mode is feasible for all scheduled FID.
 *
 *     set fid permissions regarding scheduler result and current gdi or drive mode
 *         1 -  compute current mode (including mode transition)
 *         2 -  copy scheduler result to permission if gdi or drive mode feasible
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if ((DSCHED_COEOM_SY != 0) || (CMBTYP_SY == CMBTYP_DS))
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_OpModeFlt(void)
{
    uint fid;           /* loop variable */
#if (DSCHED_COEOM_SY != 0)
    uint32 stOpMode;    /* local buffer for actual operation mode after translation */
    if (DSCHED_stSelOpMode > 0u)
    {
        /* instable active, assign not stable mode */
        stOpMode = DSCHED_OP_MODE_TRANSITION;
    }
    else
    {
        /* current operation mode after translation */
        #if (DSCHED_COEOMEXT_SC > 0)
            stOpMode = DSCHED_GetCoOpMode32();
        #else
            stOpMode = (uint32)DSCHED_GetCoOpMode();
        #endif
    }
#endif

    for (fid=1; fid < DSCHED_numFIdMaxNoAckn; fid++)
    {

            if (DSCHED_getSched(fid) > 0u)
            {
#if (DSCHED_COEOM_SY != 0)
    /* GDI and CMBTYP_DS (improbable case, but considered to increase robustness) */
    #if (CMBTYP_SY == CMBTYP_DS)
        if ((DSCHED_CoEOMCmpSt(fid, stOpMode) > 0u)     /* extended operation mode suitable */
/* MISRA RULE 13.5 VIOLATION: There are no side effects since the function calls have
                                           no other purpose than query of the actual status   */		
            &&(((uint)DSCHED_GetDrvModeMsk(fid) == 0)   /* and drive mode don't care        */
/* MISRA RULE 13.5 VIOLATION: There are no side effects since the function calls have
                                           no other purpose than query of the actual status   */					
                || (((uint)DSCHED_GetDrvModeMsk(fid)    /* or drive mode suitable           */
                     & (uint)DSCHED_stDrvMode) > 0)))

#else
        /* only GDI */
        if  (DSCHED_CoEOMCmpSt(fid, stOpMode) != FALSE)       /* operation mode suitable     */
#endif

#elif (CMBTYP_SY == CMBTYP_DS)
            if   (((uint)DSCHED_GetDrvModeMsk(fid) == 0)  /* and drive mode don't care   */
/* MISRA RULE 13.5 VIOLATION: There are no side effects since the function calls have
                                           no other purpose than query of the actual status   */					
                    || (((uint)DSCHED_GetDrvModeMsk(fid)  /* or drive mode suitable      */
                      & (uint)DSCHED_stDrvMode) > 0))
#endif

            {
                DSCHED_setPermission(fid);
            }
            else
            {
                DSCHED_resetPermission(fid);
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif /*((DSCHED_COEOM_SY != 0) || (CMBTYP_SY == CMBTYP_DS))*/




#if (DSCHED_PRIOPHYSURGENCY_SY != 0)
/**
 **************************************************************************************************
 * This method will set the value defined in urgency in to the Physical Priority of the given fid
 * \param        FId Name / Reference (type protected)
 * \return       none
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_setUrgency(DSM_FIdType fid, uint8 valUrgency)
{
    if((fid).id < DSCHED_numFIdMaxNoAckn)
    {
        DSCHED_PhysPrio[(fid).id] = valUrgency;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif  /*(DSCHED_PRIOPHYSURGENCY_SY != 0)*/

