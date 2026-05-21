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
 *
 * Description : The Process ACCI_FrcRoad_Proc takes input from the
 *               Longitudinal Acceleration Sensor LAS, and calculates :
 *               1. The gradiant of the roads on which the vehicle is moving ACCI_phiRoad
 *               2. The resistance ( or Friction ) offered by the road for the
 *                  vehicle movement ACCI_frRoadFrc.
 *
 ***************************************************************************************************
 */

/***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#ifndef _COMMON_H
#include "common.h"
#endif

#ifndef _ACCI_FRCROAD_INF_H
#include "acci_frcroad_inf.h"
#endif

#ifndef _ACCI_FRCROAD_PRIV_H
#include "acci_frcroad_priv.h"
#endif

/*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */

/*--------------------------------------------------------------------------------------------------
 * Variables
 *--------------------------------------------------------------------------------------------------
 */
static sint32     phiRoadPT1state;    /* static variable to hold the state of PT1 filter        */
static sint32     aTrnvrsPT1state;    /* State of PT1 filter for transverse acceleration        */
static sint32     phiRoadFltRstnPT1state;   /* State of PT1 filter for filtering the road-slope */
static sint32     RoadLimTrnOffDly;   /* local variable for Road angle limitation turnoff delay */
static sint32     RoadLimTrnOnDly;    /* local variable for Road angle limitation turnOn delay  */
static sint32     RoadLimFrzTrnOnDly; /* static variable for Road angle limitation turnOn delay */
static sint32     RoadLimLrnTrnOnDly; /* static variable for Road angle limitation turnOn delay */
static sint32     vMinHaltTrnOnDly;   /* static variable for stop-detection turnOn delay        */
static sint16     phiRoadLim;         /* local variable for holding the limited Road angle      */
static bool       stBrkDeclDemOld;    /* status for deceleration demand                         */
static SrvX_DT1State_t stateAPPDT1;
/*--------------------------------------------------------------------------------------------------
 * Functions
 *--------------------------------------------------------------------------------------------------
 */
    

/***************************************************************************************************
 *
 * Created     : 2004/08/02  RBIN/EDS1 - Rajaram MG
 *
 * Description : The Process ACCI_FrcRoad_Proc takes input from the Longitudinal Acceleration
 *               Sensor LAS, and calculates :
 *                1. The gradiant of the roads on which the vehicle is moving ACCI_phiRoad.
 *                2. The resistance ( or Friction ) offered by the road for the
 *                   vehicle movement ACCI_frRoadFrc.
 *
 * Remarks     :
 *
 *
 *
 *
 *
 * Exceptions  :
 *
 ***************************************************************************************************
 */

void ACCI_FrcRoad_Proc_Ini(void)
{

    /* initialize PT1 filter */
    /* MISRA RULE 18 VIOLATION: Cannot Suffix the system constant ANGLERAD_ZERO */
    SrvX_PT1SetState(&phiRoadPT1state, ANGLERAD_ZERO);

    /* Initialise PT1 filter for transverse acceleration */
    SrvX_PT1SetState(&aTrnvrsPT1state, TAS_a);

    /* initialize PT1 filter for road-slope*/
    /* MISRA RULE 18 VIOLATION: Cannot Suffix the system constant ANGLERAD_ZERO */
    SrvX_PT1SetState(&phiRoadFltRstnPT1state, ANGLERAD_ZERO);

    /*Intialise the DT1 filter*/
    SrvX_DT1SetState(&stateAPPDT1, APP_r, ST_ZERO);

    /* initialization of the message ACCI_phiRoad   */
    ACCI_phiRoad = ANGLERAD_ZERO;

    /* initialization of the message ACCI_mVehTare   */
    ACCI_mVehTare = ACCI_mVehTare_C;

    /* Initialization required for the turn off delay timer */
    RoadLimTrnOffDly = MAXSINT32;

    ACCI_bHalt = FALSE;

}

void ACCI_FrcRoad_Proc(void)
{

    /*-----------Local Definitions-------------*/

    sint32 aRollRef_32;       /* local varible for accleration in Rolling Ref                                   */
    sint16 rVehMass;          /* local variable to hold relative vehicle mass                                   */
    sint16 aLongCor;          /* local variable for long. accl. correction                                      */
    sint16 aLongFacCor;       /* local variable for longitudinal acceleration correction factor                 */
    sint16 aLong;             /* local variable for longitudinal acceleration                                   */
    sint16 aTrnvrsUnFlt;      /* local variable for unfiltered value of transverse acceleration                 */
    sint16 aTrnvrsFlt;        /* local variable for unfiltered value of transverse acceleration                 */
    sint16 facAcc;            /* local variable for ratio of long. accl. to accl. due to gravity                */
    sint16 phiRoadRaw;        /* local variable for road incline angle                                          */
    sint16 phiRoad       = 0; /* local variable for filtered road incline angle                                 */
    sint16 phiRoadFlt    = 0; /* local variable for double-filtered road incline angle                          */
    sint16 facSinPhi;         /* local variable for sin factor road friction                                    */
    sint16 frSlopeFrc;        /* local variable for sine component road friction                                */
    sint16 facCosPhi;         /* local variable for cos factor of road friction                                 */
    sint16 frRoll   ;         /* local variable for rolling friciton coefficient                                */
    sint16 frRollFrc;         /* local variable for rolling friction component of road friction                 */
    sint16 facRhoCor;         /* local variable for air density correction                                      */
    sint16 frWindFrc;         /* local variable for wind friction component of road friction                    */
    sint16 mVeh;              /* local variable for vehicle mass                                                */
    sint16 mLdVeh;            /* local variable for vehicle trail mass                                          */
    sint16 rSlpRoad;          /* local variable for highway slope ratio                                         */
    sint16 phiRoadUnFlt  = 0; /* local variable for road angle after plausibility                               */
    sint16 aRollRef;          /* local variable for accleration in Rolling Ref                                  */
    sint16 aSlope;            /* local variable for accleration in slope                                        */
    sint16 frRstTrans;        /* local variable for frication transfercs                                        */
    sint16 frRoadFlat;        /* local variable for frication of flat road                                      */
    sint16 frRhoCor;          /* local variable for friction correction                                         */
    sint16 aSlpRst;           /* local variable for slope resistence                                            */
    sint16 stDT1APP;          /* status variable for the DT1 filter                                             */
    uint8  stBrkMsk;          /* local variable to hold the brake status                                        */
    uint8  stDir;             /* control signal for direction offset selection                                  */
    bool   swtRoadLimPre = 0; /* control switch status for calculation angle mgnitude limitation previous value */
    bool   stRSlpRoad    = 0; /* local variable to hold  Quality bit for highway slope                          */
    bool   swtRoadLim;        /* control switch status for calculation angle mgnitude limitation                */
    bool   swtRoadLimFrz;     /* local variable for the TrnOnDly output for standstill condition.               */
    bool   swtRoadLimLrn;     /* local variable for the TrnOnDly output for standstill condition.               */
    bool   swtPhiRoad    = 0; /* control switch status deactivating calculation of angle of gradient            */
    bool   stRoadLimStbIntv;  /* local variable to hold the status for stability intervention of road limiter   */
    bool   stBrkDeclDem  = 0; /* local variable to hold the Deceleration demand by brakes                       */
    bool   stRoadLimBrk  = 0; /* local variable to hold the Road angle limitation depend upon the brake status  */
    bool   bFrzMaxQ;          /* local variable to hold the status of the turn on delay                         */
    bool   bHalt;             /* local variable for local stop-detection                                        */
    bool   tmp_bHaltDly;      /* local variable to hold delay for local stop-detection                          */
    bool   bDrvDirMT;         /* local variable for driving direction with manual transmission                  */
    SrvX_DT1Param_t ACCI_DT1ParamAPP;


    /* initialization of local variables used in measuring points and messages to 0 */
    aLongCor  = ACC_ZERO;
    facAcc    = FACT_ZERO;
    aTrnvrsUnFlt = ACCTRNVRS_ZERO;
    aTrnvrsFlt = ACCTRNVRS_ZERO;
    aLongFacCor = ACC_ZERO;
    phiRoadRaw = ANGLERAD_ZERO;
    swtRoadLim = FALSE;
    stRoadLimStbIntv = FALSE;
    rSlpRoad = FALSE;
    stDir = FALSE;

    /* 2ECU solution for gasoline engines:
          Slave-ECU Take over results from Master-ECU and finish further calculations */
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))

    if (HESrv_stMSid == HESRV_SLAVE)
    {
        (ACCI_phiRoad = Com_phiRoadACCI);
        (ACCI_stRSlpRoad = Com_stRSlpRoadACCI);
        return;
    }
#endif

    /*Update the message*/
#if (SWSVW_VEHMESTIM_SY == 1)
    ACCI_stMVeh = SwsVW_bVehMEstQly;
#else
    ACCI_stMVeh = TRUE;
#endif

    /* calculation of Vehicle mass */
    switch(ACCI_swtVehMassAdap_C)
    {
        case ACCI_TRAILERACTIVE:
        {
            /* if trailor is present & no error in FId_ACCI_VehTrail */
            if( Trlr_bPrs &&
                DSM_GetDscPermission(FId_ACCI_VehTrail)
              )
            {
                /* update the vehicle trail mass with application label */
                mLdVeh = ACCI_mVehTrail_C;
            }
            else
            {
                /* update the vehicle trail mass with ZERO */
                mLdVeh = VEH_MASS_ZERO;
            }
            break;
        }

#if (SWSVW_VEHMESTIM_SY == 1)
        case ACCI_MASSESTIMATION:
        {
            mLdVeh = SrvB_Div16(SwsVW_mVehMEstAdd, VEH_MASS_RES_REV);
            break;
        }
#else
        case ACCI_TRAILERINACTIVE:
#endif

        default:
        {
            /* update the vehicle trail mass with ZERO */
            mLdVeh = VEH_MASS_ZERO;
            break;
        }

    }
    /* Actual vehicle mass is equal to sum of trail mass + (empty weight of vehicle
       plus driver weight = application label) */
    mVeh = SrvB_Add16(mLdVeh, ACCI_mVehTare_C);

    /*calculation of the relative mass for the vehicle compared to 1000kg*/
    rVehMass = SrvB_MulDiv16(mVeh, FACT_RES_REV, ACCI_mRelVeh_C);

    /* local stop-information calculated from Vehicle velocity comparison */
    tmp_bHaltDly = (bool)(SrvX_TrnOnDly((VehV_v < ACCI_vMinHalt_C), &vMinHaltTrnOnDly, SrvB_MulDiv32(ACCI_tiVMinHalt_C, TIME_DT_S, 100), DT));

    /*calculation of ACCI_bHalt (local stop-information */
    switch(ACCI_swtHalt_C)
    {
        /* MISRA RULE 15.3 VIOLATION: This can be violated since the default and case1 statements are same and 
           it can be placed at the beginning of switch block. */
        default:
        case 1:
        {
            /* no local stop-information calculated */
            bHalt = FALSE;
            break;
        }

        case 2:
        {
            /* local stop-information from ESP_02 or BRK_5 CAN message */
            bHalt = Brk_bHalt;
            break;
        }

        case 3:
        {
            /* local stop-information from Global Data */
            bHalt = GlbDa_stVehicleHalt;
            break;
        }

        case 0:
        {
            /* local stop-information calculated from Vehicle velocity comparison */
            bHalt = tmp_bHaltDly;
            break;
        }
    }


    /**********************************************************************************************
     **************************        Road friction           ************************************
     **********************************************************************************************/

    if(LAS_swtPar)
    {
        /*stability intervention of TCS or ESP on the angle magnitude limitation */
        if(StbIntv_bESPDeActv)
        {
            /*vehicle acceleration is greater than low acceleration border for slope calculation*/
            if(VehV_a > ACCI_aPosLCalcPhi_C)
            {

                stRoadLimStbIntv = TRUE;
            }
        }
        else
        {
            /*vehicle acceleration is greater then high acceleration border for slope calculation*/
            if(VehV_a > ACCI_aPosHCalcPhi_C)
            {

                stRoadLimStbIntv = TRUE;

            }

        }
        stBrkMsk = (Brk_st & ACCI_stBrkMsk_C);
        /*Deceleration demand status based on Brake status*/
        stBrkDeclDem = (bool)( Brk_bACCDeclDem || stBrkMsk );
        /*vehicle acceleration is less than Maximum delay for slope calculation and deceleration demand status*/
        if( (VehV_a < ACCI_aNegCalcPhi_C) && stBrkDeclDem)
        {
            stRoadLimBrk = TRUE;
        }
        else
        {
            stRoadLimBrk = FALSE;
        }

        ACCI_DT1ParamAPP.T1Rec = ACCI_tiDT1APP_C;
        ACCI_DT1ParamAPP.Kd    = KD_RES_REV;
        /* DT1 filter for Acceleration pedal*/
        stDT1APP = SrvX_DT1S16(APP_r,
                               &stateAPPDT1,
                               &ACCI_DT1ParamAPP,
                               DT);
        ACCI_dAPP = SrvB_Abs16(stDT1APP);

        /* if ABS OR EDS OR ESP OR TCS intervention is present */
        /* and it is not masked by their corresponding mask    */
        if(   (StbIntv_bABSIntvActv && ACCI_stABSBrkActMsk_C)
              || (StbIntv_bDfftlLckIntvActv && ACCI_stEDSBrkActMsk_C)
              || (StbIntv_bESPIntvActv && ACCI_stESPBrkActMsk_C)
              || (StbIntv_bTCSIntv)
              || (StbIntv_bDCSIntv)
              || (stRoadLimStbIntv)
              || (stRoadLimBrk)
              || ( (stBrkDeclDemOld == FALSE) && (stBrkDeclDem != FALSE) )
              || (VehV_vSens < ACCI_vMinPhi_C)
              || (ACCI_dAPP >= ACCI_dAPPPhiFrz_C)
          )
        {
            /*control switch for road angle limitation */
            swtRoadLimPre = TRUE;
        }
        else
        {
            swtRoadLimPre = FALSE;
        }
        /*control switch for road angle limitation after a turnoff delaly of ACCI_tiPhiFrz_C*/
        swtRoadLim = (bool)(SrvX_TrnOffDly(swtRoadLimPre, &RoadLimTrnOffDly, SrvB_MulDiv32(ACCI_tiPhiFrz_C, TIME_DT_S, 100), DT));

        swtRoadLimFrz = (bool)(SrvX_TrnOnDly(bHalt, &RoadLimFrzTrnOnDly, SrvB_MulDiv32(ACCI_tiFrzPhiStand_C, TIME_DT_S, 100), DT));
        swtRoadLimLrn = (bool)(SrvX_TrnOnDly(swtRoadLimFrz, &RoadLimLrnTrnOnDly, SrvB_MulDiv32(ACCI_tiLrnPhiStand_C, TIME_DT_S, 100), DT));

        swtRoadLim = ( !( (!swtRoadLimLrn) && (swtRoadLimFrz) ) && swtRoadLim);
        /*storing the old raster value for the deceleration demand for rising edge detection*/
        stBrkDeclDemOld = stBrkDeclDem;
        /*Calculation of the direction offset*/
        /*Wheel direction rear left*/
        if(Brk_bWhlDirRrLeft)
        {
            stDir = SrvB_Add8(stDir, ST_ONE);
        }
        /*Wheel direction rear Right*/
        if(Brk_bWhlDirRrRht)
        {
            stDir = SrvB_Add8(stDir, ST_ONE);
        }
        /*Wheel direction front left*/
        if(Brk_bWhlDirFrtLeft)
        {
            stDir = SrvB_Add8(stDir, ST_ONE);
        }
        /*Wheel direction front right*/
        if(Brk_bWhlDirFrtRht)
        {
            stDir = SrvB_Add8(stDir, ST_ONE);
        }
        /*cumulative direction factor is greater than minimum wheel revolution*/
        if(stDir >= ACCI_numWhlRevMin_C)
        {
            PUT_ACCI_bDrvDirWhl(TRUE);
        }
        else
        {
            PUT_ACCI_bDrvDirWhl(FALSE);
        }

        /*calculation of driving direction when manual transmission is used*/
        bDrvDirMT = (bool)((ACCI_swtMTDirEna_C) && (PT_stTraType == TRA_MT) && (Lght_bGearRvs));

        if( (GET_ACCI_bDrvDirWhl)
            || ( (ACCI_swtGearDir_C)
                 && (PT_stTraType != TRA_MT)
                 && (PT_stTraRevGear)
               ) || bDrvDirMT )
        {
            ACCI_facDir = -1;
        }
        else
        {
            ACCI_facDir =  1;
        }

        /* if transverse acceleration quality bit status is true */
        /* OR defect value is received over CAN for transverse acceleration*/
        if(!(DSM_GetDscPermission(FId_ACCITASSig)))
        {
            aTrnvrsUnFlt = ACC_ZERO;
        }
        else
        {
            aTrnvrsUnFlt = TAS_a;
        }
        /* PT1 filtering of transverse acceleration */
        aTrnvrsFlt = SrvX_PT1S16(aTrnvrsUnFlt, &aTrnvrsPT1state, ACCI_tiPT1aTrans_C, DT);

        /* the curve output gives the longitudinal acceleration correction */
        aLongFacCor = SrvX_IpoCurveS16(aTrnvrsFlt, ACCI_facATrnvrs_CUR );

        /* the correction calculated is subtracted from the longitudinal acceleration
        'LAS_aFlt1' obtained from LASCD */
        aLongCor = SrvB_Sub16(LAS_aFlt1, aLongFacCor);


        /* aLongCor value is sum of acceleration component due to gravity and due to
        vehicle acceleration with correction factor, so vehicle acceleration along with correction factor is subtracted */
        aLong = SrvB_Sub16(aLongCor, SrvB_Mul16(VehV_aFlt1, ACCI_facDir));
        /* if vehicle is in standstill then longitudinal acceleration is taken*/
        if(bHalt)
        {
            aLong = LAS_aSens;
        }

        /* the result is divided by acceleration due to gravity.. -> applicatable */
        facAcc = SrvB_MulDiv16 (aLong, FACT_RES_REV, ACCI_aGvtyGnd_C);

        /* the curve ACCCD_phiArcSin_CUR is used to find the inverse sin of the input */
        phiRoadRaw = SrvX_IpoCurveS16(facAcc, ACCI_phiArcSin_CUR);

        /* if control switch status false */
        if(swtRoadLim == FALSE)
        {
            /* update phiRoadLim with limited value of phiRoadRaw */
            phiRoadLim =   SrvB_Limit(phiRoadRaw, -ACCI_phiRoadMax_C, ACCI_phiRoadMax_C );
        }
        else
        {
            /* update phiRoadLim with ACCI_phiRoad */
            phiRoadLim = ACCI_phiRoad;

        }

        /*Update the ACCI_phiRoadLim_mp*/
        ACCI_phiRoadLim_mp = phiRoadLim;

        /* Calculation of Road-Incline angle */
        /* if no CAN error and no Longitudinal accl. sensor error and LAS is active
           and gear status is not equal to reverse gear */
        if((DSM_GetDscPermission(FId_ACCI_frcRoad)) && (! LAS_stQLng) && ( (! PT_stTraRevGear) || ACCI_swtPhiRev_C))
        {

            /* update control switch status for road angle calculation */
            swtPhiRoad = TRUE;
            phiRoadUnFlt = phiRoadLim;
        }
        else
        {
            /*if there is any error related to CAN,or gear status is reverse gear or sensor error */
            phiRoadUnFlt = ANGLERAD_ZERO; /* road incline angle is made 0 radians */
            swtPhiRoad = FALSE;   /*switch for road phase calculation is made false*/
        }


        /*Calculated road phase is converted to CAN compatible format*/
        if(DSM_GetDscPermission(FId_ACCI_frcRoad))
        {
            rSlpRoad = SrvX_IpoCurveS16(phiRoadUnFlt, ACCI_facSlpRoad_CUR );
        }
        else
        {
            /*if there is any sensor error*/
            rSlpRoad = ACCI_PHIDEF;
        }

        /*control switch to calculate the quality bit status for highway slope to sent over CAN*/
        bFrzMaxQ = (bool)(SrvX_TrnOnDly(swtRoadLim, &RoadLimTrnOnDly, SrvB_MulDiv32(ACCI_tiFrzMaxQ_C, TIME_DT_S, 100), DT));

        if( bFrzMaxQ || (!swtPhiRoad) || (StbIntv_bESPDeActv) )
        {
            /*status of the quality bit is set to true*/
            stRSlpRoad = TRUE;
        }
        else
        {
            stRSlpRoad = FALSE;
        }
        if(!bHalt)
        {
            /*  a PT1 filter is used to smoothen the output value of road inclination angle */
            phiRoad = SrvX_PT1S16(phiRoadUnFlt, &phiRoadPT1state, ACCI_tiPhiPT1_C, DT  );
        }
        else
        {
            /* a PT1 filter is used to smoothen the output value of road inclination angle */
            phiRoad = SrvX_PT1S16(phiRoadUnFlt, &phiRoadPT1state, ACCI_tiPhiPT1Stand_C, DT  );
        }

    } // end if (LAS_swtPar)

    /**********************************************************************************************
     **************************        Road friction           ************************************
     **********************************************************************************************/
    /* calculation of Road friction ACCI_frRoadFrc */

    phiRoadFlt = SrvX_PT1S16(phiRoad, &phiRoadFltRstnPT1state, ACCI_tiPhiRstn_C, DT  );

    /* calculation of sine component m*g*sin(road-incline angle) */
    /* the curve gives sin(road-incline angle) */
    facSinPhi = SrvX_IpoCurveS16(phiRoadFlt, ACCI_facSinPhi_CUR);

    /*To get the sin component of the road slope*/
    aSlope =   SrvB_MulDiv16 (ACCI_aGvtyGnd_C, facSinPhi, FACT_RES_REV);

    /*Update the me message ACCI_aSlope*/
    ACCI_aSlope = aSlope;

    frSlopeFrc = SrvB_MulDiv16 (aSlope, mVeh, NORM_ACC2FRIC_ACCI);

    /*Update the message ACCI_frSlope*/
    ACCI_frSlope = frSlopeFrc;

    /* calculation of rolling friciton component m*g*fR*cosin(road-incline angle) */
    /* the curve gives sin(road-incline angle) */
    facCosPhi = SrvX_IpoCurveS16(phiRoadFlt, ACCI_facCosPhi_CUR);

    /* the curve gives correction to frictional coefficient  */
    frRoll = SrvX_IpoCurveS16(SrvB_Abs16(VehV_v), ACCI_frStrtFrc_CUR);

    /*Update the message ACCI_frRollRef*/
    ACCI_frRollRef = frRoll;

    /* cosine component of the road friction is obtained with div of FACT_RES_REV*/
    frRollFrc = SrvB_MulDiv16 (frRoll, facCosPhi, FACT_RES_REV);

    /*Remove the resolution of the friction*/
    frRollFrc = SrvB_Div16(frRollFrc, FRICTION_RES_REV);
    /*Convert the intrnal value to the acc resolution*/
    aRollRef_32 = SrvB_Mul32(frRollFrc, ACC_RES_INV);

    /*The friction component and ref mass of veh are div */
    /*Remove the resolution of the veh mass*/
    aRollRef = SrvB_MulDiv16(aRollRef_32, MASS_RES, ACCI_mVehRef_C);

    /*Update the message ACCI_aRollRef */
    ACCI_aRollRef = aRollRef;

    /*ACC is mul with mass of the vehicle, thus resultant force is friction*/
    frRollFrc = SrvB_MulDiv16 (aRollRef, mVeh, NORM_ACC2FRIC_ACCI);

    /*Update ACCI_frRoll*/
    ACCI_frRoll = frRollFrc;

    /*Update the ACCI_aSlpRst*/
    aSlpRst = SrvB_Add16(aRollRef, aSlope);

    ACCI_aSlpRst = aSlpRst;

    /* calculation of Wind friction component */
    facRhoCor = SrvX_IpoMapS16S16(EnvT_t, EnvP_p, ACCI_facEnv_MAP);

    /* Correction for wind friction coefficient */
    ACCI_facRhoCor_mp = facRhoCor;

    frRhoCor = SrvB_MulDiv16(SrvB_MulDiv16(VehV_v, VehV_v, VELSQRREV), facRhoCor, FACT_RES_REV);

    frWindFrc = SrvB_MulDiv16(ACCI_facCwVal_C, frRhoCor, CWVALREV);


    /*The input to the curve has to be changed to ACCI_aTrnvrsFlt*/
    frRstTrans = SrvX_IpoCurveS16(SrvB_Abs16(ACCI_aTrnvrsFlt), ACCI_frRstTrans_CUR);

    /*Update the ACCI_frRstTrans*/
    ACCI_frRstTrans = frRstTrans;

    frRoadFlat = SrvB_Add16(SrvB_Add16(frRstTrans, frWindFrc), frRollFrc);

    /*Update the ACCIfrRoadFlat*/
    ACCI_frRoadFlat = frRoadFlat;

    /* overall Road friction = sine compponent + rolling friction component + wind friction */
    ACCI_frRoadFrc = SrvB_Add16(frRoadFlat, frSlopeFrc);

    /**********************************************************************************************/
    /* update the road-incline angle in the corresponding message */
    ACCI_phiRoad = phiRoad;

    /* update the double-filtered road-incline angle in the corresponding message*/
    ACCI_phiRoadFltRstn = phiRoadFlt;

    /* update the vehicle mass in the corresponding message */
    ACCI_mVeh   = SrvB_Mul16 (mVeh, VEH_MASS_RES_REV);
    ACCI_mVehHi = mVeh;

#if (SWSVW_VEHMESTIM_SY == 1)
    /* take different Umrechnungsformeln into acount */
    ACCI_mEstimCAN = SwsVW_mVehMEstEstimCAN;
#else
    /* update the vehicle mass in the corresponding message */
    ACCI_mEstimCAN = mVeh;
#endif

    /* update of local stop-detection information */
    ACCI_bHalt = bHalt;

    /*update the quality bit status for road inclination calculation*/
    ACCI_stRSlpRoad = stRSlpRoad;

    /*update the Road inclination converted to CAN format*/
    ACCI_rSlpRoad = rSlpRoad;

    /*update the relative vehicle mass */
    ACCI_rVehMass = rVehMass;

    /*updation of the status of the deceleration demand */
    ACCI_stBrkDeclDem_mp = stBrkDeclDem;

    /*updation of the status of Road angle limitation*/
    ACCI_swtRoadLimPre_mp = swtRoadLimPre;

    /*updation of the status of the Road angle limitation depending upon the brake status*/
    ACCI_stRoadLimBrk_mp = stRoadLimBrk;

    /* Acceleration component due to road incline and vehicle acceleration */
    ACCI_aLongCor_mp = aLongCor;

    /* Ratio of Longitudinal acceleration to Acceleration due to gravity */
    ACCI_facAcc_mp = facAcc;

    /* Road incline angle before filtering */
    ACCI_phiRoadUnFlt_mp = phiRoadUnFlt;

    /* Unfiltered value of transverse acceleration */
    ACCI_aTrnvrsUnFlt_mp = aTrnvrsUnFlt;

    /* Filtered value of transverse acceleration */
    ACCI_aTrnvrsFlt = aTrnvrsFlt;

    /* Correction factor form curve output */
    ACCI_aLongFacCor_mp = aLongFacCor;

    /* Raw angle from curve output */
    ACCI_phiRoadRaw_mp = phiRoadRaw;

    /* Control switch status for unfiltered angle value calculation */
    ACCI_swtRoadLim_mp = swtRoadLim;

    /* Control switch status for calculation deactivation of road angle */
    ACCI_swtPhiRoad_mp = swtPhiRoad;

    /* Wind friction component of Road friction */
    ACCI_frWindFrc_mp = frWindFrc;

    /* Vehicle Trail mass */
    ACCI_mLdVeh_mp = mLdVeh;

#if defined(ACCI_FRCROAD_END_BYP)
    ACCI_FRCROAD_END_BYP
#endif
}
