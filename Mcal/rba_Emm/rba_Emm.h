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
 * \rba_comp rba_Emm
 *  @{
 */

#ifndef RBA_EMM_H
#define RBA_EMM_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Std_Types.h"
#include "Mcu.h"
#include "rba_Emm_Ecc.h"
#include "rba_Emm_IntVolMon.h"
#include "rba_Emm_IntClockMon.h"
#include "rba_Emm_IntTempMon.h"

/* Vendor and module identification */
#define RBA_EMM_VENDOR_ID   (6)
#define RBA_EMM_MODULE_ID   (254)
#define RBA_EMM_INSTANCE_ID (35)

/* Autosar version information */
#define RBA_EMM_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_EMM_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_EMM_AR_RELEASE_REVISION_VERSION (2)

/* Module version information */
#define RBA_EMM_SW_MAJOR_VERSION (4)
#define RBA_EMM_SW_MINOR_VERSION (22)
#define RBA_EMM_SW_PATCH_VERSION (0)

/* Error Pin states */
#define RBA_EMM_ERROR_PIN_LOW               0x00000000u
#define RBA_EMM_ERROR_PIN_HIGH              0x00000001u

#define RBA_EMM_ERROR_PIN_RELEASE_KEY       0xCAFEAFFEu

#define RBA_EMM_ENABLE_PES_KEY              0xDEADD00Du
#define RBA_EMM_DISABLE_PES_KEY             0xDEADBABEu


#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/* Port defines */
#define RBA_EMM_SIUL2_MSCR_SSS_GPIO         0x00000000u      // pin configured as out
#define RBA_EMM_SIUL2_MSCR_IBE              0x00080000u      // enable input buffer
#define RBA_EMM_SIUL2_MSCR_OERC             0x20000000u      // strong drive
#define RBA_EMM_SIUL2_MSCR_ODC              0x02000000u      // push-pull
#define RBA_EMM_SIUL2_MSCR_WPUE             0x00000000u

/* Error Defines */
#define RBA_EMM_E_FCCU_STATE_ERROR             0x20u         ///< UNKNOWN state

/* FCCU Control Register (FCCU_CTRL) */
#define RBA_EMM_FCCU_CTRL_OP1               0x00000001u      // Set the FCCU into the CONFIG state [OP1]
#define RBA_EMM_FCCU_CTRL_OP2               0x00000002u      // Set the FCCU into the NORMAL state [OP2]
#define RBA_EMM_FCCU_CTRL_OP3               0x00000003u      // Read the FCCU state (see the FCCU_STAT register) [OP3]
#define RBA_EMM_FCCU_CTRL_OP4               0x00000004u      // Read the FCCU frozen status flags (see the N2AF_STATUS register) [OP4]
#define RBA_EMM_FCCU_CTRL_OP5               0x00000005u      // Read the FCCU frozen status flags (see the A2FF_STATUS register) [OP5]
#define RBA_EMM_FCCU_CTRL_OP6               0x00000006u      // Read the FCCU frozen status flags (see the N2FF_STATUS register) [OP6]
#define RBA_EMM_FCCU_CTRL_OP7               0x00000007u      // Read the FCCU frozen status flags (see the F2AF_STATUS register) [OP7]
#define RBA_EMM_FCCU_CTRL_OP8               0x00000008u      // Read the FCCU frozen status flags (see the FCCU_SCFS register) [OP8]

#define RBA_EMM_FCCU_CTRL_OP10              0x0000000Au      // Read the RF status register (see the /FCCU_RF_S register) [OP10]

#define RBA_EMM_FCCU_CTRL_OP12              0x0000000Cu      // RF status clear operation in progress (see the FCCU_RF_S register) [OP12]
#define RBA_EMM_FCCU_CTRL_OP13              0x0000000Du      // Clear the freeze status registers (see the freeze registers) [OP13]
#define RBA_EMM_FCCU_CTRL_OP14              0x0000000Eu      // CONFIG to NORMAL FCCU state (configuration timeout) in progress [OP14]
#define RBA_EMM_FCCU_CTRL_OP15              0x0000000Fu      // Clear the operation status (OPS=Idle) [OP15]

#define RBA_EMM_FCCU_CTRL_OP17              0x00000011u      // Read the ALARM timer (see the FCCU_XTMR register) [OP17]

#define RBA_EMM_FCCU_CTRL_OP19              0x00000013u      // Read the CFG timer (see the FCCU_XTMR register) [OP19]
#define RBA_EMM_FCCU_CTRL_OP20              0x00000014u      // Read the Error Pin low counter value [OP20]

#define RBA_EMM_FCCU_CTRL_OPS_PROGRESS      0x00000040u      ///< operation in progress
#define RBA_EMM_FCCU_CTRL_OPS_ABORTED       0x00000080u      ///< operation aborted
#define RBA_EMM_FCCU_CTRL_OPS_SUCCESS       0x000000C0u      ///< operation successful

/* FCCU CTRL Key Register (FCCU_CTRLK) */
#define RBA_EMM_FCCU_CTRLK_OP1              0x913756AFu      // Key for the operation OP1
#define RBA_EMM_FCCU_CTRLK_OP2              0x825A132Bu      // Key for the operation OP2

#define RBA_EMM_FCCU_RECOV_FAULT_KEY        0xAB3498FEu      // recoverable fault key

#define RBA_EMM_FCCU_CONF_UNLOCK            0x000000BCu      // key for unlock
#define RBA_EMM_FCCU_CONF_LOCK              0x00000000u      // key for unlock
#define RBA_EMM_FCCU_PERM_LOCK              0x000000FFu      // key for permanent lock

/* FCCU Configuration Register (FCCU_CFG) */
#define RBA_EMM_FCCU_CFG_SET_AFTER_RESET    0x01000000u      // write to start FCCU functioning.
#define RBA_EMM_FCCU_CFG_FOM_BI_STABLE      0x00000080u      // Fault Output Mode selection - Bi-Stable
#define RBA_EMM_FCCU_CFG_OD_BIT             0x00001000u      // Open Drain Mechanism to select between Push-pull and Open drain(OD) mode for the error indicating pin(s); 0: push-pull; 1: OD[end]

/* FCCU Status Register (FCCU_STAT) */
#define RBA_EMM_FCCU_STATE_NORMAL           0x00000000u      ///< NORMAL state
#define RBA_EMM_FCCU_STATE_CONFIG           0x00000001u      ///< RUN state
#define RBA_EMM_FCCU_STATE_ALARM            0x00000002u      ///< ALARM state
#define RBA_EMM_FCCU_STATE_FAULT            0x00000003u      ///< FAULT state
#define RBA_EMM_FCCU_STATE_FLAGS            0x00000007u

#define RBA_EMM_FCCU_ESTAT_OK               0x00000000u      ///< System is OPERATIONAL (OK)
#define RBA_EMM_FCCU_ESTAT_FAULT            0x00000008u      ///< System is in FAULT state
#define RBA_EMM_FCCU_ESTAT_FLAG             0x00000008u

#define RBA_EMM_FCCU_PHYS_ERR_PIN_LOW       0x00000000u      ///< Error Pin is at logical 0
#define RBA_EMM_FCCU_PHYS_ERR_PIN_HIGH      0x00000010u      ///< Error Pin is at logical 1
#define RBA_EMM_FCCU_PHYS_ERR_PIN_FLAGS     0x00000010u

#define RBA_EMM_FCCU_CTRL_GLITCHFIL_BY      0x80000000u      ///< glitch filter bypassed
#define RBA_EMM_FCCU_CTRL_GLITCHFIL_NOT_BY  0x00000000u      ///< glitch filter not bypassed


/*
 ***************************************************************************************************
 * Global Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Enumerations
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Structures
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/* Start MemMap for Safety APIs */
#define RBA_EMM_START_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

extern void rba_Emm_SetConfigState(void);               // switch to CONFIG state
extern void rba_Emm_ResetConfigState(void);             // switch to NORMAL state

extern Std_ReturnType rba_Emm_FakeFailureSet(uint32 failureNo_u32);

extern Std_ReturnType rba_Emm_SetGlitchBypass(boolean state_b);
extern uint32 rba_Emm_GetGlitchBypassState(void);
extern void rba_Emm_SetErrorPinStrengthAndPullUp(void);

/* Stop MemMap for Safety APIs */
#define RBA_EMM_STOP_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* *************************** */

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif
/* ************************************** */



/* ***** IFX ***** */
#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1))

/* SCU reset configuration --> SMU Reset Request Trigger Reset Configuration This bit field defines which reset is generated by a reset request trigger from SMU reset. */
#define RBA_EMM_SCU_RESET_CONF                  0x00000080u  /* An Application Reset is generated for a trigger of SMU reset */
#define RBA_EMM_SCU_LUDIS_STAT_BIT              0x00020000u  /* ludis configuration... needed for reset */
#define RBA_EMM_SCU_LUDIS_SYSCON_BIT            0x00000010u  /* ludis configuration... needed for reset */

/* SCU PES bits */
#define RBA_EMM_SCU_EMSR_POL_LOW                0x00000001u  /* Input Polarity: This bit determines the polarity of the configured Emergency Stop input. */
#define RBA_EMM_SCU_EMSR_ENON_ENA               0x00000004u  /* Enable ON: This bit enables the setting of flag EMSF by an inactive-to-active level transition of input signal. */
#define RBA_EMM_SCU_EMSFM_SET                   0x01000000u  /* This bit field sets flag EMSF via software. */
#define RBA_EMM_SCU_EMSFM_CLEAR                 0x02000000u  /* This bit field clears flag EMSF via software. */
#define RBA_EMM_SCU_SEMSFM_SET                  0x04000000u  /* This bit field sets flag SEMSF via software. */
#define RBA_EMM_SCU_SEMSFM_CLEAR                0x08000000u  /* This bit field clears flag SEMSF via software. */
#define RBA_EMM_SCU_EMSF                        0x00010000u  /* Emergency Stop Flag */
#define RBA_EMM_SCU_SEMSF                       0x00020000u  /* SMU Emergency Stop Flag  */
#define RBA_EMM_SCU_MODE                        0x00000002u  /* Mode Selection */


/* Error Defines */
#define RBA_EMM_E_CMD_START_NOT_RECV            0x0Au        ///< start command not successful send
#define RBA_EMM_E_CMD_ACTIVATE_FSP_NOT_RECV     0x0Bu        ///< activate FSP command not successful send
#define RBA_EMM_E_CMD_RELEASE_FSP_NOT_RECV      0x0Cu        ///< release FSP command not successful send
#define RBA_EMM_E_CMD_ACTIVATE_PES_NOT_RECV     0x0Du        ///< activate PES command not successful send
#define RBA_EMM_E_CMD_RT_STOP_NOT_RECV          0x0Eu        ///< RT stop command not successful send
#define RBA_EMM_E_CMD_ASCE_NOT_RECV             0x0Fu        ///< ASCE command not successful send
#define RBA_EMM_E_CMD_ALARM_NOT_RECV            0x10u        ///< alarm command not successful send
#define RBA_EMM_E_STS_CMD_FAILED                0x2Au        ///< last received command failed
#define RBA_EMM_E_STS_ASCE_FAILED               0x2Bu        ///< Alarm status bits AG<x> can not be cleared
#define RBA_EMM_E_KRST_RESET_ERROR              0x3Au        ///< kernel reset not successful
#define RBA_EMM_E_DBG_STATE_ERROR               0x20u        ///< DBG state error

#define RBA_EMM_E_UNKNOWN_ERROR                 0xFFu        ///< unknown error

/* SMU Commands (CMD) */
#define RBA_EMM_CMD_START               0x00000000u      ///< Forces the SSM to go to the RUN state from the START state.
#define RBA_EMM_CMD_ACTIVATE_FSP        0x00000001u      ///< Activates the Fault Signaling Protocol. This action is possible in any state of the SSM.
#define RBA_EMM_CMD_RELEASE_FSP         0x00000002u      ///< Turns the FSP into the inactive fault free state. In the START state, SMU_ActivateFSP() and SMU_ReleaseFSP() can be called as many times as necessary to perform self tests of every alarm source.
#define RBA_EMM_CMD_ACTIVATE_PES        0x00000003u      ///< Triggers the activation of the Port Emergency Stop (PES). The PES is also directly controlled by the SMU when entering the FAULT state.
#define RBA_EMM_CMD_RT_STOP             0x00000004u      ///< Stop the recovery Timer. Argument ARG shall be set to the recovery timer instance available in the product.
#define RBA_EMM_CMD_ASCE                0x00000005u      ///< Alarm Status Clear Enable Command. Software shall execute this command prior to clear a AG<n> alarm status bit. This command sets the ASCE bit in the SMU_STS register.
#define RBA_EMM_CMD_ALARM               0x00000006u      ///< Triggers a software based alarm. ARG specifies the alarm index according to the mapping defined in Alarm Mapping on Page 9-18. A software alarm has the same properties as an hardware alarm.

/* SMU Command ARG's */
#define RBA_EMM_CMD_ARG_SOFT_ALARM0     0x00000000u      ///< Software Alarm 0
#define RBA_EMM_CMD_ARG_SOFT_ALARM1     0x00000010u      ///< Software Alarm 1
#define RBA_EMM_CMD_ARG_SOFT_ALARM2     0x00000020u      ///< Software Alarm 2
#define RBA_EMM_CMD_ARG_SOFT_ALARM3     0x00000030u      ///< Software Alarm 3
#define RBA_EMM_CMD_ARG_SOFT_ALARM4     0x00000040u      ///< Software Alarm 4
#define RBA_EMM_CMD_ARG_SOFT_ALARM5     0x00000050u      ///< Software Alarm 5
#define RBA_EMM_CMD_ARG_SOFT_ALARM6     0x00000060u      ///< Software Alarm 6
#define RBA_EMM_CMD_ARG_SOFT_ALARM7     0x00000070u      ///< Software Alarm 7
#define RBA_EMM_CMD_ARG_SOFT_ALARM8     0x00000080u      ///< Software Alarm 8
#define RBA_EMM_CMD_ARG_SOFT_ALARM9     0x00000090u      ///< Software Alarm 9
#define RBA_EMM_CMD_ARG_SOFT_ALARM10    0x000000A0u      ///< Software Alarm 10
#define RBA_EMM_CMD_ARG_SOFT_ALARM11    0x000000B0u      ///< Software Alarm 11
#define RBA_EMM_CMD_ARG_SOFT_ALARM12    0x000000C0u      ///< Software Alarm 12
#define RBA_EMM_CMD_ARG_SOFT_ALARM13    0x000000D0u      ///< Software Alarm 13
#define RBA_EMM_CMD_ARG_SOFT_ALARM14    0x000000E0u      ///< Software Alarm 14
#define RBA_EMM_CMD_ARG_SOFT_ALARM15    0x000000F0u      ///< Software Alarm 15

/* SMU Status (STS) */
#define RBA_EMM_STS_RES_BIT             0x00000100u      ///< if this bit is 0 last received command was successful; 1 command failed
#define RBA_EMM_STS_ASCE_BIT            0x00000200u      ///< if this bit is 0 Alarm status bits AG<x> can not be cleared; 1 Alarm status bits AG<x> can be cleared
#define RBA_EMM_STS_FSP0_BIT            0x00000400u      ///< Fault Signaling Protocol 0 status
#define RBA_EMM_STS_FSP1_BIT            0x00000800u      ///< Fault Signaling Protocol 1 status

#define RBA_EMM_FSP_RESET_VALUE         0x003FFF00u      /* bi-stable; PES off;   */
#define RBA_EMM_FSP_PES_BIT             0x00000080u      /* SMU PES activation */

/* SMU Alarm Global Configuration (AGC) */
#define RBA_EMM_AGC_RESET               0x00000000u      /* reset value */
#define RBA_EMM_AGC_IGCS0_ISR0          0x00000001u      /* SMU_IGCS0 - Int Gen Conf Set 0 - Interrupt Service Routine 0 */
#define RBA_EMM_AGC_IGCS0_ISR1          0x00000002u      /* SMU_IGCS0 - Int Gen Conf Set 0 - Interrupt Service Routine 1 */
#define RBA_EMM_AGC_IGCS0_ISR2          0x00000004u      /* SMU_IGCS0 - Int Gen Conf Set 0 - Interrupt Service Routine 2 */
#define RBA_EMM_AGC_IGCS1_ISR0          0x00000010u      /* SMU_IGCS1 - Int Gen Conf Set 1 - Interrupt Service Routine 0 */
#define RBA_EMM_AGC_IGCS1_ISR1          0x00000020u      /* SMU_IGCS1 - Int Gen Conf Set 1 - Interrupt Service Routine 1 */
#define RBA_EMM_AGC_IGCS1_ISR2          0x00000040u      /* SMU_IGCS1 - Int Gen Conf Set 1 - Interrupt Service Routine 2 */
#define RBA_EMM_AGC_IGCS2_ISR0          0x00000100u      /* SMU_IGCS2 - Int Gen Conf Set 2 - Interrupt Service Routine 0 */
#define RBA_EMM_AGC_IGCS2_ISR1          0x00000200u      /* SMU_IGCS2 - Int Gen Conf Set 2 - Interrupt Service Routine 1 */
#define RBA_EMM_AGC_IGCS2_ISR2          0x00000400u      /* SMU_IGCS2 - Int Gen Conf Set 2 - Interrupt Service Routine 2 */
#define RBA_EMM_AGC_IDLE                0x00070000u      /* SMU_IDLE */
#define RBA_EMM_AGC_PES_IGCS0           0x01000000u      /* SMU_IGCS0 activates PES */
#define RBA_EMM_AGC_PES_IGCS1           0x02000000u      /* SMU_IGCS1 activates PES */
#define RBA_EMM_AGC_PES_IGCS2           0x04000000u      /* SMU_IGCS2 activates PES */
#define RBA_EMM_AGC_PES_NMI             0x08000000u      /* SMU_NMI activates PES */
#define RBA_EMM_AGC_PES_IDLE            0x10000000u      /* SMU_IDLE activates PES */
#define RBA_EMM_AGC_ENA_FAULT_TO_RUN    0x20000000u      /* Enable FAULT to RUN State Transition */

/* SMU Key Register */
#define RBA_EMM_KEYS_CFGLCK             0x000000BCu      /* Configuration Lock. The SMU configuration is only possible if this field is set to 0xBC. */
#define RBA_EMM_KEYS_PERLCK             0x0000FF00u      /* Permanent Lock. If this field is set to 0xFF, no further configuration of the SMU is possible. */

/* SMU Debug Register (DGB). This register enables to observe some internal states of the SMU hardware. */
#define RBA_EMM_DBG_SSM_START           0x00000000u      ///< START state
#define RBA_EMM_DBG_SSM_RUN             0x00000001u      ///< RUN state
#define RBA_EMM_DBG_SSM_FAULT           0x00000002u      ///< FAULT state
#define RBA_EMM_DBG_SSM_BITS            0x00000003u

/* SMU Recovery Timer Duration Configuration. This register controls the timing duration of the recovery timer. */
#define RBA_EMM_RTC_RT0E_ENABLE         0x00000001u      /* RT0 Enable Bit */
#define RBA_EMM_RTC_RT1E_ENABLE         0x00000002u      /* RT1 Enable Bit */
#define RBA_EMM_RTC_RTE_DISABLE         0x00000000u      /* RT0 + RT1 Disable */

/* SMU Port Control (PCTL) */
#define RBA_EMM_PCTL_HWDIR              0x00000001u      /* Port Direction. This bit directly controls the value of the FSP_DIR output signal. */
#define RBA_EMM_PCTL_HWEN               0x00000002u      /* Port Enable. This bit directly controls the value of the FSP_EN output signal. When set to 1 the port
                                                         * output is directly driven by SMU (FSP[1:0]). */
#define RBA_EMM_PCTL_PCS                0x00000080u      /* PAD Configuration Select This bit directly controls the multiplexor that selects the signals driving
                                                         * the PAD configuration to which the FSP connects. The PAD configuration is controlled by the SMU*/
#define RBA_EMM_PCTL_LATCH_BITS         0x00000083u

/* SMU Reset Register (KRST) */
#define RBA_EMM_KRST_RESET_VALUE        0x00000001u      /* SMU kernel reset value */
#define RBA_EMM_KRST_RESET_STATUS       0x00000002u      /* SMU kernel reset status bit */

/* Access Enable defines */
#define RBA_EMM_ACCEN_CPU0_DMI_NONSAFE  0x00000001u      /* CPU0 DMI.NonSafe TAG ID */
#define RBA_EMM_ACCEN_CPU0_DMI_SAFE     0x00000002u      /* CPU0 DMI.Safe TAG ID */
#define RBA_EMM_ACCEN_CPU1_DMI_NONSAFE  0x00000004u      /* CPU1 DMI.NonSafe TAG ID */
#define RBA_EMM_ACCEN_CPU1_DMI_SAFE     0x00000008u      /* CPU1 DMI.Safe TAG ID */
#define RBA_EMM_ACCEN_CPU2_DMI_NONSAFE  0x00000010u      /* CPU2 DMI.NonSafe TAG ID */
#define RBA_EMM_ACCEN_CPU2_DMI_SAFE     0x00000020u      /* CPU2 DMI.Safe TAG ID */
#define RBA_EMM_ACCEN_DMA_RES_PART0     0x00000040u      /* DMA DMA Resource Partition 0 */
#define RBA_EMM_ACCEN_DMA_RES_PART1     0x00000080u      /* DMA DMA Resource Partition 1 */
#define RBA_EMM_ACCEN_DMA_RES_PART2     0x00000100u      /* DMA DMA Resource Partition 2 */
#define RBA_EMM_ACCEN_DMA_RES_PART3     0x00000200u      /* DMA DMA Resource Partition 3 */
#define RBA_EMM_ACCEN_DMA_CERBERUS      0x00000400u      /* DMA Cerberus */
#define RBA_EMM_ACCEN_HSSL              0x00000800u      /* HSSL High Speed Serial Link */
#define RBA_EMM_ACCEN_ETHERNET          0x00001000u      /* Ethernet */
#define RBA_EMM_ACCEN_HSM               0x00002000u      /* HSM HSMCMI, HSMRMI */
#define RBA_EMM_ACCEN_CPU0_PMI          0x00010000u      /* CPU0 PMI */
#define RBA_EMM_ACCEN_CPU1_PMI          0x00020000u      /* CPU1 PMI */
#define RBA_EMM_ACCEN_CPU2_PMI          0x00040000u      /* CPU2 PMI */
#define RBA_EMM_ACCEN_DAM               0x01000000u      /* DAM */

#define RBA_EMM_ACCEN_IOC32             0x0u         // greater than 32bit value (bit 56) ... tbd? --> not implemented from IFX
#define RBA_EMM_ACCEN_CIF               0x0u         // greater than 32bit value (bit 57) ... tbd? --> not implemented from IFX
#define RBA_EMM_ACCEN_LMU               0x0u         // greater than 32bit value (bit 48) ... tbd? --> not implemented from IFX

// sort...
#define RBA_EMM_ACCEN_CPU0              0x00010003u      ///< access enable CPU0
#define RBA_EMM_ACCEN_CPU1              0x0002000Cu      ///< access enable CPU1
#define RBA_EMM_ACCEN_CPU2              0x00040030u      ///< access enable CPU2
#define RBA_EMM_ACCEN_DMA               0x000007C0u      ///< access enable DMA
#define RBA_EMM_ACCEN_NO_ACCESS         0x00000000u      ///< no access to the SMU


/* Error Pin states */
#define RBA_EMM_ERROR_PIN_LOW           0x00000000u     ///< Error Pin is at logical 0
#define RBA_EMM_ERROR_PIN_HIGH          0x00000001u     ///< Error Pin is at logical 1

/* SMU PES status */
#define RBA_EMM_NO_PES                  0x00000000u      // no error pin with PES activation
#define RBA_EMM_SMU_PES                 0x00000001u      // error pin with PES activation from SMU
#define RBA_EMM_PES_FROM_OUTSIDE        0x00000002u      // error pin with PES activation from outside (for example WDA)

/*
 ***************************************************************************************************
 * Structures
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Enumerations
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
/* Start MemMap for Safety APIs */
#define RBA_EMM_START_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

/* prototypes for IFX */
extern Std_ReturnType rba_Emm_IfxSoftwareAlarm(uint32 value_u32);          // can be used to create a software alarm

extern Std_ReturnType rba_Emm_SwitchStartToRunState(void);

extern void rba_Emm_AccEnConfiguration(uint32 value_u32);

/* Stop MemMap for Safety APIs */
#define RBA_EMM_STOP_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* *************************** */

/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */

//#define RBA_EMM_START_SEC_DEFAULT_RAM1_CLEARED_UNSPECIFIED
//#include "rba_Emm_MemMap.h"

/**
 *
 * \struct  rba_Emm_ErrorStatusFlags_tst
 *
 * \brief   Data structure of the different failure status flags.
 *
**/
typedef struct
{
#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1))
    uint32 almGrpStatus0_u32;      ///< alarm group 0
    uint32 almGrpStatus1_u32;      ///< alarm group 1
    uint32 almGrpStatus2_u32;      ///< alarm group 2
    uint32 almGrpStatus3_u32;      ///< alarm group 3
    uint32 almGrpStatus4_u32;      ///< alarm group 4
    uint32 almGrpStatus5_u32;      ///< alarm group 5
    uint32 almGrpStatus6_u32;      ///< alarm group 6

    uint32 almGrpDebug0_u32;       ///< alarm debug group 0
    uint32 almGrpDebug1_u32;       ///< alarm debug group 1
    uint32 almGrpDebug2_u32;       ///< alarm debug group 2
    uint32 almGrpDebug3_u32;       ///< alarm debug group 3
    uint32 almGrpDebug4_u32;       ///< alarm debug group 4
    uint32 almGrpDebug5_u32;       ///< alarm debug group 5
    uint32 almGrpDebug6_u32;       ///< alarm debug group 6

/* ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)) */
#endif
/* **************************************** */

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

    uint32 rfStatus0_u32;      ///< error group 0
    uint32 rfStatus1_u32;      ///< error group 1
    uint32 rfStatus2_u32;      ///< error group 2
    uint32 rfStatus3_u32;      ///< error group 3

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif
/* ************************************** */

} rba_Emm_ErrorStatusFlags_tst;

/*
 ***************************************************************************************************
 * Prototypes for IFX and JDP
 ***************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

extern void rba_Emm_Init(void);

/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

/* Start MemMap for Safety APIs */
#define RBA_EMM_START_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

extern Std_ReturnType rba_Emm_ConfigurationLock(boolean state_b);// lock or unlock the configuration register
extern Std_ReturnType rba_Emm_PermanentLock(void);          // obsolate --> should not used
extern Std_ReturnType rba_Emm_ErrorFlagsClearAll(void);// clears all error flags in the status register if possible
extern Std_ReturnType rba_Emm_ErrorFlagsClear(uint32 regIndex_u32, uint32 regValue_u32);// clears specific bits

extern Std_ReturnType rba_Emm_ErrorPinRelease(uint32 value_u32);
extern void rba_Emm_ErrorPinActivate(void);

extern Std_ReturnType rba_Emm_TriggerSoftwareAlarmReset(void);
#define rba_Emm_ResetSoftwareAlarm rba_Emm_TriggerSoftwareAlarmReset        // for compatibility

extern rba_Emm_ErrorStatusFlags_tst rba_Emm_ReadErrorStatusFlags(void);// reads the current error flags
extern uint8 rba_Emm_GetEmmState(void);// reads the current state of the EMM
extern uint8 rba_Emm_GetErrorPinState(void);// reads the current state of the error pin (physical high = 1 and low = 0)

extern void rba_Emm_EnablePES(uint32 key_u32);
extern void rba_Emm_DisablePES(uint32 key_u32);

extern void rba_Emm_CreateLockStepFault(void);

extern void rba_Emm_DebugConfiguration(void);

extern Std_ReturnType rba_Emm_CheckForTrimmedDevice(void);

/* Stop MemMap for Safety APIs */
#define RBA_EMM_STOP_SEC_API_CODE
#include "rba_Emm_MemMap.h"
/* *************************** */

/* RBA_EMM_H */
#endif
/* ********* */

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

