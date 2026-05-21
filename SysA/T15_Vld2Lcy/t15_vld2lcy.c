
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 * $FDEF______:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
</RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "t15_vld2lcy_inf.h"
#if (T15_WKDETN_SC == 1)
#define T15_WAIT_ON  0x10                            /* T15 Logic state - wait for T15 on         */
#define T15_WAIT_OFF 0x20                            /* T15 Logic state - wait for T15 off        */
#endif


/*defines*/
/*
 ***************************************************************************************************
 * Component description
 ***************************************************************************************************
*/

#define START_SECTION_Task_rProc_10ms
#include "pragma.h"

#define T15_MS_TO_MICROS 10000                       /* Conversion from ms to us                  */

/**************************************************************************************************/
/*                                                                                                */
/* INTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/
#if(T15RAWDSQENA_SC == 1)
static sint32  stDlyT15;
#endif

#if (T15_WKDETN_SC == 1)
static uint8           stLogic;
#endif

void T15_VD_Proc_10ms(void)
{
#if (T15_WKDETN_SC == 1)
    uint8   stT15;
    uint8   stDebWakeUpVal;
#endif

#if(T15RAWDSQENA_SC == 1)

	bool  stT15Raw;
	bool  t15_strawbool;

#endif

	copy_t15_state();

#if(T15RAWDSQENA_SC == 1)

	if (T15_stRaw != 0)
	{
		t15_strawbool = TRUE;
	}
	else
	{
		t15_strawbool = FALSE;
	}

	/* If T15_stRaw is FALSE, start the TurnOffDelay Timer */
	stT15Raw = SrvX_TrnOffDlyBoolean_B(t15_strawbool,
									&stDlyT15,
									SrvB_Mul32(T15_tiTurnOfDly_C, T15_MS_TO_MICROS),
									DT);

    if(stT15Raw != FALSE)
    {
        /* DSQ is OK - T15_stRaw is on */
        DSM_RepSignalQuality(DSQ_T15TurnOfDly, DSM_QUAL_ALL_OK);
		T15_stRawTurnOfDly = TRUE;
    }
    else
    {
        /* DSQ is INVALID - T15_stRaw is off */
        DSM_RepSignalQuality(DSQ_T15TurnOfDly, DSM_QUAL_INVALID);
		T15_stRawTurnOfDly = FALSE ;
		/*Reset the internal timer of the SrvX_TrnOffDlyBoolean_B function*/
		SrvX_TrnOffDlyBooleanInit(&stDlyT15);
    }
#endif

#if (T15_WKDETN_SC == 1)
    stDebWakeUpVal = T15_stRaw;
    stT15 = T15_st;

   /*if in the state "Wait for T15 Off" - Wake up signal = Off. Wait in this state until T15 is On.
    if both T15 and debounced wake up signal read from hwe are Off, change to state "Wait for T15 On" */
    if(stLogic == T15_WAIT_OFF)
    {
        T15_stWakeUp = T15_OFF;

        if((stT15 == T15_OFF) && (stDebWakeUpVal == T15_OFF))
        {
            stLogic = T15_WAIT_ON;

        }
    }
    /* if in the state "Wait for T15 On" - Wake up signal = debounced wake up signal read from hwe
     wait in this state until T15 is Off. Once T15 is On, change state to "Wait for T15 Off" */
    else
    {
        T15_stWakeUp =  stDebWakeUpVal;

        if(stT15 == T15_ON)
        {
            stLogic = T15_WAIT_OFF;
        }
    }

	T15_stLogic_mp = stLogic;

    /* send debounced wakeup-value */
    T15_stDebWakeUp = stDebWakeUpVal;
#endif

}

#define STOP_SECTION_Task_rProc_10ms
#include "pragma.h"

#define START_SECTION_Task_rProc_Ini
#include "pragma.h"

void T15_VD_Proc_Ini(void)
{
#if (T15_WKDETN_SC == 1)
    T15_stWakeUp = T15_OFF;
    stLogic = T15_WAIT_ON;
    T15_stLogic_mp = stLogic;
#endif

    copy_t15_state ();
	#if (T15_WKDETN_SC == 1)
    T15_stDebWakeUp = T15_stRaw;                /*Deb. wakeup state set to T15 raw value from HW*/
	#endif
#if(T15RAWDSQENA_SC == 1)
	/* T15_stRaw is copied to T15_stRawTurnOfDly */
	if (T15_stRaw != 0)
	{
		T15_stRawTurnOfDly = TRUE;
	}
	else
	{
		T15_stRawTurnOfDly = FALSE;
	}

	/*Initialize internal timer of the SrvX_TrnOffDlyBoolean_B function*/
	SrvX_TrnOffDlyBooleanInit(&stDlyT15);
#endif


}

#define STOP_SECTION_Task_rProc_Ini
#include "pragma.h"

/* end of code for T15_VD_IMPL */
