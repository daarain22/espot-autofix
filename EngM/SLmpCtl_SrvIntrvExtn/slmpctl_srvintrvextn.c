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
#include "slmpctl_srvintrvextn_inf.h"
#include "slmpctl_srvintrvextn_priv.h"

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
__PRAGMA_USE__bdint__50ms_1s__RAM__s32__START

#if ((OILLVL_INDCRCALC_SC == 0)&&((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)))
static SrvB_SWTmrS32 tmrPlausWIV; /* Enable timer for short time mean value and oil-level counter */
#endif

__PRAGMA_USE__bdint__50ms_1s__RAM__s32__END

__PRAGMA_USE__bdint__50ms_1s__RAM__x8__START

#if(COMVERS_SC == COMVERS_MLBEVO)
static uint8  lSrvIntrvMin;            /* Interval Wmin information */
static uint8  lSrvIntrvMax;            /* Interval Wmax information */
static uint8  tiSrvIntrvMin;           /* Minimum Time Interval before Service information */
static uint8  tiSrvIntrvMax;           /* Maximum Time Interval before Service information */
#endif

__PRAGMA_USE__bdint__50ms_1s__RAM__x8__END

#if (CMBTYP_SY == CMBTYP_DS)
#if (SLMPCTL_RGNOILCHGREQ_SC)

static real32 tiRgnSec;                /* Accumulated Regeneration time (in sec) */
static real32 tiEngRunSec;             /* Accumulated engine run time (in sec) */
static uint8 bOilChgDne_loc;           /* Oil change done */
		
#endif
#endif



/*
 ***************************************************************************************************
 *
 * File                 : slmpctl_srvintrvextn.c
 * Function Name        : SLmpCtl_SrvIntrvExtn_Proc_Ini
 * Function description : Init process. Initializes send messages and process related messages.
 *
 * Source               :
 *
 * Input messages       : Name                       Description
 *                        none                       -
 *
 * Output messages      : Name                       Description

 *                        SLmpCtl_dSotEquiv          Soot Equivalent information
 *                        SLmpCtl_dWearEquiv         Wear Equivalent information
 *                        SLmpCtl_dConsEquiv         Consumption information
 *                        SLmpCtl_bEquivAvl          Availability status for soot/wear Equivalent
 *                        SLmpCtl_volOilShrtTAvrg    Short time mean value
 *                        SLmpCtl_dOilLvlCnt         Oil level counter information
 *                        SLmpCtl_bOilLvlCntAvl      Availability status for STMV/oil count info.
 *	                      SLmpCtl_rTiQuo 			 Time Quotient
 *                     	  SLmpCtl_tiEngRunHrs        Total engine On time (in Hrs)
 *					      SLmpCtl_tiRgnHrs           Total Regeneration time (in Hrs)
 *						  SLmpCtl_flgOilChgReq		 Request for oil change
 * 
 * Remarks              :
 *
 * Exceptions           :
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__bdint__LowSpeed__START

void SLmpCtl_SrvIntrvExtn_Proc_Ini(void)
{
#if (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY)
	bool flgAct;
	bool flgSens;
	#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS) && (FLXR_SY > 0))
	bool bOilWrnThresOfsExs;
	sint16  temp1_s16;
	real32 volConsIdxFr_real;  /* temporary variable to hold the Accumulated consumption index information for GS system for Flexray*/
	sint16 temp2_s16;
	sint16 temp3_s16;
	sint16 temp4_s16;
		#if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
			uint8   OilSensor_CW;
		#endif
	#endif
#endif
#if(COMVERS_SC == COMVERS_MLBEVO)
	bool swtFCodSLmpCtl = FALSE;                  /* To check the WIV is deactivated by functioncoding  */
	bool swtCodSvcIntrvExtn = FALSE;              /* To check concern coding  */

    /* Check if WIV is deactivated by functioncoding */
    swtFCodSLmpCtl = (SrvB_GetBit(BasSvrAppl_stFCodPresent,BASSVRAPPL_STPOS_SLMPCTL_BP)
                      &&((BasSvrAppl_swtFCodSLmpCtl == BASSVRAPPL_SLMPCTL_DISABLE_OTS_HW)
                      ||(BasSvrAppl_swtFCodSLmpCtl == BASSVRAPPL_SLMPCTL_DISABLE_OTS_CAN)));

    /* check concern coding */
    #if ((VARCOD_SY == 3) && (OIL_SWTSCVINTRVEXTN_SC == 1))
    swtCodSvcIntrvExtn = ((BasSvrAppl_swtCodSvcIntrvExtn == 0)
                          || (BasSvrAppl_swtCodSvcIntrvExtn == 2));
    #endif

    if( swtCodSvcIntrvExtn || swtFCodSLmpCtl )
    {
        lSrvIntrvMin  = SLmpCtl_lSrvIntrvMinNoWIV_C;
        lSrvIntrvMax  = SLmpCtl_lSrvIntrvMaxNoWIV_C;
        tiSrvIntrvMin = SLmpCtl_tiSrvIntrvMinNoWIV_C;
        tiSrvIntrvMax = SLmpCtl_tiSrvIntrvMaxNoWIV_C;
    }
    else
    {
        lSrvIntrvMin  = SLmpCtl_lSrvIntrvMin_C;
        lSrvIntrvMax  = SLmpCtl_lSrvIntrvMax_C;
        tiSrvIntrvMin = SLmpCtl_tiSrvIntrvMin_C;
        tiSrvIntrvMax = SLmpCtl_tiSrvIntrvMax_C;
    }
    /* init send messages */
    SLmpCtl_lSrvIntrvMin        = lSrvIntrvMin;
    SLmpCtl_lSrvIntrvMax        = lSrvIntrvMax;
    SLmpCtl_tiSrvIntrvMin       = tiSrvIntrvMin;
    SLmpCtl_tiSrvIntrvMax       = tiSrvIntrvMax;
#endif	
	/*WIV2 not supported any longer*/
	/* definition / init of WIV2 wear and sot index due to the fact that these values are still imported in other modules*/
	SLmpCtl_dWearIdx = 0;
	SLmpCtl_dSotIdx = 0;

#if (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY)

    /**********************************************************************************************/
    /* Function Coding for SLmpCtl                                                                */
    /**********************************************************************************************/

    #if (OIL_SWTSCVINTRVEXTN_SC > 0)
    /* Check whether the Variant Coding for SLmpCtl is activated */
    flgAct = (SLmpCtl_swtCodSvcIntrvExtn_C > 0);
    /* Check whether there is a level sensor or not */
    flgSens = (BasSvrAppl_swtCodSvcIntrvExtn == 1);
    #else
    flgAct = FALSE ;
    flgSens = FALSE ;
    #endif
    if (flgAct)
    {
        /* Activate or deactivate SLmpCtl through variant coding*/
        SLmpCtl_swtEna = flgSens ;
    }
    /* Check whether the Function Coding for SLmpCtl is present */
    else if ( SrvB_GetBit(BasSvrAppl_stFCodPresent, BASSVRAPPL_STPOS_SLMPCTL_BP)
         != FALSE )
    {
        /* Activate or deactivate SLmpCtl through Function code */
        SLmpCtl_swtEna  =  SrvB_GetBit( BasSvrAppl_swtFCodSLmpCtl,
                                        BASSVRAPPL_CODE_SLMPCTL_BP );
    }
    else
    {
        /* Activate or deactivate SLmpCtl through calibration parameter */
        SLmpCtl_swtEna  =  SLmpCtl_swtEna_C;
    }
    /**********************************************************************************************/

    /* Initialise the type of Service Interval Extension */
    SLmpCtl_swtTyp  =  SLmpCtl_swtTyp_C;

#if (SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY)
    SLmpCtl_swtTyp = SLMPCTL_SWTTYP_WIV3;
#endif
#if (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY)
    SLmpCtl_swtTyp = SLMPCTL_SWTTYP_WIV4;
#endif


#if ((OILLVL_INDCRCALC_SC == 0) &&((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)))
    /* Initialisation section for WIV3 messages */
    SLmpCtl_volOilShrtTAvrg = VOLFILGLVL_ZERO;
    SLmpCtl_aTrnvrsAcc      = ACCGRV_ZERO;

    /* Initialisation of WIV3 Measuring points */
    SLmpCtl_facQl_mp         = SLMPCTL_FACQL_ZERO;
#endif

    /* Check whether SLmpCtl is deactivated or NOWIV is selected */
    if (SLmpCtl_swtEna == FALSE)
    {
#if (OILLVL_INDCRCALC_SC == 0)
		/* Initialize the signal quality as defective (12)*/
        DSM_RepSignalQuality(DSQ_SLmpCtlShrtTAvrg, DSM_QUAL_DEFAULT);
#endif
    }
    /* Only if SLmpCtl is activated */
    else
    {
#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
        /* Start the Timer only in case of WIV3 selection */
        if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV3)
        {
#if (OILLVL_INDCRCALC_SC == 0)
			/* Start the timer */
            SrvB_StartSWTmrS32(&tmrPlausWIV);
            SrvX_PT1SetState ( &stEngFlt, EPM_N_ZERO);                   /* init PT1 */
            SrvX_PT1SetState ( &stTrnvrsFlt, ACCGRV_ZERO );              /* init PT1 */
            dFilgLvlCnt   = 1;
#endif
#if (FLXR_SY == 0)
            lEquivCalc = (uint16)SrvB_Mul16( SLmpCtl_lEquivCalc_C, 10 );
#endif			
			dEquivCnt     = 1;
        }
#endif
#if ((SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
        /* Initialize the statics for the case of WIV4 selection */
        if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV4)
        {
#if (FLXR_SY == 0)		
            lEquivCalc = (uint16)SrvB_Mul16( SLmpCtl_lEquivCalc_C, 10 );
#endif
            dEquivCnt     = 1;
            dFilgLvlCnt   = 1;
        }
#endif
    }

#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (FLXR_SY > 0) && (CMBTYP_SY == CMBTYP_DS))
/* Clear the overflow flag*/
CLR_SLmpCtl_bSotEquivFrOvf;
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_DS) && (FLXR_SY > 0))
/* Clear the overflow flag*/
CLR_SLmpCtl_bWearEquivFrOvf;
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS) && (FLXR_SY > 0))
/* Clear the overflow flag*/
CLR_SLmpCtl_bConsEquivFrOvf;
temp1_s16 = 0;
temp2_s16 = 0;
#if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
OilSensor_CW = SLmpCtl_OilSensor_CW;
#endif

volConsIdxFr_real = ((real32)SLmpCtl_dConsEquivFrResDiff / 50000000.0F) ;

/*fuel consumption per cylinder required for service interval*/
/* Liter to Micro liter conversion is taken care */
volConsIdxFr_real =((real32)SLmpCtl_volFlCPrCylSrv_C * 1000.0F ) * volConsIdxFr_real;  
volConsIdxFr_real = volConsIdxFr_real * (real32)NUMCYLACT_SY ; /* Multiply by NUMCYLACT_SY*/


        if (DSM_GetDscPermission(FId_SLmpCtlOilTErr) != FALSE)
        {
                /* if the Oil temperature information for WIV has no error */
                #if (OILTADC_SY > 0)
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )0 ) ) ? OilSwmpT_tADC : temp1_s16 ) );
                #else
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                #endif
				    
				temp2_s16 = SrvX_IpoCurveS16(temp1_s16,SLmpCtl_dOilTEstFac_CUR);
				if(temp2_s16 != 0)  /*Check for division by zero*/
				{
				volConsIdxFr_real = (volConsIdxFr_real / ((real32)temp2_s16 * 0.01F)) ;
				}
        }

		else
		{
			/* if error is present in oil temperature use a substitute value */

			temp2_s16 = SLmpCtl_dOilTEstFacErr_C ;
			if(temp2_s16 != 0)  /*Check for division by zero*/
			{
			volConsIdxFr_real = (volConsIdxFr_real / ((real32)temp2_s16 * 0.01F));
			}
        }   
			
			/* Division by Xt, turbo factor */
			if (((temp1_s16 > SLmpCtl_tFacTrb_C) ||
				 (DSM_GetDscPermission(FId_SLmpCtlOilTErr) == FALSE)) &&
				(Com_dAirIndSys == 0))
			{

				if(SLmpCtl_dFacTrb_C != 0)  /*Check for division by zero*/
				{
				volConsIdxFr_real = (volConsIdxFr_real / ((real32)SLmpCtl_dFacTrb_C * 0.01F));
				}
			temp3_s16 = SLmpCtl_dFacTrb_C;
			}
			else
			{
			temp3_s16 = 1;
			}
			/* else, the Division factor Xt=1 */	
			/* Division by Xoelv, oil level estimation factor */
			bOilWrnThresOfsExs = Dspl_bOilWrnThresOfsExs;
			if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV4)
			{
				#if (OILLVL_INDCRCALC_SC == 0)
                    bOilWrnThresOfsExs = SLmpCtl_bOilOfs;
				#else
					bOilWrnThresOfsExs = OilLvl_bOilWrnThresOfsExs;
				#endif
			}
			/* else, like WIV3 */
			if (bOilWrnThresOfsExs == FALSE)
			{

				if(SLmpCtl_dOilLvlEstFac_C != 0)  /*Check for division by zero*/
				{
				volConsIdxFr_real = (volConsIdxFr_real / ((real32)SLmpCtl_dOilLvlEstFac_C * 0.01F));
				}
				temp4_s16 = SLmpCtl_dOilLvlEstFac_C;
			}
			else
			{
			temp4_s16 =1; 
			}
			/* else, the division factor Xoelv = 1 */	
			
			if((temp2_s16 != 0)&&(temp3_s16 != 0)&&(temp4_s16!=0)) /*Check for division by zero*/
			{
			(volConsIdxFr_real = ((volConsIdxFr_real > -2147483648.0F) ? ((volConsIdxFr_real < 2147483647.0F) ? volConsIdxFr_real : 2147483647.0F) : -2147483648.0F));
			}
			else
			{
			volConsIdxFr_real = (real32)MAXSINT32;
			}
			volConsIdxFr = (sint32)volConsIdxFr_real;

#endif
    /* Init for static variables */
#if (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY)
    initValueRAM((sint16) LENGTH_ZERO,                   &lSotIdx             );
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (FLXR_SY == 0))
    initValueRAM((uint16) LENGTH_ZERO,                   &lSotIdxAvrg         );
    initValueRAM((uint16) LENGTH_ZERO,                   &lWearIdxAvrg        );
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (FLXR_SY > 0) && (CMBTYP_SY == CMBTYP_DS))
    lSotIdxFr  = SrvB_Div_U32U32_U32(SrvB_MulDiv_U32U32U32_U32(SLmpCtl_dSotEquivFrResDiff, SLmpCtl_lEquivCalc_C, SLmpCtl_facSot_C)
	                                 ,10);
									 
    lWearIdxFr = SrvB_Div_U32U32_U32(SrvB_MulDiv_U32U32U32_U32(SLmpCtl_dWearEquivFrResDiff, SLmpCtl_lEquivCalc_C, SLmpCtl_facWear_C)
	                                 ,10);
									 

#endif

#if ((OILLVL_INDCRCALC_SC == 0) && ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)))
    initValueRAM((sint32) VOLFILGLVL_ZERO,               &volOilShrtTAvrgTmp  );
    initValueRAM((sint16) ACCGRV_ZERO,                   &aTrnvrsFlt          );
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS) && (FLXR_SY == 0))
    initValueRAM(0, &SLmpCtl_dConsEquiv);
#endif

#if (CMBTYP_SY == CMBTYP_DS)
#if (SLMPCTL_RGNOILCHGREQ_SC)

	/* Retrieve the engine run time and regeneration time during Ini*/
	if (SLmpCtl_swtRgnOilChg_C)
	{
	 tiRgnSec = ((real32)SLmpCtl_tiRgnSec);
	 tiEngRunSec = ((real32)SLmpCtl_tiEngRunSec);
	}
	else
	{
	 SLmpCtl_rTiQuo = 0;
	 SLmpCtl_tiEngRunHrs = 0;
	 SLmpCtl_tiEngRunSec = 0.0F;
	 SLmpCtl_tiRgnHrs = 0;
	 SLmpCtl_tiRgnSec = 0.0F;
	 SLmpCtl_flgOilChgReq = FALSE;
	}

#endif
#endif

#else
#if (OILLVL_INDCRCALC_SC == 0)    
	/* (SLMPCTL_WIV_NOWIV == SLMPCTL_SWTWIV_SY) */
    DSM_RepSignalQuality(DSQ_SLmpCtlShrtTAvrg, DSM_QUAL_DEFAULT);
#endif	
#endif

}

__PRAGMA_USE__CODE__bdint__LowSpeed__END

/*
 ***************************************************************************************************
 *
 * File                 : slmpctl_srvintrvextn.c
 * Function Name        : SLmpCtl_SrvIntrvExtn_Proc_ReIni
 * Function description : ReInitialisation process. Initializes send messages and process related messages.
 *
 * Source               :
 *
 * Input messages       : Name                       Description
 *                        none                       -
 *
 * Output messages      : Name                       Description

 *                        SLmpCtl_dSotEquiv          Soot Equivalent information
 *                        SLmpCtl_dWearEquiv         Wear Equivalent information
 *                        SLmpCtl_dConsEquiv         Consumption information
 *                        SLmpCtl_bEquivAvl          Availability status for soot/wear Equivalent
 *                        SLmpCtl_volOilShrtTAvrg    Short time mean value
 *                        SLmpCtl_dOilLvlCnt         Oil level counter information
 *                        SLmpCtl_bOilLvlCntAvl      Availability status for STMV/oil count info.
 *	                      SLmpCtl_rTiQuo 			 Time Quotient
 *                     	  SLmpCtl_tiEngRunHrs        Total engine On time (in Hrs)
 *					      SLmpCtl_tiRgnHrs           Total Regeneration time (in Hrs)
 *						  SLmpCtl_flgOilChgReq		 Request for oil change
 * 
 * Remarks              :
 *
 * Exceptions           :
 *
 ***************************************************************************************************
 */
 


#if (POSTDRV_SOFTRST_SY == 0)
__PRAGMA_USE__CODE__bdint__LowSpeed__START

void SLmpCtl_SrvIntrvExtn_Proc_ReIni(void)
{
#if (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY)
	bool flgAct;
	bool flgSens;
	#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS) && (FLXR_SY > 0))
	bool bOilWrnThresOfsExs;
	sint16  temp1_s16;
	real32 volConsIdxFr_real;  /* temporary variable to hold the Accumulated consumption index information for GS system for Flexray*/
	sint16 temp2_s16;
	sint16 temp3_s16;
	sint16 temp4_s16;
		#if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
			uint8   OilSensor_CW;
		#endif
	#endif
#endif
#if(COMVERS_SC == COMVERS_MLBEVO)
	bool swtFCodSLmpCtl = FALSE;                  /* To check the WIV is deactivated by functioncoding  */
	bool swtCodSvcIntrvExtn = FALSE;              /* To check concern coding  */

    /* Check if WIV is deactivated by functioncoding */
    swtFCodSLmpCtl = (SrvB_GetBit(BasSvrAppl_stFCodPresent,BASSVRAPPL_STPOS_SLMPCTL_BP)
                      &&((BasSvrAppl_swtFCodSLmpCtl == BASSVRAPPL_SLMPCTL_DISABLE_OTS_HW)
                      ||(BasSvrAppl_swtFCodSLmpCtl == BASSVRAPPL_SLMPCTL_DISABLE_OTS_CAN)));

    /* check concern coding */
    #if ((VARCOD_SY == 3) && (OIL_SWTSCVINTRVEXTN_SC == 1))
    swtCodSvcIntrvExtn = ((BasSvrAppl_swtCodSvcIntrvExtn == 0)
                          || (BasSvrAppl_swtCodSvcIntrvExtn == 2));
    #endif

    if( swtCodSvcIntrvExtn || swtFCodSLmpCtl )
    {
        lSrvIntrvMin  = SLmpCtl_lSrvIntrvMinNoWIV_C;
        lSrvIntrvMax  = SLmpCtl_lSrvIntrvMaxNoWIV_C;
        tiSrvIntrvMin = SLmpCtl_tiSrvIntrvMinNoWIV_C;
        tiSrvIntrvMax = SLmpCtl_tiSrvIntrvMaxNoWIV_C;
    }
    else
    {
        lSrvIntrvMin  = SLmpCtl_lSrvIntrvMin_C;
        lSrvIntrvMax  = SLmpCtl_lSrvIntrvMax_C;
        tiSrvIntrvMin = SLmpCtl_tiSrvIntrvMin_C;
        tiSrvIntrvMax = SLmpCtl_tiSrvIntrvMax_C;
    }
    /* init send messages */
    SLmpCtl_lSrvIntrvMin        = lSrvIntrvMin;
    SLmpCtl_lSrvIntrvMax        = lSrvIntrvMax;
    SLmpCtl_tiSrvIntrvMin       = tiSrvIntrvMin;
    SLmpCtl_tiSrvIntrvMax       = tiSrvIntrvMax;
#endif	
	/*WIV2 not supported any longer*/
	/* definition / init of WIV2 wear and sot index due to the fact that these values are still imported in other modules*/
	SLmpCtl_dWearIdx = 0;
	SLmpCtl_dSotIdx = 0;

#if (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY)

    /**********************************************************************************************/
    /* Function Coding for SLmpCtl                                                                */
    /**********************************************************************************************/

    #if (OIL_SWTSCVINTRVEXTN_SC > 0)
    /* Check whether the Variant Coding for SLmpCtl is activated */
    flgAct = (SLmpCtl_swtCodSvcIntrvExtn_C > 0);
    /* Check whether there is a level sensor or not */
    flgSens = (BasSvrAppl_swtCodSvcIntrvExtn == 1);
    #else
    flgAct = FALSE ;
    flgSens = FALSE ;
    #endif
    if (flgAct)
    {
        /* Activate or deactivate SLmpCtl through variant coding*/
        SLmpCtl_swtEna = flgSens ;
    }
    /* Check whether the Function Coding for SLmpCtl is present */
    else if ( SrvB_GetBit(BasSvrAppl_stFCodPresent, BASSVRAPPL_STPOS_SLMPCTL_BP)
         != FALSE )
    {
        /* Activate or deactivate SLmpCtl through Function code */
        SLmpCtl_swtEna  =  SrvB_GetBit( BasSvrAppl_swtFCodSLmpCtl,
                                        BASSVRAPPL_CODE_SLMPCTL_BP );
    }
    else
    {
        /* Activate or deactivate SLmpCtl through calibration parameter */
        SLmpCtl_swtEna  =  SLmpCtl_swtEna_C;
    }
    /**********************************************************************************************/

    /* Initialise the type of Service Interval Extension */
    SLmpCtl_swtTyp  =  SLmpCtl_swtTyp_C;

#if (SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY)
    SLmpCtl_swtTyp = SLMPCTL_SWTTYP_WIV3;
#endif
#if (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY)
    SLmpCtl_swtTyp = SLMPCTL_SWTTYP_WIV4;
#endif


#if ((OILLVL_INDCRCALC_SC == 0) &&((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)))
    /* Initialisation section for WIV3 messages */
    SLmpCtl_volOilShrtTAvrg = VOLFILGLVL_ZERO;
    SLmpCtl_aTrnvrsAcc      = ACCGRV_ZERO;

    /* Initialisation of WIV3 Measuring points */
    SLmpCtl_facQl_mp         = SLMPCTL_FACQL_ZERO;
#endif

    /* Check whether SLmpCtl is deactivated or NOWIV is selected */
    if (SLmpCtl_swtEna == FALSE)
    {
#if (OILLVL_INDCRCALC_SC == 0)
		/* Initialize the signal quality as defective (12)*/
        DSM_RepSignalQuality(DSQ_SLmpCtlShrtTAvrg, DSM_QUAL_DEFAULT);
#endif
    }
    /* Only if SLmpCtl is activated */
    else
    {
#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
        /* Start the Timer only in case of WIV3 selection */
        if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV3)
        {
#if (OILLVL_INDCRCALC_SC == 0)
			/* Start the timer */
            SrvB_StartSWTmrS32(&tmrPlausWIV);
            SrvX_PT1SetState ( &stEngFlt, EPM_N_ZERO);                   /* init PT1 */
            SrvX_PT1SetState ( &stTrnvrsFlt, ACCGRV_ZERO );              /* init PT1 */
            dFilgLvlCnt   = 1;
#endif
#if (FLXR_SY == 0)
            lEquivCalc = (uint16)SrvB_Mul16( SLmpCtl_lEquivCalc_C, 10 );
#endif			
			dEquivCnt     = 1;
        }
#endif
#if ((SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
        /* Initialize the statics for the case of WIV4 selection */
        if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV4)
        {
#if (FLXR_SY == 0)		
            lEquivCalc = (uint16)SrvB_Mul16( SLmpCtl_lEquivCalc_C, 10 );
#endif
            dEquivCnt     = 1;
            dFilgLvlCnt   = 1;
        }
#endif
    }

#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (FLXR_SY > 0) && (CMBTYP_SY == CMBTYP_DS))
/* Clear the overflow flag*/
CLR_SLmpCtl_bSotEquivFrOvf;
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_DS) && (FLXR_SY > 0))
/* Clear the overflow flag*/
CLR_SLmpCtl_bWearEquivFrOvf;
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS) && (FLXR_SY > 0))
/* Clear the overflow flag*/
CLR_SLmpCtl_bConsEquivFrOvf;
temp1_s16 = 0;
temp2_s16 = 0;
#if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
OilSensor_CW = SLmpCtl_OilSensor_CW;
#endif

volConsIdxFr_real = ((real32)SLmpCtl_dConsEquivFrResDiff / 50000000.0F) ;

/*fuel consumption per cylinder required for service interval*/
/* Liter to Micro liter conversion is taken care */
volConsIdxFr_real =((real32)SLmpCtl_volFlCPrCylSrv_C * 1000.0F ) * volConsIdxFr_real;  
volConsIdxFr_real = volConsIdxFr_real * (real32)NUMCYLACT_SY ; /* Multiply by NUMCYLACT_SY*/


        if (DSM_GetDscPermission(FId_SLmpCtlOilTErr) != FALSE)
        {
                /* if the Oil temperature information for WIV has no error */
                #if (OILTADC_SY > 0)
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )0 ) ) ? OilSwmpT_tADC : temp1_s16 ) );
                #else
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                #endif
				    
				temp2_s16 = SrvX_IpoCurveS16(temp1_s16,SLmpCtl_dOilTEstFac_CUR);
				if(temp2_s16 != 0)  /*Check for division by zero*/
				{
				volConsIdxFr_real = (volConsIdxFr_real / ((real32)temp2_s16 * 0.01F)) ;
				}
        }

		else
		{
			/* if error is present in oil temperature use a substitute value */

			temp2_s16 = SLmpCtl_dOilTEstFacErr_C ;
			if(temp2_s16 != 0)  /*Check for division by zero*/
			{
			volConsIdxFr_real = (volConsIdxFr_real / ((real32)temp2_s16 * 0.01F));
			}
        }   
			
			/* Division by Xt, turbo factor */
			if (((temp1_s16 > SLmpCtl_tFacTrb_C) ||
				 (DSM_GetDscPermission(FId_SLmpCtlOilTErr) == FALSE)) &&
				(Com_dAirIndSys == 0))
			{

				if(SLmpCtl_dFacTrb_C != 0)  /*Check for division by zero*/
				{
				volConsIdxFr_real = (volConsIdxFr_real / ((real32)SLmpCtl_dFacTrb_C * 0.01F));
				}
			temp3_s16 = SLmpCtl_dFacTrb_C;
			}
			else
			{
			temp3_s16 = 1;
			}
			/* else, the Division factor Xt=1 */	
			/* Division by Xoelv, oil level estimation factor */
			bOilWrnThresOfsExs = Dspl_bOilWrnThresOfsExs;
			if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV4)
			{
				#if (OILLVL_INDCRCALC_SC == 0)
                    bOilWrnThresOfsExs = SLmpCtl_bOilOfs;
				#else
					bOilWrnThresOfsExs = OilLvl_bOilWrnThresOfsExs;
				#endif
			}
			/* else, like WIV3 */
			if (bOilWrnThresOfsExs == FALSE)
			{

				if(SLmpCtl_dOilLvlEstFac_C != 0)  /*Check for division by zero*/
				{
				volConsIdxFr_real = (volConsIdxFr_real / ((real32)SLmpCtl_dOilLvlEstFac_C * 0.01F));
				}
				temp4_s16 = SLmpCtl_dOilLvlEstFac_C;
			}
			else
			{
			temp4_s16 =1; 
			}
			/* else, the division factor Xoelv = 1 */	
			
			if((temp2_s16 != 0)&&(temp3_s16 != 0)&&(temp4_s16!=0)) /*Check for division by zero*/
			{
			(volConsIdxFr_real = ((volConsIdxFr_real > -2147483648.0F) ? ((volConsIdxFr_real < 2147483647.0F) ? volConsIdxFr_real : 2147483647.0F) : -2147483648.0F));
			}
			else
			{
			volConsIdxFr_real = (real32)MAXSINT32;
			}
			volConsIdxFr = (sint32)volConsIdxFr_real;

#endif
    /* Init for static variables */
#if (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY)
    initValueRAM((sint16) LENGTH_ZERO,                   &lSotIdx             );
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (FLXR_SY == 0))
    initValueRAM((uint16) LENGTH_ZERO,                   &lSotIdxAvrg         );
    initValueRAM((uint16) LENGTH_ZERO,                   &lWearIdxAvrg        );
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (FLXR_SY > 0) && (CMBTYP_SY == CMBTYP_DS))
    lSotIdxFr  = SrvB_Div_U32U32_U32(SrvB_MulDiv_U32U32U32_U32(SLmpCtl_dSotEquivFrResDiff, SLmpCtl_lEquivCalc_C, SLmpCtl_facSot_C)
	                                 ,10);
									 
    lWearIdxFr = SrvB_Div_U32U32_U32(SrvB_MulDiv_U32U32U32_U32(SLmpCtl_dWearEquivFrResDiff, SLmpCtl_lEquivCalc_C, SLmpCtl_facWear_C)
	                                 ,10);
									 

#endif

#if ((OILLVL_INDCRCALC_SC == 0) && ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)))
    initValueRAM((sint32) VOLFILGLVL_ZERO,               &volOilShrtTAvrgTmp  );
    initValueRAM((sint16) ACCGRV_ZERO,                   &aTrnvrsFlt          );
#endif
#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS) && (FLXR_SY == 0))
    initValueRAM(0, &SLmpCtl_dConsEquiv);
#endif

#if (CMBTYP_SY == CMBTYP_DS)
#if (SLMPCTL_RGNOILCHGREQ_SC)

	/* Retrieve the engine run time and regeneration time during Ini*/
	if (SLmpCtl_swtRgnOilChg_C)
	{
	 tiRgnSec = ((real32)SLmpCtl_tiRgnSec);
	 tiEngRunSec = ((real32)SLmpCtl_tiEngRunSec);
	}
	else
	{
	 SLmpCtl_rTiQuo = 0;
	 SLmpCtl_tiEngRunHrs = 0;
	 SLmpCtl_tiEngRunSec = 0.0F;
	 SLmpCtl_tiRgnHrs = 0;
	 SLmpCtl_tiRgnSec = 0.0F;
	 SLmpCtl_flgOilChgReq = FALSE;
	}

#endif
#endif

#else
#if (OILLVL_INDCRCALC_SC == 0)    
	/* (SLMPCTL_WIV_NOWIV == SLMPCTL_SWTWIV_SY) */
    DSM_RepSignalQuality(DSQ_SLmpCtlShrtTAvrg, DSM_QUAL_DEFAULT);
#endif	
#endif

}

__PRAGMA_USE__CODE__bdint__LowSpeed__END
#endif




/*
 ***************************************************************************************************
 *
 * File                 : slmpctl_srvintrvextn.c
 * Function Name        : SLmpCtl_SrvIntrvExtn_Proc_100ms
 * Function description : Calculation of Soot & Wear Index for Service interval extension(WIV2)
 *                        soot equivalent, wear equivalen, STMV, oil plausiblity level counter(WIV3)
 *
 * Source               :
 *
 * Input messages       : Name                       Description
 *                        SLmpCtl_swtTyp             Type of maintenance interval extension
 *                        CoEOM_stOpModeAct          Current regeneration mode of operation
 *                        InjSys_qTot                Total injection quantity
 *                        InjCtl_qSetUnBal           Fuel mass set value - without qnt balancing
 *						  Dspl_bOilChgDne 			 Display the status of oil change completed
 *					      SwSVW_bOilLvlVldOilDilDsl  oil level valid to calculate the release for the oil dilution function in diesel engines
 *						  SwSVW_bRlsOilDilDsl        release for oil dilution function in diesel engines
 * 
 * Output messages      : Name                       Description
 *                        SLmpCtl_dSotEquiv          Soot Equivalent information
 *                        SLmpCtl_dWearEquiv         Wear Equivalent information
 *                        SLmpCtl_dConsEquiv         Consumption information
 *                        SLmpCtl_bEquivAvl          Availability status for soot/wear Equivalent
 *                        SLmpCtl_volOilShrtTAvrg    Short time mean value
 *                        SLmpCtl_dOilLvlCnt         Oil level counter information
 *                        SLmpCtl_bOilLvlCntAvl      Availability status for STMV/oil count info.
 *	                      SLmpCtl_rTiQuo 			 Time Quotient
 *                     	  SLmpCtl_tiEngRunHrs        Total engine On time (in Hrs)
 *					      SLmpCtl_tiRgnHrs           Total Regeneration time (in Hrs)
 *						  SLmpCtl_flgOilChgReq		 Request for oil change
 *
 * Remarks              :
 *
 * Exceptions           :
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__bdint__LowSpeed__START

void SLmpCtl_SrvIntrvExtn_Proc(void)
{

#if (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY)
    uint8  stSotRgn;           /* Temporary variable to switch between the soot entry maps */
    bool  stInjCharAct;       /* Temporary variable to switch between regeneration 1 and no regeneration */
    sint16 qInjQnt;            /* Temporary variable to store the selected injection quantity */
    uint8 stInjCharActTmp; /* Temporary variable to store the selected injection status */
    uint32 stOpModeAct; /*Temporary variable to store the actual OpMode */

#if (CMBTYP_SY == CMBTYP_DS)
#if (SLMPCTL_RGNOILCHGREQ_SC)
uint8 rTiQuo;					/* Temporary variable for the time quotient */
bool stOilChngDne;				/* Temporary variable for Status of Oil Change done */
uint32 tiRgnHrs;                /* Temporary variable for Accumulated Regeneration time (in sec) */
uint32 tiEngRunHrs;				/* Temporary variable for Accumulated Engine Run time (in sec) */
#endif
#endif

    /* Intialise the regeneration status */
    stSotRgn = 0;
#if (CMBTYP_SY == CMBTYP_DS)
    stInjCharActTmp = InjCrv_stInjCharActVal[Epm_ctCyl];
    stOpModeAct = CoEOM_stOpModeAct;
#else
    stInjCharActTmp = 0;
    stOpModeAct = 0;
#endif

    /* Check whether SLmpCtl is activated */
    if ( SLmpCtl_swtEna != FALSE )
    {
        /* Select the parameter for the Soot regeneration MAP as per the switch */
        if(SLmpCtl_swtInjQnt_C != FALSE)
        {
            qInjQnt = InjCtl_qSetUnBal;
        }
        else
        {
            qInjQnt = InjSys_qTot;
        }

        SLmpCtl_qInjQnt_mp = qInjQnt;

        if ((CoEOM_CmpSt(stOpModeAct, SLmpCtl_stinjCharActMsk_C) != FALSE) && SlmpCtl_stNsAct_C &&
            ((SLmpCtl_stInjCharActVal1_C == stInjCharActTmp ) ||
             (SLmpCtl_stInjCharActVal2_C == stInjCharActTmp)  ||
             (SLmpCtl_stInjCharActVal3_C == stInjCharActTmp)) )
        {
            stInjCharAct = TRUE;
        }
        else
        {
            stInjCharAct = FALSE;
        }
		
		/* correction factor based on the Percentage of biodiesel concentration */
		#if (INJCRV_BIODSLCORRN_SC)
			SLmpCtl_facBioDslSotRgn = (DSM_GetDscPermission(FId_SLmpCtlBioDslSnsrErr) ? SrvX_IpoCurveS16(FuTBioDslConc_rPerc,SLmpCtl_facBioDslSotRgn_T) : (sint16) 100);
		#endif
		
        #if (CMBTYP_SY == CMBTYP_DS)
        /* Regeneration level 3 */
        if (CoEOM_CmpSt(stOpModeAct, SLmpCtl_stSotRgnMsk3_C) != FALSE)
        {
            /* Soot equivalent when regeneration level 3 is selected.*/
            SrvB_SetBit(stSotRgn, SLMPCTL_STSOTRGN3_BP);
            lSotIdx = SrvX_IpoMapS16S16(Epm_nEng, qInjQnt, SLmpCtl_lSotRgn3_MAP);
		#if (INJCRV_BIODSLCORRN_SC)
			lSotIdx = SrvB_MulDiv16(lSotIdx, SLmpCtl_facBioDslSotRgn, (sint32)100);
		#endif
		#if (SLMPCTL_RGNOILCHGREQ_SC)
		/* Accumulate the Regeneration time */
		if (SLmpCtl_swtRgnOilChg_C)
		{
		tiRgnSec = (((tiRgnSec *1000000.0F) + (real32)ESC_tiSampling)/((real32)1000000));  
		}
		#endif
        }
        /* Regeneration level 2 */
        else if (CoEOM_CmpSt(stOpModeAct, SLmpCtl_stSotRgnMsk2_C) != FALSE)
        {
            /* Soot equivalent when regeneration level 2 is selected.*/
            SrvB_SetBit(stSotRgn, SLMPCTL_STSOTRGN2_BP);
            lSotIdx = SrvX_IpoMapS16S16(Epm_nEng, qInjQnt, SLmpCtl_lSotRgn2_MAP);
		#if (INJCRV_BIODSLCORRN_SC)
			lSotIdx = SrvB_MulDiv16(lSotIdx, SLmpCtl_facBioDslSotRgn, (sint32)100);
		#endif
		#if (SLMPCTL_RGNOILCHGREQ_SC)
		/* Accumulate the Regeneration time */
		if (SLmpCtl_swtRgnOilChg_C)
		{
		tiRgnSec = (((tiRgnSec *1000000.0F) + (real32)ESC_tiSampling)/((real32)1000000)); 
		}
		#endif
		
        }
        else if (stInjCharAct == FALSE)
        {
            /* Regeneration level 1 */
            if (CoEOM_CmpSt(stOpModeAct, SLmpCtl_stSotRgnMsk1_C) != FALSE)
            {
                /* Soot equivalent when regeneration level 1 is selected.*/
                SrvB_SetBit(stSotRgn, SLMPCTL_STSOTRGN1_BP);
                lSotIdx = SrvX_IpoMapS16S16(Epm_nEng, qInjQnt, SLmpCtl_lSotRgn1_MAP);
			#if (INJCRV_BIODSLCORRN_SC)
				lSotIdx = SrvB_MulDiv16(lSotIdx, SLmpCtl_facBioDslSotRgn, (sint32)100);
			#endif
			#if (SLMPCTL_RGNOILCHGREQ_SC)
			/* Accumulate the Regeneration time */
			if (SLmpCtl_swtRgnOilChg_C)
			{
			tiRgnSec = (((tiRgnSec *1000000.0F) + (real32)ESC_tiSampling)/((real32)1000000));  
			}
		    #endif
            }
            /* No regeneration demand */
            else
            {
                lSotIdx = SrvX_IpoMapS16S16(Epm_nEng, InjCtl_qSetUnBal, SLmpCtl_lSotIdx_MAP);
            }
        }
        else
        {
            /* Soot equivalent when regeneration level 1 is selected.*/
            SrvB_SetBit(stSotRgn, SLMPCTL_STSOTRGN1_BP);
            lSotIdx = SrvX_IpoMapS16S16(Epm_nEng, qInjQnt, SLmpCtl_lSotRgn1_MAP);
			#if (INJCRV_BIODSLCORRN_SC)
				lSotIdx = SrvB_MulDiv16(lSotIdx, SLmpCtl_facBioDslSotRgn, (sint32)100);
			#endif
			#if (SLMPCTL_RGNOILCHGREQ_SC)
			/* Accumulate the Regeneration time */
			if (SLmpCtl_swtRgnOilChg_C)
			{
			tiRgnSec = (((tiRgnSec *1000000.0F) + (real32)ESC_tiSampling)/((real32)1000000)); 
			}
			#endif
        }
        #else
            /* Soot equivalent when regeneration level 1 is selected.*/
            SrvB_SetBit(stSotRgn, SLMPCTL_STSOTRGN1_BP);
            lSotIdx = SrvX_IpoMapS16S16(Epm_nEng, qInjQnt, SLmpCtl_lSotRgn1_MAP);
        #endif
        /* Update the soot index information --- iR */
        SLmpCtl_lSotIdx  = lSotIdx;
        /* Update the regeneration status information */
        SLmpCtl_stSotRgn_mp = stSotRgn;
        /*update the regeneration switch*/
        SLmpCtl_stInjCharAct_mp = stInjCharAct;

        /* Check the variant selected through SLmpCtl_swtTyp */
        switch (SLmpCtl_swtTyp)
        {
            /* If WIV3 is selected */
            case SLMPCTL_SWTTYP_WIV3:
            {
#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))

                /* Calculation of Index Soot Equivalent fR = ( IR * mR )/ Wnorm */
                SLmpCtl_SrvIntrvExtn_SotEquiv_inl();

                /* Diesel */
#if (CMBTYP_SY == CMBTYP_DS)
                {
                    /* Calc. of Index Wear Equivalent fV = ( Iv * mV )/ Wnorm (for Deisel System) */
                    SLmpCtl_SrvIntrvExtn_WearEquiv_inl();
                }
                /* Gasoline */
#else
                {
                    /* Calculation for consumption equivalent specific for GS */
                    SLmpCtl_SrvIntrvExtn_ConsEquiv_inl();
                }
                /* (CMBTYP_SY == CMBTYP_DS) */
#endif

                /* Calc. of Oil Level Counter for generation of 2.4sec time elapsed information. */
                SLmpCtl_SrvIntrvExtn_EquivAvl_inl();
				
#if (OILLVL_INDCRCALC_SC == 0)
                /* Check if oil level plausibility timer has stopped */
                if (SrvB_TestSWTmrS32(&tmrPlausWIV) != FALSE)
                {
					/* Calculation of Short Time Mean Value and Oil-level Counter is done */
                       SLmpCtl_SrvIntrvExtn_ShrtTAvrg_inl();
				}
                /* else if the timer is running */
                else
                {
                    /* Check for the timer elapse */
                    if (SrvB_DiffSWTmrS32(&tmrPlausWIV ) >= SLmpCtl_tiOilLvlPlaus_C)
                    {
                        /* stop the Timer */
                        SrvB_StopSWTmrS32(&tmrPlausWIV);
                    }
                    else
                    {
                        /* STMV signal quality is reported as defective (12)*/
                        DSM_RepSignalQuality(DSQ_SLmpCtlShrtTAvrg, DSM_QUAL_DEFAULT);
                        /* Wait for the timer to elapse
                           SLmpCtl_volOilShrtTAvrg = SLmpCtl_dOilLvlCnt = 0 */
                    }
                }
#endif
                /* ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY || SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) */
#endif
                break;
            }

            /* If WIV4 is selected */
            case SLMPCTL_SWTTYP_WIV4:
            {
#if ((SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
                /* Calculation of Index Soot Equivalent fR = ( IR * mR )/ Wnorm */
                SLmpCtl_SrvIntrvExtn_SotEquiv_inl();

                /* Diesel */
#if (CMBTYP_SY == CMBTYP_DS)
                {
                    /* Calc. of Index Wear Equivalent fV = ( Iv * mV )/ Wnorm (for Deisel System) */
                    SLmpCtl_SrvIntrvExtn_WearEquiv_inl();
                }
                /* Gasoline */
#else
                {
                    /* Calculation for consumption equivalent specific for GS */
                    SLmpCtl_SrvIntrvExtn_ConsEquiv_inl();
                }
                /* (CMBTYP_SY == CMBTYP_DS) */
#endif


                /* Calc. of Oil Level Counter for generation of 2.4sec time elapsed information. */
                SLmpCtl_SrvIntrvExtn_EquivAvl_inl();

                /* ((SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY || SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) */
#endif
                break;

            }

            /* If neither of the above cases are selected */
            default:
            {
                /* No Code At the Moment*/
                break;
            }
        }
    }
    else
    {
        /* Init values are considered if SLmpCtl is deactivated */
    }
    /* (SLMPCTL_WIV_NOWIV != SLMPCTL_SWTWIV_SY) */
	
#if (CMBTYP_SY == CMBTYP_DS)
#if (SLMPCTL_RGNOILCHGREQ_SC)

/* OIl change request calculation */

if (SLmpCtl_swtRgnOilChg_C)
{
	/* Accumulate the Engine run time */
	if (Epm_nEng > 0)
	{
	 tiEngRunSec = (((tiEngRunSec *1000000.0F) + (real32)ESC_tiSampling)/(real32)1000000); 
	}	

	/*State of Oil change is done*/
	stOilChngDne = SrvB_EdgeRising(Dspl_bOilChgDne, &bOilChgDne_loc);
	
	/*Clear the accumulated time incase of oil change*/
	if (stOilChngDne)
	{
	 tiEngRunSec = (real32)0;
	 tiRgnSec = (real32)0;
	}

	/*Accumulated Regeneration time and Engine run time in Hours*/
	tiEngRunHrs = (uint32)((tiEngRunSec >= 7730941129200.0F)?  (uint32)2147483647 : (uint32)(tiEngRunSec/ 360.0F));
	tiRgnHrs = (uint32)(( tiRgnSec >= 7730941129200.0F)? (uint32)2147483647 : (uint32)(tiRgnSec / 360.0F));

	/*Calculate the ratio of regeneration time to Engine run time*/
	if( tiEngRunHrs > SLmpCtl_tiQuoThd_C )
	{
	 rTiQuo = (uint8)(SrvB_MulDiv_U32U32U32_U16 (tiRgnHrs ,(uint32)100, tiEngRunHrs));
	 rTiQuo = (( rTiQuo > (uint8)100 )? (uint8)100 : rTiQuo) ;
	}
	else
	{
	 rTiQuo = (uint8)0;
	}
	
	/*Request for oil change is trigger*/
	if ((SwSVW_bOilLvlVldOilDilDsl) && (rTiQuo > SLmpCtl_rOilChgThd_C ) && (SwSVW_bRlsOilDilDsl))
	{
     SLmpCtl_flgOilChgReq = TRUE;
	}
	
	/*Clear the request for oil change*/
	if (((SwSVW_bOilLvlVldOilDilDsl) &&(!SwSVW_bRlsOilDilDsl)) || (rTiQuo <= SLmpCtl_rOilChgThd_C) || stOilChngDne)
	{
	 SLmpCtl_flgOilChgReq = FALSE;
	}
	
	/*Update variables*/
	SLmpCtl_rTiQuo = rTiQuo;
	SLmpCtl_tiEngRunHrs = tiEngRunHrs;
	SLmpCtl_tiEngRunSec = tiEngRunSec;
	SLmpCtl_tiRgnHrs = tiRgnHrs;
	SLmpCtl_tiRgnSec = tiRgnSec;
	
}		
#endif
#endif

#endif


#if(COMVERS_SC == COMVERS_MLBEVO)
	/* Get the Interval Wmin */
    SLmpCtl_lSrvIntrvMin = SLmpCtl_SrvIntrvExtn_lIntrvMin_inl();

    /* Get the Interval Wmax */
     SLmpCtl_lSrvIntrvMax = SLmpCtl_SrvIntrvExtn_lIntrvMax_inl();

    /* Get the Minimum Time Interval before Service */
    SLmpCtl_tiSrvIntrvMin = SLmpCtl_SrvIntrvExtn_tiIntrvMin_inl();

    /* Get the Maximum Time Interval before Service */
    SLmpCtl_tiSrvIntrvMax = SLmpCtl_SrvIntrvExtn_tiIntrvMax_inl();
#endif	
}

__PRAGMA_USE__CODE__bdint__LowSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_SotEquiv_inl
 * Function description : Calculation of Index Soot Equivalent fR = ( IR * mR )/ Wnorm
 *
 *
 * Input messages       : Name                    Description
 *                        Epm_nEng                Average Engine speed
 *
 * Output messages      : Name                    Description
 *                        SLmpCtl_dSotEquiv       Soot Equivalent information
 *                        SLmpCtl_dSotEquivFr     Soot Equivalent information for Flexray projects
  *						  SLmpCtl_bSotEquivFrOvf  Overflow flag for Soot Equivalent for Flexray projects
 *
 * Return value         : Name                    Description
 *                        None                    -
 *
 ***************************************************************************************************
 */


#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
LOCAL_INLINE void SLmpCtl_SrvIntrvExtn_SotEquiv_inl(void)
{
	#if (FLXR_SY > 0)
		#if (CMBTYP_SY == CMBTYP_DS)
		uint16 dSotEquivFr_u16;		/* Temporary variable to store Soot Equivalent information for Flexray projects */
		uint32 dSotEquivFrHiRes;
		
		if(Epm_nEng > EPM_N_ZERO)
		{
			/* Accumulate the soot index information continuously */
			lSotIdxFr = SrvB_Add_U32U32_U32(lSotIdx, lSotIdxFr);      
			/* Update the measuring point to display the accumulated result */
			SLmpCtl_lSotIdxIntegFr_mp = lSotIdxFr;		
			/* Calculation of fR */
			dSotEquivFr_u16 = SrvB_Div_U32U32_U16(SrvB_MulDiv_U32U32U32_U32(lSotIdxFr, SLmpCtl_facSot_C, SLmpCtl_lEquivCalc_C)
												, (uint32)5000);	
												
			dSotEquivFrHiRes = SrvB_MulDiv_U32U32U32_U32(SrvB_Mul_U32U32_U32(lSotIdxFr, SLmpCtl_facSot_C), (uint32)10, SLmpCtl_lEquivCalc_C);	
			
											
			SLmpCtl_dSotEquivFrHiRes_mp = dSotEquivFrHiRes;
			
			SLmpCtl_dSotEquivFrResDiff =  SrvB_Sub_U32U32_U32(dSotEquivFrHiRes 
			                                                  , SrvB_Mul_U32U32_U32((uint32)dSotEquivFr_u16, (uint32)50000));
			/* Check for overflow condition and set the overflow flag */
			if (dSotEquivFr_u16 > (uint16)32766)
			{
				SLmpCtl_dSotEquivFr = 0;
				lSotIdxFr = LENGTH_ZERO;
				SET_SLmpCtl_bSotEquivFrOvf;
				SLmpCtl_dSotEquivFrResDiff = 0;
			}	
			else
			{
				/* Update the message */
				SLmpCtl_dSotEquivFr = dSotEquivFr_u16;

			}
		}
		else
		{
			SLmpCtl_dSotEquivFr = 0;
		}
		#endif /* CMBTYP_SY == CMBTYP_DS */
	#else
    if(Epm_nEng > EPM_N_ZERO)
    {
        if(dEquivCnt <= SLMPCTL_DEQUIVCNT)
        {
            /* Accumulate the soot index information for a time of 2.4s */
            lSotIdxAvrg = (uint16)SrvB_Add16(lSotIdx, lSotIdxAvrg);
            /* Update the measuring point to display the accumulated result */
            SLmpCtl_lSotIdxAvrg_mp = lSotIdxAvrg;

            if((dEquivCnt + 1) > SLMPCTL_DEQUIVCNT)
            {
                /* Calculation of Ir => This division by 10 is taken care
                   in the Initialisation as a Multiplication
                   => lEquivCalc = (uint16)SrvB_Mul16( SLmpCtl_lEquivCalc_C, 10 )
                 */
                SLmpCtl_dSotEquiv = (uint16)SrvB_MulDiv32((SrvB_MulDiv32( lSotIdxAvrg
                                    , SLMPCTL_CALCEQUIV
                                    , lEquivCalc
                                                                        )
                                                          )
                                    , SLmpCtl_facSot_C
                                    , SLMPCTL_FACRESIMPR
                                                         );
                /* Re-initialisation for next cycle */
                lSotIdxAvrg = LENGTH_ZERO;
            }
        }
    }
    else
    {
        SLmpCtl_dSotEquiv = 0;
    }
	#endif /* FLXR_SY > 0 */
}
#endif


/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_WearEquiv_inl
 * Function description : Calculation of Index Wear Equivalent fV = ( Iv * mV )/ Wnorm
 *                        (for Diesel System)
 *
 * Input messages       : Name                    Description
 *                        Epm_nEng                Average Engine speed
 *                        OilSwmpT_t               Oil temperature current value for WIV3 functions
 *
 * Output messages      : Name                    Description
 *                        SLmpCtl_dWearEquiv      Wear Equivalent information
 *						  SLmpCtl_dWearEquivFr    Wear Equivalent information for Flexray projects
 *						  SLmpCtl_bWearEquivFrOvf Overflow flag for Wear Equivalent for Flexray projects		
 *
 * Return value         : Name                    Description
 *                        None                    -
 *
 ***************************************************************************************************
 */


#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))&&(CMBTYP_SY == CMBTYP_DS))
LOCAL_INLINE void SLmpCtl_SrvIntrvExtn_WearEquiv_inl(void)
{
    sint16  lWearIdx;  /* variable for actual wear index */
    sint16  lFuelIdx1; /* Temporary variable to store fuel index 1*/
    sint16  lFuelIdx2; /* Temporary variable to store fuel index 2*/
    sint16  lFuelIdx3; /* Temporary variable to store fuel index 3*/
    sint16  qPoI1Des; /* Temporary variable to post injection fuel quantity 1*/
    sint16  qPoI2Des; /* Temporary variable to post injection fuel quantity 2*/
    sint16  qPoI3Des; /* Temporary variable to post injection fuel quantity 3*/
    sint16  temp1_s16;
	#if (FLXR_SY > 0)
	uint16  dWearEquivFr_u16; /* Temporary variable to store Wear Equivalent information for Flexray projects*/
	uint32  dWearEquivFrHiRes;	
	#endif
	
    #if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
	uint8   OilSensor_CW;
	#endif

    temp1_s16 = 0;

    qPoI1Des = InjCrv_qPoI1Des[Epm_ctCyl];
    qPoI2Des = InjCrv_qPoI2Des[Epm_ctCyl];
    qPoI3Des = InjCrv_qPoI3Des[Epm_ctCyl];

    SLmpCtl_qPoI1Des_mp = qPoI1Des;
    SLmpCtl_qPoI2Des_mp = qPoI2Des;
    SLmpCtl_qPoI3Des_mp = qPoI3Des;

    #if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
	OilSensor_CW = SLmpCtl_OilSensor_CW;
	#endif
	
	#if (FLXR_SY > 0)			
    if(Epm_nEng > EPM_N_ZERO)
    {
		if (SLmpCtl_swtFuelUse_C != FALSE)
		{
			lFuelIdx1 = SrvX_IpoMapS16S16(Epm_nEng, qPoI1Des, SLmpCtl_lFuelIdx1_MAP);
			lFuelIdx2 = SrvX_IpoMapS16S16(Epm_nEng, qPoI2Des, SLmpCtl_lFuelIdx2_MAP);
			lFuelIdx3 = SrvX_IpoMapS16S16(Epm_nEng, qPoI3Des, SLmpCtl_lFuelIdx3_MAP);

			lWearIdx = SrvB_Add16(lFuelIdx1, lFuelIdx2);
			lWearIdx = SrvB_Add16(lWearIdx, lFuelIdx3);
			SLmpCtl_lFuelIdx1_mp = lFuelIdx1;
			SLmpCtl_lFuelIdx2_mp = lFuelIdx2;
			SLmpCtl_lFuelIdx3_mp = lFuelIdx3;
        }    
        else
        {
            #if (OILTADC_SY > 0)
            #if (OILCMBDSEN_SWTTYP_SC > 0)
            ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
            #else
            ( temp1_s16 = OilSwmpT_t );
            #endif
            ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )0 ) ) ? OilSwmpT_tADC : temp1_s16 ) );
            #else
            #if (OILCMBDSEN_SWTTYP_SC > 0)
            ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
            #else
            ( temp1_s16 = OilSwmpT_t );
            #endif
            #endif
            /* get wear index from MAP and write it to measurement point */
            lWearIdx = SrvX_IpoMapS16S16(Epm_nEng, temp1_s16, SLmpCtl_lWearIdx_MAP);
            SLmpCtl_tOilSwmp_mp = temp1_s16;
            SLmpCtl_lWearIdx1_mp = lWearIdx;
        }

        SLmpCtl_lWearIdx = lWearIdx;
		/* Accumulate the wear index information continuously */
		lWearIdxFr = SrvB_Add_U32U32_U32( lWearIdx, lWearIdxFr);
		/* Update the measuring point to display the accumulated result */
		SLmpCtl_lWearIdxIntegFr_mp = lWearIdxFr;		
		/* Calculation of fv */
	    dWearEquivFr_u16 = SrvB_Div_U32U32_U16(SrvB_MulDiv_U32U32U32_U32(lWearIdxFr, SLmpCtl_facWear_C, SLmpCtl_lEquivCalc_C), (uint32)5000);
		
		dWearEquivFrHiRes = SrvB_MulDiv_U32U32U32_U32(SrvB_Mul_U32U32_U32(lWearIdxFr, SLmpCtl_facWear_C), (uint32)10, SLmpCtl_lEquivCalc_C);
		   
        SLmpCtl_dWearEquivFrHiRes_mp = dWearEquivFrHiRes;
		
		SLmpCtl_dWearEquivFrResDiff =  SrvB_Sub_U32U32_U32(dWearEquivFrHiRes 
			                                                  , SrvB_Mul_U32U32_U32((uint32)dWearEquivFr_u16, (uint32)50000));
															  
		/* Check for overflow condition and set the overflow flag */
		if (dWearEquivFr_u16 > (uint16)32766 )
		{			
			SLmpCtl_dWearEquivFr = 0;
			lWearIdxFr = LENGTH_ZERO;
			SET_SLmpCtl_bWearEquivFrOvf;
			SLmpCtl_dWearEquivFrResDiff = 0;
		}
		else
		{
			/*Update the message*/
			SLmpCtl_dWearEquivFr = dWearEquivFr_u16;

		}
	}	
	else
    {
        SLmpCtl_dWearEquivFr = 0;
    }
	/*Signal Status for SLmpCtl_dWearEquivFr*/
		#if (OILTADC_SY > 0)
			#if (OILCMBDSEN_SWTTYP_SC > 0)
				if (SLmpCtl_swtFuelUse_C == FALSE)
				{
					if ((SrvB_GetBit( OilSensor_CW, ( uint8 )0 ))==0)
					{
						if( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ))
						{
							if(DSM_GetDscPermission(FId_SLmpCtlOilSwmpT_tPULSErr)!= FALSE)
							{
								/*signal status OK*/
								SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
							}
							else
							{
								/*signal status ERROR*/
								SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
							}
						}
						else
						{
							if(DSM_GetDscPermission(FId_SLmpCtlOilTErr)!= FALSE)
							{
								/*signal status OK*/
								SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
							}
							else
							{
								/*signal status ERROR*/
								SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
							}
						}
					}	
					else
					{
						if(DSM_GetDscPermission(FId_SLmpCtlOilSwmpT_tADCErr)!= FALSE)
						{
							/*signal status OK*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
						}
						else
						{
							/*signal status ERROR*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
						}
					}
				}	
			#else
				if (SLmpCtl_swtFuelUse_C == FALSE)
				{
					if((SrvB_GetBit( OilSensor_CW, ( uint8 )0 ))==0)
					{
						if(DSM_GetDscPermission(FId_SLmpCtlOilTErr)!= FALSE)
						{
							/*signal status OK*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
						}
						else
						{
							/*signal status ERROR*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
						}
					}
					else
					{
						if(DSM_GetDscPermission(FId_SLmpCtlOilSwmpT_tADCErr)!= FALSE)
						{
							/*signal status OK*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
						}
						else
						{
							/*signal status ERROR*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
						}
					}
				}	
			#endif	
		#else
			#if (OILCMBDSEN_SWTTYP_SC > 0)
				if (SLmpCtl_swtFuelUse_C == FALSE)
				{
					if (SrvB_GetBit( OilSensor_CW, ( uint8 )1 ))
					{
						if(DSM_GetDscPermission(FId_SLmpCtlOilSwmpT_tPULSErr)!= FALSE)
						{
							/*signal status OK*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
						}
						else
						{
							/*signal status ERROR*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
						}
					}
					else
					{
						if(DSM_GetDscPermission(FId_SLmpCtlOilTErr)!= FALSE)
						{
							/*signal status OK*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
						}
						else
						{
							/*signal status ERROR*/
							SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
						}
					}
				}	
			#else
				if (SLmpCtl_swtFuelUse_C == FALSE)
				{
					if(DSM_GetDscPermission(FId_SLmpCtlOilTErr)!= FALSE)
					{
						/*signal status OK*/
						SLmpCtl_stSigDWearEquivFr = COM_STSIG_OK;
					}
					else
					{
						/*signal status ERROR*/
						SLmpCtl_stSigDWearEquivFr = COM_STSIG_ERRVAL;
					}
				}	
			#endif
		#endif
	#else
    if(Epm_nEng > EPM_N_ZERO)
    {
        if(dEquivCnt <= SLMPCTL_DEQUIVCNT)

        {
            if (SLmpCtl_swtFuelUse_C != FALSE)
            {
                lFuelIdx1 = SrvX_IpoMapS16S16(Epm_nEng, qPoI1Des, SLmpCtl_lFuelIdx1_MAP);
                lFuelIdx2 = SrvX_IpoMapS16S16(Epm_nEng, qPoI2Des, SLmpCtl_lFuelIdx2_MAP);
                lFuelIdx3 = SrvX_IpoMapS16S16(Epm_nEng, qPoI3Des, SLmpCtl_lFuelIdx3_MAP);

                lWearIdx = SrvB_Add16(lFuelIdx1, lFuelIdx2);
                lWearIdx = SrvB_Add16(lWearIdx, lFuelIdx3);
                SLmpCtl_lFuelIdx1_mp = lFuelIdx1;
                SLmpCtl_lFuelIdx2_mp = lFuelIdx2;
                SLmpCtl_lFuelIdx3_mp = lFuelIdx3;


            }
            else
            {
                #if (OILTADC_SY > 0)
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )0 ) ) ? OilSwmpT_tADC : temp1_s16 ) );
                #else
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                #endif
                /* get wear index from MAP and write it to measurement point */
                lWearIdx = SrvX_IpoMapS16S16(Epm_nEng, temp1_s16, SLmpCtl_lWearIdx_MAP);
                SLmpCtl_tOilSwmp_mp = temp1_s16;
                SLmpCtl_lWearIdx1_mp = lWearIdx;
            }

            SLmpCtl_lWearIdx = lWearIdx;



            /* Accumulate the wear index information for a time of 2.4s */
            lWearIdxAvrg = (uint16)SrvB_Add16( lWearIdx
                                               , lWearIdxAvrg);

            /* Update the measuring point to display the accumulated result */
            SLmpCtl_lWearIdxAvrg_mp = lWearIdxAvrg;

            if((dEquivCnt + 1) > SLMPCTL_DEQUIVCNT)
            {
                /* Calculation of Iv => This division by 10 is taken care
                   in the Initialisation as a Multiplication
                   => lEquivCalc = (uint16)SrvB_Mul16( SLmpCtl_lEquivCalc_C, 10 )
                 */
                SLmpCtl_dWearEquiv = (uint16)SrvB_MulDiv32((SrvB_MulDiv32( lWearIdxAvrg
                                     , SLMPCTL_CALCEQUIV
                                     , lEquivCalc
                                                                         )
                                                           )
                                     , SLmpCtl_facWear_C
                                     , SLMPCTL_FACRESIMPR
                                                          );
                /* Re-initialisation for next cycle */
                lWearIdxAvrg = LENGTH_ZERO;
            }
        }
    }
    else
    {
        SLmpCtl_dWearEquiv = 0;
    }
	#endif /*(FLXR_SY > 0)*/
}
#endif

/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_ConsEquiv_inl
 * Function description : Gasoline System specific
 *
 *
 * Input messages       : Name                    Description
 *                        None                    -
 *
 * Output messages      : Name                    Description
 *                        None                    -
 *
 * Return value         : Name                    Description
 *                        None                    -
 *
 ***************************************************************************************************
 */


/* Compile the inline function only for gasoline system */

#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS)
LOCAL_INLINE void SLmpCtl_SrvIntrvExtn_ConsEquiv_inl(void)
{
    bool   bOilWrnThresOfsExs;
	#if (FLXR_SY > 0)
	real32 dConsEquiv; /* Temporary variable for the calculation of consumption equivalent */
	real32 dConsEquivFrHiRes;
	uint32 dConsEquivFrResDiff;
    sint16 temp2_s16;
	#else
	sint32 dConsEquiv; /* Temporary variable for the calculation of consumption equivalent */
	#endif
	
	#if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
	uint8   OilSensor_CW;
	#endif
	
    sint16  temp1_s16;

    temp1_s16 = 0;

	#if ((OILTADC_SY > 0) || (OILCMBDSEN_SWTTYP_SC > 0))
	OilSensor_CW = SLmpCtl_OilSensor_CW;
	#endif
	
	#if (FLXR_SY > 0)
    if(Epm_nEng > EPM_N_ZERO)
	{
		/* Accumulate the consumption index information continuously */
		volConsIdxFr = SrvB_Add32( FlSys_volFlConsTot, volConsIdxFr);
		/* Update the measuring point to display the accumulated result */
		SLmpCtl_volConsIdxIntegFr_mp = volConsIdxFr;
		/* Division by NUMCYLACT_SY */
		dConsEquiv = ((real32)volConsIdxFr/ (real32)NUMCYLACT_SY); 
		
    	/* multiplication with factor Xoel, oil temperature estimation factor */
		if (DSM_GetDscPermission(FId_SLmpCtlOilTErr) != FALSE)
            {
                /* if the Oil temperature information for WIV has no error */
                #if (OILTADC_SY > 0)
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )0 ) ) ? OilSwmpT_tADC : temp1_s16 ) );
                #else
                #if (OILCMBDSEN_SWTTYP_SC > 0)
                    ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                #else
                    ( temp1_s16 = OilSwmpT_t );
                #endif
                #endif
                    
                SLmpCtl_tOilSwmp_mp = temp1_s16;

				temp2_s16 =	SrvX_IpoCurveS16(temp1_s16, SLmpCtl_dOilTEstFac_CUR);
				dConsEquiv = (dConsEquiv * (real32)temp2_s16 * 0.01F);			  

            }

		else
		{
			/* if error is present in oil temperature use a substitute value */
			
			dConsEquiv = (dConsEquiv * (real32)SLmpCtl_dOilTEstFacErr_C * 0.01F); 
			
        }   
			
			/* Multiplication with Xt, turbo factor */
			if (((temp1_s16 > SLmpCtl_tFacTrb_C) ||
				 (DSM_GetDscPermission(FId_SLmpCtlOilTErr) == FALSE)) &&
				(Com_dAirIndSys == 0))
			{
										   
				dConsEquiv = (dConsEquiv * (real32)SLmpCtl_dFacTrb_C * 0.01F);           
			}
			/* else, the multiplication factor Xt=1 */	
			/* Multiplication with Xoelv, oil level estimation factor */
			bOilWrnThresOfsExs = Dspl_bOilWrnThresOfsExs;
			if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV4)
			{
				#if (OILLVL_INDCRCALC_SC == 0)
                    bOilWrnThresOfsExs = SLmpCtl_bOilOfs;
				#else
					bOilWrnThresOfsExs = OilLvl_bOilWrnThresOfsExs;
				#endif
			}
			/* else, like WIV3 */
			if (bOilWrnThresOfsExs == FALSE)
			{
										   
				dConsEquiv = (dConsEquiv * (real32)SLmpCtl_dOilLvlEstFac_C * 0.01F);        
				
			}
			/* else, the multiplication factor Xoelv = 1 */	
			
			/* Division by Mg, fuel consumption per cylinder required for service interval */
			/* Liter to Micro liter conversion is taken care */
			
			if( SLmpCtl_volFlCPrCylSrv_C > 0)  /*Check for division by zero*/
            {        
				dConsEquiv = (dConsEquiv / ((real32)SLmpCtl_volFlCPrCylSrv_C * 1000.0F)) ; 
				
			}
			else
			{
				dConsEquiv = ((real32)MAXUINT32 * 0.001F);
				
			}
			(dConsEquiv = ((dConsEquiv > 0.0F) ? ((dConsEquiv < 65.53500F) ? dConsEquiv : 65.53500F) : 0.0F));
			dConsEquivFrHiRes = dConsEquiv; 
						
			dConsEquiv = (dConsEquiv * 1000.0F);
			dConsEquivFrHiRes = (dConsEquivFrHiRes * 50000000.0F);
			
			SLmpCtl_dConsEquivFrHiRes_mp = (uint32)dConsEquivFrHiRes;
			
			dConsEquivFrResDiff = SrvB_Sub_U32S32_U32( (uint32)dConsEquivFrHiRes, SrvB_Mul_S32S32_S32 ((sint32)dConsEquiv, 50000));
				
			
			/* Check for overflow and set the overflow flag */
			if ((sint32)dConsEquiv > (sint32)32766)
			{
				SLmpCtl_dConsEquivFr = 0;
				volConsIdxFr = 0;
				SET_SLmpCtl_bConsEquivFrOvf;
				SLmpCtl_dConsEquivFrResDiff = 0;
	
			}
			else
			{
			SLmpCtl_dConsEquivFr = (uint16)dConsEquiv;	
			SLmpCtl_dConsEquivFrResDiff = dConsEquivFrResDiff;
			}			
	}
	else
	{
		SLmpCtl_dConsEquivFr = 0;
	}	
	#else
    if(Epm_nEng > EPM_N_ZERO)
    {
        if(dEquivCnt <= SLMPCTL_DEQUIVCNT)
        {
            /* Accumulate the consumption index information for a time of 2.4s */
            volConsIdxAvrg = SrvB_Add32( FlSys_volFlConsTot, volConsIdxAvrg);

            /* Update the measuring point to display the accumulated result */
            SLmpCtl_volConsIdxAvrg_mp = volConsIdxAvrg;

            if((dEquivCnt + 1) > SLMPCTL_DEQUIVCNT)
            {
                /* Division by NUMCYLACT_SY */
                dConsEquiv = SrvB_Div32(volConsIdxAvrg, NUMCYLACT_SY);

                /* multiplication with factor Xoel, oil temperature estimation factor */
                if (DSM_GetDscPermission(FId_SLmpCtlOilTErr) != FALSE)
                {
                    /* if the Oil temperature information for WIV has no error */
                    #if (OILTADC_SY > 0)
                    #if (OILCMBDSEN_SWTTYP_SC > 0)
                        ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                    #else
                        ( temp1_s16 = OilSwmpT_t );
                    #endif
                        ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )0 ) ) ? OilSwmpT_tADC : temp1_s16 ) );
                    #else
                    #if (OILCMBDSEN_SWTTYP_SC > 0)
                        ( temp1_s16 = ( ( SrvB_GetBit( OilSensor_CW, ( uint8 )1 ) ) ? OilSwmpT_tPULS : OilSwmpT_t ) );
                    #else
                        ( temp1_s16 = OilSwmpT_t );
                    #endif
                    #endif
                    
                    SLmpCtl_tOilSwmp_mp = temp1_s16;
                    dConsEquiv = SrvB_MulDiv32( dConsEquiv,
                                                SrvX_IpoCurveS16(temp1_s16,
                                                                 SLmpCtl_dOilTEstFac_CUR),
                                                FACT100_RES_REV
                                              );
                }
                else
                {
                    /* if error is present in oil temperature use a substitute value */
                    dConsEquiv = SrvB_MulDiv32(dConsEquiv,
                                               SLmpCtl_dOilTEstFacErr_C,
                                               FACT100_RES_REV);
                }

                /* Multiplication with Xt, turbo factor */
                if (((temp1_s16 > SLmpCtl_tFacTrb_C) ||
                     (DSM_GetDscPermission(FId_SLmpCtlOilTErr) == FALSE)) &&
                    (Com_dAirIndSys == 0))
                {
                    dConsEquiv = SrvB_MulDiv32(dConsEquiv,
                                               SLmpCtl_dFacTrb_C,
                                               FACT100_RES_REV);
                }
                /* else, the multiplication factor Xt=1 */

                /* Multiplication with Xoelv, oil level estimation factor */
                bOilWrnThresOfsExs = Dspl_bOilWrnThresOfsExs;
                if (SLmpCtl_swtTyp == SLMPCTL_SWTTYP_WIV4)
                {
				#if (OILLVL_INDCRCALC_SC == 0)
                    bOilWrnThresOfsExs = SLmpCtl_bOilOfs;
				#else
					bOilWrnThresOfsExs = OilLvl_bOilWrnThresOfsExs;
				#endif	
                }
                /* else, like WIV3 */

                if (bOilWrnThresOfsExs == FALSE)
                {
                    dConsEquiv = SrvB_MulDiv32(dConsEquiv,
                                               SLmpCtl_dOilLvlEstFac_C,
                                               FACT100_RES_REV);
                }
                /* else, the multiplication factor Xoelv = 1 */

                /* Division by Mg, fuel consumption per cylinder required for service interval */
                dConsEquiv = SrvB_MulDiv32(dConsEquiv,
                                           SLMPCTL_NORM_CALC_MBMG,
                                           SLmpCtl_volFlCPrCylSrv_C);

                /* Limit the value to MAXUINT16 to avoid overflow */
                SLmpCtl_dConsEquiv = (uint16)SrvB_Min_S32(dConsEquiv, MAXUINT16);

                /* Re-initialisation for next cycle */
                volConsIdxAvrg = 0;
            }
        }
    }
    else
    {
        SLmpCtl_dConsEquiv = 0;
    }
	#endif /* FLXR_SY > 0 */
}
#endif

/* End switch for Gasoline systems*/



/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_EquivAvl_inl
 * Function description : Calculation of Oil Level Counter for generation of 2.4sec time elapsed
 *                        information this is the rate at which the soot equivalent and wear
 *                        equivalent are calculated  wear calculation. The toggling message provides
 *                        the inforamtion about the avialability of new soot and wear information.
 *                        which will be sent in Engflx_neu frame
 *
 * Input messages       : Name                    Description
 *                        Epm_nEng                Average Engine speed
 *
 * Output messages      : Name                    Description
 *                        SLmpCtl_bEquivAvl       Availability status for soot/wear Equivalent
 *
 * Return value         : Name                    Description
 *                        None                    -
 *
 ***************************************************************************************************
 */

#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
LOCAL_INLINE void SLmpCtl_SrvIntrvExtn_EquivAvl_inl(void)
{
    if(Epm_nEng > EPM_N_ZERO)
    {
        if(dEquivCnt <= SLMPCTL_DEQUIVCNT)
        {
            /* Update the Measuring point */
            SLmpCtl_dEquivCnt_mp = dEquivCnt;
            /* Increment the counter */
            dEquivCnt++;

            if(dEquivCnt > SLMPCTL_DEQUIVCNT)
            {
                /* Toggle the message-available indicator */
                SLmpCtl_bEquivAvl  = !SLmpCtl_bEquivAvl;
                dEquivCnt          = 1;
            }
        }
    }
}
#endif

/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_ShrtTAvrg_inl
 * Function description : Calculation of STMV and Oil-level Counter are done in this function.
 *                        The short time mean value (STMV) is calculated every 4.4s
 *
 *
 *
 * Input messages       : Name                       Description
 *                        Epm_nEng                   Average Engine speed
 *                        TAS_a                      Transverse acceleration
 *                        Com_stTOS                  TOS Sensor error information
 *                        Oil_volSumSnglDifflvl      Sum of the Single Fill-Level Differences
 *
 *
 * Output messages      : Name                       Description
 *                        SLmpCtl_volOilShrtTAvrg    Short time mean value
 *                        SLmpCtl_dOilLvlCnt         Oil level counter information
 *                        SLmpCtl_bOilLvlCntAvl      Availability status for STMV/oil count info.
 *
 * Return value         : Name                       Description
 *                        None                       -
 *
 ***************************************************************************************************
 */

#if ((OILLVL_INDCRCALC_SC == 0) && ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)))
LOCAL_INLINE void SLmpCtl_SrvIntrvExtn_ShrtTAvrg_inl(void)
{
    sint16  aTasPT1in;          /* Local variable used as PT1 filter input */

    sint16  volOilShrtTAvrgAct; /* Local variable to store the dMittel value                      */
    uint16  facQl;              /* Local variable used  to store the Quality Index(F_Guete)       */
    uint16  tiTasPT1;           /* Local variable used as time constant for PT1 filter */

    #if (CTRLDPISTCOOLGVLV_SC != 0)
    bool _btemp_WIV3;
    #endif

    /* if there is no signal error in transverse acceleration message */
    if( DSM_GetDscPermission(FId_SLmpCtlFacQl) != FALSE )
    {
        /* check if rectification in filtering is selected */
        if (SrvB_GetBit(SLmpCtl_swtTrnvrs_C, SLMPCTL_TRNVRSRECTFLT_BP))
        {
            aTasPT1in = SrvB_Abs16(TAS_a);
            /* setting of time constant for PT1 filter */
            if (aTrnvrsFlt < aTasPT1in)
            {
                tiTasPT1 = SLmpCtl_tiTrnvrsAccPosPT1_C;
            }
            else
            {
                tiTasPT1 = SLmpCtl_tiTrnvrsAccNegPT1_C;
            }
        }
        else
        {
            aTasPT1in = TAS_a;
            tiTasPT1  = SLmpCtl_tiTrnvrsAccPT1_C;
        }

        aTrnvrsFlt = SrvX_PT1S16((sint32)aTasPT1in, &stTrnvrsFlt, (sint32)tiTasPT1, DT );

        if (SrvB_GetBit(SLmpCtl_swtTrnvrs_C, SLMPCTL_TRNVRSFLT_BP))
        {
            SLmpCtl_aTrnvrsAcc = aTrnvrsFlt;
        }
        else
        {
            SLmpCtl_aTrnvrsAcc = TAS_a ;
        }
        
        /* Calculate the Quality factor */
        facQl = (uint16)SrvX_IpoMapS16S16(SLmpCtl_nEngFild, SLmpCtl_aTrnvrsAcc, SLmpCtl_facQl_MAP);

        /* The output of SLmpCtl_facQl_MAP (facQl) has a umrechung of Fact1 to get a
           higher resolution for the result. Further calculations are made with
           the physical value. The map output value has to be rounded. To manage
           this, 0.5 has to be added to facQl, for example:
               - facQl = 2,3  =>  2,3 + 0,5 = 2,8  =>  rounded facQl = 2
               - facQl = 2,5  =>  2,5 + 0,5 = 3,0  =>  rounded facQl = 3
           Due to we use a umrechnung of Fact1 we have to add 0,5 * FACT1_RES_REV
           (FACT1_RES_REV/2) instead of 0,5 for rounding the map output.
        */
        facQl = (uint16)SrvB_Div16( SrvB_Add16( facQl
                                                , SrvB_Div16(FACT1_RES_REV, 2)
                                              )
                                    , FACT1_RES_REV
                                  );
    }
    else/* if there is a final TO of the BRK2 */
    {
        facQl = SLMPCTL_FACQL_ONE;
        /* SLmpCtl_aTrnvrsAcc is updated with TAS_a (freezed on prelim and 0.0g on final) in case of frame errors  */
        SLmpCtl_aTrnvrsAcc = TAS_a ;

        /* Reinitialise the PT1-Filter */
        SrvX_PT1SetState ( &stEngFlt, EPM_N_ZERO);
        SrvX_PT1SetState ( &stTrnvrsFlt, ACCGRV_ZERO );
    }

    /* update the F_Guete factor infomation */
    SLmpCtl_facQl_mp = facQl;
    /* Update  the measuring point */


    #if (CTRLDPISTCOOLGVLV_SC == 0)

           SLmpCtl_stDiOilDynPistWIV3 = TRUE;

    #else

           bPistCoolgOilDynKrit1 = (bool)SrvX_TrnOnDly((Oil_bSensPistCoolg &&
                                                        (Oil_bPSwtVlvCtl>0) &&
                                                         SrvB_GetBit(SLmpCtl_stDiOilDynPistWIV3_C, 1)),
                                                         &tmrDiOilDynPist1,
                                                         SLmpCtl_tiDiOilDynPistDlyWIV3_C,
                                                         DT);

           bPistCoolgOilDynKrit2 = (bool)SrvX_TrnOnDly((Oil_bSensPistCoolg &&
                                                        (!(Oil_bPSwtVlvCtl>0)) &&
                                                         SrvB_GetBit(SLmpCtl_stDiOilDynPistWIV3_C, 2)),
                                                         &tmrDiOilDynPist2,
                                                         SLmpCtl_tiDiOilDynPistDlyWIV3_C,
                                                         DT);

           bPistCoolgOilDynKrit3 = (bool)SrvX_TrnOnDly(((!Oil_bSensPistCoolg) &&
                                                        (Oil_bPSwtVlvCtl>0) &&
                                                         SrvB_GetBit(SLmpCtl_stDiOilDynPistWIV3_C, 3)),
                                                         &tmrDiOilDynPist3,
                                                         SLmpCtl_tiDiOilDynPistDlyWIV3_C,
                                                         DT);

           bPistCoolgOilDynKrit4 = (bool)SrvX_TrnOnDly(((!Oil_bSensPistCoolg) &&
                                                        (!(Oil_bPSwtVlvCtl>0)) &&
                                                         SrvB_GetBit(SLmpCtl_stDiOilDynPistWIV3_C, 4)),
                                                         &tmrDiOilDynPist4,
                                                         SLmpCtl_tiDiOilDynPistDlyWIV3_C,
                                                         DT);


            _btemp_WIV3  = (!SrvB_GetBit(SLmpCtl_stDiOilDynPistWIV3_C, 0));

            if( _btemp_WIV3 || bPistCoolgOilDynKrit1 || bPistCoolgOilDynKrit2 || bPistCoolgOilDynKrit3 || bPistCoolgOilDynKrit4 )
                {
                    SLmpCtl_stDiOilDynPistWIV3 = TRUE;
                }
             else
                {
                    SLmpCtl_stDiOilDynPistWIV3 = FALSE;
                }

 #endif

    /* If there is no prilimnary TOS meassage error and there is no sensor defect */
    if((DSM_GetDscPermission(FId_SLmpCtlTOSErr) != FALSE ) &&
       (SrvB_GetBit(Com_stTOS, COM_STTOS_TOGSENSERR_BP) == FALSE)&&
       (SLmpCtl_stDiOilDynPistWIV3 == TRUE ) )
    {
        SLmpCtl_stOilLvlPlaus_mp = TRUE;
        /* STMV signal quality is reported as OK (0)*/
        DSM_RepSignalQuality(DSQ_SLmpCtlShrtTAvrg, DSM_QUAL_ALL_OK);

            /* zTOG is not 0 */
		if((DSM_GetDscPermission(FId_SLmpCtlFilgLvlErr) != FALSE ) && SLmpCtl_flgOilLvlVld)
		{
            /* dMittel = dTOG/Z */
            volOilShrtTAvrgAct = SLmpCtl_volOilDiff;

        /* Accumulated over 4.4s(dMittel * F_Guete ) => (dMittel = dTOG/Z).
                    Instead of Multiplying dMittel and F_Guete, dTOG is Multiplied with
                    F_Guete and the result is divided with Z. This is done for not to lose
                    the resolution.
                     */
            volOilShrtTAvrgTmp = SrvB_Add32( SrvB_Mul16( SLmpCtl_volOilDiff
                                             , facQl
                                                       )
                                             , volOilShrtTAvrgTmp
                                           );
            dOilLvlCntTmp = SrvB_Add8(dOilLvlCntTmp, facQl);
        }
        /* if zTOG is 0 */
        else
        {
            volOilShrtTAvrgAct = VOLFILGLVL_ZERO;
        }
        /* Update measuring point for dMittel */
        SLmpCtl_volOilShrtTAvrgAct_mp = volOilShrtTAvrgAct;
        /* Update measuring point for storing (dMittel * F_Guete ) accumulation over 4.4s */
        SLmpCtl_volOilShrtTAvrgTmp_mp = volOilShrtTAvrgTmp;
        /* Update measuring point for storing zCAN accumulated over 4.4s */
        SLmpCtl_dOilLvlCntTmp_mp = dOilLvlCntTmp;
        /* Update the counter information */
        SLmpCtl_dFilgLvlCnt_mp = dFilgLvlCnt;

        /* Increment the 100ms counter (The Task is executed every 100ms)  */
        dFilgLvlCnt++;

        /* dCAN and zCAN are calculated at exactly 4.4s */
        if(dFilgLvlCnt > SLMPCTL_DFILGLVLCNT )
        {
            /* Toggle when there is a new dCAN and zCAN calculated */
            SLmpCtl_bOilLvlCntAvl = !SLmpCtl_bOilLvlCntAvl;
            /* To avoid divide by 0 error */
            if(dOilLvlCntTmp > 0)
            {
                /* Calculate the STMV value */
                SLmpCtl_volOilShrtTAvrg = SrvB_Div16(volOilShrtTAvrgTmp, dOilLvlCntTmp);
            }
            else
            {
                SLmpCtl_volOilShrtTAvrg = VOLFILGLVL_ZERO;
            }
            /* Update the oil level counter information */
            SLmpCtl_dOilLvlCnt     = dOilLvlCntTmp;

            /* Reinitialise the Short Time Mean value(dCAN) and zCAN counter*/
            dFilgLvlCnt = 1;
            /* Re-Initialise for the next set of Calculation */
            volOilShrtTAvrgTmp = VOLFILGLVL_ZERO;
            dOilLvlCntTmp      = 0;
        }
    }
    /* if there is a TO for the TOS Message or TOS Sensor defect */
    else
    {
        SLmpCtl_dOilLvlCnt = 0;

        /* STMV signal quality is reported as defective (12)*/
        DSM_RepSignalQuality(DSQ_SLmpCtlShrtTAvrg, DSM_QUAL_DEFAULT);
        SLmpCtl_volOilShrtTAvrg  = VOLFILGLVL_ZERO;

        /* if there is a TOS Sensor defect */
        if((DSM_GetDscPermission(FId_SLmpCtlTOSErr) != FALSE) && (SLmpCtl_stDiOilDynPistWIV3 == TRUE ) )
        {
            SLmpCtl_stOilLvlPlaus_mp = TRUE;
        }
        /* When there is a TOS Message error */
        else
        {
            SLmpCtl_stOilLvlPlaus_mp = FALSE;
        }
    }
}
#endif

/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_lIntrvMin_inl
 * Function description : Interval Wmin information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        lSrvIntrvMin               Interval Wmin information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__bdint__LowSpeed__START

#if(COMVERS_SC == COMVERS_MLBEVO)
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_lIntrvMin_inl(void)
{
    /* Interval Wmin information */
    return (lSrvIntrvMin);
}
#endif

__PRAGMA_USE__CODE__bdint__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_lIntrvMax_inl
 * Function description : Interval Wmax information is returned.
 *
 *
 * Input messages       : Name                       Description
 *                        None                       None
 *
 * Return value         : Name                       Description
 *                        lSrvIntrvMax               Interval Wmax information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__bdint__LowSpeed__START

#if(COMVERS_SC == COMVERS_MLBEVO)
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_lIntrvMax_inl(void)
{
    /* Interval Wmax information */
    return (lSrvIntrvMax);
}
#endif

__PRAGMA_USE__CODE__bdint__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_tiIntrvMin_inl
 * Function description : Minimum Time Interval before Service information is returned.
 *
 *
 * Input messages       : Name                      Description
 *                        None                      None
 *
 * Return value         : Name                      Description
 *                        tiSrvIntrvMin             Minimum Time Interval before Service information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__bdint__LowSpeed__START

#if(COMVERS_SC == COMVERS_MLBEVO)
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_tiIntrvMin_inl(void)
{
    /* Minimum Time Interval before Service information */
    return (tiSrvIntrvMin);
}
#endif

__PRAGMA_USE__CODE__bdint__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : SLmpCtl_SrvIntrvExtn_tiIntrvMax_inl
 * Function description : Maximum Time Interval before Service information is returned.
 *
 *
 * Input messages       : Name                      Description
 *                        None                      None
 *
 * Return value         : Name                      Description
 *                        tiSrvIntrvMax             Maximum Time Interval before Service information
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__bdint__LowSpeed__START

#if(COMVERS_SC == COMVERS_MLBEVO)
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_tiIntrvMax_inl(void)
{
    /* Maximum Time Interval before Service information */
    return (tiSrvIntrvMax);
}
#endif

__PRAGMA_USE__CODE__bdint__LowSpeed__END
