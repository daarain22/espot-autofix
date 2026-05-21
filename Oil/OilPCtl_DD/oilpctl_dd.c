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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

#define __OILPCTL_DD_C     /* Used by own header to determine that it is included by its owner.   */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/

#include "common.h"
#include "oilpctl_dd_inf.h"
/**************************************************************************************************/
/*                                                                                                */
/* VARIABLES:                                                                                     */
/*                                                                                                */
/**************************************************************************************************/




/**************************************************************************************************/
/* Function Name        : OilPCtl_DD_Proc()                                                       */
/* Function description : This process performs the following actions                             */
/*                          -- Output the OilPCtl status                                          */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/**************************************************************************************************/

void OilPCtl_DD_Proc(void)
{
    bool                       stPs;                      /* output value for oilpctl                 */
    uint8                      stPwrStgDiaEna;            /* powerstage diagnosis status check        */
    uint8                      stDSQ;                     /* Digital signal quality for the actuator  */
    static DevLib_DigOutStat_t Oil_DigOutStatStruct;  /* structure for power stage error handling */

    /* Initiallise the signal quality to all OK */
    stDSQ = DSM_QUAL_ALL_OK;
    stPs = (bool) Oil_bPSwtVlvCtl;                        /* get state from Oil_bPSwtVlvCtl        */
    stPwrStgDiaEna = (uint8)(DevLib_stPwrStgEnaCond & Oil_stPsDiaDisbl_C);
                                                      /* check if diagnosis should be disabled    */

    /* Substitute the request status with actuator test (if active) request value */
    ATS_SubsVal8(&stPs, Oil_O_D_ATS);

    /* Update the Signal quality state if tester demand is active */
    if (ATS_GetStatus(Oil_O_D_ATS) == ATS_ST_ACT )
    {
        stDSQ = DSM_QUAL_TESTER;
    }

    DevLib_DigOutErrHndlr( Dio_GetErrorInfo(OILPCTL_O_D), /* Diagnosis information for the Ps.       */
                           stPwrStgDiaEna,                /* Switch to disable Ps diagnosis          */
                           OILPCTL_O_D,                   /* Digital output signal name              */
                           DFC_OilPCtlSCB,                /* DFC for short circuit to battery error  */
                           DFC_OilPCtlSCG,                /* DFC for short circuit to ground error   */
                           DFC_OilPCtlOL,                 /* DFC for open load error                 */
                           DFC_OilPCtlOT,                 /* DFC for over temperature error          */
                           &Oil_DigOut,                   /* Parameter structure                     */
                           &Oil_DigOutStatStruct,         /* Static structure                        */
                           DT );                          /* Process scheduling time DT              */

    if (((bool)(DevLib_stPwrStgEnaCond & Oil_stPsDisbl_C)) /* deactivation condition powerstage   */
        || (SrvB_GetBit(Oil_DigOutStatStruct.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) != 0))
    {
        Dio_SwitchOffFunc((Dio_Signal_t)OILPCTL_O_D); /* call the DIO shut-off function           */
        stPs = FALSE;                                 /* set output value to zero                 */

        /* SET the signal quality to INVALID */
        stDSQ = DSM_QUAL_INVALID;
    }
    else
    {
        Dio_Set(OILPCTL_O_D,                          /* selected power stage                     */
             stPs);                                   /* output value                             */
    }

    /* Return the value passed to the actuator to the ATS function */
    ATS_UpdActrVal8(stPs, Oil_O_D_ATS);

    Oil_stPs = stPs;                              /* actuator output value                    */

    /* Report the Signal Quality to the DSM */
    DSM_RepSignalQuality(DSQ_OilPCtl, stDSQ);
}
