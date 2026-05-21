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
#include "engecu_eng10ms_inf.h"
#include "engecu_eng10ms_priv.h"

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
__PRAGMA_USE__comcil__10ms__RAM__x8__START
static bool   stEnaACErr;                   /* Status to indicate if the AC is avialable */
static bool   stEnaCACDsErr;                /* Status about the type of sensor present */
__PRAGMA_USE__comcil__10ms__RAM__x8__END

__PRAGMA_USE__comcil__10ms__RAM__s32__START
static SrvX_DebounceState_t stDebAlt;       /* State of alternator debouncing */
#if (CMBTYP_SY == CMBTYP_DS)
static SrvX_DebounceParam_t DebParStr;      /* Debounce parameter structure */
#endif
__PRAGMA_USE__comcil__10ms__RAM__s32__END

#if(CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
__PRAGMA_USE__comcil__10ms__RAM__x32__START
static sint32 facTrqInrDes;                 /* correction factor for Com_trqInrEng - ramp state */
__PRAGMA_USE__comcil__10ms__RAM__x32__END

__PRAGMA_USE__comcil__10ms__RAM__x8__START
static bit8   stFlgCor;                     /* Status flag for the ramp switch */
__PRAGMA_USE__comcil__10ms__RAM__x8__END
#endif

__PRAGMA_USE__comcil__10ms__RAM__x32__START
static sint32 tmrSumTrqErr;      /* Timer for delay, Torque specification imprecise */
static sint32 tmrSumTrqErrLo;    /* Timer for delay, Torque specification slightly imprecise */
static sint32 tmrThresTrqFrc;    /* Timer for delay, Torque specification imprecise */
#if (HEVTYP_SY > 0)
static sint32 sttrqElMTgtFlt;               /* PT1 filter status for the hybrid Aufsetzpunkt */
#endif
__PRAGMA_USE__comcil__10ms__RAM__x32__END


/**
 ***************************************************************************************************
 * EngECU_Eng10ms_Proc_Ini.
 *
 * Initialisation of all the EngECU messages which are sent in 10msec scheduler.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvX_PT1SetState SrvX_DebounceInit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Eng10ms_Proc_Ini(void)
{
    uint8 swtACTrqTyp;          /* Local variable to store AC type and torque calculation type    */

    /* Function coding for engine torque error status */
    if(SrvB_GetBit( BasSvrAppl_stFCodPresent,
                    BASSVRAPPL_STPOS_AC_BP) != FALSE )
    {
        /* storing the function code for AC Type and Torque Type in a local variable */
        swtACTrqTyp  = (uint8)SrvB_GetBitField(BasSvrAppl_swtFCodAC,
                                               BASSVRAPPL_CODE_AC_BP,
                                               BASSVRAPPL_ACTYP_FRCTRQ_LEN);

        switch(swtACTrqTyp)
        {
            case BASSVRAPPL_AC_HW_TRQ_AIRT :/* AC->HW, TRQ ->Air Temp Sensor */
            case BASSVRAPPL_AC_CAN_TRQ_AIRT:/* AC->CAN, TRQ->Air Temp Sensor */
            {
                initValueRAM(TRUE,&stEnaACErr   );
                initValueRAM(TRUE,&stEnaCACDsErr);
                break;
            }
            case BASSVRAPPL_AC_HW_TRQ_COOLP :/* AC->HW, TRQ-> Cooling fluid pressure*/
            case BASSVRAPPL_AC_CAN_TRQ_COOLP:/* AC->CAN,TRQ-> Cooling fluid pressure*/
            case BASSVRAPPL_AC_CAN_TRQ_CAN  :/* AC-> CAN , TRQ -> CAN               */
            {
                initValueRAM(TRUE ,&stEnaACErr   );
                initValueRAM(FALSE,&stEnaCACDsErr);
                break;
            }
            case BASSVRAPPL_NOAC:            /* No AC                               */
            default  :
            {
                initValueRAM(FALSE,&stEnaACErr   );
                initValueRAM(FALSE,&stEnaCACDsErr);
                break;
            }
        }
    }
    else
    {
        initValueRAM(TRUE,&stEnaACErr   );
        initValueRAM(TRUE,&stEnaCACDsErr);
    }

    /* Initialise the static variables */
    SrvX_DebounceInit(&stDebAlt, FALSE, FALSE);     /* Initialise state of alternator debouncing */
    initValueRAM(TIME_US_ZERO,&tmrSumTrqErr   );
    initValueRAM(TIME_US_ZERO,&tmrSumTrqErrLo );
    initValueRAM(TIME_US_ZERO,&tmrThresTrqFrc );

    /* Initialise ENG1 frame send messages */
    initValueRAM(0,&Com_rtrqInrEng        );
    initValueRAM(0,&Com_rtrqInrEngNoExtDem);
    initValueRAM(0,&Com_rAPP              );
    initValueRAM(0,&Com_rtrqFrc           );
    initValueRAM(0,&Com_rtrqDrvDem        );

    /* Initialise ENG2 frame send messages */
    initValueRAM(0,&Com_rtrqLim);

    /* Initialise ENG6 frame send messages */
    initValueRAM(0,&Com_rtrqGbxDes );
    initValueRAM(0,&Com_rtrqGbxCurr);

    /* Initialise ENG7 and ENG01 frame send messages */
    initValueRAM(FALSE,&Com_stDFESEntry);

    /* Initialise ENG01 frame send messages */
    initValueRAM(TRQ_ZERO,&Com_trqInrEngNoExtDem);
    initValueRAM(TRQ_ZERO,&Com_trqLim           );
    initValueRAM(TRQ_ZERO,&Com_trqDrvDem        );
    initValueRAM(TRQ_ZERO,&Com_trqInrEng        );
    initValueRAM(TRQ_ZERO,&Com_trqFrc           );
    initValueRAM(~TRQ_ZERO,&Com_trqFrcCpl        );

    /* Initialise ENG02 frame send messages */
    initValueRAM(TRQ_ZERO,&Com_trqGbxDes );
    initValueRAM(TRQ_ZERO,&Com_trqGbxCurr);
    initValueRAM(COM_GEARPOS_INITVAL, &Com_numGearPos);

    /* Initialise ENG05 frame send messages */
    initValueRAM(EPM_N_ZERO,&Com_nEngDes);               /* init desired engine speed */
    initValueRAM(EPM_N_ZERO,&Com_nEngMin);               /* init minimum engine speed */
    initValueRAM(0         ,&Com_stEGT  );

    /* Initialise ENG1 and ENG03 frame send messages */
    initValueRAM(0,&Com_dSumTrqErr   );
    initValueRAM(0,&Com_stAPPLowIdl  );
    initValueRAM(0,&Com_stKD         );
    initValueRAM(0,&Com_stTRQ        );
    initValueRAM(0,&Com_stAPPErr     );

    initValueRAM(0, &Com_stIntrLck);
    /********************** HEV specific code *****************************/
    #if (HEVTYP_SY > 0)
    {
        initValueRAM(TRQ_ZERO,&Com_trqElMOfs   );
        initValueRAM(TRQ_ZERO,&Com_trqOfsElMECl);
        SrvX_PT1SetState ( &sttrqElMTgtFlt, TRQ_ZERO );   /* PT1 init */
    }
    #endif
    /**********************************************************************/

    /* Check if the engine type is Diesel */
    #if (CMBTYP_SY == CMBTYP_DS)
    {
        initValueRAM(TRQ_ZERO,&Com_trqMin           ); /* init zero engine torque */
        initValueRAM(0       ,&Com_rtrqMin          );        /* init minimum engine torque */
        initValueRAM(FALSE   ,&Com_stGbxIntvLeadActv);    /* init Gearbox intervention lead active status */
    }
    #endif

    DSM_RepSignalQuality( DSQ_ComTrqFrc, DSM_QUAL_DEFAULT );

    /* Initialization of the Drive Program settings */
    #if (WNTR_SY == 1)
    {
        initValueRAM(0,&Com_stWntrActv );
        initValueRAM(0,&Com_stOffrdActv);
    }
    #endif

    #if (CMBTYP_SY == CMBTYP_DS)
    {
        initValueRAM(FALSE,&Com_stCylShOff);
    }
    #endif

    #if(CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
    {
        /*Initialize Lambda Correction Factor */
        initValueRAM(FALSE,&Com_rLamCor);
    }
    #endif
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_Proc
 *
 * This is a 10msec process, which updates the EngECU 10msec scheduled send messages.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_Eng10ms_Proc(void)
{
    sint16 trqInrEngRaw;

    #if (HEVTYP_SY > 0)
    sint16 trqInrEngHEV;
    #endif

    /* Calculation of the Sum of weighted errors from friction-torque-calculation */
    Com_dSumTrqErr = EngECU_Eng10ms_dSumTrqErr_inl();

    /* Calculation of Low-idle information */
    Com_stAPPLowIdl = EngECU_Eng10ms_APPLowIdl_inl();

    /* Calculation for Accelerator pedal Kick-down Status */
    Com_stKD  = EngECU_Eng10ms_KD_inl();

    Com_trqInrEngLimWoIncLd = EngECU_Eng10ms_trqWoIncLd(COM_INRENGLIMWOINCLD_BP);

    Com_trqFrcLimWoIncLd = EngECU_Eng10ms_trqWoIncLd(COM_FRCLIMWOINCLD_BP);

    Com_trqNoExtDemLimWoIncLd = EngECU_Eng10ms_trqWoIncLd(COM_NOEXTDEMLIMWOINCLD_BP);

    Com_trqLimWoIncLd = EngECU_Eng10ms_trqWoIncLd(COM_LIMWOINCLD_BP);

    Com_trqGbxDesLimWoIncLd = EngECU_Eng10ms_trqWoIncLd(COM_GBXDESLIMWOINCLD_BP);

    Com_trqGbxCurrLimWoIncLd = EngECU_Eng10ms_trqWoIncLd(COM_GBXCURRLIMWOINCLD_BP);


    /* Calculation for Torque specification imprecise */
    EngECU_Eng10ms_TRQ_inl();

    /********************** HEV specific code *****************************/
    /* Calculation of the Base point for HYBRID vehicles only */
    #if (HEVTYP_SY > 0)
    Com_trqElMOfs = EngECU_Eng10ms_trqElMOfs_inl();
    #endif
    /**********************************************************************/

    #if(CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
    /* Update the Lambda  Correction Factor */
    Com_rLamCor = EngECU_Eng10ms_LamCor_inl();
    #endif

    /*Limit ActMod_trqCrS to Positive value */
    trqInrEngRaw = SrvB_Max(SrvB_Sub16(ActMod_trqCrS, RngMod_trqCrSMin), TRQ_ZERO);

    /* update the measuring point with local variable */
    Com_trqInrEngRaw_mp = trqInrEngRaw;

    /********************** HEV specific code *****************************/
    #if (HEVTYP_SY > 0)
    trqInrEngHEV = EngECU_Eng10ms_ClthHEV_inl();
    EngECU_Eng10ms_trqOfsElMECl_inl(trqInrEngHEV);
    trqInrEngRaw = EngECU_Eng10ms_trqInrEngHEV_inl(trqInrEngHEV);
    #endif
    /**********************************************************************/

    Com_rtrqInrEng = EngECU_Eng10ms_InrEng_inl(trqInrEngRaw);

    /* Accelerator pedal value or throttle value potentiometer.*/
    Com_rAPP = EngECU_Eng10ms_rAPP_inl();

    /* error status of the accelerator pedal value */
    Com_stAPPErr = EngECU_Eng10ms_stAPPErr_inl();

    /* Mechanical Engine Torque Loss*/
    Com_rtrqFrc = EngECU_Eng10ms_trqFrc_inl();
    /*Bypass interface*/
    #if defined (ENG10MS_RTRQFRC_BYP)
    ENG10MS_RTRQFRC_BYP
    #endif

    /* Driver demand torque.This inl func must be placed before EngECU_Eng10ms_InrEngNoExtDem_inl */
    Com_rtrqDrvDem = EngECU_Eng10ms_DrvDem_inl();
    /*Bypass interface*/
    #if defined (ENG10MS_RTRQDRVDEM_BYP)
    ENG10MS_RTRQDRVDEM_BYP
    #endif

    /* Calculation of Inner Engine Torque without external interventions */
    /* This inl func must be placed after EngECU_Eng10ms_DrvDem_inl and EngECU_Eng10ms_InrEng */
    EngECU_Eng10ms_InrEngNoExtDem_inl();

    /* Get redundant brake switch value */
    Com_rtrqLim = EngECU_Eng10ms_trqLim_inl();

    /* Check if any error entry is present */
    Com_stDFESEntry = EngECU_Eng10ms_DFESEntry_inl();

    /* GS specific inline function for updation of minimum absolute and relative engine torque */
    EngECU_Eng10ms_GetRtrqMin_inl();

    /* Torque set value for TSC */
    Com_rtrqGbxDes = EngECU_Eng10ms_GbxDes_inl();

    /* Torque current value for TSC */
    Com_rtrqGbxCurr = EngECU_Eng10ms_GbxCurr_inl();

    /* GS specific inline function for updation of gearbox interverntion lead active status */
    EngECU_Eng10ms_GbxIntvLeadActv_inl();

    /* Exhaust gas treatment regeneration status */
    Com_stEGT = EngECU_Eng10ms_EGT_inl();

    /* Minimum engine speed because of particle filter regeneration */
    Com_nEngMin = EngECU_Eng10ms_EngMin_inl();

    /* Maximum engine speed allowed for gearbox or minimum based on treatment regeneration */
    Com_nEngDes = EngECU_Eng10ms_EngDes_inl(Com_nEngMin);
    EngECU_Eng10ms_IntrLck_inl();

    /* Update Com_numGearPos signal */
    EngECU_Eng10ms_GbxGearPos_inl();

    /* Drive Program settings for Winter and OffRoad */
    #if (WNTR_SY == 1)
    {
        EngECU_Eng10ms_DrvPrgSwt_inl();
    }
    #endif

    /* Cylinder ShutOff state for DS Systems */
    #if (CMBTYP_SY == CMBTYP_DS)
    {
        Com_stCylShOff = EngECU_Eng10ms_CylShOff_inl();
    }
    #endif

    /* When Start-Stop Enabled*/
    #if (STSP_SY != 0)
    {
        Com_stStrtRls = CoVOM_bSSEEngStop && (PT_stTraType != TRATYPE_MT_SY);
    }

    #else
    {
        Com_stStrtRls = 0;
    }

    #endif

    EngECU_Eng10ms_AirFltDsplLmp_inl();
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_dSumTrqErr_inl
 *
 * This function calculates the Sum of the weighted errors of the frictional torque.
 *
 * \param   None
 * \arg     void
 * \return  uint8
 * \retval  dSumTrqErr which updates the message Com_dSumTrqErr.
 * \seealso SrvX_DebounceSetparam  DSM_GetDscPermission  SrvX_Debounce
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng10ms_dSumTrqErr_inl(void)
{
    #if (CMBTYP_SY == CMBTYP_DS)
    /* Local variable for  */
    uint8   dSumTrqErr;

    /* Setting of debounce parameters */
    SrvX_DebounceSetparam(&DebParStr, 0, Com_tiDebTrqAltErr_C);

    /* Multiplication of system error with Multiplicator */
    dSumTrqErr = !DSM_GetDscPermission(FId_ComSysErr) * Com_dMulTrqErr_CA[0];

    /* Multiplication of Engine Position Management error with Multiplicator */
    dSumTrqErr += !DSM_GetDscPermission(FId_ComEpmCrS) * Com_dMulTrqErr_CA[1];

    /* Multiplication of air conditioning error with Multiplicator */
    dSumTrqErr += !DSM_GetDscPermission(FId_ComAC) * Com_dMulTrqErr_CA[2] * stEnaACErr;

    /* Multiplication of charge air cooler downstream error with Multiplicator */
    dSumTrqErr += !DSM_GetDscPermission(FId_ComCACDsTModVal) * Com_dMulTrqErr_CA[3] * stEnaCACDsErr;

    /* Multiplication of debounced alternator error with Multiplicator */
    dSumTrqErr += (SrvX_Debounce(!DSM_GetDscPermission(FId_ComAltErr), &stDebAlt, &DebParStr, DT)
                   * Com_dMulTrqErr_CA[4]);

    /* Multiplication of coolant temperature error with Multiplicator */
    dSumTrqErr += !DSM_GetDscPermission(FId_ComCEngDsTErrVal) * Com_dMulTrqErr_CA[5];

    /* Multiplication of coolant temperature error with Multiplicator */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    dSumTrqErr += ( DSM_GetDscPermission(FId_ComCEngDsTErrVal)
                    && (!DSM_GetDscPermission(FId_ComCEngDsTModVal)) ) * Com_dMulTrqErr_CA[6];

    /* Multiplication of oil temperature error with Multiplicator */
    dSumTrqErr += !DSM_GetDscPermission(FId_ComOilTErrVal) * Com_dMulTrqErr_CA[7];

    /* Multiplication of oil temperature error with Multiplicator */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    dSumTrqErr += ( DSM_GetDscPermission(FId_ComOilTErrVal)
                   && (!DSM_GetDscPermission(FId_ComOilTModVal)) ) * Com_dMulTrqErr_CA[8];

    /* Multiplication of Steering Assist Pump error with Multiplicator */
    dSumTrqErr += !DSM_GetDscPermission(FId_ComStAPump) * Com_dMulTrqErr_CA[9];

    /* Return sum of weighted errors */
    return (dSumTrqErr);
    #endif
/*
 ***************************************************************************************************
 *
 *   T H I S   I S   A   G E N E R A T E D   F I L E   F R O M        A  S  C  E  T
 *
 ***************************************************************************************************
 * Autor:              kf82wi
 * Date:               12.02.2007  11:04:25
 * Modulname:          engecu_eng10ms_21f
 * Filename:           engecu_eng10ms_21f.c
 * Filetype:           code
 * Implementation:     Impl
 *
 * $Generated by ASCET-SD: V5.1.3 RB-DS 1.0
 * Expander:           API: 4.405.01 CID: 502
 * Codegenerator:      ASCET-SE-RB_GS-DS-AE V5.1.20
 * Target:             Generic:RB-MEDC17 [V5.1.20]
 * CgenOptions:
 *             allow double bit size for division numerators=true
 *             generate round operation on float to integer assignment=true
 *             generate access methods for dT (alternative: use OS dT directly)=true
 *             temp vars always 32 bit (integer)=false
 *             generate limiters (may be changed locally)=true
 *             protected division=false
 *             use SHIFT operation on signed values instead of DIV operation=true
 *             optimize direct access methods (multiple levels)=true
 *             optimize direct access methods (one level)=true
 *             allow limit service for assignment limitation=true
 *             Arithmetic Service Set=MEDC17
 *             common subexpression elimination=true
 *             constant folding on arithmetic operations=true
 *             constant folding on control flow=true
 *             constant folding on logical operations=true
 *             generate define directives for enum values=false
 *             generate Map file=true
 *             Maximum bit length (float)=32
 *             Maximum bit length (int)=32
 *             operator simplification (general)=true
 *             operator simplification with respect to intervals=true
 *             Result on division by zero=numerator
 *             Statemachine: optimize static actions (restricted modelling)=false
 *             Statemachine: outline generated methods (may be changed locally)=false
 *
 ***************************************************************************************************
 */
  #if (CMBTYP_SY == CMBTYP_GS)

    sint32  dSum;

    (dSum =
      (sint32) ((((((((((((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrMnLdSens)) ? (uint16) 0 : (uint16) Com_dFacTrqErr_CA[(uint8) 0]))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrLeakPreTV)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 1])))))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrLimpAir)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 2])))))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrICOIrv)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 3])))))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrEpmCrs)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 4])))));
    /* min=0, max=2147483647, hex=1phys+0 */
    (dSum =
      (((dSum)) + ((((SRV_TRNOFFDLY_BOOL_out((SRV_TRNOFFDLY_BOOL *) & EngECU_TrnOffDly_INST, (uint8) (DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrAlt)),
      SrvB_Mul32(((sint32) (Com_tiDebTrqAltErr_C)), ((sint32) ((sint32) 10000L))), DT)) ? (sint32) 0 : Com_dFacTrqErr_CA[5])))));
    /* min=0, max=2147483647, hex=1phys+0 */
    (dSum =
      (sint32) (((((((((uint32) (dSum)) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrStrg)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 6])))))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrAC)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 7])))))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrCP)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 8])))));
    /* min=0, max=2147483647, hex=1phys+0 */
  #if (EGR_SY > 0)
    (dSum = (sint32) (((uint32) (dSum)) + ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrEGR)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 9])))));
    /* min=0, max=2147483647, hex=1phys+0 */
  #endif
    (dSum =
      (sint32) (((((((((uint32) (dSum)) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrLam)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 10])))))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrMisf)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 11])))))) +
      ((((DSM_GetDscPermissionIMPL((DSM_FIDTYPE_IMPL *) & FId_ComTrqErrCaS)) ? (uint8) 0 : Com_dFacTrqErr_CA[(uint8) 12])))));
    /* min=0, max=2147483647, hex=1phys+0 */

    return (dSum);
  #endif /* (CMBTYP_SY == CMBTYP_GS) */
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_APPLowIdl_inl
 *
 * This function updates the status of Low-idle information to be sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  TRUE if both the AccPed status and Cruise Control status is FALSE.
 *          FALSE if either the Accelration pedal demands torque or the Cruise Cntrl is Active
 * \seealso
 ***************************************************************************************************
 */

static inline bool EngECU_Eng10ms_APPLowIdl_inl(void)
{
    /* Return FASLE if either of
    1. Status cruise control overrides acceleration pedal or
    2. There is desired acceleration pedal torque (AccPed_trqDes ) more than the threshold */
    return ( (bool)(!(VehMot_stPrpAccPed || VehMot_stPrpCrCtl)) );
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_KD_inl
 *
 * This function updates the Accelerator Pedal Kick-down Status to be sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  TRUE if Accelerator pedal is fully pressed
 * \seealso
 ***************************************************************************************************
 */

static inline bool EngECU_Eng10ms_KD_inl(void)
{
    /* Return TRUE if Accelerator pedal is fully pressed */
    return ( (bool)(APP_stKD && (APP_rUnFlt == PRC_100)) );
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_TRQ_inl
 *
 * This function evaluates for torque specification imprecise to be sent over CAN.
 * Message Com_stTrq contains :
 * Com_stTrq.0 ==> Torque specification imprecise,
 * Com_stTrq.1 ==> Torque specification slightly imprecise and
 * Com_stTrq.2 ==> Error status of Gearbox Torque Intervention.
 *
 * Com_stTRQ.0 is set to 1, if the sum of the weighted errors Com_dSumTrqErr is greater than the
 * threshold Com_dThresTrqErr_C.
 * Com_stTRQ.1 is set to 1, if the sum of the weighted errors Com_dSumTrqErr is greater than the
 * threshold Com_dThresTrqErrLo_C.
 * Com_stTrq.2 is set to 1, if the TSC1 frame is deactivated or if error in TII intervention
 * (Tra_stTII.11 = 1 or Tra_stTII.10 = 1) or if any error in AST intervention (Tra_stAST.11 = 1 or
 * Tra_stAST.10 = 0) or if any error in TSC intervention (Tra_stTSC.11 = 1 or Tra_stTSC.7 = 1).
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_PutBit  ComCIL_GetFrmEna  SrvB_GetBit
 ***************************************************************************************************
 */

static inline void EngECU_Eng10ms_TRQ_inl(void)
{
    sint32  tiSumTrqOnDly;
    uint8 stTrq = 0;
    uint8 dTraMsk;
    bool dSumTrqErr;              /* Debounced Status of Torque specification imprecise */
    bool dSumTrqErrLo;            /* Debounced Status of Torque specification slightly imprecise */


    /* Convert the turn on delay for torque inaccurate from ms to us */
    tiSumTrqOnDly = SrvB_Mul32(Com_tiSumTrqErrDeb_C, NORM_TIME_MS_US);

    dSumTrqErr = SrvX_TrnOnDly( (bool)(Com_dSumTrqErr > Com_dThresTrqErr_C),
                                &tmrSumTrqErr,
                                tiSumTrqOnDly,
                                DT
                               );

    /* Status of Torque specification imprecise */
    SrvB_PutBit(stTrq, COM_STTRQ_BP, dSumTrqErr);

    dSumTrqErrLo = SrvX_TrnOnDly( (bool)(Com_dSumTrqErr > Com_dThresTrqErrLo_C),
                                &tmrSumTrqErrLo,
                                tiSumTrqOnDly,
                                DT
                               );

    /* Status of Torque specification slightly imprecise */
    SrvB_PutBit(stTrq, COM_STTRQLO_BP, dSumTrqErrLo);

    /* Error status of Gearbox Torque Intervention */
    dTraMsk = Com_swtTraMsk_C;
    SrvB_PutBit( stTrq,
                 COM_STTRQERR_BP,
                 ((SrvB_GetBit(Tra_stTII, TRA_STTII_PARTLY_BP) != FALSE) &&
                  (SrvB_GetBit(dTraMsk, 2) != FALSE)) ||
                 ((SrvB_GetBit(Tra_stAST, TRA_STAST_PARTLY_BP) != FALSE) &&
                  (SrvB_GetBit(dTraMsk, 1) != FALSE)) ||
                 ((SrvB_GetBit(Tra_stTSC, TRA_STTSC_PARTLY_BP) != FALSE) &&
                  (SrvB_GetBit(dTraMsk, 0) != FALSE))
               );


    /* Master/Slave specific handling (only for GS Master/Slave concept!) */
    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    /* Master ECU */
    if (HESrv_stMSid == HESRV_MASTER)
    {
        /* calculate torque status depending on status of Master and Slave ECU */
        stTrq |= Com_stTRQSlvRx;
        /* slave torque status not used, set to 0 */
        Com_stTRQSlvTx = 0;
    }
    /* Slave ECU */
    else if (HESrv_stMSid == HESRV_SLAVE)
    {
        /* write slave value => is transmitted to master ECU */
        Com_stTRQSlvTx = stTrq;
    }
    /* Single ECU */
    else
    {
        /* slave torque status not used, set to 0 */
        Com_stTRQSlvTx = 0;
    }
    #endif

    Com_stTRQ = stTrq;
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_trqElMOfs_inl
 *
 * This function evaluates the Base point for HYBRID vehicles.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Base point for HYBRID vehicles.
 * \seealso SrvB_Min  SrvX_PT1S16  SrvB_Add16
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)

static inline sint16 EngECU_Eng10ms_trqElMOfs_inl(void)
{
    sint16 trqElMOfs;

    switch (Com_swtTrqElMOfs_C)
    {
        case 1:
            trqElMOfs = SrvB_Min(PTODi_trqElMTgt, TRQ_ZERO);
            trqElMOfs = SrvX_PT1S16((sint32)trqElMOfs, &sttrqElMTgtFlt, Com_tiTrqElMTgt_C, DT);
            break;

        case 2:
            trqElMOfs = CoPOM_trqElMQStyMin;
            break;

        case 3:
            trqElMOfs = Com_trqElMOfs_C;
            break;

        case 4:
            trqElMOfs = CoPOM_trqElMDrg;
            break;

        default:
            trqElMOfs = TRQ_ZERO;
            break;
    }

    /* Return the base point for hybrid */
    return (trqElMOfs);
}

#endif

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_trqOfsElMECl_inl
 *
 * This function evaluates the New Base point for HYBRID vehicles.
 *
 * \param   void
 * \arg     None
 * \return  None
 * \retval  Base point for HYBRID vehicles.
 * \seealso SrvB_Min  SrvB_Add16
 ***************************************************************************************************
 */
#if (HEVTYP_SY > 0)

static inline void EngECU_Eng10ms_trqOfsElMECl_inl(sint16 trqClth)
{
    sint16 trqOfsElMECl;

    /*If IMK1 OR IMK2 is enabled  */
    #if(TRQ_WOTRAINTV_SY > 0) || (ACTTRQCO_SY > 0)
    sint16 trqClthWoIntv; /*holds the information about Actual torque without intervention  */
    #endif

    /*Check whether IMK1 is enabled */
    #if(TRQ_WOTRAINTV_SY > 0)
        /*Update with Actual Torque (Istmoment)Without Transmission Intevention */
        trqClthWoIntv = PT_trqClthWoTraIntv;
    #endif

    /*Check Whether IMK2 is enabled */
    #if (ACTTRQCO_SY > 0)
        /*Update with Actual Torque (Istmoment)Without Intevention */
        trqClthWoIntv = PT_trqClthWoIntv;
    #endif

    /* Calculate the offset torque for Electric motor */
    trqOfsElMECl = SrvB_Min(SrvB_Min(trqClth, SrvB_Add16(Com_trqElMOfs, PTCOP_trqEngPTMin)),
                             PTODi_trqClthDesDrv);

    /*If IMK1 OR IMK2 is enabled  */
    #if((TRQ_WOTRAINTV_SY > 0) ||(ACTTRQCO_SY > 0))
        /* Calculate the offset torque for Electric motor */
        trqOfsElMECl =  SrvB_Min(trqOfsElMECl ,trqClthWoIntv);
    #endif


    #if (ECLTYP_SY == ECLTYP_PROPCLTH)
        /* a proportional clutch is used */

        sint16 trqSlip;


        if (ECl_bSlipNeg != FALSE)
        {
            /* the clutch K0 has a negative slip (VM is slower than the ElM) */
            trqSlip = -ECl_trqAct;
        }
        else
        {
            /* the clutch K0 is closed or has a positive slip (VM is faster than the ElM) */
            trqSlip = TRQ_ZERO;
        }
        trqOfsElMECl = SrvB_Add16(trqOfsElMECl,trqSlip);

    #else


    #endif

    Com_trqOfsElMECl = trqOfsElMECl;

}

#endif

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_InrEng_inl
 *
 * This function modifies the inner torque if the dynamic filtered offset torque is considered
 * and calculates the relative torque to be sent over CAN
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Relative value of Inner engine torque.
 * \seealso SrvB_Max  SrvB_Min  SrvB_MulDiv16 SrvB_Mul16
 ***************************************************************************************************
 */
static inline uint8 EngECU_Eng10ms_InrEng_inl(sint16 trqInr)
{

    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    sint16 trqEngSlvTx;
    #endif

  #if (SWSVW_MLB_PT_HYB_SY == 0)

    /* Check Whether Lambda Correction is enabled  */
    #if (CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
    /* Lambda correction Factor is considered if the bit 0 of the switch is selected */
    if (SrvB_GetBit(Com_swtTrqLamCor_C , COM_CORTRQINRENG_BP) !=FALSE)
    {
        trqInr = (sint16)SrvB_MulDiv16(trqInr,Com_rLamCor,FACT_RES_REV);
    }
    #endif

    /* Check whether Offset Correction is Enabled  */
    /* This system condition is enabled for the DS,disabled for GS */
    #if ( CAN_OFSTRQCOR_SY == CAN_OFSTRQCOR_ENA )

    /* Dynamic Offset Correction is Considered if the bit 0 of the switch is selected  */
    if(SrvB_GetBit(Com_swtTrqOfsSel_C , COM_CORTRQINRENG_BP) !=FALSE )
    {
        trqInr = SrvB_Add16(trqInr,ActMod_trqDynOfsFlt);
    }
    #endif

    /* Inner engine torque limited to Com_trqInrEngLimWoIncLd */
    trqInr = SrvB_Min(trqInr, Com_trqInrEngLimWoIncLd);

    /* Inner engine torque limited to positive value */
    trqInr = SrvB_Max(trqInr, TRQ_ZERO);

    /* Bypass */
    #if defined(ENG10MS_TRQINRENG_BYP)
    ENG10MS_TRQINRENG_BYP
    #endif

  #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
    trqInr = SwsVW_trqInrEng;
  #endif

    /* Master/Slave torque calcuclation (only for GS Master/Slave concept!) */
    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    trqInr = EngECU_Eng10ms_MSTrqCalc(trqInr, Com_trqInrEngSlvRx, &trqEngSlvTx);
    Com_trqInrEngSlvTx = trqEngSlvTx;
    #endif

    /* Update the Inner Engine torque which is sent over CAN through ENG01 frame */
    Com_trqInrEng = trqInr;

    /* Converting to relative torque for CAN */
    trqInr = (uint8)SrvB_Min((SrvB_MulDiv16( trqInr
                                           , NORM_TRQ2PRC_CAN
                                           , Com_trqMaxNorm_C
                                           )
                              )
                              ,(sint16)Frm_0xFE
                             );

    /* Return the relative engine torque */
    return ( (uint8)trqInr );

}


#if (HEVTYP_SY > 0)

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_ClthHEV_inl
 *
 * For hybrid vehicles this function calculates the inner torque at clutch level
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Relative value of Inner engine torque.
 * \seealso SrvB_Max  SrvB_Min  SrvB_MulDiv16
 ***************************************************************************************************
 */
static inline sint16 EngECU_Eng10ms_ClthHEV_inl(void)
{
    sint16 trqClthVM;
    sint16 trqElM;
    sint16 trqClth;

    /* switch for alternative calculation (customer wish) */
    if (Com_swtTrqInrDes_C > 0)
    {
        /* use directly the desired crankshaft torque */
        trqClth = PT_trqClthWiAllIntv;
    }
    else
    {
        if (ECl_bGrip != FALSE)
        {
            /* the clutch K0 is closed */
            trqClthVM = SrvB_Sub16(ActMod_trqCrS,CoVeh_trqAcs);
        }
        else
        {
            /* the clutch K0 slips */
            trqClthVM = TRQ_ZERO;

        }
#if (ECLTYP_SY == ECLTYP_PROPCLTH)
        /* proportional clutch is used */
        if (ECl_bSlipPos != FALSE)
        {
            /* the clutch K0 has a positive slip (VM is faster than the ElM) */
            trqElM = SrvB_Add16(ElM_trqAct, ECl_trqAct);
        }
        else
        {
            if (ECl_bSlipNeg != FALSE)
            {
                /* the clutch K0 has a negative slip (VM is slower than the ElM) */
                trqElM = SrvB_Add16(ElM_trqAct, -ECl_trqAct);
            }
            else
            {
                /* the clutch K0 is closed */
                trqElM = SrvB_Add16(ElM_trqAct, TRQ_ZERO);
            }
        }
#else
        trqElM = ElM_trqAct;
/*endif (ECLTYP_SY == ECLTYP_PROPCLTH)*/
#endif

        trqClth = SrvB_Add16(trqClthVM, trqElM);
    }

    Com_trqClth_mp = trqClth;
    return (trqClth);

}
/* endif HEVTYP_SY > 0 */
#endif

#if (HEVTYP_SY > 0)

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_trqInrEngHEV_inl
 *
 * For hybrid vehicles the inner torque is corrected with the base point of the EM
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Relative value of Inner engine torque.
 * \seealso SrvB_Max  SrvB_Min  SrvB_MulDiv16
 ***************************************************************************************************
 */
static inline sint16 EngECU_Eng10ms_trqInrEngHEV_inl(sint16 trqClth)
{
    sint16 trqInrEngHEV;

    trqInrEngHEV = SrvB_Max(SrvB_Sub16(trqClth,Com_trqOfsElMECl),TRQ_ZERO);

    Com_trqInrEngHEV = trqInrEngHEV;

    return (trqInrEngHEV);
}
/* endif HEVTYP_SY > 0 */
#endif


/**
 ***************************************************************************************************
 * EngECU_Eng10ms_rAPP_inl
 *
 * This function evaluates for Accelerator pedal value or throttle value potentiometer to be sent
 * over CAN. The accelerator pedal value Com_rAPP transferred over CAN is calculated as follows:
 * If GRA is activated and no override is given then return the position
 * of the virtual acceleration pedal.
 * If the GRA is not active or it has been overridden,return the minimum value among APP_r and the
 * value selected by the switch DrvPrgSwt_bWntrActv, namely AccPed_rApp or PRC_100% in case of
 * invalid signal. In case of a valid reported signal via the FId_ComAPPPos the calculation works as
 * follows: Pre-calculate the maximum value among APP_rUnFlt and APP_r. Return the minimum value
 * between the former calculation and the value selected by the switch DrvPrgSwt_bWntrActvnamely
 * AccPed_rAPP and PRC_100.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Accelerator pedal value or throttle value potentiometer to be sent over CAN.
 * \seealso SrvB_Max
 ***************************************************************************************************
 */

static inline sint16 EngECU_Eng10ms_rAPP_inl(void)
{

    sint16 rAPP, rAPPMax, rAPPMin;

    if ( ((CoVMD_stDiffDesTrq && Com_swtVirtAPPSpdLimEna_C) != FALSE) ||
         ((SrvB_GetBit(CrCtl_stDia, CRCTL_STDIA_ACTIV_BP) != FALSE) &&
         (SrvB_GetBit(CrCtl_stDia, CRCTL_STDIA_OVERRIDE_BP) == FALSE)) )
    {
        /* GRA is activated and no override is given
        return the position of the virtual acceleration pedal */
        rAPP = VMD_rVirtAPP;
    }
    else
    {
        /* Pre-calculate the maximum value among APP_rUnFlt and APP_r. Return the minimum value
        between the former calculation and the value selected by the switch DrvPrgSwt_bWntrActv
        namely AccPed_rAPP and PRC_100 */
        rAPPMax = SrvB_Max(
                          (sint16)(DSM_GetDscPermission(FId_ComAPPPos) ? APP_rUnFlt : PRC_ZERO),
                          (sint16)APP_r
                          );

        rAPPMin = SrvB_Min(
                          (sint16)rAPPMax,
                          (sint16)(DrvPrgSwt_bWntrActv ? AccPed_rAPP : PRC_100)
                          );

#if (CMBTYP_SY == CMBTYP_DS)
        rAPP = SrvB_Max(
                          (sint16)rAPPMin,
                          (sint16)(HLSDem_bPushApp ? Com_rPushnMin_C : PRC_ZERO)
                          );
#else
        rAPP = rAPPMin;
#endif
    }

    return (rAPP);
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_stAPPErr_inl
 *
 * This function evaluates the error status of Accelerator pedal value to be sent over CAN.
 * \param   void
 * \arg     None
 * \return  uint8
 ***************************************************************************************************
 */
static inline uint8 EngECU_Eng10ms_stAPPErr_inl(void)
{
    uint8  stAPPErr;

    /* DSQ_stAPP >= 12 && DSQ_stAPP < 14 => stAPPErr = 1 */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
    stAPPErr = !DSM_GetDscPermission(FId_ComAPP) && (DSM_GetDscPermission(FId_ComAPPNpl));

    return (stAPPErr);
}


/**
 ***************************************************************************************************
 * EngECU_Eng10ms_trqFrc_inl
 *
 * This function evaluates for mechanical engine torque loss to be sent over CAN. RngMod_trqLos is
 * converted into a relative engine torque and written to Com_rtrqFrc for the dispatch of relative
 * torques at CAN.
 *
 * If the sum of the weighted errors of the friction torque Com_dSumTrqErr exceeds the error
 * threshold Com_dThresTrqFrcErr_C, then the signal quality DSQ_st.DSQ_ComTrqFrc is set to
 * DSM_QUAL_DEFAULT (12) and the error flag is dispatched for the friction moment at CAN.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Mechanical engine torque loss to be sent over CAN.
 * \seealso DSM_RepSignalQuality  SrvB_Max  SrvB_MulDiv16  SrvB_Min
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng10ms_trqFrc_inl(void)
{
    sint32  tiThresTrqFrcOnDly;
    sint16 trqLos;
    bool dThresTrqFrc;         /* Debounced Status of error condition to set friction torque loss */

  #if (SWSVW_MLB_PT_HYB_SY == 0)

    /*************************** HEV specific code **********************************/
    #if (HEVTYP_SY > 0)
    {
        /* For hybrid vehicles use the new Base point as friction losses */
        trqLos = -Com_trqOfsElMECl;

    }
    #else
    {
        trqLos = RngMod_trqLos;
    }
    #endif
    /********************************************************************************/

    /* Check Whether Lambda Correction is enabled  */
    #if (CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
    /* Lambda correction Factor is considered if the bit 7 of the switch is selected */
    if (SrvB_GetBit(Com_swtTrqLamCor_C , COM_CORTRQFRC_BP) !=FALSE)
    {
        trqLos =(sint16)SrvB_MulDiv16(Com_rLamCor ,trqLos,FACT_RES_REV);
    }
    #endif

    /* Check whether Offset Correction is Enabled  */
    /* This system condition is enabled for the DS,disabled for GS */
    #if ( CAN_OFSTRQCOR_SY == CAN_OFSTRQCOR_ENA )

    /* Dynamic Offset Correction is Considered if the bit 7 of the switch is selected  */
    if (SrvB_GetBit(Com_swtTrqOfsSel_C , COM_CORTRQFRC_BP)!=FALSE)
    {
        trqLos = SrvB_Sub16(trqLos,ActMod_trqDynOfsFlt);
    }
    #endif

    /* Limit the Friction torque */
    trqLos = SrvB_Min(trqLos, Com_trqFrcLimWoIncLd);

    /* Limit the Friction torque to positive values */
    trqLos = SrvB_Max(trqLos, TRQ_ZERO);

  #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
    trqLos = SwsVW_trqFrc;
  #endif

    /* update the frictional torque */
    Com_trqFrc =  trqLos;

    /* Ones complement for Com_trqFrc */
    Com_trqFrcCpl = (uint16) ~Com_trqFrc;

    /* Convert the turn on delay for error condition from ms to us */
    tiThresTrqFrcOnDly = SrvB_Mul32(Com_tiSumTrqErrDeb_C, NORM_TIME_MS_US);

    dThresTrqFrc = SrvX_TrnOnDly( (bool)(Com_dSumTrqErr > Com_dThresTrqFrcErr_C),
                                  &tmrThresTrqFrc,
                                  tiThresTrqFrcOnDly,
                                  DT
                                 );

    /* Switch for the error condition */
    if(dThresTrqFrc != FALSE)
    {
        /* The signal quality of Mechanical engine torque loss is reported as Defective (12) */
        DSM_RepSignalQuality( DSQ_ComTrqFrc, DSM_QUAL_DEFAULT );
    }
    else
    {
        /* The signal quality of Mechanical engine torque loss is reported as OK (0)*/
        DSM_RepSignalQuality( DSQ_ComTrqFrc, DSM_QUAL_ALL_OK );
    }

    /* Converting to relative torque for CAN */
    trqLos = SrvB_MulDiv16( trqLos
                          , NORM_TRQ2PRC_CAN
                          , Com_trqMaxNorm_C
                          );

    /* Limit trqfrc within Frm_0xFE */
    trqLos = (uint8)SrvB_Min(trqLos, (sint16)Frm_0xFE);

    /* Return the Relative value of Mechanical engine torque */
    return ( (uint8)trqLos );
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_DrvDem_inl
 *
 * This function evaluates for Driver demand torque to be sent over CAN.
 * Non-hybrid vehicles:
 * The driver input moment without external interventions CoETS_trqInrActDrv is limited to a positive value and
 * is written on Com_trqDrvDem.
 * Hybrid vehicles:
 * clutch moment PTODi_trqClthDesDrv is subtracted with the Electric Motor Engine Clutch Offset point Com_trqOfsElMECl
 * and the result is limited to a positive value and is written on Com_trqDrvDem.
 * The result is converted to the relative torque Com_rtrqDrvDem (to dispatch the relative engine torque over CAN).
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Driver demand torque to be sent over CAN.
 * \seealso SrvB_Min  SrvB_Max  SrvB_MulDiv16
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng10ms_DrvDem_inl(void)
{
    sint16 trqNoExt;
    uint8  rtrqDrv;


  #if (SWSVW_MLB_PT_HYB_SY == 0)

    /*************************** HEV specific code **********************************/
    #if (HEVTYP_SY > 0)
    {
        /* Driver demand without external interventions */
        trqNoExt = SrvB_Sub16(PTODi_trqClthDesDrv, Com_trqOfsElMECl);
    }
    /********************************************************************************/
    #else
    {
        /* Limited driver demand without external interventions */
        trqNoExt = CoETS_trqInrActDrv;
    }
    #endif

    /* Limiting trqNoExt to positive values */
    trqNoExt = SrvB_Max (trqNoExt, TRQ_ZERO);

  #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
    trqNoExt = SwsVW_trqDrvDem;
  #endif

    /* Update the Driver demand torque which is sent over CAN through ENG01 frame */
    Com_trqDrvDem = trqNoExt;

    /* Converting to relative torque for CAN */
    rtrqDrv = (uint8)SrvB_Min((SrvB_MulDiv16( trqNoExt
                                            , NORM_TRQ2PRC_CAN
                                            , Com_trqMaxNorm_C
                                            )
                              )
                              ,(sint16)Frm_0xFE
                             );

    /* Return the relative value of Driver demand torque to be sent over CAN */
    return (rtrqDrv);
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_InrEngNoExtDem_inl
 *
 * This function evaluates Inner Engine Torque without External Interventions to be sent over CAN.
 * If an external torque intervention (brake intervention) is active, then the relative engine
 * torque (Com_rtrqInrEngNoExtDem) is updated with Com_rtrqDrvDem and absolute engine torque
 * (Com_trqInrEngNoExtDem) with the absolute driver input torque Com_trqDrvDem.
 * If external torque intervention (brake intervention) is not active, then Com_rtrqInrEngNoExtDem
 * is described with the Inner torque without Transmission intervention converted to relative torque
 * (relative value of ActMod_trqInrWoTraIntv) and Com_trqInrEngNoExtDem with ActMod_trqInrWoTraIntv.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_GetBit  SrvB_MulDiv16
 ***************************************************************************************************
 */

static inline void EngECU_Eng10ms_InrEngNoExtDem_inl(void)
{
    /* Local variable for relative inner engine torque info */
    sint16 trqInrWoTraIntv;

  #if (SWSVW_MLB_PT_HYB_SY == 0)

    /* Local variables to get the status depending on switch Com_swtEngTrqNoExtIntv_C */
    bool stStabIntv;

    #if ((HEVTYP_SY > 0) && (ACTTRQCO_SY == 0))
        sint16 trqClth;
    #endif

    /* Check if the switch is active or not */
    if(Com_swtEngTrqNoExtIntv_C != 0)
    {
        /* update the local variable with TCS or DCS intervention is active */
        stStabIntv = VehMot_stStabIntv;
    }
    else
    {
        /* update the local variable with the brake intervention is active */
        stStabIntv = (SrvB_GetBit(GlbDa_stTrqDem, GLBDA_STTRQDEM_TCS_BP) ||
                      SrvB_GetBit(GlbDa_stTrqDem, GLBDA_STTRQDEM_DCS_BP));
    }

    #if (ACTTRQCO_SY > 0)
    {
        #if (CMBTYP_SY == CMBTYP_GS)
        {
            /* update the local variable with TCS or DCS intervention is active */
            stStabIntv = stStabIntv || CoVM_bSIActvLead ;
        }
        #endif
        /* Inner engine torque calculations for hybrid vehicles */
        #if (HEVTYP_SY > 0)
        {
            /* Check if the brake intervention OR TCS or DCS intervention is active */
            if (stStabIntv != FALSE)
            {
                /* use drivers demand for the calculation if intervention is active */
                trqInrWoTraIntv = PTODi_trqClthDesDrv;
            }
            else
            {
                /* add the auxiliary device losses and the Aufsetzpunkt to get an inner torque again */
                trqInrWoTraIntv = PT_trqClthWoIntv;
            }

            trqInrWoTraIntv = SrvB_Sub16(trqInrWoTraIntv, Com_trqOfsElMECl);
        }
        /*************************** HEV specific code **********************************/
        #else
        {   /* Check if the brake intervention OR TCS or DCS intervention is active */
            if (stStabIntv != FALSE)
            {
                /* Update the absolute engine torque with absolute driver demand torque */
                trqInrWoTraIntv = Com_trqDrvDem;
            }
            else
            {
                /* Update the abs engine trq with the actual trq without transmission intervention */
                trqInrWoTraIntv = SrvB_Sub16(ActMod_trqCrSWoIntv, RngMod_trqCrSMin);
            }

        }
        #endif
    }
    #else
    {

        /* Inner engine torque calculations for non hybrid vehicles */
        #if (HEVTYP_SY == 0)
        {
            /* Check if the brake intervention OR TCS or DCS intervention is active */
            if ( stStabIntv != FALSE )
            {
                /* Update the absolute engine torque with absolute driver demand torque */
                trqInrWoTraIntv   = Com_trqDrvDem;
            }
            else
            {
                /* Update the abs engine trq with the actual trq without transmission intervention */
                trqInrWoTraIntv   = SrvB_Sub16(ActMod_trqCrSWoTraIntv, RngMod_trqCrSMin);
            }
        }
        /*************************** HEV specific code **********************************/
        #else
        {
            /* Check if the brake intervention OR TCS or DCS intervention is active */
            if ( stStabIntv != FALSE )
            {
                /* use drivers demand for the calculation if intervention is active */
                trqClth = PTODi_trqClthDesDrv;
            }
            else
            {
                /* use the actual torque without transmission intervention */
                trqClth = PT_trqClthWoTraIntv;
            }

            /* add the auxiliary device losses and the Aufsetzpunkt to get an inner torque again */
            trqInrWoTraIntv = SrvB_Sub16(trqClth, Com_trqOfsElMECl);
        }
        #endif
    }
    #endif


    /* Check Whether Lambda Correction is enabled  */
    #if (CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
    /* Lambda correction Factor is considered if the bit 1 of the switch is selected */
    if (SrvB_GetBit(Com_swtTrqLamCor_C , COM_CORTRQNOEXTDEM_BP)!=FALSE)
    {
        trqInrWoTraIntv = (sint16)SrvB_MulDiv16(trqInrWoTraIntv ,Com_rLamCor,FACT_RES_REV );
    }
    #endif

    /* This system condition is enabled for the DS,disabled for GS*/
    #if ( CAN_OFSTRQCOR_SY  == CAN_OFSTRQCOR_ENA )

    /* The dynamic filtered offset torque is considered if the bit 1 of the switch is selected*/
    if (SrvB_GetBit(Com_swtTrqOfsSel_C , COM_CORTRQNOEXTDEM_BP)!=FALSE)
    {
        trqInrWoTraIntv = (sint16)SrvB_Add16(trqInrWoTraIntv,ActMod_trqDynOfsFlt);
    }
    #endif

    trqInrWoTraIntv = SrvB_Min(trqInrWoTraIntv, Com_trqNoExtDemLimWoIncLd);

    /* Update the absolute engine torque with Inner torque without Transmission intervention
       to positive value */
    trqInrWoTraIntv = SrvB_Max(trqInrWoTraIntv, TRQ_ZERO);

  #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
    trqInrWoTraIntv = SwsVW_trqInrEngNoExtDem;
  #endif

    Com_trqInrEngNoExtDem = trqInrWoTraIntv;

    /* Bypass */
    #if defined(ENG10MS_TRQINRENGNOEXTDEM_BYP)
    ENG10MS_TRQINRENGNOEXTDEM_BYP
    #endif

    /* convert absolute to relative torque */
    Com_rtrqInrEngNoExtDem = (uint8)SrvB_Min((SrvB_MulDiv16( Com_trqInrEngNoExtDem
                                                           , NORM_TRQ2PRC_CAN
                                                           , Com_trqMaxNorm_C
                                                           )
                                             )
                                            ,(sint16)Frm_0xFE
                                            );
}


/**
 ***************************************************************************************************
 * EngECU_Eng10ms_trqLim_inl
 *
 * This function evaluates Engine torque limitation to be sent over CAN.
 * Since the torque CoETS_trqInrCurrLim differs in many way between diesel and gasoline engines,
 * the limitation torque is till now sent with 0 for gasoline projects.
 * Hence the limitation torque is calculated in different way for DS and GS.
 * Diesel Systems:
 * The torque CoETS_trqInrCurrLim is limited to a positive value and this is dispatched as an
 * absolute limitation torque Com_trqLim.
 * Gasoline Systems:
 * The torque RngMod_trqCrSMax is limited to a positive value and this is dispatched as an
 * absolute limitation torque Com_trqLim.
 * The absolute limitation torque is converted into a relative torque Com_rtrqLim and sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Engine limitation torque to be sent over CAN.
 * \seealso SrvB_Max  SrvB_Min  SrvB_MulDiv16
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng10ms_trqLim_inl(void)
{
    sint16 trqLim;

  #if (SWSVW_MLB_PT_HYB_SY == 0)

    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    sint16 trqLimSlvTx;
    #endif

    #if (HEVTYP_SY > 0)
    sint16 trqMax;
    #endif
    /* Check if the engine type is Gasoline */
    #if (CMBTYP_SY == CMBTYP_GS)
    {
        /*************************** HEV specific code **********************************/
        #if (HEVTYP_SY > 0)
        {
             trqLim = SrvB_Sub16(RngMod_trqCrSLeadMax, CoVeh_trqAcs);
             trqLim = SrvB_Min(trqLim, ECl_trqAct);
             trqLim = SrvB_Max(trqLim, -ECl_trqAct);
        }
        /********************************************************************************/
        #else
        {
             /*********************************************************************/
             /*if Engine is Supercharged Type */
             #if (SUPCH_SY ==1)
             {
                 if ( Com_swtTrqMaxUnthr_C != FALSE)
                 {
                     trqLim = RngMod_trqCrSMaxUnthr;

                 }
                 else
                 {
                     trqLim = RngMod_trqCrSMax;
                 }
             }
             #else
             {
                 trqLim = RngMod_trqCrSMax;
             }
             #endif
             /************************************************************************/

             /* Update the limitation trq  */
             trqLim = SrvB_Sub16 (trqLim , RngMod_trqCrSMin);
        }
        #endif
    }
    /* For Diesel engines */
    #else
    {
        /* Update the limitation trq with CoETS_trqInrCurrLim */
        trqLim = CoETS_trqInrCurrLim;
    }
    #endif

    /* Update the limitation trq with Com_trqLimWoIncLd */
    trqLim = SrvB_Min(trqLim, Com_trqLimWoIncLd);

    /*************************** HEV specific code **********************************/
    #if (HEVTYP_SY > 0)
    {
        /*Select Maximum Torque */
        switch (Com_swtTrqElM_C)
        {
            case 0:

                /*Upadte with maximum dynamic EM Torque  */
                trqMax = ElM_trqAbsMax;
                break;

            case 1:

                /* Update with quasistationary EM Torque */
                trqMax = CoPOM_trqElMQStyMax;
                break;

            default:

                trqMax = TRQ_ZERO;
                break;
        }
        /* if there is a hybrid vehicle add the maximum stationary electric engine torque */
        trqLim = SrvB_Add16(trqLim, trqMax);

        /* get back to the inner torque level */
        trqLim = SrvB_Sub16(trqLim, Com_trqOfsElMECl);
    }
    #endif
    /********************************************************************************/

    /* Limit Engine limitation torque to positive values */
    trqLim  =  SrvB_Max(trqLim, TRQ_ZERO);

    /* Master/Slave torque calcuclation (only for GS Master/Slave concept!) */
    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    trqLim = EngECU_Eng10ms_MSTrqCalc(trqLim, Com_trqLimSlvRx, &trqLimSlvTx);
    Com_trqLimSlvTx = trqLimSlvTx;
    #endif

  #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
    trqLim = SwsVW_trqMaxLim;
  #endif

    /* Update the Absolute Engine limitation torque which is sent over CAN */
    Com_trqLim = trqLim;

    /* Converting to relative torque for CAN */
    trqLim = (uint8)SrvB_Min((SrvB_MulDiv16( trqLim
                                           , NORM_TRQ2PRC_CAN
                                           , Com_trqMaxNorm_C
                                           )
                              )
                              ,(sint16)Frm_0xFE
                             );

    /* Return the relative value of Engine limitation torque to be sent over CAN */
    return ( (uint8)trqLim );
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_DFESEntry_inl
 *
 * This function evaluates the Status of Diagnostic Fault Event Storage to be sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  TRUE if Number of error memory entries which are currently visible for service
 * \retval       (DFES_ctSrv) is greater than 0.
 * \retval  FALSE if Number of error memory entries which are currently visible for service
 * \retval       (DFES_ctSrv) is 0.
 * \seealso DFES_ctSrv
 ***************************************************************************************************
 */

static inline bool EngECU_Eng10ms_DFESEntry_inl(void)
{
    /* NOTE:
     *      DFES_ctSrv is used because the DFES_SetFltVisibility() did cause the filter to
     *      be set every 10-20ms which is definitely a bad thing when it comes to read the DFES
     *      with a diagnosis tester.
     *
     *      DFES_ctSrv counts the invisible entries, except class 0 too. Anyway, setting a class
     *      other than 0 to invisible is illegal anyway and will cause a broad range of undesirable
     *      DSM effects.
     */

    /* if OBDGEnFault is used the LongTermFailures are not visible for the customertester.        */
    /* the number of visible FCM-Entries is reduced                                               */
    #if (DIAGSRV_LTCV_SY == 1)
    return ( (bool)( BasSvrAppl_ctFCMVisible > 0) );
    #else
    return ( (bool)( DFES_ctSrv > 0) );
    #endif
}


/**
 ***************************************************************************************************
 * EngECU_Eng10ms_GbxDes_inl
 *
 * This function evaluates the Torque set value for TSC to be sent over CAN. This uses
 * CoPT_trqClthWoTraIntv, RngMod_trqClthMin, CoETS_trqInrLimSet, CoETS_trqUnFltLtd messages and updates the
 * desired gearbox torque information Com_trqGbxDes. Which will be converted into relative torque
 * and returned from the function.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Desired gearbox relative torque
 * \seealso SrvB_Sub16  SrvB_Add16  SrvB_Max SrvB_Min SrvB_MulDiv16
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng10ms_GbxDes_inl(void)
{
    sint16 trqInrGbxDes;           /* desired inner torque */
    uint8  rtrqGbxDes;             /* desired relative torque TSC */

    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    sint16 trqGbxDesSlvTx;
    #endif

  #if (SWSVW_MLB_PT_HYB_SY == 0)
    #if (HEVTYP_SY == 0)
    bool  bWoTraActv;             /* status for selection if IMK2 is active or not */
    #endif

    /*************************** HEV specific code **********************************/
    #if (HEVTYP_SY > 0)
    {
        /* Not needed for hybrid vehicles */
        trqInrGbxDes = TRQ_ZERO;
    }
    /********************************************************************************/
    #else
    {
        #if (ACTTRQCO_SY > 0)
        {
            /* Needed for IMK2 */
            bWoTraActv = CoETS_bWoTraIntvActv;
        }
        #else
        {
            /* Not Needed for IMK2 */
            bWoTraActv = CoETS_bIntvActvDesNoTra;
        }
        #endif
        /* Correction by the drag torque */
        trqInrGbxDes = SrvB_Sub16((sint16)CoPT_trqClthWoTraIntv, (sint16)RngMod_trqClthMin);

        /* Upadate the Measuring point */
        Com_trqInrGbxDes_mp = trqInrGbxDes;

        /* Take the min of desired inner torque and CoETS_trqInrLimSet/CoETS_trqInrLim */
        trqInrGbxDes = SrvB_Min( (sint16)trqInrGbxDes,
                                 bWoTraActv ? (sint16)CoETS_trqInrLim : (sint16)CoETS_trqInrLimSet);


        /* Check if CoETS_bWoTraIntvActv or CoETS_bIntvActvDesNoTra is true*/
        if(bWoTraActv != FALSE)
        {
            /* Torque limitation */
            trqInrGbxDes = SrvB_Max(trqInrGbxDes, CoETS_trqUnFltLtd);

        }
        else
        {
            /* Torque limitation */
            trqInrGbxDes = SrvB_Add16(trqInrGbxDes, CoETS_trqUnFltLtd);
        }

    }
    #endif

    /* Check Whether Lambda Correction is enabled  */
    #if (CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)

    /* Lambda correction Factor is considered if the bit 3 of the switch is selected */
    if (SrvB_GetBit(Com_swtTrqLamCor_C , COM_CORTRQGBXDES_BP) != FALSE)
    {
        trqInrGbxDes = (sint16)SrvB_MulDiv16(trqInrGbxDes,Com_rLamCor,FACT_RES_REV);
    }
    #endif

    /* Check whether Offset Correction is Enabled  */
    /* This system condition is enabled for the DS,disabled for GS */
    #if ( CAN_OFSTRQCOR_SY == CAN_OFSTRQCOR_ENA )

    /* Dynamic Offset Correction is Considered if the bit 3 of the switch is selected  */
    if(SrvB_GetBit(Com_swtTrqOfsSel_C , COM_CORTRQGBXDES_BP)!=FALSE )
    {
        trqInrGbxDes =SrvB_Add16(trqInrGbxDes,ActMod_trqDynOfs);
    }
    #endif

    /* Limiting trqInrGbxDes to Com_trqGbxDesLimWoIncLd */
    trqInrGbxDes = SrvB_Min(trqInrGbxDes, Com_trqGbxDesLimWoIncLd);

    /* Limiting trqInrGbxDes to positive values */
    trqInrGbxDes = SrvB_Max(trqInrGbxDes, TRQ_ZERO);

    /* Bypass interface */
    #if defined (ENG10MS_TRQGBXDES_BYP)
    ENG10MS_TRQGBXDES_BYP
    #endif

  #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
    trqInrGbxDes = SwsVW_trqGbxDes;
  #endif

    /* Master/Slave torque calcuclation (only for GS Master/Slave concept!) */
    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    trqInrGbxDes = EngECU_Eng10ms_MSTrqCalc(trqInrGbxDes, Com_trqGbxDesSlvRx, &trqGbxDesSlvTx);
    Com_trqGbxDesSlvTx = trqGbxDesSlvTx;
    #endif

    /* Update the Desired Gearbox torque */
    Com_trqGbxDes = trqInrGbxDes;

    /* Converting to relative torque for CAN */
    rtrqGbxDes = (uint8)SrvB_Min((SrvB_MulDiv16( trqInrGbxDes
                                               , NORM_TRQ2PRC_CAN
                                               , Com_trqMaxNorm_C
                                               )
                                 )
                                 ,(sint16)Frm_0xFE
                                );

    return (rtrqGbxDes);
}
/**
 ***************************************************************************************************
 * EngECU_Eng10ms_GbxCurr_inl
 *
 * This function evaluates the current gearbox torque value to be sent over CAN. this function
 * limits ActMod_trqCrSWoTraIntv message with TRQ_ZERO and updates the interface message
 * Com_trqGbxCurr. This limited value is converted to relative torque and returned from the func.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Current gearbox relative torque
 * \seealso SrvB_Sub16  SrvB_Max SrvB_Min SrvB_MulDiv16
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng10ms_GbxCurr_inl(void)
{
    uint8  rtrqGbxCurr;             /* current relative torque TSC */
    sint16 trqInrGbxCurr;           /* current Inner torque TSC    */

  #if (SWSVW_MLB_PT_HYB_SY == 0)

    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    sint16 trqGbxCurrSlvTx;
    #endif

    /*************************** HEV specific code **********************************/
    #if (HEVTYP_SY > 0)
    {
        /* Add the electric engine torque and the Aufsetzpunkt and the aux. device losses to the
           current transmission torque */
        trqInrGbxCurr = SrvB_Sub16(PT_trqClthWoTraIntv, Com_trqOfsElMECl);
    }
    /********************************************************************************/
    #else
    {
        /* Gearbox current torque for non hybrid vehicles */
        trqInrGbxCurr = SrvB_Sub16(ActMod_trqCrSWoTraIntv, RngMod_trqCrSMin);
    }
    #endif

    /* Check Whether Lambda Correction is enabled  */
    #if (CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
    /* Lambda correction Factor is considered if the bit 4 of the switch is selected */
    if (SrvB_GetBit(Com_swtTrqLamCor_C , COM_CORTRQGBXCURR_BP) !=FALSE)
    {
        trqInrGbxCurr = (sint16)SrvB_MulDiv16(trqInrGbxCurr,Com_rLamCor,FACT_RES_REV);
    }
    #endif

    /* Check whether Offset Correction is Enabled  */
    /* This system condition is enabled for the DS,disabled for GS */
    #if ( CAN_OFSTRQCOR_SY == CAN_OFSTRQCOR_ENA )

    /* Dynamic Offset Correction is Considered if the bit 4 of the switch is selected  */
    if (SrvB_GetBit(Com_swtTrqOfsSel_C , COM_CORTRQGBXCURR_BP)!=FALSE)
    {
        trqInrGbxCurr = SrvB_Add16(trqInrGbxCurr, ActMod_trqDynOfsFlt);
    }
    #endif

    /* Limiting Gearbox current torque to Com_trqGbxCurrLimWoIncLd */
    trqInrGbxCurr = SrvB_Min(trqInrGbxCurr, Com_trqGbxCurrLimWoIncLd);

    /* Limiting Gearbox current torque to positive values */
    trqInrGbxCurr = SrvB_Max(trqInrGbxCurr, TRQ_ZERO);

    /*Bypass interface*/
    #if defined (ENG10MS_TRQGBXCURR_BYP)
    ENG10MS_TRQGBXCURR_BYP
    #endif

  #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
    trqInrGbxCurr = SwsVW_trqGbxCurr;
  #endif

    /* Master/Slave torque calcuclation (only for GS Master/Slave concept!) */
    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    trqInrGbxCurr = EngECU_Eng10ms_MSTrqCalc(trqInrGbxCurr, Com_trqGbxCurrSlvRx, &trqGbxCurrSlvTx);
    Com_trqGbxCurrSlvTx = trqGbxCurrSlvTx;
    #endif

  /* Update the Gearbox current torque */
    Com_trqGbxCurr = trqInrGbxCurr;

    /* Converting to relative torque for CAN */
    rtrqGbxCurr = (uint8)SrvB_Min((SrvB_MulDiv16( trqInrGbxCurr
                                                , NORM_TRQ2PRC_CAN
                                                , Com_trqMaxNorm_C
                                                )
                                  )
                                  ,(sint16)Frm_0xFE
                                 );

    return (rtrqGbxCurr);
}


/**
 ***************************************************************************************************
 * EngECU_Eng10ms_GetRtrqMin_inl
 *
 * This function updates the value for minimum engine relative and absolute torque. For DS these
 * messages are updated with zero.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_Add16  SrvB_Min  SrvB_Max  SrvB_Sub16  SrvB_MulDiv16
 ***************************************************************************************************
 */

static inline void EngECU_Eng10ms_GetRtrqMin_inl(void)
{

    #if ((HEVTYP_SY > 0) && (CMBTYP_SY == CMBTYP_GS) && (SWSVW_MLB_PT_HYB_SY == 0))
    sint16 trqClthBsMinLim;
    #endif
    #if (CMBTYP_SY == CMBTYP_GS)
    sint16 trqElMBsMin;
    #endif


    #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    sint16 trqMinSlvTx;
    #endif


    /* Check if the engine type is Diesel */
    #if (CMBTYP_SY == CMBTYP_DS)
    {
       /* update zero for diesel systems */
        Com_trqMin   = TRQ_ZERO;
        Com_rtrqMin  = 0;
    }
    #else
    {

        /*************************** HEV specific code **********************************/
      #if (SWSVW_MLB_PT_HYB_SY == 0)
        #if (HEVTYP_SY > 0)
        {
            /* get the clutch level */
            trqClthBsMinLim = SrvB_Min(SrvB_Add16(RngMod_trqInrBsMin_MSG, RngMod_trqClthMin)
                                       , ECl_trqAct);

            /* max clutch torque limitation */
            trqClthBsMinLim = SrvB_Max(trqClthBsMinLim, -ECl_trqAct);

            /* customer wish to be able to switch the addition off */
            if (!(Com_swtTrqLim_C == 1))
            {
                trqElMBsMin = SrvB_Add16(trqClthBsMinLim, ElM_trqCalcMin);
            }
            else
            {
                trqElMBsMin = trqClthBsMinLim;
            }

            /* get back to an inner torque */
            trqElMBsMin = SrvB_Sub16(trqElMBsMin, Com_trqOfsElMECl);
        }
        /********************************************************************************/
        #else
        {
            trqElMBsMin = RngMod_trqInrBsMin_MSG;
        }
        #endif

        /* torque to be transmitted can only be positive */
        trqElMBsMin = SrvB_Max((sint16)trqElMBsMin, (sint16)TRQ_ZERO);

    #else /* (SWSVW_MLB_PT_HYB_SY > 0) */
        trqElMBsMin = SwsVW_trqAgIgnMin;
    #endif

        /* Master/Slave torque calcuclation (only for GS Master/Slave concept!) */
        #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
        trqElMBsMin = EngECU_Eng10ms_MSTrqCalc(trqElMBsMin, Com_trqMinSlvRx, &trqMinSlvTx);
        Com_trqMinSlvTx = trqMinSlvTx;
        #endif

        Com_trqMin = (sint16)trqElMBsMin;

        /* Converting to relative torque for CAN */
        Com_rtrqMin = (uint8)SrvB_Min((SrvB_MulDiv16( Com_trqMin
                                                    , NORM_TRQ2PRC_CAN
                                                    , Com_trqMaxNorm_C
                                                    )
                                      )
                                      ,(sint16)Frm_0xFE
                                     );

    }
    #endif
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_GbxIntvLeadActv_inl
 *
 * This function updates the value gearbox interverntion lead active status. for DS this messages
 * are updated with FALSE
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

static inline void EngECU_Eng10ms_GbxIntvLeadActv_inl(void)
{
    /* Check if the engine type is Diesel */
    #if (CMBTYP_SY == CMBTYP_DS)
    {
       /* update zero for diesel systems */
        Com_stGbxIntvLeadActv = FALSE;
    }
    #endif
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_IntrLck_inl
 *
 * This function implements the Com_stIntrLck signal
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

static inline void EngECU_Eng10ms_IntrLck_inl(void)
{
    #if (TRA_INTERLOCK_SY == 1)
    {
        Com_stIntrLck = Clth_bStmLck;
    }
    #else
        Com_stIntrLck = (uint8)0;
    #endif
}

/*
 ***************************************************************************************************
 * EngECU_Eng10ms_EGT_inl
 *
 * This function updates Com_stEGT ,which indicates whether the regeneration mode is active or not
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  status of engine mode.
 * \seealso CoEOM_CmpSt
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng10ms_EGT_inl(void)
{
    #if (CMBTYP_SY == CMBTYP_DS)
    return ((uint8)CoEOM_CmpSt( CoEOM_stOpModeAct, Com_stRgnActvMsk_C));
    #else
    return (0);
    #endif
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_EngDes_inl
 *
 * This function updates the desired engine speed information to be sent over CAN.
 * If regeneration mode is active then update desire engine Speed from Com_nEngMin,
 * otherwise update desire engine speed from EngDem_nMax.
 *
 * \param   sint16
 * \arg     Com_nEngMin
 * \return  sint16
 * \retval  Desire Engine Speed
 * \seealso
 ***************************************************************************************************
 */

static inline sint16 EngECU_Eng10ms_EngDes_inl(sint16 nEngMin)
{
    sint16 nEngDes; /* local variable for desired engine speed calculation */

     /* check if regeneration mode is active or not */
    if((Com_swtNDesPFltRgn_C != 0) && (Com_stEGT != 0))
    {
        /* upadte local variable by the minimum engine speed  */
        nEngDes = nEngMin;
    }
    else
    {
        /* upadte local variable by the maximum engine speed */
        nEngDes = EngDem_nMax;
    }
    /* return the desired engine speed information */
    return(nEngDes);
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_DrvPrgSwt_inl
 *
 * This function switches among different Driveprogram configurations upon the user-set switch
 * Com_swtDrvPrg_C.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
/* Check if Winter Drive Program is enabled */
#if (WNTR_SY == 1)


static inline void EngECU_Eng10ms_DrvPrgSwt_inl(void)
{
    uint8 WntrActv = 0;
    uint8 OffrdActv = 0;

    switch (Com_swtDrvPrg_C)
    {
        case 0:
        WntrActv = 0;
        OffrdActv = 0;
        break;

        case 1:
        WntrActv = DrvPrgSwt_bWntrActv;
        OffrdActv = 0;
        break;

        case 2:
        WntrActv = 0;
        OffrdActv = (uint8)(DrvPrgSwt_numDes < DRVPRGSWT_NUMWNTR);
        break;

        case 3:
        WntrActv =  DrvPrgSwt_bWntrActv;
        OffrdActv = (uint8)(DrvPrgSwt_numDes < DRVPRGSWT_NUMWNTR);
        break;
        default:

        break;
    }

    Com_stWntrActv = WntrActv;
    Com_stOffrdActv = OffrdActv;

}
#endif

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_CylShOff_inl
 *
 * This function evaluates whether the engine is in Cylinder Shutoff state, by querying whether
 * the Relative value of Inner engine torque is equal to TRQ_ZERO.
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval
 * \seealso
 ***************************************************************************************************
 */

/* Check if the engine type is Diesel */
#if (CMBTYP_SY == CMBTYP_DS)
static inline bool EngECU_Eng10ms_CylShOff_inl(void)
{
    /* Return the Cylinder ShutOff status */
    return (bool)(Com_trqInrEng == TRQ_ZERO);
}
#endif

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_LamCor_inl
 *
 * This function evaluates Lambda Correction Factor.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Lambda Correction Factor.
 * \seealso SrvB_Max  SrvB_Min
 ***************************************************************************************************
 */
#if(CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
static inline sint16 EngECU_Eng10ms_LamCor_inl(void)
{

    sint16 rLamRec;
    sint16 rLam;
    sint16 rLamVal;
    bool  swtDynCor;

    rLamVal = LSU_rLam[Com_swtRLam_C];

    Com_rLamLSU_mp = rLamVal;

    /* Check if either the engine speed gradient is greater than the threshold  or
       the Boost Pressure governor deviation is greater than the threshold         */
    if((Epm_dnEngFlt > Com_dnFacCorThres_C) || (PCR_pGovDvt > Com_pGovDvtThres_C))
    {
        swtDynCor = TRUE;      /* switch state in case of dynamic conditions */
    }
    else
    {
        swtDynCor = FALSE;     /* default state */
    }
    /*Selection Switch */
    if(Com_swtLamMod_C != FALSE)
    {
        rLamRec = (sint16)SrvB_Mul16(ASMod_rLamRecEG, (LAMBDAREC_RESVAL/LAMBDAREC_RES)) ;

        /* convert 1/lambda -> lambda */
        rLam = (sint16)SrvB_Div16( (LAMBDA_RES_REV*LAMBDAREC_RES_REV), rLamRec);
    }
    else
    {
        rLam = rLamVal;

    }
    Com_rLam_mp = rLam;

    /* Whenever there is a switching in selection of the MAP from which the correction factor is
       calculated, the Correction Factor is reached by a ramp*/

    /* MISRA RULE 86 VIOLATION: return value is ignored intentionally   */
    SrvX_RampSwitch( SrvX_IpoMapS16S16( Epm_nEng, rLamVal, Com_facTrqDynCor_MAP)
                    ,SrvX_IpoMapS16S16( Epm_nEng, rLam, Com_facTrqInrCor_MAP)
                    ,swtDynCor
                    ,&Com_dfacTrqRmpP
                    ,&facTrqInrDes
                    ,&stFlgCor
                    ,DT
                    );

    return ((sint16)facTrqInrDes);

}
#endif

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_GbxGearPos_inl
 *
 * This function implements the Com_numGearPos signal
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

static inline void EngECU_Eng10ms_GbxGearPos_inl(void)
{
#if ((GBXNPOS_SY == 3) || (GBXNPOS_SY == 4))
    if (DSM_GetDscPermission(FId_ComGearPos) == FALSE)
    {
        Com_numGearPos = COM_GEARPOS_ERRVAL;
    }
    else
    {
        if (Gbx_bGearSigVld != FALSE)
        {
            /* limit to maximum valid value */
            Com_numGearPos = SrvB_Min(Gbx_stGearRaw, COM_GEARPOS_INITVAL);
        }
        else
        {
            /* do nothing, keep old value */
        }
    }
#endif
}


/**
 ***************************************************************************************************
 * EngECU_Eng10ms_MSTrqCalc
 *
 * This function calculates the Master/Slave torque values for CAN transmission.
 * NOTE: Only for GS Master/Slave concept!
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
static inline sint16 EngECU_Eng10ms_MSTrqCalc(sint16 trqIn, sint16 trqSlvRx, sint16 *trqSlvTx)
{
    /* Master ECU */
    if (HESrv_stMSid == HESRV_MASTER)
    {
        /* slave torque not used on master ECU, but in case of M/S communication errors, this */
        /* value can be used as replacement value for the slave torque */
        *trqSlvTx = trqIn;

        /* calculate avrage torque value from master and slave torque */
        trqIn = (sint16)SrvB_Average(trqIn, trqSlvRx);
    }
    /* Slave ECU */
    else if (HESrv_stMSid == HESRV_SLAVE)
    {
        /* write slave torque => is transmitted to master ECU for torque average calculation */
        *trqSlvTx = trqIn;
    }
    /* Single ECU */
    else
    {
        /* slave torque not used, set to 0 */
        *trqSlvTx = 0;
    }

    return (trqIn);
}
#endif

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_EngMin_inl
 *
 * This function updates the minimum engine speed information to be sent over CAN.
 * It is formed from the characteristic fields Com_nDesPFltRgn_MAP and Com_nDesPFltRgn2_MAP.
 * Besides, Com_facVCor_CUR is interpolated about the factor characteristic curve dependent on speed
 * between both characteristic fields. This speed gives to the transmission a minimal engine speed
 * which may not be remained.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Minimum Engine Speed (Com_nEngMin)
 * \seealso
 ***************************************************************************************************
 */

static inline sint16 EngECU_Eng10ms_EngMin_inl(void)
{

    #if (CMBTYP_SY == CMBTYP_DS)
    sint16 nDesPFltRgnTmp;
    sint16 nDesPFltRgnIpo;

    /* Minimum engine speed allowed for gearbox based on treatment regeneration */
    nDesPFltRgnTmp = SrvX_IpoMapS16S16((sint32)PFltPOp_stEngPOp,(sint32)PFltRgn_numRgn,
                                     Com_nDesPFltRgn_MAP);

    nDesPFltRgnIpo = SrvB_Sub16( ((sint32)SrvX_IpoMapS16S16((sint32)PFltPOp_stEngPOp,
                                                            (sint32)PFltRgn_numRgn,
                                                            Com_nDesPFltRgn2_MAP)),
                                 (sint32)nDesPFltRgnTmp);

    nDesPFltRgnIpo = SrvB_MulDiv16( (sint32)nDesPFltRgnIpo,
                                    ((sint32)SrvX_IpoCurveS16((sint32)VehV_v,Com_facVCor_CUR)),
                                    FACT_RES_REV);

    return (SrvB_Add16((sint32)nDesPFltRgnTmp, (sint32)nDesPFltRgnIpo));
    #else
    return (0);
    #endif
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_trqWoIncLd
 *
 * This function evaluates the Base point for HYBRID vehicles.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Base point for HYBRID vehicles.
 * \seealso SrvB_Min  SrvX_PT1S16  SrvB_Add16
 ***************************************************************************************************
 */

static sint16 EngECU_Eng10ms_trqWoIncLd(uint8 bitpos_u8)
{
    sint16 trqWoIncLd;

    if(SrvB_GetBit(Com_swtTrqWoIncLd_C, bitpos_u8))
    {
        trqWoIncLd = EngPrt_trqLimWoIncLd;
    }
    else
    {
        trqWoIncLd = TRQ_MAX;
    }

    return (trqWoIncLd);
}

/**
 ***************************************************************************************************
 * EngECU_Eng10ms_AirFltDsplLmp_inl
 *
 * This function implements the Com_stFltFul signal for the air filter display lamp
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

static inline void EngECU_Eng10ms_AirFltDsplLmp_inl(void)
{
    uint8 stFlt;               /* Temporary variable for air filter */

    /* Tester demand for air filter display lamp */
    stFlt = AFCtl_stFltFul;


    /* Call the function to substitute the request with actuator test (if active) request value */
    ATS_SubsVal8 (&stFlt, COM_AFCTL_FLTFULL_O_D_ATS);

    /* Update the air filter fouling status in a message - to be sent over CAN */
    Com_stFltFul = stFlt;
}
