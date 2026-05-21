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
 * Description : Logic for engine mount and gearbox mount control
 *
 * component of:  EMCtl_ValCalc
 *
 ***************************************************************************************************/

 /*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "emctl_valcalc_inf.h"
/*
 ***************************************************************************************************
 * Local Defines
 ***************************************************************************************************
 */
 /* Masks for internal state variable */
 #define EMCTL_NIN_MSK            ((uint16)(1 <<  0))
 #define EMCTL_VLOW_MSK           ((uint16)(1 <<  1))
 #define EMCTL_VHIGH_MSK          ((uint16)(1 <<  2))
 #define EMCTL_VIN_MSK            ((uint16)(1 <<  3))
 #define EMCTL_TRQHIGH_MSK        ((uint16)(1 <<  4))
 #define EMCTL_TRQACTIVE_MSK      ((uint16)(1 <<  5))
 #define EMCTL_GEARNEUTRAL_MSK    ((uint16)(1 <<  6))
 #define EMCTL_GEARACTIVE_MSK     ((uint16)(1 <<  7))
 #define EMCTL_GEARANDTRQ_MSK     ((uint16)(1 <<  8))
 #define EMCTL_TRQACTUAL_MSK      ((uint16)(1 <<  9))
 #define EMCTL_MNTCTL_MSK         ((uint16)(1 << 10))

 /* masks for mode selection */
 #define EMCTL_MODEAC_MSK         ((uint8)(1 << 0))
 #define EMCTL_MODEGEAR_MSK       ((uint8)(1 << 1))
 #define EMCTL_MODETRQ_MSK        ((uint8)(1 << 2))

 /*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__engda__50ms_1s__RAM__x32__START
#if ((EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
static sint32   tiTurnOnDelay;  /* internal time value */
#endif
#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
     (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
static sint32   tiTurnOffDelayStSp;  /* internal time value */
#endif
#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
static sint32   tiTurnOffDelay1;  /* internal time value */
static sint32   tiTurnOffDelay2;  /* internal time value */
static sint32   tiTrqRampTurnOffDelay;   /* internal time value */
#endif
__PRAGMA_USE__engda__50ms_1s__RAM__x32__END
__PRAGMA_USE__engda__50ms_1s__RAM__x16__START
#if ((EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
static sint16   tDlyNrm;        /* delay time in seconds */
#endif
__PRAGMA_USE__engda__50ms_1s__RAM__x16__END

#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
     (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
 static bool bEngStopStSpFF;
#endif

#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
	 (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
/* states for start stop roll and stand FlipFlops and Edges */
static bool stStSpRoll_Old;
static bool stTrqRampEnaDly_Old;
static bool stStSpStndTmpFF_Old;
static bool stVLoFF;
static bool stStSpStndRlsFF;
static bool stStSpStndTmpFF;
static bool stStSpStndTmpFFER ;
#endif

/*
 ***************************************************************************************************
 * Description :    Initialization for EMCtl_ValCalc_Proc_Ini
 *
 * Input messages:
 *
 *
 * Output messages:  EMCtl_stEngMntCtl, EMDmp_r[%]
 *
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__engda__LowSpeed__START
void EMCtl_ValCalc_Proc_Ini(void)
{

	bool stStSpRoll;
	bool stStSpStnd;
	bool stEngStopStSpOffDly;
	
	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
	bool stTrqRampEnaDly;  /* local variable for turn off delay */
	#endif

    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
         (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
    /* reset FlipFlop */
    initValueRAM(FALSE, &bEngStopStSpFF);
    #endif

    /* Engine mount control status initialized */
    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    initValueRAM(0, &EMCtl_stEngMntCtl);
    #endif

    initValueRAM((sint16)PRC_ZERO, &EMDmp_r[0]);
    #if (EMDMP_NUMPS_SY == EMDMP_NUMPS_FOUR)
        initValueRAM((sint16)PRC_ZERO, &EMDmp_r[1]);
        initValueRAM((sint16)PRC_ZERO, &EMDmp_r[2]);
        initValueRAM((sint16)PRC_ZERO, &EMDmp_r[3]);
    #endif

    #if ((EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    initValueRAM(0, &tDlyNrm);
    #endif

    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
         (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
	/* states for start stop roll and stand FlipFlops and Edges */
	initValueRAM(FALSE, &stStSpRoll_Old);
	initValueRAM(FALSE, &stStSpStndTmpFF_Old);
	initValueRAM(FALSE, &stStSpStndRlsFF);
	initValueRAM(FALSE, &stStSpStndTmpFF);
    initValueRAM(FALSE, &stVLoFF);
	initValueRAM(FALSE, &stStSpStndTmpFFER);
	#endif

	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
	stStSpRoll = (uint8) SrvX_TrnOffDly(  FALSE, &tiTurnOffDelay1, 0, DT );
	stStSpStnd = (uint8) SrvX_TrnOffDly(  FALSE, &tiTurnOffDelay2,	0,	DT );
	stTrqRampEnaDly = (uint8) SrvX_TrnOffDly( FALSE, &tiTrqRampTurnOffDelay, 0,	DT );
		#endif
	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
     (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
	stEngStopStSpOffDly = (uint8) SrvX_TrnOffDly(  FALSE, &tiTurnOffDelayStSp, 0, DT );
	#endif
}
__PRAGMA_USE__CODE__engda__LowSpeed__END

/*
 ***************************************************************************************************
 * Description :    Initialization for EMCtl_ValCalc_Proc_ReIni
 *
 * Input messages:
 *
 *
 * Output messages:  EMCtl_stEngMntCtl, EMDmp_r[%]
 *
 *
 ***************************************************************************************************
 */
 #if (POSTDRV_SOFTRST_SY == 0)
__PRAGMA_USE__CODE__engda__LowSpeed__START
void EMCtl_ValCalc_Proc_ReIni(void)
{

	bool stStSpRoll;
	bool stStSpStnd;
	bool stEngStopStSpOffDly;
	
	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
	bool stTrqRampEnaDly;  /* local variable for turn off delay */
	#endif

    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
         (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
    /* reset FlipFlop */
    initValueRAM(FALSE, &bEngStopStSpFF);
    #endif

    /* Engine mount control status initialized */
    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    initValueRAM(0, &EMCtl_stEngMntCtl);
    #endif

    initValueRAM((sint16)PRC_ZERO, &EMDmp_r[0]);
    #if (EMDMP_NUMPS_SY == EMDMP_NUMPS_FOUR)
        initValueRAM((sint16)PRC_ZERO, &EMDmp_r[1]);
        initValueRAM((sint16)PRC_ZERO, &EMDmp_r[2]);
        initValueRAM((sint16)PRC_ZERO, &EMDmp_r[3]);
    #endif

    #if ((EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    initValueRAM(0, &tDlyNrm);
    #endif

    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
         (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
	/* states for start stop roll and stand FlipFlops and Edges */
	initValueRAM(FALSE, &stStSpRoll_Old);
	initValueRAM(FALSE, &stStSpStndTmpFF_Old);
	initValueRAM(FALSE, &stStSpStndRlsFF);
	initValueRAM(FALSE, &stStSpStndTmpFF);
    initValueRAM(FALSE, &stVLoFF);
	initValueRAM(FALSE, &stStSpStndTmpFFER);
	#endif

	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
	stStSpRoll = (uint8) SrvX_TrnOffDly(  FALSE, &tiTurnOffDelay1, 0, DT );
	stStSpStnd = (uint8) SrvX_TrnOffDly(  FALSE, &tiTurnOffDelay2,	0,	DT );
	stTrqRampEnaDly = (uint8) SrvX_TrnOffDly( FALSE, &tiTrqRampTurnOffDelay, 0,	DT );
		#endif
	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || \
     (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
	stEngStopStSpOffDly = (uint8) SrvX_TrnOffDly(  FALSE, &tiTurnOffDelayStSp, 0, DT );
	#endif
}
__PRAGMA_USE__CODE__engda__LowSpeed__END
#endif

 /*
 ***************************************************************************************************
 * Description :    Logic for engine mount and gearbox mount control.
 *
 * Input messages: VehV_v, Tra_numGear, Epm_nEng
 *
 *
 * Output messages: EMCtl_stEngMntCtl, EMDmp_r[%]
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__engda__NormalSpeed__START
void EMCtl_ValCalc_Proc(void)
{

	/* Local variables definitions */
	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
	bool stEngStopStSpOffDly;
	bool bEngStopStSp;
	#endif

    #if ((EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    sint16 rNrmDrv;                 /* The setting of the engine dumper in % */
    uint8  stEngRunning;            /* Is the engine in running state? */
    uint8  stEngRunningWithDelay;   /* Is the delay active? */
    #endif

    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    /* Local variables definitions */
    uint16 stStatML;       	/* register all internal states */
    uint16 stStatGL;        /* register all internal states */
    uint16 stStatMSK;       /* temporary mask values */
    uint8  stEngMntCtl;
	bool stTrqRampEnaDly;   /* local variable for turn off delay */
	
	/* local variables definitions for "dauerbetrieb"*/
	bool bDurOp;
	bool bDurOpTmp1;
	bool bDurOpTmp2;
	bool bDurOpTmp3;
	bool bDurOpTmp4;

	/* local variables for start stop roll and stand conditions */
	bool stVLo;
    bool stStSpStnd;
	bool stStSpStndRls;
    bool stStSpStndTmp;
	bool stStSpRoll;
	bool stStSpStndRoll;

	sint16 stDurOpOnML;
	sint16 stDurOpOnGL;

	bool bHysML;
	bool bHysGL;
	
	sint16 _facNOnOffStrtML;
	sint16 _facNOnOffML ;
	uint8 _stStrtActv ;
	bool _swtSoftShutOffActv ;

    /* State for Hysteresis */
	static bool stDurOpHysML;
	static bool stDurOpHysGL;

    static bool stnHysML;
    static bool sttrqActHysML;
    static bool stvLoHysML;
    static bool stvHiHysML;
    static bool sttrqHysML;

    static bool stnHysGL;
    static bool stvLoHysGL;
    static bool stvHiHysGL;
    static bool sttrqHysGL;

	static bool bNEngML;
    static bool bNEngFF;
	static bool bNEngGL;

    /* clear all states */
    stStatML    = 0;
    stStatGL    = 0;
    stEngMntCtl = 0;
    #endif  /* ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2)) */

    #if (EMDMP_METH_SY == EMDMP_METH_1AND2)
    if ((EMCtl_swtEngMntCtl_C != 0) || (EMCtl_swtEMCtl_C != 0))
    {
        /* priority on reset FlipFlop */
        if ((CoEng_st == COENG_CRANKING)|| (Strt_st == EMCtl_stStrtActv_C))
        {
            /* reset FlipFlop */
            bEngStopStSpFF = FALSE;
        }
        else
        {
            /* engine stall due to start-stop sytem? */
            if (SrvB_GetBit(CoEng_stStalEngReas, COENG_STALSTRTSTOP_BP))
            {
                /* set FlipFlop */
                bEngStopStSpFF = TRUE;
            }
        }
    }
    #elif (EMDMP_METH_SY == EMDMP_METH_EDC16)
    if ((EMCtl_swtEngMntCtl_C) != (0))
    {
        /* priority on reset FlipFlop */
        if ((CoEng_st == COENG_CRANKING)|| (Strt_st == EMCtl_stStrtActv_C))
        {
            /* reset FlipFlop */
            bEngStopStSpFF = FALSE;
        }
        else
        {
            /* engine stall due to start-stop sytem? */
            if (SrvB_GetBit(CoEng_stStalEngReas, COENG_STALSTRTSTOP_BP))
            {
                /* set FlipFlop */
                bEngStopStSpFF = TRUE;
            }
        }
    }
    #elif (EMDMP_METH_SY == EMDMP_METH_HYDDMP1)
    if (EMCtl_swtEMCtl_C != (0))
    {
        /* priority on reset FlipFlop */
        if ((CoEng_st == COENG_CRANKING)|| (Strt_st == EMCtl_stStrtActv_C))
        {
            /* reset FlipFlop */
            bEngStopStSpFF = FALSE;
        }
        else
        {
            /* engine stall due to start-stop sytem? */
            if (SrvB_GetBit(CoEng_stStalEngReas, COENG_STALSTRTSTOP_BP))
            {
                /* set FlipFlop */
                bEngStopStSpFF = TRUE;
            }
        }
    }
    #endif

    #if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) || (EMDMP_METH_SY == EMDMP_METH_HYDDMP1))
	#if (CMBTYP_SY == 1)
	#if (MDG1MSGCNCPT_SC)
	stEngStopStSpOffDly = (uint8) SrvX_TrnOffDly(  ((Epm_nEng < EMCtl_nMinStopStSp_C) && (GET_B_stopping_msg)),
						 &tiTurnOffDelayStSp,
						 SrvB_Mul32(EMCtl_tiEngStopStSpOffDly_C, 10000),
						 DT );
	#else
	stEngStopStSpOffDly = (uint8) SrvX_TrnOffDly(  ((Epm_nEng < EMCtl_nMinStopStSp_C) && (GET_B_stopping)),
						 &tiTurnOffDelayStSp,
						 SrvB_Mul32(EMCtl_tiEngStopStSpOffDly_C, 10000),
						 DT );
	#endif
	#elif (CMBTYP_SY == 0)
	stEngStopStSpOffDly = (uint8) SrvX_TrnOffDly(  ((Epm_nEng < EMCtl_nMinStopStSp_C) && (CoEng_stStopEng == ENGINE_STOPPING)),
						 &tiTurnOffDelayStSp,
						 SrvB_Mul32(EMCtl_tiEngStopStSpOffDly_C, 10000),
						 DT );
	#endif
	bEngStopStSp = (bEngStopStSpFF || stEngStopStSpOffDly) ;

    EMCtl_bEngStopStSp_mp = bEngStopStSp;
    #endif

	#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    /* main switch on */
    if ((EMCtl_swtEngMntCtl_C) != (0))
    {

		/* computation of "Dauerbetrieb" */

		if (Epm_nEng > EMCtl_nEngMinDurOp_C)
		{
			bDurOpTmp1 = SrvB_GetBit(EMCtl_stConfDurOp_C, 0) && (bool)(Strg_stADS > 0) ;

			if ( SrvB_GetBit(EMCtl_stConfDurOp_C, 1) || SrvB_GetBit(EMCtl_stConfDurOp_C, 2) )
			{
				bDurOpTmp2 = !SrvB_GetBit(EMCtl_stConfDurOp_C, 1) || (bool)(HLSDem_nSetPLo > EMCtl_nSetPLoMinDurOp_C) ;
				bDurOpTmp3 = !SrvB_GetBit(EMCtl_stConfDurOp_C, 2) || (bool)(CEngDsT_t > EMCtl_tMinDurOp_C) ;

				bDurOpTmp4 = bDurOpTmp2 && bDurOpTmp3 ;
			}
			else
			{
				bDurOpTmp4 = FALSE ;
			}
			bDurOp = bDurOpTmp1 || bDurOpTmp4 ;
		}
		else
		{
			bDurOp = FALSE ;
		}

		EMCtl_bDurOp_mp = bDurOp;

		bHysML = SrvB_SwitchHystLR_S32_B ( KF_EMCtl_bDurOpML_MAP
			                         , (sint32)(0.4f * FACT_ONE)
			                         , (sint32)(0.6f * FACT_ONE)
			                         , &stDurOpHysML);
		bHysGL = SrvB_SwitchHystLR_S32_B (KF_EMCtl_bDurOpGL_MAP
						             , (sint32)(0.4f * FACT_ONE)
			                         , (sint32)(0.6f * FACT_ONE)
			                         , &stDurOpHysGL);

		if (bDurOp != FALSE)
		{
			/*computation of bDurOpOnML*/
			if (bHysML)
			{
				stDurOpOnML = PRC_100;
			}
			else
			{
				stDurOpOnML = PRC_ZERO;
			}

			/*computation of bDurOpOnGL*/
			if(bHysGL)
			{
				stDurOpOnGL = PRC_100;
			}
			else
			{
				stDurOpOnGL = PRC_ZERO;
			}
		}
		else
		{
			stDurOpOnGL = PRC_ZERO;
			stDurOpOnML = PRC_ZERO;
		}


        /*------------------------------------------------------------------------------------------
        *  Engine mount
        *-----------------------------------------------------------------------------------------*/
        /* Engine speed */

		if (Epm_nEng >= EMCtl_nMaxOnOffStrtML_C)
		{
			bNEngML = FALSE;
		}
		else
		{
			if (Epm_nEng <= EMCtl_nMinOnOffStrtML_C)
			{
				bNEngML = TRUE;
			}
		}
		
		stTrqRampEnaDly = (uint8) SrvX_TrnOffDly( CoEng_bTrqRampEna,
						                              &tiTrqRampTurnOffDelay,
	                              					  SrvB_Mul32(EMCtl_tiTrqRmpEnaDly_C, 10000),
													  DT );

		if ((!stTrqRampEnaDly && stTrqRampEnaDly_Old) || (!(Epm_nEng > 0)))
		{
		    bNEngFF = FALSE;
		}
		else
        {
		    if (Epm_nEng > 0)
		    {
		        bNEngFF = TRUE;
		    }
        }

		
		stTrqRampEnaDly_Old = stTrqRampEnaDly;
		#if (EMCTL_SWTVEHTYPEBHV_SC)
			if (BasSvrAppl_swtCodVehType == EMCtl_swtCodVehTypeCnvtb_C)
			{
			_facNOnOffStrtML = (SrvX_IpoCurveS16(Epm_nEng, EMCtl_facNOnOffStrtMLCnvtb_CUR));
			_facNOnOffML = (SrvX_IpoCurveS16(Epm_nEng, EMCtl_facNOnOffMLCnvtb_CUR)) ;
			_stStrtActv = EMCtl_stStrtActvCnvtb_C ;
			_swtSoftShutOffActv = (EMCtl_swtSoftShutOffActvCnvtb_C!=FALSE) ;
			}
			else
			{
			_facNOnOffStrtML = (SrvX_IpoCurveS16(Epm_nEng, EMCtl_facNOnOffStrtML_CUR));
			_facNOnOffML = (SrvX_IpoCurveS16(Epm_nEng, EMCtl_facNOnOffML_CUR));
			_stStrtActv = EMCtl_stStrtActv_C ;
			_swtSoftShutOffActv = (EMCtl_swtSoftShutOffActv_C != FALSE) ;
			}
		#else
			_facNOnOffStrtML = (SrvX_IpoCurveS16(Epm_nEng, EMCtl_facNOnOffStrtML_CUR));
			_facNOnOffML = (SrvX_IpoCurveS16(Epm_nEng, EMCtl_facNOnOffML_CUR));
			_stStrtActv = EMCtl_stStrtActv_C ;
			_swtSoftShutOffActv = (EMCtl_swtSoftShutOffActv_C != FALSE) ;
		#endif
		if (bNEngML == TRUE)
		{
			if(( SrvB_SwitchHystLR_S32_B ((_facNOnOffStrtML)
	                         , (sint32)(0.4f * FACT_ONE)
	                         , (sint32)(0.6f * FACT_ONE)
	                         , &stnHysML))
				|| (Strt_st == (_stStrtActv)) || ((stTrqRampEnaDly != FALSE) && (_swtSoftShutOffActv) && (bNEngFF != FALSE)))
	        {
	            stStatML |= EMCTL_NIN_MSK;
	        }
		}
		else
		{
	        if(( SrvB_SwitchHystLR_S32_B ((_facNOnOffML)
	                         , (sint32)(0.4f * FACT_ONE)
	                         , (sint32)(0.6f * FACT_ONE)
	                         , &stnHysML))
				|| (Strt_st == (_stStrtActv)) || ((stTrqRampEnaDly != FALSE) && (_swtSoftShutOffActv) && (bNEngFF != FALSE) ))
	        {
	            stStatML |= EMCTL_NIN_MSK;
	        }
		}

        /* vehicle speed below lower limit*/
		stVLo = SrvB_SwitchHystCHD_S32_B (VehV_v, EMCtl_vLoValML_C, EMCtl_vLoHysML_C, &stvLoHysML);
		EMCtl_stVLo_mp = stVLo;

		if (EMCtl_swtStSpOn_C)
		{
			/*Start Stop Roll Conditions*/
			if ( (VehV_v == 0) || (EMCtl_stStSpStndRst) )
			{
				stVLoFF = FALSE ;
			}
			else
			{
				if (stVLo)
				{
					stVLoFF = TRUE ;
				}
			}


			stStSpStndRls = (bool)((SwsVW_stStrtStopSys == 2) && (VehV_v <= EMCtl_vMaxLoStStpRoll_C) && (VehV_v >= EMCtl_vMinLoStStpRoll_C) && stVLoFF) ;
			EMCtl_stStSpStndRls_mp = stStSpStndRls ;

			stStSpRoll = (uint8) SrvX_TrnOffDly(  stStSpStndRls,
									 &tiTurnOffDelay1,
									 SrvB_Mul32(EMCtl_tiTrnOffDlyStSpRoll_C, 10000),
									 DT );
			EMCtl_stStSpRoll_mp = stStSpRoll ;

			EMCtl_stStSpStndRst = (!stStSpRoll && stStSpRoll_Old) ;
			stStSpRoll_Old = stStSpRoll ;

			/* calculate start stop stand conditions */
			if (EMCtl_stStSpStndRst)
			{
				stStSpStndRlsFF = FALSE ;
			}
			else
			{
				if (stStSpStndRls)
				{
					stStSpStndRlsFF = TRUE ;
				}
			}

			stStSpStndTmp = (bool)(stStSpStndRlsFF && (SwsVW_stStrtStopDrv >= 2) && (VehV_v == 0)) ;
			if (stVLo)
			{
				stStSpStndTmpFF = FALSE ;
			}
			else
			{
				if (stStSpStndTmp)
				{
					stStSpStndTmpFF = TRUE ;
				}
			}
			stStSpStndTmpFFER =  (stStSpStndTmpFF && !stStSpStndTmpFF_Old);
			stStSpStndTmpFF_Old = stStSpStndTmpFF ;
			stStSpStnd = (uint8) SrvX_TrnOffDly(  stStSpStndTmpFFER,
												 &tiTurnOffDelay2,
												 SrvB_Mul32(EMCtl_tiTrnOffDlyStSpStnd_C, 10000),
												 DT );
			EMCtl_stStSpStnd_mp = stStSpStnd;

			stStSpStndRoll = (stStSpStnd || stStSpRoll);
		}
		else
		{
			stStSpStndRoll = FALSE ;
		}

		/* vehicle speed below lower limit or Start Stop Roll Conditions for setting of bit 1*/
        if(stVLo || stStSpStndRoll)
        {
            stStatML |= EMCTL_VLOW_MSK;
        }

        /* vehicle speed above upper limit */
        if (!SrvB_SwitchHystCHD_S32_B(VehV_v, EMCtl_vHiValML_C, EMCtl_vHiHysML_C, &stvHiHysML))
        {
            stStatML |= EMCTL_VHIGH_MSK;
        }

        /* torque above limit */
        if( SrvB_SwitchHystCHD_S32_B(AirC_trqDes, EMCtl_trqValML_C, EMCtl_trqHysML_C, &sttrqHysML) )
        {
            stStatML |= EMCTL_TRQHIGH_MSK;
        }

        /* gear neutral */
        if ( Tra_numGear == GEAR0 )
        {
            stStatML |= EMCTL_GEARNEUTRAL_MSK;
        }

        /* vehicle speed inside limits */
        if ((stStatML & (EMCTL_VLOW_MSK | EMCTL_VHIGH_MSK)) == (EMCTL_VLOW_MSK | EMCTL_VHIGH_MSK))
        {
            stStatML |= EMCTL_VIN_MSK;
        }

        /* torque limit active */
        if (   ((EMCtl_swtModeML_C & EMCTL_MODEAC_MSK ) != 0)
            != ((stStatML & EMCTL_TRQHIGH_MSK) != 0))
        {
            stStatML |= EMCTL_TRQACTIVE_MSK;
        }

        /* gear condition active */
        if (   (( EMCtl_swtModeML_C & EMCTL_MODEGEAR_MSK ) != 0)
            != ((stStatML & EMCTL_GEARNEUTRAL_MSK) != 0) )
        {
            stStatML |= EMCTL_GEARACTIVE_MSK;
        }

        /* torque and gear active */
        if (  (stStatML & (EMCTL_TRQACTIVE_MSK | EMCTL_GEARACTIVE_MSK) )
            ==(EMCTL_TRQACTIVE_MSK | EMCTL_GEARACTIVE_MSK) )
        {
            stStatML |= EMCTL_GEARANDTRQ_MSK;
        }

        /* actual torque limit */
        if( SrvB_SwitchHystLR_S32_B (  SrvX_IpoCurveS16(ActMod_trqCrS, EMCtl_facTrqOnOffML_CUR)
                         , (sint32)(0.4f * FACT_ONE)
                         , (sint32)(0.6f * FACT_ONE)
                         , &sttrqActHysML) )
        {
            stStatML |= EMCTL_TRQACTUAL_MSK;
        }

        if ((EMCtl_swtModeML_C & EMCTL_MODETRQ_MSK) == 0)
        {
            /* logic output */
            stStatMSK = (EMCTL_NIN_MSK | EMCTL_VIN_MSK | EMCTL_TRQACTUAL_MSK);
            if ((stStatML & stStatMSK) == stStatMSK)
            {
                stStatML |= EMCTL_MNTCTL_MSK;
            }
        }
        else
        {
            /* logic output */
            if ((stStatML & (EMCTL_NIN_MSK | EMCTL_VIN_MSK | EMCTL_GEARANDTRQ_MSK)) != 0)
            {
                stStatML |= EMCTL_MNTCTL_MSK;
            }
        }

        /*------------------------------------------------------------------------------------------
        *  Gearbox mount
        *-----------------------------------------------------------------------------------------*/
        /* Engine speed */
		if (Epm_nEng >= EMCtl_nMaxOnOffStrtGL_C)
		{
			bNEngGL = FALSE;
		}
		else
		{
			if (Epm_nEng <= EMCtl_nMinOnOffStrtGL_C)
			{
				bNEngGL = TRUE;
			}
		}

		if (bNEngGL == TRUE)
		{
	        if( SrvB_SwitchHystLR_S32_B( SrvX_IpoCurveS16( Epm_nEng, EMCtl_facNOnOffStrtGL_CUR)
	                             , (sint32)(0.4f * FACT_ONE)
	                             , (sint32)(0.6f * FACT_ONE)
	                             , &stnHysGL) )
	        {
	            stStatGL |= EMCTL_NIN_MSK;
	        }
		}
		else
		{
	        if( SrvB_SwitchHystLR_S32_B( SrvX_IpoCurveS16( Epm_nEng, EMCtl_facNOnOffGL_CUR)
	                             , (sint32)(0.4f * FACT_ONE)
	                             , (sint32)(0.6f * FACT_ONE)
	                             , &stnHysGL) )
	        {
	            stStatGL |= EMCTL_NIN_MSK;
	        }
		}

        /* vehicle speed below lower limit */
        if( SrvB_SwitchHystCHD_S32_B(VehV_v, EMCtl_vLoValGL_C, EMCtl_vLoHysGL_C, &stvLoHysGL) )
        {
            stStatGL |= EMCTL_VLOW_MSK;
        }

        /* vehicle speed above upper limit */
        if (!SrvB_SwitchHystCHD_S32_B(VehV_v, EMCtl_vHiValGL_C, EMCtl_vHiHysGL_C, &stvHiHysGL))
        {
            stStatGL |= EMCTL_VHIGH_MSK;
        }

        /* torque above limit */
        if( SrvB_SwitchHystCHD_S32_B(AirC_trqDes, EMCtl_trqValGL_C, EMCtl_trqHysGL_C, &sttrqHysGL) )
        {
            stStatGL |= EMCTL_TRQHIGH_MSK;
        }

        /* gear neutral */
        if ( Tra_numGear == GEAR0 )
        {
            stStatGL |= EMCTL_GEARNEUTRAL_MSK;
        }

        /* vehicle speed inside limits */
        if ( (stStatGL & (EMCTL_VLOW_MSK | EMCTL_VHIGH_MSK) ) == (EMCTL_VLOW_MSK | EMCTL_VHIGH_MSK))
        {
            stStatGL |= EMCTL_VIN_MSK;
        }

        /* torque limit active */
        if (   ((EMCtl_swtModeGL_C & EMCTL_MODEAC_MSK ) != 0)
            != ((stStatGL & EMCTL_TRQHIGH_MSK) != 0))
        {
            stStatGL |= EMCTL_TRQACTIVE_MSK;
        }

        /* gear condition active */
        if (   (( EMCtl_swtModeGL_C & EMCTL_MODEGEAR_MSK ) != 0)
            != ((stStatGL & EMCTL_GEARNEUTRAL_MSK) != 0) )
        {
            stStatGL |= EMCTL_GEARACTIVE_MSK;
        }

        /* torque and gear active */
        if (   (stStatGL & (EMCTL_TRQACTIVE_MSK | EMCTL_GEARACTIVE_MSK) )
            == (EMCTL_TRQACTIVE_MSK | EMCTL_GEARACTIVE_MSK) )
        {
            stStatGL |= EMCTL_GEARANDTRQ_MSK;
        }

        /* logic output */
        if ((stStatGL & (EMCTL_NIN_MSK | EMCTL_VIN_MSK | EMCTL_GEARANDTRQ_MSK)) != 0)
        {
            stStatGL |= EMCTL_MNTCTL_MSK;
        }

        /* Updating status of engine mount control */
        if ((stStatML & EMCTL_MNTCTL_MSK) != 0)
        {
            stEngMntCtl |= (EMCTL_ST_MLS1 | EMCTL_ST_MLS2);
        }

        /* Updating status of gearbox mount control */
        if ((stStatGL & EMCTL_MNTCTL_MSK) != 0)
        {
            stEngMntCtl |= (EMCTL_ST_GTL1 | EMCTL_ST_GTL2);
        }

        /* Updating message for engine mount control */
        if (bEngStopStSp != FALSE)
        {
            EMDmp_r[0] = EMCtl_rEngStop_C;
        }
        else
        {
			if (bDurOp != FALSE)
			{
				EMDmp_r[0] = stDurOpOnML ;
			}
			else
			{
	            if ((stEngMntCtl & EMCTL_ST_MLS1) != 0)
	            {
	                EMDmp_r[0] = PRC_100;
	            }
	            else
	            {
	                EMDmp_r[0] = PRC_ZERO;
	            }
			}
        }

        #if (EMDMP_NUMPS_SY == EMDMP_NUMPS_FOUR)
        /* Updating message for engine mount control */
        if (bEngStopStSp != FALSE)
        {
            EMDmp_r[1] = EMCtl_rEngStop_C;
        }
        else
        {
			if (bDurOp != FALSE)
			{
				EMDmp_r[1] = stDurOpOnML ;
			}
			else
			{
	            if ((stEngMntCtl & EMCTL_ST_MLS2) != 0)
	            {
	                EMDmp_r[1] = PRC_100;
	            }
	            else
	            {
	                EMDmp_r[1] = PRC_ZERO;
	            }
			}
        }

        /* Updating message for Gearbox mount control */
        if (bEngStopStSp != FALSE)
        {
            EMDmp_r[2] = EMCtl_rEngStop_C;
        }
        else
        {
				if (bDurOp != FALSE)
			{
				EMDmp_r[2] = stDurOpOnGL ;
			}
			else
			{
	            if ((stEngMntCtl & EMCTL_ST_GTL1) != 0)
	            {
	                EMDmp_r[2] = PRC_100;
	            }
	            else
	            {
	                EMDmp_r[2] = PRC_ZERO;
	            }
			}
        }

        /* Updating message for Gearbox mount control */
        if (bEngStopStSp != FALSE)
        {
            EMDmp_r[3] = EMCtl_rEngStop_C;
        }
        else
        {
			if (bDurOp != FALSE)
			{
				EMDmp_r[3] = stDurOpOnGL ;
			}
			else
			{
	            if ((stEngMntCtl & EMCTL_ST_GTL2) != 0)
	            {
	                EMDmp_r[3] = PRC_100;
	            }
	            else
	            {
	                EMDmp_r[3] = PRC_ZERO;
	            }
			}
        }
        #endif

        /* updating message */
        EMCtl_stEngMntCtl = stEngMntCtl;
    }
    /* (EMCtl_swtEngMntCtl_C == 0) */
    else
    {
        /* main switch off */
        EMCtl_stEngMntCtl = 0;

        #if (EMDMP_METH_SY == EMDMP_METH_1AND2)
        if (EMCtl_swtEMCtl_C == 0)
        #endif
        {
            EMDmp_r[0] = PRC_ZERO;
        }
        #if (EMDMP_NUMPS_SY == EMDMP_NUMPS_FOUR)
        EMDmp_r[1] = PRC_ZERO;
        EMDmp_r[2] = PRC_ZERO;
        EMDmp_r[3] = PRC_ZERO;
        #endif
    }

    /* Update measuring points */
    EMCtl_stStatML_mp = stStatML;
    EMCtl_stStatGL_mp = stStatGL;
    #endif  /* ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2)) */


    #if ((EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    /* If the function is enabled */
    if (EMCtl_swtEMCtl_C != 0)
    {
        /* get current engine state */
        stEngRunning = (CoEng_st == COENG_RUNNING);
        stEngRunningWithDelay = stEngRunning;

        if (stEngRunning)
        {
            /* Wait for the delay befor setting the state to active */
            /* MISRA RULE 42 VIOLATION: "The coma operator is part of the macro" */
            stEngRunningWithDelay = (uint8) SrvX_TrnOnDly(  stEngRunning,
                                                            &tiTurnOnDelay,
                                                            SrvB_Mul32(tDlyNrm, NORM_SEC_US),
                                                            DT );
        }
        else
        {
            /* The ratio for pre-running engine is used in the first time of the running phase */
            tDlyNrm = SrvX_IpoMapS16S16(CEngDsT_t, EnvT_t, EMCtl_tiDlyDrvAct_MAP);
        }

        if (bEngStopStSp != FALSE)
        {
            rNrmDrv = EMCtl_rEngStop_C;
        }
        else
        {
            /* Translate N to engine dumper value */
            if (SyC_stSub == SYC_POSTDRIVE)
            {
                rNrmDrv = EMCtl_rPstDrv_C;
            }
            else if (stEngRunningWithDelay != FALSE)
            {
                rNrmDrv = SrvX_IpoCurveS16(Epm_nEng, EMCtl_rNToR_CUR);
            }
            else
            {
                rNrmDrv = EMCtl_rPreDrv_C;
            }
        }

        EMDmp_r[0] = rNrmDrv;
    }
    #endif  /* ((EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2)) */
}
__PRAGMA_USE__CODE__engda__NormalSpeed__END
