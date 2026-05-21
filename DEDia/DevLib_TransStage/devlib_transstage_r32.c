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
/* Function Name        : DevLib_TransStage_r32()                                                     */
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
/* Parameters  :  *State_pr32             Pointer to structure containing                         */
/*                 -OldVal_r32            Old value, the last valid value                         */
/*                 -StateVal              State value, the defect status, past and present        */
/*                                                                                                */
/*                *InStruct_pr32                                                                  */
/*                 -InVal_r32             Input value, the sensed value from the sensor           */
/*                 -ModVal_r32            Model Value                                             */
/*                 -stSig                 Signal status                                           */
/*                 -stErr                 Error status                                            */
/*                                                                                                */
/*                *ParStruct_pcr32        pointer to structure containing                         */
/*                 -Dfl_r32_C             default value, fixed replacement value                  */
/*                 -stSensId_C            SensIdWord, to select the signal response               */
/*                                                                                                */
/*                *RampStruct_pcr32       pointer to a structure containing the ramp slopes       */
/*                                                                                                */
/*                T0                      sample time                                             */
/*                                                                                                */
/* Returns     :  RetVal                  Physical value for the device encapsulation             */
/**************************************************************************************************/

real32 DevLib_TransStage_r32( DevLib_TransStageState_r32       *State_pr32
                             ,DevLib_TransStageInput_r32       *InStruct_pr32
                             ,const DevLib_TransStagePar_r32   *ParStruct_pcr32
                             ,const SrvF_RampParam_t           *RampStruct_pcr32
                             ,real32                            T0
                            )
{
    /* temporary variable to hold the replacement value, whether it is fixed or model */
    real32 ReplVal;

    /*  temp variable for the return value */
    real32 RetVal;

    /*  temp variable for ramp direction */
    sint8 RampDir;

    /* Temp variable to determine if model or default value is to be used for substitution*/
    uint8 ModelSwt;

    /* Temp variant to avoid the side effect */
    
    bool TempModel;

    /* initialise the ramp direction as zero */
    RampDir = SRVF_RAMP_END;

    /* Initialise the selection to default value*/
    ModelSwt = FALSE;

    if(InStruct_pr32->stSig == DSM_QUAL_MODEL)
    {
        ModelSwt = TRUE;
    }
    else
    {
        TempModel = SrvF_IsGreater_R32R32_B(SrvF_Abs_R32(InStruct_pr32->ModVal_r32), 0);
        if((InStruct_pr32->stSig == DSM_QUAL_ALL_OK) && TempModel)
        {
            ModelSwt = TRUE;
        }
    }

    InStruct_pr32->stSig = DSM_QUAL_ALL_OK;


    /* if it is the first time */
    /* Hint: first time, Bit6 will not be set */
    if(!SrvB_GetBitU8_B(State_pr32->StateVal, DEVLIB_FIRST_CALL_BP))
    {
        /* if there isn't any temp defect right from start */
        if(!SrvB_GetBitU8_B(InStruct_pr32->stErr,TEMP_DEFECT))
        {
            /* initialize old value same as input value */
            State_pr32->OldVal_r32 = InStruct_pr32->InVal_r32;
        }
        /* there is already an error */
        else
        {

            /* check whether the replacement value is a fixed value or is it a model */
            if(ModelSwt == FALSE)
            {
                /* initialize old value same as default value */
                State_pr32->OldVal_r32 = ParStruct_pcr32->Dfl_r32_C;
            }
            else
            {
                /* initialize the old value as the calculated model value */
                State_pr32->OldVal_r32 = InStruct_pr32->ModVal_r32;
            }
        }

        /* set this bit */
        SrvB_SetBitU8(&(State_pr32->StateVal), DEVLIB_FIRST_CALL_BP);
    }

    /* initialize RetVal */
    RetVal = State_pr32->OldVal_r32;

    /* if Raw Value is desired as output */
    if(ParStruct_pcr32->stSensId_C == DEVLIB_SENSVAL_MODE)
    {
        /* Set output value = raw value */
        RetVal = InStruct_pr32->InVal_r32;

        /* If there is a permanent defect */
        if(SrvB_GetBitU8_B(InStruct_pr32->stErr,FINAL_DEFECT) != FALSE)
        {
            /* Then the signal quality is INVALID - the defect was there for more time */
            InStruct_pr32->stSig = DSM_SIGNAL_INVALID;
        }
        else
        {
            /* check if there is a temporary error */
            if(!SrvB_GetBitU8_B(InStruct_pr32->stErr,TEMP_DEFECT))
            {
                /* there is no error, set the signal quality as OK */
                InStruct_pr32->stSig = DSM_QUAL_ALL_OK;
            }
            else
            {
                /* there is an error, update the signal quality as REDUCED */
                InStruct_pr32->stSig = DSM_QUAL_REDUCED;
            }
        }
    }
    else
    {
        /* ************************************************************************* */
        /*         retrieve and update ramp direction info from previous cycle        */
        /* ************************************************************************* */

        /* get the 2 bit ramp direction information from the previous cycle */
        RampDir = (sint8)SrvB_GetBitFieldU8( State_pr32->StateVal
                                           ,DEVLIB_RAMP_DIR_INFO_BITS_START
                                           ,DEVLIB_RAMP_DIR_INFO_LEN
                                          );

        /* if the previous ramp direction was falling */
        if(RampDir == DEVLIB_FALLING_RAMP)
        {
            /* update the info */
            RampDir = SRVF_RAMP_FALLING;
        }

        /*****************************************************************************/
        /* if there is a final defect or temporary healed State */
        if(SrvB_GetBitU8_B(InStruct_pr32->stErr,FINAL_DEFECT) != FALSE)
        {
            if(ParStruct_pcr32->stSensId_C != DEVLIB_FRZVAL_MODE)
            {
                if((ParStruct_pcr32->stSensId_C == DEVLIB_RMPVAL_MODE) ||
                   (ParStruct_pcr32->stSensId_C == DEVLIB_JMPVAL_MODE))
                {
                    /* set healing ramp desired bit */
                    SrvB_SetBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_DESIRED_BP);
                }

                if(ModelSwt == FALSE)
                {
                    /* fixed replacement value */
                    ReplVal = ParStruct_pcr32->Dfl_r32_C;

                    InStruct_pr32->stSig = DSM_QUAL_DEFAULT;
                }
                else
                {
                    /* model value */
                    ReplVal = InStruct_pr32->ModVal_r32;

                    InStruct_pr32->stSig = DSM_QUAL_MODEL;
                }

                /* check if the transition is desired in the form of ramp */
                if(ParStruct_pcr32->stSensId_C == DEVLIB_RMPVAL_MODE)
                {
                    /* if healing ramp is still active, reset ramp State */
                    if(SrvB_GetBitU8_B(State_pr32->StateVal, DEVLIB_HEALING_RAMP_ACTIVE_BP) != FALSE)
                    {
                        /* reset the (2 bit) ramp direction information */
                        RampDir = SRVF_RAMP_END;

                        /* Clear the ramp active info bit */                       
                        SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_ACTIVE_BP);
                    }

                    if(SrvB_GetBitU8_B(State_pr32->StateVal, DEVLIB_DEFECT_RAMP_COMPLETED_BP) == FALSE)
                    {
                        /* Defect ramp not yet completed. Use RAMP function till replacement value is reached */
                        (void)SrvF_Ramp(ReplVal, RampStruct_pcr32, &RetVal, &RampDir, T0);

                        /* Replacement value not yet reached by ramp function */
                        if (RampDir != SRVF_RAMP_END)
                        {
                            /* Set the defect ramp active info bit */
                            SrvB_SetBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                        }
                        else
                        {
                            /* Clear the defect ramp active info bit */                           
                            SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                            /* Set the defect ramp completed bit */
                            SrvB_SetBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_COMPLETED_BP);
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
                    SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_COMPLETED_BP);                   
                    SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_ACTIVE_BP);                   
                    SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_ACTIVE_BP);
                    /* reset the ramp direction information */
                    RampDir = SRVF_RAMP_END;

                    /* set the fixed replacement value as the return value */
                    RetVal = ReplVal;
                }
            }
            
            else
            {
                /* set the signal quality as frozen */
                InStruct_pr32->stSig = DSM_QUAL_FROZEN;
            }
        }
        /* if it is not a final defect */
        else
        {
            /* final healed or no defect */
            if(!SrvB_GetBitU8_B(InStruct_pr32->stErr,TEMP_DEFECT))
            {
                /* clear the defect ramp completed bit so that the defect ramp will start again 
                   when the fault becomes permanent next time */               
                SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_COMPLETED_BP);
                
                /* if stSensId_C != 1 && finally healed, healing ramp desired */
                if((ParStruct_pcr32->stSensId_C != DEVLIB_FRZVAL_MODE) &&
                    SrvB_GetBitU8_B(State_pr32->StateVal,DEVLIB_HEALING_RAMP_DESIRED_BP)
                  )
                {
                    /* if defect ramp is still active, reset ramp State */
                    if(SrvB_GetBitU8_B(State_pr32->StateVal, DEVLIB_DEFECT_RAMP_ACTIVE_BP) != FALSE)
                    {
                        /* reset the (2 bit) ramp direction information */
                        RampDir = SRVF_RAMP_END;

                        /* Clear the defect ramp active info bit */                       
                        SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_ACTIVE_BP);
                    }

                    /* use RAMP function till sensed value(input value) is reached */
                    (void)SrvF_Ramp(InStruct_pr32->InVal_r32, RampStruct_pcr32, &RetVal, &RampDir, T0);

                    /* Sensed value(input value) is still not reached by ramp function */
                    if (RampDir != SRVF_RAMP_END)
                    {
                        /* Set the healing ramp active info bit */
                        SrvB_SetBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_ACTIVE_BP);
                    }
                    /* Sensed value(input value) is reached by ramp function */
                    else
                    {
                        /* Clear the healing ramp active info bit */                        
                        SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_ACTIVE_BP);

                        /* clear the healing ramp desired bit */                       
                        SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_DESIRED_BP);
                    }
                }
                else
                {
                    RetVal = InStruct_pr32->InVal_r32;
                }
            }/* endif there for final healed State */
            else
            {
                /* temporary defect State is active, the signal State is frozen */
                InStruct_pr32->stSig = DSM_QUAL_PREMFROZEN;
                
                /* Clear all the ramp information bits in StateVal */
               
                SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_COMPLETED_BP);               
                SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_DEFECT_RAMP_ACTIVE_BP);               
                SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_DESIRED_BP);               
                SrvB_ClrBitU8(&(State_pr32->StateVal), DEVLIB_HEALING_RAMP_ACTIVE_BP);
                /* reset the ramp direction information */
                RampDir = SRVF_RAMP_END;
            }
        }

        /* ************************************************************************* */
        /*              save the ramp direction of the current cycle                 */
        /* ************************************************************************* */

        /* update the current ramp direction info */
        /* if ramp direction is falling */
        if (RampDir == SRVF_RAMP_FALLING)
        {
            RampDir = DEVLIB_FALLING_RAMP;
        }

        /* update the 2 bit information */
        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
        SrvB_SetBitField( (State_pr32->StateVal)
                         ,DEVLIB_RAMP_DIR_INFO_BITS_START
                         ,DEVLIB_RAMP_DIR_INFO_LEN
                         ,RampDir
                        );

        /* ************************************************************************* */

    }/* endif Raw Value as output desired... */

    /* save the last valid value */
    State_pr32->OldVal_r32 = RetVal;

    return RetVal;

}/* end of DevLib_TransStage_r32 */
