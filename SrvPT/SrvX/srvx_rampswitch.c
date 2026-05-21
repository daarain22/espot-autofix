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
#include "srvx_inf.h"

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
 * \seealso     SrvX_RampParam_t
 ***************************************************************************************************
 */
sint32 SrvX_RampSwitch(sint32 Xa, sint32 Xb, bool Switch, const SrvX_RampParam_t *Param,
                  sint32 *State, bit8 *Flag, sint32 Dt)
{
    sint32 Y;
    uint32 FlagTmp = *Flag;
    sint16 Dir;

    /* check if switch is in position A */
    if (Switch != FALSE)
    {
        /* check if switch transition has occured */
        /*  MISRA RULE 49 VIOLATION:
            When testing this value explicit, I receveive another MISRA warning that the
            left hand operator is boolean and the right hand value not...
            Therefore: Not change of code unless MISRA can handle boolean. */
        if (!SrvB_GetBitU32_B(FlagTmp, SRVX_RAMPSWITCH_POS))
        {
            /* check if ramp is not active */
            /*  MISRA RULE 49 VIOLATION:
                When testing this value explicit, I receveive another MISRA warning that the
                left hand operator is boolean and the right hand value not...
                Therefore: Not change of code unless MISRA can handle boolean. */
            if (!SrvB_GetBitU32_B(FlagTmp, SRVX_RAMPSWITCH_ACTIVE))
            {
                /* activate and initialize ramp */
                SrvB_SetBitU32(&FlagTmp, SRVX_RAMPSWITCH_ACTIVE);
                *State = Xb;
            }
            else /* ramp is active */
            {
                /* reset the ramp Direction info */
                /* MISRA RULE 37 VIOLATION: Value is only signed due to negation of value in SrvB */
                SrvB_PutBitFieldU32(&FlagTmp, SRVX_RAMPSWITCH_DIR, SRVX_RAMPSWITCH_NUMDIR, 0UL);
            }

            /* store switch position A */
            SrvB_SetBitU32(&FlagTmp, SRVX_RAMPSWITCH_POS);
        }

        /* set output to value A */
        Y = Xa;
    }
    /* switch is in position B */
    else
    {
        /* check if switch transition has occured */
        if (SrvB_GetBitU32_B(FlagTmp, SRVX_RAMPSWITCH_POS))
        {
            /* check if ramp is not active */
            /*  MISRA RULE 49 VIOLATION:
                When testing this value explicit, I receveive another MISRA warning that the
                left hand operator is boolean and the right hand value not...
                Therefore: Not change of code unless MISRA can handle boolean. */
            if (!SrvB_GetBitU32_B(FlagTmp, SRVX_RAMPSWITCH_ACTIVE))
            {
                /* activate and initialize ramp */
                SrvB_SetBitU32(&FlagTmp, SRVX_RAMPSWITCH_ACTIVE);
                *State = Xa;
            }
            else /* ramp is active */
            {
                /* reset the ramp Direction info */
                /* MISRA RULE 37 VIOLATION: Value is only signed due to negation of value in SrvB */
                SrvB_PutBitFieldU32(&FlagTmp, SRVX_RAMPSWITCH_DIR, SRVX_RAMPSWITCH_NUMDIR, 0UL);
            }

            /* store switch position B */
            SrvB_ClrBitU32(&FlagTmp, SRVX_RAMPSWITCH_POS);
        }

        /* set output to value B */
        Y = Xb;
    }

    /* check if ramp is active */
    if (SrvB_GetBitU32_B(FlagTmp, SRVX_RAMPSWITCH_ACTIVE))
    {
        /* get 2 bit ramp Direction */
        Dir = (sint8)SrvB_GetBitFieldU32(FlagTmp, SRVX_RAMPSWITCH_DIR, SRVX_RAMPSWITCH_NUMDIR);
        if (Dir == 3)
        {
            /* sign extension to 8 bit */
            Dir = -1;
        }

        /* calculate ramp and update activation condition */
        *State = SrvX_Ramp(Y, State, &Dir, Param, Dt);
        if(Dir == RAMP_END)
        {
            SrvB_ClrBitU32(&FlagTmp, SRVX_RAMPSWITCH_ACTIVE);
        }

        /* store 2 bit ramp Direction */
        /* MISRA RULE 37 VIOLATION: Value is only signed due to negation of value in SrvB */
        SrvB_PutBitFieldU32(&FlagTmp, SRVX_RAMPSWITCH_DIR, SRVX_RAMPSWITCH_NUMDIR,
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

