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
#include "dsq_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Number of available  measurement points */
#define  DSQ_NUM_MP_MAX   (((DSM_ctCfgDSQMax - DSM_ctCfgDFCMax)/ 16) + 1 )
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
 * \param    void
 * \return   void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSQ_Meas_Proc(void)
{
#if DSM_CONF_SUP_DSQ_STCLCT == 1
    /* loop variable for reference of collection measurment point to calculate, must be static
       because it is incremented only by one per call */
    static uint8 ctMP;


    uint32 stDSQMP;                       /* temporary buffer for assembling the mp               */
    uint16 i;                             /* index for loop                                       */

    ctMP++;                               /* increment index for processing */
    ctMP %=  (uint8) DSQ_NUM_MP_MAX;      /* and handle overflow. By this sequence the function
                                             is independent from the initialization value of the
                                             counter variable and also tolerant against
                                             disturbances                                         */

    /* scan the FIDs for one measurement points */

    stDSQMP = 0;                           /* init temporary buffer                               */

    for(  i = (uint16) (ctMP * 16);          /* from first DSQ assigned to mp                     */
          i < (uint16) ((ctMP + 1) * 16);    /* to last possible DSQ assigned to mp  the DSQ
                                              limit is checked within the loop to make shift
                                              easy                                                */
          i++)
    {
        /* if DSQ is existing  */
        if(i < (DSM_ctCfgDSQMax - DSM_ctCfgDFCMax))
        {
            /* if DSQ is not all ok */
            if(DSQ_st[i] != DSM_QUAL_ALL_OK )
            {
                stDSQMP |= 0x10000u; /* set one bit above the output region. After 16 shifts
                                        this will be  Bit 0, the last bit is at least shifted
                                        by 1 so it will be in position 15 afterwards              */

            }
        }
        /* shift right by one , unconditinal also for not used or not defect bits */
        stDSQMP = stDSQMP >> 1;
    }
    DSQ_stClct_mp[ctMP] = (uint16) stDSQMP;
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
