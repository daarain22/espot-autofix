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

#ifndef _COVEH_CALCTRQPRPLIMERR_INL_H
#define _COVEH_CALCTRQPRPLIMERR_INL_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "brk.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
static inline void CoVeh_CalcTrqPrpLimErr_Init_inl(void);
static inline sint32 CoVeh_CalcTrqPrpLimErr_TrqPrpLimErr_inl
                        (sint32 trqLimWhl)__attribute__ ((always_inline));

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
__PRAGMA_USE__coveh__20ms__RAM__s32__START
static  SrvB_SWTmrS16  tmrAccPed;            /* timer for Clutch Plausibility check */
__PRAGMA_USE__coveh__20ms__RAM__s32__END

__PRAGMA_USE__coveh__20ms__RAM__x32__START
static  sint32         trqPrpLimState;            /* propulsion torque limitation */
__PRAGMA_USE__coveh__20ms__RAM__x32__END

__PRAGMA_USE__coveh__20ms__RAM__x16__START
static sint16 dirRmp;
static uint16 stInputs;							/* input conditions of SM */
__PRAGMA_USE__coveh__20ms__RAM__x16__END


__PRAGMA_USE__coveh__20ms__constant__x32__START
/* state machine for panel function */
typedef const enum
{
    CoVeh_State_Init = 0,
    CoVeh_State_Inactive,
    CoVeh_State_PWGInactive,
    CoVeh_State_Braked,
    CoVeh_State_WaitPWG,
    CoVeh_State_ActiveLimit,
    CoVeh_State_Active
} CoVeh_State_t;

/* masks for input conditions */
typedef const enum
{
    CoVeh_Mask_Speed    = 1,
    CoVeh_Mask_PWG      = 2,
    CoVeh_Mask_Brake    = 4,
    CoVeh_Mask_Timer    = 8,
    CoVeh_Mask_Limit    = 16,
    CoVeh_Mask_BrkInVld = 32,
    CoVeh_Mask_TimerRun = 64,
    CoVeh_Mask_Err      = 128,
	CoVeh_Mask_BrkCond	= 256
	
} CoVeh_Mask_t;
__PRAGMA_USE__coveh__20ms__constant__x32__END

__PRAGMA_USE__coveh__20ms__RAM__x8__START
static  uint8          stStatePnl;           /* current state of SM */
static  uint8          stActSafe;            /* limitation switch */
__PRAGMA_USE__coveh__20ms__RAM__x8__END
/*
 *********************************************************************
 * Inline function Init
 *********************************************************************
 */
__PRAGMA_USE__CODE__coveh__LowSpeed__START
static inline void CoVeh_CalcTrqPrpLimErr_Init_inl(void)
{

    /* set Status of torque limitation to no limitation */
    CoVeh_stTrqLimErr = FALSE;

    /* Initialization of the Ramp state */
    trqPrpLimState =  TRQPRPHIGH_MAX;


}
__PRAGMA_USE__CODE__coveh__LowSpeed__END

/**
 ***************************************************************************************************
 * Description :    The following inline function calculates the limitation torque from the Vehicle*
 *              Propulsion. There is one  feature which cause the limitation :                     *
 *              * BrettFunction (Plank Function)                                                   *
 *                                                                                                 *
 *                                                                                                 *
 *                                                                                                 *
 * Input messages : VehMot_rTrqDfftl       Differential TRQ conversion ratio                       *
 *                  CoVM_trqDes            Stability interventions coordinated output              *
 *                  APP_r                  Filtered AccPed demand ratio                            *
 *                  Brk_st                 status of brake (coordinated main & redundant)          *
 *                  VehV_v                 current vehicle                                         *
 *                  PT_stTraType           Transmission variant available in system                *
 *                                                                                                 *
 *                                                                                                 *
 * Output messages: Calculated Propulsion Limitation Torque                                        *
 *                                                                                                 *
 * Remarks        : Custom specific torque limitations                                             *
 *                                                                                                 *
 * Exceptions     :                                                                                *
 *                                                                                                 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__coveh__NormalSpeed__START
static inline sint32 CoVeh_CalcTrqPrpLimErr_TrqPrpLimErr_inl (sint32 trqLimWhl)
{
    /* locals */
    sint32 trqLimSafe;          /* Torque Limitation for panel function */
    sint32 trqPrpLimErrAct;     /* Actual Torque Propulsion Limit */
    sint32 trqPrpLim ;          /* Limitation torque value */
    sint32 trqPrpVal;           /* Propulsion torque value */
    uint8  stSelfhold;          /* torque above limit */
    uint8  stThres;             /* Acc Pedal below limit */
    bool   stErr;               /* Error status */
	bool   stBrkCond;			/* status of brake condition */

    /*************************/
    /* System Error handling */
    /*************************/

    trqPrpVal = SrvB_MulDiv32(CoVM_trqDes, TRANS_R_RES_REV, VehMot_rTrqDfftl);

    /* In case of error stErr = 0 */
    /* In case of no error stErr = 1 */

    stErr     = DSM_GetDscPermission(FId_CoVehTrqLimErr);

    /*  NO error in FId - Limit the propulsion torque with maximum value */
    if( (stErr)  && (trqPrpVal < trqPrpLimState) )
    {
        trqPrpLim = TRQPRPHIGH_MAX;
        trqPrpLimState = trqPrpLim;
    }
    else
    {
        /*Error in FId*/
        if( !(stErr) )
        {
            /*Assign the wheel torque*/
            trqPrpLim = trqLimWhl;
        }
        else
        {
            /* Assign the propulsion torque */
            trqPrpLim = trqPrpVal;
        }

        dirRmp = RAMP_END;
        /* Ramping of the propulsion limitation torque */
        trqPrpLim = SrvX_Ramp(trqPrpLim, &trqPrpLimState, &dirRmp, &CoVeh_dtrqLimRmpSlp, DT);

    }

    /* Error status of the FId */
    CoVeh_stTrqLimErr = !(stErr);
	
    /* calculate torque limit */
	 /* MISRA RULE 12.7 VIOLATION:Left shift operation on signed operand ( Shifting has been done for Multiplication for lesser execution time ) */
	 
	#if (HEVTYP_SY > 0)
	 
	 switch (CoVeh_swtExtdBrkChk_C)
	{
	case 1:
	trqLimSafe = ((sint32)SrvX_IpoMapS16S16(APP_r, Brk_r, CoVeh_trqLimSafeBrkR_MAP))<< TRQPRP_NRM;
	stBrkCond = (Brk_r > CoVeh_rBrk_C);
	break;
	
	case 2:
	trqLimSafe = ((sint32)SrvX_IpoMapS16S16(APP_r, BrkP_p, CoVeh_trqLimSafeBrkP_MAP))<< TRQPRP_NRM;
	stBrkCond = (BrkP_p > CoVeh_pBrk_C);
	break;
	
	default:
	trqLimSafe = ((sint32)SrvX_IpoCurveS16(APP_r, CoVeh_trqLimSafe_CUR)) << TRQPRP_NRM;
	stBrkCond = TRUE;
	break;
	}
	
	#else
	
	trqLimSafe = ((sint32)SrvX_IpoCurveS16(APP_r, CoVeh_trqLimSafe_CUR)) << TRQPRP_NRM;
	stBrkCond = TRUE;
	
	#endif
	
    CoVeh_trqLimSafe_mp = trqLimSafe;

    trqLimSafe = SrvB_MulDiv32(trqLimSafe, TRANS_R_ONE, VehMot_rTrqDfftl);

    /* Limit ? */	
    if ( trqLimSafe < trqPrpVal )
    {
        stSelfhold = 1;
    }
    else
    {
        stSelfhold = 0;
    }

    /* Begin of panel function */
    if (PT_stTraType != TRATYPE_MT_SY)
    {
        /* calculate input conditions for SM */
        /* Clear input states, keep error bit */
        stInputs &= (uint8)CoVeh_Mask_Err;
        /* PWG active ? */
        if (APP_r > CoVeh_rAPP_C)
        {
            stInputs |= CoVeh_Mask_PWG;
            stThres = 0;
        }
        else
        {
            stThres = 1;
        }
        /* Check for Vehicle speed & also for the Fid error */
        if ((VehV_v >= CoVeh_vMax_C) && (DSM_GetDscPermission(FId_CoVehPnlFunc)))
        {
            stInputs |= CoVeh_Mask_Speed;
        }
        /* brake ? */
        if (Brk_st != BRK_ST_1)
        {
            stInputs |= CoVeh_Mask_Brake;
        }
        /* Limit ? */
        if ( trqLimSafe < trqPrpVal )
        {
            stInputs |= CoVeh_Mask_Limit;
        }
        /* PWG timer ? */
        if (!SrvB_TestSWTmrS16(&tmrAccPed))
        {
            stInputs |= CoVeh_Mask_TimerRun;
            if (SrvB_DiffSWTmrS16(&tmrAccPed) > CoVeh_tiAccPedDly_C)
            {
                stInputs |= CoVeh_Mask_Timer;
            }
        }
        /* Check for brake5 msg error and brake pressure validity  */
        if (( DSM_GetDscPermission(FId_CoVehBrkPresMsg) &&
             (Brk_bBrkPresBlwThres == TRUE ))
           )
        {   /* brake pressure is not valid */
            stInputs |= CoVeh_Mask_BrkInVld;
        }
		
		/* Check for brake condition */
		
		if (stBrkCond)
		{
			stInputs |= CoVeh_Mask_BrkCond;
		}

        /* Statemachine */
        switch (stStatePnl)
        {
        case CoVeh_State_Init:          /* init state machine */
            stStatePnl = CoVeh_State_Inactive;
            break;
        case CoVeh_State_Inactive:      /* inactive, waiting for PWG to go to 0 */
            /* PWG below thres ? */
            if ((stInputs & CoVeh_Mask_PWG) == 0)
            {
                stStatePnl = CoVeh_State_PWGInactive;
            }
            break;
        case CoVeh_State_PWGInactive:   /* PWG inactive, waiting for brake */
            /* pwg above thres ? */
            if ((stInputs & CoVeh_Mask_PWG) == CoVeh_Mask_PWG)
            {
                stStatePnl = CoVeh_State_Inactive;
            }
            /* speed below thres , brake pressure not valid && braked */
            else if ((stInputs & (CoVeh_Mask_Speed | CoVeh_Mask_BrkInVld | CoVeh_Mask_Brake | CoVeh_Mask_BrkCond)) ==(CoVeh_Mask_Brake | CoVeh_Mask_BrkCond))
            {
                stStatePnl = CoVeh_State_Braked;
            }
            else
            {
                /*Left blank intentionally*/
            }
            break;
        case CoVeh_State_Braked:       /* Brake pressed, waiting for PWG to become active */
            /* not braked or speed above thres */
            if ((stInputs & (CoVeh_Mask_Speed | CoVeh_Mask_BrkInVld | CoVeh_Mask_Brake | CoVeh_Mask_BrkCond)) != (CoVeh_Mask_Brake | CoVeh_Mask_BrkCond))
            {
                stStatePnl = CoVeh_State_PWGInactive;
            }
            /* pwg above thres */
            else if ((stInputs & CoVeh_Mask_PWG) == CoVeh_Mask_PWG)
            {
                stStatePnl = CoVeh_State_WaitPWG;
                SrvB_StartSWTmrS16(&tmrAccPed);
            }
            else
            {
                /*Left blank intentionally*/
            }

            break;
        case CoVeh_State_WaitPWG:       /* PWG active, waiting delay */
            /* speed above thres or brake pressure not valid or not braked or pwg below thres */
            if ((stInputs & (CoVeh_Mask_Speed | CoVeh_Mask_BrkInVld | CoVeh_Mask_Brake | CoVeh_Mask_PWG | CoVeh_Mask_BrkCond))
                         != (                   CoVeh_Mask_Brake | CoVeh_Mask_PWG | CoVeh_Mask_BrkCond))
            {
                stStatePnl = CoVeh_State_PWGInactive;
                SrvB_StopSWTmrS16(&tmrAccPed);
            }
            /* torque below thres and timer expired */
            else if ((stInputs & (CoVeh_Mask_Limit | CoVeh_Mask_Timer)) == CoVeh_Mask_Timer)
            {
                stStatePnl = CoVeh_State_Active;
                SrvB_StopSWTmrS16(&tmrAccPed);
            }
            /* timer expired */
            else if ((stInputs & CoVeh_Mask_Timer) == CoVeh_Mask_Timer)
            {
                stStatePnl = CoVeh_State_ActiveLimit;
                SrvB_StopSWTmrS16(&tmrAccPed);
                stActSafe = 1;
            }
            else
            {
                /*Left blank intentionally*/
            }

            break;
        case CoVeh_State_ActiveLimit:   /* safety condition, limiting */
            /* speed above thres or not braked */
            if ((stInputs & CoVeh_Mask_Limit) != CoVeh_Mask_Limit)
            {
                if ((stInputs & (CoVeh_Mask_Speed | CoVeh_Mask_BrkInVld | CoVeh_Mask_Brake | CoVeh_Mask_BrkCond))
                     != (CoVeh_Mask_Brake | CoVeh_Mask_BrkCond))
                {
                    stStatePnl = CoVeh_State_Inactive;
                    stActSafe = 0;
                }
            }
            break;
        case CoVeh_State_Active:        /* safety condition, not limiting */
            /* speed above thres , brake pressure not valid or no braked */
            if ((stInputs & (CoVeh_Mask_Speed | CoVeh_Mask_BrkInVld | CoVeh_Mask_Brake | CoVeh_Mask_BrkCond)) != (CoVeh_Mask_Brake | CoVeh_Mask_BrkCond))
            {
                stStatePnl = CoVeh_State_Inactive;
                stActSafe = 0;
            }
            /* torque above limit */
            else if ((stInputs & CoVeh_Mask_Limit) == CoVeh_Mask_Limit)
            {
                stStatePnl = CoVeh_State_ActiveLimit;
                stActSafe = 1;
            }
            else
            {
                /*Left blank intentionally*/
            }

            break;
        default:                        /* default state is Inactive */
            stStatePnl = CoVeh_State_Inactive;
            stInputs |= (uint8)CoVeh_Mask_Err;
            /* Stop timer, if necessary */
            if ((stInputs & CoVeh_Mask_TimerRun) == CoVeh_Mask_TimerRun)
            {
                SrvB_StopSWTmrS16(&tmrAccPed);
            }
            break;
        }
    }
    else
    {
        stThres     = 0;
        stActSafe   = 0;
    }
    /* end of panel function */


    /* calculate limited torque  */
    if ((stActSafe) || (( Brk_st > 0 ) && ( CoVM_trqDes > CoVeh_trqLimBrkMax_C)))
    {

        trqPrpLimErrAct = trqLimSafe;
    }
    else
    {
        trqPrpLimErrAct = TRQPRPHIGH_MAX;
    }

    /* assign and calculated limited torque to the return value */
    trqLimWhl = SrvB_Min(trqPrpLimErrAct , trqPrpLim );

    CoVeh_trqLimSysErr = trqPrpLim;

    /* update the measuring points for the limitation   */
    CoVeh_trqLimConvPrt_mp = trqPrpLimErrAct;

    /* coordinated order to drivetrain */
    /***********************************/


    CoVeh_stActSafe_mp       = stActSafe;
    CoVeh_stState_mp         = stStatePnl;
    CoVeh_stInputs_mp        = stInputs;
    CoVeh_stThres_mp         = stThres;
    CoVeh_stSelfhold_mp      = stSelfhold;


    /* will be assigned to the final message CoVeh_trqPrpLimErr */
    return trqLimWhl;
}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END
#endif /* _COVEH_CALCTRQPRPLIMERR_INL_H */
