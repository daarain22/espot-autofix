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

#include "common.h"
#include "medc_fixconst_ds_gs_dat.h"
#include "medc_fixconst_custom_dat.h"
#include "accped_lib.h"

/**************************************************************************************************/
/*                             Group map function                                                 */
/**************************************************************************************************/

/*************************************************************************************************
 *
 * WARNING: do only use for maps
 *
 *
 * Parameter   : map3d: struct containing    input X Value
 *                                           input Y Value
 *                                           input Z Value
 *                                           Pointer to curve of z-axis
 *                                           number of maps
 *
 *              *maps[]                      Pointers to maps
 *
 *              *id                          Pointer to struct containing measurement variables
 *                                           hb: Map Selection Value
 *                                           lb: Fraction for weightage between Maps
 *
 *
 * Return      : Interpolation of the selected maps
 *
 * Exceptions  :
 *
 *************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Eg: if the output of the AccPed_stMapSel_CUR curve is "2.6", then the Trq demand is chosen
 * by intrapolation of AccPed_trqEng2_MAP & AccPed_trqEng3_MAP. Here the weighing factor is also
 * important (0.6 in this Eg.), which tells the factor for choosing the Trq values.
 ***************************************************************************************************
 */

sint16 AccPed_CalcSetOfMaps( MAP3D map3d        /* struct containing input value, curve of z-axis */
                           , sint16 const *const *const maps/* pointers to maps                   */
                           , byte_access *id    /* pointer to measurement variables               */
                           )
{

    /* to access high and low byte of word without shift operations                               */
    /* MISRA RULE 18.4 VIOLATION: Union is used to access high and low byte of word without shift operations   */
    union
    {
        uint16 u16;
        byte_access u8;
    } numMI1 ;

    /* local temp. variable for trq calculations from selected maps                               */
    sint16 tmp_value1;
    sint16 tmp_value2;



    /**********************************************************************************************/

    if(map3d.flag)
    {
     /* selection of the coresponding maps depending on Z-Axis of curve                                     */
    numMI1.u16 = (uint16)SrvX_IpoCurveS16( map3d.z_x,        /* Input Z-Axis                        */
                                           map3d.z_parmsel); /* curve for selction of relevant maps */

    }

    else
    {
        /* selection of the coresponding maps depending on Z-Axis of individual map                                     */
    numMI1.u16 = (uint16)SrvX_IpoMapS16S16( map3d.z_x,map3d.z_y,       /* Input Z-Axis                        */
                                           map3d.z_parmsel); /* individual map for selction of relevant maps */

    }

    /* protection against wrong application of Z-Axis-Curve: (Map 0 - Map (num_maps-1)) * ROOM_RES*/
    numMI1.u16 = (uint16)SrvB_Min_S32( numMI1.u16, ((map3d.num_maps-1) * ROOM_RES) );


    /* 1st. selected map                                                                          */
    /* first map                                                                                  */
    tmp_value1  = SrvX_IpoMapS16S16( map3d.x
                                   , map3d.y
                                   , maps[numMI1.u8.hb]
                                   );

    /* if numMI1.u8.lb == 0 -> only one map, otherwise weighted average of two maps               */
    if (numMI1.u8.lb != 0)
    {
        /* 2nd.selected map                                                                       */

        /* second map                                                                             */
        tmp_value2  = SrvX_IpoMapS16S16( map3d.x
                                       , map3d.y
                                       , maps[numMI1.u8.hb+1]
                                       );

        /**** Calculation of the weighed result from both Maps ****/

        /* difference between first and second map                                                */
        tmp_value2 = SrvB_Sub16(tmp_value2, tmp_value1);

        /* weighting factor of second map                                                         */
        tmp_value2 = SrvB_MulDiv16(tmp_value2, (sint16)numMI1.u8.lb, ROOM_RES);/*ROOM_RES = 0x100 */

        /* add first map and weighed influence of second map                                      */
        tmp_value1 = SrvB_Add16 (tmp_value1, tmp_value2);

    }

    /* Copy value of map selected to static variable for measurement                              */
    id->hb = numMI1.u8.hb;

    /* Copy value of weighing factor to static variable for measurement                           */
    id->lb = numMI1.u8.lb;

    return (tmp_value1);

}


/**************************************************************************************************/
/*                             Torque switch                                                      */
/**************************************************************************************************/
/*************************************************************************************************
 *
 * Parameter   :               trq1            Torque Input 1
 *                             trq2            Torque Input 2
 *                             swpos           switch position
 *                             rDem            Current Value of Accelerator Pedal Demand
 *                             *state          Pointer to Struct containing the state of TrqSwt
 *                             *param          Pointer to Parameter Struct for Torque Transition
 *                             T0              Sample Time
 *
 * Return      : Output Torque
 *
 * Exceptions  :
 *
 *************************************************************************************************
 */

sint16 AccPed_trqTransSwt( sint16 trqN               /* Torque Input New                          */
                         , sint16 trqF               /* Torque Input Freezed                      */
                         , bool swpos                /* switch position                           */
                         , sint16 rDem               /* Current Value of Accelerator Pedal Demand */
                         , TrqSwtState *state        /* Pointer to Struct containing the statics  */
                         , TrqSwtParam const *const param  /* Pointer to Parameter Structure      */
                         , uint32 T0                 /* Sample Time                               */
                         )
{

    bool stTrqLow;
    bool stTrqHigh;
    sint16 trqOut;
    sint32 dFacSlopesigned;
    uint16 dFac;

    /* If Switch Position is active - A transition has to be initiated */
    if(swpos)
    {
        /* Security check - Abort if trqN is not greater than zero */
        /* Also check if maxmimum plausible demand has occured to avoid transition */
        if( (trqN > TRQ_ZERO)    &&
               ( ( (trqN > trqF) && (rDem != PRC_100 ) ) ||
                 ( (trqN < trqF) && (rDem != PRC_ZERO) )
               )
          )
        {
            /* Calculate the new factor value so as to freeze the output torque */
            state->facTrq = (sint16)SrvB_MulDiv16(trqF
                                                  ,FACTLOW_ONE
                                                  ,trqN
                                                 );
            /* Update the internally stored value of Accelerator Demand */
            state->rDemVal = rDem;
        }
    }
    /* If switch position is not active */
    else
    {
        /* If Factor is not yet equal to 1 */
        if(!(state->facTrq == FACTLOW_ONE))
        {
            /* Check if the factor is greater than 1 and if the demand is lesser than previous value */
            stTrqLow = (bool) ((state->facTrq > FACTLOW_ONE) && (rDem < state->rDemVal));
            /* Check if the factor is lesser than 1 and if the demand is greater than previous value */
            stTrqHigh = (bool) ((state->facTrq < FACTLOW_ONE) && (rDem > state->rDemVal));

            /* If a plausible Accelerator Pedal Demand has occured */
            if((stTrqLow || stTrqHigh) || (!(param->stRamp)))
            {
                /* If Factor is greater than 1 and a plausible demand has occured */
                if(stTrqLow)
                {
                    /* Calculate the new factor according to decrease in Accelerator Demand */
                    state->facTrq = (sint16) SrvB_Add16(SrvB_MulDiv16(SrvB_Sub16(state->facTrq
                                                                                 ,FACTLOW_ONE
                                                                                )
                                                                      ,rDem
                                                                      ,state->rDemVal
                                                                     )
                                                        ,FACTLOW_ONE
                                                       );
                }
                /* If Factor is lesser than 1 and a plausible demand has occured */
                else
                {
                    /* Calculate the new factor according to increase in Accelerator Demand */
                    state->facTrq = (sint16) SrvB_Add16(SrvB_MulDiv16(SrvB_Sub16(state->facTrq
                                                                                 ,FACTLOW_ONE
                                                                                )
                                                                      ,SrvB_Sub16(PRC_100
                                                                                  ,rDem
                                                                                 )
                                                                      ,SrvB_Sub16(PRC_100
                                                                                  ,state->rDemVal
                                                                                 )
                                                                     )
                                                        ,FACTLOW_ONE
                                                       );
                }

                /* Update the internally stored value of Accelerator Demand */
                state->rDemVal = rDem;
            }
            /* A Plausible Acclerator Demand has not occured so factor remains same */
            /* If Ramping Effect is enabled */
            else
            {
                if (param->stRamp)
                {
                    /* convert unsigned to signed in order to use libfunction for multiplication */
                    dFacSlopesigned=(sint32)SrvB_RangeLimiter_U32(param->dfacSlope,(uint32)0,(uint32)MAXSINT32);
                    /* the output of the Multiplication has to be usigned, so dact to usigned for
                       allowing cast zo right */
                    dFac = (uint16)((uint32)SrvB_Mul32(dFacSlopesigned
                                              ,(sint32)((T0+500)/1000)) >> 16);
                    /* Check if the Factor is greater than 1 */
                    if(state->facTrq > FACTLOW_ONE)
                    {
                        state->facTrq  = SrvB_Sub16(state->facTrq,(sint32)dFac);
                        state->facTrq  = SrvB_Max_S16(state->facTrq, FACTLOW_ONE);
                    }
                    else
                    {
                        state->facTrq  = SrvB_Add16(state->facTrq,(sint32)dFac);
                        state->facTrq  = SrvB_Min_S16(state->facTrq, FACTLOW_ONE);
                    }
                }
            }
        }
        /* Update the value of Accelerator Pedal Demand */
        else
        {
            state->rDemVal = rDem;
        }
    }

    /* If Torque Switch type indicates saving of current Accelerator Pedal Ratio */
    if (param->swtType)
    {
        /* Update the value of Internally stored Accelerator Pedal Ratio with current value */
        state->rDemVal = rDem;
    }

    /************************ Calculate Output Torque *************************/
    trqOut = (sint16)SrvB_MulDiv16( trqN
                                   ,state->facTrq
                                   ,FACT_RES_REV_LOW
                                  );

    /* Return the output torque */
    return(trqOut);
}
