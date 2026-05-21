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

#include "common.h"
#include "accped_dogov_inf.h"
#include "clth_vd_pub.h"


/*--------------------------------------------------------------------------------------------------
 * Functions
 *--------------------------------------------------------------------------------------------------
 */



 /*--------------------------------------------------------------------------------------------------
 * Variables
 *--------------------------------------------------------------------------------------------------
 */

#if(DOGOVENA_SY == 1)

__PRAGMA_USE__vehmot__10ms__RAM__x32__START
static SrvX_PWinParam_t   Pstr;              /* Parameter structure for P-governor             */
__PRAGMA_USE__vehmot__10ms__RAM__x32__END

__PRAGMA_USE__vehmot__10ms__RAM__x16__START
static sint16             RmpDOStateLo;      /* stores the ramp state setpointLo               */
static sint16             dnDORmpVal;        /* Positive slope factor for ramp                 */
__PRAGMA_USE__vehmot__10ms__RAM__x16__END

__PRAGMA_USE__vehmot__10ms__RAM__x8__START
static bool               stHysVehV;         /* state value for vehicle speed  hysteresis      */
static uint8              stDOActvPrev;      /* Static variable to hold the previous
                                                value of the state of the Anfahrregler         */
static uint8              stDOActv;          /* Static variable to hold the governor state     */
__PRAGMA_USE__vehmot__10ms__RAM__x8__END

#endif

 /*-------------------------------------------------------------------------------------------------
 * Initializiation
 *-------------------------------------------------------------------------------------------------
 */
__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
void AccPed_DOGov_Proc_Ini(void)
{

    #if(DOGOVENA_SY == 1)
    {
        AccPed_trqInrDO = TRQ_ZERO;
        /* init setpoint ramp  */
        RmpDOStateLo= EPM_N_ZERO;
    }

    #endif

}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 *
 * Description :
 *
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 */


/*--- Define Process ------------------------------------------------------------------------------
*
*     Name       : DriveOff Governor
*     Subsystem  :
*------------------------------------------------------------------------------------------------*/

__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
void AccPed_DOGov_Proc(void)
{
    uint8 ESPCond_temp;
    uint8 ClthCond_temp;
    bool  stDOActvCond;
	
	   #if(DOGOVENA_SY == 1)
	 /*---------------------------------------------------------------------------------------------
     *Local Variables
     *---------------------------------------------------------------------------------------------
     */
  
    sint16 nDeviationPLo;
    sint16 pWinPos;
    sint16 pWinNeg;
	sint16 nDOSetP;
    sint16 nDOSetPLo;
    sint16 trqDOLimActv;
    sint16 trqDOLimMax;
    sint16 trqDOP;
    sint16 trqDOLimMin;
    sint16 trqInrLim;
    sint16 nEng;
    sint16 dnDOSetPRaw;
	sint32 divfact;
    uint8  stApp;
    uint8  stDODne;
    uint8  bDOStrtReq;
    uint8  stGrip;
    uint8  sttrqDO;
    uint8  stvDOReached;
	uint16 pWinKpPos;
    uint16 pWinKpNeg;
    uint16 pWinKp;
                 /* selected Rpm (Epm_nEng or PT_nClthFlt in case of Hybrid)*/
    

    /* Initialise the local variables */
    dnDOSetPRaw  = EPM_N_ZERO;
    stApp        = FALSE;
    stDODne      = FALSE;
    bDOStrtReq   = FALSE;
    stGrip       = FALSE;
    sttrqDO      = FALSE;
  #endif
  
    /*If the DriveOff Governor is disabled, the Clth Protection is always enabled */
    #if(DOGOVENA_SY == 0)
    stDOActvCond = TRUE;
    #endif
	  /* Check the Status of the Clth Switch */
        if (AccPed_swtClthEna_C)
        {
            ClthCond_temp = SrvB_GetBit(Clth_st, CLTH_ST_OPN_BP);
        }
        else
        {
            ClthCond_temp = TRUE;
        }
		AccPed_stClthEna = ClthCond_temp;
	

/* DriveOff Governor Switch, it will enabled the DriveOff Functionality */
#if(DOGOVENA_SY == 1)



    /* Calulate Hysterisys for the Vehicle speed */

    stvDOReached = SrvB_HystLR( (sint16)VehV_v,
                                AccPed_vDOEna_C,
                                AccPed_vDODne_C,
                                &stHysVehV );

    /* check wheather the AccPed value is greater than zero */

    if(AccPed_rAPP > PRC_ZERO)
    {
        stApp = TRUE;
    }
    /* get the Powertrain Grip state */
    stGrip = SrvB_GetBit(PT_stGrip, PT_GRIP_BP);

    /*Get the Driveoff torque */
    if(AccPed_trqInrDO == TRQ_ZERO)
    {
        sttrqDO = TRUE;
    }

    /* check if the vehicle spped is reached the upper threshold and
            the driveoff torque is zero */
    if(stvDOReached && sttrqDO)
    {
        stDODne = TRUE;
    }

    /* If vehicle speed is reached upper threshold or driver demand is zero */
    if(stDODne || (!stApp))
    {
        /* Dectivate the Anfahrregler by resetting the flip-flop */
        stDOActv = FALSE;
    }
    else
    {
        /* check wheather the AccPed value is greater than zero and FId is inhibited  and
        Powertrain Grip state is zero and Vehicle speed is lesser than the lower threshold */


        if((stApp) && (!stGrip) && (DSM_GetDscPermission(FId_AccPedDO)) 
            && (!stvDOReached) && (!PT_stTraLoRng)&&(AccPed_stClthEna))
        {
            /* Activate the Anfahrregler by setting the flip-flop */
            bDOStrtReq = TRUE;
            stDOActv = TRUE;
        }

    }
    /*Clutch protection activation status from the drive off governor*/
    if(AccPed_swtClthPrtviaDOEna_C != FALSE)
    {
        stDOActvCond = stDOActv;
    }
    else
    {
        stDOActvCond = TRUE;
    }
    
    /* Write measurement points */
    AccPed_stvDOReached_mp = stvDOReached;
    AccPed_bDOStrtReq_mp   = bDOStrtReq;
    AccPed_stvDODne_mp     = stDODne;
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
        /*Update to message */
        AccPed_stDOActv        = stDOActv;
    }
    #endif
    #if(VMD_LEADPTHCALCENA_SY == 0)
    {
       /*update to measuring piont to maintain visiblity of the value*/
        AccPed_stDOActv_mp        = stDOActv;
    }
    #endif


    /*Initialize the Ramp If there is a Edgde detection in the Driveoff state */
    if( ( stDOActv != FALSE  ) && ( stDOActvPrev == FALSE ) )
    {
        RmpDOStateLo = EPM_N_ZERO;
    }
    if( stDOActv != FALSE )
    {

        /* Get the Raw setpoint value */
        dnDOSetPRaw = SrvX_IpoMapS16S16(AccPed_rAPP, EnvP_p, AccPed_dnDOSetP_MAP);

        /* calculate ramp parameter for positive slope */

        dnDORmpVal = SrvX_IpoCurveS16(EngDa_tEng, AccPed_dnDORmpSlpPos_CUR);

        if(dnDOSetPRaw > RmpDOStateLo)
        {
            divfact = SrvB_Div32(TIME_DT_1000MS, DT);
            RmpDOStateLo = SrvB_Min(SrvB_Add16(RmpDOStateLo, SrvB_Div16(dnDORmpVal, divfact)),
                                     dnDOSetPRaw);
        }
        else
        {
            RmpDOStateLo = dnDOSetPRaw;
        }
    }

    else
    {
        RmpDOStateLo = EPM_N_ZERO;
    }


    /* calculate setpoint adding HLSDem setpoint also */
    nDOSetP = SrvB_Add16(RmpDOStateLo, HLSDem_nSetPLo);

    nDOSetPLo = SrvB_Min(nDOSetP, AccPed_nDOMax_C);

    /* Write measurement points */
    AccPed_dnDOSetPRaw_mp = dnDOSetPRaw;
    AccPed_dnDORmpVal_mp  = dnDORmpVal;
    AccPed_nDOSetP_mp     = nDOSetP;
    AccPed_nDOSetPLo_mp   = nDOSetPLo;

    /* Limit the torque value */
    trqInrLim = TRQ_MAX ;
    #if(WNTR_SY == 1)
    if(DrvPrgSwt_bWntr != FALSE)
    {
        trqInrLim = AccPed_trqDOWntrMax_C;
    }
    #endif
    if(stvDOReached != FALSE)
    {
        trqDOLimActv = SrvB_Min((sint16)AccPed_trqInrDO, trqInrLim);
    }
    else
    {
        trqDOLimActv = trqInrLim;
    }

    /* when the function is inactive the output value is zero */
    if (stDOActv)
    {
        trqDOLimMax = trqDOLimActv;
    }
    else
    {
        trqDOLimMax = TRQ_ZERO;
    }

    trqDOLimMin = TRQ_ZERO;
    /* Write measurement points */
    AccPed_trqDOLimMax_mp = trqDOLimMax;
    AccPed_trqDOLimMin_mp = TRQ_ZERO;

    /* Parameter selection for the P- Governor */

    pWinPos = SrvX_IpoCurveS16(EngDa_tEng, AccPed_PWinDO_CUR);
    AccPed_PWinPosDO_mp = pWinPos;

    pWinNeg = EPM_N_ZERO;
    AccPed_PWinNegDO_mp = pWinNeg;

    pWinKpPos = (uint16)SrvB_Max(SrvX_IpoCurveS16(EngDa_tEng, AccPed_PKpDO_CUR),0);
    AccPed_PKpPosDO_mp = (sint16)SrvB_Max(SrvX_IpoCurveS16(EngDa_tEng, AccPed_PKpDO_CUR),0);

    pWinKpNeg = EPM_N_ZERO;
    AccPed_PKpNegDO_mp = EPM_N_ZERO;

    pWinKp = (uint16)SrvB_Max(SrvX_IpoCurveS16(EngDa_tEng, AccPed_PKpSigDO_CUR),0);
    AccPed_PKpDO_mp = (sint16)SrvB_Max(SrvX_IpoCurveS16(EngDa_tEng, AccPed_PKpSigDO_CUR),0);


    Pstr.Kp     = (sint32)(pWinKp    << KP_RPM2NM_2_NRM);
    Pstr.KpPos  = (sint32)(pWinKpPos << KP_RPM2NM_2_NRM);
    Pstr.KpNeg  = (sint32)(pWinKpNeg << KP_RPM2NM_2_NRM);
    Pstr.WinPos = (sint32) pWinPos;
    Pstr.WinNeg = (sint32) pWinNeg;


    /*check if Hybrid is active*/
    #if(HEVTYP_SY > 0)
    /*if Hybrid is active use Clutch-Speed for Epm_nEng*/
    nEng = PT_nClthFlt;
    #else
    /*if Hybrid is not active use original Epm_nEng*/
    nEng = Epm_nEng;
    #endif

    /* Calculate the deviation of the setpoint from the Engine speed */
    nDeviationPLo = SrvB_Sub16(nDOSetPLo, nEng);

    /*--- P governor part ---------------------------------------------------------------*/

    trqDOP = SrvX_PWinS16(nDeviationPLo, &Pstr);

    #if(WNTR_SY == 1)
    if(DrvPrgSwt_bWntr != FALSE)
    {
        trqDOP = SrvB_MulDiv16(trqDOP, AccPed_facDOWntr_C, FACT_RES_REV_LOW);
    }
    #endif

    /* Calculate Minimum trq */
    trqDOP = SrvB_Min(trqDOLimMax, trqDOP);

    /* Calculate Maximum trq */
    trqDOP = SrvB_Max(trqDOLimMin, trqDOP);

    /* write Drive off governor torque */
    AccPed_trqInrDO = trqDOP;

    /* write Drive off governor torque to Whl Torque*/
    AccPed_trqDO = SrvB_MulDiv32((sint32)AccPed_trqInrDO,
                                 (sint32)AccPed_rTrq,
                                 (sint32)NORM_TRQ2TRQPRPHIGH);

    /* Restore the previous value of the state */
    stDOActvPrev = stDOActv;

#endif

    /*-------------------------------------------------------------------------------------------------
     * Detection of Limitation for Clth Protection
     *-------------------------------------------------------------------------------------------------
     */

    /* Check the Status of the ESP deactivation and TCS deactivation */
    if (AccPed_swtESPEna_C != FALSE)
    {
        ESPCond_temp = !((StbIntv_bESPDeActv) || (StbIntv_bTCSDeActv));
    }
    else
    {
        ESPCond_temp = TRUE;
    }
/* Check the Transmission type */
    if(PT_stTraType == TRATYPE_MT_SY)
    {
      ClthCond_temp = AccPed_stClthEna;
    }
    else
    {
        ClthCond_temp = Gbx_stPNPos;
    }
    

    /* Calculate the Clth Protection Staus for the AccPed Module */
    if( DSM_GetDscPermission(FId_AccPednClthPrt)  &&      /* Check the FID is inhibited or not */
        (Shtrp_stAct == FALSE)                    &&      /* Check the Shorttrip is not active */
        ClthCond_temp                             &&      /* Check the Clutch status */
        ESPCond_temp                              &&      /* Check the deactivation status of the ESP and TCS */
        stDOActvCond                                      /* Check the activation condition from the Drive off governor*/
      )
    {
        AccPed_stClthPrtActv = TRUE;
    }
    else
    {
        AccPed_stClthPrtActv = FALSE;
    }
}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END
