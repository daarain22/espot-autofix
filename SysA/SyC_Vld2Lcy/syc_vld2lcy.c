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
#include "syc_vld2lcy_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* check of system constants */

/* special values of counter for detection of irregular switch-off of ECU */
#define SYC_CTIRRSWOFF_EEP_FAILED   255
#define MILITOMICRO (10000u)
#define MILISECTO10MS (10u)
/*For SyC_PostDrv*/
#define SYC_TI_POSTDRV_DEL 300        /* PostDrive delay time is 3s (= 300 * 10ms) */
#define SYC_SHORT_POSTDRV_ACT   0xA5  /* PostDrv prolonging should be suppressed */
#define SYC_IGNNWM_POSTDRV_ACT  0xA5  /* Ignore the required stay in SYC_POSTDRV_NWM state*/

/* PreDrive Defines */
#define SYC_PREDRV_TIMIN         100  /*100*10ms=1s,minimum time to stay in SYC_PREDRIVE */
#define SYC_PRD_CONV_1S_TO_10MS  100  /*convert 1 second ticks to 10ms ticks */
#define SYC_SHORT_PREDRV_ACT     0xA5 /* Shortening active*/
#define SYC_IGNNWM_PREDRV_ACT    0xA5 /* NwM ignore active*/
#define SYC_UNKNOWN_STATE        0x08

/*for range limiter*/
#define MIN_LIMIT 0X00
#define MAX_LIMIT 0xFF
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__syc__50ms_1s__RAM__x32__START
static uint32 SyC_tiBuf ;      /* for the HW-time-stamp */
//rba_SyC_States_Time_ms_t currentstate_time;
__PRAGMA_USE__syc__50ms_1s__RAM__x32__END

/* Pointer to Shutdown services*/

RBA_MEMLAY_USE_PROTRAM(bool,(*SyC_ptrNwmShutdownFunc)(void));
RBA_MEMLAY_USE_PROTRAM(bool,(*SyC_ptrWakShutdownFunc)(void));


__PRAGMA_USE__syc__10ms__RAM__x8__START
/* marker to shorten the prolonging */
static uint8 SyC_stShortenPostDrive;
/* marker to ignore nwm activities */
static uint8 SyC_stIgnoreNwmPostDrive;


__PRAGMA_USE__syc__10ms__RAM__x8__END

__PRAGMA_USE__syc__10ms__RAM__s32__START
/* Software timer for PostDrive prolongation*/
static SrvB_SWTmrS16 SyC_PostDrvDelTmr;
static SrvB_SWTmrS16 SyC_PreDrvShortTmr; /* minimum time staying in SYC_PREDRIVE */
__PRAGMA_USE__syc__10ms__RAM__s32__END

/***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__syc__LowSpeed__START
static uint16 SyC_tiCalc(void);
__PRAGMA_USE__CODE__syc__LowSpeed__END

/*
 ***************************************************************************************************
 * Mappings / Adapter
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Initialisation process for boot-time calculation.
 *
 * calculate the runtime from reset until SYC_INI
 ***************************************************************************************************
 */
 __PRAGMA_USE__CODE__syc__LowSpeed__START
void SyC_MainBoot_Proc_Ini(void)
{
    uint32 timebuf ;
    timebuf = Mcu_Rb_GetSysTicks() ;
    /* store new timestamp*/
    SyC_tiBuf = timebuf ;
    /* Read the value from SysB for boot time */
    SyC_tiBoot_mp = rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_States_GetElapsedTicksOfState(RBA_SYC_STATES_BOOT));
}
__PRAGMA_USE__CODE__syc__LowSpeed__END

/**
 ***************************************************************************************************
 * Initialisation process for system/ECU state.
 *
 * This process provides the current and previous system/ECU states during initialisation sub-state
 * SYC_INI.
 ***************************************************************************************************
 */
 __PRAGMA_USE__CODE__syc__LowSpeed__START
void SyC_Main_Proc_1_Ini(void)
{
	static uint8 SyC_ctIrrSwOff_temp;
	
    RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT();
    SyC_stSub    = SYC_INI;
    SyC_stMn     = SYC_PROC_INIT ;
    SyC_stSubOld = SYC_INI;
    SyC_stMnOld  = SYC_PROC_INIT;
    RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
    /* Check if the irregular switch off detection is valid*/
    if (rba_SyC_ObservationCounter_IrrSwOff_GetLastError()==RBA_SYC_OBSERVATIONCOUNTER_ERROR_NO_ERROR)
    {
        SyC_ctIrrSwOff_temp = (uint8)rba_SyC_ObservationCounter_IrrSwOff_GetValue();
		/*range limiter*/
		SyC_ctIrrSwOff = SrvB_RangeLimiter_U8(SyC_ctIrrSwOff_temp,MIN_LIMIT,MAX_LIMIT);

    }
    else
    {
        /* Error condition, indicate invalid value*/
        SyC_ctIrrSwOff = SYC_CTIRRSWOFF_EEP_FAILED;
    }
    /* set PostDrive to inactive and clear delay request */
    SyC_stPostDrv    = SYC_POSTDRV_INACTV;
    SyC_stPostDrvDel = FALSE;
    SyC_stPreDrv = SYC_PREDRV_INI_SHDWN;
    rba_SyC_User_SysA_ReleaseProlong_Wait();
	
    /* SysB to SysA mapping of wake up reasons*/
    SyC_stSwtOn_mp = rba_SyC_PowerOn_GetSwitchOnReasons();

    #if (ECUOFF_TMR_SY!=0)
    if(rba_SyC_EcuOffTime_GetLastError() == RBA_SYC_ECUOFFTIME_VALIDITY_VALID)
    {
        SyC_tiEcuOff = (sint32)rba_SyC_EcuOffTime_GetValue();
        SyC_stVldTiEcuOff = TRUE ;

    }
   #endif

}
__PRAGMA_USE__CODE__syc__LowSpeed__END

/**
 ***************************************************************************************************
 * Initialisation process for system/ECU state.
 *
 * This process provides the current and previous system/ECU states during initialisation sub-state
 * SYC_INISYN.
 ***************************************************************************************************
 */
 __PRAGMA_USE__CODE__syc__LowSpeed__START
void SyC_Main_Proc_2_Ini(void)
{
    /* update system/ECU states */
    RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT();
    SyC_stSub    = SYC_INISYN;
    SyC_stMn     = SYC_PROC_INIT ;
    SyC_stSubOld = SYC_INI;
    SyC_stMnOld  = SYC_PROC_INIT;
    RBA_BSWSRV_RESUME_CORE_LOCAL_INT();
    /* calculate the runtime within SYC_INI */
    {
        uint32 timebuf;
        uint32 timedif;

        timebuf = Mcu_Rb_GetSysTicks() ;
        timedif = timebuf - SyC_tiBuf ;
        /* store new TIM0 as stamped time*/
        SyC_tiBuf = timebuf ;
        SyC_tiIni_mp = MCU_RB_TIM0TICKS_TO_US(timedif) ;
    }

}
__PRAGMA_USE__CODE__syc__LowSpeed__END

/**
 ***************************************************************************************************
 * Initialisation process for system/ECU state.
 *
 * This process provides the current and previous system/ECU states during initialisation sub-state
 * SYC_INIEND.
 ***************************************************************************************************
 */
 __PRAGMA_USE__CODE__syc__LowSpeed__START
void SyC_Main_Proc_1_IniEnd(void)
{
    /* update system/ECU states */
    /* CAUTION: not realized by function call because of MCOP => message access functions */
    /* must not be called on multiple priority levels (initialization and 10ms-task)      */
    RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT();
    SyC_stSub    = SYC_INIEND;
    SyC_stMn     = SYC_PROC_INIT ;
    SyC_stSubOld = SYC_INISYN;
    SyC_stMnOld  = SYC_PROC_INIT;
    RBA_BSWSRV_RESUME_CORE_LOCAL_INT();

    /* calculate the runtime within SYC_INISYN */
    SyC_tiIniSyn_mp = SyC_tiCalc() ;
}
__PRAGMA_USE__CODE__syc__LowSpeed__END

/**
 ***************************************************************************************************
 * Initialisation process for system/ECU state.
 *
 * This process triggers the cycle initialisation during sub-state SYC_INIEND.
 ***************************************************************************************************
 */
 __PRAGMA_USE__CODE__syc__LowSpeed__START
void SyC_Main_Proc_2_IniEnd(void)
{
    /* update system/ECU states */
    /* CAUTION: not realized by function call because of MCOP => message access functions */
    /* must not be called on multiple priority levels (initialization and 10ms-task)      */
    RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT();
    SyC_stSub    = SYC_PREDRIVE;
    SyC_stMn     = SYC_PROC_EXEC ;
    SyC_stSubOld = SYC_INIEND;
    SyC_stMnOld  = SYC_PROC_INIT;
    RBA_BSWSRV_RESUME_CORE_LOCAL_INT();

    /* calculate the runtime within SYC_INIEND */
    SyC_tiIniEnd_mp = SyC_tiCalc() ;

}
__PRAGMA_USE__CODE__syc__LowSpeed__END

/**
 ***************************************************************************************************
 * Process for reactions on system/ECU sub-states.
 *
 * In this process terminal 15 resets depending on system/ECU sub-state are enabled and
 * the counter for detection of irregular switch-off of ECU is handled.
 ***************************************************************************************************
 */
 __PRAGMA_USE__CODE__syc__HighSpeed__START
void SyC_Main_Proc_10ms(void)
{
    uint8 stpostdrv_u8;
    static uint8 edgedetect_u8;
    rba_BswSrv_uint64 SyC_tiPredrvfirsttime_u64;
	static uint32 SyC_tiPredrvfirsttime_u32;

	rba_BswSrv_uint64 currentTime_u64;

    if ( SyC_tiFrst10ms == (uint16)0u )
    { /* SyC_tiFrst10ms is not yet calculated */
		/*read the current time*/
		currentTime_u64 = Mcu_Rb_GetSysTime() - rba_Reset_ApplEnv_st.TiStampCurr_u64;
		/*as compiler does not support 64 bit division the above value cannot be used in normal mcu macros. Hence below
		macro used for conversion*/
		SyC_tiFrst10ms = (uint16)(Efx_Div_s64u32_u32((sint64)currentTime_u64, MCU_RB_TICKS_PER_MS_U32));
    }

    /* Calculation of time in each substate PREDRIVE,DRIVE,POSTDRIVE */
    switch (SyC_stSub)
    {
        case SYC_PREDRIVE :
        {
            /* update time since entering PreDrive */
            if (edgedetect_u8 == 0)
            {
                SyC_tiPredrvfirsttime_u64 = Mcu_Rb_GetSysTime();
				SyC_tiPredrvfirsttime_u32 = (Efx_Div_s64u32_u32((sint64)SyC_tiPredrvfirsttime_u64, MCU_RB_TICKS_PER_MS_U32));
                edgedetect_u8 = 1;
                SyC_tiPreDrv = 0;
            }
            else
            {
                rba_BswSrv_uint64 currenttimePredrv_u64;
				static uint32 currenttime_u32;
                currenttimePredrv_u64 = Mcu_Rb_GetSysTime();
				currenttime_u32 = (Efx_Div_s64u32_u32((sint64)currenttimePredrv_u64, MCU_RB_TICKS_PER_MS_U32));
                SyC_tiPreDrv = ((currenttime_u32 - SyC_tiPredrvfirsttime_u32)/MILISECTO10MS);
            }
        }
        break;

        case SYC_DRIVE :
        {
            edgedetect_u8 = 0;
			/*reset the variable used for calculating PREDRIVE time*/
            SyC_tiDrv = rba_SyC_States_GetElapsedTimeOfState(RBA_SYC_STATES_DRIVE);
        }
        break;

        case SYC_POSTDRIVE :
        {
            edgedetect_u8     = 0;
			/*reset the variable used for calculating PREDRIVE time*/
            SyC_tiPostDrv = rba_SyC_States_GetElapsedTimeOfState(RBA_SYC_STATES_POSTDRIVE);
        }
        break;
        /*Default state should never reach in cyclic execution.If default state is reaced then there
         * is some problem in system state handling.A reset is triggered as safety measure
         */
        default :
        {
            if (SyC_stMn == SYC_PROC_EXEC)
            {   /* plausibilise the sub states;
                  in cyclic execution only DRIVE, PREDRIVE and POSTDRIVE are allowed*/
                Reset_SWResetRequest(SWRESET_SYCGRP_E, SWRESET_UNEXPSYCSTSUB_E, SyC_stSub);
            }
        }
		break;

    }

    /* PostDrive substate mapping*/
    stpostdrv_u8 = rba_SyC_States_PostDrive_GetState();
    switch (stpostdrv_u8)
    {
        case RBA_SYC_STATES_POSTDRIVE_INIT :
        {
            SyC_stPostDrv =  SYC_POSTDRV_INACTV;
        }
        break;

        case RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_BEGIN :
        {
            SyC_stPostDrv = SYC_POSTDRV_DSM_BGN;
        }
        break;

        case RBA_SYC_STATES_POSTDRIVE_STORAGE_BEGIN :
        {
            SyC_stPostDrv = SYC_POSTDRV_EEP_BGN;
        }
        break;
        case RBA_SYC_STATES_POSTDRIVE_PROLONG :
        {
            SyC_stPostDrv = SYC_POSTDRV_WAIT;
        }
        break;
        case RBA_SYC_STATES_POSTDRIVE_NETWORK :
        {
            SyC_stPostDrv = SYC_POSTDRV_NWM;
        }
        break;
        case RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END :
        {
            SyC_stPostDrv =  SYC_POSTDRV_DSM_END;
        }
        break;
        case RBA_SYC_STATES_POSTDRIVE_STORAGE_END :
        {
            SyC_stPostDrv = SYC_POSTDRV_EEP_END;
        }
        break;

        case RBA_SYC_STATES_POSTDRIVE_DELAY :
        {
            SyC_stPostDrv = SYC_POSTDRV_MIN_TIME;
        }
        break;
        case RBA_SYC_STATES_POSTDRIVE_FINISHED :
        {
            SyC_stPostDrv = SYC_POSTDRV_DONE;
        }
        break;
        default :
        {
           SyC_stPostDrv =  SYC_POSTDRV_INACTV;
        }
		break;
    }

    if (SyC_stSub==SYC_POSTDRIVE)
    {
        if(SyC_stShortenPostDrive == SYC_SHORT_POSTDRV_ACT)
        {   /* Prolonging of PostDrv should be suppressed */
            SrvB_StopSWTmrS16(&SyC_PostDrvDelTmr);
            /*Call SysB interface to shorten PostDrive*/
            rba_SyC_User_SysA_RequestShorten_PostDrive();
        }
        else
        {
            /* wait until no more PostDrive delay requests are active */
            if (SyC_stPostDrvDel != FALSE)
            {
                /* reset PostDrive delay request */
                SyC_stPostDrvDel = FALSE;
                /* restart PostDrive delay timer */
                SrvB_StartSWTmrS16(&SyC_PostDrvDelTmr);
                rba_SyC_User_SysA_RequestProlong_PostDrive();
             }
             /* there are no more PostDrive delay requests... */

             else
             {
                /* for more than PostDrive delay time */
                if (SrvB_DiffSWTmrS16(&SyC_PostDrvDelTmr) >= SYC_TI_POSTDRV_DEL)
                {
                    SrvB_StopSWTmrS16(&SyC_PostDrvDelTmr);
                    rba_SyC_User_SysA_ReleaseProlong_PostDrive();
                }
             }
        }
        /* Call service of SysB to stop prolonging NWM state*/
        if (SyC_stIgnoreNwmPostDrive == SYC_IGNNWM_POSTDRV_ACT)
        {
            rba_SyC_User_SysA_RequestIgnoreNetwork_PostDrive();
        }

    }
    else
    {
        SrvB_StopSWTmrS16(&SyC_PostDrvDelTmr);
        /* Release the prolongation request in case system is not in POSTDRIVE state*/
        rba_SyC_User_SysA_ReleaseProlong_PostDrive();
        /* release shorten request of PostDrive*/
        SyC_stShortenPostDrive = 0;
        /* Reset the varible */
        SyC_stIgnoreNwmPostDrive = 0;
        rba_SyC_User_SysA_ReleaseShorten_PostDrive();
        rba_SyC_User_SysA_ReleaseIgnoreNetwork_PostDrive();
    }

    /*Mapping of SyC_stPreDrv from SysB to SysA*/

    switch(rba_SyC_States_GetCurrentState())
    {
        case RBA_SYC_STATES_WAIT:
        {
            /*Mapping of Wait states to  SyC_stPreDrv*/
            switch(rba_SyC_States_Wait_GetState())
            {
                case RBA_SYC_STATES_WAIT_INIT :
                {
                    SyC_stPreDrv=SYC_PREDRV_INI_SHDWN;
                }
                break;
                case RBA_SYC_STATES_WAIT_PROLONG :
                {
                    SyC_stPreDrv=SYC_PREDRV_PROLONG;

                }
                break;
                case RBA_SYC_STATES_WAIT_NETWORK :
                {
                    SyC_stPreDrv=SYC_PREDRV_NWM;
                }
                break;
                case RBA_SYC_STATES_WAIT_DELAY   :
                {
                    SyC_stPreDrv=SYC_PREDRV_NWM;
                }
                break;
                case RBA_SYC_STATES_WAIT_FINISHED:
                {
                    SyC_stPreDrv=SYC_PREDRV_NWM;
                }
                break;
                default:
                {
                    SyC_stPreDrv=SYC_PREDRV_INI_SHDWN;
                }
                break;
            }
        }
        break;

        /*Mapping of Prepare_Drive states to  SyC_stPreDrv*/
        case RBA_SYC_STATES_PREPARE_DRIVE:
        {
            switch(rba_SyC_States_PrepareDrive_GetState())
            {
                case RBA_SYC_STATES_PREPARE_DRIVE_INIT :
                {
                    SyC_stPreDrv=SYC_PREDRV_INI_DRV;
                }
                break;
                case RBA_SYC_STATES_PREPARE_DRIVE_MAINRELAY :
                {
                    SyC_stPreDrv=SYC_PREDRV_INI_DRV;

                }
                break;
                case RBA_SYC_STATES_PREPARE_DRIVE_FINISHED :
                {
                    SyC_stPreDrv=SYC_PREDRV_DONE;
                }
                break;
                default:
                {
                    SyC_stPreDrv=SYC_PREDRV_INI_SHDWN;
                }
                break;

            }

        }
        break;

        /*Mapping of Prepare_Shutdown states to  SyC_stPreDrv*/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN:
        {
            switch(rba_SyC_States_PrepareShutdown_GetState())
            {
                case RBA_SYC_STATES_PREPARE_SHUTDOWN_INIT : 				
                {
                    SyC_stPreDrv=SYC_PREDRV_MR;
                }
                break;
                case RBA_SYC_STATES_PREPARE_SHUTDOWN_MAINRELAY :			
                {
                    SyC_stPreDrv=SYC_PREDRV_MR;
                }
                break;
                case RBA_SYC_STATES_PREPARE_SHUTDOWN_DIAGNOSIS :			
                {
                    SyC_stPreDrv=SYC_PREDRV_DSM;
                }
                break;
                case RBA_SYC_STATES_PREPARE_SHUTDOWN_STORAGE :			
                {
                    SyC_stPreDrv=SYC_PREDRV_EEP;
                }
                break;
                case RBA_SYC_STATES_PREPARE_SHUTDOWN_DELAY :			
                {
                    SyC_stPreDrv=SYC_PREDRV_EEP;
                }
                break;
                case RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED :			
                {
                    SyC_stPreDrv=SYC_PREDRV_EXIT;
                }
                break;
                default:
                {
                    SyC_stPreDrv=SYC_PREDRV_INI_SHDWN;
                }
                break;
            }
        }
        break;

        default:
        {
            SyC_stPreDrv = SYC_PREDRV_INI_DRV;
            SyC_stPreDrvDel = FALSE ;
            SyC_stIgnoreNwmPreDrive = 0;
            rba_SyC_User_SysA_ReleaseIgnoreNetwork_Wait();
            rba_SyC_User_SysA_ReleaseProlong_Wait();
			if (SyC_stSub == SYC_DRIVE)
			{ /* the release request for the shortening of the predrive should be called when the system is in the drive state */
			  rba_SyC_User_SysA_ReleaseShorten();
			}
			else 
	        {
	          /* do nothing */
	        }
        }
        break;
    }
	if (SyC_stShortenPreDrive == SYC_SHORT_PREDRV_ACT)
    { /* there was a new request to shorten PreDrive duration */
       rba_SyC_User_SysA_RequestShorten();
    }
	else 
	{
	  /* do nothing */
	}
	
    if ((SyC_stPreDrvDel == TRUE) && (SyC_stShortenPreDrive != SYC_SHORT_PREDRV_ACT))
    { /* there was a new request to prolong PreDrive duration and no supression active */
       SrvB_StartSWTmrS16 (&SyC_PreDrvShortTmr);
       rba_SyC_User_SysA_RequestProlong_Wait();
       SyC_stPreDrvDel = FALSE ;
    }
    else
    {/* there is no request to prolong PreDrive duration or supression is active */
        if ( SrvB_DiffSWTmrS16 (&SyC_PreDrvShortTmr) > SYC_PREDRV_TIMIN )
        { /* desired minimum time has expired */
            rba_SyC_User_SysA_ReleaseProlong_Wait();
			/* the 16 bit timer which is started is stopped here */
			SrvB_StopSWTmrS16 (&SyC_PreDrvShortTmr);
        }
    }
    if (SyC_stIgnoreNwmPreDrive == SYC_IGNNWM_PREDRV_ACT)
    {
        rba_SyC_User_SysA_RequestIgnoreNetwork_Wait();
    }
    else
    {
        /*Nothing*/
     }

}
__PRAGMA_USE__CODE__syc__HighSpeed__END

__PRAGMA_USE__CODE__syc__LowSpeed__START
static uint16 SyC_tiCalc(void)
{
    uint32 timebuf;
    uint32 timedif;

    timebuf = Mcu_Rb_GetSysTicks() ;
    timedif = timebuf - SyC_tiBuf ;
    /* store new TIM0 as stamped time*/
    SyC_tiBuf = timebuf ;
    /* calculate the time with system time prescaler given by the CORE */
    timedif = MCU_RB_TIM0TICKS_TO_US(timedif);
    return ((uint16) SrvB_Min_U16((uint16)timedif,MAXUINT16));
}
__PRAGMA_USE__CODE__syc__LowSpeed__END

/**
 ***************************************************************************************************
 * Function to shorten the prolong phase of PostDrive, if called by the application software
 *
 *
 ***************************************************************************************************
 */
void SyC_ShortenPostDrive(void)
{
    SyC_stShortenPostDrive = SYC_SHORT_POSTDRV_ACT;
}

/**
 ***************************************************************************************************
 * Function to ignore the prolongation in SYC_POSTDRV_NWM, if called by the application software
 *
 *
 ***************************************************************************************************
 */
void SyC_IgnoreNwmPostDrive(void)
{
    SyC_stIgnoreNwmPostDrive = SYC_IGNNWM_POSTDRV_ACT;
}
/**
 ***********************************************************************************************************************
 * Function to shorten the prolong phase of PreDrive, if called by the application software
 *
 *
 ***********************************************************************************************************************
 */
void SyC_ShortenPreDrive(void)
{
    SyC_stShortenPreDrive = SYC_SHORT_PREDRV_ACT;
}
/**
 *******************************************************************************
 * Function for PreDrive delay.
 *
 * This functions serves as an interface for delaying PreDrive termination. It
 * has to be called cyclically by all processes that want to perform actions
 * during PreDrive. PreDrive is terminated only when there are no more calls
 * within a certain time window.
 *******************************************************************************
 */
#if (SYC_ENALCYPROLG_SC == 1)
   __PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_WaitPreDrv(void)
{
    /* set PreDrive delay flag */
    SyC_stPreDrvDel = TRUE;
}
  __PRAGMA_USE__CODE__syc__NormalSpeed__END
#endif
/**
 ***************************************************************************************************
 * Function for PostDrive delay.
 *
 * This functions serves as an interface for delaying PostDrive termination. It has to be called
 * cyclically by all processes that want to perform actions during PostDrive. PostDrive is
 * terminated only when there are no more calls within a certain time window.
 ***************************************************************************************************
 */
#if (SYC_ENALCYPROLG_SC == 1)
  __PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_WaitPostDrv(void)
{
    /* set PostDrive delay flag */
    SyC_stPostDrvDel = TRUE;
}
  __PRAGMA_USE__CODE__syc__NormalSpeed__END
#endif
/**
 *******************************************************************************
 * Function for registering PostDrive prolong function of NWM.
 *
 * This function serves as an interface for registering an additional PostDrive
 * prolong function. It may be called by network management (NWM) if there is a
 * need to wait for NWM after all other functions in SYC_POSTDRV_PROLONG are  finished
 *******************************************************************************
 */
 
  __PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_SetNwmPostDrvFunc(bool (*ptr)(void))
{
    rba_SyC_States_PostDrive_SetNwmCallback(ptr);
}
  __PRAGMA_USE__CODE__syc__NormalSpeed__END

/**
 *******************************************************************************
 * Function for registering PreDrive prolong function of NWM.
 *
 * This function serves as an interface for registering an additional PostDrive
 * prolong function. It may be called by network management (NWM) if there is a
 * need to wait for NWM after all other functions in SYC_POSTDRV_PROLONG are  finished
 *******************************************************************************
 */
 
  __PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_SetNwmPreDrvFunc(bool (*ptr)(void))
{
    rba_SyC_States_Wait_SetNwmCallback(ptr);
}
  __PRAGMA_USE__CODE__syc__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function to check via user functions if there was any new CAN-wakeup event or any new second
 * wakeup source event and if there was a general new wakeup event
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_CheckCanWakeup(void)
{
    rba_SyC_ShutdownServices_CheckWakeup();
}
__PRAGMA_USE__CODE__syc__NormalSpeed__END

/*
 ***************************************************************************************************
 * Functions to register the user specific funtions to be called during shutdown.
 ***************************************************************************************************
 */
 
__PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_SetNwmShutdownFunc (bool (*ptr)(void))
{
    /* set shutdown function of NWM */
    SyC_ptrNwmShutdownFunc = ptr;
}
__PRAGMA_USE__CODE__syc__NormalSpeed__END

/*
 ***************************************************************************************************
 * Functions to register the user specific funtions to be called during shutdown.
 ***************************************************************************************************
 */
 
__PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_SetWakShutdownFunc(bool(*ptr) (void))
{
    /* set shutdown function to detect second wakeup source */
    SyC_ptrWakShutdownFunc = ptr;
}
__PRAGMA_USE__CODE__syc__NormalSpeed__END

/*
 ***************************************************************************************************
 * Functions to disable the stop counter. Dummy function
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__syc__LowSpeed__START
bool SyC_NoStrtStopCnt(uint32 Identifier_u32)
{
    PARAM_UNUSED(Identifier_u32);
    return FALSE;
}
__PRAGMA_USE__CODE__syc__LowSpeed__END

/**
 ***********************************************************************************************************************
 * Function to ignore the prolongation in SYC_PREDRV_NWM, if called by the application software
 *
 *
 ***********************************************************************************************************************
 */
void SyC_IgnoreNwmPreDrive(void)
{
    SyC_stIgnoreNwmPreDrive = SYC_IGNNWM_PREDRV_ACT;
}
/**
 ***********************************************************************************************************************
 * Function for triggering a SoftReset request in case of detecting a wakeup event
 *
 *
 ***********************************************************************************************************************
 */
  __PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_PreDrvWakeEventReqRst(void)
{
    if (SyC_stPreDrv > SYC_PREDRV_PROLONG)
    {  /* reaction only to wakeup events after PROLONG */
         Reset_SoftReset(RBA_SYC, RBA_SYC_RESET_RESTART, 0);
    }
}
 __PRAGMA_USE__CODE__syc__NormalSpeed__END

/**
 ***********************************************************************************************************************
 * Function to copy system state,this function is called by callout from rba_OsShell_OnChange_State_Hook in
 * background process.
 *
 ***********************************************************************************************************************
 */
  __PRAGMA_USE__CODE__syc__NormalSpeed__START
void SyC_CopyStates (void)
{
    /*Map system states from SysB to MEDC17 system sub state */
    switch(rba_SyC_States_GetCurrentState())
        {
            case RBA_SYC_STATES_WAIT:
            case RBA_SYC_STATES_PREPARE_DRIVE:
            case RBA_SYC_STATES_PREPARE_SHUTDOWN:
            {
                SyC_stMn  = SYC_PROC_EXEC;
                SyC_stSub = SYC_PREDRIVE;
            }
            break;

            case RBA_SYC_STATES_DRIVE:
            {
                SyC_stMn  = SYC_PROC_EXEC;
                SyC_stSub = SYC_DRIVE;
            }
            break;

            case RBA_SYC_STATES_POSTDRIVE:
            {
                SyC_stMn  = SYC_PROC_EXEC;
                SyC_stSub = SYC_POSTDRIVE;
            }
            break;

            case RBA_SYC_STATES_SHUTDOWN:
            {
                SyC_stMn   = SYC_SHUTDOWN;
                SyC_stSub  = SYC_POST_OS_EXIT;
            }
			break;

            default:
            {
                SyC_stSub  = SYC_UNKNOWN_STATE;
            }
			break;
        } /* end switch*/

        /*Map system states from SysB to MEDC17 system sub state old*/
        switch(rba_SyC_States_GetPreviousState())
        {
            case RBA_SYC_STATES_WAIT:
            case RBA_SYC_STATES_PREPARE_DRIVE:
            case RBA_SYC_STATES_PREPARE_SHUTDOWN:
            {
                SyC_stMnOld  = SYC_PROC_EXEC;
                SyC_stSubOld = SYC_PREDRIVE;
            }
            break;

            case RBA_SYC_STATES_DRIVE:
            {
                SyC_stMnOld  = SYC_PROC_EXEC;
                SyC_stSubOld = SYC_DRIVE;
            }
            break;

            case RBA_SYC_STATES_POSTDRIVE:
            {
                SyC_stMnOld  = SYC_PROC_EXEC;
                SyC_stSubOld = SYC_POSTDRIVE;
            }
            break;
            case RBA_SYC_STATES_SHUTDOWN:
            {
                SyC_stMnOld   = SYC_SHUTDOWN;
                SyC_stSubOld  = SYC_POST_OS_EXIT;
            }
			break;
			
            default:
            {
                SyC_stSubOld  = SYC_UNKNOWN_STATE;
            }
			break;

        } /* end switch*/
}
 __PRAGMA_USE__CODE__syc__NormalSpeed__END

/*
 *******************************************************************************************************************
 * hook for the integrator to execute very short code-sequences after ReIni & IniDrv                               *
 *******************************************************************************************************************
 */
 void rba_OsShell_OnChange_PreDrive2Drive_Hook(void)
 {
     SyC_stMn 		 = SYC_PROC_EXEC;
	 SyC_stSub       = SYC_DRIVE;
	 SyC_stMnOld     = SYC_PROC_EXEC;
 	 SyC_stSubOld    = SYC_PREDRIVE;
     SyC_tiDrv       = 0;
 }

/*
 *******************************************************************************************************************
 *  		   hook for the integrator to execute very short code-sequences 	                                   *
 *******************************************************************************************************************
 */

 void rba_OsShell_OnChange_Drive2PostDrive_Hook(void)
 {
     SyC_stMn 		 = SYC_PROC_EXEC;
	 SyC_stSub       = SYC_POSTDRIVE;
	 SyC_stMnOld     = SYC_PROC_EXEC;
 	 SyC_stSubOld    = SYC_DRIVE;
     SyC_tiPostDrv   = 0;
 }

/*
 *******************************************************************************************************************
 *             hook for the integrator to execute very short code-sequences  									   *
 *******************************************************************************************************************
 */
 void rba_OsShell_OnChange_PostDrive2Drive_Hook(void)
 {
     SyC_stMn 		 = SYC_PROC_EXEC;
	 SyC_stSub       = SYC_DRIVE;
	 SyC_stMnOld     = SYC_PROC_EXEC;
 	 SyC_stSubOld    = SYC_POSTDRIVE;
     SyC_tiDrv       = 0;
 }

/*
 *******************************************************************************************************************
 *              hook for the integrator to execute very short code-sequences 									   *
 *******************************************************************************************************************
 */
 void rba_OsShell_OnChange_PostDrive2PreDrive_Hook(void)
 {
 	 SyC_stMn 		 = SYC_PROC_EXEC;
 	 SyC_stSub       = SYC_PREDRIVE;
 	 SyC_stMnOld     = SYC_PROC_EXEC;
 	 SyC_stSubOld    = SYC_POSTDRIVE;
 	 SyC_tiPreDrv    = 0;
 }

/*
 *******************************************************************************************************************
 * 				hook for the integrator to execute very short code-sequences 									   *
 *******************************************************************************************************************
 */
 void rba_OsShell_OnChange_PreDrive2Shutdown_Hook(void)
 {
	 SyC_stMn        = SYC_SHUTDOWN;
	 SyC_stSub       = SYC_POST_OS_EXIT;
	 SyC_stMnOld     = SYC_PROC_EXEC;
	 SyC_stSubOld    = SYC_PREDRIVE;
 }