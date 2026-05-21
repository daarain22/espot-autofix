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
</RBHead>*/

/*!
 * \rba_comp rba_Byp
 *  @{
 */

#include "rba_Byp.h"

#include "rba_Byp_rba_BypEtk.h"
#include "rba_BypEtk_Prv.h"



#if (RBA_BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif



#if (RBA_BYP_ETK_ENABLE != 0)

#if (RBA_BYPETK_DISTAB_VERSION != 17)

#define  RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"
rba_BypEtk_State_tst      rba_BypEtk_State_st;

#define  RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"
/**
 ***************************************************************************************************
 * rba_BypEtk_Monitor - monitors ETK - Channel
 *
 * monitors if the bypass is still running. If bypass is running the step counter is
 * incremented. The function is used for segment synchronous and time synchronous
 * bypass channels.
 *
 * \param           monData_ps
 * \param           ctPage_u8      counter, which is incremented by ETAS-tool if new data arrives.
 * \param           TaskDelay_pu8  TaskDelayCounter: Number of calls, until ctPage_u8 is incremented
 * \param           StartFlag_u32  StartFlag_u32 shows which raster received stim-data. possible Values: 1<<BitPos with BitPos=[0..15]
 * \return          no return value
 ***************************************************************************************************
 */
void rba_BypEtk_Monitor(rba_BypEtk_Monitor_tst*  MonData_pst,  uint8  ctPage_u8, uint8* TaskDelay_pu8,
                           uint32 StartFlag_u32)
{
    if(ctPage_u8 == MonData_pst->ctLastStep_u8)
    {
        if( (*TaskDelay_pu8) <= MonData_pst->ctTimeOut_u8 )
        {
            /* increment TaskDelayCounter if Bypass-Task was started by Ascet                     */
            if( (rba_BypEtk_State_st.stMonitorState_u16 & (uint16)StartFlag_u32) == (uint16)StartFlag_u32 )
            {
                (*TaskDelay_pu8) ++;
            }
        }
        else
        {
            (*TaskDelay_pu8) = MonData_pst->ctTimeOut_u8 + 1;

            if (rba_BypEtk_State_st.stEcu_en == rba_BypDrv_Active_e)
            {
                rba_BypEtk_State_st.stEcu_en = rba_BypDrv_Inactive_e;
                /* rise recovery                                                                  */
                rba_BypDrv_SWResetRequest(0xEDC);
            }
        }
    }
    else
    {
        /* new data has arrived                                                                   */
        (*TaskDelay_pu8) = 0;
        /* set the flag for started and running bypass channel                                    */
        rba_BypEtk_State_st.stMonitorState_u16 |= (uint16)StartFlag_u32;

        /* set DCACHE invalidation flag,                                                            */
        /* because all hooks must see modified stimuli-values, even if they are inside cached area  */
        //BYPETK_DCACHE_FLUSH();

    }
    MonData_pst->ctLastStep_u8 = ctPage_u8;
    return;
}

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/*  (RBA_BYPETK_DISTAB_VERSION != 17) */
#endif

/* (RBA_BYP_ETK_ENABLE != 0) */
#endif


/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
