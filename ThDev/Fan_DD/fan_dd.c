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
 * Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $generated_:$
 *************************************************************************
 *
 * $FDEF______:$
 *
 *************************************************************************
 * Points to be taken into consideration when/if the module is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History___:
 *
 *************************************************************************
 </RBHead>*/

#define _FAN_DD_C      /* Used by own header to determine that it is included by its owner.      */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/

#include "common.h"
#include "fan_dd_inf.h"

/**************************************************************************************************/
/*                                                                                                */
/* Static variables                                                                               */
/*                                                                                                */
/**************************************************************************************************/
#if (FAN_NUMPWMOUT_SY!=0)
__PRAGMA_USE__thmdev__20ms__RAM__s16__START
static DevLib_PWMOutStat_t Fan_PWMOutStat[FAN_NUMPWMOUT_SY];
__PRAGMA_USE__thmdev__20ms__RAM__s16__END
#endif

#if (FAN_NUMDIGOUT_SY!=0)
__PRAGMA_USE__thmdev__20ms__RAM__s16__START
static DevLib_DigOutStat_t Fan_DigOutStat[FAN_NUMDIGOUT_SY];
__PRAGMA_USE__thmdev__20ms__RAM__s16__END
#endif
/**************************************************************************************************/
/* Process Name        : Fan_DD_Proc_Ini()                                                        */
/* Process description : This process performs the following actions                              */
/*                       - Initialisation of output duty cycles to the actuators                  */
/*                                                                                                */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                                                                                                */
/**************************************************************************************************/

/* Initialisation Process */

void Fan_DD_Proc_Ini(void)
{
    #if ((FAN_NUMPWMOUT_SY != 0) || (FAN_NUMDIGOUT_SY !=0 ))
    uint8        idx;                                  /* Index                                  */
    #endif

    #if (FAN_NUMPWMOUT_SY !=0)
    for (idx = 0 ; idx < FAN_NUMPWMOUT_SY ; idx++)
    {
        Fan_rPs[idx] = DTY_CYC_MIN;/* Initialize the output duty cycles to actuators as zero */
        Fan_PWMOutStat[idx].ctTstDne =  0; /* No. of test done = 0 */
        Fan_PWMOutStat[idx].stPrevTstRslt = 0;/* Previous test result initiallised to no error*/
    }
    #endif
    #if (FAN_NUMDIGOUT_SY !=0)
    for (idx = 0 ; idx < FAN_NUMDIGOUT_SY ; idx++)
    {
        Fan_stPs[idx] = FALSE;
        Fan_DigOutStat[idx].ctTstDne      = 0;  /* No. of test done = 0                         */
        Fan_DigOutStat[idx].stPrevTstRslt = 0;  /* Previous test result initiallised to no error*/
    }
    #endif
} /* Initialisation completed */

/**************************************************************************************************/
/* Process Name        : Fan_DD_Proc()                                                            */
/* Process description : This process performs the following actions                              */
/*                       -- error handling and Battery voltage correction                         */
/*                          using device library functions                                        */
/*                       -- default output value incase of an error                               */
/*                       -- output dutycycle to the actuator using hardware encapsulation function*/
/* Since this component driver uses single PWM power stage the same signal name has to be passed  */
/* to the device library function.                                                                */
/*                                                                                                */
/* Input parameters    : Name                 Description                                         */
/*                       DevLib_stPwrStgEnaX   Powerstage status depending on Engine conditions   */
/*                                            and battery voltage                                 */
/*                       BattU_facCor         Battery correction factor                           */
/*                       Fan_rX                Actuator setpoint value calculated from the        */
/*                                            valve lift ratio from ASW                           */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                                                                                                */
/*                       Fan_rPs              Duty cycle to the actuator after limitation         */
/*                                            and error handling                                  */
/*                                                                                                */
/*                                                                                                */
/**************************************************************************************************/

/* Process body */
void Fan_DD_Proc(void)
{

    #if ((FAN_NUMPWMOUT_SY != 0) || (FAN_NUMDIGOUT_SY !=0 ))
    uint8        idx;                                  /* Index                                  */
    #endif

    /* PWM Power stage implementation */    
    #if(FAN_NUMPWMOUT_SY != 0)
    const DevLib_PWMOutPar_t *ptrPwmOutFan[FAN_NUMPWMOUT_SY];/* Array of pointer for Fan_PwmOut structure*/
    const Pwmout_appar_t *ptrPwmFan[FAN_NUMPWMOUT_SY]; /* Array of pointer for Fan_Pwm structure  */
    Pwmout_signal_t ptrPwmSig[FAN_NUMPWMOUT_SY];       /* Array of pwm signals                    */
    sint16 rPsFan[FAN_NUMPWMOUT_SY];                   /* Local variable for output duty cycle    */
    sint16 rFan[FAN_NUMPWMOUT_SY];                     /* Local variable for input ratio          */
    uint8  stFanActrPWMDSQ;                            /* Local variable for signal Quality       */
    uint8  stPwmPwrStgDiaDis;                          /* Powerstage diagnosis disable status     */
    uint8  stFanPWMATS;                                /* Local variable for status of ATS signal */
    uint8  pwmnumActrID[FAN_NUMPWMOUT_SY];             /* Local array for actuator IDs            */
    uint8  _bCodAvlPwm[FAN_NUMPWMOUT_SY];
    #endif

    #if(FAN_NUMDIGOUT_SY !=0 )
    uint8        stFan[FAN_NUMDIGOUT_SY];              /* Variable to hold Fan state             */
    const DevLib_DigOutPar_t *ptrDigOutFan[FAN_NUMDIGOUT_SY];/* Array of pointer for Fan_DigOut structure*/
    Dio_Signal_t stDigPin[FAN_NUMDIGOUT_SY];           /* Local array to hold DIO signals         */
    uint32       stPsErr[FAN_NUMDIGOUT_SY];            /* Ps error information                    */
    uint8        stPwrStgDiaDis;                       /* Powerstage diagnosis disable status     */
    uint8        numActrID[FAN_NUMDIGOUT_SY];          /* Local array for actuator IDs            */
    uint8        stPs[FAN_NUMDIGOUT_SY];               /* status of fan device                    */
    uint8        stShtOff[FAN_NUMDIGOUT_SY];           /* Power stage shutoff status              */
    uint8        stFanActrDIODSQ ;                     /* Local Variable for Signal Quality       */
    uint8        stFanDIOATS;                          /* local variable for ATS Status           */
    uint8        _bCodAvlDig[FAN_NUMDIGOUT_SY];
    #endif

    /* */
    #if (FAN_NUMDIGOUT_SY >= 1)
    static uint8        state;
    #endif
    #if (FAN_NUMDIGOUT_SY >= 2)
    static uint8        state2;
    #endif
    #if (FAN_NUMDIGOUT_SY == 3)
    static uint8        state3;
    #endif

    #if(FAN_NUMPWMOUT_SY != 0)

    #if (FAN_NUMPWMOUT_SY >= 1)
    /* Assign the actuator IDs */
    pwmnumActrID[0] = FanPWM0_O_P_ATS;
    /* Assign output signal name */
    ptrPwmSig[0] =Fan0_O_P;
    /* Assign input to the Local Array*/
    rFan[0]= Fan_r;
    /* Substitute the request with actuator test value if ATS is active */
    ATS_SubsVal (&rFan[0], pwmnumActrID[0]);
    /* converting fan ratio to duty cycle */
    rPsFan[0] = SrvX_IpoCurveS16(rFan[0],Fan_rCnv0_CUR);
    /* Assign the address of Fan_PwmOut% structure to the pointer */
    ptrPwmOutFan[0] = &Fan_PwmOut0;
    /* Assign the address of Fan_Pwm% structure to the pointer */
    ptrPwmFan[0]    = &Fan_Pwm0;

    _bCodAvlPwm[0] = TRUE;
    #if (FAN_CODAVL_SY==1)
    _bCodAvlPwm[0] = Fan_bCodAvlPwm1;
    #endif

    #endif

    #if (FAN_NUMPWMOUT_SY >= 2)
    /* Assign the actuator IDs */
    pwmnumActrID[1] = FanPWM1_O_P_ATS;
    /* Assign output signal name */
    ptrPwmSig[1] =Fan1_O_P;

    /* Assign input to the Local Array*/
    rFan[1]= Fan_r2 ;
    /* Substitute the request with actuator test value if ATS is active */
    ATS_SubsVal (&rFan[1], pwmnumActrID[1]);
    /* converting fan ratio to duty cycle */
    rPsFan[1] = SrvX_IpoCurveS16(rFan[1],Fan_rCnv1_CUR);
    /* Assign the address of Fan_PwmOut% structure to the pointer */
    ptrPwmOutFan[1] = &Fan_PwmOut1;
    /* Assign the address of Fan_Pwm% structure to the pointer */
    ptrPwmFan[1]    = &Fan_Pwm1;

    _bCodAvlPwm[1] = TRUE;
    #if (FAN_CODAVL_SY==1)    
    _bCodAvlPwm[1] = Fan_bCodAvlPwm2;    
    #endif

    #endif

    #if (FAN_NUMPWMOUT_SY == 3)
    /* Assign the actuator IDs */
    pwmnumActrID[2] = FanPWM2_O_P_ATS;
    /* Assign output signal name */
    ptrPwmSig[2] = Fan2_O_P;
    /* Assign input to the Local Array*/
    rFan[2]= Fan_r3;
    /* Substitute the request with actuator test value if ATS is active */
    ATS_SubsVal (&rFan[2], pwmnumActrID[2]);
    /* converting fan ratio to duty cycle */
    rPsFan[2] = SrvX_IpoCurveS16(rFan[2],Fan_rCnv2_CUR);
    /* Assign the address of Fan_PwmOut% structure to the pointer */
    ptrPwmOutFan[2] = &Fan_PwmOut2;
    /* Assign the address of Fan_Pwm% structure to the pointer */
    ptrPwmFan[2]    = &Fan_Pwm2;

    _bCodAvlPwm[2] = TRUE;
    #if (FAN_CODAVL_SY==1)
    _bCodAvlPwm[2] = Fan_bCodAvlPwm3;
    #endif

    #endif

    #if (FAN_NUMPWMOUT_SY > 3)       /* Throw a compilation error for wrong number of powerstages */
        #error System constant "FAN_NUMPWMOUT_SY" is assigned a value other than 1 or 2 or 3.
        #error A maximum of 3 PWM power stages are supported.
    #endif
    

    for (idx = 0 ; idx < FAN_NUMPWMOUT_SY ; idx++)
    {
        /* Initialize the signal quality to be OK */
        stFanActrPWMDSQ = DSM_QUAL_ALL_OK;

        /* Power stage Diagnosis disable status */
        stPwmPwrStgDiaDis = (uint8) ((_bCodAvlPwm[idx]==FALSE) || ( (DevLib_stPwrStgEnaCond & Fan_stPsDiaDisblPWM_CA[idx]) > 0 ));

        /*     Function used to do Error handling, battery correction and Limitation */
        DevLib_PWMOutErrHndlr  (&rPsFan[idx],                /* pointer for the output duty cycle */
                                stPwmPwrStgDiaDis,                  /* powerstage diagnosis status*/
                                BattU_facCor,                       /* battery correction factor  */
                                ptrPwmSig[idx],                     /* PWM signal name            */
                                DSM_DFCArray(DFC_FanPWMSCB,idx),    /* DFC for SCB                */
                                DSM_DFCArray(DFC_FanPWMSCG,idx),    /* DFC for SCG                */
                                DSM_DFCArray(DFC_FanPWMOL,idx),     /* DFC for open load          */
                                DSM_DFCArray(DFC_FanPWMOvrTemp,idx),/* DFC for Ovr temperature    */
                                ptrPwmOutFan[idx],                  /* Diagnosis paramters        */
                                &Fan_PWMOutStat[idx],               /* Static structure           */
                                DT
                                );

        stFanPWMATS = ATS_GetStatus(pwmnumActrID[idx]) ;
        /* Evaluate the signal quality */
        if ( stFanPWMATS != ATS_ST_ACT )
        {  /* Setvalue from ASW is the input to DE */

            /* Is a battery voltage within limits? */
            if ((DevLib_stPwrStgEnaCond & DEVLIB_BATT_ERR_BMSK)== 0)
            {
                /* If battery voltage correction in not done when it is required */
                if ((SrvB_GetBit(DevLib_stPwrStgEnaCond,DEVLIB_PSDISBL_BATTCORFAC_BP) != FALSE )
                &&(ptrPwmOutFan[idx]->swtBattCor_C == FALSE)
                )
                {
               /* Actuator can exhibit a reduced performance-but it was decided by application*/
                    stFanActrPWMDSQ = DSM_QUAL_2;
                }
            }
            else
            {
                /* Battery voltage is HIGH/LOW- The actuator may exhibit a reduced performance*/
                stFanActrPWMDSQ =  DSM_QUAL_REDUCED;
            }
        }
        else
        {
            /* Actuator test active - the actuator is not controllable for the control function*/
            stFanActrPWMDSQ = DSM_QUAL_TESTER;
        }
                     
            /* Is a shutoff of the power stage required due to Ps errors and powerstage disabling? */
        if (((DevLib_stPwrStgEnaCond & Fan_stPsDisblPWM_CA[idx]) != FALSE)
            || (SrvB_GetBit(Fan_PWMOutStat[idx].stPrevTstRslt,DEVLIB_SHTOFF_BP)!= FALSE)
            || (_bCodAvlPwm[idx]==FALSE))
        {
            /* If the powerstage should not be disabled during ATS intervention */
            if
            (!(   ( FAN_ATSINTVMOD_SY == DE_ATSINTVMOD_SHOFFBYP )
            && ( stFanPWMATS == ATS_ST_ACT )))
            {
                /* Call the power stage switch off function */
                Pwmout_SwitchOffFunc(ptrPwmSig[idx]);

                /* Update the output duty cycle value to be MINIMUM - indicating shut-off */
                rPsFan[idx] = DTY_CYC_MIN;

                stFanActrPWMDSQ = DSM_QUAL_INVALID;
            }
        }
        else
        {
            /* Out put the final duty cycle to the powerstage  */
            Pwm_Out (
            ptrPwmSig[idx],
            rPsFan[idx],          /* duty cycle          */
            ptrPwmFan[idx]              /* parameter structure */
            );
        }

        /* Update message before end of process */
        Fan_rPs[idx] = rPsFan[idx];
        /* Report the Signal Quality to the DSM */
        DSM_RepSignalQuality(DSM_DSQArray(DSQ_FanPWM,idx),stFanActrPWMDSQ);

    } /*End of for loop */

    #endif

    /* Digital Power stage implementation */

    #if(FAN_NUMDIGOUT_SY !=0 )

    #if (FAN_NUMDIGOUT_SY >= 1)
    stDigPin[0] =  Fan0_O_D;
    /* Update the array variable with fan request value */
    stFan[0] = (uint8)(SrvB_SwitchHystLR_S32_B(Fan_r, Fan_rHysLo_CA[0], Fan_rHysHi_CA[0], &state )) ;
    /* Get the Error Information */
    stPsErr[0] = Dio_GetErrorInfo(Fan0_O_D);
    /* Assign the actuator IDs */
    numActrID[0] =FanDig0_O_D_ATS;
    /* Assign the address of Fan_DigOut% structure to the pointer */
    ptrDigOutFan[0] = &Fan_DigOut0;

    _bCodAvlDig[0] = TRUE;
    #if (FAN_CODAVL_SY==1)
    _bCodAvlDig[0] = Fan_bCodAvlDig1;
    #endif

    #endif

    #if (FAN_NUMDIGOUT_SY >= 2)
    stDigPin[1] =  Fan1_O_D;
    /* Update the array variable with fan request value */
    stFan[1] = (uint8)(SrvB_SwitchHystLR_S32_B(Fan_r2, Fan_rHysLo_CA[1], Fan_rHysHi_CA[1], &state2 ));
    /* Get the Error Information */
    stPsErr[1] = Dio_GetErrorInfo(Fan1_O_D);
    /* Assign the actuator IDs */
    numActrID[1] = FanDig1_O_D_ATS;
    /* Assign the address of Fan_DigOut% structure to the pointer */
    ptrDigOutFan[1] = &Fan_DigOut1;

    _bCodAvlDig[1] = TRUE;
    #if (FAN_CODAVL_SY==1)    
    _bCodAvlDig[1] = Fan_bCodAvlDig2;   
    #endif

    #endif

    #if (FAN_NUMDIGOUT_SY == 3)
    stDigPin[2] =  Fan2_O_D;
    /* Update the array variable with fan request value */
    stFan[2] = (uint8)(SrvB_SwitchHystLR_S32_B(Fan_r3, Fan_rHysLo_CA[2], Fan_rHysHi_CA[2], &state3 ));
    /* Get the Error Information */
    stPsErr[2] = Dio_GetErrorInfo(Fan2_O_D);
    /* Assign the actuator IDs */
    numActrID[2] = FanDig2_O_D_ATS;
    /* Assign the address of Fan_DigOut% structure to the pointer */
    ptrDigOutFan[2] = &Fan_DigOut2;

    _bCodAvlDig[2] = TRUE;
    #if (FAN_CODAVL_SY==1)
    _bCodAvlDig[2] = Fan_bCodAvlDig3;
    #endif

    #endif

    #if (FAN_NUMDIGOUT_SY > 3)       /* Throw a compilation error for wrong number of powerstages */
        #error System constant "FAN_NUMDIGOUT_SY" is assigned a value other than 1 or 2 or 3.
        #error A maximum of 3 digital power stages are supported.
    #endif
    

    for (idx = 0 ; idx < FAN_NUMDIGOUT_SY ; idx++)
    {
        /* Initialise the shutoff state to no shutoff is required */
        stShtOff[idx] = FALSE;
        /* Local copy of the input status  */
        stPs[idx] = stFan[idx];
        /* Initialize the signal quality to be OK */
        stFanActrDIODSQ = DSM_QUAL_ALL_OK;
        /* Substitute the request status with actuator test (if active) request value */
        ATS_SubsVal8 (&stPs[idx], numActrID[idx]);
        /* Power stage Diagnosis disable status */
        stPwrStgDiaDis = (uint8) ((_bCodAvlDig[idx]==FALSE) || (( DevLib_stPwrStgEnaCond & Fan_stPsDiaDisblDIO_CA[idx]) > 0 ));

        /* Call the Device Library for error handling */
        DevLib_DigOutErrHndlr(stPsErr[idx]                    /* Diagnosis information for the Ps */
                            ,stPwrStgDiaDis                     /* Switch to disable Ps diagnosis */
                            ,stDigPin[idx]                      /* Digital output signal name     */
                            ,DSM_DFCArray(DFC_FanDIOSCB,idx)    /* DFC for SCB                    */
                            ,DSM_DFCArray(DFC_FanDIOSCG,idx)    /* DFC for SCG                    */
                            ,DSM_DFCArray(DFC_FanDIOOL,idx)     /* DFC for OL                     */
                            ,DSM_DFCArray(DFC_FanDIOOvrTemp,idx)
                            ,ptrDigOutFan[idx]                  /* Parameter structure            */
                            ,&Fan_DigOutStat[idx]               /* Static structure               */
                            ,DT                                 /* Process scheduling time DT     */
                            );
        stFanDIOATS = ATS_GetStatus(numActrID[idx]);
        if(stFanDIOATS == ATS_ST_ACT)
        {
            stFanActrDIODSQ= DSM_QUAL_TESTER;
        }

        /* Check if shut-off of the power stage is required due to errors or Engine states*/
        if (  ((DevLib_stPwrStgEnaCond & Fan_stPsDisDIO_CA[idx]) != FALSE)
        ||(SrvB_GetBit(Fan_DigOutStat[idx].stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) != 0)
        ||(_bCodAvlDig[idx]==FALSE))
        {
           /* If the powerstage should not be disabled during ATS intervention */
           /* MISRA RULE 52 VIOLATION:Can be ignored */
            if(!(   ( FAN_ATSINTVMOD_SY == DE_ATSINTVMOD_SHOFFBYP )
            && ( stFanDIOATS == ATS_ST_ACT )))
            {
                /* Shut-off of the power stage is required */
                stShtOff[idx] = TRUE;

                /* Set the output status to zero */
                stPs[idx] =  FALSE;

                /* Update the signal quality to be INVALID */
                stFanActrDIODSQ = DSM_QUAL_INVALID;

            }

        }
        /* Return the value passed to the actuator to the ATS function */
        ATS_UpdActrVal8 (stPs[idx], numActrID[idx]);

        /* Update the output message */
        Fan_stPs[idx] = stPs[idx];
        /* Report the Signal Quality to the DSM */
        DSM_RepSignalQuality(DSM_DSQArray(DSQ_FanDIO,idx),stFanActrDIODSQ);

        /* rout the signal to the powerstage */
        /* Out put the final digital output to the powerstage */

        /* Check if shut off is not required */
        #if(FAN_NUMDIGOUT_SY>=1)
        if(idx == 0)
        {
            if(stShtOff[0] == FALSE )
            {
                /* MISRA RULE 54 VIOLATION: This is visible in case of dummy configuration due to Dio_Set function call */
                /* Output the status to the power stage */
                Dio_Set(Fan0_O_D,stPs[idx]);
            }
            else
            {
                    /* Shut off the power stage */
                Dio_SwitchOffFunc(Fan0_O_D);
            }

        }
        #endif
        #if(FAN_NUMDIGOUT_SY>=2)
        if(idx == 1)
        {
            if(stShtOff[1] == FALSE )
            {
                /* MISRA RULE 54 VIOLATION: This is visible in case of dummy configuration due to Dio_Set function call */
                /* Output the status to the power stage */
                Dio_Set(Fan1_O_D,stPs[idx]);
            }
            else
            {
                /* Shut off the power stage */
                Dio_SwitchOffFunc(Fan1_O_D);
            }
        }

        #endif
        #if(FAN_NUMDIGOUT_SY==3)
        if(idx == 2)
        {
            if(stShtOff[2] == FALSE )
            {
                /* Output the status to the power stage */
                Dio_Set(Fan2_O_D,stPs[idx]);
            }
            else
            {
                /* Shut off the power stage */
                Dio_SwitchOffFunc(Fan2_O_D);
            }

        }



        #endif
    }/* end of for  */
    #endif
}
