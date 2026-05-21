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
#include "engecu_eng100ms_inf.h"
#include "engecu_eng100ms_priv.h"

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


/**
 ***************************************************************************************************
 * EngECU_Eng100ms_Proc_Ini.
 *
 * Initialisation of all the EngECU messages which are sent in 100msec scheduler.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Eng100ms_Proc_Ini(void)
{
    /* Initialise the 100ms scheduled CAN frame send messages */
    Com_numCyl = EngECU_Eng100ms_numCyl_inl();

    /* initialize with init value */
    initValueRAM(1  ,&Com_dOilTOut);

    /* Get the Engine Combustion Type information */
    Com_dEngTyp = Com_dEngTyp_C;

    /* Get the Engine displacement (cubic capacity) information */
    Com_volCubCap = Com_volCubCap_C;

    /* Get the information about Air intake induction system */
    Com_dAirIndSys = Com_dAirIndSys_C;

    /* Get the Maximum engine power information */
    Com_pwrEngMax = EngDa_pwrEngHi ;


    /* Update the interface messages as described in calibration parameters.             *
     * This is done since the MCOP doesnot allow the calib param to be configured in ACE */
    EngECU_Eng100ms_ENGCOD01_inl();

    /* init AC-compressor status (Off) */
    initValueRAM(0  ,&Com_stACCmprOff);

    /* Init status of air compressor */
    initValueRAM(COM_AIRC_NOINTV  ,&Com_stAirCIntv);

    /* Initialise the Driving Cycle status */
    SrvB_PutBit(Com_stCycl, COM_STCYCL_DRV_BP, FALSE);

    /* Initialise the Normed Trip status */
    SrvB_PutBit(Com_stCycl, COM_STCYCL_NRMTRP_BP, FALSE);

    /* Initialise Warm Up cycle status */
    SrvB_PutBit(Com_stCycl, COM_STCYCL_WRMUP_BP, FALSE);

    /* Initialise the Calculated load value PID$04 */
    initValueRAM(0  ,&Com_dLoadValCalc);

    /* Initialise the Engine Coolant Temperature PID$05 */
    initValueRAM(0  ,&Com_dEngCT);

    /* Initialise the Absolute Throttle Position PID$11 */
    initValueRAM(0  ,&Com_dThrPosAbs);

    /* Initialise the Absolute Load Value PID$43 */
    initValueRAM(0  ,&Com_dLoadValAbs);

    /* Initialise the Absolute Pedal Position PID$49 */
    initValueRAM(0  ,&Com_dAPPAbs);

    /* Get Info about the Representation factor for engine torque */
    EngECU_Eng100ms_Trq_inl();

    /* Get Info about the status of Double Torque */
    EngECU_Eng100ms_DblTrq_inl();

    /*Initialise Speed Warning */
    initValueRAM(0  ,&Com_stAvusWarn);

    /*Initialise status about minimum trip conditions */
    initValueRAM(0 ,&Com_stOBDMinTrp);

    /*Initialise heating pump postdrive time */
    initValueRAM(0 ,&Com_tiHtgPmpPostDrv);

    /*Initialise economic gear shift display status */
    initValueRAM(0 ,&Com_stGearShftDsplEco);

    /*Initialise the neutral condition for MO_Kuehlmittel_Temp */
    initValueRAM(0 ,&Com_stEngTErr);

    /*Initialise  MO_QBit_Kuehlmittel_Temp */
    initValueRAM(0 ,&Com_stEngTQBit);

    /*Initialise MO_Kuehlmittel_Temp with init value as per can matrix */
    initValueRAM(254 ,&Com_tEngT);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_Eng100ms_Proc
 *
 * This is a 100msec process, which updates the EngECU 100msec scheduled send messages.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Eng100ms_Proc(void)
{
    /* send oil temperature */
    Com_dOilTOut = EngECU_Eng100ms_dOilTOut_inl();

    /* Get the Engine displacement (cubic capacity) information */
    Com_volCubCap = Com_volCubCap_C;

    /* Get the information about Air intake induction system */
    Com_dAirIndSys = Com_dAirIndSys_C;

    /* Get the Maximum engine power information */
    Com_pwrEngMax = EngDa_pwrEngHi ;


    /* Get the PID$04 Calculated Laod Value*/
    Com_dLoadValCalc = (uint8)Signals_Get( Com_FrzFrmEnv_CA[COM_PID_0x04_BP]
                                        , SIGNALS_NORM_CAN
                                        );
    /* Get the PID$05 Engine Coolant Temperature */
    Com_dEngCT = (uint8)Signals_Get( Com_FrzFrmEnv_CA[COM_PID_0x05_BP]
                                        , SIGNALS_NORM_CAN
                                        );
    /* Get the PID$11 absolute throttle Position */
    Com_dThrPosAbs = (uint8)Signals_Get( Com_FrzFrmEnv_CA[COM_PID_0x0B_BP]
                                        , SIGNALS_NORM_CAN
                                        );

#if (CMBTYP_SY == CMBTYP_GS)
    /* Get the PID$43 absolute load value for Gasoline Systems */
    Com_dLoadValAbs = (uint16)Signals_Get( Com_FrzFrmEnv_CA[COM_PID_0x2B_BP]
                                          , SIGNALS_NORM_CAN
                                          );
#else
    /* Set the absolute load Value to 0xFFFF for Diesel Systems */
    Com_dLoadValAbs = COM_NOPID_DS;
#endif

    /* Get the PID$49 absolute accelerator pedal position */
    Com_dAPPAbs = (uint8)Signals_Get( Com_FrzFrmEnv_CA[COM_PID_0x31_BP]
                                        , SIGNALS_NORM_CAN
                                        );

    /* Get infor about status of air compressor*/
    Com_stAirCIntv = EngECU_Eng100ms_stAirCIntv_inl();

    /* Update the status of Driving Cycle information */
    EngECU_Eng100ms_stDrvCycl_inl();

    /* Update the status of Normed Trip */
    EngECU_Eng100ms_stNrmTrp_inl();

    /* Update the status of EVAP dominator */
    EngECU_Eng100ms_stEvapCycl_inl();

    /* Get the Warm Up Cycle status */
    EngECU_Eng100ms_WrmCycl_inl();

    /*Get the Speed Warning information */
    EngECU_Eng100ms_SpdWarn_inl();

    EngECU_Eng100ms_stOBDMinTrp_inl();

    EngECU_Eng100ms_tiHtgPmpPostDrv_inl();

    EngECU_Eng100ms_stGearShftDsplEco_inl();

    /* Update of Kuehlmitteltemperatur */
    EngECU_Eng100ms_tEngT_inl();

    /* Update of Qualifizierungsbit für die Kühlmitteltemperatur, */
    EngECU_Eng100ms_stEngTQBit_inl();

}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * EngECU_Eng100ms_Trq_inl
 *
 * This function updates the Representation factor for engine torque in message Com_facTrq.
 * Com_facTrq  updates based on Com_facTrq_C.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_Trq_inl(void)
{
    switch(Com_facTrq_C)
    {

        case COM_FACTRQ_05:
        {
            Com_facTrq = COM_FACTRQCAN_ONE;
            break;
        }
        case COM_FACTRQ_ONE:
        {
            Com_facTrq = COM_FACTRQCAN_TWO;
            break;
        }
        case COM_FACTRQ_TWO:
        {
            Com_facTrq = COM_FACTRQCAN_THREE;
            break;
        }

        default:
        {
            Com_facTrq = COM_FACTRQCAN_ZERO;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * EngECU_Eng100ms_numCyl_inl
 *
 * This function updates the Number of cylinders information for transmission on CAN.
 * Epm_numCyl is equal to the CAN value till 12, for other values it follows as below:
 * Epm_numCyl = 15: CAN value = 13
 * Epm_numCyl = 16: CAN value = 14
 * Epm_numCyl = 18: CAN value = 15
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  The Number of cylinders information
 * \seealso SrvB_Min
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng100ms_numCyl_inl(void)
{
    const uint8 dnumCylCompu[COM_MAXNUMCYLCOMPU] = { COM_NUMCYLCOMPU };

    /* The number of cylinders information is obtained from Epm_numCyl */
    return (dnumCylCompu[SrvB_Min(Epm_numCyl,(COM_MAXNUMCYLCOMPU-1))]);
}

/**
 ***************************************************************************************************
 * EngECU_Eng100ms_ENGCOD01_inl
 *
 * This function updates the messages which are sent over CAN through ENGCOD01 frame.
 * Since the calibration parameters are not configurable in ACE, this method is followed as a
 * a temporary solution until the MCOP problem is solved.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_ENGCOD01_inl(void)
{
    /* Update the Injection type of engine as described in the calibration parameter */
    Com_dInjTyp   = Com_dInjTyp_C;

    /* Update the Engine coding information as described in the calibration parameter */
    Com_dEngCod   = Com_dEngCod_C;

    /* Update the Engine GearBox coding information as described in the calibration parameter */
    Com_dGbxCod   = Com_dGbxCod_C;

    /* Update the Type of Exhaust gas as described in the calibration parameter */
    Com_dExhTyp   = Com_dExhTyp_C;
}

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng100ms_dOilTOut_inl
 * Function description : Oil temperature calculation for transmission over CAN.
 *
 * Input messages       : Name                    Description
 *                        Oil_tPULS               Oil temperature
 *                        Oil_stTempTime          status that indicates an init or no value
 *                                                in Oil DE
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        dOilTOut                Oil temperature
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng100ms_dOilTOut_inl(void)
{
    uint8  dOilTOut;

    /* check for init or "no value" bit set in Oil_stTempTime or if there is an error in
       plausibilisation of oil temperature time */
    if ( SrvB_GetBit(Oil_stTempTime, OIL_STTEMPTIME_INIT_BP) != FALSE )
    {
        /* set dOilTOut to init value */
        dOilTOut = 1;
    }
    else if ( SrvB_GetBit(Oil_stTempTime, OIL_STTEMPTIME_NOVALUE_BP) != FALSE )
    {
        /* set dOilTOut to no value */
        dOilTOut = 0;
    }
    else if ( DSM_GetDscPermission(FId_ComOilTErrVal) == FALSE )
    {
        /* set dOilTOut to error value */
        dOilTOut = 0xFF;
    }
    else
    {
        /* calculate the oil temperature to be sent over CAN */
        dOilTOut = (uint8)Frm_PhyConvINT2CAN(Oil_tPULS,
                                             Frm_0x01_cs32,
                                             Frm_tTempCels_60,
                                             FACTOR_ONE,
                                             TEMP_RES_REV);
    }

    /* return the calculated oil temperature */
    return (dOilTOut);
}


/**
 ***************************************************************************************************
 * EngECU_Eng100ms_stAirCIntv_inl
 *
 * This function updates the air compressor status information to be sent over CAN. The message
 * Com_stAirCIntv is updated with one of the below status:-
 * COM_AIRC_NOINTV(0), COM_AIRC_OFF(1), COM_AIRC_TRQRED(2), COM_AIRC_HOTLMP(3)
 * Com_stACCmprOff message is also updated with inverted value of AirC_stCmpr
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  stAirCIntv
 * \seealso SrvB_GetBit
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng100ms_stAirCIntv_inl(void)
{
    uint8 stAirCIntv;    /* local variable for updating the AC-compressor status */

    /* Update the AC-compressor status (Off) information */
    Com_stACCmprOff = (!AirC_stCmpr);

    /* Check if hot lamp pre-warning status is true */
    if (SrvB_GetBit(FanCtl_stHotLmp, FANCTL_HOTLMPWRN) == FALSE )
    {
        /* Check for AC-compressor status (Off)*/
        if (Com_stACCmprOff == 0)
        {
            if (AirC_stCmprRedTrq == 0)
            {
                /* update status as no intervention */
                stAirCIntv = COM_AIRC_NOINTV;
            }
            else
            {
                /* update status as Air conditioning compressor performance reduced */
                stAirCIntv = COM_AIRC_TRQRED;
            }
        }
        else
        {
            /* AC-compressor status is Off */
            stAirCIntv = COM_AIRC_OFF;
        }
    }
    else
    {
        /* Air conditioning compressor switch off on account of the hot lamp preliminary warning */
        stAirCIntv = COM_AIRC_HOTLMP;
    }

    /* return the AC-compressor status */
    return(stAirCIntv);
}


/**
 ***************************************************************************************************
 * EngECU_Eng100ms_stDrvCycl_inl
 *
 * This function updates the Driving Cycle status information to be sent over CAN.
 * A dsm function DSCHED_GetStStrtEnd used which returns True if start has been finished and normal
 * engine operation mode is started. This Driving cycle information is sent over CAN in message
 * Com_stCycl.1
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSCHED_GetStStrtEnd  SrvB_PutBit
 ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_stDrvCycl_inl(void)
{
    /* Status of Driving cycle */
    uint stDrvCycl;

    /* Get the Driving cycle status */
    stDrvCycl  =  DSCHED_GetStStrtEnd();

    /* Update the status of Driving cycle in Com_stCycl.1 */
    SrvB_PutBit(Com_stCycl, COM_STCYCL_DRV_BP, (bool)stDrvCycl);
}


/**
 ***************************************************************************************************
 * EngECU_Eng100ms_stNrmTrp_inl
 *
 * This function updates the Normed trip status information to be sent over CAN.
 * A DSM function is called which returns the evaluation status of General denominator
 * (DIUMPR_stEnaDenom). If the bit 0 (engine running time condition), 1 (vehicle speed time
 * condition) and 2 (idle time condition) of this message is set, then Com_stCycl.2 is also set
 * which sends the information of Normed trip status.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DIUMPR_GetGenDenomStatus  SrvB_PutBit
 ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_stNrmTrp_inl(void)
{
    /* Status of Normed Trip */
    bool stNrmTrp;

    /* Status of General denominator (DIUMPR_stEnaDenom) */
    uint8 stEnaDenom;

    /* Get the evaluation status of General denominator (DIUMPR_stEnaDenom) */
    stEnaDenom  =  DIUMPR_GetGenDenomStatus();

    /* Check if bit 0 (engine running time condition), 1 (vehicle speed time condition) and
       2 (idle time condition) of DIUMPR_stEnaDenom are set */
    if ( ((stEnaDenom & DIUMPR_COND1_MSK) &&
          (stEnaDenom & DIUMPR_COND2_MSK) &&
          (stEnaDenom & DIUMPR_COND3_MSK)) != FALSE )
    {
        /* Set the Normed trip status bit */
        stNrmTrp  =  TRUE;
    }
    else
    {
        /* Clear the Normed trip status bit */
        stNrmTrp  =  FALSE;
    }

    /* Update the status of Normed Trip in Com_stCycl.2 */
    SrvB_PutBit(Com_stCycl, COM_STCYCL_NRMTRP_BP, stNrmTrp);
}

 /*
 ***************************************************************************************************
 * EngECU_Eng100ms_stEvapCycl_inl
 *
 * This function is used to get the status EVAP dominator requirement depending on the System
 * constant HEVTYP_SY. This information is sent from engine ECU OBD01 CAN frame.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
  ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_stEvapCycl_inl(void)
{
#if (CMBTYP_SY == CMBTYP_GS)
    /* status of EVAP denominator */
    SrvB_PutBit(Com_stCycl, COM_STCYCL_EVAP_BP, (SrvB_GetBitU8_B(Com_stCycl, COM_STCYCL_NRMTRP_BP) & GET_B_dteird) );
#else
    /* status of EVAP denominator */
    SrvB_PutBit(Com_stCycl, COM_STCYCL_EVAP_BP, FALSE);
#endif
}


/*
 ***************************************************************************************************
 * EngECU_Eng100ms_WrmCycl_inl
 *
 * This function is used to get the status of trigger event for warm up cycle. This information is
 * sent from engine ECU over ENGFLX and OBD01 CAN frame.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetTrigger  SrvB_PutBit
 ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_WrmCycl_inl(void)
{
    /* Query the status of an trigger event for warm up cycle*/
    SrvB_PutBit(Com_stCycl, COM_STCYCL_WRMUP_BP, DSM_GetTrigger(DTRG_WarmUpCycle));
}


/**
 ***************************************************************************************************
 * Inline function to update the Double torque status.
 *
 * The double torque status is updated based on Com_facTrq_C.
 *
 * \param   void
 * \arg     -
 * \param   -
 * \return  void
 * \retval  NOne
 * \seealso -
 ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_DblTrq_inl(void)
{
    if (Com_facTrq_C == COM_FACTRQ_TWO)
    {
        /* Update Double Torque status with TRUE */
        Com_stDblTrq = 1;
    }
    else
    {
        /* Update double torque status with FALSE */
        Com_stDblTrq = 0;
    }
}

/**
 ***************************************************************************************************
 * EngECU_Eng100ms_SpdWarn_inl
 *
 * This function sets the Speed Warning information Com_stAvusWarn
 *
 * Com_stAvusWarn = 0 : No Warning display in the driver information Sysyem
 * Com_stAvusWarn = 1 : Warning display with maximum speed 1
 * Com_stAvusWarn = 2 : Warning display with maximum speed 2
 * Com_stAvusWarn = 3 : Warning display with maximum speed 3
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \retval  NOne
 * \seealso SrvB_Max
 ***************************************************************************************************
 */
static inline void EngECU_Eng100ms_SpdWarn_inl(void)
{
    uint8 stAvusWarn = 0;

    /* speed warning information enabled and request for desired gearbox engine speed active */
    if ((Com_swtAvusWarnEna_C != 0) && HLSDem_bNMaxPrio)
    {
        if (HLSDem_nMaxEngWoHalt <= Com_nThresEngWoHalt_CA[0])
        {
            stAvusWarn = 1;
        }
        else if (HLSDem_nMaxEngWoHalt <= Com_nThresEngWoHalt_CA[1])
        {
            stAvusWarn = 2;
        }
        else if (HLSDem_nMaxEngWoHalt <= Com_nThresEngWoHalt_CA[2])
        {
            stAvusWarn = 3;
        }
        else
        {
            stAvusWarn = 0;
        }
    }

    /* update speed warning information */
    Com_stAvusWarn = stAvusWarn;
}

/*
 ***************************************************************************************************
 * EngECU_Eng100ms_stOBDMinTrp_inl
 *
 * This function updates the minimal trip status information to be sent over CAN.
 * (DIUMPR_GetPDTCEnStatus)
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_GetBit
 ***************************************************************************************************
 */
static inline void EngECU_Eng100ms_stOBDMinTrp_inl(void)
{
    #if (OBDMINTRP_SY > 0)
    /* Information about whether minimum trip conditions are met */
    Com_stOBDMinTrp = (SrvB_GetBit(DIUMPR_GetPDTCEnStatus(),
                       DIUMPR_ST_VLD_PDTC_CYCL_POS) != FALSE) ? TRUE : FALSE;
    #endif
}


/*
 ***************************************************************************************************
 * EngECU_Eng100ms_tiHtgPmpPostDrv_inl
 *
 * This function updates the heating pump's postdrive time which has to be sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_GetBit
 ***************************************************************************************************
 */
static inline void EngECU_Eng100ms_tiHtgPmpPostDrv_inl(void)
{
    sint16 tiFanCtlAR = 0;  /* local variable for FanCtl_tiAR  */
    sint16 tiARPmp1 = 0;    /* local variable for SWaPmp_tiARPmp1 */
    sint16 tiARPmp2 = 0;    /* local variable for SWaPmp_tiARPmp2 */
    sint16 tiARPmp3 = 0;    /* local variable for SWaPmp_tiARPmp3 */

    #if NUMFANS_SY > 0
    tiFanCtlAR = SrvB_GetBit(Com_swtHtgPmpPostDrv_C, COM_HTGPMPFANCTLAR_BP) ?
                 FanCtl_tiAR : 0;
    #endif

    #if SWAPMP_PMP1_SY > 0
    tiARPmp1 = SrvB_GetBit(Com_swtHtgPmpPostDrv_C, COM_HTGPMP1AR_BP) ?
               SWaPmp_tiARPmp1 : 0;
    #endif

    #if SWAPMP_PMP2_SY > 0
    tiARPmp2 = SrvB_GetBit(Com_swtHtgPmpPostDrv_C, COM_HTGPMP2AR_BP) ?
               SWaPmp_tiARPmp2 : 0;
    #endif

    #if SWAPMP_PMP3_SY > 0
    tiARPmp3 = SrvB_GetBit(Com_swtHtgPmpPostDrv_C, COM_HTGPMP3AR_BP) ?
               SWaPmp_tiARPmp3 : 0;
    #endif

    Com_tiHtgPmpPostDrv = SrvB_Max(tiFanCtlAR, SrvB_Max(tiARPmp1, SrvB_Max(tiARPmp2, tiARPmp3)));
}


/*
 ***************************************************************************************************
 * EngECU_Eng100ms_stGearShftDsplEco_inl
 *
 * This function sets the status of Com_stGearShftDsplEco. Com_stGearShftDsplEco is used to
 * indicate in the display to shift up or not, for economic fuel consumption.
 *
 * Com_stGearShftDsplEco = TRUE   :  shift up for economic fuel consumption
 * Com_stGearShftDsplEco = FALSE  :  don't shift up for economic fuel consumption
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
static inline void EngECU_Eng100ms_stGearShftDsplEco_inl(void)
{
    #if (SWSVW_GEARADV_SY != 0)
    Com_stGearShftDsplEco = (SwsVW_numGearDesDspl > SwsVW_numGearActDspl) ? TRUE : FALSE;
    #else
    Com_stGearShftDsplEco = FALSE;
    #endif
}


 /*
 ***************************************************************************************************
 * EngECU_Eng100ms_tEngT_inl
 *
 * The CAN signal MO_Kuehlmittel_Temp shall be sent with the value either CEngTAvrg_t or CEngDsT_t.
 * The selection which temperature shall be sent shall be done via the calibration switch Com_swtEngTSel_C.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
  ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_tEngT_inl(void)
{
    if (Com_swtEngTSel_C == 0)
    {
        Com_tEngT = CEngDsT_t; 

        Com_stEngTErr = (uint8)(!DSM_GetDscPermission(FId_ComCEngDsTErrVal));    
    }
    else
    {
        Com_tEngT = CEngTAvrg_t;

        Com_stEngTErr = (uint8)(!DSM_GetDscPermission(FId_ComCEngTAvrgErrVal));
    }                 
}

 /*
 ***************************************************************************************************
 * EngECU_Eng100ms_stEngTQBit_inl
 *
 * The CAN signal MO_QBit_Kuehlmittel_Temp shall be calculated 
 * depending on the signal selected and sent on MO_Kuehlmittel_Temp 
 * via the calibration switch Com_swtEngTSel_C.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
  ***************************************************************************************************
 */

static inline void EngECU_Eng100ms_stEngTQBit_inl(void)
{
    if (Com_swtEngTSel_C == 0)
    {        
        Com_stEngTQBit = (uint8)(!DSM_GetDscPermission(FId_ComCEngDsTModVal));    
    }
    else
    {
        Com_stEngTQBit = (uint8)(!DSM_GetDscPermission(FId_ComCEngTAvrgModVal));    
    }         
}
