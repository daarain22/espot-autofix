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

#include "accmpr_dd_inf.h"
#include "accmpr_dd_priv.h"

/**************************************************************************************************/
/* Static variable defenitions                                                                    */
/**************************************************************************************************/
/* Static structures for Output power stage error handling */
__PRAGMA_USE__thmdev__20ms__RAM__s16__START
static DevLib_DigOutStat_t ACCmpr_DigOutStatStruct;
__PRAGMA_USE__thmdev__20ms__RAM__s16__END

# if(AIRC_REDTRQCMPRENA_SY != FALSE)
__PRAGMA_USE__thmdev__20ms__RAM__s16__START
static DevLib_DigOutStat_t ACCmpr_RedTrqStatStruct;
__PRAGMA_USE__thmdev__20ms__RAM__s16__END
#endif


/**************************************************************************************************/
/* Process Name        : ACCmpr_DD_Proc_Ini()                                                     */
/* Process description : This process performs the following actions                              */
/*                       Initialisation of the messages                                           */
/*                                                                                                */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                                                                                                */
/**************************************************************************************************/

/* Initialization Process                                                                         */
void ACCmpr_DD_Proc_Ini(void)
{
    /* Initialize the output status to the actuator as FALSE */
    AirC_stPsCmpr = FALSE;

    /* Initialize the output torque to the demand value from ASW */
    AirC_trqCmprMax = AC_trqMaxAC;

    /* Initiallise the static strcuture for Ps error handling */
    ACCmpr_DigOutStatStruct.ctTstDne      = 0;   /* No. of test done = 0                          */
    ACCmpr_DigOutStatStruct.stPrevTstRslt = 0;   /* Previous test result initiallised to no error */

    # if(AIRC_REDTRQCMPRENA_SY != FALSE)
    /* Initialize the reduce torque instruction as FALSE */
    AirC_stPsCmprRedTrq = FALSE;

    ACCmpr_RedTrqStatStruct.ctTstDne      = 0;   /* No. of test done = 0                          */
    ACCmpr_RedTrqStatStruct.stPrevTstRslt = 0;   /* Previous test result initiallised to no error */
    #endif


} /* Initialization completed */

/**************************************************************************************************/
/* Process Name        : ACCmpr_DD_Proc()                                                         */
/* Process description : This process performs the following actions                              */
/*                       -- Output of maximum torque usable by the AC compressor                  */
/*                       -- Digital output to the actuator using hardware encapsulation function  */
/*                       -- Reduce torque instruction to the compressor.                          */
/*                       -- error handling                                                        */
/* Since this component driver uses single digital output power stage, the same signal name has   */
/* to be passed to the device library function.                                                   */
/* Input parameters    : Name                   Description                                       */
/*                       DevLib_stPwrStgEnaCond Powerstage status depending on Engine conditions  */
/*                       AC_trqMaxAC            Maximum torque demand for the AC from ASW         */
/*                                                                                                */
/* Return value        : Name                   Description                                       */
/*                       AirC_stPsCmpr          Digital output to the actuator                    */
/*                       AirC_stPsCmprRedTrq    "Reduce torque" instruction to the compressor     */
/*                       AirC_trqCmprMax        Maximum torque consumable by the AC compressor    */
/*                                                                                                */
/**************************************************************************************************/

/* Process body */
void ACCmpr_DD_Proc(void)
{
    uint8 stPwrStgDiaDis;     /* Powerstage diagnosis status check                        */
    uint8 stAirCCmpr;         /* Temporary variable to hold the compressor state          */
    uint8 stDSQ;              /* local variable for signal Quality                        */
    # if(AIRC_REDTRQCMPRENA_SY != FALSE)
    uint8 stAirCCmprRedTrq;   /* Status of the "Reduce torque" instruction output         */
    #endif


    switch (AirC_stCmprTyp_CW)
    {
    case AIRC_CMPRTYPE1:
        /* Compressor type 1 */
        {
            /* Update the out put torque */
            AirC_trqCmprMax =   AC_trqMaxAC;
        }
        break;
    case AIRC_CMPRTYPE2:
    default:
        /* Compressor type 2 */
        {
            /* If the compressor allowed torque is above minimum */
            if (AC_trqMaxAC > AirC_trqCmprMin_C)
            {
                /* Set the digital out for the compressor */
                stAirCCmpr = TRUE;
            }
            else
            {
                /* Reset the digital out for the compressor */
                stAirCCmpr = FALSE;
            }
            AirC_stPsCmpr_mp       =   stAirCCmpr;
            ATS_SubsVal8 (&stAirCCmpr, AirCCmpr_O_D_ATS);

            # if(AIRC_REDTRQCMPRENA_SY != FALSE)
            /* See if the required torque is less than the maximum allowed
               compressor load torque  and greater than the minimum */
            if (  (AC_trqMaxAC < AirC_trqCmprMax_C)
                &&(stAirCCmpr != FALSE)
               )
            {
                /* Set the reduce torque instruction */
                stAirCCmprRedTrq = TRUE;
            }
            else
            {
                /* Reset the reduce torque instruction */
                stAirCCmprRedTrq = FALSE;
            }

            /* Assign the status on to measuring points */
            AirC_stPsCmprRedTrq_mp =  stAirCCmprRedTrq;

            /* Substitute the request status with actuator test (if active) request value */
            ATS_SubsVal8 (&stAirCCmprRedTrq, AirCCmprRedTrq_O_D_ATS);
            #endif

            /* Output the status */

            /***************************/
            /* Compressor state output */
            /***************************/

            stDSQ = DSM_QUAL_ALL_OK;  /* Initialize the signal quality to be OK                   */

            /* Checking whether any conditions specified by the application constant
            AirC_stCmprPsDiaDisbl_C is SET so that the diagnosis of the power stage is disabled */
            stPwrStgDiaDis = (uint8)(( DevLib_stPwrStgEnaCond & AirC_stCmprPsDiaDisbl_C) > 0 );

            #if (ACCMPR_CODAVL_SC > 0 )
                stPwrStgDiaDis = (uint8)(stPwrStgDiaDis || (ACCmpr_bCodAvl == FALSE));
            #endif

            /* Call the Device Library for error handling */
            /* MISRA RULE 77 VIOLATION: The first enum type argument will be converted to required
               type by scripts */
            DevLib_DigOutErrHndlr(Dio_GetErrorInfo(AirCCmpr_O_D) // Diagnosis information for the Ps
                                ,stPwrStgDiaDis                 // Switch to disable Ps diagnosis
                                ,AirCCmpr_O_D              // Digital output signal name
                                ,DFC_AirCCmprSCB           // DFC for short circuit to battery error
                                ,DFC_AirCCmprSCG           // DFC for short circuit to ground error
                                ,DFC_AirCCmprOL            // DFC for open load error
                                ,DFC_AirCCmprOvrTemp       // DFC for over temperature
                                ,&AirC_DigOutCmpr               // Parameter structure
                                ,&ACCmpr_DigOutStatStruct       // Static structure
                                ,DT                             // Process scheduling time DT
                               );
            /* Is tester demand active for the actuator ? */
            if (ATS_GetStatus(AirCCmpr_O_D_ATS) == ATS_ST_ACT )
            {
                /* Update the signal quality to indicate tester intervention */
                stDSQ = DSM_QUAL_TESTER;
            }

            /* See if any conditions are present so that the power stage is to be disabled */
            /* MISRA RULE 33 VIOLATION:The warning seems to be acceptable */
            #if (ACCMPR_CODAVL_SC > 0 )
            if (  ((  ((DevLib_stPwrStgEnaCond & AirC_stCmprPsDisbl_C)!=FALSE)
                   ||(SrvB_GetBit(ACCmpr_DigOutStatStruct.stPrevTstRslt,DEVLIB_DIO_SHTOFF_BP) != 0))
                &&(!(   (AIRC_ATSINTVMODCMPR_SY == DE_ATSINTVMOD_SHOFFBYP )
                     && ( ATS_GetStatus(AirCCmpr_O_D_ATS) == ATS_ST_ACT )))) || (ACCmpr_bCodAvl == FALSE)
               )
            #else
            if (  (  ((DevLib_stPwrStgEnaCond & AirC_stCmprPsDisbl_C)!=FALSE)
                   ||(SrvB_GetBit(ACCmpr_DigOutStatStruct.stPrevTstRslt,DEVLIB_DIO_SHTOFF_BP) != 0))
                &&(!(   (AIRC_ATSINTVMODCMPR_SY == DE_ATSINTVMOD_SHOFFBYP )
                     && ( ATS_GetStatus(AirCCmpr_O_D_ATS) == ATS_ST_ACT )))
               )
            #endif
            {

                /* Call the DIO shut-off function */
                /* MISRA RULE 77 VIOLATION: The first enum type argument will be converted to
                   required type by scripts */

                                
                Dio_SwitchOffFunc(AirCCmpr_O_D);

                /* RESET the status to the message */
                stAirCCmpr = FALSE;

                /* Signal quality is INVALID */
                stDSQ = DSM_QUAL_INVALID;
            }
            else
            {
                /* Out put the final digital output to the powerstage*/
                /* MISRA RULE 43,49 VIOLATION: These violations are in scope of HWE  */
                Dio_Set (
                         AirCCmpr_O_D,
                         stAirCCmpr              /* Digital Output */
                        );
            }

            /* Return the value passed to the actuator to the ATS function */
            ATS_UpdActrVal8 (stAirCCmpr, AirCCmpr_O_D_ATS);

            /* Update the output message */
            AirC_stPsCmpr = stAirCCmpr;

            /* Report the Signal Quality to the DSM */
            DSM_RepSignalQuality(DSQ_AirCCmprActr,stDSQ);

            /***********************************/
            /* Reduce power instruction output */
            /***********************************/

            #if(AIRC_REDTRQCMPRENA_SY != FALSE)

            stDSQ = DSM_QUAL_ALL_OK;  /* Initialize the signal quality to be OK                   */

            /* Checking whether any conditions specified by the application constant
               AirC_stRedTrqPsDiaDisbl_C is SET so that the diagnosis of the
               power stage is disabled                                                           */
            stPwrStgDiaDis = (uint8)(( DevLib_stPwrStgEnaCond & AirC_stRedTrqPsDiaDisbl_C) > 0 );

            #if (ACCMPR_CODAVL_SC > 0 )
                stPwrStgDiaDis = (uint8)(stPwrStgDiaDis || (ACCmpr_bCodAvl == FALSE));
            #endif


            /* Call the Device Library for error handling */
            /* MISRA RULE 77 VIOLATION: The first enum type argument will be converted to required
               type by scripts */
            DevLib_DigOutErrHndlr(Dio_GetErrorInfo(AirCCmprRedTrq_O_D) // Diagnosis info. for the Ps
                                ,stPwrStgDiaDis            // Switch to disable Ps diagnosis
                                ,AirCCmprRedTrq_O_D        // Digital output signal name
                                ,DFC_AirCCmprRedTrqSCB     // DFC for short circuit to battery error
                                ,DFC_AirCCmprRedTrqSCG     // DFC for short circuit to ground error
                                ,DFC_AirCCmprRedTrqOL      // DFC for open load error
                                ,DFC_AirCCmprRedTrqOvrTemp // DFC for over temperature
                                ,&AirC_DigOutRedTrq        // Parameter structure
                                ,&ACCmpr_RedTrqStatStruct  // Static structure
                                ,DT                        // Process scheduling time DT
                               );

            /* Is tester demand active for the actuator ? */
            if (ATS_GetStatus(AirCCmprRedTrq_O_D_ATS) == ATS_ST_ACT )
            {
                /* Update the signal quality to indicate tester intervention */
                stDSQ = DSM_QUAL_TESTER;
            }

            /* See if any conditions are present so that the power stage is to be shut-down */
            /* MISRA RULE 33 VIOLATION:The warning seems to be acceptable */

            #if (ACCMPR_CODAVL_SC > 0 )

            if (  (  ((DevLib_stPwrStgEnaCond & AirC_stRedTrqPsDisbl_C)!=FALSE)
                   ||(SrvB_GetBit(ACCmpr_RedTrqStatStruct.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP)!=FALSE))
                &&(!(   (AIRC_ATSINTVMODREDTRQ_SY == DE_ATSINTVMOD_SHOFFBYP )
                     && ( ATS_GetStatus(AirCCmprRedTrq_O_D_ATS) == ATS_ST_ACT ))) || (ACCmpr_bCodAvl == FALSE)
               )
            #else
             if (  (  ((DevLib_stPwrStgEnaCond & AirC_stRedTrqPsDisbl_C)!=FALSE)
                   ||(SrvB_GetBit(ACCmpr_RedTrqStatStruct.stPrevTstRslt, DEVLIB_DIO_SHTOFF_BP)!=FALSE))
                &&(!(   (AIRC_ATSINTVMODREDTRQ_SY == DE_ATSINTVMOD_SHOFFBYP )
                     && ( ATS_GetStatus(AirCCmprRedTrq_O_D_ATS) == ATS_ST_ACT )))
                )
            #endif
           
            {
                /* Call the DIO shut-off function */
                /* MISRA RULE 77 VIOLATION: The first enum type argument will be converted to
                   required type by scripts */
                Dio_SwitchOffFunc(AirCCmprRedTrq_O_D);

                /* Update the shut-off state for the output message */
                stAirCCmprRedTrq = FALSE;

                /* Signal quality is INVALID */
                stDSQ = DSM_QUAL_INVALID;

            }
            else
            {
                /* Out put the final digital output to the powerstage */
                Dio_Set (
                         AirCCmprRedTrq_O_D,
                         stAirCCmprRedTrq                   /* Digital Output */
                        );
            }

            /* Return the value passed to the actuator to the ATS function */
            ATS_UpdActrVal8 (stAirCCmprRedTrq, AirCCmprRedTrq_O_D_ATS);

            /* Update the output message */
            AirC_stPsCmprRedTrq = stAirCCmprRedTrq;

            /* Report the Signal Quality to the DSM */
            DSM_RepSignalQuality(DSQ_AirCCmprRedTrq,stDSQ);
            #endif
        }
        break;
    } /* End of case */

#if (ACTYP_SY == 0)
{
(AirC_stCmprAct = (uint8)0);
  
(AirC_trqDes = (sint16)0);
}
  #else
{
(AirC_stCmprAct = AirC_stPsCmpr);
(AirC_trqDes = AirC_trqCmprMax);
}
#endif

} /* end of the process */
