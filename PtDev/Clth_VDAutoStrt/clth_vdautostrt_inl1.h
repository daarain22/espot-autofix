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

#if (TRA_INTERLOCK_SY == 1)

#ifndef _CLTH_VDAUTOSTRT_INL1_H
#define _CLTH_VDAUTOSTRT_INL1_H

 /*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

   #include "coeng.h"
   #include "dio.h"
   #include "clth_prot.h"

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#if (CLTH_VDAUTOSTRT_INLINE_ENABLE != 0)
  #define CLTH_VDAUTOSTRT_INLINE     LOCAL_INLINE   /* inline implementation for ClthAutoStrt on  */
#else
  #define CLTH_VDAUTOSTRT_INLINE                    /* inline implementation for ClthAutoStrt off */
#endif

/**************************************************************************************************/
/*                                                                                                */
/* VARIABLES:                                                                                     */
/*                                                                                                */
/**************************************************************************************************/

static SrvX_DebounceState_t ClthAutoStrt_DebStRawVal; /* debounce state variable for raw value    */

/* Prototype Declarations  */
CLTH_VDAUTOSTRT_INLINE bool Clth_VDGetAutoStrtEnaCond(void);
CLTH_VDAUTOSTRT_INLINE uint8 Clth_VDAutoStrtGet_st(void);
CLTH_VDAUTOSTRT_INLINE bool Clth_VDAutoStrtErrMon_Ini(void);
/*
****************************************************************************************************
* Implementation
****************************************************************************************************
*/

CLTH_VDAUTOSTRT_INLINE bool Clth_VDAutoStrtErrMon_Ini(void)
{
    uint8 stLck;
    bool  stStmLck;
    bool  bEnaCond;

    /* Obtain the interlock lock status from Chip CY150 */
    if ( Stm_ChkChpPrs () != FALSE )
    {
        stLck = (uint8)Stm_Get(LOCK);
    }
    else
    {
        stLck = Dio_Get(ClthIntrLck_I_D);
    }

    Clth_stStmLck_mp = stLck;

    stStmLck = SrvB_GetBit(stLck,0);

    /*If the switch value is set to true, then the signal from the stm is non inverted*/
    if(Clth_swtEnaCondInv_C != FALSE)
    {
        bEnaCond = stStmLck;
    }
    /*If the switch value is set to false, then the signal from the stm is inverted*/
    else
    {
        bEnaCond = !(stStmLck);
    }
    /* Set the debounce output equal to the actual state */
    SrvX_DebounceInit( &ClthAutoStrt_DebStRawVal , bEnaCond , bEnaCond);

    return(bEnaCond);
}

CLTH_VDAUTOSTRT_INLINE bool Clth_VDGetAutoStrtEnaCond(void)
{
    uint8 stLck;
    bool  stStmLck;
    bool  bEnaCond;
    bool  bDebEnaCond;

    #if ( INTERLOCK_CAN_SY !=0 )

    bool  intLckCond;

    #endif

    /* Obtain the interlock lock status from the Stm functionality */
    /* Chip CY150 is used for the interlock lock                   */
    if ( Stm_ChkChpPrs () != FALSE )
    {
        stLck = (uint8)Stm_Get(LOCK);
    }

    else
    {
        stLck = Dio_Get(ClthIntrLck_I_D);
    }

    Clth_stStmLck_mp = stLck;

    stStmLck = SrvB_GetBit(stLck,0);

    /*If the switch value is set to true, then the signal from the stm is non inverted*/
    if(Clth_swtEnaCondInv_C != FALSE)
    {
        bEnaCond = stStmLck;
		
		if (Com_rClthPos > 6520)		//sjo1kor: temprorry workaround to solve Cluth status issue
			{ 
				bEnaCond = 1;
			}
		else 
			{
				bEnaCond = 0;
			}
    }
    /*If the switch value is set to false, then the signal from the stm is inverted*/
    else
    {
        bEnaCond = !(stStmLck);
		
		if (Com_rClthPos > 6520)		//sjo1kor: temprorry workaround to solve Cluth status issue
			{ 
				bEnaCond = 1;
			}
		else 
			{
				bEnaCond = 0;
			}
    }

    /* debounce the raw value */
    bDebEnaCond = SrvX_Debounce( bEnaCond
                                 ,&ClthAutoStrt_DebStRawVal
                                 ,&Clth_DebStmLck
                                 ,DT
                                );

    #if ( INTERLOCK_CAN_SY !=0 )

        intLckCond = Clth_swtIntlck_C ? EEM_bStrtPrms : FALSE ;
        bDebEnaCond = (SrvB_GetBit(StrtCtl_stStA,1))? intLckCond : bDebEnaCond ;

    #endif

    return(bDebEnaCond);
}

CLTH_VDAUTOSTRT_INLINE uint8 Clth_VDAutoStrtGet_st(void)
{
    uint8 stVal;

    /* If Manual Transmission is selected */
    if ( PT_stTraType == GEARBX_TYPE_MT)
    {
        /* The value from the clutch pedal sensor is used (Clth_st) */
        stVal = SrvB_GetBit(Clth_st,CLTH_ST_OPN_BP);
    }
    /* Else - Any Automatic Shift Transmission is selected */
    else
    {
        /* The value of Gbx_stPNPos.0 is updated to the local variable to obtain the P/N position*/
        stVal = SrvB_GetBit(Gbx_stPNPos, CLTH_ST_GBXPN_BP);
    }

    return(stVal);
}

#endif                                                 /* End file _CLTH_VDAUTOSTRT_INL1_H        */

#endif                                                 /* End for condition TRA_INTERLOCK_SY == 1 */
