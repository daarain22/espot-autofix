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
#include "srvf_inf.h"


/**
 ***************************************************************************************************
 * Ramped switch function.
 *
 * Ramped switch function. The change between two values Xa and Xb ist done via a ramp.
 *
 * \param       Xa         Target value A
 * \param       Xb         Target value B
 * \param       Switch     Position of switch(TRUE = target A, FALSE = target B)
 * \param       Param      Pointer to ramp parameter
 * \param       State      Pointer to state of ramp
 * \param       Flag       Pointer to ramp information
 * \param       Dt         Sample time
 * \return      Output value A, B or ramp value in between
 * \retval      Output A, if no change of switch has occured and state equals already A
 * \retval      Output B, if no change of switch has occured and state equals already B
 * \retval      Ramped value between A and B is a change of switch has occured
 * \seealso     SrvF_RampParam_t
 ***************************************************************************************************
 */
real32 SrvF_RampSwitch(real32 Xa, real32 Xb, bool Switch, const SrvF_RampParam_t *Param,
                       real32 *State, bit8 *Flag, real32 Dt)
{
    real32 Y;
	/* uint8 is replaced with uint32 as a part of MISRA warning removal */
    uint32  FlagTmp = *Flag;
    sint8  Dir;


    /* check if switch is in position A */
    if (Switch != FALSE)
    {
        /* check if switch transition has occured */
        if (!SrvB_GetBitU32_B(FlagTmp, SRVF_RAMPSWITCH_POS))
        {
            /* check if ramp is not active */
            if (!SrvB_GetBitU32_B(FlagTmp, SRVF_RAMPSWITCH_ACTIVE))
            {
                /* activate and initialize ramp */
                SrvB_SetBitU32(&FlagTmp, SRVF_RAMPSWITCH_ACTIVE);
                *State = Xb;
            }
            else /* ramp is active */
            {
                /* reset the ramp Direction info */
                SrvB_PutBitFieldU32(&FlagTmp, SRVF_RAMPSWITCH_DIR, SRVF_RAMPSWITCH_NUMDIR, 0UL);
            }

            /* store switch position A */
            SrvB_SetBitU32(&FlagTmp, SRVF_RAMPSWITCH_POS);
        }

        /* set output to value A */
        Y = Xa;
    }
    /* switch is in position B */
    else
    {
        /* check if switch transition has occured */
        if (SrvB_GetBitU32_B(FlagTmp, SRVF_RAMPSWITCH_POS))
        {
            /* check if ramp is not active */
            if (!SrvB_GetBitU32_B(FlagTmp, SRVF_RAMPSWITCH_ACTIVE))
            {
                /* activate and initialize ramp */
                SrvB_SetBitU32(&FlagTmp, SRVF_RAMPSWITCH_ACTIVE);
                *State = Xa;
            }
            else /* ramp is active */
            {
                /* reset the ramp Direction info */
                SrvB_PutBitFieldU32(&FlagTmp, SRVF_RAMPSWITCH_DIR, SRVF_RAMPSWITCH_NUMDIR, 0UL);
            }

            /* store switch position B */
            SrvB_ClrBitU32(&FlagTmp, SRVF_RAMPSWITCH_POS);
        }

        /* set output to value B */
        Y = Xb;
    }

    /* check if ramp is active */
    if (SrvB_GetBitU32_B(FlagTmp, SRVF_RAMPSWITCH_ACTIVE))
    {
        /* get 2 bit ramp Direction */
        Dir = (sint8)SrvB_GetBitFieldU32(FlagTmp, SRVF_RAMPSWITCH_DIR, SRVF_RAMPSWITCH_NUMDIR);
        if (Dir == 3)
        {
            /* sign extension to 8 bit */
            Dir = -1;
        }

        /* calculate ramp and update activation condition */
        if(SrvF_Ramp(Y, Param, State, &Dir,  Dt) != FALSE)
        {
            SrvB_ClrBitU32(&FlagTmp, SRVF_RAMPSWITCH_ACTIVE);
        }

        /* store 2 bit ramp Direction */
        SrvB_PutBitFieldU32(&FlagTmp, SRVF_RAMPSWITCH_DIR, SRVF_RAMPSWITCH_NUMDIR,
                         SrvB_GetBitFieldU32(Dir, 0UL, 2UL));
    }
    else
    {
        /* set ramp State to switch output */
        *State = Y;
    }

    /* store flag */
    *Flag = (bit8)FlagTmp;

    /* return ramp State */
    return *State;
}

