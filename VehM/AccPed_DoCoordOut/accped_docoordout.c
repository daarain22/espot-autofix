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

/***************************************************************************************************
 *
 * Description : Limits drivers propulsion demand and provides information as well as backup values
 *               (AccPed_DoCoordOut_Proc)
 *
 * component of: Acceleration Pedal (AccPed)
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "accped_docoordout_inf.h"

/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Description :  Initialization function for AccPed_DoCoordOut_Proc
 *
 * Input messages:   -
 *
 * Output messages:
 *
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehmot__LowSpeed__START
void AccPed_DoCoordOut_Proc_Ini(void)
{
    
    /* Initialisation of overall drive train ratio to avoid problems in the level 2 monitoring */
    AccPed_rTrq = SrvB_MulDiv16(PT_rTrq, VehMot_rTrqDfftl, TRANS_R_RES_REV);
	
}
__PRAGMA_USE__CODE__vehmot__LowSpeed__END
/**
 ***************************************************************************************************
 * Description :  The process AccPed_DoCoordOut_Proc provides all signals which are needed from the
 *                component AccPed. Here, the drivers demand is being calculated. The backup
 *                behaviour in case of accelerator pedal unplausibilities is also included in
 *                AccPed_DoCoordOut_Proc. Furthermore, informations of the component AccPed are
 *                sent by this process.
 *
 * Input messages  : APP_drUnFlt          (Derivative APP unfilterded)
 *                   PT_rTrq              (drivetrain ratio eng - tra output)
 *                   PT_stGrip            (Status drivetrain grip)
 *                   APP_r
 *                   VehMot_rTrqDfftl     (differential tra ratio)
 *
 *
 * Output messages : AccPed_nMax               (Maximum rotation speed set by Accped in case of
 *                                             error detection in the accelerator pedal)
 *                   AccPed_nMin               (Minimal rotation speed deman of the drivers demand
 *                                              in case of an accelerator pedal error)
 *                   AccPed_rTrq               (Overall drive train ratio eng-wheel)
 *                   AccPed_stMS               (Status mastershift. Set to true in case of mastershift)
 *                   AccPed_stNSetP            (Status of engine speed demand)
 *                   AccPed_trqLimMax          (Maximum torque limitation for Accped[wheel torque])
 *                   VehMot_drAccPedUnFltCor   (gradient accped ratio unfiltered)
 *                   VehMot_rAccPedFlt         (PT1-filtered accelerator pedal value)
 *
 *
 * Remarks     :
 *
 * Exceptions  :
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
void AccPed_DoCoordOut_Proc(void)
{
#if (COVMD_INHOUSE_SC == 0)
    /* local variables */
    sint16 nMin;

    /********************************/
    /* Hierarchy TrqErrorLimitation */
    /********************************/

    /* Check if FId has an error */
    if(DSM_GetDscPermission(FId_AccPedTrqLim))
    {
        /* If no error, No Modification */
        AccPed_trqLimMax  = TRQPRPHIGH_MAX;
    }
    else
    {
        /* If error, Limit the output */
        AccPed_trqLimMax  = AccPed_trqLimMax_C;
    }
 #endif

    /********************************/
    /* Hierarchy Powertrain ratio   */
    /********************************/

    AccPed_rTrq = SrvB_MulDiv16(PT_rTrq, VehMot_rTrqDfftl, TRANS_R_RES_REV);
#if (COVMD_INHOUSE_SC == 0)
    /****************/
    /* Main Process */
    /****************/

     #if(MSTSHFT_SY == 1)
    AccPed_stMS = (PT_swtMstShft && (SrvB_GetBit(PT_stGrip, PT_GRIP_BP)));
    #endif

    /*********************************/
    /* Hierarchy nMaxErrorLimitation */
    /*********************************/

    /* Check if FId has an error */
    if(DSM_GetDscPermission(FId_AccPedNMaxLim))
    {
        /* If no error, No Modification */
        AccPed_nMax = ENG_N_MAX;
    }
    else
    {
        /* If error, limit it to application constant */
        AccPed_nMax = AccPed_nMax_C;
    }

    /*********************************/
    /* Hierarchy nMinErrorLimitation */
    /*********************************/

    /* Check if FId has an error */
    if(DSM_GetDscPermission(FId_AccPedNMinLim))
    {
        /* If no error, No Modification */
        nMin = ENG_N_MIN;
    }
    else
    {
        /* If error, limit it to application constant */

        if(SrvB_TstBitMask(VehMot_stBrkPed, BRKPED_PSBLACTV) ||
           SrvB_TstBitMask(VehMot_stBrkPed, BRKPED_ACTV) ||
           (DSM_GetDscPermission(FId_AccPedNMinLimEPB) && Brk_bEmgcyDeclDem))
        {
            nMin = AccPed_nMinBrk_C;
        }
        else
        {
            if((DSM_GetDscPermission(FId_AccPedVel) && (VehV_v >= AccPed_vThresNMin_C)))
			
            {
               nMin = AccPed_nMinNoBrkVelHi_C;
            }
            else
            {
               nMin = AccPed_nMinNoBrkVelLo_C;
            }

        }
    }

    if(DSM_GetDscPermission(FId_AccPedNMinLimBrkApp))
    {
        /* If no error in FId_AccPedNMinLimBrkApp */
        AccPed_nMin = (sint16)SrvB_Max_S32(ENG_N_MIN, (sint32)nMin);
    }
    else
    {
        /* If error in FId_AccPedNMinLimBrkApp */
        AccPed_nMin = SrvB_Max_S16(nMin, AccPed_nMinBrkApp_C);
    }

    AccPed_stNSetP = COPT_STNSETP_SYSERR_UNFLT;


    /********************************/
    /* Hierarchy Pedal values       */
    /********************************/

    VehMot_rAccPedFlt = APP_r;
    VehMot_drAccPedUnFltCor = APP_drUnFlt;


    /**********************************/
    /* Hierarchy Dynamic information  */
    /**********************************/
#if (CMBTYP_SY == CMBTYP_GS)
	if(SrvB_TstBitMask(CWACCPED, (uint8)1))
	{
		AccPed_nrGearDesDyn = (sint16)Tra_numGearAftShft;
	}
	else
	{
		AccPed_nrGearDesDyn = (sint16)Tra_numGear;
	}
    VehMot_facDesDyn = SrvX_IpoMapS16S16(APP_r, AccPed_nrGearDesDyn, AccPed_facDesDyn_MAP);

#endif
#endif
}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END
