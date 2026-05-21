/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "Wdg_Ifx.h"

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_WDGIFX_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include RBA_WDGIFX_MEMMAP_H

#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
Wdg_ConfigType  const WdgSettingsConfig_4Cyl =
{
    &Wdg_6_IfxUc1Cpu0_ConfigSet_4Cyl,/* Cfg */
    &Wdg_6_IfxUc1Cpu1_ConfigSet_4Cyl,/* Cfg */
    &Wdg_6_IfxUc1Cpu2_ConfigSet_4Cyl,/* Cfg */
    &Wdg_6_IfxUc1Safety_ConfigSet_4Cyl/* Cfg */
};


#endif

#define  RBA_WDGIFX_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include RBA_WDGIFX_MEMMAP_H

#define  RBA_WDGIFX_START_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H
/*!
 **************************************************************************************************************
 * \brief shall turnoff the core specific timer which is on active currently
 *
 * \param[in]: None
 *
 * \retval None
 **************************************************************************************************************
 */
void rba_Wdg_TurnOffWdt(void)
{
    rba_WdgIfx_TurnOffWdt();
}

/*!
 **************************************************************************************************************
 * \brief Shall update in global variable of Indicate shutdown which will be considered on changing the timer value
 *        within the hardware register directly
 * \param[in]: None
 *
 * \retval None
 **************************************************************************************************************
 */
void rba_Wdg_IndicateShutdown(void)
{
    rba_WdgIfx_IndicateShutdown();
}

/*!
 **************************************************************************************************************
 * \brief Shall set the timeout value in hardware register to the value passed through the function
 *
 * \param[in]: None
 *
 * \retval None
 **************************************************************************************************************
 */
void rba_Wdg_SetHwTimeOut(uint16 timeout)
{
	uint32 xCoreID_u32;
    #if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    /* Fetch the core id of the calling process */
    xCoreID_u32 = rba_BswSrv_GetPhysCore();
	switch(xCoreID_u32)
    {
        case CPU0:
        {
            /* Disable CPU0 and Safety watchdog */
			Wdg_6_IfxUc1Cpu0_SetTriggerCondition(timeout);
            Wdg_6_IfxUc1Safety_SetTriggerCondition(timeout);
			rba_WdgIfx_CPU0SetHwTimeout();
			rba_WdgIfx_SafetySetHwTimeout();
            break;
        }

        case CPU1:
        {
            /* Disable CPU1 and watchdog */
            Wdg_6_IfxUc1Cpu1_SetTriggerCondition(timeout);
			rba_WdgIfx_CPU1SetHwTimeout();
            break;
        }
#if(MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
        case CPU2:
        {
            /* Disable CPU2 and watchdog */
            Wdg_6_IfxUc1Cpu2_SetTriggerCondition(timeout);
			rba_WdgIfx_CPU2SetHwTimeout();
            break;
        }
#endif
        default:
        {
            break;
        }
    }
    #elif(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* Fetch the core id of the calling process */
    xCoreID_u32 = rba_BswSrv_GetPhysCore();
	switch(xCoreID_u32)
    {
        case 0UL:
        {
            /* Disable CPU0 and Safety watchdog */
			Wdg_6_JdpUc1Cpu0_SetTriggerCondition(timeout);
			rba_WdgJdp_CPU0SetHwTimeout();
            break;
        }

        case 1UL:
        {
            /* Disable CPU1 and watchdog */
			Wdg_6_JdpUc1Cpu1_SetTriggerCondition(timeout);
			rba_WdgJdp_CPU1SetHwTimeout();
            break;
        }

        case 2UL:
        {
            /* Disable CPU2 and watchdog */
			Wdg_6_JdpUc1Cpu2_SetTriggerCondition(timeout);
			rba_WdgJdp_CPU2SetHwTimeout();
            break;
        }
        default:
        {
            break;
        }
    }
    #endif
}

/*!
 **************************************************************************************************************
 * \brief shall Service the specific timer which is on active currently
 *
 * \param[in]: None
 *
 * \retval None
 **************************************************************************************************************
 */
void rba_Wdg_ServiceWDT(void)
{
    rba_WdgIfx_ServiceWDT();
}

/*!
 **************************************************************************************************************
 * \brief shall Service the specific timer which is on active currently
 *
 * \param[in]: None
 *
 * \retval None
 **************************************************************************************************************
 */
void rba_Wdg_PeriodicService(void)
{
    uint32 xCoreID_u32;
    /* Fetch the core id of the calling process */
    xCoreID_u32 = rba_BswSrv_GetPhysCore();
	/* initialize the pointers based on the core to which the WDT belong */
    switch(xCoreID_u32)
    {
        case CPU0:
        {
            Wdg_6_IfxUc1Cpu0NonIsr();
			Wdg_6_IfxUc1SafetyNonIsr();
            break;
        }

        case CPU1:
        {
            Wdg_6_IfxUc1Cpu1NonIsr();
            break;
        }
#if(MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
        case CPU2:
        {
            Wdg_6_IfxUc1Cpu2NonIsr();
            break;
        }
#endif
        default:
        {
            break;
        }
    }
}

/*!
 **************************************************************************************************************
 * \brief shall call the core specific init functions with correct pointer with respect to the current CPU core
 *
 * \param[in]: None
 *
 * \retval None
 **************************************************************************************************************
 */

#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

void Wdg_Init(const Wdg_ConfigType* config )
{
    #if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)
    switch( rba_BswSrv_GetPhysCore() )
    {
        case CPU0:  Wdg_6_IfxUc1Cpu0_Init( config->Wdg_6_IfxUc1Cpu0_CfgPtr);
                 Wdg_6_IfxUc1Safety_Init(config->Wdg_6_IfxUc1Safety_CfgPtr);
        break;
        case CPU1:  Wdg_6_IfxUc1Cpu1_Init( config->Wdg_6_IfxUc1Cpu1_CfgPtr);
        break;
        default:
        break;

    }
    #endif

    #if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL)
    switch( rba_BswSrv_GetPhysCore() )
    {
        case CPU0:  Wdg_6_IfxUc1Cpu0_Init( config->Wdg_6_IfxUc1Cpu0_CfgPtr);
                 Wdg_6_IfxUc1Safety_Init(config->Wdg_6_IfxUc1Safety_CfgPtr);
        break;
        case CPU1:  Wdg_6_IfxUc1Cpu1_Init( config->Wdg_6_IfxUc1Cpu1_CfgPtr);
        break;
        case CPU2:  Wdg_6_IfxUc1Cpu2_Init( config->Wdg_6_IfxUc1Cpu2_CfgPtr);
        break;
        default:
        break;

    }
    #endif

    #if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    switch( rba_BswSrv_GetPhysCore() )
    {
        case CPU0:  Wdg_6_IfxUc1Cpu0_Init( config->Wdg_6_IfxUc1Cpu0_CfgPtr);
                 Wdg_6_IfxUc1Safety_Init(config->Wdg_6_IfxUc1Safety_CfgPtr);
        break;
        case CPU1:  Wdg_6_IfxUc1Cpu1_Init( config->Wdg_6_IfxUc1Cpu1_CfgPtr);
        break;
        case CPU2:  Wdg_6_IfxUc1Cpu2_Init( config->Wdg_6_IfxUc1Cpu2_CfgPtr);
        break;
        default:
        break;

    }
    #endif
}

#define  RBA_WDGIFX_STOP_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
