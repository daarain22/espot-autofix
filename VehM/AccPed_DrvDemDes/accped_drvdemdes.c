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
 * Description : Calculates the desired driver's torque demand (AccPed_DrvDemDes_Proc)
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
#include "accped_drvdemdes_inf.h"

/* start of system constant check */
#ifndef CMBTYP_SY
  #error '>>>> CMBTYP_SY not defined!'
#endif

#ifndef MSTSHFT_SY
  #error '>>>> MSTSHFT_SY not defined!'
#endif

#ifndef ACCPED_OVRRUNRMP_SY
  #error '>>>> ACCPED_OVRRUNRMP_SY not defined!'
#endif

#ifndef DOGOVENA_SY
  #error '>>>> DOGOVENA_SY not defined!'
#endif

#ifndef HEVTYP_SY
  #error '>>>> HEVTYP_SY not defined!'
#endif

#ifndef VMD_LEADPTHCALCENA_SY
  #error '>>>> VMD_LEADPTHCALCENA_SY not defined!'
#endif

#ifndef FULCOMP_SY
  #error '>>>> FULCOMP_SY not defined!'
#endif
#ifndef COVMD_INHOUSE_SC 
  #error '>>>> FULCOMP_SY not defined!'
#endif

#ifndef VEHM_TQTRANENA_SC  
  #error '>>>> FULCOMP_SY not defined!'
#endif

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

__PRAGMA_USE__vehmot__10ms__RAM__x8__START
#if(COVMD_INHOUSE_SC ==0)
#if(CMBTYP_SY == CMBTYP_GS)
/* Static variable for SrvB_HystLR_rAPP */
static bool   stAPPrDesHys;
#endif
#endif
__PRAGMA_USE__vehmot__10ms__RAM__x8__END
#if(COVMD_INHOUSE_SC ==0)
#if(HEVTYP_SY > 0)
static sint32 pwrAccPedPwrDesPT1;
static sint32 vVehvPT1;
#endif
#endif


/**
 ***************************************************************************************************
 * Description :  Initialization function for AccPed_DrvDemDes_Proc
 *
 * Input messages:   -
 *
 * Output messages:
 *
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
void AccPed_DrvDemDes_Proc_Ini(void)
{
  #if(COVMD_INHOUSE_SC ==0)
    AccPed_DrvDemDes_Init_inl();

    AccPed_trqClthPrtLim = TRQPRPHIGH_MAX;

    #if(HEVTYP_SY > 0)
    {
        SrvX_PT1SetState(&pwrAccPedPwrDesPT1, PWR_ZERO);

        SrvX_PT1SetState(&vVehvPT1, VEL_ZERO);
    }
    #endif
 #endif

}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END

/**
 ***************************************************************************************************
 * Description :  The function AccPed_DrvDemDes_Proc calculates the driver's demand for the desired
 *                path in pull behaviour as wheel torque. In case of Mastershift the torque is
 *                AccPed-velocity, in case of no Mastershift AccPed-engine speed dependent. Further,
 *                depending on reverse gear active, an own map is being used.
 *
 * Input messages : AccPed_rTrq             (Torque ratio of the complete powertrain wheel - eng)
 *                  AccPed_stMS             (Status of mastershift)
 *                  AccPed_trqLimMax        (Maximum torque limitation)
 *                  APP_r                   (Accelerator pedal value filtered)
 *                  APP_rUnFlt              (Accelerator pedal value unfiltered)
 *                  Epm_nEng                (Average engine speed)
 *                  GlbDa_vX                (actual longitudinal vehicle speed)
 *                  PT_trqSpdGovLtd         (speed governor torque as wheel torque)
 *                  PT_trqWhlMinEng         (Minimum torque [wheel torque])
 *                  PT_trqWhlMinWoCtOff     (Minimum torque without cutoff [wheel torque])
 *
 *                  CoME_trqDesComp         (torque desired for compensation from mechanical coord.)
 *
 *
 * Output messages: AccPed_facCompAcs       (slope value of overrrun ramp)
 *                  AccPed_trqDes           (Desired driver's torque)
 *                  AccPed_trqDesOvrRun     (Desired driver's torque overrun part)
 *                  AccPed_trqDesPull       (Desired driver's torque pull part)
 *                  VehMot_stAccPedOvrRun   (Status overrun ramp active (applicated))
 *                  AccPed_trqWhlMin        (AccPed Minimum Wheel Torque)
 *                  AccPed_trqComp          (AccPed torque compensation)
 *
 *
 * Remarks     :
 *
 * Exceptions  :
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
void AccPed_DrvDemDes_Proc(void)
{
 #if(COVMD_INHOUSE_SC == 0)
    /* local variables */
    sint32 trq_temp1;
    sint32 trqWhlMin;
    sint32 trqDesOvrRun;
	sint32 trqDesResvPull;
	sint16 ratioAPP;
    sint16 nEng;             /* selected Rpm (Epm_nEng or PT_nClthFlt in case of Hybrid)             */
    sint16 rTraV2NClthPrt;   /*local variable to update the measuring point */
    sint16 nClthPrtCorP;     /*local variable to update the measuring point */
    sint16 trqClthPrtLimTmp;
    sint16 nClthPrt;      /*local variable to store the engine speed taken care of the clutch protection */
    sint16 trqDesCompTot;
    sint16 trqDrvDesPull;
    
    #if(HEVTYP_SY > 0)
    sint32 tqWhlResvRed;
    sint32 pwrDesEng;
    sint32 rOpIdx;
    #endif



    #if(CMBTYP_SY == CMBTYP_GS)
    bool   bDrvActv;
    #endif

    /* local vaiables for lscomp update */
    sint32 trqTemp;
    sint32 trq_sel;
    sint32 trqDes;
    sint32 tmp_fact;
    sint32 tmp_min;
    sint32 trqDesCompWhl;
    sint32 trqComp;
    sint32 trqDesPullClthPrt;
    sint32 trqDesPullUnLim;
    sint32 trqDesUnLim;
    sint32 trqClthPrtLim;
    sint32 trq_tmpsub;
    sint32 trq_tmpsum;
    #if  (HEVTYP_SY > 0)
    sint32 trq_tmpmul;
    #endif

    /************************************/
    /* Calculation of trqDesCompWhl     */
    /************************************/


    #if (FULCOMP_SY > 0)

      trqDesCompTot = SrvB_Add16(( sint32) CoME_trqDesComp, ( sint32 )CoME_trqDesFulComp );

    #else

      trqDesCompTot = CoME_trqDesComp ;

    #endif


    trqDesCompWhl = SrvB_MulDiv32((sint32)trqDesCompTot,
                                  (sint32)AccPed_rTrq, (sint32)TRANS_R_RES_REV);


    /************************************/
    /* Hierarchy Diesel-Gasoline switch */
    /************************************/

    /* set APP_r as accelerator pedal angle */

    ratioAPP = APP_r;

    /* Diesel-Gasoline switch, has to be implemented as Compiler-Switch when possible */
    #if(CMBTYP_SY == CMBTYP_GS)
    {
        /* set state accelerator pedal touched (hysteresis function SrvB_HystLR_rAPP) */
        bDrvActv = SrvB_SwitchHystLR_S32_B((sint32)ratioAPP, (sint32)AccPed_rAPPHysLo_C, (sint32)AccPed_rAPPHysHi_C, &stAPPrDesHys);
        AccPed_bDrvActv_mp = (uint8) bDrvActv;
    }
    #endif

    #if  (HEVTYP_SY > 0)
    {
        /*if Hybrid is active use Clutch-Speed for Epm_nEng*/
        trqWhlMin = PT_trqWhlDrg;
    }
    #elif (CMBTYP_SY == CMBTYP_GS)
    {

        /* Choose minimal torque as lower foot point */
        if(bDrvActv != FALSE)
        {
            trqWhlMin = PT_trqWhlMinWoCtOff;
        }
        else
        {
            trqWhlMin = PT_trqWhlMinEng;
        }
    }
    #else/* CMBTYP_SY == CMBTYP_DS*/
    {
        /* choose PT_trqWhlMinEng as lower foot point */
        trqWhlMin = PT_trqWhlMinEng;
    }
    #endif

    /* Set messages     */
    AccPed_trqWhlMin =  trqWhlMin;


  /**********************************/
  /* Hierarchy Pull behaviour       */
  /**********************************/
  /* Diesel-Gasoline switch, has to be implemented as Compiler-Switch when possible */

    #if(CMBTYP_SY == CMBTYP_GS)
    {
        if(bDrvActv != FALSE)
        {
            trqDrvDesPull = AccPed_DrvDemDes_PullConventional_inl(ratioAPP);

            trq_temp1 = SrvB_MulDiv32((sint32)trqDrvDesPull,
                                      (sint32)AccPed_rTrq,
                                      (sint32)NORM_TRQ2TRQPRPHIGH);

            #if(MSTSHFT_SY == 1)
            {
                trqDesPullUnLim = AccPed_DrvDemDes_SwitchMSConv_inl(trq_temp1,
                                                    AccPed_DrvDemDes_PullMastershift_inl(ratioAPP));
            }
            #else
            {
                trqDesPullUnLim = trq_temp1;
            }
            #endif
        }
        else
        {
            trqDrvDesPull = AccPed_DrvDemDes_PullConventional_inl(PRC_ZERO);
                        
            #if(MSTSHFT_SY == 1)
            (void) AccPed_DrvDemDes_SwitchMSConv_inl( TRQPRPHIGH_ZERO,
                                               AccPed_DrvDemDes_PullMastershift_inl(PRC_ZERO)
                                             );
            #endif

            /* Set measure points */
            trq_temp1 = TRQPRPHIGH_ZERO;

            trqDesPullUnLim = TRQPRPHIGH_ZERO;
        }
    }
    #else
    {
        trqDrvDesPull = AccPed_DrvDemDes_PullConventional_inl(ratioAPP);

        trq_temp1 = SrvB_MulDiv32(trqDrvDesPull,
                                  AccPed_rTrq,
                                  NORM_TRQ2TRQPRPHIGH);

        #if(MSTSHFT_SY == 1)
        {
            trqDesPullUnLim = AccPed_DrvDemDes_SwitchMSConv_inl(trq_temp1,
                                                    AccPed_DrvDemDes_PullMastershift_inl(ratioAPP));
        }
        #else
        {
            trqDesPullUnLim = trq_temp1;
        }
        #endif


    }
    #endif

    /* Set measure points */
    AccPed_trqDesConvent_mp = trq_temp1;


    /**********************************/
    /*        Clth Protection         */
    /**********************************/


    /*The value of nEng is calculated again in inl file and assigned to AccPed_nEng_mp*/
    /*check if Hybrid is active*/
    #if(HEVTYP_SY > 0)
    {
        /*if Hybrid is active use Clutch-Speed for Epm_nEng*/
        nEng = PT_nClthFlt;
    }
    #else
    {
        /*if Hybrid is not active use original Epm_nEng*/
        nEng = Epm_nEng;
    }
    #endif

    /* Calculation of the Clth Protection Torque, just if the DriveOff Governor is active */
    if (AccPed_stClthPrtActv != FALSE)
    {
        /*Check there is an error in ESP01 frame or BRK1 frame*/
        if(!DSM_GetDscPermission(FId_AccPednClthPrtESP))
        {
            nClthPrt = AccPed_nClthPrtESPDflOfs_C;
        }
        else
        {
            /*consider the environment pressure for the engine speed*/
            nClthPrt = SrvX_IpoCurveS16(EnvP_p , AccPed_nClthPrtCorP_CUR);
        }

        /*Engine speed considers the clutch protection*/
        nClthPrtCorP = SrvB_Sub16( nEng , nClthPrt);

        /*transmission ratio of the Low Range is considered when the status is active*/
        if(PT_stTraLoRng  != FALSE)
        {
            rTraV2NClthPrt = Tra_rV2NLoRng;
        }
        else
        {
            rTraV2NClthPrt = PT_rTraV2N;
        }
        /*switch for the selection of the inner TRQ or the Wheel TRQ*/
        if(AccPed_swtClthPrtViaWhlTrq_C != FALSE)
        {
            /*Consider the wheel trq for the cultch protectiopn*/
            trqClthPrtLimTmp = SrvX_IpoMapS16S16( rTraV2NClthPrt,nClthPrtCorP,
                                                     AccPed_trqClthPrtLim_MAP
                                                            );
            trqClthPrtLim = SrvB_Mul32((sint32)trqClthPrtLimTmp,1 << TRQPRP_NRM);
        }
        else
        {
            /*Consider the inner trq for the Clutch protection*/
            trqClthPrtLimTmp = SrvX_IpoMapS16S16( rTraV2NClthPrt,nClthPrtCorP,
                                                             AccPed_trqInrClthPrtLim_MAP
                                                            );

            /*consider the AccPed losses for the inner trq*/
            trqClthPrtLim =  SrvB_MulDiv32((sint32)trqClthPrtLimTmp,
                                  (sint32)AccPed_rTrq,
                                  (sint32)NORM_TRQ2TRQPRPHIGH);
        }

        /* Limitation of the Clth Protection Torque */
        trqDesPullClthPrt = SrvB_RangeLimiter_S32( (sint32) trqDesPullUnLim,
                                               TRQ_ZERO,
                                               (sint32) trqClthPrtLim
                                             );
    }
    else
    {
        trqClthPrtLim = TRQPRPHIGH_MAX;
        trqDesPullClthPrt = trqDesPullUnLim;
        /*reset the measuring point to 0*/
        nClthPrtCorP = EPM_N_ZERO;
        rTraV2NClthPrt = V2N_ZERO;
        nClthPrt = EPM_N_ZERO;
    }
    /*initialise the  measuring point */

    AccPed_nClthPrtCorP_mp = nClthPrtCorP;
    AccPed_rTraV2NClthPrt_mp = rTraV2NClthPrt;
    /* Copy local variables to messages */
    AccPed_trqClthPrtLim  = trqClthPrtLim;


    /**********************************/
    /* Hierarchy Overrun behaviour    */
    /**********************************/

    #if(ACCPED_OVRRUNRMP_SY == 1)
    {
        /* Calculate final overrun torque */
        trqDesOvrRun = SrvB_Sub32(AccPed_DrvDemDes_OvrRunCurve_inl(ratioAPP, trqWhlMin,trqDesCompWhl),
                                trqWhlMin);
    }
    #else
    {
        /* Calculate final overrun torque */
        trqDesOvrRun = SrvB_Sub32((sint32)TRQPRPHIGH_ZERO,trqWhlMin);
    }
    #endif

    trqDesOvrRun = SrvB_Max_S32(TRQPRPHIGH_ZERO,trqDesOvrRun);

    /**********************************/
    /* Main diagram                   */
    /**********************************/

    /* Set measure points */
    AccPed_trqDesOvrRun_mp = trqDesOvrRun;


   /* Add the Drive Off Governor Torque, If the DOGOV is selected*/

    #if(DOGOVENA_SY == 1)
    {
        trqDesResvPull = SrvB_Add32( (sint32) trqDesPullClthPrt,
                                        (sint32) AccPed_trqDO
                                      );
    }
    #else
    {
        trqDesResvPull = trqDesPullClthPrt;
    }
    #endif
	
	/*Calculation of reduced reserve torque */
	#if (HEVTYP_SY > 0)
	{
	    if (AccPed_flgEnaStrtResvRedAccr_C == 1)
       {
            tqWhlResvRed = SrvB_MulDiv32( (sint32) CoPOM_tqStrtResvRed,
		                                       (sint32) AccPed_rTrq,
											   (sint32) 100
									    );
		    AccPed_trqDesPull = SrvB_Add32( tqWhlResvRed ,
                                        trqDesResvPull
                                      );
	   }
	   else
	   {
	       AccPed_trqDesPull = trqDesResvPull;
	   }
	}
	#else
	{
        AccPed_trqDesPull = trqDesResvPull;
	}
	#endif
    /* Copy local variables to messages */
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
        /*Update to message */
        AccPed_trqDesPullClthPrt =  trqDesPullClthPrt;
    }
    #elif(VMD_LEADPTHCALCENA_SY == 0)
    {
       /*update to measuring piont to maintain visiblity of the value*/
        AccPed_trqDesPullClthPrt_mp =  trqDesPullClthPrt;
    }
    #endif



    trqDesUnLim = SrvB_Sub32( (sint32) AccPed_trqDesPull,
                                     trqDesOvrRun
                                   );

    /* Calculate final desired torque - change for lscomp update AccPed_trqDes -> trqDes */
    trqDes = SrvB_Min_S32( (sint32) AccPed_trqLimMax,
                       (sint32) trqDesUnLim
                     );


    /* Copy local variables to messages */
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
        /*Update to message */
        AccPed_trqDesUnLim =  trqDesUnLim;
    }
    #elif(VMD_LEADPTHCALCENA_SY == 0)
    {
       /*update to measuring piont to maintain visiblity of the value*/
        AccPed_trqDesUnLim_mp =  trqDesUnLim;
    }
    #endif




    /* Set measure points */
    AccPed_trqDesPreComp_mp = trqDes;


    /**********************************/
    /* compensation for lscomp update  */
    /**********************************/

    /*Check if the engine type is hybrid*/
    #if  (HEVTYP_SY > 0)
    trq_sel = PT_trqWhlDrg;
    #else
    trq_sel = PT_trqWhlMinEng;
    #endif

    /* consider the lossses for the power train   */
    trq_tmpsub =  SrvB_Sub32(trqDes, trq_sel);

    /*** Condition for Hybrid Selection             */
    #if(HEVTYP_SY > 0)
    /*considered the desired Wheel trq with a change in sign for the calulation of factor */
    trq_tmpsum = SrvB_Sub32(ZERO,(SrvB_Add32(trq_sel, trqDesCompWhl)));


    trq_tmpmul = SrvB_MulDiv32(AccPed_trqLosMin_C , AccPed_rTrq , TRANS_R_RES_REV);
    if(SrvB_GetBit( AccPed_bDrvDemDesCfg_CW , ZERO ))
    {
        trq_tmpsum = trq_tmpmul;
    }
    else
    {
        trq_tmpsum = SrvB_Max_S32(trq_tmpsum , trq_tmpmul);
    }

    AccPed_trqLosWhl = SrvB_Add32( trq_tmpsum , trqDesCompWhl);

    #else

    /* use the old absolut calculation for the Divisor for non hybrid*/
    trq_tmpsum = SrvB_Abs32(SrvB_Add32(trq_sel, trqDesCompWhl));

    #endif

    /*update to measuring piont to maintain visiblity of the value*/
    AccPed_trqLosWhl_mp =  trq_tmpsum;

    /* Divident = 0? */
    if (trq_tmpsub != TRQPRPHIGH_ZERO )
    {
        /* Divisor = 0? */
        if (trq_tmpsum != TRQPRPHIGH_ZERO)
        {
            tmp_fact = SrvB_MulDiv32(trq_tmpsub,(sint32)FACT_RES_REV,trq_tmpsum);
        }
        else
        {
            /* Division by 0: factor of compensation for lscomp is set to physical = 1 */
            tmp_fact = FACT_ONE;
        }
    }
    else
    {
        /* Divident = 0: factor of compensation for lscomp is set to physical = 0 */
        tmp_fact = FACT_ZERO;
    }

    tmp_min =  SrvB_Min_S32(FACT_ONE, tmp_fact);
    AccPed_facCompAcs = SrvB_MulDiv16(tmp_min, (sint32)AccPed_facCompTot_C,
                                                             (sint32)FACT_RES_REV);

    trqComp = SrvB_MulDiv32((sint32)AccPed_facCompAcs, trqDesCompWhl, (sint32)FACT_RES_REV);

    AccPed_trqDes = SrvB_Add32(trqDes, trqComp);

    /* Copy local variables to messages */
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
        /*Update to message */
        AccPed_trqDesPullUnLim =  trqDesPullUnLim;
    }
    #elif(VMD_LEADPTHCALCENA_SY == 0)
    {
       /*update to measuring piont to maintain visiblity of the value*/
        AccPed_trqDesPullUnLim_mp =  trqDesPullUnLim;
    }
    #endif

    /* Copy local variables to messages */
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
        /*Update to message */
        AccPed_trqComp =  trqComp;
    }
    #elif(VMD_LEADPTHCALCENA_SY == 0)
    {
       /*update to measuring piont to maintain visiblity of the value*/
        AccPed_trqComp_mp =  trqComp;
    }
    #endif



    /*************************************/
    /* Calculation of VehMot_stPrpAccPed */
    /*************************************/
    /*Check if the engine type is hybrid*/
	
	if((AccPed_swtPrpAccPedLimActv_C!=0) && (LLim_stReq!=FALSE))
    { 
		trqDes= SrvB_Min_S32(trqDes, ACCI_trqGovDes);
	}
	else
	{
	
	}
	
    #if  (HEVTYP_SY > 0)
    {
        /*for hybrid type we consider the hybrid specific trqWhlMin*/
        trqTemp = SrvB_Add32(PT_trqWhlDrg,AccPed_trqDemThres_C);
    }
    #else
    {
        #if(CMBTYP_SY == CMBTYP_GS)
        {
            trqTemp = PT_trqWhlMinWoCtOff;
        }
        #else
        {
            trqTemp = SrvB_Add32(PT_trqWhlMinEng, AccPed_trqDemThres_C);
        }
        #endif
    }
    #endif
    /*updation of the message VehMot_stPrpAccPed */
    if(trqDes > trqTemp)
    {
        VehMot_stPrpAccPed = TRUE;
    }
    else
    {
        VehMot_stPrpAccPed = FALSE;
    }
    #if defined(ACCPED_DRVDEMDES_END_BYP)
    ACCPED_DRVDEMDES_END_BYP
    #endif

    /*************************************/
    /* Calculation of power per kilometer*/
    /*************************************/

    /*******************************************************************************************/
    /* AccPed_pwrDesEng = AccPed_trqDesEngConvent_mp * 2 * PI * Epm_nEng / 60000               */
    /*******************************************************************************************/

    /*Calculating Driver requested power from torque*/
    #if(HEVTYP_SY > 0)
    {
        pwrDesEng = SrvB_Mul32((sint32)trqDrvDesPull, (sint32)Epm_nEng);
        pwrDesEng = SrvB_MulDiv32(pwrDesEng, (sint32)ACCPED_TRQPWRPI_SY, (sint32)ACCPED_TRQPWRCNV_SY);

        /*Limiting to max 1024 kW*/
        pwrDesEng = SrvB_Min_S32(pwrDesEng,ACCPED_PWRDESMAX_SY);
        AccPed_pwrDesEng = pwrDesEng;

        /*Filtering inputs for the power per kilometer ratio */
        pwrDesEng = SrvX_PT1S16(pwrDesEng, &pwrAccPedPwrDesPT1, AccPed_tiPT1OpIdx_C ,DT);
        rOpIdx = SrvX_PT1S16(GlbDa_vX, &vVehvPT1, AccPed_tiPT1OpIdx_C ,DT);

        /*Calculating final ratio of driver requested power per kilometer*/
        rOpIdx = SrvB_MulDiv32(pwrDesEng, (sint32)FACT_RES_REV, rOpIdx);

        /*Limiting to max 4(physical value) */
        AccPed_rOpIdx = SrvB_Min_S32(rOpIdx, ACCPED_OPIDXMAX_SY);
    }
    #endif
#endif 
 #if(COVMD_INHOUSE_SC == 1)
	{
	 AccPed_rAPP = APP_r;
	} 
#endif   
}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END
