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
#include "mfh_dat.h"
#include "bfx.h"
#include "rba_Gtm.h"
#include "rba_Reg.h"
#include "cdshdg_gtmlib.h"
#include "mfps_concy.h"
#include "mfh.h"
#include "mfh_priv.h"
#include "mcu.h"
#include "epm.h"

#ifndef LOCAL_INLINE
#error  "inline makro LOCAL_INLINE not defined"
#endif

#ifndef MFVLV_VAR_SY
#error >>>> 'MFVLV_VAR_SY' undefined!
#endif

#ifndef MFVLV_NVHTYP_SC
#error >>>> 'MFVLV_NVHTYP_SC' undefined!
#endif


#define MFH_PHILIMIT (EPM_PHIMAXMSK)
#define MFH_24BITMASK 0xFFFFFFUL

/* Ressouce table */
static Mfh_ChannelRessources_t Mfh_chanRes[MFH_NUM_MSV][MFH_CHANNEL_PER_MSV];

/* ShadowData contains the control data and will be updated by function call from device driver mfdd */
static volatile Mfh_ControlData_t Mfh_shadowData[MFH_NUM_MSV];

/* data contains the control data and will be updated by HW driver using the shadowData */
static volatile Mfh_ControlData_t Mfh_data[MFH_NUM_MSV];

/* bit coded problems that were found during operation */
static uint32 Mfh_exceptions;

/* Return value from BSW initialization */
static Std_ReturnType Mfh_initReturnValue;

static volatile uint8 Mfh_bStateMachineExecution[MFH_NUM_MSV];
static volatile uint8 Mfh_bStopping[MFH_NUM_MSV];

#if(SY_HDRFREQ==2)
static volatile uint8 Mfh_newDelSetup[MFH_NUM_MSV];
#endif

static uint32 mfh_counterStateMachineExecution;

static void Mfh_updateChlData(uint8 chl);
#if ( (MFVLV_NVHTYP_SC!=3) && (SY_HDRFREQ!=2) )
static void Mfh_updateAngles(uint8 chl);
#endif
static void Mfh_setupNextCntrl(uint8 chl);
static void Mfh_setupNextPreInt(uint8 chl);
static void Mfh_stateMachine(uint8 chl, uint8 mcschl);
static void Mfh_ISR_StateLine(uint8 chl, uint8 mcschl);
static void Mfh_McsRestrtChlPart(uint8 chl, uint8 mcs_chl);
static void Mfh_do_staticInit(void);
LOCAL_INLINE void Mfh_McsRestrtChl(uint8 chl);
LOCAL_INLINE void Mfh_updateChannelPreInt(uint8 chl, uint32 level, uint32 angleStart);
LOCAL_INLINE void Mfh_updateChannel(uint8 chl, uint32 currentTime, uint32 timeStart, uint32 timeSwitch, uint32 angleEnd);
LOCAL_INLINE void Mfh_updateChannelRecur(uint8 chl, enum Mfh_NVH_e nvhMode, uint32 currentTime, uint32 timeStart,
        uint32 timeSwitch0, uint32 timeSwitch1, uint32 angleEnd, uint32 deltaTimePhase3,
        #if ( MFVLV_NVHTYP_SC== 4) &&  (MFVLV_VAR_SY == 22)
        uint32 declAngleStart, uint32 declAngleEnd,
        #endif
uint32 angleEndPhase3);
LOCAL_INLINE void Mfh_updateChannelFrstPlse(uint8 chl, uint32 currentTime, uint32 angleEnd);
LOCAL_INLINE void Mfh_updateChannelTime(uint8 chl, uint32 currentTime, uint32 timeStart, uint32 timeSwitch,
        uint32 timeEnd);
LOCAL_INLINE void MfH_ChlAcknMCSIR(const uint8 chl, const uint8 mcs);
LOCAL_INLINE uint32 Mfh_tim2Ang(uint32 time);
LOCAL_INLINE uint32 Mfh_ang2Tim(uint32 angle);


/***********************************************************************************************
 *            BEGIN inline functions
 ***********************************************************************************************/

/*  Conversion time (ticks) to angle (ticks) */
LOCAL_INLINE uint32 Mfh_tim2Ang(uint32 time)
{
    uint32 angle;
	uint32 tiIncPerAvrg;

	tiIncPerAvrg = (uint32)EpmHCrS_tiIncPerAvrg;
	if(tiIncPerAvrg>0)
	{
		angle = ((EPMSRV_CNVINC2AG(1u)) * time) / tiIncPerAvrg;
	}
	else
	{
		/* This can not happen since this function is only called when the EPM is synchronized */
		angle = 1;
	}
    return angle;
}

/*  Conversion angle (ticks) to time (ticks)*/
LOCAL_INLINE uint32 Mfh_ang2Tim(uint32 angle)
{
    uint32 time;
    time = ((uint32) (EpmHCrS_tiIncPerAvrg) * angle) / (EPMSRV_CNVINC2AG(1u));
    return time;
}


/* Update of sequences for MCS program: current controlled */
LOCAL_INLINE void Mfh_updateChannel(uint8 chl,
        uint32 currentTime, uint32 timeStart, uint32 timeSwitch, uint32 angleEnd)
{
    /* start pin */
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[0] = MFH_START_TI_BEGIN_0(timeStart);
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[1] = MFH_START_TI_BEGIN_1;

    /* wait until tvzmsv is over */
	Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[2] = MFH_STATE_TI_START_SWITCH_0(timeSwitch);
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[3] = MFH_STATE_TI_START_SWITCH_1;

    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[4] = MFH_START_AG_END_0;
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[5] = MFH_START_AG_END_1(angleEnd);

    /* state pin */
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[0] = MFH_STATE_AG_BEGIN_0(currentTime);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[1] = MFH_STATE_AG_BEGIN_1;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[2] = MFH_STATE_TI_SWITCH_0(timeSwitch);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[3] = MFH_STATE_TI_SWITCH_1;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[4] = MFH_STATE_AG_END_0;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[5] = MFH_STATE_AG_END_1(angleEnd);
}

/* Update of sequences for MCS program: First impulse */
LOCAL_INLINE void Mfh_updateChannelFrstPlse(uint8 chl,
        uint32 currentTime, uint32 angleEnd)
{
    /* start pin */
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[0] = MFH_START_TI_BEGIN_0(currentTime);
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[1] = MFH_START_TI_BEGIN_1;
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[2] = MFH_START_AG_END_0;
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[3] = MFH_START_AG_END_1(angleEnd);

    /* state pin */
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[0] = MFH_STATE_TI_SWITCH_0(currentTime);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[1] = MFH_STATE_TI_SWITCH_1;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[2] = MFH_STATE_AG_END_0;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[3] = MFH_STATE_AG_END_1(angleEnd);
}

/* Update of sequences for MCS program: Recur mode */
LOCAL_INLINE void Mfh_updateChannelRecur(uint8 chl,
        enum Mfh_NVH_e nvhMode, uint32 currentTime, uint32 timeStart, uint32 timeSwitch0, uint32 timeSwitch1,
        uint32 angleEnd, uint32 deltaTimePhase3,
        #if ( MFVLV_NVHTYP_SC== 4) &&  (MFVLV_VAR_SY == 22)
        uint32 declAngleStart, uint32 declAngleEnd,
        #endif
        uint32 angleEndPhase3)
{
#if ( MFVLV_NVHTYP_SC!=2 )
    PARAM_UNUSED(deltaTimePhase3);
#endif
#if ( MFVLV_NVHTYP_SC!=3 )
    PARAM_UNUSED(angleEndPhase3);
#endif
    /* start pin */
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[0] = MFH_START_RECAP_BEGIN_0(timeStart);
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[1] = MFH_START_RECAP_BEGIN_1;

    /* state pin */
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[0] = MFH_STATE_RECAP_BEGIN_0(currentTime);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[1] = MFH_STATE_RECAP_BEGIN_1;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[2] = MFH_STATE_RECAP_SWITCH_0_0(timeSwitch0);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[3] = MFH_STATE_RECAP_SWITCH_0_1;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[4] = MFH_STATE_RECAP_SWITCH_1_0(timeSwitch1);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[5] = MFH_STATE_RECAP_SWITCH_1_1;

    if (nvhMode == MFH_NVHRECUR)
    {
        /* No CSS, no deceleration impulse --> stop pulse */
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[2] = MFH_START_RECAP_ANGLEEND_0;
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[3] = MFH_START_RECAP_ANGLEEND_1(angleEnd);

        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[6] = MFH_STATE_RECAP_ANGLEEND_0;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[7] = MFH_STATE_RECAP_ANGLEEND_1(angleEnd);
    }
    else
    {
#if ( MFVLV_NVHTYP_SC==2 )
        /* deceleration impulse --> switch PWM phase */
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[2] = MFH_START_RECAP_SWITCH_0;
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[3] = MFH_START_RECAP_SWITCH_1(angleEnd);
        /* Deceleration impulse */
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[4] = MFH_START_RECAP_END_0(deltaTimePhase3);
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[5] = MFH_START_RECAP_END_1;

        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[6] = MFH_STATE_RECAP_SWITCH_2_TIME_0(MFH_MIN_DELIVERY_TIME);
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[7] = MFH_STATE_RECAP_SWITCH_2_TIME_1;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[8] = MFH_STATE_RECAP_SWITCH_2_ANGLE_0;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[9] = MFH_STATE_RECAP_SWITCH_2_ANGLE_1(angleEnd);
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[10] = MFH_STATE_RECAP_END_0(deltaTimePhase3);
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[11] = MFH_STATE_RECAP_END_1;
#elif ( MFVLV_NVHTYP_SC==3 )
        /* CSS */
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[2] = MFH_START_RECAP_SWITCH_0;
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[3] = MFH_START_RECAP_SWITCH_1(angleEnd);
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[4] = MFH_START_RECAP_ANGLEEND_0;
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[5] = MFH_START_RECAP_ANGLEEND_1(angleEndPhase3);

        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[6] = MFH_STATE_RECAP_SWITCH_2_TIME_0(MFH_MIN_DELIVERY_TIME);
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[7] = MFH_STATE_RECAP_SWITCH_2_TIME_1;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[8] = MFH_STATE_RECAP_SWITCH_2_ANGLE_0;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[9] = MFH_STATE_RECAP_SWITCH_2_ANGLE_1(angleEnd);
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[10] = MFH_STATE_RECAP_ANGLEEND_0;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[11] = MFH_STATE_RECAP_ANGLEEND_1(angleEndPhase3);
#elif (MFVLV_NVHTYP_SC==4  && MFVLV_VAR_SY == 22)
        /* DENSO - Angle Based Deceleration Pulse*/
        /* Deceleration impulse */
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[2] = MFH_START_RECAP_DECL_ANGLEEND_0;
        Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[3] = MFH_START_RECAP_DECL_ANGLEEND_1(declAngleEnd);

        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[6] = MFH_STATE_RECAP_SWITCH_2_TIME_0(MFH_MIN_DELIVERY_TIME);
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[7] = MFH_STATE_RECAP_SWITCH_2_TIME_1;

        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[8] = MFH_STATE_RECAP_SWITCH_2_ANGLE_0;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[9] = MFH_STATE_RECAP_SWITCH_2_ANGLE_1(angleEnd);

        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[10] = MFH_STATE_RECAP_DECL_START_0;
        Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[11] = MFH_STATE_RECAP_DECL_START_1(declAngleStart);
#endif
    }
}

/* Update of sequences for MCS program: PreInterrupt */
LOCAL_INLINE void Mfh_updateChannelPreInt(uint8 chl,
        uint32 level, uint32 angleStart)
{
    /* start pin */
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[0] = MFH_START_PRE_AG_0;
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[1] = MFH_START_PRE_AG_1(angleStart);

    /* state pin */
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[0] = MFH_STATE_PRE_AG_0(level);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[1] = MFH_STATE_PRE_AG_1(angleStart);

}

/* Update of sequences for MCS program: Time based controll */
LOCAL_INLINE void Mfh_updateChannelTime(uint8 chl,
        uint32 currentTime, uint32 timeStart, uint32 timeSwitch, uint32 timeEnd)
{
    /* start pin */
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[0] = MFH_START_TI_BEGIN_0(timeStart);
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[1] = MFH_START_TI_BEGIN_1;
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[2] = MFH_START_TI_END_0(timeEnd);
    Mfh_chanRes[chl][MFH_MCS_START].sequencep->sequences[3] = MFH_START_TI_END_1;

    /* state pin */
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[0] = MFH_STATE_TI_BEGIN_0(currentTime);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[1] = MFH_STATE_TI_BEGIN_1;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[2] = MFH_STATE_TI_SWITCH_0(timeSwitch);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[3] = MFH_STATE_TI_SWITCH_1;
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[4] = MFH_STATE_TI_END_0(timeEnd);
    Mfh_chanRes[chl][MFH_MCS_STATE].sequencep->sequences[5] = MFH_STATE_TI_END_1;
}

/***********************************************************************************************
 *          END inline functions
 ***********************************************************************************************/


#if(MFVLV_VAR_SY == 22)
/**************************************************************************************************/
/* Initialisation of variables for a synchronisation loss for Mass Flow Valve Hardware Driver     */
/**************************************************************************************************/
void MfH_resetPulseCounters(uint8 chl)   /* called from mfdd_proc_inisyn */
{
    /*Initialisation of variables */
     Mfh_data[chl].startPullinCtr = 0;
     Mfh_data[chl].pulseendCtr    = 0;
}
#endif


/********************************************************************************************
 * Mfh_stateMachine(uint8 chl, uint8 mcschl)
 * chl:    number of MSV
 * mcschl: number of control line to DGDI-S
 ********************************************************************************************/
static void Mfh_stateMachine(uint8 chl, uint8 mcschl)
{
    boolean Mfh_resetDriver;

    /* Information that the state machine is running */
    Mfh_bStateMachineExecution[chl] = TRUE;

    Mfh_resetDriver = FALSE;
    Mfh_data[chl].stateOld = Mfh_data[chl].state;

    switch (Mfh_data[chl].state)
    {
        case MFH_ST_IDLE:
        {
            break;
        }

        case MFH_ST_PREANGLE:
        {
            /* Check if the interrupt is from the correct MCS channel */
            if (mcschl == MFH_MCS_START)
            {
                if( Mfh_data[chl].bActive )
                {
                    /* Setup the next control pulse */
                    Mfh_setupNextCntrl(chl);
                    /* Next state: End of Control */
                    Mfh_data[chl].state = MFH_ST_ENDOFCONTROL;
                }
            }
            else
            {
                Bfx_SetBit_u32u8(&Mfh_exceptions, MFH_BITPOS_PREANGLE);
                Mfh_resetDriver = TRUE;
            }
            break;
        }

        case MFH_ST_ENDOFCONTROL:
        {

            /* Check if the interrupt is from the correct MCS channel */
            if (mcschl == MFH_MCS_START)
            {
                if( Mfh_data[chl].bActive )
                {
                    /* Channel counter increment */
                    Mfh_CntChl[chl]++;
#if (SY_HDRFREQ==2)
                    if( !Mfh_newDelSetup[chl] || Mfh_data[chl].start_while_leadsetup)
                    {   /* no new sequence waiting for beeing setup */
                        mfh_cntSyncSetup[chl]++;
						Mfh_data[chl].start_while_leadsetup = FALSE;
                        /* sequence finshed */
						Mfh_data[chl].state = MFH_ST_IDLE;
                    }
                    else
#endif
                    {
#if (SY_HDRFREQ==2)
                        /* set flag: no new sequence is waiting for beeing setup */
                        Mfh_newDelSetup[chl] = FALSE;
                        mfh_cntSelfSetup[chl]++;
#endif
						/* Setup PreAngle */
						Mfh_setupNextPreInt(chl);
						/* Next state: PreAngle */
						Mfh_data[chl].state = MFH_ST_PREANGLE;
                    }
                }
            }
            else
            {
                Bfx_SetBit_u32u8(&Mfh_exceptions, MFH_BITPOS_ENDOFCONTROL);
                Mfh_resetDriver = TRUE;
            }
            break;
        }

        case MFH_ST_TIMEBASED:
        {
            /* Check if the interrupt is from the correct MCS channel */
            if (mcschl == MFH_MCS_START)
            {
                /* Interrupt of time based mode: go to state IDLE */
                Mfh_data[chl].state = MFH_ST_IDLE;
            }
            else
            {
                Bfx_SetBit_u32u8(&Mfh_exceptions, MFH_BITPOS_TIMEBASED);
                Mfh_resetDriver = TRUE;
            }
            break;
        }

        default:
        {
            Mfh_resetDriver = TRUE;
            break;
        }
    }
    if (Mfh_resetDriver)
    {
        mfdd_resetRequestAsync();
    }
    Mfh_bStateMachineExecution[chl] = FALSE;
}

static void Mfh_ISR_StateLine(uint8 chl, uint8 mcschl)
{
#if ( (MFVLV_NVHTYP_SC==2) && (SY_HDRFREQ != 2) )
    /* Check if the interrupt is from the correct MCS channel */
    if (mcschl == MFH_MCS_STATE)
    {
        /* send the synchronous SPI data for NVH control */
        MfVPs_sendSyncParameter(chl);
    }
    else
    {
        Bfx_SetBit_u32u8(&Mfh_exceptions, MFH_BITPOS_SENDSPIDATA);
    }
#else
    PARAM_UNUSED( chl );
    PARAM_UNUSED( mcschl );
    /* Nothing to do for MFVLV_NVHTYP_SC!=2 */
#endif
}

/* Update of data for current controlled mode (shadow date). Called by MfDD */
void Mfh_setDataCurrentControlled(uint8 chl, uint16 pumpTDCs[MFH_NUM_MSV][MFH_MAX_CAMNMSV], uint32 timeFirstImpulse,
        uint32 deliveryAngle, sint32 endAngleRelTDC)
{
    if (chl < MFH_NUM_MSV)
    {
        sint32 numLobe;
        uint32 tvzmsv_plus_prerun, dwmsvd_calc, endAngleRelTDC_u;

        /* Limitation of first impulse time */
        tvzmsv_plus_prerun = (timeFirstImpulse > MFH_MIN_TVZMSV) ? timeFirstImpulse : MFH_MIN_TVZMSV;
        /* PreRun time from DGDI-S is added */
        tvzmsv_plus_prerun += MFH_TI_PRERUN;

        /* Limitation of data */
        endAngleRelTDC_u = (endAngleRelTDC > 0) ? (uint32) endAngleRelTDC : 0u;
        dwmsvd_calc = (deliveryAngle >= endAngleRelTDC_u) ? deliveryAngle : endAngleRelTDC_u;
        for (numLobe = 0; numLobe < mfh_numCamReal; numLobe++)
        {
            Mfh_shadowData[chl].pumpTDCs[numLobe] = pumpTDCs[chl][numLobe];
        }
        /* Begin of critical section - function is called from 10ms task, data is also read from interrupt */
        RBA_BSWSRV_GET_LOCK_COMMON();

        Mfh_shadowData[chl].timeFirstImpulse = tvzmsv_plus_prerun;
        Mfh_shadowData[chl].timeOpen = tvzmsv_plus_prerun;
        Mfh_shadowData[chl].deliveryAngle = dwmsvd_calc;
        Mfh_shadowData[chl].endAngleRelTDC = endAngleRelTDC;
        Mfh_shadowData[chl].controllState = MFH_CURRENTCONTR;

        /* End of critical section */
        RBA_BSWSRV_RELEASE_LOCK_COMMON();
#if (SY_HDRFREQ==2)
        Mfh_newDelSetup[chl] = TRUE;
        Mfh_startChannel(chl);
#endif
    }
    else
    {
        Bfx_SetBit_u32u8(&Mfh_exceptions, MFH_BITPOS_DATAOUTOFBOUND);
    }
}

/* Update of data for current ReCur mode (shadow date). Called by MfDD */
void Mfh_setDataRecur(uint8 chl, uint16 pumpTDCs[MFH_NUM_MSV][MFH_MAX_CAMNMSV], enum Mfh_NVH_e nvhMode,
        uint32 timeFirstImpulse, uint32 timeOpen, uint32 timePhase1,
#if (MFVLV_NVHTYP_SC==2)
        uint32 timePhase3,
#endif
#if (MFVLV_NVHTYP_SC==3)
        sint32 endAnglePhase3, sint32 endAnglePhase3b,
#endif
#if((MFVLV_VAR_SY == 22) && ( MFVLV_NVHTYP_SC == 4 ))
 uint32 startangle_decl, uint32 endAngle_decl,
#endif
        uint32 deliveryAngle, sint32 endAngleRelTDC)
{
    if (chl < MFH_NUM_MSV)
    {
        uint32 numLobe;
        uint32 timeOpenLimited, tvzmsvLimited, timePhase1Limited;
        uint32 preRunTime;

        preRunTime = MFH_TI_PRERUN;

        /* Limitation of data */
        tvzmsvLimited = (timeFirstImpulse > MFH_MIN_TVZMSV) ? timeFirstImpulse : MFH_MIN_TVZMSV;
        timeOpenLimited = (tvzmsvLimited > timeOpen) ? tvzmsvLimited : timeOpen;
        timePhase1Limited = (timePhase1 < MFH_MIN_TIMEPHASE1) ? MFH_MIN_TIMEPHASE1 : timePhase1;
        for (numLobe = 0; numLobe < mfh_numCamReal; numLobe++)
        {
            Mfh_shadowData[chl].pumpTDCs[numLobe] = pumpTDCs[chl][numLobe];
        }
            /* Begin of critical section - function is called from 10ms task, data is also read from interrupt */
       RBA_BSWSRV_GET_LOCK_COMMON();

       Mfh_shadowData[chl].timeFirstImpulse = tvzmsvLimited + preRunTime;
       Mfh_shadowData[chl].timeOpen = timeOpenLimited + preRunTime;
       Mfh_shadowData[chl].timePhase1 = timePhase1Limited;
       Mfh_shadowData[chl].endAngleRelTDC = endAngleRelTDC;
       /* add PWM period because output of DGDI-S can be up to one period longer
            * -> end of control is given out till full PWM period is finished */
#if (MFVLV_NVHTYP_SC==2)
       Mfh_shadowData[chl].timePhase3 = timePhase3 + MFH_PWM_PERIOD ;
#endif
#if (MFVLV_NVHTYP_SC==3)
       Mfh_shadowData[chl].endAnglePhase3[0] = endAnglePhase3;
       Mfh_shadowData[chl].endAnglePhase3[1] = endAnglePhase3b;
#endif
       Mfh_shadowData[chl].deliveryAngle = deliveryAngle;
       Mfh_shadowData[chl].controllState = nvhMode;

        #if((MFVLV_VAR_SY == 22) && ( MFVLV_NVHTYP_SC == 4 ))
        Mfh_shadowData[chl].startangle_decl = startangle_decl;
        Mfh_shadowData[chl].endAngle_decl = endAngle_decl;
        #endif

       /* End of critical section */
       RBA_BSWSRV_RELEASE_LOCK_COMMON();
#if (SY_HDRFREQ==2)
       Mfh_newDelSetup[chl] = TRUE;
       Mfh_startChannel(chl);
#endif
    }
    else
    {
        Bfx_SetBit_u32u8(&Mfh_exceptions, MFH_BITPOS_DATAOUTOFBOUND);
    }
}

/* Start one time based controll */
void Mfh_startChannelTime(uint8 chl, uint32 timeFirstImpulse, uint32 contrTime)
{
    uint32 currentTime, timeStart, timeSwitch, timeEnd;

    /* Time based mode is only allowed to be entered from IDLE mode */
    if (Mfh_data[chl].state == MFH_ST_IDLE)
    {
        Mfh_data[chl].state = MFH_ST_TIMEBASED;

        currentTime = MfH_TBU_CH0_BASE;
        timeStart = currentTime + MFH_MIN_STATE_START_DELAY;
        timeSwitch = timeStart + timeFirstImpulse + MFH_TI_PRERUN;
        timeEnd = timeSwitch + contrTime;

        /* Write MCS channel data */
        Mfh_updateChannelTime(chl, currentTime, timeStart, timeSwitch, timeEnd);
        /* Start MCS channel */
        Mfh_McsRestrtChl(chl);
    }
}

/* Start angle based controll */
void Mfh_startChannel(uint8 chl)
{
    uint32 numLobe, deltaTDC, angleTDC;
    uint32 currentAngle, openAngle;
    uint32 minDeltaTDC, minDeltaTDCCounter;

    /* Start with maximum value to TDC = 720 deg */
    minDeltaTDC = 0x8000;
    minDeltaTDCCounter = 0;

    mfh_startCnt[chl]++;
	
	Mfh_updateChlData(chl);
#if (SY_HDRFREQ==2)
    /* if pulse sequence is still running skip restart
       in that case the new sequence is startet at the end of the running sequence */
    if( (Mfh_data[chl].state == MFH_ST_IDLE) || (Mfh_data[chl].state == MFH_ST_TIMEBASED) )
    {
        /* flag: setup of new sequence finished */
        Mfh_newDelSetup[chl]       = FALSE;
#endif
    
#if ( (MFVLV_NVHTYP_SC==2) && (SY_HDRFREQ != 2) )
		if (Mfh_data[chl].controllState != MFH_CURRENTCONTR)
		{
			MfVPs_sendSyncParameter(chl);
		}
#endif
		currentAngle = EpmHCrS_GetAngleCnt;

		openAngle = Mfh_tim2Ang(Mfh_data[chl].timeOpen);

		/* calculate the number of the nearest pump TDC */
		for (numLobe = 0; numLobe < mfh_numCamReal; numLobe++)
		{
#if (SY_HDRFREQ==2)
			angleTDC = MfDD_CnvCamsftAg2CrksftAg(chl, Mfh_data[chl].pumpTDCs[numLobe]);
#else
			angleTDC = (uint32)EpmHCrS_CnvAgCor((sint32)Mfh_data[chl].pumpTDCs[numLobe], MFH_PHILIMIT);
#endif
			/* distance from pump TDC to current position */
			deltaTDC = (angleTDC - currentAngle) & EPMHCRS_AGCNT_MAX;
			/* Start at nearest period for which the MSV can be opened before the TDC */
			if ((minDeltaTDC > deltaTDC) && (deltaTDC > (MFH_MIN_DELIVERY_ANGLE + openAngle)))
			{
				minDeltaTDC = deltaTDC;
				minDeltaTDCCounter = numLobe;
			}
		}

		Mfh_data[chl].chanCounter = (uint8) minDeltaTDCCounter;
		Mfh_data[chl].bActive = TRUE;

		Mfh_data[chl].stateOld = Mfh_data[chl].state;

		/* Erstimpulsverlaengerung */
		if (Mfh_data[chl].stateOld == MFH_ST_TIMEBASED)
		{
			/* From time based mode: enter end of control directly */
			Mfh_data[chl].state = MFH_ST_ENDOFCONTROL;
			Mfh_setupNextCntrl(chl);
		}
		else
		{
			/* Start with PreAngle */
			Mfh_data[chl].state = MFH_ST_PREANGLE;
			Mfh_setupNextPreInt(chl);
		}
#if (SY_HDRFREQ==2)
    } else if( Mfh_data[chl].state == MFH_ST_PREANGLE )
	{
		/* Lead interrupt was set up when camshaft synchronous task was running */
		Mfh_data[chl].start_while_leadsetup = TRUE;
	}
	else
	{
	}
#endif
}


/* Stop channel: If a controll is running stop this control */
void Mfh_stopChannelHard(uint8 chl)
{
    CdShdg_GTMLib_InitAtom_t InitAtomData;
    uint8 ATOMNo, ATOMCh, MCSNo, MCSCh, mcschl;
    uint8 mfh_bDoStop = FALSE;
    mfh_stopHardCnt[chl]++;

    /* Assure that the hardware is not reset in parallel */
    RBA_BSWSRV_GET_LOCK_COMMON();
    if( !Mfh_bStopping[chl] )
    {
        /* Information for parallel call that the stop function is running */
        Mfh_bStopping[chl] = TRUE;
        /* Information for current call that the stop functionality has to be calculated*/
        mfh_bDoStop = TRUE;
    }
    RBA_BSWSRV_RELEASE_LOCK_COMMON();

    /* If the bit is not set the function is running on another priority or core at the same time.
     * Then nothing has to be done because the other call will stop the hardware */
    if( mfh_bDoStop )
    {
        /* When bActive = FALSE the ISR will stop the pulse sequence */
        Mfh_data[chl].bActive = FALSE;

        RBA_BSWSRV_SET_SEQUENCE_POINT();

        /* Wait for termination of ISR */
        while( Mfh_bStateMachineExecution[chl] )
        {
            RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP();
            RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP(); RBA_BSWSRV_NOP();
            mfh_counterStateMachineExecution++;
        }

        Mfh_data[chl].stateOld = MFH_ST_IDLE;
        Mfh_data[chl].state = MFH_ST_IDLE;

        for( mcschl=0; mcschl<MFH_CHANNEL_PER_MSV; mcschl++)
        {
            ATOMNo = Mfh_chanRes[chl][mcschl].ATOMNo;
            ATOMCh = Mfh_chanRes[chl][mcschl].ATOMCh;
            MCSNo  = Mfh_chanRes[chl][mcschl].MCSNo;
            MCSCh  = Mfh_chanRes[chl][mcschl].MCSCh;

            InitAtomData.ATOMNo  = ATOMNo;
            InitAtomData.ATOMCh  = ATOMCh;
            InitAtomData.MCSNo   = MCSNo;
            InitAtomData.MCSCh   = MCSCh;

            /* Stop MCS */
            cdshdg_gtmlib_MCSChanStop(MCSNo, MCSCh);

            RBA_BSWSRV_SET_SEQUENCE_POINT();

            /* Stop ATOM */
            cdshdg_gtmlib_StopMCSATOMChan( &InitAtomData );
        }
        RBA_BSWSRV_SET_SEQUENCE_POINT();
        Mfh_bStopping[chl] = FALSE;
#if(MFVLV_VAR_SY == 22)
    MfH_resetPulseCounters(chl);
    mfdd_setBackVal(chl, (sint16)0, Mfh_data[chl].startPullinCtr, Mfh_data[chl].pulseendCtr);
#endif
    }
}

/* Initialization of MfH */
void Mfh_init(void)
{
    uint8 numMsv;

    mfh_initCnt++;

    Mfh_do_staticInit();

#if( MFVLV_NRCAMSFTCTRLHDP_SC > 0 )
    mfh_numCamReal = (MfVlv_CamNMsv_C <= (uint8)MFH_MAX_CAMNMSV) ? MfVlv_CamNMsv_C : (uint8)MFH_MAX_CAMNMSV;
#else
    mfh_numCamReal = MFH_MAX_CAMNMSV;
#endif  /* #if( MFVLV_NRCAMSFTCTRLHDP_SC > 0 ) */

    for (numMsv = 0; numMsv < MFH_NUM_MSV; numMsv++)
    {
        Mfh_CntChl[numMsv] = 0;
        /* reset channel */
        Mfh_ChlInit(numMsv);
    }
}


/*
 * Mfh_ChlInit
 *
 * Stop a running channel by deinitializing it
 * - Reset MCS program
 * - Set state of Mfh to IDLE
 */
void Mfh_ChlInit(uint8 chl)
{
    uint32 mcschl;
    CdShdg_GTMLib_InitAtom_t InitAtomData;

    Mfh_data[chl].bActive = FALSE;
    Mfh_data[chl].stateOld = MFH_ST_IDLE;
    Mfh_data[chl].state = MFH_ST_IDLE;

    for( mcschl = 0; mcschl<MFH_CHANNEL_PER_MSV; mcschl++)
    {
        uint32 MCSNo, MCSCh;
        uint8 ATOMNo, ATOMCh;

        ATOMNo = Mfh_chanRes[chl][mcschl].ATOMNo;
        ATOMCh = Mfh_chanRes[chl][mcschl].ATOMCh;
        MCSNo  = Mfh_chanRes[chl][mcschl].MCSNo;
        MCSCh  = Mfh_chanRes[chl][mcschl].MCSCh;

        InitAtomData.ATOMMCS        = TRUE;
        InitAtomData.ATOMNo         = ATOMNo;
        InitAtomData.ATOMCh         = ATOMCh;
        InitAtomData.MCSARUWr_p     = Mfh_chanRes[chl][mcschl].MCS;
        InitAtomData.ATOMIR         = 0;
        InitAtomData.ATOMpassiveLvl = TRUE;

        /* Suspend interrupts -> following commands should be done without interrupt */
        RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT();
        RBA_BSWSRV_SET_SEQUENCE_POINT();

        /* Set atom output to inactive */
        cdshdg_gtmlib_StopAtom( &InitAtomData );

        /* Reset MCS */
#if(CDSHDG_GTM_VAR == CDSHDG_GTM_VER_LESS_1_5_x)
        GTM.MCS[MCSNo].RST = (uint32)(1 << MCSCh);
#else
        GTM.MCS[MCSNo].GC.RST  = (uint32)(1 << MCSCh);   /* request channel reset */
#endif
        /* Reset Atom --> Output level is LOW */
        GTM.ATOM[ATOMNo].AGC.GLB_CTRL |= (uint32)(1 << ((ATOMCh%8)+8));
        /* Init Atom --> Output level is INACTIVE */
        cdshdg_gtmlib_AtomInit( &InitAtomData );

        /* Enable interrupts */
        RBA_BSWSRV_SET_SEQUENCE_POINT();
        RBA_BSWSRV_RESUME_CORE_LOCAL_INT();

        cdshdg_gtmlib_StartAtom( &InitAtomData );
    }
}

/* Setup of next Pre-Interrupt. This interrupt starts 20 deg KW before the expected begin of the next control.  */
static void Mfh_setupNextPreInt(uint8 chl)
{
#if(SY_HDRFREQ!=2)
    uint32 nextTDC;
#else
	uint16 angleStartEngPos;
#endif
    uint32 angleStart, openAngle;
    uint32 level;
#if ( (MFVLV_NVHTYP_SC==2) && (SY_HDRFREQ != 2) )
    uint8 controllStateOld;
    controllStateOld = Mfh_data[chl].controllState;
#endif

#if ( SY_HDRFREQ != 2 )
    /* Update work data with values from shadowData */
	/* For SY_HDRFREQ==2 the parameter update is done in every camshaft synchronous task
	   and is therefore not needed here */
    Mfh_updateChlData(chl);
#endif

#if ( (MFVLV_NVHTYP_SC==2) && (SY_HDRFREQ != 2) )
    /* transistion from current controlled to ReCur mode - send SPI parameters */
    if ((controllStateOld == MFH_CURRENTCONTR) && (Mfh_data[chl].controllState != MFH_CURRENTCONTR))
    {
        MfVPs_sendSyncParameter(chl);
    }
#endif

#if(MFVLV_VAR_SY == 22)
    Mfh_data[chl].pulseendCtr++;
    mfdd_setBackVal(chl, Mfh_data[chl].deliveryAngle, Mfh_data[chl].startPullinCtr, Mfh_data[chl].pulseendCtr);
#endif

    mfh_currentTime  = MfH_TBU_CH0_BASE;
    mfh_currentAngle = EpmHCrS_GetAngleCnt;

	/* transformation open time to angle */
    openAngle = Mfh_tim2Ang(Mfh_data[chl].timeOpen);
#if(SY_HDRFREQ!=2)
    /* Calculate next TDC using the channel counter */
    nextTDC = (uint32) EpmHCrS_CnvAgCor((sint32) Mfh_data[chl].pumpTDCs[Mfh_data[chl].chanCounter], MFH_PHILIMIT);
	angleStart = (nextTDC - MFH_PREANGLE - (Mfh_data[chl].deliveryAngle + openAngle)) & EPMHCRS_AGCNT_MAX;
#else
    angleStartEngPos = (Mfh_data[chl].pumpTDCs[Mfh_data[chl].chanCounter] - MFH_PREANGLE - (Mfh_data[chl].deliveryAngle + openAngle)) & 0x7fff;
    angleStart = MfDD_CnvCamsftAg2CrksftAg(chl, angleStartEngPos);
#endif
    mfh_angleStartLead = angleStart;

    /* For ReCur mode the state pin level at the beginning of the control should be high;
     * for normal mode it should be low  */
    if (Mfh_data[chl].controllState != MFH_CURRENTCONTR)
    {
        level = MFH_GTMLIB_OUTLVL_PASSIVE;
    }
    else
    {
        level = MFH_GTMLIB_OUTLVL_ACTIVE;
    }

    /* Update MCS sequences for PreInterrupt  */
    Mfh_updateChannelPreInt(chl, level, angleStart);

    /* Start MCS channel */
    Mfh_McsRestrtChl(chl);
}


/* Setup next control. */
static void Mfh_setupNextCntrl(uint8 chl)
{
    uint32 nextTDC, angleStartEngPos;
    uint32 currentAngle, currentTime, angleStart, angleEnd;
    uint32 timeStart, deltaAngle, deltaTime, timeSwitch;
    uint32 timeSwitchToPMW1, timeSwitchToPMW2, timePhasePMW3;
#if(SY_HDRFREQ==2)
    uint16 angleEndEngPos;
#endif

    #if ( MFVLV_NVHTYP_SC== 4) &&  (MFVLV_VAR_SY == 22)
       uint32 declAngleStart, declAngleEnd ;
    #endif
    currentTime = MfH_TBU_CH0_BASE;
    currentAngle = EpmHCrS_GetAngleCnt;
    mfh_currentTimePre  = currentTime;
    mfh_currentAnglePre = currentAngle;

#if ( MFVLV_NVHTYP_SC==3 )
    /* Update control data */
    Mfh_updateChlData(chl);
#elif ( SY_HDRFREQ != 2 ) 
    /* Update control angles from ShadowData (update of dwmsvd_w) */
    Mfh_updateAngles(chl);
#endif

#if(MFVLV_VAR_SY == 22)
    Mfh_data[chl].startPullinCtr++;
    mfdd_setBackVal(chl, Mfh_data[chl].deliveryAngle, Mfh_data[chl].pulseendCtr, Mfh_data[chl].startPullinCtr );
#endif

#if(SY_HDRFREQ!=2)
    /* Calculate next TDC using the channel counter */
    nextTDC = (uint32) EpmHCrS_CnvAgCor((sint32) Mfh_data[chl].pumpTDCs[Mfh_data[chl].chanCounter], MFH_PHILIMIT);
	/* Start of delivery (valve closed) is nextTDC minus delivery angle deliveryAngle */
    angleStart = (nextTDC - Mfh_data[chl].deliveryAngle) & EPMHCRS_AGCNT_MAX;
#else
	nextTDC = MfDD_CnvCamsftAg2CrksftAg(chl, Mfh_data[chl].pumpTDCs[Mfh_data[chl].chanCounter]);
    /* Start of delivery (valve closed) is nextTDC minus delivery angle deliveryAngle */
    angleStartEngPos = (Mfh_data[chl].pumpTDCs[Mfh_data[chl].chanCounter] - (Mfh_data[chl].deliveryAngle )) & 0x7fff;
    angleStart = MfDD_CnvCamsftAg2CrksftAg(chl, angleStartEngPos);
#endif

    mfh_angleStart = angleStart;
#if(SY_HDRFREQ!=2)
    /* End of control is nextTDC minus end angle relative to TDC */
    angleEnd = ((uint32) ((sint32) nextTDC - Mfh_data[chl].endAngleRelTDC)) & EPMHCRS_AGCNT_MAX;
#else
    angleEndEngPos = (Mfh_data[chl].pumpTDCs[Mfh_data[chl].chanCounter] - (Mfh_data[chl].endAngleRelTDC)) & 0x7fff;
    angleEnd = MfDD_CnvCamsftAg2CrksftAg(chl, angleEndEngPos);
#endif
    mfh_angleEnd = angleEnd;
    /* control duration (angle) */
    deltaAngle = (angleStart - currentAngle) & EPMHCRS_AGCNT_MAX;
    mfh_deltaAngle = deltaAngle;
    /* control duration (time) */
    deltaTime = Mfh_ang2Tim(deltaAngle);
    mfh_deltaTime = deltaTime;

    if (Mfh_data[chl].controllState != MFH_CURRENTCONTR)
    {
        /* --> ReCur mode with or without Bimp or CSS */
        uint32 angleEndPhase3;
#if (MFVLV_NVHTYP_SC==3)
        uint8  angleEndCounter;

        angleEndCounter = Mfh_data[chl].endAnglePhase3Counter;
        angleEndPhase3 = ((uint32) ((sint32) nextTDC + Mfh_data[chl].endAnglePhase3[angleEndCounter])) & EPMHCRS_AGCNT_MAX;
        Mfh_data[chl].endAnglePhase3Counter = (angleEndCounter + 1) % 2;

        mfh_angleEndPhase3 = angleEndPhase3;
#else
        angleEndPhase3     = 0;
        mfh_angleEndPhase3 = 0;
#endif

        if ((deltaAngle < EPM_PHIMAXMSK) && (deltaTime > Mfh_data[chl].timeOpen))
        {
            /* start angle is in the future, normal calculation */
            mfh_setupFuture++;
            timeStart = ((uint32) ((currentTime + deltaTime) - Mfh_data[chl].timeOpen)) & MFH_24BITMASK;
        }
        else
        {
            /* Immediate match - start angle is in the past */
            mfh_setupPast++;
            currentTime = MfH_TBU_CH0_BASE;
            timeStart = currentTime + MFH_MIN_STATE_START_DELAY;
            angleStart = currentAngle + Mfh_tim2Ang(Mfh_data[chl].timeOpen + MFH_MIN_STATE_START_DELAY);

            if (Mfh_data[chl].controllState == MFH_NVHRECUR)
            {
                /* No NVH --> duration of control is relevant */
                sint32 contrAngle;
                uint32 contrAngleU;
                contrAngle = ((sint32) Mfh_data[chl].deliveryAngle) - Mfh_data[chl].endAngleRelTDC;
                contrAngleU = (contrAngle < 0) ? 0 : (uint32) contrAngle;
                angleEnd = (angleStart + contrAngleU) & EPMHCRS_AGCNT_MAX;

                /* Limitation to the TDC of the control */
                if (((nextTDC - angleEnd) & EPMHCRS_AGCNT_MAX) > EPM_PHIMAXMSK)
                {
                    angleEnd = nextTDC;
                }
            } /* else: absolute end angle is relevant, no change */
        }

        timeSwitchToPMW1 = (timeStart + Mfh_data[chl].timeFirstImpulse) & MFH_24BITMASK;
        timeSwitchToPMW2 = (timeSwitchToPMW1 + Mfh_data[chl].timePhase1) & MFH_24BITMASK;
#if (MFVLV_NVHTYP_SC==2)
        timePhasePMW3 = Mfh_data[chl].timePhase3;
#else
        timePhasePMW3 = 0;
#endif

        #if ( MFVLV_NVHTYP_SC== 4) &&  (MFVLV_VAR_SY == 22)
           declAngleStart = ((uint32) ((sint32) nextTDC + Mfh_data[chl].startangle_decl)) & EPMHCRS_AGCNT_MAX;
           declAngleEnd = ((uint32) ((sint32) nextTDC + Mfh_data[chl].endAngle_decl)) & EPMHCRS_AGCNT_MAX;
        #endif

        /* Update MCS channel data for ReCur mode */
        Mfh_updateChannelRecur(chl, Mfh_data[chl].controllState, currentTime, timeStart, timeSwitchToPMW1,
                timeSwitchToPMW2, angleEnd, timePhasePMW3,
                #if ( MFVLV_NVHTYP_SC== 4) &&  (MFVLV_VAR_SY == 22)
                declAngleStart, declAngleEnd,
                #endif
                angleEndPhase3);
    }
    else /* Mfh_data[chl].controllState == MFH_CURRENTCONTR */
    {
        /* --> Current control mode */
        if ((deltaAngle < EPM_PHIMAXMSK) && (deltaTime > Mfh_data[chl].timeOpen))
        {
            mfh_setupFuture++;
            timeStart = ((currentTime + deltaTime) - Mfh_data[chl].timeFirstImpulse) & MFH_24BITMASK;
        }
        else
        {
            /* Immediate match - start angle is in the past */
            sint32 contrAngle;
            uint32 contrAngleU;

            mfh_setupPast++;
            contrAngle = ((sint32) Mfh_data[chl].deliveryAngle) - Mfh_data[chl].endAngleRelTDC;
            contrAngleU = (contrAngle < 0) ? 0 : (uint32) contrAngle;
            currentTime = MfH_TBU_CH0_BASE;
            timeStart = currentTime + MFH_MIN_STATE_START_DELAY;
            angleStart = currentAngle + Mfh_tim2Ang(Mfh_data[chl].timeFirstImpulse + MFH_MIN_STATE_START_DELAY);
            angleEnd = (angleStart + contrAngleU) & EPMHCRS_AGCNT_MAX;
            /* No NVH --> duration of control is relevant */
            if (((nextTDC - angleEnd) & EPMHCRS_AGCNT_MAX) > EPM_PHIMAXMSK)
            {
                angleEnd = nextTDC;
            }
        }
        timeSwitch = (timeStart + Mfh_data[chl].timeFirstImpulse) & MFH_24BITMASK;
        mfh_timeSwitch = timeSwitch;
        mfh_timeStart = timeStart;

        /* Erstimpulsverlaengerung */
        if (Mfh_data[chl].stateOld == MFH_ST_TIMEBASED)
        {
            Mfh_updateChannelFrstPlse(chl, currentTime, angleEnd);
        }
        else
        {
            Mfh_updateChannel(chl, currentTime, timeStart, timeSwitch, angleEnd);
        }
    }

    /* calculate next channel number */
    Mfh_data[chl].chanCounter = (uint8) ((Mfh_data[chl].chanCounter + 1) % mfh_numCamReal);
    mfh_lobeNr[chl] = Mfh_data[chl].chanCounter;

    /* Start MCS channel */
    Mfh_McsRestrtChl(chl);
}

#if ( (MFVLV_NVHTYP_SC!=3) && (SY_HDRFREQ!=2) )
/* Update of control angles from shadowData */
static void Mfh_updateAngles(uint8 chl)
{
    uint32 numLobe;


    RBA_BSWSRV_GET_LOCK_COMMON();

    for (numLobe = 0; numLobe < mfh_numCamReal; numLobe++)
    {
        Mfh_data[chl].pumpTDCs[numLobe] = Mfh_shadowData[chl].pumpTDCs[numLobe];
    }
    Mfh_data[chl].deliveryAngle  = Mfh_shadowData[chl].deliveryAngle;
    Mfh_data[chl].endAngleRelTDC = Mfh_shadowData[chl].endAngleRelTDC;

    RBA_BSWSRV_RELEASE_LOCK_COMMON();
}
#endif


/* Update of control data from shadowData */
static void Mfh_updateChlData(uint8 chl)
{
    uint32 numLobe;

    for (numLobe = 0; numLobe < mfh_numCamReal; numLobe++)
    {
        Mfh_data[chl].pumpTDCs[numLobe] = Mfh_shadowData[chl].pumpTDCs[numLobe];
    }

    RBA_BSWSRV_GET_LOCK_COMMON();

    Mfh_data[chl].timeFirstImpulse = Mfh_shadowData[chl].timeFirstImpulse;
    Mfh_data[chl].deliveryAngle = Mfh_shadowData[chl].deliveryAngle;
    Mfh_data[chl].endAngleRelTDC = Mfh_shadowData[chl].endAngleRelTDC;
    Mfh_data[chl].controllState = Mfh_shadowData[chl].controllState;
    Mfh_data[chl].timeOpen = Mfh_shadowData[chl].timeOpen;
    Mfh_data[chl].timePhase1 = Mfh_shadowData[chl].timePhase1;
#if (MFVLV_NVHTYP_SC==2)
    Mfh_data[chl].timePhase3 = Mfh_shadowData[chl].timePhase3;
#endif
#if (MFVLV_NVHTYP_SC==3)
    Mfh_data[chl].endAnglePhase3[0] = Mfh_shadowData[chl].endAnglePhase3[0];
    Mfh_data[chl].endAnglePhase3[1] = Mfh_shadowData[chl].endAnglePhase3[1];
#endif
#if((MFVLV_VAR_SY == 22) && ( MFVLV_NVHTYP_SC == 4 ))
    Mfh_data[chl].startangle_decl = Mfh_shadowData[chl].startangle_decl;
    Mfh_data[chl].endAngle_decl = Mfh_shadowData[chl].endAngle_decl;
#endif
    RBA_BSWSRV_RELEASE_LOCK_COMMON();
}

/* Restart MCS channel */
LOCAL_INLINE void Mfh_McsRestrtChl(uint8 chl)
{
    /* Start first the second channel (to set STATE) */
    Mfh_McsRestrtChlPart(chl, MFH_MCS_STATE);
    Mfh_McsRestrtChlPart(chl, MFH_MCS_START);
}

/* Restart MCS channel */
static void Mfh_McsRestrtChlPart(uint8 chl, uint8 mcs_chl)
{
    CdShdg_GTMLib_InitMcsAtom_t initData;
    uint32 MCSWrSlow, AtomWr;

    initData.numMCS = Mfh_chanRes[chl][mcs_chl].MCSNo;
    initData.numMCSChl = Mfh_chanRes[chl][mcs_chl].MCSCh;
    initData.chlMCSRam_p = Mfh_chanRes[chl][mcs_chl].mcsRamp;
    /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
    initData.storeBuf_p = (uint32*) Mfh_chanRes[chl][mcs_chl].tStmpsp;
    initData.seqBuf_p = Mfh_chanRes[chl][mcs_chl].sequencep->sequences;

    MCSWrSlow = Mfh_chanRes[chl][mcs_chl].MCSWrSlot;
    AtomWr = Mfh_chanRes[chl][mcs_chl].ATOM;

    /* Initialization of MCS data */
    cdshdg_gtmlib_InitMCSData(&initData, MCSWrSlow, AtomWr);
    /* Start MCS channel */
    cdshdg_gtmlib_StartMcsChl(&initData);
}

/* function to mimic static initialization */
static void Mfh_do_staticInit(void)
{
    uint8 resnum;
    uint8 numMCS, numMCSChl;
    void* tempPntrOut_pst;
    uint32 rd_addr_u32;
    uint32 wr_addr_u32;
    uint32 mcsno, mcschl;
    rba_Gtm_McsId_ten MCSId;
    rba_Gtm_AtomId_ten ATOMId;

    for (mcsno = 0; mcsno < MFH_NUM_MSV; mcsno++)
    {
        for (mcschl = 0; mcschl < MFH_CHANNEL_PER_MSV; mcschl++)
        {
            /* Calculate MCS Identifier */
            MCSId  = (rba_Gtm_McsId_ten) ( rba_Gtm_Mcs_MfH_Msv0Chl0 + (mcschl+(2*mcsno)));
            /* Calculate ATOM Identifier */
            ATOMId = (rba_Gtm_AtomId_ten)(rba_Gtm_Atom_MfH_Msv0Chl0 + (mcschl+(2*mcsno)));

            /* Get number of physical MCS channel */
            Mfh_initReturnValue = rba_Gtm_GetMcsIdx(MCSId, &numMCS, &numMCSChl);
            Mfh_chanRes[mcsno][mcschl].MCSNo = numMCS;
            Mfh_chanRes[mcsno][mcschl].MCSCh = numMCSChl;

            /* Get number of connected ATOM */
            Mfh_initReturnValue |= rba_Gtm_GetAtomModNum(ATOMId, &resnum);
            Mfh_chanRes[mcsno][mcschl].ATOMNo = resnum;
            Mfh_initReturnValue |= rba_Gtm_GetAtomChanNum(ATOMId, &resnum);
            Mfh_chanRes[mcsno][mcschl].ATOMCh = resnum;

            /* Get pointer to MCS ram data structure */
            /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
            Mfh_initReturnValue |= rba_Gtm_GetPtrToMcsVars(MCSId, &tempPntrOut_pst);
            /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
            Mfh_chanRes[mcsno][mcschl].mcsRamp =
                    (CDShdg_GTMLib_ChlMCSRam_t*) &(((rba_Gtm_cdshdg_gtmlib_output_tst*) tempPntrOut_pst)->cdshdg_chanData);
            /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
            Mfh_chanRes[mcsno][mcschl].sequencep =
                    (Mfh_Sequence_t*) &(((rba_Gtm_cdshdg_gtmlib_output_tst*) tempPntrOut_pst)->cdshdg_cmdBuf);
            /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
            Mfh_chanRes[mcsno][mcschl].tStmpsp =
                    (MfH_TStmps_t*) &(((rba_Gtm_cdshdg_gtmlib_output_tst*) tempPntrOut_pst)->cdshdg_capBuf);

            rd_addr_u32 = ((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_RdAddr;
            Mfh_chanRes[mcsno][mcschl].ATOM      = rd_addr_u32;

            wr_addr_u32 = ((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_WrAddr;
            Mfh_chanRes[mcsno][mcschl].MCSWrSlot = (uint8)(wr_addr_u32 & 0x1F);
            Mfh_chanRes[mcsno][mcschl].MCS       = wr_addr_u32 >> 5;
        }
    }
}

/* Acknowledge MCS IR; necessary if PULSE-NOTIFY does not work! */
LOCAL_INLINE void MfH_ChlAcknMCSIR(const uint8 chl, const uint8 mcs)
{
    uint8 MCSNo, MCSCh;
    MCSNo = Mfh_chanRes[chl][mcs].MCSNo;
    MCSCh = Mfh_chanRes[chl][mcs].MCSCh;

    GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = rba_Reg_MSK(GTM, MCSx_CHy_IRQ_NOTIFY_MCS_IRQ);
}

/* Function for ISR first MSV, first channel (start pin) */
void MfH_Msv0Chl0_ISR(void)
{
    MfH_ChlAcknMCSIR(0, 0);
    /* call of state machine */
    Mfh_stateMachine(0, 0);
}

/* Function for ISR first MSV, second channel (state pin) */
void MfH_Msv0Chl1_ISR(void)
{
    MfH_ChlAcknMCSIR(0, 1);
    Mfh_ISR_StateLine(0, 1);
}

#if(MFH_NUM_MSV>1)
/* Function for ISR second MSV, first channel (start pin) */
void MfH_Msv1Chl0_ISR(void)
{
    MfH_ChlAcknMCSIR(1, 0);
    Mfh_stateMachine(1, 0);
}

/* Function for ISR second MSV, second channel (state pin) */
void MfH_Msv1Chl1_ISR(void)
{
    MfH_ChlAcknMCSIR(1, 1);
    Mfh_ISR_StateLine(1, 1);
}
#endif

boolean Mfh_isRunning(uint8 chl)
{
    enum Mfh_state_e mfh_state_loc;

    mfh_state_loc = Mfh_data[chl].state;
    return ((boolean)(  (    (mfh_state_loc == MFH_ST_PREANGLE)
                          || (mfh_state_loc == MFH_ST_SENDSPIDATA)
                          || (mfh_state_loc == MFH_ST_ENDOFCONTROL) )
                      && Mfh_data[chl].bActive));
}


#if(MFVLV_VAR_SY == 22)
uint16 Mfh_getCntStrt(uint8 chl)
{
    return Mfh_data[chl].startPullinCtr;
}

uint16 Mfh_getCntEnd(uint8 chl)
{
    return Mfh_data[chl].pulseendCtr;
}

uint32 Mfh_getDeliveryAngle(uint8 chl)
{
    return Mfh_data[chl].deliveryAngle;
}
#endif
