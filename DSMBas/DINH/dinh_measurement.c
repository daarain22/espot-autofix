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

#include "common.h" /* Project definitions                                                      */
#include "dinh_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Number of available  measurement points */
#define  DINH_NUM_MP_MAX   ((DSM_ctCfgFIdMax/ 16u) + 1u )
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
 * Output of DFC collection measurement points.
 *
 * For each calling one collection measurement point is calculated. Each collection measurement
 * point contains the status of 16 fault checks (one bit for each fault check). Only one
 * measurement point is calculated per call to keep runtime low.
 *
 * In addition, this process also invokes the function that updates the Service $07 visibility
 * flags of the FIds and DSQs.
 * Therefore this process must run in context of central cooperative DSM actor.
 *
 * \param    void
 * \return   void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_Meas_Proc(void)
{
#ifdef DSM_CONF_SUP_DINH_STCLCT
#if DSM_CONF_SUP_DINH_STCLCT == 1
    /* loop variable for reference of collection measurment point to calculate, must be static
       because it is incremented only by one per call */
    __PRAGMA_USE__dsm__1_5ms__RAM__x8__START
    static uint8 ctMP;
    __PRAGMA_USE__dsm__1_5ms__RAM__x8__END


    uint32 stFIdMP;                         /* temporary buffer for assembling the mp               */
    uint16 i;                               /* index for loop                                       */
    uint16 stFId;

    ctMP++;                               /* increment index for processing */
    ctMP %=  (uint8) DINH_NUM_MP_MAX;     /* and handle overflow. By this sequence the function
                                             is independent from the initialization value of the
                                             counter variable and also tolerant against
                                             disturbances                                         */

    /* scan the FIDs for one measurement points */

    stFIdMP = 0;                           /* init temporary buffer                               */

    for(  i =  ((uint16)ctMP * 16u);        /* from first FId assigned to mp                     */
          i <  (((uint16)ctMP + 1u) * 16u);  /* to last possible FId assigned to mp  the FId
                                              limit is checked within the loop to make shift
                                              easy                                                */
          i++)
    {
        /* if FId is existing  */
        if(i < DSM_ctCfgFIdMax)
        {
            stFId = DINH_stFId[i]; /* Get the inhibit state of the FId  */

            /* if FId is inhibited */
            if(stFId != (stFId | (DINH_TRIPPRM_MSK | DINH_CTINHSRCPRM_MSK)))
            {
                stFIdMP |= 0x10000u; /* set one bit above the output region. After 16 shifts
                                        this will be  Bit 0, the last bit is at least shifted
                                        by 1 so it will be in position 15 afterwards              */

            }
        }
        /* shift right by one , unconditinal also for not used or not defect bits */
        stFIdMP = stFIdMP >> 1u;
    }
    DINH_stClctFId_mp[ctMP] = (uint16) stFIdMP;
#endif
#endif

    /* Update the Service7 visibility flags for FIds and DSQs */
    DINH_UpdtSrv7Vis();
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
