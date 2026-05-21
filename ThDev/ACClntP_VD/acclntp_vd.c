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

#define __ACCLNTP_VD_C      /* Used by own header to determine that it is included by its owner.  */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */

#include "common.h"                         /* Common header     */

#if(ACCLNTP_SENSTYP_SY != 3)                                                                                              
#include "acclntp.h"
#endif
/**************************************************************************************************/

#include "acclntp_vd_inf.h"                 /* interface header  */

/*--------------------------------------------------------------------------------------------------
 * Variables
 *--------------------------------------------------------------------------------------------------
 */

static sint32 PT1State;

/**************************************************************************************************/
/* Function Name        : ACClntP_VD_Proc_Ini()                                                   */
/* Function description : Initialisation of Raw and Physical values                               */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                                                                                                */
/*                                                                                                */
/**************************************************************************************************/

void ACClntP_VD_Proc_Ini(void)
{
    /* Initialise with Default values */
    #if(ACCLNTP_SENSTYP_SY == 3)	
	AirC_pClnt = AirC_pClntDflt_C;
    #else
	AirC_pClnt = AirC_pDfl_C;
	SrvX_PT1SetState ( &PT1State, AirC_pDfl_C);
    #endif    
	
}


/**************************************************************************************************/
/* Function Name        : ACClntP_VD_Proc()                                                       */
/* Function description : Device Driver layer for AC Coolant pressure sensor.                     */
/*                        Performs SRC-Min, SRC-Max and Transformation                            */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                                                                                                */
/*                                                                                                */
/*                                                                                                */
/**************************************************************************************************/

void ACClntP_VD_Proc(void)
{
#if(ACCLNTP_SENSTYP_SY != 3)
    sint16                         pNew;                     /* local variable for pressure read  */
    uint8                          stDSQ;                    /* local variable for signal quality */

#if (((ACCLNTP_SENSTYP_SY == 0) || (ACCLNTP_SENSTYP_SY == 2)))  // ACCLNTP_SENSTYP_SY == ADCIN,  Value reading from ADC senor

    __PRAGMA_USE__thmdev__20ms__RAM__s16__START
    static DevLib_TransStageState  AirC_TransStageStateClnt; /* DevLib TransStage structure       */
    __PRAGMA_USE__thmdev__20ms__RAM__s16__END

    /* Local structure for holding inputs to transstage function*/
    DevLib_TransStageInput         AirC_TransStgInputClntP ;
#endif  // ACCLNTP_SENSTYP_SY == ADCIN,  Value reading from ADC senor

    stDSQ = 0;
    pNew  = 0;

#if(ACCLNTP_SENSTYP_SY == 0)  // ACCLNTP_SENSTYP_SY == ADCIN,  Value reading from ADC senor
    AirC_TransStgInputClntP.stSig = DSM_QUAL_ALL_OK ;


    AirC_TransStgInputClntP.InVal = AirC_pAnaClnt;

    AirC_TransStgInputClntP.ModVal = ACClntP_VDModel(&AirC_TransStgInputClntP.stSig);

    /* Get the error status from DD through the inline function */
    AirC_TransStgInputClntP.stErr = ACClntP_DDGet_Err();


    /* call the DevLib_TransStage() function for replacement handling */
    pNew = DevLib_TransStage(&AirC_TransStageStateClnt
                             ,&AirC_TransStgInputClntP
                             ,&AirC_TransStgClntP
                             ,&AirC_RmpSlpClntP
                             ,DT
                            );
    /* Update the signal quality in local variable */
    stDSQ = AirC_TransStgInputClntP.stSig;
#endif  // ACCLNTP_SENSTYP_SY == ADCIN,  Value reading from ADC senor


#if(ACCLNTP_SENSTYP_SY == 1)  // ACCLNTP_SENSTYP_SY == PWMOUT, Value getting from PWM signal
    /* check if there is an error in the module */
    if(DSM_GetDscPermission(FId_AirCClntPPwmChk))
    {
        /* there is no error use the sensed value */
        pNew = AirC_pPWMClnt;
        /* Update the signal quality in local variable to OK as correct signal is read*/
        stDSQ = DSM_QUAL_ALL_OK;
    }
    else
    {
        /* there is an error use the fixed replacement value */
        pNew = AirC_pDfl_C;
        /* Update the signal quality in local variable to default as the error is reported*/
        stDSQ = DSM_QUAL_DEFAULT;
    }
#endif // ACCLNTP_SENSTYP_SY == PWMOUT, Value getting from PWM signal

#if ((ACCLNTP_SENSTYP_SY == 2))

    AirC_TransStgInputClntP.stSig = DSM_QUAL_ALL_OK ;

    switch(AirC_swtClntPresSel)           /* type of sensor connection */
    {
        case CONNECT_ANALOG:        /* direct analog connection to ECU */
        {
            AirC_TransStgInputClntP.InVal = AirC_pAnaClnt;

            AirC_TransStgInputClntP.ModVal = ACClntP_VDModel(&AirC_TransStgInputClntP.stSig);

            /* Get the error status from DD through the inline function */
            AirC_TransStgInputClntP.stErr = ACClntP_DDGet_Err();


            /* call the DevLib_TransStage() function for replacement handling */
            pNew = DevLib_TransStage(&AirC_TransStageStateClnt
                                     ,&AirC_TransStgInputClntP
                                     ,&AirC_TransStgClntP
                                     ,&AirC_RmpSlpClntP
                                     ,DT
                                    );
            /* Update the signal quality in local variable */
            stDSQ = AirC_TransStgInputClntP.stSig;
        }
        break;

        case CONNECT_CAN:           /* sensor signal comes via CAN message */
        {

        }
        break;

        case CONNECT_PWM:           /* direct pwm connection to ECU */
        {
            /* check if there is an error in the module */
            if(DSM_GetDscPermission(FId_AirCClntPPwmChk))
            {
                /* there is no error use the sensed value */
                pNew = AirC_pPWMClnt;
                /* Update the signal quality in local variable to OK as correct signal is read*/
                stDSQ = DSM_QUAL_ALL_OK;
            }
            else
            {
                /* there is an error use the fixed replacement value */
                pNew = AirC_pDfl_C;
                /* Update the signal quality in local variable to default as the error is reported*/
                stDSQ = DSM_QUAL_DEFAULT;
            }

        }
        break;

        case CONNECT_DIGITAL:           /* direct digital connection to ECU */
        {
                /* update the pressure value */
                pNew = AirC_pDigClnt;
                /* Update the signal quality in local variable to OK as correct signal is read*/
                stDSQ = DSM_QUAL_ALL_OK;

        }
        break;

        case CONNECT_4DIG:           /* direct digital connection to ECU */
        {

        }
        break;

        default:                    /* error handling... */
        break;

    }


#endif

    /* Check whether ATS functionality is required*/
    #if ACCLNTP_ATS_SY != 0

    /* Call ATS function to update the variable via remote */
    ATS_SubsVal (&pNew, ACClntP_I_A_ATS);

    /* Update signal quality as tester if the tester demand is active*/
    if(ATS_GetStatus(ACClntP_I_A_ATS) == ATS_ST_ACT)
    {
        stDSQ = DSM_QUAL_TESTER;
    }
    #endif

    /* Update the output message */    
	AirC_pClnt = SrvX_PT1S16((sint32)pNew,&PT1State,AirC_tiPT1_C, DT);

    /* Update the signal quality*/
    DSM_RepSignalQuality(DSQ_ACClntP, stDSQ);
#endif  // ACCLNTP_SENSTYP_SY == 3,  No Sensor Default value written in Ini
}
