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
 *
 * Description :max. speed limitation request by AWD1 and LvlECU
 ***************************************************************************************************
 */

/***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#ifndef _COMMON_H
#include "common.h"
#endif

#ifndef _LLim_CALCLIMEXT_INF_H
#include "llim_calclimext_inf.h"
#endif

#ifndef _LLim_CALCLIMEXT_PRIV_H
#include "llim_calclimext_priv.h"
#endif

/*--------------------------------------------------------------------------------------------------
 * Variables
 *--------------------------------------------------------------------------------------------------
 */
static SrvB_SWTmrS16 tmrAPP;   /* static timer variable for APP*/
static uint8  stAWDErr;        /* local value of AWD message error status   */
static uint8  stLvlECUErr;     /* local value of Dfc-AWD status   */
static bool   stvMaxActiveLvlECU; /*status of high speed limitation by LvlECU*/
static bool   stvMaxActiveAWD;   /* status of high speed limitation by AWD*/
/* stAPPFFSet is the result of the timer which sets the flipflop.       */
static bool stAPPFFSet ;

/* stAWDANDSet is the result of the AND-gate which sets the flipflop.     */
static bool stAWDANDSet ;
/* stAWDANDRes is the result of the AND-gate which resets the flipflop.   */
static bool stAWDANDRes ;
/* stLvlECUSet is the result of the AND-gate which sets the flipflop.   */
static bool stLvlECUSet ;
/* stLvlECURes is the result of the AND-gate which resets the flipflop. */
static bool stLvlECURes ;




/*--------------------------------------------------------------------------------------------------
 * Processes
 *--------------------------------------------------------------------------------------------------
 */


/***************************************************************************************************
 *
 * Created     :   2006/08/20  Sai Mahesh (RBIN/EDS1)
 * Description :   Initialization of all static variables
 *
 * Output Messages:
 *
 * Remarks     :
 * Exceptions  : none
 *
 ***************************************************************************************************
 */

void LLim_CalcLimExt_Proc_Ini(void)
{
    /* Initialise static var  with Zero */
    stAWDErr  = FALSE;
    stLvlECUErr = FALSE;
    stvMaxActiveLvlECU = FALSE;
    stAWDANDSet =FALSE;
    stAWDANDRes =FALSE;
    stLvlECUSet =FALSE;
    stLvlECURes =FALSE;
}

/***************************************************************************************************
 *
 * Created     :   2006/08/20  Sai Mahesh (RBIN/EDS1)
 *
 * Description :
 *
 * Output Messages: LLim_stMaxActvAWD
 *                  LLim_vMaxAWD
 *                  LLim_stMaxActvLvlECU
 *                  LLim_vMaxLvlECU
 *
 *
 * Remarks     :
 * Exceptions  : none
 *
 ***************************************************************************************************
 */

void LLim_CalcLimExt_Proc(void)
{
    /* stDfc1 is the result of the OR-gate with FId_LLim_AWD1 and FId_LLim_VehV. */
    bool stDfc1 ;
    /* stDfc2 is the result of the OR-gate with FId_LLim_LvlECU and FId_LLim_VehV. */
    bool stDfc2 ;
    /*status of the conditions for high speed for AWD limitation */
    bool standAWD ;
    bool stAPPSet;     /* For the APP limitation status */
    bool stNoAPPLim;   /* status of accelerator pedal limitation inactive (LLim_stNoAPPLim_mp) */
    bool stTrqGesErr;  /*status variable for legal torque limitation*/
    uint8  sttrqLim;   /*status of (LLim_sttrqLim)*/
    sint16 tmp_vMaxAWD; /* local variable for intermediate calculation of limited vehicle speed */
    sint16 nMaxAWD1;   /*For the LLim_nMaxAWD1_mp*/
    sint16 nMaxLvlECU; /*For the LLim_nMaxLvlECU_mp*/
    sint32 trqAWD;     /*For the trqAWD */
    sint32 trqLvl;     /*For the trqLvl */
#if (LLIM_SPDLIM_SY)
    sint32 trqRevLim;  /*For the reverse-torque limitation*/
    sint32 trqSTS;     /*For the frozen torque-value in case of STS fault*/
#endif
    sint32 trqGes;     /*For the legal torque limitation */
    sint32 tmp_trqMax; /* local variable for intermediate calculation of LLim_trqMax*/
    /*initialisation of local variables*/
    standAWD    = FALSE ;
    stDfc2 = FALSE;
    stAPPSet = FALSE;
    stNoAPPLim =FALSE;
    sttrqLim = 0;
    stTrqGesErr = FALSE;
/*-------------------------------------------------------------------------------------------------
 *
 * speed limitation by AWD1
 *
 *--------------------------------------------------------------------------------------------------
 */


#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    /* At Master / Slave System, the LLim will only be calculated on Master */
    if (HESrv_stMSid == HESRV_SLAVE)
    {
        (LLim_nMax = Com_nMaxLLim);
        return;
    }
#endif
    trqAWD = (PT_trqWhlMaxEng >> TRQPRP_NRM);
    trqLvl = (PT_trqWhlMaxEng >> TRQPRP_NRM);
#if (LLIM_SPDLIM_SY)
    trqRevLim = (PT_trqWhlMaxEng >> TRQPRP_NRM);
    trqSTS = (PT_trqWhlMaxEng >> TRQPRP_NRM);
#endif
    trqGes = trqLvl; /*legal torque is set to maximum engine torque at initialisation*/
    /* if AWD message has TO or message counter error */
    if( !DSM_GetDscPermission(FId_LLim_AWD1) )
    {
        stAWDErr = TRUE;
    }
    else /* No AWD message error */
    {
        /* Healing of AWD message error allowed */
        if( LLim_swtAWD1Rls_C != FALSE )
        {
            stAWDErr = FALSE;
        }

    }
    /* if vehicle speed is defect or AWD message has TO or message counter error */
    if(!DSM_GetDscPermission(FId_LLim_VehV)|| (stAWDErr != FALSE))
    {
        stDfc1 = TRUE ;
    }
    else
    {
        /* no errors in AWD-message and vehicle speed is ok */
        stDfc1 = FALSE ;
    }

    /* if required speed limit by AWD doesn´t contains error value
    and enable switch for High speed Limitaion by AWD1
    and actual vehicle speed below LLim_vAWDMax_C
    and no errors in AWD-message and vehicle speed is ok
    and CAN-Matrix Application is ok                               */
    if(    ( DSM_GetDscPermission(FId_LLim_DfftlvLim) )
        && (LLim_swtEnaLimAWD1_C != FALSE)
        && (VehV_v < LLim_vAWDMax_C)
        && (stAWDErr == FALSE)
      )
    {
        /* conditions for high speed for AWD limitation are fulfilled */
        standAWD = TRUE ;

    }

    /* if FlipFlop is set and vehicle speed is not ok */
    if( (stAWDANDSet != FALSE) && !DSM_GetDscPermission(FId_LLim_VehV))
    {
        /* enable switch to realize vehicle speed limitation by torque reduction */
        SrvB_PutBit(sttrqLim,LLIM_STTRQLIM_AWD,TRUE);
        /* the curve output gives the torque for limitation */
        trqAWD = SrvX_IpoCurveS16(Epm_nEng,
                                  LLim_trqAWDLim_CUR
                                 );
    }
    else
    {
        /* disable switch to realize vehicle speed limitation by torque reduction */
        SrvB_PutBit(sttrqLim,LLIM_STTRQLIM_AWD,FALSE);
    }


    /* if AWD requires high speed limitation and conditions are fulfilled set flipflop */
    if( Dfftl_bVelLimReq && (standAWD != FALSE) )
    {
        stAWDANDSet = TRUE ;
        stAWDANDRes = FALSE ;
    }

    /* if AWD has no requirement for high speed limitation and conditions are fulfilled reset flipflop */
    else
    {
        if( stAWDErr == FALSE )
        {
             stAWDANDSet = FALSE ;
             stAWDANDRes = TRUE ;
        }
    }

    /*high speed limitation by AWD is activated*/
    if ( stAWDANDSet != FALSE )
    {
        stvMaxActiveAWD = TRUE ;
    }

    else
    {
        if ( stAWDANDRes != FALSE )
        {
            stvMaxActiveAWD = FALSE ;
        }
    }

    /* if FlipFlop is set and there is no Physical Error Pattern */
    if( (stvMaxActiveAWD != FALSE) && (DSM_GetDscPermission(FId_LLim_DfftlvLim)) )
    {
        tmp_vMaxAWD = SrvB_Max (Dfftl_vLim, LLim_vLimAWDMin_C);
        /* calculate limited vehicle speed */
        LLim_vMaxAWD = SrvB_Min (tmp_vMaxAWD,LLim_vLimAWDMax_C);
        SrvB_PutBit(LLim_stMaxActvAWD,LLIM_AWDSPEEDLIMACTIVE_BP,TRUE);
    }
    else
    {
        /* no demand from AWD -> vehicle speed is not limited */
        LLim_vMaxAWD = LLim_vSpdLimMax_C;
        SrvB_PutBit(LLim_stMaxActvAWD,LLIM_AWDSPEEDLIMACTIVE_BP,FALSE);
    }

    /* Maximum engine speed limitation due to AWD ECU */
    if(SrvB_GetBit(sttrqLim,LLIM_STTRQLIM_AWD) == TRUE)
    {
        /* When there is no limitation request from lvl ecu */
        nMaxAWD1 = LLim_nMaxAWD1_C;
    }
    else
    {
        /* When there is no limitation request from lvl ecu */
        nMaxAWD1 = ENG_N_MAX;
    }
/*--------------------------------------------------------------------------------------------------
 *
 * speed limitation by LvlECU
 *
 *--------------------------------------------------------------------------------------------------
 */

    /* if LvlECU message has TO, checksum or message counter errror */
    if( !DSM_GetDscPermission(FId_LLim_LvlECU) )
    {
        stLvlECUErr = TRUE;
    }
    else /* No LvlECU message error */
    {
        /* Healing of LvlECU message error allowed */
        if( LLim_swtLvlECURls_C != FALSE )
        {
            stLvlECUErr = FALSE;
        }
    }

    /* if vehicle speed is defect or LvlECU message has TO, checksum or message counter errror */
    if( !DSM_GetDscPermission(FId_LLim_VehV) || (stLvlECUErr != FALSE) )
    {
        stDfc2 = TRUE ;
    }
    else
    {
        /* no errors in LvlECU-message and vehicle speed is ok */
        stDfc2 = FALSE ;
    }

    /* if Filtered value of accelerator pedal position is below LLim_rFltMin_C */
    if( APP_r < LLim_rFltMin_C )
    {
        /* Is timer running ? */
        if( !SrvB_TestSWTmrS16(&tmrAPP) )
        {
             /* is limit reached ? */
             if(SrvB_DiffSWTmrS16(&tmrAPP) >= LLim_tiAPPMin_C)
             {
                  /* stop timer and set FlipFlop */
                  SrvB_StopSWTmrS16(&tmrAPP);
                  stAPPFFSet = TRUE ;
             }
        }
        /* timer not running */
        else
        {
            SrvB_StartSWTmrS16(&tmrAPP);
        }
    }

    /* Filtered value of accelerator pedal position is above LLim_rFltMin_C */
    else
    {
        stAPPFFSet = FALSE ;
        SrvB_StopSWTmrS16(&tmrAPP);
    }

    /* Switch for accelerator pedal limit inactive(bit 0  Normal) is  SET */
    if(SrvB_GetBit(LLim_swtNoAPPLim_C,LLIM_APPSWTZERO_BP)!= FALSE )
    {
        /* Set the APP limitation status */
        stAPPSet = TRUE;
        /* SET switch status of "accelerator pedal limitation inactive" */
        stNoAPPLim = TRUE;
    }
    else
    {
        /* Switch for accelerator pedal limit inactive(bit 1  Veh.Speed) is  SET
        AND Vehicle Speed is below LLim_vLvlECUMax_C - Offset (i.e, LLim_vLvlECUMax_C) */
        /* MISRA RULE 12.4 VIOLATION: - no side effect here because SrvB_Sub16 value is not assigned */
        if( (SrvB_GetBit(LLim_swtNoAPPLim_C,LLIM_APPSWTONE_BP) != FALSE )
            && (VehV_v < SrvB_Sub16(LLim_vLvlECUMax_C,LLim_vLvlECUOfs_C))
          )
        {
            /* Set the APP limitation status */
            stAPPSet = TRUE;
            /* SET switch status of "accelerator pedal limitation inactive" */
            stNoAPPLim = TRUE;
        }
        else
        {
            /* Copy the status of APP Flip-Flop */
            stAPPSet = stAPPFFSet;
            /* RESET switch status of "accelerator pedal limitation inactive" */
            stNoAPPLim = FALSE;
        }
    }
    /* if actual vehicle speed below LLim_vLvlECUMaxActv_C
       and enable switch for High speed Limitaion by LvlECU
       and demand for high speed limitation from LvlECU
       and no errors in LvlECU-message and vehicle speed is ok
       and no errors in CAN-Matrix Application                     */
    if(    (VehV_v < LLim_vLvlECUMaxActv_C)
        && (LLim_swtEnaLvlECU_C != FALSE)
        && ( (SrvB_GetBit(Lvl_st,LLIM_LIMREQONE_BP) )!= FALSE)
        && (stDfc2 == FALSE)
      )
    {
        /* report that conditions for high speed for LvlECU limitation are not fulfilled */
        SrvB_PutBit(LLim_stMaxActvLvlECU, LLIM_ST_VLIMIMPOSSIBLE_BP, TRUE);

        /* if LvlECU requires high speed limitation and conditions are fulfilled set flipflop */
        if( (SrvB_GetBit(Lvl_st,LLIM_LIMREQZERO_BP) )!= FALSE)
        {
            stLvlECUSet = TRUE ;
            stLvlECURes = FALSE ;
        }
    }

    /* no high speed limitation */
    else
    {
        /* report that conditions for high speed for LvlECU limitation are not fulfilled */
        SrvB_PutBit(LLim_stMaxActvLvlECU, LLIM_ST_VLIMIMPOSSIBLE_BP, FALSE);
    }

    /* no demand from LvlECU -> reset FlipFlop */
    /* if no errors in LvlECU-message and vehicle speed is ok
       and Status related for APP limitation is set*/
    if( (stLvlECUErr == FALSE) && (stAPPSet != FALSE)
        && ((SrvB_GetBit(Lvl_st,LLIM_LIMREQZERO_BP)) == FALSE) )
    {
        stLvlECURes = TRUE ;
        stLvlECUSet = FALSE ;
    }

    if( stLvlECUSet != FALSE )
    {
        stvMaxActiveLvlECU = TRUE ;
    }

    else
    {
        if( stLvlECURes != FALSE )
        {
            stvMaxActiveLvlECU = FALSE ;
        }

    }
    /* FlipFlop is set */
    if( stvMaxActiveLvlECU != FALSE )
    {
        /* report that high speed limitation by LvlECU is activated */
        SrvB_PutBit(LLim_stMaxActvLvlECU,
                    LLIM_ST_VLIM_BP,
                    TRUE) ;

        /* limited vehicle speed is LLim_vLvlECUMax_C */
        LLim_vMaxLvlECU = LLim_vLvlECUMax_C ;

        if( !DSM_GetDscPermission(FId_LLim_VehV) )
        {
            /* if FlipFlop is set and vehicle speed is not ok */
            SrvB_PutBit(sttrqLim, LLIM_STTRQLIM_LVLECU, TRUE);
            /* the curve output gives the torque for limitation */
            trqLvl = SrvX_IpoCurveS16(Epm_nEng,
                                      LLim_trqNIVEAULim_CUR
                                      );

        }
        else
        {
            SrvB_PutBit(sttrqLim, LLIM_STTRQLIM_LVLECU, FALSE);
        }

    }
    else
    {
        SrvB_PutBit(sttrqLim, LLIM_STTRQLIM_LVLECU, FALSE);
        LLim_vMaxLvlECU = LLim_vSpdLimMax_C ;
        /* report that high speed limitation by LvlECU is deactivated */
        SrvB_PutBit(LLim_stMaxActvLvlECU,
                  LLIM_ST_VLIM_BP,
                  FALSE) ;
    }

    /* Maximum engine speed limitation of Lvl ECU */
    if(SrvB_GetBit(sttrqLim,LLIM_STTRQLIM_LVLECU) == TRUE)
    {
        nMaxLvlECU = LLim_nMaxLvlECU_C;
    }
    else
    {
        nMaxLvlECU = ENG_N_MAX;
    }
/*--------------------------------------------------------------------------------------------------
 *
 * speed limitation by legal highspeed limitation.
 *
 *--------------------------------------------------------------------------------------------------
 */
    /*check for the legal speed limitation error*/
#if (LLIM_SPDLIM_SY && LLIM_SPDLIMEEP_SY)
    stTrqGesErr = ( (LLim_stGesHGBActv) && (LLim_swtGesErr_C != FALSE) && (!DSM_GetDscPermission(FId_LLim_VehV)) );

    if(stTrqGesErr!=FALSE)
    {
        /* the curve output gives the torque for limitation */
        trqGes = SrvX_IpoCurveS16(Epm_nEng,
                                  LLim_trqGesLim_CUR
                                  );
    }
#endif

#if (LLIM_SPDLIM_SY)
    if(LLim_stRevLimErrFrz != 0)
    {
        trqRevLim = LLim_trqRevLimFrz;
    }
    if(LLim_stTrqLimSTSErrFrz != 0)
    {
        trqSTS = LLim_trqMaxFrzSTS;
    }
#endif
    /* Maximum engine speed limitation LLim_nMax */
    LLim_nMax = SrvB_Min(nMaxAWD1,nMaxLvlECU);

    /* Calculation of maximum torque limitation */
    tmp_trqMax = SrvB_Min(trqAWD, trqLvl);
    tmp_trqMax = SrvB_Min(trqGes, tmp_trqMax);
#if (LLIM_SPDLIM_SY)
    tmp_trqMax = SrvB_Min(trqRevLim, tmp_trqMax);
    tmp_trqMax = SrvB_Min(trqSTS, tmp_trqMax);
#endif
    /* Maximum torque limitation */
    LLim_trqMax = tmp_trqMax;
    /*status of Setting the flipflop on AWD status  for  high speed limitation */
    LLim_stAWDSet_mp =  stAWDANDSet;
    /*status of Resetting the flipflop on AWD Status for  high speed limitation */
    LLim_stAWDRes_mp =  stAWDANDRes;
    /*status of AWD message error and vehicle speed error*/
    LLim_stAWDFId_mp =  stDfc1;
    /*status of LvlECU message */
    LLim_stLvlECUErr_mp = stLvlECUErr;
    /*status of Setting the flipflop on LvlECU status  for  high speed limitation */
    LLim_stLvlECUSet_mp = stLvlECUSet;
    /*status of Resetting the flipflop on LvlECU Status for  high speed limitation */
    LLim_stLvlECURes_mp = stLvlECURes;
    /*status of the timer which sets the flipflop*/
    LLim_stAPPFFSet_mp = stAPPFFSet;
    /*status of "accelerator pedal limitation inactive"*/
    LLim_stNoAPPLim_mp= stNoAPPLim;
    /*Status of the trq limtation*/
    LLim_stTrqGesErr = stTrqGesErr;
    /*Status of the trq limtation*/
    LLim_sttrqLim = sttrqLim;
    /*Status of the max speed from the Lvl ecu*/
    LLim_nMaxLvlECU_mp = nMaxLvlECU;
   /*Status of the max speed from the AWD ecu*/
    LLim_nMaxAWD1_mp = nMaxAWD1;
}
