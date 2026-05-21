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
 * Description :
 * The component AdaptiveCruiseControl (ACC) provides an output for affecting the vehicles
 * longitudinal dynamic depending on lever information & traffic situation. The coordination with
 * the driver request is done by Propulsion & BrakeCoordinator. Additionally to the usual control
 * of the propulsion torque the brake system is used.
 *
 * Triebstragcoordinator:
 ***************************************************************************************************
 */

/***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#ifndef _COMMON_H
#include "common.h"
#endif

#ifndef _ACCI_CALCREQ_INF_H
#include "acci_calcreq_inf.h"
#endif

#ifndef _ACCI_CALCREQ_PRIV_H
#include "acci_calcreq_priv.h"
#endif

/*--------------------------------------------------------------------------------------------------
 * Variables
 *--------------------------------------------------------------------------------------------------
 */

static bool                 stDeclGovErrOld;
static SrvX_DebounceState_t debState_ESPDeact; /* static state for debouncing ESP Deactivation */
/*--------------------------------------------------------------------------------------------------
 * Processes
 *--------------------------------------------------------------------------------------------------
 */


/***************************************************************************************************
 *
 * Created     : 2004/08/05  Vijay Rudrappa (RBIN/EDS1)
 * Modified    : 2005/11/05  Sujata Kumari  (RBIN/EDS1)
 *
 * Description :   Initialization of all export messages
 *
 * Output Messages: ACCI_stBrk
 *                  ACCI_aDes
 *                  ACCI_stACC
 *                  ACCI_stACCNew
 *                  ACCI_tiSwtOffRmp
 *                  ACCI_stOvrRunCut
 *                  ACCI_dTrqSwtOffMin
 *                  ACCI_aTolNgv
 *                  ACCI_aTolPsv
 *                  ACCI_dTrqSwtOffFst
 *                  ACCI_tiSwtOffRmpFst
 *
 * Remarks     :
 * Exceptions  : none
 *
 ***************************************************************************************************
 */

void ACCI_CalcReq_Proc_Ini(void)
{
     /* Initialise debounce state to FALSE  */
    SrvX_DebounceInit(&debState_ESPDeact, FALSE, FALSE);

    if((CoVMD_swtCCSel != COVMD_CRCTL) && (CoVMD_swtCCSel != COVMD_ACCI))
    {
        DSM_RepCheck( DFC_ACCIBrkErr, 0, 1, 0, 0 );
        DSM_RepCheck( DFC_ACCIBrkNPL, 0, 1, 0, 0 );
        DSM_RepCheck( DFC_ACCISensErr, 0, 1, 0, 0 );
        DSM_RepCheck( DFC_ACCIWrongCoded, 0, 1, 0, 0 );
        DSM_RepCheck( DFC_ACCIWrongCodedSIG, 0, 1, 0, 0 );
    }

}

/***************************************************************************************************
 *
 * Created     : 2004/08/05  Vijay Rudrappa (RBIN/EDS1)
 * Modified    : 2005/11/05  Sujata Kumari  (RBIN/EDS1)
 *
 * Description :   The ACCI_CalcReq checks for the plausiblity of the received data for
 *                 acceleration interface. The plausiblity check is done for desired acceleration.
 *                 The desired ACC brake status ACCI_stBrk is also updated in this function.
 *
 * Output Messages: ACCI_stBrk
 *                  ACCI_aDes
 *                  ACCI_stACC
 *                  ACCI_stACCNew
 *                  ACCI_stOvrRunCut
 *                  ACCI_tiSwtOffRmp
 *                  ACCI_dTrqSwtOffMin
 *                  ACCI_aTolPsv
 *                  ACCI_aTolNgv
 *
 * Remarks     :
 * Exceptions  : none
 *
 ***************************************************************************************************
 */

void ACCI_CalcReq_Proc(void)
{


    SrvX_DebounceParam_t debParam_ESPDeact; /* Parameter varaible for debounce of ESP Deactivation */
    uint8  stBrk            ; /* Local variable for Brake status                               */
    uint8  stBrkErr         ; /* Local variable for status of Brake error                      */
    uint8  stSensErr        ; /* Local variable for status of ACC sensor                       */
    uint8  stBrkErrESP      ; /* Local variable for ESP deactivation                           */
    uint8  stCorrectCoded   ; /* Local variable for status of Engine ECU coding                */
    uint8  stNotGRANotACC   ; /* Local variable for cruise control ststus neither GRA nor ACC  */
    uint8  stACC            ; /* Local variable for cruise control ststus ACC                  */
    uint8  stGRA            ; /* Local variable for cruise control ststus GRA                  */
    uint8  stGRAPlus        ; /* Local variable for cruise control ststus GRA plus             */
    uint8  stCorrectCodedAft; /* Local variable for status of Engine ECU coding                */
    uint8  stWrongCodedSIG  ; /* Local variable for SIG error in Engine ECU coding             */
    bool   stActvBrkSysPrs  ; /* Local variable for driver brake system status                 */
    bool   stACCInvalid     ; /* Local variable for ACC CAN message validity                   */
    bool   stfidsmls        ; /* Local variable for fid status                                 */
    bool   stBrkErrESPDeb   ; /* Local variable debounced status of ESP deactivation           */
    bool   stACCTyp         ; /* Local variable for ACC-type (standard ACC or ACC follow2stop) */

    /* Initialise the Local variable */
    stBrk     = 0;
    stSensErr = 0;
    stBrkErr  = 0;
    stCorrectCoded = FALSE;
    stNotGRANotACC = FALSE;
    stACC = FALSE;
    stGRA = FALSE;
    stGRAPlus = FALSE;
    stBrkErrESP = FALSE;
    stBrkErrESPDeb = FALSE;

#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (CMBTYP_SY == CMBTYP_GS))
    /* At Master / Slave System, the acci_calcreqtrq will only be calculated on Master */
    if (HESrv_stMSid == HESRV_SLAVE)
    {
        return;
    }
#endif

    ACCI_dTrqSwtOffFst = ACCI_dTrqSwtOffFst_C;
    ACCI_tiSwtOffRmpFst = ACCI_tiSwtOffRmpFst_C;
    /********************************/
    /* Hierarchy Powertrain ratio   */
    /********************************/

    /* Check for GRA with acceleration interface */
    if(CoVMD_swtCCSel == COVMD_CRCTL)
    {
        /*  if GRA is enabled and selected */

        /* The following condition is done because CrCtl_tiShOff is uint16 and ACCI_tiSwtOffRmp
           is sint16 */
        if (CrCtl_tiShOff < MAXSINT16)
        {
            /* Coming from CrCtl module */
            ACCI_tiSwtOffRmp =  (sint16)CrCtl_tiShOff;
        }
        else
        {
            /* Maximum Value Given */
            ACCI_tiSwtOffRmp = MAXSINT16;
        }

        /* All demand coming from CrCtl module */
        ACCI_stACC       =  CrCtl_stCrCtl;
        ACCI_stACCNew    =  (CrCtl_stCrCtl & CRCTL_CAN_STADR_MSK);
        ACCI_aDes        =  CrCtl_aReq;
        ACCI_stOvrRunCut =  CrCtl_stOvrRunCut;
        /* In case of CrCtl, ACC specific messages are updated with default values */
        ACCI_aTolNgv        =  CrCtl_aTolNgv;
        ACCI_aTolPsv        =  CrCtl_aTolPsv;
        ACCI_dTrqSwtOffMin  =  ACCI_DTRQ;

    }
    /*  ACC (with acceleration interface) is enabled and selected */
    else
    {
        /* Check for ACC with acceleration interface */
        if(CoVMD_swtCCSel == COVMD_ACCI)
        {
            /*********************************************************/
            /********        ACC-Sensor error Debounce        ********/
            /*********************************************************/

            /* when there is NO error in ACC sensor (FId_ACCINoSensErr),
               AND NO error in ACC CAN frame (FId_ACCMsgErr)
               AND defect value for Accel is received => Signal quality DSQ_ACCADes
                   OR ACC state machine is in LOCKED state */
            if (  (DSM_GetDscPermission(FId_ACCINoSensErr))
               && (DSM_GetDscPermission(FId_ACCMsgErr))
               && (  (!DSM_GetDscPermission(FId_ACCIADes))
                  || ((ACC_st & ACCI_STMSK) == ACCI_LOCKED)
                  )
               )
            {
                /* Error at the ACC Sensor */
                stSensErr = TRUE;
            }
            else
            {
                /* No Error at the ACC Sensor */
                stSensErr = FALSE;
            }

            /* report status to DFC */
            /* MISRA RULE 16.10 VIOLATION: Return value is not required */
            DSM_DebRepCheck( DFC_ACCISensErr,
                             ((bool)(stSensErr > 0)) ?
                             DSM_FAULT_PERCENT_100:DSM_FAULT_PERCENT_00,
                             0,(uint32)DT);

            /* use ACC value from the application */
            ACCI_aDes        = ACC_aDes;
            /* -ve Tolerence value for acceleration */
/*            ACCI_aTolNgv     = SrvB_MulDiv16(ACC_aPtdDvtNgv,ACC_RES_INV,10000); */
            ACCI_aTolNgv     = SrvB_MulDiv16(ACC_aPtdDvtNgv,ACC_RES_INV,ACCHI_RES_REV);

            /* +ve Tolerence value for acceleration */
            ACCI_aTolPsv     = (sint16)SrvB_Min(SrvB_MulDiv16(ACC_aPtdDvtPsv,ACC_RES_INV,ACCHI_RES_REV), ACCI_aTolMax_C);
/*            ACCI_aTolPsv     = (sint16)SrvB_Min(SrvB_MulDiv16(ACC_aPtdDvtPsv,ACC_RES_INV,10000), ACCI_aTolMax_C); */
            ACCI_stOvrRunCut = (ACC_bOvrRunPhd && ACCI_swtOvrRunCut_C);

            /* Select the Inactive ramp time to be big */
            ACCI_tiSwtOffRmp = ACCI_tiSwtOffRmpSlw_C;
            /* Select the Slow ramp slope */
            ACCI_dTrqSwtOffMin = ACCI_dTrqSwtOffSlw_C;

            if (!(DSM_GetDscPermission(FId_ACCMsgCNTCS)))
            /*  Error with ACC CAN frame */
            {
                /* freeze old value */
            }
            else
            {
                /* Copy the ACC request in ACCI message */
                ACCI_stACC    = ACC_st ;                               /* ADR status in bits 0,1 */
                SrvB_PutBit (ACCI_stACC, ACCI_STACC_NEUT_BP, ACC_bAccNeutr);
                SrvB_PutBit (ACCI_stACC, ACCI_STACC_DRAG_BP, ACC_bDeclOvrRun);
                SrvB_PutBit (ACCI_stACC, ACCI_STACC_DEMBIT_BP, ACC_bAccIntv);
                SrvB_PutBit (ACCI_stACC, ACCI_STACC_DECRM_BP, ACC_bTrqIntvPrv);
                SrvB_PutBit (ACCI_stACC, ACCI_STACC_SPNDLY_BP , ACC_bBrkMin);
            }

            /*If the trq interface is selected*/
            #if(TRQINF_SY == 1) /*Compiler switch when Audi Torque ACC is selected*/
                if((ACCI_swtTrqACC != FALSE))
                {
                   ACCI_stACC = ACCI_INACTIVE;
                }
            #endif

            /*  if debounced timeout/busoff/dpram/checksum/msg.counter - error occur */
            if( (!DSM_GetDscPermission(FId_ACCICan)) ||
                (!(DSM_GetDscPermission(FId_HWFinDef)))
              )
            {
                /*  set new acc-state to INACTIVE */
                ACCI_stACCNew = ACCI_LOCKED;
            }
            else
            {
                /*  if TO or BusOff error for ACC CAN frame occurs */
                if (!(DSM_GetDscPermission(FId_CANErr)))
                {
                    /*  set new acc-state to INACTIVE */
                    ACCI_stACCNew = ACCI_INACTIVE;
                }
                else
                {
                    /* Error at the ACC Sensor */
                    if ((!DSM_GetDscPermission(FId_ACCISens)))
                    {
                        /*  set new acc-state to PRELOCKED */
                        ACCI_stACCNew = ACCI_PRELOCKED;
                    }
                    else
                    {
                        /* Error at the ACC CAN frame, CS or CNT error */
                        if (!(DSM_GetDscPermission(FId_ACCMsgCNTCS)))
                        {
                            /* freeze old value */
                        }
                        else
                        {
                            /* desired torque in normal range and all states in normal operation */
                            ACCI_stACCNew = ACCI_ACTIVE;
                        }
                    }
                }
            }
        }
        else  /* else if CrCtl/ACC is not enabled in the CAR */
        {
            ACCI_stACCNew = ACCI_LOCKED;
            ACCI_stACC    = ACCI_INACTIVE;
        }
    }

    /****************************************************************************************/
    /*                                BRAKE SYSTEM STATUS                                   */
    /****************************************************************************************/

    /* if ACC or GRA+ with acceleration interface is present */
    if(  (CoVMD_swtCCSel == COVMD_ACCI)
      || ( (CoVMD_swtCCSel == COVMD_CRCTL)
         &&(SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE)))
      )
    {
        /* evaluation of brake error status */

        /* If GRA Plus is switched off by application */
        if (  (ACCI_swtGRAPlusNoBrkErr_C != FALSE)
           && ( (CoVMD_swtCCSel == COVMD_CRCTL)
              &&(SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE))
              )
           )
        {
            /* Update brake error status with zero */
            stBrkErr    = 0;
        }
        else
        {
            /******************************************************/
            /* Bit coded error Status of Brake ACCI_stBrkErr  */
            /******************************************************/

            /* update the brake Error status with information at delay regulator error of BRK8 */
            SrvB_PutBit( stBrkErr
                       , ACCI_BRK8DLYREG_BP                                        /* BIT0 */
                       , (Brk_bDeclGovErr && stDeclGovErrOld));
            /* Brake error update:when there is a demand from ACC */
            /* AND there is no request for any braking  */
            SrvB_PutBit( stBrkErr
                       , ACCI_NOBRK_BP                                             /* BIT1 */
                       , (Brk_bACCDeclDem
                         && (ACCI_stBrkDemRls == ACCI_NOBREAK))
                       );
            /* when there is no demand from ACC oder no active brake system available */
            /* AND there is request for any braking  */
            SrvB_PutBit( stBrkErr
                       , ACCI_RLSSTND_BP                                           /* BIT2 */
                       , (  (!(Brk_bACCDeclDem && Brk_bActvBrkSys))
                         && (ACCI_stBrkDemRls == ACCI_RLSSTND))
                       );
            /* when there no active brake system or when there is a demand from ACC  */
            /* brake request is in standby status */
            SrvB_PutBit( stBrkErr
                       , ACCI_STND_BP                                              /* BIT3 */
                       , (  (Brk_bACCDeclDem || (!Brk_bActvBrkSys))
                         && (ACCI_stBrkDemRls == ACCI_STND))
                       );
            /* Error Status of ECD */
            SrvB_PutBit( stBrkErr
                       , ACCI_ACTBRKSYSAVL_BP                                      /* BIT4 */
                       , (Brk_bECDErr && (DSM_GetDscPermission(FId_ACCIBrk8TO)))
                       );
            /* Error Status of ESP-ECU */
            SrvB_PutBit( stBrkErr
                       , ACCI_ESPSYSERR_BP                                         /* BIT5 */
                       , (StbIntv_bESPErr && (DSM_GetDscPermission(FId_ACCIBrk1TO)))
                       );
            /* Deceleration demand plausibility status */
            SrvB_PutBit( stBrkErr
                       , ACCI_ACC1CON_BP                                           /* BIT6 */
                       , (Brk_bDeclDemFrmNoPlaus && (DSM_GetDscPermission(FId_ACCIBrk8TO)))
                       );
            /* ESP deactivation status update */
            /* ESP is deactivated AND ACC is in either ACTIVE OR ENGFAULT OR OVERRIDE state */
            stBrkErrESP = (  (StbIntv_bTCSDeActv || StbIntv_bESPDeActv)
                          && (  (ACCI_stState == ACCI_ACTIVE)
                             || (ACCI_stState == ACCI_ENGFAULT)
                             || (ACCI_stState == ACCI_OVERRIDE)
                             )
                          );
            /* detect a positive(turn on) edge of stBrkErrESP after Debounce */
            /* set debounce parameters for debouncing */
            /* MISRA RULE 10.1 VIOLATION: Warning has to be surpressed due to Srv library */
            SrvX_DebounceSetparam(&debParam_ESPDeact, TIME_DEB_ZERO, ACCI_tiDebESPDef_C);

            stBrkErrESPDeb = SrvX_Debounce(stBrkErrESP,
                                           &debState_ESPDeact,
                                           &debParam_ESPDeact,
                                           DT);
            /* update ESP deactivation status after debouncing */
            SrvB_PutBit( stBrkErr
                       , ACCI_ESPDEACT_BP                                          /* BIT7 */
                       , stBrkErrESPDeb
                       );
        }

        /*******************************************/
        /*          Status of Brake                */
        /*******************************************/

        /* Brake status check */
        if(  ((Brk_st & ACCI_stDrvBrkMsk_C) != 0)             /* Brake status is set */
              || (Brk_bDrvBrk)                                    /* case:DRIVER BRAKES */
              )
        {
            /* update the brake status with DriverBrakes */
            stBrk = ACCI_DRIVERBREAKS;
        }
        else
        {
            /* ACC break demand from CAN message BRK8ACC */
            if(   (Brk_bACCDeclDem)
              &&  (!(Brk_bDeclGovErr && stDeclGovErrOld))
              )
            {
                /* update the brake status with ACC Brakes */
                stBrk = ACCI_ACCBREAKS;
            }
            else /* if none of the above conditions are true */
            {
                /* update the brake status with  NO Brakes */
                stBrk = ACCI_NOBREAK;
            }
        }

        /* update the brake Error status with BRK1 and BRK8 */
        /* MISRA RULE 12.6 VIOLATION: The bitwise expression in the Right hand operand of logical operator || has no side effects */
        SrvB_PutBit( stBrk
                   , ACCI_STBRK_NAV_BP
                   , ( (!DSM_GetDscPermission(FId_ACCIBrkTmpDef))
                       ||  (stBrkErr & ACCI_stBrkNotAvMsk_C)
                     )
                   );

        /* update the brake status with non-availability if brake booster information */
        SrvB_PutBit(stBrk, ACCI_STBRK_ERR_BP, (!DSM_GetDscPermission(FId_ACCIBrkIRev)));

    }
    /* if GRA with acceleration interface is present (without GRA+) */
    else
    {
        stBrk     = 0;
    }
    ACCI_stBrk = stBrk; /* update the message with the local variable */

    /* store the old status */
    stDeclGovErrOld = Brk_bDeclGovErr;

    /**********************************************/
    /********        Error Debounce        ********/
    /**********************************************/
    /***********************   Brake status error   ***********************/
    /* report status to DFC */
    /* MISRA RULE 16.10 VIOLATION: Return value is not required */
    DSM_DebRepCheck( DFC_ACCIBrkErr,
                     ((bool)((stBrkErr & ACCI_stBrkErrMsk_C) != 0 )) ?
                     DSM_FAULT_PERCENT_100:DSM_FAULT_PERCENT_00,
                     0,(uint32)DT);

    /***********************   Brake Plausibility error   ***********************/
    /* report status to DFC */
    /* MISRA RULE 16.10 VIOLATION: Return value is not required */
    DSM_DebRepCheck( DFC_ACCIBrkNPL,
                     ((bool)((stBrkErr & ACCI_stBrkNPLMsk_C) != 0)) ?
                     DSM_FAULT_PERCENT_100:DSM_FAULT_PERCENT_00,
                     0,(uint32)DT);

    /**************************************************************************************
     ****************        Wrong coding Plausibility check          *********************
     **************************************************************************************/

    /* plausibility check of ECU coding for AUDI and VW */

    /* plausibility check conditions specific to AUDI */

    if(CoVMD_swtACCF2S == COVMD_ACCSTD)
    {   /* standard ACC is selected */
        stACCTyp = (ACC_stTyp == 0);
    }
    else
    {   /* ACC follow to stop is selected */
        stACCTyp = (ACC_stTyp == 1);
    }

    if(ACCI_swtCodeChk_C != 0)
    {
        stActvBrkSysPrs = TRUE;
        stACCInvalid    = TRUE;
        stfidsmls       = (!DSM_GetDscPermission(FId_ACCIWrongCodedSMLS2));
        stACCTyp        = TRUE;
    }
    /* plausibility check conditions specific to VW */
    else
    {
        stActvBrkSysPrs = Brk_bActvBrkSysPrs;
        stACCInvalid    = (!ACC_bFrmRx);
        stfidsmls       = (!DSM_GetDscPermission(FId_ACCIWrongCodedSMLS));
    }

    switch(CoVMD_swtCCSel)
    {
        /* Cruise Control is enabled and EEPROM switch GRA */
        case COVMD_CRCTL:
        {
            /* SMLS code value is either TWO or THREE*/
            /* AND ACC status message is not received correctly => condition specific to VW */
            /* AND brake intervention is not allowed */
            if(  ((CrC_stCodSMLS == ACCI_SMLS_TWO) || (CrC_stCodSMLS == ACCI_SMLS_THREE))
              && stACCInvalid
              && (!(SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE)))/* No GRA+ */
              )
            {
                /* ECU is correctly coded for GRA */
                stGRA = TRUE;
            }
            /* Cruise Control is enabled with GRA+ */
            else
            {
                /* SMLS code value is either TWO or THREE*/
                /* AND brake intervention is allowed */
                /* AND active brake system is available => condition specific to VW */
                /* AND ACC status message is not received correctly => condition specific to VW */
                if(  ((CrC_stCodSMLS == ACCI_SMLS_TWO) || (CrC_stCodSMLS == ACCI_SMLS_THREE))
                  && (SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE))/* GRA+ */
                  && stActvBrkSysPrs
                  && stACCInvalid
                  )
                {
                    /* ECU is correctly coded for GRA+ */
                    stGRAPlus = TRUE;
                }
            }
            break;
        }
        /* Cruise Control is enabled and EEPROM switch ACC */
        case COVMD_ACCI:
        {
            /* ACC status message is received correctly => condition specific to VW */
            /* AND active brake system is available => condition specific to VW */
            /* AND SMLS code vlaue is FOUR or FIVE */
            /* AND ACC message is consistent */
            if(  stActvBrkSysPrs
              && ((CrC_stCodSMLS == ACCI_SMLS_FOUR) || (CrC_stCodSMLS == ACCI_SMLS_FIVE))
              && stACCTyp
              )
            {
                /* ECU is correctly coded for ACC */
                stACC = TRUE;
            }
            break;
        }
        /* case Neither GRA nor ACC */
        default:
        {
            /* SMLS code value is ZERO or ONE */
            /* AND ACC status message is not received correctly => condition specific to VW */
            if(  ((CrC_stCodSMLS == ACCI_SMLS_ZERO) || (CrC_stCodSMLS == ACCI_SMLS_ONE))
              && stACCInvalid
              )
            {
                /* ECU is correctly coded for neither ACC nor GRA */
                stNotGRANotACC = TRUE;
            }
            break;
        }
    }
    /* ECU is correctly coded if any of the coding status is true */
    stCorrectCoded = (stNotGRANotACC || stACC || stGRA || stGRAPlus);

    /* calculation of SIG error for engine ECU coding */
    stWrongCodedSIG = (CrC_stCodSMLS == ACCI_SMLS_SIX) || (CrC_stCodSMLS == ACCI_SMLS_SEVEN);

    /* Calculation of stCorrectCodedAft for NPL error for engine ECU coding */
    /* MISRA RULE 12.6 VIOLATION: The bitwise expression in the Left hand operand of logical operator || has no side effects */
    stCorrectCodedAft = ( (stCorrectCoded || stfidsmls )
                          ||( (CrC_stErr & ACCI_stCrCErrMsk_C)
                          ||(stWrongCodedSIG)
                          )
                        );

    /* Wrongly coded ACC or GRA or GRA+ NPL error report */
    /*  report error to DSM */
    /* MISRA RULE 16.10 VIOLATION: Return value is not required */
    DSM_DebRepCheck( DFC_ACCIWrongCoded,
                     ((bool)(!stCorrectCodedAft)) ? DSM_FAULT_PERCENT_100:DSM_FAULT_PERCENT_00,
                     0,(uint32)DT);

    /* engine ECU coding SIG error report */
    /*  report error to DSM */
    /* MISRA RULE 16.10 VIOLATION: Return value is not required */
    DSM_DebRepCheck( DFC_ACCIWrongCodedSIG,
                     ((bool)(stWrongCodedSIG)) ? DSM_FAULT_PERCENT_100:DSM_FAULT_PERCENT_00,
                     0,(uint32)DT);

    /* update all the messages and measuring points
    stBrkErr         => ACCI_stBrkErr
    stNotGRANotACC   => ACCI_stNotGRANotACC_mp
    stACC            => ACCI_stACC_mp
    stGRA            => ACCI_stGRA_mp
    stGRAPlus        => ACCI_stGRAPlus_mp
    stCorrectCoded   => ACCI_stCorrectCoded_mp
    stCorrectCodedAft => ACCI_stCorrectCodedAft_mp
    stWrongCodedSIG  => ACCI_stWrongCodedSIG_mp
    stBrkErrESP      => ACCI_stBrkErrESP_mp */

    ACCI_stSensErr_mp = stSensErr;
    ACCI_stBrkErr = stBrkErr;
    ACCI_stNotGRANotACC_mp = stNotGRANotACC;
    ACCI_stACC_mp = stACC;
    ACCI_stGRA_mp = stGRA;
    ACCI_stGRAPlus_mp = stGRAPlus;
    ACCI_stCorrectCoded_mp = stCorrectCoded;
    ACCI_stCorrectCodedAft_mp = stCorrectCodedAft;
    ACCI_stWrongCodedSIG_mp = stWrongCodedSIG;
    ACCI_stBrkErrESP_mp = stBrkErrESP;

    #if defined(ACCI_CALCREQ_END_BYP)
    ACCI_CALCREQ_END_BYP
    #endif

}
