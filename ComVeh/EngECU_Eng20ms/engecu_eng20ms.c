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
/* global types */
#include "common.h"

/* module interface */
#include "engecu_eng20ms_inf.h"
#include "engecu_eng20ms_priv.h"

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

__PRAGMA_USE__comcil__20ms__RAM__s32__START
static SrvX_DebounceState_t stAppNOvrdState;   /* Declaration of Debounce structure  */
static SrvB_SWTmrS16 tmrEng20msTmrAftInit;
__PRAGMA_USE__comcil__20ms__RAM__s32__END

__PRAGMA_USE__comcil__20ms__RAM__x8__START
static bool   stTSCTimeout;           /* Keep timeout brake info */
static bool   stFlConsOV;              /* Status for fuel consumption overflow is set TRUE if
                                         counter > 7FFE and keeps set until next driving cycle */
static bool   stNOvrdStrt;             /* Engine speed influence start status */
static bool   stClntNOvrd;             /* variable for debounced status for Clnt delay */
__PRAGMA_USE__comcil__20ms__RAM__x8__END

#if (HEVTYP_SY == 0)
__PRAGMA_USE__comcil__20ms__RAM__x16__START
static sint16  tmrAltIODeb;
__PRAGMA_USE__comcil__20ms__RAM__x16__END
#endif /* (HEVTYP_SY == 0) */

__PRAGMA_USE__comcil__20ms__RAM__x16__START
static sint16 tmrGlwLmp;                /* Timer for delay, Glow Lamp */
__PRAGMA_USE__comcil__20ms__RAM__x16__END


__PRAGMA_USE__comcil__20ms__RAM__x32__START
static sint32 tmrClntNOvrd;            /* Timer for delay, Coolant temperature */
__PRAGMA_USE__comcil__20ms__RAM__x32__END


/**
 ***************************************************************************************************
 * EngECU_Eng20ms_Proc_Ini.
 *
 * Initialisation of all the EngECU messages which are sent in 20msec scheduler.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Eng20ms_Proc_Ini(void)
{
    /* Initialise the static variables */
    initValueRAM (FALSE ,&stTSCTimeout );      /* Electronic gearbox control timeout status */
    initValueRAM (FALSE ,&stFlConsOV );        /* Initialise fuel consumption overflow status */
    initValueRAM (FALSE ,&stNOvrdStrt );       /* Initialise engine speed influence start status */
    initValueRAM (FALSE ,&stClntNOvrd );       /* Init for debounced status for Clnt delay */
    #if (HEVTYP_SY == 0)
    initValueRAM (0 ,&tmrAltIODeb );           /* Init for timer initialisation */
    #endif /* (HEVTYP_SY == 0) */

    /* Initialise 20msec scheduled send messages */
    initValueRAM (0 ,&Com_stClthOut );
    initValueRAM (0 ,&Com_stBrkTOut );
    initValueRAM (0 ,&Com_stBrkIntvErr );

    initValueRAM (PRC_ZERO ,&Com_rNOvrd );            /* Engine speed influence */
    initValueRAM (PRC_ZERO ,&Com_rIncrRmn );          /* Integral transmission intervention */
    initValueRAM (FALSE    ,&Com_stFlConsOvrFlw );    /* Status of Fuel consumption counter overflow */
    initValueRAM (0        ,&Com_stEng );             /* Engine status */
    initValueRAM (0        ,&Com_stTraOvrd );         /* Transmission override status */
    initValueRAM (FALSE    ,&Com_stNEngDes );         /* Desired engine speed priority status */
    initValueRAM (0        ,&Com_stNOvrd );           /* status of current engine speed influence */
    #if (CMBTYP_SY == CMBTYP_DS)
    initValueRAM (0        ,&Com_stGlwLmp );          /* Glow Lampe status */
    #endif

    /* Initialisation of debounce structure with suitable Init values */
    SrvX_DebounceInit(&stAppNOvrdState, FALSE, FALSE);

    initValueRAM (0        ,&Com_pCACDs );           /* Boost Pressure */

    initValueRAM (CRCTL_STMCH_MAINSWITCHOFF , &Com_stCrCtlDspl ); /* Auxiliary CrCtl status initialization */
    initValueRAM (FALSE, &Com_stGapChngDspl );                    /* Gap Change Display Initialization */
    initValueRAM (0    , &Com_stSoundActr ); /* Status of actuator Test for vehicle speaker actuator */
    /* Start the Time gap change Timer */
    SrvB_StartSWTmrS16 (&tmrEng20msTmrAftInit);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_Proc
 *
 * This is a 20msec process, which updates the EngECU 20msec scheduled send messages.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_Eng20ms_Proc(void)
{
    /* Calculation for Clutch switch Status */
    Com_stClthOut = EngECU_Eng20ms_Clth_inl();

    /* Calculation for Timeout brake message */
    Com_stBrkTOut = EngECU_Eng20ms_BrkTOut_inl();

    /* Error status of brake torque intervention */
    Com_stBrkIntvErr = EngECU_Eng20ms_BrkIntvErr_inl();

    /* Engine speed influence */
    Com_rNOvrd = EngECU_Eng20ms_NOvrd_inl();

    /* Update the CAN tx message with Feedback torque-integral transmission intervention */
    Com_rIncrRmn = EngECU_Eng20ms_IncrRmn_inl();

    /* Get the status of Fuel consumption counter overflow */
    Com_stFlConsOvrFlw = EngECU_Eng20ms_FlConsOvrFlw_inl();

    /* Update the Engine status */
    EngECU_Eng20ms_GetEngSt_inl();

    /* Get the standardised Boost pressure for display */
    Com_pCACDs = EngECU_Eng20ms_CACDs_inl();

    /* Auxiliary CrCtl status */
    Com_stCrCtlDspl = EngECU_Eng20ms_stCrCtlDspl_inl();

    /* Gap Change Display */
    Com_stGapChngDspl = EngECU_Eng20ms_stGapChngDspl_inl();

    /* Get the status of system lamp for DS and GS */
    EngECU_Eng20ms_SysLmp_inl();

#if (CMBTYP_SY == CMBTYP_GS)
    /* For DS Com_stErrLmpSVS.6 should be 0 all the time. OPL D1559 */
    Com_stErrLmpSVS = ErrLmp_stSVS;
#endif

    /* Get the status of actuator Test for vehicle speaker actuator */
    Com_stSoundActr = EngECU_Eng20ms_stSoundActr_inl();

#if (CMBTYP_SY == CMBTYP_DS)
    /* For DS, Glow Lamp signal updation w.r.t to T15 */
    Com_stGlwLmp = EngECU_Eng20ms_stGlwLmp_inl();
#endif

}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_Clth_inl
 *
 * This function updates the Clutch switch Status to be sent over CAN. Com_stClthOut corresponds
 * to the inverted value of Clth_stIntDebVal.0 (status clutch openly). The switch Com_swtClthDisbl_C
 * can be applied to suppress dispatching the clutch switch.
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  Clutch switch Status
 * \seealso SrvB_GetBit
 ***************************************************************************************************
 */

static inline bool EngECU_Eng20ms_Clth_inl(void)
{
    /* Check for the Disable Clutch Status */
    if (Com_swtClthDisbl_C != FALSE)
    {
        return (FALSE) ;
    }
    else
    {
        /* Return the Clutch Status if open or closed */
        return (!(SrvB_GetBit(Clth_stIntDebVal,CLTH_ST_OPN_BP)));
    }
}

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_BrkTOut_inl
 *
 * This function evaluates for Timeout of brake message to be sent over CAN. Com_stBrkTOut is set
 * to 1 if at least once in the driving cycle a time-out of the brake 1 or ESP01 message was
 * announced by the FId_ComBrkTOut. The bit is set only after a restart (Term. 15) again on 0.
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  TRUE  if there is a timeout error for BRK1 frame.
 * \seealso DSM_GetDscPermission
 ***************************************************************************************************
 */

static inline bool EngECU_Eng20ms_BrkTOut_inl(void)
{
    /* Check if there is a Timout of BRK1 frame */
    if( !DSM_GetDscPermission(FId_ComBrkTOut) )
    {
        stTSCTimeout = TRUE;
    }

    return(stTSCTimeout);
}

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_BrkIntvErr_inl
 *
 * This function evaluates for Error status of brake torque intervention to be sent over CAN.
 * Com_stBrkIntvErr is set to 1, if one of these conditions is fulfilled: VMSI_stTCS.11 set,
 * interference cannot be converted (completely) or VMSI_stDCS.11 set, interference cannot be
 * converted (completely) or VMSI_swtSlipCtl is 0 (ASR- and MSR- interference is not activated).
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  Status of brake torque intervention.
 * \seealso SrvB_GetBit
 ***************************************************************************************************
 */

static inline bool EngECU_Eng20ms_BrkIntvErr_inl(void)
{
    bool stBrkIntvErr;

    /* Return the Status from the Vehicle Motion Stability Intervention */
    stBrkIntvErr = ( (SrvB_GetBit(VMSI_stTCS, VMSI_STTCS_PARTLY_BP) ||
                     SrvB_GetBit(VMSI_stDCS, VMSI_STDCS_PARTLY_BP) || (VMSI_swtSlipCtl == 0)) );

    /* Master/Slave specific handling (only for GS Master/Slave concept!) */
    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    /* Master ECU */
    if (HESrv_stMSid == HESRV_MASTER)
    {
        /* calculate brake intervention error status depending on status of Master and Slave ECU */
        stBrkIntvErr |= Com_stBrkIntvErrSlvRx;
        /* slave brake intervention error status not used, set to 0 */
        Com_stBrkIntvErrSlvTx = 0;
    }
    /* Slave ECU */
    else if (HESrv_stMSid == HESRV_SLAVE)
    {
        /* write slave value => is transmitted to master ECU */
        Com_stBrkIntvErrSlvTx = stBrkIntvErr;
    }
    /* Single ECU */
    else
    {
        /* slave brake intervention error status not used, set to 0 */
        Com_stBrkIntvErrSlvTx = 0;
    }
    #endif

    return (stBrkIntvErr);
}

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_NOvrd_inl
 *
 * The function returns the information about the engine speed influence based on the coolent
 * temperature and the vehicle velocity. repacement values Com_rNOvrdDfl2_C and Com_rNOvrdDfl1_C
 * are updated in case of any error conditions or due to any range errors.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Engine speed influence(rNOvrd)
 * \seealso SrvX_DebounceSetparam SrvX_Debounce DSM_GetDscPermission
 *          SrvB_GetBit SrvB_SetBit SrvB_ClrBit
 ***************************************************************************************************
 */

static inline sint16 EngECU_Eng20ms_NOvrd_inl(void)
{
    SrvX_DebounceParam_t NOvrdDebParStr;    /* Debounce parameter structure */
    sint16 rNOvrd;        /* local variable for engine speed influence information */
    bool   stAppNOvrd;    /* local variable for debounced status for AccPed */

    /* Check done just to reduce the runtime */
    if (SrvB_GetBit(Com_stNOvrd, COM_STNOVRD_APPERR_BP) == FALSE)
    {
        /* init Debounce parameter for AccPed delay */
        SrvX_DebounceSetparam(&NOvrdDebParStr, 0, Com_tiAppNOvrdDel_C);

        stAppNOvrd = SrvX_Debounce((bool)(APP_r > Com_rAppNOvrdMax_C),
                                   &stAppNOvrdState,
                                   &NOvrdDebParStr,
                                   DT );

        if ( stAppNOvrd && (StSys_stStrt == STSYS_STRTDONE))
        {
            /* set Bit0 of Com_stNOvrd for whole driving cycle */
            SrvB_SetBit(Com_stNOvrd, COM_STNOVRD_APPERR_BP);
        }
    }

/* Update Com_tEngTemp depending on the CMBTYP_SY with EngDa_tFld[] or CEngDsT_t */
#if (CMBTYP_SY == CMBTYP_DS)
    {
        Com_tEngTemp = EngDa_tFld[Com_tEngTemp_C];
    }
#else
    {
        Com_tEngTemp = CEngDsT_t;
    }
#endif

    /* Check done just to optimise the runtime */
    if ( stNOvrdStrt == FALSE)
    {
        if ((StSys_stStrt == STSYS_STRT )
             && (   (Com_tEngTemp  < Com_tClntNOvrdStrtMin_C)
                 || (Com_tEngTemp  > Com_tClntNOvrdStrtMax_C)
                 || (Air_tCACDs > Com_tAirNOvrdMax_C)
                 || (EnvP_p     < Com_pEnvPNOvrdMin_C)
                 || (DSM_GetDscPermission(FId_ComNOvrdErr) == FALSE)
                 )
            )
        {
            /* set stNOvrdStrt to TRUE for whole driving cycle */
            stNOvrdStrt = TRUE;
        }
    }

    if (stClntNOvrd == FALSE)
    {
        stClntNOvrd = SrvX_TrnOnDly( (bool)(Com_tEngTemp > Com_tClntNOvrdMax_C),
                                    &tmrClntNOvrd,
                                    Com_tiClntNOvrdDel_C,
                                    (DT/TIME_DT_10MS)
                                   );
    }

    if ( stClntNOvrd || stNOvrdStrt || (DSM_GetDscPermission(FId_ComNOvrdClntTErr) == FALSE))
    {
        /* set Bit1 of Com_stNOvrd */
        SrvB_SetBit(Com_stNOvrd, COM_STNOVRD_CLNTERR_BP);
    }
    else
    {
        /* clear Bit1 of Com_stNOvrd */
        SrvB_ClrBit(Com_stNOvrd, COM_STNOVRD_CLNTERR_BP);
    }

    /* Calculate Com_rNOvrd */
    rNOvrd = SrvX_IpoMapS16S16(Com_tEngTemp, VehV_v, Com_rNOvrd_MAP);
    /* Update the Measurement point for engine speed influence information */
    Com_rNOvrdMap_mp = rNOvrd;

    if ( SrvB_GetBit(Com_stNOvrd, COM_STNOVRD_CLNTERR_BP) != FALSE )
    {
        /* Bit1 of Com_stNOvrd is set, send replacement value 2 */
        rNOvrd = Com_rNOvrdDfl2_C;
    }
    else if ( SrvB_GetBit(Com_stNOvrd, COM_STNOVRD_APPERR_BP) != FALSE )
    {
        /* Bit0 of Com_stNOvrd is set, send replacement value 1 */
        rNOvrd = Com_rNOvrdDfl1_C;
    }
    else
    {
        /* nothing to do */
    }

    /* return the engine speed influence information */
    return (rNOvrd);
}

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_IncrRmn_inl
 *
 * This function updates the Feedback torque-integral transmission intervention to be sent over CAN.
 * The feedback torque-integral transmission intervention is formed by Gasoline engines and Diesel
 * engines on the basis of the engine-specific differences differently.
 * a) Vehicle with diesel engine:
 *    Tra_rIncFree is written on Com_rIncrRmn and is sent over CAN.
 * b) Vehicle with Gasoline engine:
 *    The minimum between SpdGov_rIncrRmn and Tra_rIncFree is sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Feedback torque-integral transmission intervention to be sent over CAN.
 * \seealso
 ***************************************************************************************************
 */

static inline sint16 EngECU_Eng20ms_IncrRmn_inl(void)
{
    sint16 rIncrRmn;

    /* Check if the engine type is Gasoline */
    #if (CMBTYP_SY == CMBTYP_GS)
    {
        /*The minimum between SpdGov_rIncrRmn and Tra_rIncFree is written on Com_rIncrRmn */
        rIncrRmn = SrvB_Min (SpdGov_rIncrRmn , Tra_rIncFree );

    }


    /* For Diesel engines */
    #else
    {
        /* Send the Percentage value of the Free Integral torque over CAN */
        rIncrRmn = Tra_rIncFree;
    }

    #endif

    /* Return the Feedback torque-integral transmission intervention to be sent over CAN */
    return (rIncrRmn);
}

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_FlConsOvrFlw_inl
 *
 * This function updates the Status of Fuel consumption counter overflow to be sent over CAN.
 * Com_stFlConsOvrFlw indicates at least once the engine management control unit-fuel consumption
 * counter has overrun. Com_stFlConsOvrFlw is deleted only by recent initialization again.
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  TRUE  if fuel consumption counter overflows at least once.
 * \retval  FALSE if no overflow.
 * \seealso Frm_PhyConvINT2CAN
 ***************************************************************************************************
 */

static inline bool EngECU_Eng20ms_FlConsOvrFlw_inl(void)
{
    /* Local variable for consumption signal */
    uint32 volTot;

    /* Converting FlSys_volFlConsDspl into CAN-format */
    volTot  = Frm_PhyConvINT2CAN(FlSys_volFlConsDspl,
                                 Com_ConvVolFl.rSlp_C,
                                 Com_ConvVolFl.volOfs_C,
                                 FACT_RES_REV,
                                 FLCONS2_RES_REV);

    /* Set OV-bit if signal range is larger than signal length or OV-Bit was set once */
    stFlConsOV = ( bool)((volTot > ((1<<COM_FLCONS_LNGTH)-1)) || stFlConsOV );

    /* Return the status of Fuel consumption counter overflow */
    return (stFlConsOV);
}


/**
 ***************************************************************************************************
 * EngECU_Eng20ms_GetEngSt_inl
 *
 * This function updates the Engine running status to be sent over CAN.
 * For non-hybrid vehicles Com_stEng.0 is updated !AltIO_st and Com_stEng.1 is updated with
 * !AltIO_st after a delay of Com_tiEngRun_C.
 * For hybrid vehicles Com_stEng.0 is updated T15_st and Com_stEng.1 is updated with CoPOM_stMnStExtd.8
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_GetBit  SrvB_StartSWTmrS16  SrvB_TestSWTmrS16  SrvB_DiffSWTmrS16
            SrvB_StopSWTmrS16  SrvB_PutBit
 ***************************************************************************************************
 */

static inline void EngECU_Eng20ms_GetEngSt_inl(void)
{
    #if (HEVTYP_SY == 0)

    bool  bAltIODeb;      /* Debounced Status of the AltIO_st */

    /* Implementation of Com_stEng.0 for non-hybrid variants */
    SrvB_PutBit(Com_stEng, COM_STENG_NRM_BP, (AltIO_st == FALSE));

    /* debounce for !AltIO_st */
    bAltIODeb = (bool)SrvX_TrnOnDly((AltIO_st == FALSE),
                                      &tmrAltIODeb,
                                      Com_tiEngRun_C,
                                      (sint16)(DT/TIME_DT_10MS));

    /* Implementation of Com_stEng.1 for non-hybrid variants */
    SrvB_PutBit(Com_stEng, COM_STENG_RUN_BP, bAltIODeb);

    #else

    /* Implementation of Com_stEng.0 for all hybrid variants */
    SrvB_PutBit(Com_stEng, COM_STENG_NRM_BP, (T15_st != FALSE));

    /* Implementation of Com_stEng.1 for all hybrid variants */
    SrvB_PutBit(Com_stEng, COM_STENG_RUN_BP, SrvB_GetBit(CoPOM_stMnStExtd, 8));

    #endif /* (HEVTYP_SY == 0) */

}

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_CACDs_inl
 *
 * This function updates the Down stream Boost pressure to be sent over CAN.
 * The Standardized Boost pressure display for the Bi turbo-engine (GS) is provided with the CAN
 * frame ENG7. The selection of Boost pressure Air_pCACDs or the optimized Boost pressure
 * AirSys_pCACDsNrm is done through an application switch Com_swtCACDsSel_C and it should be sent
 * over CAN through Com_pCACDs. And for DS, always Air_pCACDs is written on Com_pCACDs.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Down stream Boost pressure to be sent over CAN.
 * \seealso
 ***************************************************************************************************
 */

static inline sint16 EngECU_Eng20ms_CACDs_inl(void)
{
    /* Local variable for standardised Boost pressure */
    sint16 pCACDs;

    /* Check if the engine type is Gasoline */
    #if (CMBTYP_SY == CMBTYP_GS)
    {
        /* Check the selected value through application switch */
        if (Com_swtCACDsSel_C != FALSE)
        {
            /* Send the down stream optimized Boost pressure over CAN */
            pCACDs  =  AirSys_pCACDsNrm;
        }
        else
        {
            /* Send the down stream Boost pressure over CAN */
            pCACDs  =  Air_pCACDs;
        }
    }

    /* For Diesel engines */
    #else
    {
        /* Send the down stream Boost pressure over CAN */
        pCACDs  =  Air_pCACDs;
    }

    #endif

    /* Return the down stream Boost pressure to be sent over CAN */
    return (pCACDs);
}

/*
 ***************************************************************************************************
 * EngECU_Eng20ms_stCrCtlDspl_inl
 *
 * This function updates CrCtl_stCrCtlDspl
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  status of CrCtl
 * \seealso
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng20ms_stCrCtlDspl_inl(void)
{
    uint8 stCrCtl;
    uint8 stCrCtlDspl;

    /* Retrieve the current state of the CrCtl */
    stCrCtl = ACCI_stCrCtl & COM_ACCI_STMSK;

    /* Update the interface upon the CrCtl state information */
    switch(stCrCtl)
    {
        case ACCI_INACTIVE:
        {
            if (CrCtl_st == CRCTL_STMCH_MAINSWITCHOFF)
            {
                stCrCtlDspl = CRCTL_STMCH_MAINSWITCHOFF;
            }
            else
            {
                stCrCtlDspl = COM_CRCTL_PASSIVE;
            }
            break;
        }

        case ACCI_ACTIVE:
        {
            stCrCtlDspl = COM_CRCTL_ACTIVE;
            break;
        }

        case ACCI_OVERRIDE:
        {
            stCrCtlDspl = COM_CRCTL_OVERRIDE;
            break;
        }

        case ACCI_LOCKED:
        default:
        {
            stCrCtlDspl = COM_CRCTL_ERROR;
            break;
        }
    }

    return (stCrCtlDspl);
}

/*
 ***************************************************************************************************
 * EngECU_Eng20ms_stCrCtlDspl_inl
 *
 * This function updates Com_stGapChngDspl
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  status of CrCtl
 * \seealso
 ***************************************************************************************************
 */

static inline bool EngECU_Eng20ms_stGapChngDspl_inl(void)
{
    bool stGapChngDspl;

    /* Check whether the timer is running */
    if ( (SrvB_TestSWTmrS16 (&tmrEng20msTmrAftInit)) == FALSE )
    {
        /* Check for the threshold level */
        if ( SrvB_DiffSWTmrS16 (&tmrEng20msTmrAftInit) >= Com_tiGapChngDspl_C )
        {
            /* Stop the timer if the time is elapsed */
            SrvB_StopSWTmrS16 (&tmrEng20msTmrAftInit);
            /* Update the Gap Information */
            stGapChngDspl = FALSE;
        }
        else
        {
            /* Update the Gap Information */
            stGapChngDspl = TRUE;
        }
    }
    else
    {
        /* Update the Gap Information */
        stGapChngDspl = FALSE;
    }

    return (stGapChngDspl);
}

/**
 ***************************************************************************************************
 * EngECU_Eng20ms_SysLmp_inl
 *
 * This function updates the status of system lamp (Com_stSysLmp) for DS and GS to be sent over CAN.
 * For GS: The status of System Lamp is taken from Error Lamp status (ErrLmp_stSVS.6).
 * For DS: The status of System Lamp is taken from Glow Lamp powerstage output (GlwLmp_stCANOut).
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_PutBit  SrvB_GetBit
 ***************************************************************************************************
 */

static inline void EngECU_Eng20ms_SysLmp_inl(void)
{
    /* Get the status of system lamp for GS */
    #if (CMBTYP_SY == CMBTYP_GS)
    {
        /* For GS Com_stSysLmp.0 should be updated with ErrLmp_stSVS.6 for ENG06 */
        SrvB_PutBit(Com_stSysLmp, COM_STSYSLMP_BP, (SrvB_GetBit(ErrLmp_stSVS, 6)));
    }
    #endif

    /* Get the status of system lamp for DS */
    #if (CMBTYP_SY == CMBTYP_DS)
    {
        /* For DS Com_stSysLmp.0 should be updated with GlwLmp_stCANOut.0 */
        Com_stSysLmp = GlwLmp_stCANOut;
    }
    #endif
}


/*
 ***************************************************************************************************
 * EngECU_Eng20ms_stSoundActr_inl
 *
 * This function updates Com_stSoundActr
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  status of Sound Actuator test
 * \seealso
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng20ms_stSoundActr_inl(void)
{
    uint8 stSoundActr;
    /* Check the status of the actuator test for sound-actuator */
    if( ATS_GetStatus(ATS_Com_stSoundActr) == ATS_ST_ACT )
    {
        /* the test is active, so we do the substitution */
        ATS_SubsVal8(&stSoundActr, ATS_Com_stSoundActr);
    }
    else
    {
        /* else the test is not active, report the end of actuator test */
        stSoundActr = 0;
    }
    return (stSoundActr);
}

/*
 ***************************************************************************************************
 * EngECU_Eng20ms_stGlwLmp_inl
 *
 * This function updates Com_stGlwLmp, which is the glow lampe status
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Preglow-status
 * \see also
 ***************************************************************************************************
 */

#if (CMBTYP_SY == CMBTYP_DS)
static inline uint8 EngECU_Eng20ms_stGlwLmp_inl(void)
{
    bool stT15;
    uint8 stGlwLmp;

    /* T15 ON delayed by Com_tiGlwLmpDlyMax_C */
    stT15 = (bool)SrvX_TrnOnDly(T15_st,
                                &tmrGlwLmp,
                                Com_tiGlwLmpDlyMax_C,
                                (sint16)(DT/TIME_DT_10MS));

    stGlwLmp = ( (SrvB_GetBit(GlwLmp_st, 0)) || (!stT15) );
    return (stGlwLmp);
}
#endif
