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
#include "rba_BswSrv.h"

#include "rba_Byp_rba_BypInt.h"
#include "rba_BypInt_Prv.h"

#if (RBA_BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


#if (RBA_BYP_INT_ENABLE != 0)

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

/**
 ***************************************************************************************************
 * rba_BypInt_StateMachine - statemaschine initialization for Internal bypass
 *
 * The bypass state machine decides to activate the bypass or resets the ECU in case of
 * a communication problem with the external interface
 *
 * \param       isIni_u32: if called from ini-process isIni_u32 == 1, otherwise isIni_u32 = 0
 * \retval      internal state of rba_BypInt
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_BypInt_StateMachine(uint32 isIni_u32)
{
    uint32 BypIntEnable_u32;

    BypIntEnable_u32 = SchM_CData_rba_BypInt_rba_BypInt_Enable_C();

    switch(rba_BypInt_st.stEcu_en)
    {
        case rba_BypDrv_Active_e:
        {
            /* change rba_BypInt_st.stEcu_en to inactive, if:                                */
            /*  - global bypass enable label "BypInt_stEnable_C" changed to inactive  */
            if (BypIntEnable_u32 == (uint32)rba_BypDrv_Disable_e)
            {
                rba_BypInt_st.stEcu_en = rba_BypDrv_Inactive_e;
                /* rise recovery */
                rba_BypDrv_SWResetRequest(0xEDC);
            }
            break;
        }

        case rba_BypDrv_Inactive_e:
        {
            /* start the internal-bypass with trigger (0-->1) or if value is 2 or if value is 3 and directly after Reset */
            if(    ( (BypIntEnable_u32           == (uint32)rba_BypDrv_EnableNow_e) &&            /* Trigger 0->1 */
                     (rba_BypInt_st.EnableOld_u8 == (uint8) rba_BypDrv_Disable_e  )
                   )
                || (BypIntEnable_u32   == (uint32)rba_BypDrv_EnableAlways_e)                      /* Enable Always */
                || ( (BypIntEnable_u32 == (uint32)rba_BypDrv_EnableAfterReset_e) &&               /* Enable after Reset */
                     (isIni_u32 == RBA_BYPDRV_IS_INI)
                   )
              )
            {
                rba_BypInt_st.stEcu_en = rba_BypDrv_Active_e;
            }

            break;
        }

        default:
        {
            /* This line should be never reached */
            RBA_BSWSRV_DEBUG_HALT();
            break;
        }
    }

    rba_BypInt_st.EnableOld_u8 = (uint8)BypIntEnable_u32;

    return (uint32)rba_BypInt_st.stEcu_en;
}

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_INT_ENABLE != 0) */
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
