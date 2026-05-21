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


#ifndef _EMDMP_DD_INL3_H
#define _EMDMP_DD_INL3_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      Inline function header of atomic component EMDmp_DD
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#if (EMDMP_DD_INLINE_ENABLE != 0)
  #define EMDMP_DD_INLINE LOCAL_INLINE              /* inline implementation for EMDMP_DD on   */
#else
  #define EMDMP_DD_INLINE static                        /* inline implementation for EMDMP_DD off  */
#endif

/*  Static declarations  used by inline fuctions      */
#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
static DevLib_DigOutStat_t EMDmp_DigOutStat[EMDMP_NUMPS_SY];
#endif
#if (EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2)
static DevLib_PWMOutStat_t EMDmp_PWMOutStat;
#endif

/**********************************************************************************************/
/*  FUNCTION PROTOTYPES                                                                       */
/**********************************************************************************************/


EMDMP_DD_INLINE void EMDmp_DDSet_DigOut(void);
EMDMP_DD_INLINE void EMDmp_DDInit_DigOut(void);

EMDMP_DD_INLINE void EMDmp_DDInit_DigOut(void)
{
#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    uint8 idx;
    for (idx = 0 ; idx < EMDMP_NUMPS_SY ; idx++)
    {
	
		if(SrvB_GetBit(EMDmp_stInvOut_C, idx))
			{
				initValueRAM(TRUE,&EMDmp_stPs[idx]                     );
			}
		else
			{
				initValueRAM(FALSE,&EMDmp_stPs[idx]                     );
			}
        initValueRAM(0    ,&EMDmp_DigOutStat[idx].ctTstDne      );  /* No. of test done = 0                         */
        initValueRAM(0    ,&EMDmp_DigOutStat[idx].stPrevTstRslt );  /* Previous test result initiallised to no error*/
    }
#endif
#if (EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2)

    /* initialise the out put duty cycle to actuator as zero */
    initValueRAM(DTY_CYC_MIN,&EMDmp_rPs);

    /* Initialize the static varibles */
    initValueRAM(0,&EMDmp_PWMOutStat.ctTstDne);
    initValueRAM(0,&EMDmp_PWMOutStat.stPrevTstRslt);
#endif

}


EMDMP_DD_INLINE void EMDmp_DDSet_DigOut(void)
{
#if (EMDMP_METH_SY != EMDMP_METH_NOTUSED)
    uint8  stPwrStgDiaDis;  /* Powerstage diagnosis disable status */
#endif


#if (EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2)
    sint16 rPsEMDmp;        /* Local variable for setpoint value   */
    uint8  stUBattLowOk;    /* local battery-low status */
    uint8  stPwrStgEnaCond; /* local powerstage condition updated with own BattLo */
    uint8  stDFCCond;       /* local variable for signal Quality   */

#endif
#if ((EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2))
    uint8  idx;                                            /*                               index */
    uint8  numActrID[EMDMP_NUMPS_SY];                        /*     Local array for actuator IDs    */
    uint8 stPs[EMDMP_NUMPS_SY];                     /* status of emdmp device              */
    Dio_Signal_t stDigPin[EMDMP_NUMPS_SY];          /* Local array to hold DIO signals     */
    uint32       stPsErr[EMDMP_NUMPS_SY];           /* Ps error information                */
    uint8        stShtOff[EMDMP_NUMPS_SY];          /* Power stage shutoff status          */
	
    #if (EMDMP_NUMPS_SY == EMDMP_NUMPS_ONE)

      #if (EMDMP_METH_SY == EMDMP_METH_EDC16)

        stDigPin[0] =  EMDmp0_O_D;

        /* Get the Error Information */
        stPsErr[0] = Dio_GetErrorInfo(EMDmp0_O_D);

        /* Assign the actuator IDs */
        numActrID[0] = EMDmpDig0_O_D_ATS;
      #else

        stDigPin[0] =  EMDmp0_O_P;

        /* Get the Error Information */
        stPsErr[0] = Dio_GetErrorInfo(EMDmp0_O_P);
      #endif

    #elif (EMDMP_NUMPS_SY == EMDMP_NUMPS_FOUR)

        stDigPin[0] =  EMDmp0_O_D;
        stDigPin[1] =  EMDmp1_O_D;
        stDigPin[2] =  EMDmp2_O_D;
        stDigPin[3] =  EMDmp3_O_D;

        /* Get the Error Information */
        stPsErr[0] = Dio_GetErrorInfo(EMDmp0_O_D);
        stPsErr[1] = Dio_GetErrorInfo(EMDmp1_O_D);
        stPsErr[2] = Dio_GetErrorInfo(EMDmp2_O_D);
        stPsErr[3] = Dio_GetErrorInfo(EMDmp3_O_D);

        /* Assign the actuator IDs */
        numActrID[0] = EMDmpDig0_O_D_ATS;
        numActrID[1] = EMDmpDig1_O_D_ATS;
        numActrID[2] = EMDmpDig2_O_D_ATS;
        numActrID[3] = EMDmpDig3_O_D_ATS;


    #else       /* Throw a compilation error for wrong number of powerstages */

        #error System constant "EMDMP_NUMPS_SY" is assigned a value other than 1 or 4.

    #endif

    for (idx = 0 ; idx < EMDMP_NUMPS_SY ; idx++)
    {
        if (SrvB_GetBit(EMDmp_swtVal_C,idx) != FALSE)    /* Is the powerstage configured? */
        {
            /* Initialise the shutoff state to no shutoff is required */
            stShtOff[idx] = FALSE;

            /* Conversion from percent to status using hysterisis  */
            stPs[idx] = SrvB_SwitchHystLR_S32_B(EMDmp_r[idx], EMDmp_rThresLo_CA[idx],
                                     EMDmp_rThresHi_CA[idx],&stHys[idx]);

            /* Substitute the request status with actuator test (if active) request value */
            ATS_SubsVal8 (&stPs[idx], numActrID[idx]);

            /* Power stage Diagnosis disable status */
            stPwrStgDiaDis = ( DevLib_stPwrStgEnaCond & EMDmp_stPsDiaDisbl_CA[idx]);

            /* Call the Device Library for error handling */
            DevLib_DigOutErrHndlr ( stPsErr[idx]  // Diagnosis information for the Ps.
                                   ,stPwrStgDiaDis                /* Switch to disable Ps diagnosis */
                                   ,stDigPin[idx]                 /* Digital output signal name     */
                                   ,DSM_DFCArray(DFC_EMDmpSCB,idx)/* DFC for SCB                    */
                                   ,DSM_DFCArray(DFC_EMDmpSCG,idx)/* DFC for SCG                    */
                                   ,DSM_DFCArray(DFC_EMDmpOL,idx) /* DFC for OL                     */
                                   ,DSM_DFCArray(DFC_EMDmpOT, idx)     /* DFC for over temperature       */
                                   ,&EMDmp_DigOut                 /* Parameter structure            */
                                   ,&EMDmp_DigOutStat[idx]        /* Static structure               */
                                   ,DT                            /* Process scheduling time DT     */
                                  );

            /* Check if shut-off of the power stage is required due to errors or Engine states*/
            if (  ((DevLib_stPwrStgEnaCond & EMDmp_stPwrStgDis_CA[idx]) != FALSE)
                ||(SrvB_GetBit(EMDmp_DigOutStat[idx].stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP) != 0))
            {
                /* Shut-off of the power stage is required */
                stShtOff[idx] = TRUE;

                /* Set the output status to zero */
                stPs[idx] =  FALSE;
            }
            else
            {
                /* Do nothing... just to remove MISRA violation */
            }

            /* Return the value passed to the actuator to the ATS function */
            ATS_UpdActrVal8 (stPs[idx], numActrID[idx]);

            /* Update the output message */
			if(SrvB_GetBit(EMDmp_stInvOut_C, idx))
			{
				
				EMDmp_stPs[idx] = !(stPs[idx]);
				stPs[idx] = !(stPs[idx]);
			}
			else
			{
				EMDmp_stPs[idx] = stPs[idx];
			}
        }  /* end of if(SrvB_GetBit(EMDmp_swtVal_C,idx) != FALSE) */
    } /* end of for  */


    /* route the signal to the powerstage */
    /* Out put the final digital output to the powerstage */
    #if (EMDMP_NUMPS_SY == EMDMP_NUMPS_ONE)

        if(SrvB_GetBit(EMDmp_swtVal_C,0) != FALSE)  /* Is first powerstage is configured for */
                                                    /* engine mount damper ?               */

        {

            /* Check if shut off is not required */
            if(stShtOff[0] == FALSE)
            {
                /* Output the status to the power stage */
              #if (EMDMP_METH_SY == EMDMP_METH_EDC16)
                Dio_Set(EMDmp0_O_D , stPs[0]);
              #else
                Dio_Set(EMDmp0_O_P , stPs[0]);
              #endif

            }
            else
            {
                /* Shut off the power stage */
              #if (EMDMP_METH_SY == EMDMP_METH_EDC16)
                Dio_SwitchOffFunc(EMDmp0_O_D);
              #else
                Dio_SwitchOffFunc(EMDmp0_O_P);
              #endif
            }

        }
    #elif   (EMDMP_NUMPS_SY == EMDMP_NUMPS_FOUR)

        if(SrvB_GetBit(EMDmp_swtVal_C,0) != FALSE)     /* first power stage is configured */
        {
            /* Check if shut off is not required for first power stage */
            if(stShtOff[0] == FALSE )
            {
                /* Output the status to the power stage */
                Dio_Set(EMDmp0_O_D , stPs[0]);
            }
            else
            {
                /* Shut off the power stage */
                Dio_SwitchOffFunc(EMDmp0_O_D);
            }

        }

        if(SrvB_GetBit(EMDmp_swtVal_C,1) != FALSE)   /* second power stage is configured */
        {
            /* Check if shut off is not required for the second power stage */
            if(stShtOff[1] == FALSE )
            {
                /* Output the status to the power stage */
                Dio_Set(EMDmp1_O_D , stPs[1]);
            }
            else
            {
                /* Shut off the power stage */
                Dio_SwitchOffFunc(EMDmp1_O_D);
            }

        }

        if(SrvB_GetBit(EMDmp_swtVal_C,2) != FALSE)   /* Third power stage is configured */
        {
            /* Check if shut off is not required for the Third stage */
            if(stShtOff[2] == FALSE )
            {
                /* Output the status to the power stage */
                Dio_Set(EMDmp2_O_D , stPs[2]);
            }
            else
            {
                /* Shut off the power stage */
                Dio_SwitchOffFunc(EMDmp2_O_D);
            }

        }

        if(SrvB_GetBit(EMDmp_swtVal_C,3) != FALSE)   /* Fourth power stage is configured */
        {
            /* Check if shut off is not required for the Fourth power stage */
            if(stShtOff[3] == FALSE )
            {
                /* Output the status to the power stage */
                Dio_Set(EMDmp3_O_D , stPs[3]);
            }
            else
            {
                /* Shut off the power stage */
                Dio_SwitchOffFunc(EMDmp3_O_D);
            }

        }

    #endif
#endif /* (EMDMP_METH_SY == EMDMP_METH_EDC16) || (EMDMP_METH_SY == EMDMP_METH_1AND2) */

#if (EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2)
    /* Get the input control ratio */
    EMDmp_rLoc = EMDmp_r[0];

    /* converting the setpoint value to duty cycle */
    rPsEMDmp = SrvX_IpoCurveS16(EMDmp_rLoc,EMDmp_rCnv_CUR);

    /* Power stage Diagnosis disable status with local BattU_u limit */
        /* Test state of local battery low detection */
    stUBattLowOk = SrvB_SwitchHystLR_S32_B(BattU_u, EMDmp_uBattLoHysLo_C, EMDmp_uBattLoHysHi_C, &stBattLoHys);
        /* create local copy of the global condition */
    stPwrStgEnaCond = DevLib_stPwrStgEnaCond;
        /* replace global bit for battery-low by local */
    SrvB_ClrBit( stPwrStgEnaCond, DEVLIB_PSDISBL_LOWBATTU_BP);
    SrvB_PutBit( stPwrStgEnaCond, DEVLIB_PSDISBL_LOWBATTU_BP, !stUBattLowOk);
    /* Power stage Diagnosis disable status */
    stPwrStgDiaDis = ( stPwrStgEnaCond & EMDmp_stPwrStgDiaDisbl_C);

    /* Function used to do Error handling, battery correction and Limitation */
    DevLib_PWMOutErrHndlr(&rPsEMDmp,         /* pointer for the output duty cycle    */
                          stPwrStgDiaDis,    /* powerstage diagnosis status           */
                          BattU_facCor,      /* battery correction factor             */
                          (Pwmout_signal_t) EMDmp0_O_P, /* PWM signal name            */
                          DFC_EMDmpSCB,      /* DFC for short circuit to battery     */
                          DFC_EMDmpSCG,      /* DFC for short circuit to ground      */
                          DFC_EMDmpOL,       /* DFC for open load                    */
                          DFC_EMDmpOT,       /* DFC for over temperature             */
                          &EMDmp_PwmOut,     /* Diagnosis paramters                  */
                          &EMDmp_PWMOutStat, /* Static structure                     */
                          DT
                         );

    /* Call the shut-off functionality */
    /* MISRA RULE 33 VIOLATION:The warning seems to be acceptable */
    if( (stPwrStgEnaCond & EMDmp_stPwrStgDisbl_C) != FALSE)
    {
        /* Send out a shut-off duty cycle */
        rPsEMDmp = DTY_CYC_MIN; //DTY_CYC_MIN;
    }

    /* Is a shutoff of the power stage required ? */
    /* MISRA RULE 33 VIOLATION:The warning seems to be acceptable */
    if( SrvB_GetBit(EMDmp_PWMOutStat.stPrevTstRslt,DEVLIB_SHTOFF_BP)!= FALSE )
    {
        /* Call the power stage switch off function */
        Pwmout_SwitchOffFunc ((Pwmout_signal_t) EMDmp0_O_P);

        /* Update the output duty cycle value to be MINIMUM - indicating shut-off */
        rPsEMDmp = DTY_CYC_MIN;
    }
    else
    {
    #if (EMDMP_METH_SY == EMDMP_METH_1AND2)
        if(SrvB_GetBit(EMDmp_swtVal_C,0) != FALSE)
    #endif
        {
            /* Out put the final duty cycle to the powerstage */
            Pwm_Out ((Pwmout_signal_t) EMDmp0_O_P, rPsEMDmp, &EMDmp_Pwm );
        }
    }

    #if (EMDMP_METH_SY == EMDMP_METH_1AND2)
    if(SrvB_GetBit(EMDmp_swtVal_C,0) != FALSE)
    #endif
    {
        /* Update message before end of process */
        EMDmp_rPs = rPsEMDmp;
    }

    /* Create DFC information based on certain conditions using the FId for NoLoad */
    stDFCCond = DSM_FAULT_PERCENT_00;
    if (  (stUBattLowOk != FALSE)
       && ((Epm_nEng    >= EMDmp_nLoLim_C)     &&(Epm_nEng  <= EMDmp_nHiLim_C))
       && ((EnvT_t      >= EMDmp_tEnvLoLim_C)  &&(EnvT_t    <= EMDmp_tEnvHiLim_C))
       && ((CEngDsT_t   >= EMDmp_tEngLoLim_C)  &&(CEngDsT_t <= EMDmp_tEngHiLim_C))
       && (!DSM_GetDscPermission(FId_EMDmpSCG))
       )
    {
        stDFCCond = DSM_FAULT_PERCENT_100;
    }
    DSM_DebRepCheck(DFC_EMDmpSCGCond, stDFCCond, 0, DT);

#endif /* (EMDMP_METH_SY == EMDMP_METH_HYDDMP1) || (EMDMP_METH_SY == EMDMP_METH_1AND2) */
}

#endif /* _EMDMP_DD_INL3_H */
