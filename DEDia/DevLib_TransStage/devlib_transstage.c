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
#include "common.h"                         /* Common header for the project                      */
#include "devlib_transstage_inf.h"          /* interfaces/imports header                          */
#include "devlib_transstage_priv.h"         /* private header                                     */

/**************************************************************************************************/
/* Function Name        : DevLib_TransStage()                                                     */
/*     * Description : This functionality is best described in the table below                     */
/*                                                                                                */
/*|-----------------|----------------------------------------------------------------------------|*/
/*|    stSensId_C   |                             Return value                                   |*/
/*|-----------------|---------------|-------------------|-------------------|--------------------|*/
/*|       value     |   temp def.   |   permanent def.  |    temp. healed   |   finally healed   |*/
/*|-----------------|---------------|-------------------|-------------------|--------------------|*/
/*|      ...100     |   last valid  | output ramps to   | value remains at  |   ramps to actual  |*/
/*|                 |     value     | replacement value | replacement value |     sensed value   |*/
/*|-----------------|---------------|-------------------|-------------------|--------------------|*/
/*|      ...010     |   last valid  |   output jumps to | value remains at  |   ramps to actual  |*/
/*|                 |     value     | replacement value | replacement value |    sensed value    |*/
/*|-----------------|---------------|-------------------|-------------------|--------------------|*/
/*|      ...001     |   last valid  |   last valid      |    last valid     |   output jumps to  |*/
/*|                 |     value     |     value         |     value         |     sensed value   |*/
/*|-----------------|---------------|-------------------|-------------------|--------------------|*/
/*|      ...000     |        The sensed value is given out as output (in all cases)              |*/
/*|-----------------|----------------------------------------------------------------------------|*/
/*                                                                                                */
/*                                                                                                */
/* Parameters  :  *State                  pointer to structure containing                         */
/*                 -OldVal                Old value, the last valid value                         */
/*                 -StateVal              State value, the defect status, past and present        */
/*                                                                                                */
/*                *InStruct                                                                       */
/*                 -InVal                 Input value, the sensed value from the sensor           */
/*                 -ModVal                Model Value                                             */
/*                 -stSig                 Signal status                                           */
/*                 -stErr                 Error status                                            */
/*                                                                                                */
/*                *ParStruct              pointer to structure containing                         */
/*                 -Dfl_C                 default value, fixed replacement value                  */
/*                 -stSensId_C            SensIdWord, to select the signal response               */
/*                                                                                                */
/*                *RampStruct             pointer to a structure containing the ramp slopes       */
/*                                                                                                */
/*                T0                      sample time                                             */
/*                                                                                                */
/* Returns     :  RetVal                  physical value for the device encapsulation             */
/**************************************************************************************************/

sint16 DevLib_TransStage( DevLib_TransStageState       *State
                         ,DevLib_TransStageInput       *InStruct
                         ,const DevLib_TransStagePar   *ParStruct
                         ,const SrvX_RampParam_t       *RampStruct
                         ,sint32                        T0
                       )
{
    /* temporary variable to hold the replacement value, whether it is fixed or model */
    sint32 ReplVal;

    /*  temp variable for the return value */
    sint32 RetVal;

    /*  temp variable for ramp direction */
    sint16 RampDir;

    /* Temp variable to determine if model or default value is to be used for substitution*/
    uint8 ModelSwt;

    /* initialise the ramp direction as zero */
    RampDir = RAMP_END;

    /* Initialise the selection to default value*/
    ModelSwt = FALSE;

    if(InStruct->stSig == DSM_QUAL_MODEL)
    {
        ModelSwt = TRUE;
    }
    else
    {
        if((InStruct->stSig == DSM_QUAL_ALL_OK) && (InStruct->ModVal != 0))
        {
            ModelSwt = TRUE;
        }
    }

    InStruct->stSig = DSM_QUAL_ALL_OK;


    /* if it is the first time */
    /* Hint: first time, Bit6 will not be set */
    if(!SrvB_GetBit(State->StateVal, DEVLIB_FIRST_CALL_BP))
    {
        /* if there isn't any temp defect right from start */
        if(!SrvB_GetBit(InStruct->stErr,TEMP_DEFECT))
        {
            /* initialize old value same as input value */
            State->OldVal = InStruct->InVal;
        }
        /* there is already an error */
        else
        {

            /* check whether the replacement value is a fixed value or is it a model */
            if(ModelSwt == FALSE)
            {
                /* initialize old value same as default value */
                State->OldVal = ParStruct->Dfl_C;

            }
            else
            {
                /* initialize the old value as the calculated model value */
                State->OldVal = InStruct->ModVal;
            }
        }

        /* set this bit */
        SrvB_SetBit(State->StateVal, DEVLIB_FIRST_CALL_BP);
    }

    /* initialize RetVal */
    RetVal = State->OldVal;

    /* if Raw Value is desired as output */
    if(ParStruct->stSensId_C == DEVLIB_SENSVAL_MODE)
    {
        /* Set output value = raw value */
        RetVal = InStruct->InVal;

        /* If there is a permanent defect */
        if(SrvB_GetBit(InStruct->stErr,FINAL_DEFECT) != FALSE)
        {
            /* Then the signal quality is INVALID - the defect was there for more time */
            InStruct->stSig = DSM_SIGNAL_INVALID;
        }
        else
        {
            /* check if there is a temporary error */
            if(!SrvB_GetBit(InStruct->stErr,TEMP_DEFECT))
            {
                /* there is no error, set the signal quality as OK */
                InStruct->stSig = DSM_QUAL_ALL_OK;
            }
            else
            {
                /* there is an error, update the signal quality as REDUCED */
                InStruct->stSig = DSM_QUAL_REDUCED;
            }
        }
    }
    else
    {
        /* ************************************************************************* */
        /*         retrieve and update ramp direction info from previous cycle        */
        /* ************************************************************************* */

        /* get the 2 bit ramp direction information from the previous cycle */
        RampDir = (sint16)SrvB_GetBitField( State->StateVal
                                           ,DEVLIB_RAMP_DIR_INFO_BITS_START
                                           ,DEVLIB_RAMP_DIR_INFO_LEN
                                          );

        /* if the previous ramp direction was falling */
        if(RampDir == DEVLIB_FALLING_RAMP)
        {
            /* update the info */
            RampDir = RAMP_FALLING;
        }

        /*****************************************************************************/
        /* if there is a final defect or temporary healed state */
        if(SrvB_GetBit(InStruct->stErr,FINAL_DEFECT) != FALSE)
        {
            if(ParStruct->stSensId_C != DEVLIB_FRZVAL_MODE)
            {
                if((ParStruct->stSensId_C == DEVLIB_RMPVAL_MODE) ||
                   (ParStruct->stSensId_C == DEVLIB_JMPVAL_MODE))
                {
                    /* set healing ramp desired bit */
                    SrvB_SetBit(State->StateVal, DEVLIB_HEALING_RAMP_DESIRED_BP);
                }


                if(ModelSwt == FALSE)
                {
                    /* fixed replacement value */
                    ReplVal = ParStruct->Dfl_C;

                    InStruct->stSig = DSM_QUAL_DEFAULT;
                }
                else
                {
                    /* model value */
                    ReplVal = InStruct->ModVal;

                    InStruct->stSig = DSM_QUAL_MODEL;
                }

                /* check if the transition is desired in the form of ramp */
                if(ParStruct->stSensId_C == DEVLIB_RMPVAL_MODE)
                {
                    /* if healing ramp is still active, reset ramp state */
                    if(SrvB_GetBit(State->StateVal, DEVLIB_HEALING_RAMP_ACTIVE_BP) != FALSE)
                    {
                        /* reset the (2 bit) ramp direction information */
                        RampDir = RAMP_END;

                        /* Clear the ramp active info bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                        SrvB_ClrBit(State->StateVal, DEVLIB_HEALING_RAMP_ACTIVE_BP);
                    }

                    if(SrvB_GetBit(State->StateVal, DEVLIB_DEFECT_RAMP_COMPLETED_BP) == FALSE)
                    {
                        /* Defect ramp not yet completed. Use RAMP function till replacement value is reached */
                        (void)SrvX_Ramp(ReplVal, &RetVal, &RampDir, RampStruct, T0);

                        /* Replacement value not yet reached by ramp function */
                        if (RampDir != RAMP_END)
                        {
                            /* Set the defect ramp active info bit */
                            SrvB_SetBit(State->StateVal, DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                        }
                        else
                        {
                            /* Clear the defect ramp active info bit */
                            /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                            SrvB_ClrBit(State->StateVal, DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                            /* Set the defect ramp completed bit */
                            SrvB_SetBit(State->StateVal, DEVLIB_DEFECT_RAMP_COMPLETED_BP);
                        }
                    }
                    else
                    {
                        /* Defect ramp already completed. Set output value equal to the replacement value */
                        RetVal = ReplVal;
                    }
                }
                else
                {
                    /* a jump to the replacement value is desired, clear all the bits in StateVal, except healing
                        ramp desired bit */
                    /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                    SrvB_ClrBit(State->StateVal, DEVLIB_DEFECT_RAMP_COMPLETED_BP);
                    /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                    SrvB_ClrBit(State->StateVal, DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                    /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                    SrvB_ClrBit(State->StateVal, DEVLIB_HEALING_RAMP_ACTIVE_BP);
                    /* reset the ramp direction information */
                    RampDir = RAMP_END;
					
                    /* set the fixed replacement value as the return value */
                    RetVal = ReplVal;
                }
            }
            
            else
            {
                /* set the signal quality as frozen */
                InStruct->stSig = DSM_QUAL_FROZEN;
            }
        }
        /* if it is not a final defect */
        else
        {
            /* final healed or no defect */
            if(!SrvB_GetBit(InStruct->stErr,TEMP_DEFECT))
            {
                /* clear the defect ramp completed bit so that the defect ramp will start again 
                   when the fault becomes permanent next time */
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DEVLIB_DEFECT_RAMP_COMPLETED_BP);
                
                /* if stSensId_C != 1 && finally healed, healing ramp desired */
                if((ParStruct->stSensId_C != DEVLIB_FRZVAL_MODE) &&
                    SrvB_GetBit(State->StateVal,DEVLIB_HEALING_RAMP_DESIRED_BP)
                  )
                {
                    /* if defect ramp is still active, reset ramp state */
                    if(SrvB_GetBit(State->StateVal, DEVLIB_DEFECT_RAMP_ACTIVE_BP) != FALSE)
                    {
                        /* reset the (2 bit) ramp direction information */
                        RampDir = RAMP_END;

                        /* Clear the defect ramp active info bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                        SrvB_ClrBit(State->StateVal, DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                    }

                    /* use RAMP function till sensed value(input value) is reached */
                    (void)SrvX_Ramp(InStruct->InVal, &RetVal, &RampDir, RampStruct, T0);

                    /* Sensed value(input value) is still not reached by ramp function */
                    if (RampDir != RAMP_END)
                    {
                        /* Set the healing ramp active info bit */
                        SrvB_SetBit(State->StateVal, DEVLIB_HEALING_RAMP_ACTIVE_BP);
                    }
                    /* Sensed value(input value) is reached by ramp function */
                    else
                    {
                        /* Clear the healing ramp active info bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                        SrvB_ClrBit(State->StateVal, DEVLIB_HEALING_RAMP_ACTIVE_BP);

                        /* clear the healing ramp desired bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                        SrvB_ClrBit(State->StateVal, DEVLIB_HEALING_RAMP_DESIRED_BP);
                    }
                }
                else
                {
                    RetVal = InStruct->InVal;
                }
            }/* endif there for final healed state */
            else
            {
                /* temporary defect state is active, the signal state is frozen */
                InStruct->stSig = DSM_QUAL_PREMFROZEN;
                
                /* Clear all the ramp information bits in StateVal */
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DEVLIB_DEFECT_RAMP_COMPLETED_BP);
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DEVLIB_HEALING_RAMP_DESIRED_BP);
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                SrvB_ClrBit(State->StateVal, DEVLIB_HEALING_RAMP_ACTIVE_BP);
                /* reset the ramp direction information */
                RampDir = RAMP_END;
            }
        }


        /* ************************************************************************* */
        /*              save the ramp direction of the current cycle                 */
        /* ************************************************************************* */

        /* update the current ramp direction info */
        /* if ramp direction is falling */
        if (RampDir == RAMP_FALLING)
        {
            RampDir = DEVLIB_FALLING_RAMP;
        }

        /* update the 2 bit information */
        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
        SrvB_SetBitField( (State->StateVal)
                         ,DEVLIB_RAMP_DIR_INFO_BITS_START
                         ,DEVLIB_RAMP_DIR_INFO_LEN
                         ,RampDir
                        );

        /* ************************************************************************* */

    }/* endif Raw Value as output desired... */

    /* save the last valid value */
    State->OldVal = (sint16)RetVal;

    return ((sint16)RetVal);

}/* end of function TransStage */
