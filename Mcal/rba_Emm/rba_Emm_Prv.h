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

/*
 * rba_Emm_Prv.h
 *
 *  Created on: Oct 25, 2012
 *      Author: SBA1FE
 */

/*!
 * \rba_comp rba_Emm
 *  @{
 */

#ifndef RBA_EMM_PRV_H
#define RBA_EMM_PRV_H

#include "Mcu.h"

#define RBA_EMM_PUSHPULL        0x00000000u
#define RBA_EMM_OPENDRAIN       0x00000001u

/* structure for rba_Emm data in fix-ram */
typedef struct
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    /* SMU status register values */
    uint32 smuRegisterAg0_u32;
    uint32 smuRegisterAg1_u32;
    uint32 smuRegisterAg2_u32;
    uint32 smuRegisterAg3_u32;
    uint32 smuRegisterAg4_u32;
    uint32 smuRegisterAg5_u32;
    uint32 smuRegisterAg6_u32;

    /* complement for FCCU status register values */
    uint32 smuRegisterAg0comp_u32;
    uint32 smuRegisterAg1comp_u32;
    uint32 smuRegisterAg2comp_u32;
    uint32 smuRegisterAg3comp_u32;
    uint32 smuRegisterAg4comp_u32;
    uint32 smuRegisterAg5comp_u32;
    uint32 smuRegisterAg6comp_u32;

    /* ECC uncorrectable address rescue */
    uint32 unCorrCoreEtrrValue_u32;
    uint16 mbistId_u16;
    uint8 eccValidFlag_u8;
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* FCCU status register values */
    uint32 fccuRegisterS0_u32;
    uint32 fccuRegisterS1_u32;
    uint32 fccuRegisterS2_u32;
    uint32 fccuRegisterS3_u32;

    /* complement for FCCU status register values */
    uint32 fccuRegisterS0comp_u32;
    uint32 fccuRegisterS1comp_u32;
    uint32 fccuRegisterS2comp_u32;
    uint32 fccuRegisterS3comp_u32;

    /* ECC uncorrectable address rescue */
    uint32 unCorrCoreAddressValue_u32;      // core
    uint32 eccUnCorrCoreStatusValue_u32;
    uint32 unCorrPeriphAddressValue_u32;    // periph
    uint32 eccUnCorrPeriphStatusValue_u32;
    uint32 unCorrFlashAddressValue_u32;     // flash
    uint32 eccUnCorrFlashStatusValue_u32;
#endif

    uint16 rba_Emm_BootCtrlVersion_u16;
}rba_Emm_Data_tst;
/* ************************************* */

#if ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1))

/*
 ***************************************************************************************************
 * Enumerations
 ***************************************************************************************************
 */

/**
 *
 * \enum    rba_Emm_Fccu_Ctrl_State_Id_ten
 *
 * \brief   Values that represent the state of the FCCU CTRL command.
**/
typedef enum
{
    RBA_EMM_FCCU_CTRL_OPS_PROGRESS_E = RBA_EMM_FCCU_CTRL_OPS_PROGRESS,      ///< operation in progress
    RBA_EMM_FCCU_CTRL_OPS_ABORTED_E = RBA_EMM_FCCU_CTRL_OPS_ABORTED,        ///< operation aborted
    RBA_EMM_FCCU_CTRL_OPS_SUCCESS_E = RBA_EMM_FCCU_CTRL_OPS_SUCCESS         ///< operation successful
} rba_Emm_FccuCtrlStateId_ten;

/**
 *
 * \enum    rba_Emm_FCCU_State_Id_ten
 *
 * \brief   Values that represent the states of the FCCU.
**/
typedef enum
{
    RBA_EMM_FCCU_STATE_NORMAL_E = RBA_EMM_FCCU_STATE_NORMAL,        ///< NORMAL state
    RBA_EMM_FCCU_STATE_CONFIG_E = RBA_EMM_FCCU_STATE_CONFIG,        ///< RUN state
    RBA_EMM_FCCU_STATE_ALARM_E = RBA_EMM_FCCU_STATE_ALARM,          ///< ALARM state
    RBA_EMM_FCCU_STATE_FAULT_E = RBA_EMM_FCCU_STATE_FAULT,          ///< FAULT state
    RBA_EMM_E_FCCU_STATE_ERROR_E = RBA_EMM_E_FCCU_STATE_ERROR       ///< UNKNOWN state
} rba_Emm_FccuStateId_ten;

/**
 *
 * \enum    rba_Emm_Error_Pin_State_Id_ten
 *
 * \brief   Values that represent the state of the FCCU ErrorPin.
**/
typedef enum
{
    RBA_EMM_ERROR_PIN_LOW_E = RBA_EMM_ERROR_PIN_LOW,                ///< Error Pin is at logical 0
    RBA_EMM_ERROR_PIN_HIGH_E = RBA_EMM_ERROR_PIN_HIGH               ///< Error Pin is at logical 1
} rba_Emm_ErrorPinStateId_ten;

/*
 ***************************************************************************************************
 * Structures
 ***************************************************************************************************
 */

/**
 *
 * \struct  rba_Emm_States_Id_tst
 *
 * \brief   Data structure of different FCCU states.
 *
**/
typedef struct
{
    rba_Emm_FccuStateId_ten rba_Emm_FccuStateId_en;             ///< FCCU state Enum
    rba_Emm_ErrorPinStateId_ten rba_Emm_ErrorPinStateId_en;   ///< FCCU ErrorPin state Enum
} rba_Emm_StatesId_tst;

/**
 *
 * \struct  rba_Emm_ErrorReactionCfg_tst
 *
 * \brief   Data structure for a FCCU configurtion.
 *
**/
typedef struct
{
    uint32 fccuGrpIndex_u32;
    uint32 fccuBitPosition_u32;
    uint32 fccuNmiCfg_u32;
    uint32 fccuResetCfg_u32;
    uint32 fccuIrqCfg_u32;
    uint32 fccuNoReactionCfg_u32;
    uint32 fccuErrorPinCfg_u32;
} rba_Emm_ErrorReactionCfg_tst;


/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

void rba_Emm_SetBitValues(const rba_Emm_ErrorReactionCfg_tst *const values_cpcst);
void rba_Emm_SetFccuConfiguration(void);
void rba_Emm_LatchErrorPinConf(uint8 mode_u8);
void rba_Emm_SetPesEnConfiguration(void);
void rba_Emm_RefreshAllStatusRegister(void);
rba_Emm_Data_tst* rba_Emm_GetFixRamDataPointer(void);

/* Start MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)) */
#endif
/* **************************************** */

#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1))

/*
 ***************************************************************************************************
 * Enumerations
 ***************************************************************************************************
 */

/**
 *
 * \enum    rba_Emm_Cmd_Id_ten
 *
 * \brief   Values that represent the different commands for the SMU CMD register.
**/
typedef enum
{
    RBA_EMM_CMD_START_E = RBA_EMM_CMD_START,                    ///< Forces the SSM to go to the RUN state from the START state.
    RBA_EMM_CMD_ACTIVATE_FSP_E = RBA_EMM_CMD_ACTIVATE_FSP,      ///< Activates the Fault Signaling Protocol. This action is possible in any state of the SSM.
    RBA_EMM_CMD_RELEASE_FSP_E = RBA_EMM_CMD_RELEASE_FSP,        ///< Turns the FSP into the inactive fault free state. In the START state, SMU_ActivateFSP() and SMU_ReleaseFSP() can be called as many times
                                                                ///< as necessary to perform self tests of every alarm source.
    RBA_EMM_CMD_ACTIVATE_PES_E = RBA_EMM_CMD_ACTIVATE_PES,      ///< Triggers the activation of the Port Emergency Stop (PES). The PES is also directly controlled by the SMU when entering the FAULT state.
    RBA_EMM_CMD_RT_STOP_E = RBA_EMM_CMD_RT_STOP,                ///< Stop the recovery Timer. Argument ARG shall be set to the recovery timer instance available in the product.
    RBA_EMM_CMD_ASCE_E = RBA_EMM_CMD_ASCE,                      ///< Alarm Status Clear Enable Command. Software shall execute this command prior to clear a AG<n> alarm status bit. This command sets the ASCE bit in the SMU_STS register.
    RBA_EMM_CMD_ALARM_E = RBA_EMM_CMD_ALARM                     ///< Triggers a software based alarm. ARG specifies the alarm index according to the mapping defined in Alarm Mapping on Page 9-18.
                                                                ///< A software alarm has the same properties as an hardware alarm.
} rba_Emm_CmdId_ten;

/**
 *
 * \enum    rba_Emm_Cmd_Arg_Soft_Alarm_Id_ten
 *
 * \brief   Values that represent the different software alarm commands.
**/
typedef enum
{
    RBA_EMM_CMD_ARG_SOFT_ALARM0_E = RBA_EMM_CMD_ARG_SOFT_ALARM0,        ///< Software Alarm 0
    RBA_EMM_CMD_ARG_SOFT_ALARM1_E = RBA_EMM_CMD_ARG_SOFT_ALARM1,        ///< Software Alarm 1
    RBA_EMM_CMD_ARG_SOFT_ALARM2_E = RBA_EMM_CMD_ARG_SOFT_ALARM2,        ///< Software Alarm 2
    RBA_EMM_CMD_ARG_SOFT_ALARM3_E = RBA_EMM_CMD_ARG_SOFT_ALARM3,        ///< Software Alarm 3
    RBA_EMM_CMD_ARG_SOFT_ALARM4_E = RBA_EMM_CMD_ARG_SOFT_ALARM4,        ///< Software Alarm 4
    RBA_EMM_CMD_ARG_SOFT_ALARM5_E = RBA_EMM_CMD_ARG_SOFT_ALARM5,        ///< Software Alarm 5
    RBA_EMM_CMD_ARG_SOFT_ALARM6_E = RBA_EMM_CMD_ARG_SOFT_ALARM6,        ///< Software Alarm 6
    RBA_EMM_CMD_ARG_SOFT_ALARM7_E = RBA_EMM_CMD_ARG_SOFT_ALARM7,        ///< Software Alarm 7
    RBA_EMM_CMD_ARG_SOFT_ALARM8_E = RBA_EMM_CMD_ARG_SOFT_ALARM8,        ///< Software Alarm 8
    RBA_EMM_CMD_ARG_SOFT_ALARM9_E = RBA_EMM_CMD_ARG_SOFT_ALARM9,        ///< Software Alarm 9
    RBA_EMM_CMD_ARG_SOFT_ALARM10_E = RBA_EMM_CMD_ARG_SOFT_ALARM10,      ///< Software Alarm 10
    RBA_EMM_CMD_ARG_SOFT_ALARM11_E = RBA_EMM_CMD_ARG_SOFT_ALARM11,      ///< Software Alarm 11
    RBA_EMM_CMD_ARG_SOFT_ALARM12_E = RBA_EMM_CMD_ARG_SOFT_ALARM12,      ///< Software Alarm 12
    RBA_EMM_CMD_ARG_SOFT_ALARM13_E = RBA_EMM_CMD_ARG_SOFT_ALARM13,      ///< Software Alarm 13
    RBA_EMM_CMD_ARG_SOFT_ALARM14_E = RBA_EMM_CMD_ARG_SOFT_ALARM14,      ///< Software Alarm 14
    RBA_EMM_CMD_ARG_SOFT_ALARM15_E = RBA_EMM_CMD_ARG_SOFT_ALARM15       ///< Software Alarm 15
} rba_Emm_CmdArgSoftAlarmId_ten;


typedef enum
{
    RBA_EMM_AGC_RESET_E = RBA_EMM_AGC_RESET,
    RBA_EMM_AGC_IGCS0_ISR0_E = RBA_EMM_AGC_IGCS0_ISR0,
    RBA_EMM_AGC_IGCS0_ISR1_E = RBA_EMM_AGC_IGCS0_ISR1,
    RBA_EMM_AGC_IGCS0_ISR2_E = RBA_EMM_AGC_IGCS0_ISR2,
    RBA_EMM_AGC_IGCS1_ISR0_E = RBA_EMM_AGC_IGCS1_ISR0,
    RBA_EMM_AGC_IGCS1_ISR1_E = RBA_EMM_AGC_IGCS1_ISR1,
    RBA_EMM_AGC_IGCS1_ISR2_E = RBA_EMM_AGC_IGCS1_ISR2,
    RBA_EMM_AGC_IGCS2_ISR0_E = RBA_EMM_AGC_IGCS2_ISR0,
    RBA_EMM_AGC_IGCS2_ISR1_E = RBA_EMM_AGC_IGCS2_ISR1,
    RBA_EMM_AGC_IGCS2_ISR2_E = RBA_EMM_AGC_IGCS2_ISR2,
    RBA_EMM_AGC_IDLE_E = RBA_EMM_AGC_IDLE,
    RBA_EMM_AGC_PES_IGCS0_E = RBA_EMM_AGC_PES_IGCS0,
    RBA_EMM_AGC_PES_IGCS1_E = RBA_EMM_AGC_PES_IGCS1,
    RBA_EMM_AGC_PES_IGCS2_E = RBA_EMM_AGC_PES_IGCS2,
    RBA_EMM_AGC_PES_NMI_E = RBA_EMM_AGC_PES_NMI,
    RBA_EMM_AGC_PES_IDLE_E = RBA_EMM_AGC_PES_IDLE,
    RBA_EMM_AGC_ENA_FAULT_TO_RUN_E = RBA_EMM_AGC_ENA_FAULT_TO_RUN
} rba_Emm_AgcId_ten;

/**
 *
 * \enum    rba_Emm_DGB_State_Id_ten
 *
 * \brief   Values that represent states of the SMU.
**/
typedef enum
{
    RBA_EMM_DBG_SSM_START_E = RBA_EMM_DBG_SSM_START,            ///< START state
    RBA_EMM_DBG_SSM_RUN_E = RBA_EMM_DBG_SSM_RUN,                ///< RUN state
    RBA_EMM_DBG_SSM_FAULT_E = RBA_EMM_DBG_SSM_FAULT,            ///< FAULT state
    RBA_EMM_E_DBG_STATE_ERROR_E = RBA_EMM_E_DBG_STATE_ERROR     ///< UNKNOWN state
} rba_Emm_DbgStateId_ten;

/**
 *
 * \enum    rba_Emm_Error_Pin_State_Id_ten
 *
 * \brief   Values that represent states of the SMU Error Pin.
**/
typedef enum
{
    RBA_EMM_ERROR_PIN_LOW_E = RBA_EMM_ERROR_PIN_LOW,                ///< Error Pin is at logical 0
    RBA_EMM_ERROR_PIN_HIGH_E = RBA_EMM_ERROR_PIN_HIGH               ///< Error Pin is at logical 1
} rba_Emm_ErrorPinStateId_ten;


typedef enum
{
    RBA_EMM_ACCEN_CPU0_E = RBA_EMM_ACCEN_CPU0,      ///< access enable CPU0
    RBA_EMM_ACCEN_CPU1_E = RBA_EMM_ACCEN_CPU1,      ///< access enable CPU1
    RBA_EMM_ACCEN_CPU2_E = RBA_EMM_ACCEN_CPU2,      ///< access enable CPU2
    RBA_EMM_ACCEN_DMA_E = RBA_EMM_ACCEN_DMA         ///< access enable DMA
} rba_Emm_AccenId_ten;

/*
 ***************************************************************************************************
 * Structures
 ***************************************************************************************************
 */
typedef struct
{
    rba_Emm_DbgStateId_ten rba_Emm_DbgStateId_en;
    rba_Emm_ErrorPinStateId_ten rba_Emm_ErrorPinStateId_en;
} rba_Emm_StatesId_tst;

typedef struct
{
    uint32 almGrpIndex_u32;
    uint32 almGrpBitPosition_u32;
    uint32 almGrpCf0_u32;
    uint32 almGrpCf1_u32;
    uint32 almGrpCf2_u32;
    uint32 almGrpErrorPin_u32;
} rba_Emm_ErrorReactionCfg_tst; //rba_Emm_AlmGrpConfig_tst;

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

Std_ReturnType rba_Emm_CmdWrite(uint32 cmd_u32);
void rba_Emm_SetBitValues(const rba_Emm_ErrorReactionCfg_tst *const values_cpcst);
void rba_Emm_SetSmuConfiguration(void);
void rba_Emm_EnableIGCSx(uint32 IGCSx_u32);
void rba_Emm_LatchErrorPinConf(uint8 mode_u8);

Std_ReturnType rba_Emm_ActivatePES(void);
Std_ReturnType rba_Emm_PinsReleasePES(void);
void rba_Emm_PinsSoftReleasePES(void);
uint32 rba_Emm_GetStatusPES(void);

rba_Emm_Data_tst* rba_Emm_GetFixRamDataPointer(void);

void rba_Emm_SetPesEnConfiguration(void);
void rba_Emm_SetAccEnConfiguration(void);

/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */


/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */

/* RBA_EMM_PRV_H */
#endif
/* ************* */

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/

