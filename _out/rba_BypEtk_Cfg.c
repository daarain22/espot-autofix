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

#if (RBA_BYP_ETK_ENABLE == 1)
#include "rba_Etks.h"
#endif

#include "rba_Distab.h"
#include "rba_MemLay.h"
#if (RBA_BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"


#if (RBA_BYP_ETK_ENABLE != 0)

#if (RBA_BYPETK_DISTAB_VERSION != 17)




/**
 ***************************************************************************************************
 * rba_BypEtk_StateMachine - statemaschine for ETK bypass
 *
 * The bypass state machine decides to activate the bypass or resets the ECU in case of
 * a communication problem with the external interface
 *
 * \param    uint32 isIni_u32   --> Is function called from Ini
 * \retval   (uint32)rba_BypEtk_State_st.stEcu_en;
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_BypEtk_StateMachine(uint32 isIni_u32)
{
    uint32 BypEtkEnable_u32;

    BypEtkEnable_u32 = SchM_CData_rba_BypEtk_rba_BypEtk_Enable_C();
    /* State Machine                                                                              */
    switch(rba_BypEtk_State_st.stEcu_en)
    {
        case rba_BypDrv_Active_e:
        {
            /* change BypEtk_stEcu_en to inactive, if:                                            */
            /*  - global bypass enable label "BypEtk_stEnable_C" changed to inactive or          */
            /*  - more tasks are stimulated by Ascet than expected via configuration              */
            if( (BypEtkEnable_u32 == (uint32)rba_BypDrv_Disable_e) ||
                (rba_BypEtk_State_st.stMonitorExpected_u16 != rba_BypEtk_State_st.stMonitorState_u16)
              )
            {
                rba_BypEtk_State_st.stEcu_en = rba_BypDrv_Inactive_e;
                /* rise recovery                                                                  */
                rba_BypDrv_SWResetRequest(0xEDC);
            }
            break;
        }
        case rba_BypDrv_Waiting_e:
        {
            if( BypEtkEnable_u32 == (uint32)rba_BypDrv_Disable_e )
            {
                /* reset all bypass channel                                                       */
                rba_BypEtk_State_st.stEcu_en = rba_BypDrv_Inactive_e;
                /* bypass was not aktive, reset of the ecu is not necessary                       */
            }
            else
            {
                /* check if all the stimulated tasks have been started by Ascet (and not more or less tasks) */
                if(rba_BypEtk_State_st.stMonitorExpected_u16 == rba_BypEtk_State_st.stMonitorState_u16)
                {
                    /* Check if application software allows activation                            */
                    if(rba_Byp_stDisableActivation_u8 == (uint8)0u )
                    {
                        /* activate Bypass in ECU                                                 */
                        rba_BypEtk_State_st.stEcu_en = rba_BypDrv_Active_e;
                    }
                }
            }
            break;
        }

        case rba_BypDrv_Inactive_e: /* case BYP_ST_INACTIVE: Bypass is not active                                    */
        {
            /* start the ETK-bypass with trigger (0-->1) or if value is 2 or if value is 3 and dircetly after Reset */
            if(    ( (BypEtkEnable_u32 == (uint32)rba_BypDrv_EnableNow_e) &&                            /* Trigger 0->1 */
                     (rba_BypEtk_State_st.EnableOld_u8 == (uint8)rba_BypDrv_Disable_e  )
                   )
                || (BypEtkEnable_u32 == (uint32)rba_BypDrv_EnableAlways_e)                                /* Enable Now */
                || ( (BypEtkEnable_u32 == (uint32)rba_BypDrv_EnableAfterReset_e) &&                    /* Enable after Reset */
                     (isIni_u32 == RBA_BYPDRV_IS_INI)
                   )
              )
            {
                if(rba_Etks_IsActive() != 0uL)
                {
                    uint32 stMonitorExpected_u32;
                    uint32 ctChannel_u32;

                    stMonitorExpected_u32    = RBA_BYPETK_CHNL_RESET;
                    rba_BypEtk_State_st.stMonitorState_u16 = (uint16) RBA_BYPETK_CHNL_RESET;


                    rba_BypEtk_State_st.stMonitorExpected_u16 = (uint16) stMonitorExpected_u32;

                    /* Set Task-Delay limit */
                    for(ctChannel_u32 = 0;  ctChannel_u32 < RBA_BYPETK_NUM_CHANNELS; ctChannel_u32++)
                    {
                        rba_BypEtk_State_st.rba_BypEtk_Monitor_ast[ctChannel_u32].ctTimeOut_u8 = (uint8)RBA_BYPETK_MAX_LOST_RASTER;
                    }

                    if(stMonitorExpected_u32 != RBA_BYPETK_CHNL_RESET)
                    {
                        /* switch state to BYP_ST_WAITING because some channels are configured    */
                        rba_BypEtk_State_st.stEcu_en = rba_BypDrv_Waiting_e;
                    }
                }
            }
            break;
        }
        default:
        {
            /* This line should be never reached */
            /* ToDo:Insert DET */
            break;
        }
    }

    rba_BypEtk_State_st.EnableOld_u8 = (uint8)BypEtkEnable_u32;

    return (uint32)rba_BypEtk_State_st.stEcu_en;
}


/**
 ***************************************************************************************************
 * rba_BypEtk_Init - initialition function
 *
 * initializes variables for rba_BypEtk
 * Call measurement processes for all HBB-Raster
 *
 * \param    none
 * \retval   stEcuGlobal_u32
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_BypEtk_Init(void)
{
    uint32 stEcuGlobal_u32;

    /* Send measurements for all bypass-raster */

    rba_BypEtk_State_st.EnableOld_u8         = SchM_CData_rba_BypEtk_rba_BypEtk_Enable_C();

    /* Values are reseted here, to be sure, that they are initialized at each reset and not only at PowernReset
       Maybe this can be skipped, depending on the used section */
    rba_BypEtk_State_st.stEcu_en              = rba_BypDrv_Inactive_e;
    rba_BypEtk_State_st.stMonitorExpected_u16 = 0;
    rba_BypEtk_State_st.stMonitorState_u16    = 0;

    /* Switch ETK-statemachine from inactive to waiting, if BypEtk_stAscet_C == 2 */
    stEcuGlobal_u32 = rba_BypEtk_StateMachine(RBA_BYPDRV_IS_INI);

    return stEcuGlobal_u32;
}



/**
 ***************************************************************************************************
 * rba_BypEtkIniEnd
 *
 * Check if Stimuli-Data is available forn all HBB-Rasters
 * Function must be called at the end of the iniEnd-Task
 *
 * \param   -
 * \return stEcuGlobal_u32
 * \retval
 ***************************************************************************************************
 */
uint32 rba_BypEtkIniEnd(void)
{
    uint32 stEcuGlobal_u32;

    /* Check if new stimuli-values are available for all bypass-rasters */


    /* Switch ETK-statemachine from waiting to active, if stimuli data is available */
    stEcuGlobal_u32 = rba_BypEtk_StateMachine(RBA_BYPDRV_NO_INI);

    return stEcuGlobal_u32;
}

/* (RBA_BYPETK_DISTAB_VERSION != 17) */
#endif

/* (RBA_BYP_ETK_ENABLE != 0) */
#endif

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
