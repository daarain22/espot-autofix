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
*********************************************************************
* Includes
*********************************************************************
*/

#include "common.h"
#include "srvb_inf.h"


/**
***************************************************************************************************
* SrvB_RainFlowCounter_S32_B
*
* \brief Closed loop finder and indicator.
*
* detailed description:
*        indicates when closed loop arises and also gives the values that cause damage
*
*Restrictions:
*    Maximum Input Buffer size is 32.
*    At the end when there are no more inputs then the user has to set the Input_off_b flag 
*       and then pass the first input value as input once
*
* \param   SrvB_RainFlowParam_t* RfParam_pst   Pointer to structure
* \param   sint32   Input_s32                  Input
* \return  bool                                Closed Loop Indicator
***************************************************************************************************
*/


bool SrvB_RainFlowCounter_S32_B(sint32 Input_s32, SrvB_RainFlowParam_t *RfParam_pst)
{
    uint8 Offset_u8;
    bool Out_b = FALSE;

    /* Position of the buffer array is assigned to Offset_u8 */
    Offset_u8 = (RfParam_pst->BufPos_u8);
    RfParam_pst->InputBuf_ps32[Offset_u8] = Input_s32;

    if(Offset_u8 > 1U)
    {
        /* In Continuous Increasing or Decreasing Slopes middle points can be removed */
        if((((RfParam_pst->InputBuf_ps32[Offset_u8]) >= (RfParam_pst->InputBuf_ps32[Offset_u8 - 1U])) &&
        ((RfParam_pst->InputBuf_ps32[Offset_u8 - 1U]) >= (RfParam_pst->InputBuf_ps32[Offset_u8-2U]))) ||
        (((RfParam_pst->InputBuf_ps32[Offset_u8]) <= (RfParam_pst->InputBuf_ps32[Offset_u8 - 1U])) &&
        ((RfParam_pst->InputBuf_ps32[Offset_u8 - 1U]) <= (RfParam_pst->InputBuf_ps32[Offset_u8-2U]))))
        {
            RfParam_pst->InputBuf_ps32[Offset_u8 - 1U] = RfParam_pst->InputBuf_ps32[Offset_u8];
            RfParam_pst->InputBuf_ps32[Offset_u8] = 0;
            RfParam_pst->BufPos_u8 = RfParam_pst->BufPos_u8 - 1U;
            Offset_u8 = (RfParam_pst->BufPos_u8);
        }

        else
        {
            /* Do nothing */
        }

        /* Negative flowing closed loop */
        if(((Offset_u8 >= 2U) || (RfParam_pst->Input_off_b == TRUE))&&
        (((RfParam_pst->InputBuf_ps32[Offset_u8]) < (RfParam_pst->InputBuf_ps32[Offset_u8 - 1U])) &&
        ((RfParam_pst->InputBuf_ps32[Offset_u8 - 1U]) > (RfParam_pst->InputBuf_ps32[Offset_u8-2U]))))
        {
            /* Only when threshold value is crossed */
            if((SrvB_AbsDiff_S32S32_U16((sint32)RfParam_pst->InputBuf_ps32[Offset_u8],
            (sint32)RfParam_pst->InputBuf_ps32[Offset_u8 - 1U])) > RfParam_pst->dt_u16)
            {
                if(RfParam_pst->InputBuf_ps32[Offset_u8 - 2U] >= RfParam_pst->InputBuf_ps32[Offset_u8])
                {
                    /* Output Flag is set indicating the closed loop formation */
                    Out_b = TRUE;
                }

                else
                {
                    /* Since buffer is full we assume to form a closed loop as the difference has crossed threshold */
                    if(Offset_u8 == 32U)
                    {
                       Out_b = TRUE;
                    }
                }
            }

            else
            {
                 /* The value can be removed as it does not form any impact */
                 RfParam_pst->InputBuf_ps32[Offset_u8] = 0;
                 RfParam_pst->BufPos_u8 -= 1U;
                 Offset_u8 = (RfParam_pst->BufPos_u8);
            }
        }

        /* Positive flowing closed loop */
        else if(((Offset_u8 >= 2U) || (RfParam_pst->Input_off_b == TRUE))&&
        (((RfParam_pst->InputBuf_ps32[Offset_u8]) > (RfParam_pst->InputBuf_ps32[Offset_u8 - 1U])) &&
        ((RfParam_pst->InputBuf_ps32[Offset_u8 - 1U]) < (RfParam_pst->InputBuf_ps32[Offset_u8-2U]))))
        {
            /* Only when threshold value is crossed */
            if((SrvB_AbsDiff_S32S32_U16((sint32)RfParam_pst->InputBuf_ps32[Offset_u8],
            (sint32)RfParam_pst->InputBuf_ps32[Offset_u8 - 1U])) > RfParam_pst->dt_u16)
            {
                if(RfParam_pst->InputBuf_ps32[Offset_u8 - 2U] <= RfParam_pst->InputBuf_ps32[Offset_u8])
                {
                    /* Output Flag is set indicating the closed loop formation */
                    Out_b = TRUE;
                }

                else
                {
                    /* Since buffer is full we assume to form a closed loop as the difference has crossed threshold */
                    if(Offset_u8 == 32U)
                    {
                        Out_b = TRUE;
                    }
                }
            }

            else
            {
                 /* The value can be removed as it does not form any impact */
                 RfParam_pst->InputBuf_ps32[Offset_u8] = 0;
                 RfParam_pst->BufPos_u8 -= 1U;
                 Offset_u8 = (RfParam_pst->BufPos_u8);
            }
        }

        else
        {
            /* Do nothing */
        }

        if(Out_b == TRUE)
        {

            /* Values forming closed loop are updated in OutputBuf_ps32 */
            if(RfParam_pst->Input_off_b == FALSE)
            {
                RfParam_pst->OutputBuf_ps32[0] = RfParam_pst->InputBuf_ps32[Offset_u8 - 2U];
                RfParam_pst->OutputBuf_ps32[1] = RfParam_pst->InputBuf_ps32[Offset_u8 - 1U];
            }
            
            else
            {
                RfParam_pst->OutputBuf_ps32[1] = RfParam_pst->InputBuf_ps32[Offset_u8 - 2U];
                RfParam_pst->OutputBuf_ps32[0] = RfParam_pst->InputBuf_ps32[Offset_u8 - 1U];
            }

            /* Values forming closed loop is removed and last point is replaced */
            RfParam_pst->InputBuf_ps32[Offset_u8 - 2U] = RfParam_pst->InputBuf_ps32[Offset_u8];
            RfParam_pst->InputBuf_ps32[Offset_u8] = 0;
            RfParam_pst->InputBuf_ps32[Offset_u8 - 1U] = 0;

            /* Position is decremented twice */
            RfParam_pst->BufPos_u8 = RfParam_pst->BufPos_u8 - 2U;
        }


        /* When all closed loops are removed Process_end_b is set */
        if((RfParam_pst->Input_off_b == TRUE) && ((Out_b == TRUE) && (RfParam_pst->BufPos_u8 == 0U)))
        {
            RfParam_pst->Process_end_b = TRUE;
        }
    }

    if(RfParam_pst->Input_off_b == FALSE)
    {
    /* Increment the position */
    RfParam_pst->BufPos_u8 += 1U;
    }

    /* Returns the value whether closed loop is formed or not */
    return (Out_b);

}
