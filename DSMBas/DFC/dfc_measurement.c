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

#include "common.h"         /* Project definitions                                              */
#include "dfc_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Number of available  measurement points */
#define  DFC_NUM_MP_MAX   ((DSM_ctCfgDFCMax / 16) + 1)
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
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFC_MeasProc(void)
{
#ifdef DSM_CONF_SUP_DFC_STCLCT
#if DSM_CONF_SUP_DFC_STCLCT == 1

    #if DSM_CONF_SUP_DFC_STCLCTLDF == 1
    static uint16 ctDfcLDF;          /* Count of DFCs with LDF set                            */
    #endif
    /* loop variable for reference of collection measurement point to calculate, must be static
       because it is incremented only by one per call */
    static uint8 ctMP;


    uint         stFaultMP;               /* temporary buffer for assembling the mp               */
    uint         stTstMP;                 /* temporary buffer for assembling the mp               */
    uint         stDFC;                   /* buffer for DFC status                                */
    uint         i;                       /* index for loop                                       */

    ctMP++;                               /* increment index for processing */
    if (ctMP >= (uint8) DFC_NUM_MP_MAX)
    {
        ctMP = 0;
        #if DSM_CONF_SUP_DFC_STCLCTLDF == 1
        DFC_ctLDF_mp = ctDfcLDF;
		DFC_ctLDF_msg = ctDfcLDF;
        ctDfcLDF = 0;
        #endif

        #if (DSM_CONF_SUP_DFC_CTTSTD == 1)
        /* No atomic required (though this could be pre-empted by clear) because of the
           number of processing involved and hence the interrupts will be disabled for
           longer. A difference will only be present for a shorter time */
        DFC_ctTstd = DFC_ctTstdTmp;
        /* copy to output message only in cyclic task, not at reInit or clear,
         * and accept the delay. */
        DFC_ctTstd_msg = DFC_ctTstd;

        DFC_ctTstdTmp = 0; /* Reset. No pre-emptive required as a clear and reinit will
                              only reset this message */

        #endif
    }                                     /* and handle overflow. By this sequence the function
                                             is independent from the initialization value of the
                                             counter variable and also tolerant against
                                             disturbances                                         */

    /* scan the checks for one measurement points */

    stFaultMP = 0;                         /* init temporary buffer                               */
    stTstMP = 0;                           /* init temporary buffer                               */

    for(  i = (uint) (ctMP * 16);          /* from first check assigned to mp                     */
          i < (uint) ((ctMP + 1) * 16);    /* to last possible check assigned to mp  the check
                                              limit is checked within the loop to make shift
                                              easy                                                */
          i++)
    {
        /* if check is existing  */
        if(i < (uint) DSM_ctCfgDFCMax)
        {
            stDFC = DFC_st[i];             /* buffer the status of the fault check                */

            /* if check is tested */
            if((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u )
            {
                stTstMP |= 0x10000u; /* set one bit above the output region. After 16 shifts
                                        this will be  Bit 0, the last bit is at least shifted
                                        by 1 so it will be in position 15 afterwards              */
                #if (DSM_CONF_SUP_DFC_CTTSTD == 1)
                /* No atomic required (though this could be pre-empted by clear) because of the
                   number of processing involved and hence the interrupts will be disabled for
                   longer. A difference will only be present for a shorter time */
                DFC_ctTstdTmp++;
                #endif
            }

            /* if check is (debounced) faulty */
            if((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u )
            {
                stFaultMP |= 0x10000u;
                #if DSM_CONF_SUP_DFC_STCLCTLDF == 1
                ctDfcLDF++;       /* Increment Count of DFCs with LDF set                     */
                #endif
            }
        }
        /* shift right by one , unconditional also for not used or not defect bits */
        stFaultMP = stFaultMP >> 1;
        stTstMP   = stTstMP   >> 1;
    }

    #if DSM_CONF_SUP_DFC_STCLCTFLT == 1
    DFC_stClctFault_mp[ctMP] = (uint16) stFaultMP;
    #endif

    #if DSM_CONF_SUP_DFC_STCLCTTST == 1
    DFC_stClctTst_mp[ctMP]   = (uint16) stTstMP;
    #endif

#endif  /* #if DSM_CONF_SUP_DFC_STCLCT == 1 */
#endif  /* #ifdef DSM_CONF_SUP_DFC_STCLCT */

    DFC_DisblMskPtrInit();
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
