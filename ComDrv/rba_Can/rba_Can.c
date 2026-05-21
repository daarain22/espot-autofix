/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_Can$
* $Class_____:C$
* $Name______:rba_Can$
* $Variant___:AR40_TC27XX.18.0.1$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/* Can Driver header file */
#include "Can.h"
#include "rba_Can.h"
#include "rba_Can_Prv.h"
#include "Dem.h"
#if (CAN_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "rba_Can_Cfg_Time.h"
#include "Mcu_Rb.h"
#include "rba_Can_Cfg_SchM.h"

/*Enum for rba_Can DET calls*/
#if (CAN_DEV_ERROR_DETECT == STD_ON)
typedef enum
{
    RBA_CAN_E_TRANSITION = 6,
    RBA_CAN_E_PARAM_DLC  = 3
} rba_Can_FunctionDetType_ten;
#endif

/*
 **************************************************************************************************
 * Defines
 **************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

/* Store the CanIf Tx Pdus to be passed via CanIf_TxConfirmation() */
/* This variable is placed under Small RAM since this will be used in main function or in ISR's */
VAR(PduIdType,CAN_VAR) rba_Can_TxpduID_uo[CAN_MAX_TX_HANDLES];

#define RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

/* CAN Node Status */
/* These variables are placed under Default RAM since fast accessing is not required */
VAR(rba_Can_StatusType_tst,CANDRV_VAR)  rba_Can_Status_ast[CAN_MAX_NODES] ;

#if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
/*Counter variables for debugging purpose*/
VAR(rba_Can_Debug_Counters_tst,CANDRV_VAR) rba_Can_Debug_Variables_st;
#endif

#define RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_8
#include "rba_Can_MemMap.h"

/* CAN Message Status */
/* These variables are placed under Small RAM since this will be used in main function or in ISR's */
VAR(uint8,CAN_VAR) Can_MsgStatus_MP[CAN_MAX_HANDLES];

/* Buffer alloted to Message by CAN Driver */
VAR(uint8,CAN_VAR) rba_Can_MsgBuffer_au8[CAN_MAX_HANDLES];

/*variables to hold the bitoffset value for MSPND register used in Tx_ISR and Rx_ISR proccessing for MCAN*/
static VAR(uint8, CAN_VAR) rba_Can_Tx_Handle_Mspnd_u8;

#ifdef RBA_CAN_MCANR
/*variables to hold the bitoffset value for MSPND register used in Tx_ISR and Rx_ISR proccessing for MCANR*/
static VAR(uint8, CAN_VAR) rba_MCanr_Tx_Handle_Mspnd_u8;
#endif

#define RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_8
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_8
#include "rba_Can_MemMap.h"
/* These variables are placed under Default RAM since fast accessing is not required */
/* Variables to hold the bitoffset value for MSPND register used in Tx_ISR and Rx_ISR proccessing for MCAN */
static VAR(uint8, CAN_VAR) rba_Can_Tx_Handle_Offset_u8;

#ifdef RBA_CAN_MCANR
/* Variables to hold the bitoffset value for MSPND register used in Tx_ISR and Rx_ISR proccessing for MCANR */
static VAR(uint8, CAN_VAR) rba_MCanr_Tx_Handle_Offset_u8;
#endif

/* saves the index of the currently selected BaudRate config, from the rba_Can_BaudRateConfig_tst
at startup, each node has one configuration pre-selected, as defined in rba_Can_NodeTable_tst */
static VAR(uint8,CAN_VAR) rba_Can_NodeIdx_To_BaudRateConfigIdx_au8[CAN_MAX_NODES];

#define RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_8
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_32
#include "rba_Can_MemMap.h"

#ifdef RBA_CAN_MCAN
/* Set the Init Status for the configured messages for MCAN*/
/* These variables are placed under Small RAM since this will be used in main function or in ISR's */
VAR(uint32,CAN_VAR) rba_Can_MsgInBuffer_au32[RBA_MCAN_NUM_MAXBUFFERS];
#endif

#ifdef RBA_CAN_MCANR
/* Set the Init Status for the configured messages MCANR+*/
VAR(uint32,CAN_VAR) rba_MCanr_MsgInBuffer_au32[RBA_MCANR_NUM_MAXBUFFERS];
#endif

/*Global pointer to Can_DriverConfiguration[index] */
static P2CONST(Can_ConfigType,AUTOMATIC,CAN_CFG_CONST) rba_CanDrvConfigPtr_pcst;

/*Global pointer to Can_PBParameters_x[]*/
static P2CONST(rba_Can_PB_Parameters_tst,AUTOMATIC,CAN_CFG_CONST) rba_Can_PBPtr_pcst;

/* Variables to hold the mask value for MSPND register used in Tx_ISR and Rx_ISR proccessing for MCAN */
static VAR(uint32, CAN_VAR) rba_Can_Tx_Handle_Bit_Offset_u32;

#ifdef RBA_CAN_MCANR
/* Variables to hold the mask value for MSPND register used in Tx_ISR and Rx_ISR proccessing for MCANR */
static VAR(uint32, CAN_VAR) rba_MCanr_Tx_Handle_Bit_Offset_u32;
#endif

#define RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_32
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

/*Initializing the CAN controller's base address pointer value*/
/* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                              Base address has to be typecasted to driver register structure type */
CONSTP2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR)  rba_Can_BaseAddress_cpst = (rba_Can_Reg_tst *)(RBA_CAN_BASE_ADDRESS);

/* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                              Base address has to be typecasted to driver register structure type */
CONSTP2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR)  rba_Can_BaseAddress_Mcanr_cpst = (rba_Can_Reg_tst *)(RBA_CAN_BASE_ADDRESS_MCANR);

#define RBA_CAN_STOP_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"
/*This API is placed under SPRAM section since it is invoked in ISR*/
static FUNC(uint32, CAN_CODE) rba_Can_FindFirstInterrupt(VAR(uint32,AUTOMATIC) xReg_u32);

#define RBA_CAN_STOP_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

static FUNC(void,CAN_CODE) rba_Can_InitNodeHwCtrl(uint8 idx_u8);

static FUNC(void,CAN_CODE) rba_Can_InitClock(void);

static FUNC(void,CAN_CODE) rba_Can_MspndMaskGeneration(void);

#if (RBA_CAN_FDCAN)
/*API to initilize BRS and FDF bits for Fast data operation if configured*/
static FUNC(void,CAN_CODE) rba_Can_FD_InitMsgBuffer(CONST(uint8,AUTOMATIC)  ControllerIdx_u8, CONST(boolean,AUTOMATIC) FdControllerTxBitRateSwitch_b, CONST(boolean,AUTOMATIC) FdSupportNode_b);
#endif

#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
/*This function initializes the Node Status of controller with given Id*/
static FUNC(void,CAN_CODE) rba_Can_InitNodeStatus(uint8 Controller_u8);
#endif

#define RBA_CAN_STOP_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"
/**
***************************************************************************************************
* rba_Can_KernelReset - This function is invoked by Can_Init(). This function performs the Complete
*                       CAN Kernel Reset and brings all nodes to initial state.
* \param
* \seealso
* \usedresources
***************************************************************************************************
*/
static FUNC(void,CAN_CODE) rba_Can_KernelReset(void)
{
#ifdef RBA_CAN_MCAN
    rba_Can_BaseAddress_cpst->KRSTCLR  = RBA_CAN_KRST_CLEAR_BIT; /* clear reset status bit */
    rba_Can_BaseAddress_cpst->KRST1    = RBA_CAN_KRST_BIT;       /* perform reset, part2*/
    rba_Can_BaseAddress_cpst->KRST0    = RBA_CAN_KRST_BIT;       /* perform reset, part1*/

     /* wait for the status
      * RSTSTAT 1 rh Kernel Reset Status
      * This bit indicates wether a kernel reset was executed or not.
      * This bit is set by the BPI_FPI after the execution of a kernel reset in the same clock cycle both reset bits.
      * 0B No kernel reset was executed
      * 1B Kernel reset was executed
      * This bit can be cleared by writing with one to the CLR bit in the related KRSTCLR register. */
    /*Since the returned variable of Can_CheckBitStatus is not used, it has been void casted to avoid "Return of function not used" Misra warning*/
    (void) Can_CheckBitStatus(&(rba_Can_BaseAddress_cpst->KRST0), RBA_CAN_KRST0_RST_STATUS_MASK, RBA_CAN_KRST0_RST_STATUS_MASK, CAN_PANCTR_TIMEOUT_NORMAL);
#endif

#ifdef RBA_CAN_MCANR
    rba_Can_BaseAddress_Mcanr_cpst->KRSTCLR  = RBA_CAN_KRST_CLEAR_BIT; /* clear reset status bit */
    rba_Can_BaseAddress_Mcanr_cpst->KRST1    = RBA_CAN_KRST_BIT;       /* perform reset, part2*/
    rba_Can_BaseAddress_Mcanr_cpst->KRST0    = RBA_CAN_KRST_BIT;       /* perform reset, part1*/

     /* wait for the status
      * RSTSTAT 1 rh Kernel Reset Status
      * This bit indicates wether a kernel reset was executed or not.
      * This bit is set by the BPI_FPI after the execution of a kernel reset in the same clock cycle both reset bits.
      * 0B No kernel reset was executed
      * 1B Kernel reset was executed
      * This bit can be cleared by writing with one to the CLR bit in the related KRSTCLR register. */
    (void) Can_CheckBitStatus(&(rba_Can_BaseAddress_Mcanr_cpst->KRST0), RBA_CAN_KRST0_RST_STATUS_MASK, RBA_CAN_KRST0_RST_STATUS_MASK, CAN_PANCTR_TIMEOUT_NORMAL);
#endif
}

/**
***************************************************************************************************
* rba_Can_SetConfigChangeEnable - This function sets CCE bit.
*                                 This is needed to access clock, baudrate registers and error
*                                 counter registers.
* \param nodeIdx_u32 - Logical Id of Node
* \seealso
* \usedresources
***************************************************************************************************
*/
static FUNC(void,CAN_CODE) rba_Can_SetConfigChangeEnable(uint32 nodeIdx_u32)
{
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
								  specific register structure type */
    volatile uint32 *NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[nodeIdx_u32].HwNodeId_u8]))->NCR);
    *NodePtr_pvu32 |= RBA_CAN_REG_NCR_CCE;
}

/**
***************************************************************************************************
* rba_Can_ClearConfigChangeEnable - This function reset's CCE bit.
*                                   This is done after accessing of clock registers, baudrate
*                                   registers and error counter registers is complete.
* \param nodeIdx_u32 - Logical Id of Node
* \seealso
* \usedresources
***************************************************************************************************
*/
static FUNC(void,CAN_CODE) rba_Can_ClearConfigChangeEnable(uint32 nodeIdx_u32)
{
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
								  specific register structure type */
    volatile uint32 *NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[nodeIdx_u32].HwNodeId_u8]))->NCR);
    *NodePtr_pvu32 &= ~RBA_CAN_REG_NCR_CCE;
}

/**
***************************************************************************************************
* rba_Can_Init - This function is invoked by Can_Init() API and this is the Init entry point in
*                the low level driver. This API Will initialize the low level driver for all nodes
*                and will also setup baud rates, clock, message buffer configuration.
*
* \param Config_pcst - Pointer which holds the configuration structure address.
*
* \return
* \seealso
* \usedresources
***************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_Init(
                                    P2CONST(Can_ConfigType,AUTOMATIC,CAN_CFG_CONST) Config_pcst
                               )
{
    uint32 idx_u32;

    uint16 rba_Can_Max_Handles_u16;  /*Variable to hold the Maximum handles in current configuration*/

    uint16 rba_Can_Tx_Handles_u16;   /*Variable to hold the Maximum Tx handles in current configuration*/

    uint8  rba_Can_Max_Nodes_u8;     /*Variable to hold the number of nodes in current configuration*/

    rba_CanDrvConfigPtr_pcst = Config_pcst; /*Initializing the rba_CanDrvConfigPtr_pcst value to the current configuration*/

    rba_Can_PBPtr_pcst = rba_CanDrvConfigPtr_pcst->Controller_PB_Parameters; /*Initializing the rba_Can_PBPtr_pcst value to the current configuration's Post build parameters*/

    rba_Can_Max_Handles_u16 = (rba_Can_PBPtr_pcst->Number_TxHandles_u16)+(rba_Can_PBPtr_pcst->Number_RxHandles_u16);
    rba_Can_Tx_Handles_u16  =  rba_Can_PBPtr_pcst->Number_TxHandles_u16;
    rba_Can_Max_Nodes_u8    =  rba_Can_PBPtr_pcst->Number_Nodes_u8;

    Mcu_Rb_ResetEndInit();     /*open  protection */
    rba_Can_InitClock();       /*Initialization of CAN module clock*/
    rba_Can_KernelReset();     /*with no clock the kernel access will not work */
    rba_Can_InitClock();       /*need to init clocks again after reset*/
    Mcu_Rb_SetEndInit();

    rba_Can_MspndMaskGeneration(); /*Generates the mask value required for MCAN and MCANR+ ISR*/

    /* Reset the TxPduIds required for CanIf_TxConfirmation*/
    for(idx_u32 = 0; idx_u32 < rba_Can_Tx_Handles_u16; idx_u32++)
    {
        rba_Can_TxpduID_uo[idx_u32] = (PduIdType) RBA_CAN_RESET_VALUE;
    }

    /* Initalize each Can Node */
    for(idx_u32 = 0; idx_u32 < rba_Can_Max_Nodes_u8; idx_u32++)
    {
        /* Reset SW Controller state*/
        rba_Can_Status_ast[idx_u32].ControllerState_en = CANIF_CS_STOPPED;
        rba_Can_Status_ast[idx_u32].RequestedState_en  = CANIF_CS_UNINIT;

        /* default baudrate from the table */
        #if (CAN_CALIBRATION == STD_OFF)
        rba_Can_NodeIdx_To_BaudRateConfigIdx_au8[idx_u32] = rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[idx_u32].DefaultBdrateIdx_u8;
        #else
        /* MISRA RULE 1.1 VIOLATION: Warning is "Not Critical". This variable is only used if CAN_CALIBRATION is STD_ON. Thus it is declared here */
        uint32 baudrateIdx_u32;           /*Counter*/

        /* MISRA RULE 1.1 VIOLATION: Warning is "Not Critical". This variable is only used if CAN_CALIBRATION is STD_ON. Thus it is declared here */
        uint16 canControllerConfigID_u16; /*Variable to hold the ConfigID configured in the defaultBaudrate parameter*/

        canControllerConfigID_u16 = rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[idx_u32].pCanBaudrateFunc_pfct();

        for(baudrateIdx_u32 = 0; baudrateIdx_u32 < rba_Can_PBPtr_pcst->Number_Baudrate_Config_u8; baudrateIdx_u32++)
        {
            const rba_Can_BaudRateConfigType_tst * BaudrateParameters_pcst = &(rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[baudrateIdx_u32]);
            if((BaudrateParameters_pcst->NodeId_u8 == idx_u32) && (BaudrateParameters_pcst->BaudRateConfigID_u16 == canControllerConfigID_u16))
            {
                rba_Can_NodeIdx_To_BaudRateConfigIdx_au8[idx_u32] = (uint8)baudrateIdx_u32 ;
            }
        }
        #endif
        rba_Can_InitNodeHwCtrl((uint8)idx_u32);

        #if (CANDRV_LITE_CONFIGURATION == STD_OFF)
        rba_Can_InitNodeStatus((uint8)idx_u32);
        #endif

        rba_Can_InternalSetBaudRate((uint8)idx_u32);
    }
    /*Initialize the ports for current configuration*/
    rba_Can_InitPort(rba_Can_PBPtr_pcst->Number_Configuration_u8);

    /* The busy bit in PANCTR is checked because during reset the PANCMD 0 is automatically transmitted in PANCTR register.
     * Hence before the initialization of message buffer for 0th transmit handle busy bit is monitored */
    #ifdef RBA_CAN_MCAN
    (void) Can_CheckBitStatus(&(rba_Can_BaseAddress_cpst->PANCTR), RBA_CAN_REG_PANCTR_BUSY, 0, CAN_PANCTR_TIMEOUT_NORMAL);
    #endif
    #ifdef RBA_CAN_MCANR
    (void) Can_CheckBitStatus(&(rba_Can_BaseAddress_Mcanr_cpst->PANCTR), RBA_CAN_REG_PANCTR_BUSY, 0, CAN_PANCTR_TIMEOUT_NORMAL);
    #endif

    /* Initialize the mailboxes for ALL nodes (one time only) */
    for(idx_u32 = 0; idx_u32 < rba_Can_Max_Handles_u16; idx_u32++)
    {
        P2CONST(Can_HardwareHandleType_tst,AUTOMATIC,AUTOMATIC) hoh_pst;
        VAR(uint32,AUTOMATIC) buffer_u32;
        Can_MsgStatus_MP[idx_u32] = (uint8) RBA_CAN_RESET_VALUE ;

        /* Address of Msg structure */
        hoh_pst = &(rba_CanDrvConfigPtr_pcst->ControllerConfig->HardwareHandle_pcst[idx_u32]);

        /* Get the configured Buffer number */
        buffer_u32 = hoh_pst->Buffer_u8;

        /* Initialize buffer to lists */
        if(hoh_pst->Mcan_Support_u8 == RBA_CAN_MCAN_SUPPORT)
        {
            #if(CAN_NODE_CALIBRATION == STD_ON)                            /*If Node Calibration is ON then access NodeId as the value returned by the Calibratable function pointer*/
            rba_Can_BaseAddress_cpst->PANCTR=( ((uint32)((rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[hoh_pst->pCanNodeFunc_pfct()].HwNodeId_u8)+RBA_CAN_INCREMENT_ONE)<<RBA_CAN_DLC_PANCTR_MASK)
                   |(buffer_u32<<RBA_CAN_PANAR1_PANCTR_MASK)
                   | RBA_CAN_REG_PANCTR_PANCMD_STAT_ALLOC );
            #else                                                          /*If Node Calibration is OFF then access NodeId as NodeId_u8*/
            rba_Can_BaseAddress_cpst->PANCTR=( ((uint32)((rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[hoh_pst->Node_u8].HwNodeId_u8)+RBA_CAN_INCREMENT_ONE)<<RBA_CAN_DLC_PANCTR_MASK)
                   |(buffer_u32<<RBA_CAN_PANAR1_PANCTR_MASK)
                   | RBA_CAN_REG_PANCTR_PANCMD_STAT_ALLOC );
            #endif
            (void) Can_CheckBitStatus(&(rba_Can_BaseAddress_cpst->PANCTR), RBA_CAN_REG_PANCTR_BUSY, 0, CAN_PANCTR_TIMEOUT_NORMAL);
        }
        else
        {
            #if(CAN_NODE_CALIBRATION == STD_ON)                            /*If Node Calibration is ON then access NodeId as the value returned by the Calibratable function pointer*/
            rba_Can_BaseAddress_Mcanr_cpst->PANCTR=( ((uint32)((rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[hoh_pst->pCanNodeFunc_pfct()].HwNodeId_u8)-3)<<RBA_CAN_DLC_PANCTR_MASK)
                           |(buffer_u32<<RBA_CAN_PANAR1_PANCTR_MASK)
                           | RBA_CAN_REG_PANCTR_PANCMD_STAT_ALLOC );
            #else                                                          /*If Node Calibration is OFF then access NodeId as NodeId_u8*/
            rba_Can_BaseAddress_Mcanr_cpst->PANCTR=( ((uint32)((rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[hoh_pst->Node_u8].HwNodeId_u8)-3)<<RBA_CAN_DLC_PANCTR_MASK)
                           |(buffer_u32<<RBA_CAN_PANAR1_PANCTR_MASK)
                           | RBA_CAN_REG_PANCTR_PANCMD_STAT_ALLOC );
            #endif
            (void) Can_CheckBitStatus(&(rba_Can_BaseAddress_Mcanr_cpst->PANCTR), RBA_CAN_REG_PANCTR_BUSY, 0, CAN_PANCTR_TIMEOUT_NORMAL);
        }
        rba_Can_InitMsgBuffer(hoh_pst, buffer_u32, idx_u32);
    }
    /* finish configuration, activate CCE, for each node*/
    for(idx_u32 = 0; idx_u32 < rba_Can_Max_Nodes_u8; idx_u32++)
    {
        rba_Can_ClearConfigChangeEnable(idx_u32);
    }
}/*End of rba_Can_Init()*/

/**
***************************************************************************************************
* rba_Can_MspndMaskGeneration - This function is invoked by rba_Can_Init() API and this will
*                               genrate the mask value required for MCAN and MCANR+ interrupt
*                               processing based on number of message handles configured for MCAN
*                               and MCANR+ controller
* \param
* \return
* \seealso
* \usedresources
***************************************************************************************************
*/
static FUNC(void,CAN_CODE) rba_Can_MspndMaskGeneration(void)
{
    /*Variable to hold the number of MCAN Tx handles*/
    uint16 rba_Can_Tx_Handles_Mcan_u16;

    #ifdef RBA_CAN_MCANR
    /*Variable to hold the number of MCANR Tx handles*/
    uint16 rba_Can_Tx_Handles_Mcanr_u16;
    #endif

    rba_Can_Tx_Handles_Mcan_u16  = rba_Can_PBPtr_pcst->Number_TxHandles_MCAN_u16;

    if(rba_Can_Tx_Handles_Mcan_u16 != (uint16)RBA_CAN_RESET_VALUE)
    {
       rba_Can_Tx_Handle_Mspnd_u8  = (uint8)(rba_Can_Tx_Handles_Mcan_u16 - 1)/(uint8)RBA_CAN_MSPND_REG_SIZE;
       rba_Can_Tx_Handle_Offset_u8 = (uint8)(rba_Can_Tx_Handles_Mcan_u16 - 1)%(uint8)RBA_CAN_MSPND_REG_SIZE;

       /* If the bit offset value is less than 31, then shift operation is performed to retrieve the mask value.
        * Else the mask value is set to 0, indicating the entire MSPND register corresponds to Tx Objects.*/
       if((rba_Can_Tx_Handle_Offset_u8 != (uint32)RBA_CAN_MAX_BIT_INDEX_MSPND))
       {
        rba_Can_Tx_Handle_Bit_Offset_u32 = (uint32)(RBA_CAN_MASK_VALUE << (rba_Can_Tx_Handle_Offset_u8 + 1)) ;
       }
       else
       {
        rba_Can_Tx_Handle_Bit_Offset_u32 = RBA_CAN_RESET_VALUE;
       }
    }
    else
    {
      rba_Can_Tx_Handle_Mspnd_u8   = (uint8) RBA_CAN_RESET_VALUE;
      rba_Can_Tx_Handle_Offset_u8  = (uint8) RBA_CAN_RESET_VALUE;
    }

#ifdef RBA_CAN_MCANR
    rba_Can_Tx_Handles_Mcanr_u16 = rba_Can_PBPtr_pcst->Number_TxHandles_MCANR_u16;

    if(rba_Can_Tx_Handles_Mcanr_u16 != (uint16)RBA_CAN_RESET_VALUE)
    {
       rba_MCanr_Tx_Handle_Mspnd_u8  = (uint8)(rba_Can_Tx_Handles_Mcanr_u16 - 1)/(uint8)RBA_CAN_MSPND_REG_SIZE;
       rba_MCanr_Tx_Handle_Offset_u8 = (uint8)(rba_Can_Tx_Handles_Mcanr_u16 - 1)%(uint8)RBA_CAN_MSPND_REG_SIZE;

       /* If the bit offset value is less than 31, then shift operation is performed to retrieve the mask value.
        * Else the mask value is set to 0, indicating the entire MSPND register corresponds to Tx Objects.*/
       if((rba_MCanr_Tx_Handle_Offset_u8 != (uint32)RBA_CAN_MAX_BIT_INDEX_MSPND))
       {
        rba_MCanr_Tx_Handle_Bit_Offset_u32 = (uint32)(RBA_CAN_MASK_VALUE << (rba_MCanr_Tx_Handle_Offset_u8 + 1)) ;
       }
       else
       {
        rba_MCanr_Tx_Handle_Bit_Offset_u32 = RBA_CAN_RESET_VALUE;
       }
    }
    else
    {
      rba_MCanr_Tx_Handle_Mspnd_u8   = RBA_CAN_RESET_VALUE;
      rba_MCanr_Tx_Handle_Offset_u8  = RBA_CAN_RESET_VALUE;
    }
#endif
}

/**
***************************************************************************************************
* rba_Can_InitClock - This function is invoked by rba_Can_Init() API and this will perform the
*                     CAN kernel clock configuration.
*
* \param
* \return
* \seealso
* \usedresources
***************************************************************************************************
*/
static FUNC(void,CAN_CODE) rba_Can_InitClock(void)
{
    uint8 idx_qu8;
    uint8  rba_Can_Max_Nodes_u8;

    rba_Can_Max_Nodes_u8 = rba_Can_PBPtr_pcst->Number_Nodes_u8;

    #ifdef RBA_CAN_MCAN
    /* Reset DISR bit to enable the Can module clock */
    rba_Can_BaseAddress_cpst->CLC &= RBA_CAN_REG_CLC_DISR_MASK;

    /* Disable Sleep recognition */
    rba_Can_BaseAddress_cpst->CLC |= RBA_CAN_REG_CLC_EDIS_MASK;
    #endif

    #ifdef RBA_CAN_MCANR
    /* Reset DISR bit to enable the MCANR+ module clock */
    rba_Can_BaseAddress_Mcanr_cpst->CLC &= RBA_CAN_REG_CLC_DISR_MASK;

    /* Disable Sleep recognition */
    rba_Can_BaseAddress_Mcanr_cpst->CLC |= RBA_CAN_REG_CLC_EDIS_MASK;
    #endif

    /* Get access to the MCR register */
    for(idx_qu8 = 0; idx_qu8 < rba_Can_Max_Nodes_u8; idx_qu8++)
    {
        rba_Can_SetConfigChangeEnable(idx_qu8);
    }

    #ifdef RBA_CAN_MCAN
    /* Select the clk source - fCLC/fERAY */
    rba_Can_BaseAddress_cpst->MCR &= RBA_CAN_REG_MCR_CLKSEL_MASK_RESET;
    rba_Can_BaseAddress_cpst->MCR |= (CAN_CLK & RBA_CAN_REG_MCR_CLKSEL_MASK_SET);

    /* Write into CAN_FDR(Fractional divider register)
       The selected clock is fCLC. fCLC = fSPB.
       fSPB = 100MHz, fOSC = 20MHz
       Required fCAN = 40MHz
       fCAN = (fSPB * n)/1024
       Hence n = 410 (FDR.STEP = 410(0x19A)
       FDR.DM = 2
       Resulting fCAN = 40.039062 MHz */
    rba_Can_BaseAddress_cpst->FDR = ((rba_Can_BaseAddress_cpst->FDR & RBA_CAN_REG_FDR_DM_MASK_RESET) | ((CAN_FDR_DM & RBA_CAN_REG_FDR_DM_MASK_SET)<< RBA_CAN_REG_FDR_DM_POS));
    rba_Can_BaseAddress_cpst->FDR = ((rba_Can_BaseAddress_cpst->FDR & RBA_CAN_REG_FDR_STEP_MASK_RESET) | (CAN_FDR_STEP & RBA_CAN_REG_FDR_STEP_MASK_SET));
    #endif

    #ifdef RBA_CAN_MCANR
    /* Select the clk source - fCLC/fERAY */
    rba_Can_BaseAddress_Mcanr_cpst->MCR &= RBA_CAN_REG_MCR_CLKSEL_MASK_RESET;
    rba_Can_BaseAddress_Mcanr_cpst->MCR |= (CAN_CLK & RBA_CAN_REG_MCR_CLKSEL_MASK_SET);

    /* Write into CAN_FDR(Fractional divider register)
       The selected clock is fCLC. fCLC = fSPB.
       fSPB = 100MHz, fOSC = 20MHz
       Required fCAN = 40MHz
       fCAN = (fSPB * n)/1024
       Hence n = 410 (FDR.STEP = 410(0x19A)
       FDR.DM = 2
       Resulting fCAN = 40.039062 MHz */
    rba_Can_BaseAddress_Mcanr_cpst->FDR = ((rba_Can_BaseAddress_Mcanr_cpst->FDR & RBA_CAN_REG_FDR_DM_MASK_RESET) | ((CAN_FDR_DM & RBA_CAN_REG_FDR_DM_MASK_SET)<< RBA_CAN_REG_FDR_DM_POS));
    rba_Can_BaseAddress_Mcanr_cpst->FDR = ((rba_Can_BaseAddress_Mcanr_cpst->FDR & RBA_CAN_REG_FDR_STEP_MASK_RESET) | (CAN_FDR_STEP & RBA_CAN_REG_FDR_STEP_MASK_SET));
    #endif
}

/**
***************************************************************************************************
* rba_Can_InitNodeHwCtrl  - This API is invoked by rba_Can_Init() API.
*                           This will perform the First time init for a CAN node.
* \param idx_u8 - Logical Id of Node
* \seealso
* \usedresources
***************************************************************************************************
*/
static FUNC(void,CAN_CODE) rba_Can_InitNodeHwCtrl(uint8 idx_u8)
{
    volatile uint32 *NodePtr_pvu32;

    /* Node port activation: Receive Input Selection */

    /* set the node in INIT mode, with CCE enable. */
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
								  specific register structure type */
    NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[idx_u8].HwNodeId_u8]))->NCR);

    *NodePtr_pvu32 = RBA_CAN_REG_NCR_INIT
               #if ((CAN_RX_PROCESSING == CAN_AR_INTERRUPT) || (CAN_TX_PROCESSING == CAN_AR_INTERRUPT))
               | RBA_CAN_REG_NCR_TRIE
               #endif
               #if (CAN_BUSOFF_PROCESSING == CAN_AR_INTERRUPT)
               | RBA_CAN_REG_NCR_ALIE
               #endif
               | RBA_CAN_REG_NCR_CCE;

    #if ((CAN_RX_PROCESSING == CAN_AR_INTERRUPT) || (CAN_TX_PROCESSING == CAN_AR_INTERRUPT) \
          || (CAN_BUSOFF_PROCESSING == CAN_AR_INTERRUPT) )
    /* Initialize Interrupt Src and Error Intr register */
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
                                  specific register structure type */
    NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[idx_u8].HwNodeId_u8]))->NIPR);
    *NodePtr_pvu32 = RBA_CAN_BUSOFF_INTR_SRC;
    #endif

    /*Initialize the EWRNLVL in NECNT register with value 128. This value is set so that EWRN bit is set
     *in NSR register once the TEC or REC reaches this EWRNLVL. EWRN is reset by hardware once the TEC
     *and REC becomes less than 128*/
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
                                  specific register structure type */
    NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[idx_u8].HwNodeId_u8]))->NECNT);
    *NodePtr_pvu32 &=  ~(RBA_CAN_REG_NECNT_EWRNLVL);
    *NodePtr_pvu32 |= RBA_CAN_NECNT_EWRN;

    /* Reset the Node Status Register */
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
								  specific register structure type */
    NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[idx_u8].HwNodeId_u8]))->NSR);
    *NodePtr_pvu32 = RBA_CAN_REG_NSR_RESET;
}

/**
***************************************************************************************************
* rba_Can_InitMsgBuffer  - This API is invoked by rba_Can_Init() API.
*                          This will perform the message buffer initialization by configuring
*                          filter mask, interrupt/polling, interrupt source selection.
* \param hoh_pcst   - Message handle pointer
* \param buffer_u32 - Buffer number value
* \param idx_u32    - Logical Id of message handle configured
* \seealso
* \usedresources
***************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_InitMsgBuffer(
                        P2CONST(Can_HardwareHandleType_tst,AUTOMATIC,AUTOMATIC) hoh_pcst,
                        uint32 buffer_u32,
                        uint32 idx_u32
                      )
{
    VAR(uint32,AUTOMATIC) idxReg_u32;
    VAR(uint32,AUTOMATIC) idxBitPos_u32;
    P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst; /*Base address pointer*/

    if(hoh_pcst->Mcan_Support_u8 == RBA_CAN_MCAN_SUPPORT)
    {
        BaseAddressPtr_pst = rba_Can_BaseAddress_cpst;

        #ifdef RBA_CAN_MCAN
        /* Message configured in Buffer is initialised */
        rba_Can_MsgInBuffer_au32[buffer_u32]= idx_u32;
        #endif
    }
    else
    {
        BaseAddressPtr_pst = rba_Can_BaseAddress_Mcanr_cpst;

        #ifdef RBA_CAN_MCANR
        /* Message configured in Buffer is initialised */
        rba_MCanr_MsgInBuffer_au32[buffer_u32]= idx_u32;
        #endif
    }

    /* Reset RXPND,TXPND,MSGLST bits and set MSGVAL in MSGCTR Register */
    BaseAddressPtr_pst->MO[buffer_u32].MOCTR=
         ( RBA_CAN_REG_MOCTR_RXPND
         | RBA_CAN_REG_MOCTR_TXPND
         | RBA_CAN_REG_MOCTR_MSGVAL_SET
         | RBA_CAN_REG_MOCTR_NEWDAT
         | RBA_CAN_REG_MOCTR_MSGLST);

    /* Initialise Data Register  with default data 0xFFFFFFFF */
    BaseAddressPtr_pst->MO[buffer_u32].MODATAL=RBA_CAN_REG_MODATA_RESET;

    /* Initialise Data Register with default data 0xFFFFFFFF */
    BaseAddressPtr_pst->MO[buffer_u32].MODATAH=RBA_CAN_REG_MODATA_RESET;

    /* Initialise Can_Id and acceptance filter mask */
    if(hoh_pcst->Idtype_u8 == (uint8)CAN_STD)
    {
        /* Initialize Msg Priority and  CANID */
        BaseAddressPtr_pst->MO[buffer_u32].MOAR=
              ((uint32)(RBA_CAN_PRIOR_PROTOCOL<<RBA_CAN_MOAR_PRIO_MASK)|
#if (CAN_CALIBRATION == STD_ON)
           ((hoh_pcst->pCanIdFunc_pfct())<<RBA_CAN_ID_MASK));
#else
              ((hoh_pcst->Id_uo)<<RBA_CAN_ID_MASK) );
#endif

        /* Initialize Acceptance Mask and MIDE bit   */
         BaseAddressPtr_pst->MO[buffer_u32].MOAMR=
             (RBA_CAN_REG_MOAMR_MIDE |
#if (CAN_CALIBRATION == STD_ON)
             ((hoh_pcst->pCanFiltermaskFunc_pfct()) << RBA_CAN_ID_MASK) );
#else
             ((hoh_pcst->AcceptanceMask_u32) << RBA_CAN_ID_MASK) );
#endif
    }
    else  /* Initialize Extended */
    {
        /* Initialize Msg Priority,IDE and CANID */
        BaseAddressPtr_pst->MO[buffer_u32].MOAR=
             ((uint32)(RBA_CAN_PRIOR_PROTOCOL<<RBA_CAN_MOAR_PRIO_MASK)
                | RBA_CAN_REG_MOAR_IDE_EXD|
#if (CAN_CALIBRATION == STD_ON)
                (hoh_pcst->pCanIdFunc_pfct()) );
#else
                ((hoh_pcst->Id_uo)) );
#endif
        /* Initialize Acceptance Mask and MIDE bit   */
         BaseAddressPtr_pst->MO[buffer_u32].MOAMR=
              ( RBA_CAN_REG_MOAMR_MIDE |
#if (CAN_CALIBRATION == STD_ON)
             hoh_pcst->pCanFiltermaskFunc_pfct() );
#else
               hoh_pcst->AcceptanceMask_u32);
#endif
    }

    /* check if interrupts are required for a Message*/
    if(hoh_pcst->Interrupt_b ==(uint8)TRUE )
    {
        idxReg_u32    = buffer_u32/RBA_CAN_MSPND_REG_SIZE; /* Index register for Interrupt generation*/
        idxBitPos_u32 = buffer_u32%RBA_CAN_MSPND_REG_SIZE; /* Bit Position to set on Interrupt*/

        /*  Enable ID notification for Intr gerneration */
        BaseAddressPtr_pst->MSIMASK |=(uint32)(RBA_CAN_REG_MSIMASK_SET<<idxBitPos_u32);

        if(hoh_pcst->Direction_u8 ==(uint8)CAN_RX)
        {
            /* Enable Receive Interrupt Bit in MOFCR Register */
            BaseAddressPtr_pst->MO[buffer_u32].MOFCR |=
                    RBA_CAN_REG_MOFCR_RXIE;
            /* Interrupt SRC2 is used for Rx Intr for MCAN and MCANR */
            BaseAddressPtr_pst->MO[buffer_u32].MOIPR = ((((idxReg_u32) <<RBA_CAN_MSPND_REG_OFFSET) | (idxBitPos_u32<<RBA_CAN_MSPND_BIT_OFFSET))|RBA_CAN_TX_RX_INTR_SRC);
        }
        else
        {
            /* Enable Transmit Interrupt Bit in MOFCR Register */
            BaseAddressPtr_pst->MO[buffer_u32].MOFCR |= RBA_CAN_REG_MOFCR_TXIE;

            /* Interrupt SRC2 is used for Tx Intr for MCAN and MCANR */
            BaseAddressPtr_pst->MO[buffer_u32].MOIPR =
                 (((idxReg_u32 <<RBA_CAN_MSPND_REG_OFFSET) | (idxBitPos_u32<<RBA_CAN_MSPND_BIT_OFFSET))|(RBA_CAN_TX_RX_INTR_SRC<<RBA_CAN_TX_INTR_REG_OFFSET));
        }
    }

    if(hoh_pcst->Direction_u8 ==(uint8)CAN_RX)
    {
        /* Set Receive Enable bit*/
        /* Set RTSEL bit for Rx Buffers*/
        BaseAddressPtr_pst->MO[buffer_u32].MOCTR =
            (RBA_CAN_REG_MOCTR_TXEN0 | RBA_CAN_REG_MOCTR_TXEN1 | RBA_CAN_REG_MOCTR_DIR | RBA_CAN_REG_MOCTR_RXEN_SET | RBA_CAN_REG_MOCTR_RTSEL_SET);

    }
    else
    {
        /*Set TXEN0,TXEN1,RTSEL bits*/
        /* Set Dir bit for Tx  */
        BaseAddressPtr_pst->MO[buffer_u32].MOCTR =
                RBA_CAN_REG_MOCTR_TXEN1_SET | RBA_CAN_REG_MOCTR_DIR_SET
         | RBA_CAN_REG_MOCTR_RTSEL_SET | RBA_CAN_REG_MOCTR_TXEN0_SET | RBA_CAN_REG_MOCTR_RXEN;
    }

    /* Buffer configured for Message is Initialized  */
    rba_Can_MsgBuffer_au8[idx_u32] =(uint8)buffer_u32;
}

/**
************************************************************************************************************
* rba_Can_InternalSetBaudRate - This API sets the register value for baudrate configured for the controller.
*                               This function is invoked by Can_Init(). This function is internal function
*                               and it sets the NBTR/NBTEVR/FNBTR register value from the values configured
*                               in Node Configuration table.
*
* \param ControllerIdx_u8 - Logical Node Id whose baudrate has to be set.
*
* \seealso
* \usedresources
************************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_InternalSetBaudRate(
                                        CONST(uint8,AUTOMATIC)  ControllerIdx_u8
                                   )
{
    /*Variable which holds the index in the baudrate table corresponding to which the baudrate has to be configured*/
    uint8 brate_idx_u8 = rba_Can_NodeIdx_To_BaudRateConfigIdx_au8[ControllerIdx_u8];

    /*Pointer to hold the address of the corresponding baudrate struture in the baudrate table*/
    const rba_Can_BaudRateConfigType_tst *pBRate_cfg_pcst = &(rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[brate_idx_u8]);

    /* access the baud rate cfg reg, by using indexed access to  node hw id*/
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
								  specific register structure type */
    volatile uint32 *BRateCfgReg_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[pBRate_cfg_pcst->HwNodeId_u8]))->NBTR);

    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
                                  specific register structure type */
    volatile uint32 *NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[pBRate_cfg_pcst->HwNodeId_u8]))->NCR);

    if(pBRate_cfg_pcst->FdSupport_b == TRUE)
    {
        /* access the FD(Fast Data) baud rate cfg reg, by using indexed access to  node hw id*/
        /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                      Controller Base address has to be typecasted to Node/Controller
                                      specific register structure type */
        volatile uint32 *FDbrateCfgReg_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[pBRate_cfg_pcst->HwNodeId_u8]))->FNBTR);

        /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                      Controller Base address has to be typecasted to Node/Controller
                                      specific register structure type */
        volatile uint32 *NodeTrcvDelayPtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[pBRate_cfg_pcst->HwNodeId_u8]))->NTDCR);

        /*Enable the FDEN(FD Enable) bit in NCR register for corresponding CAN Node*/
        *NodePtr_pvu32 |= RBA_CAN_REG_NCR_FDEN;

        /*Configure the FNBTR register for Fast data baudrate operation*/
        *FDbrateCfgReg_pvu32 =  pBRate_cfg_pcst->Fd_BaudrateRegValue_u32 ;

        /*Configure the transceiver delay compensation register(NTDCR) so that FD data bits are sampled
          at 50% if FD baudrate is greater than or equal to 2Mbps*/
        *NodeTrcvDelayPtr_pvu32 = pBRate_cfg_pcst->Fd_Delay_Comp_Offset_u32;
    }
    else
    {
        /*Disable the FDEN(FD Enable) bit in NCR register for corresponding CAN Node*/
        *NodePtr_pvu32 &= ~(RBA_CAN_REG_NCR_FDEN);
    }

    /*Configure the NBTEVR/NBTR register for nominal baudrate operation. NBTR and NBTEVR register have same offset address.
     *If FDEN bit is reset in NCR register then NBTR view will be present for that particular CAN Node
     *If FDEN bit is set in NCR register then extended view of NBTR register i.e NBTEVR view will be present for that particular CAN Node */
    *BRateCfgReg_pvu32 = pBRate_cfg_pcst->Nominal_BaudRateRegValue_u32;

#if (RBA_CAN_FDCAN)
    /*Invoke rba_Can_FD_InitMsgBuffer API to configure the Tx message objects linked to particular Node for either FD or Classic CAN communication*/
    rba_Can_FD_InitMsgBuffer(ControllerIdx_u8, pBRate_cfg_pcst->FdCanControllerTxBitRateSwitch_b, pBRate_cfg_pcst->FdSupport_b);
#endif
}

#if (RBA_CAN_FDCAN)
/**
***************************************************************************************************
* rba_Can_FD_InitMsgBuffer - This API sets or resets the FDF and BRS bits in MOFCR register for
*                            TX message objects based on the ControllerTxBitRateSwitch value
*                            configured for the particular baudrate configuration.
*
* \param ControllerIdx_u8 - Logical Node Id to check all Tx message objects linked to this Id.
* \param FdControllerTxBitRateSwitch_b - Boolean value which decides whether BRS bit
*                                        needs to be set or reset for Tx object.
* \param FdSupportNode_b               - Boolean value which decides whether the message object must
*                                        be put to 64 byte mode(FD) or standard mode.
*
* \seealso
* \usedresources
***************************************************************************************************
*/
static FUNC(void,CAN_CODE) rba_Can_FD_InitMsgBuffer(CONST(uint8,AUTOMATIC)  ControllerIdx_u8, CONST(boolean,AUTOMATIC) FdControllerTxBitRateSwitch_b,
                                                    CONST(boolean,AUTOMATIC) FdSupportNode_b)
{
    /*Variable used for looping index*/
    uint32 idx_u32;

    /*Variable to hold the Maximum Tx handles in current configuration*/
    uint16 rba_Can_Max_Handles_u16;

    /*Pointer variable to Base address*/
    P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst;

    /*Pointer varaiable to Hardware handle structure*/
    P2CONST(Can_HardwareHandleType_tst,AUTOMATIC,AUTOMATIC) hoh_pcst;

    rba_Can_Max_Handles_u16 = (rba_Can_PBPtr_pcst->Number_TxHandles_u16)+(rba_Can_PBPtr_pcst->Number_RxHandles_u16);

    /*Loop for all configured Tx message objects*/
    for(idx_u32 = 0; idx_u32 < rba_Can_Max_Handles_u16; idx_u32++)
    {
        /* Address of Msg structure */
        hoh_pcst = &(rba_CanDrvConfigPtr_pcst->ControllerConfig->HardwareHandle_pcst[idx_u32]);

        /*Check if the message object is configured for required CAN Node*/
        #if(CAN_NODE_CALIBRATION == STD_ON)                            /*If Node Calibration is ON then access NodeId as the value returned by the Calibratable function pointer*/
        if(hoh_pcst->pCanNodeFunc_pfct() == ControllerIdx_u8)
        #else                                                          /*If Node Calibration is OFF then access NodeId as NodeId_u8*/
        if(hoh_pcst->Node_u8 == ControllerIdx_u8)
        #endif
        {
           if(hoh_pcst->Mcan_Support_u8 == RBA_CAN_MCAN_SUPPORT)
           {
              BaseAddressPtr_pst = rba_Can_BaseAddress_cpst;
           }
           else
           {
              BaseAddressPtr_pst = rba_Can_BaseAddress_Mcanr_cpst;
           }

           if(FdSupportNode_b == TRUE)
           {
               /*For Tx message object set the EDL/FDF bit required for FD operation*/
               if(hoh_pcst->Direction_u8 ==(uint8)CAN_TX)
               {
                   BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFCR |= RBA_CAN_REG_MOFCR_FDF;
               }

               /*Set the MMC bit field for 64 byte FD operation*/
               BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFCR |= RBA_CAN_REG_MOFCR_MMC_FD;

               /*Update the MOFGPR register of the base message object with Bottom Pointer and Top Pointer
                 bit fields with message buffer number for storage of additional data bytes for FD operation*/
               BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFGPR |= ((uint32)(hoh_pcst->Buffer_Bot_u8) | ((uint32)(hoh_pcst->Buffer_Top_u8) << RBA_CAN_REG_MSPND_BOT_OFFSET));
           }
           else
           {
               /*For Tx message object reset the EDL/FDF bit required for standard operation*/
               if(hoh_pcst->Direction_u8 ==(uint8)CAN_TX)
               {
                   BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFCR &= ~(RBA_CAN_REG_MOFCR_FDF);
               }

               /*Reset the MMC bit field for standard mode operation*/
               BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFCR &= ~(RBA_CAN_REG_MOFCR_MMC_FD);

               /*Update the MOFGPR register of the base message object with Bottom Pointer and Top Pointer
                 bit fields with 0 for standard mode of operation*/
               BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFGPR = RBA_CAN_RESET_VALUE;
           }

           if(hoh_pcst->Direction_u8 ==(uint8)CAN_TX)
           {
               if(FdControllerTxBitRateSwitch_b == TRUE)
               {
                   /*Set BRS bit in MOFCR register for corresponding Tx message object*/
                   BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFCR |=  RBA_CAN_REG_MOFCR_BRS ;
               }
               else
               {
                   /*Reset BRS bit in MOFCR register for corresponding Tx message object*/
                   BaseAddressPtr_pst->MO[hoh_pcst->Buffer_u8].MOFCR &= ~(RBA_CAN_REG_MOFCR_BRS) ;
               }
           }
           else
           {
                  /*Do Nothing*/
           }
        }
        else
        {
               /*Do Nothing*/
        }
    }
}
#endif

#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
/**
 ***************************************************************************************************
 * rba_Can_GetNodeStatus

 * \Description : - This function returns the Node status and Error Count status of requested
 *                  CAN Node.
 * \param           Controller_u8 -  CAN_NODE0 ,CAN_NODE1,CAN_NODE2 etc
 * \return          rba_Can_Error_Report_tst
 * \retval          NodeStatus_st
 * \seealso         CAN-API description
 * \usedresources
 *\ return      :   rba_Can_Error_Report_tst.It can be Error count,Bus off or Error Passive.
 ***************************************************************************************************
 */

FUNC(rba_Can_Error_Report_tst,CAN_CODE) rba_Can_GetNodeStatus( uint8 Controller_u8)
{
    /*Return the Nodestatus and error count value for the given controller Id */
    return rba_Can_Status_ast[Controller_u8].NodeStatus_st;
}

/**
 ***************************************************************************************************
 * rba_Can_InitNodeStatus
 * \Description : This function initializes the Node Status of controller with given Id.
 * \param      Controller_u8 - Controller Id.
 * \return     void
 * \retval     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
static FUNC(void,CAN_CODE) rba_Can_InitNodeStatus(uint8 Controller_u8)
{
    /*Reset the Node status and error count value during initialization*/
    rba_Can_Status_ast[Controller_u8].NodeStatus_st.rba_Can_Necnt_u32 = RBA_CAN_RESET_VALUE;
    rba_Can_Status_ast[Controller_u8].NodeStatus_st.rba_Can_Nsr_u32 = RBA_CAN_RESET_VALUE;
    rba_Can_Status_ast[Controller_u8].NodeStatus_st.Can_IPType_en = MULTICAN;
}
#endif

/**
 ***************************************************************************************************
 * rba_Can_MainFunction_NodeStatus
 * \Description : -  This functions will copy the Controller status & error register values
 *                   into the global structure rba_Can_Status_ast
 * \param    void
 * \retval   void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
FUNC(void,CAN_CODE) rba_Can_MainFunction_NodeStatus(void)
{
#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
    /*Loop Index variable*/
    uint32 index_u32;

    /*Variable to hold the number of nodes in current configuration*/
    uint8  rba_Can_Max_Nodes_u8;

    /*Pointer variable to Node status and error count value*/
    rba_Can_Error_Report_tst *rba_Can_ErrorStatus_pst;

    /*Pointer variable to CAN Nodes*/
    volatile rba_Can_Reg_Node_tst *NodePtr_pst;

    rba_Can_Max_Nodes_u8    =  rba_Can_PBPtr_pcst->Number_Nodes_u8;

    for(index_u32 = 0; index_u32 < rba_Can_Max_Nodes_u8; index_u32++)
    {
        rba_Can_ErrorStatus_pst = &(rba_Can_Status_ast[index_u32].NodeStatus_st);

        /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                      Controller Base address has to be typecasted to Node/Controller
                                      specific register structure type */
        NodePtr_pst = ((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[index_u32].HwNodeId_u8]));

        /*Copy from HW status register to Global status Variable*/
        rba_Can_ErrorStatus_pst->rba_Can_Necnt_u32 = NodePtr_pst->NECNT;
        rba_Can_ErrorStatus_pst->rba_Can_Nsr_u32   = NodePtr_pst->NSR;
    }
#endif
}

/**
***************************************************************************************************
* rba_Can_SetCtrlMode_Start - This API sets the controller mode to started.
*                             This function resets the init bit in NCR register for particular node.
*                             Before re-setting the init bit "rba_Can_CancelTxRequests" API is
*                             invoked which will cancel all the pending messages for that particular
*                             controller.
*
* \param Controller_u8 - Logical Node Id whose init bit has to be reset.
*
* \seealso
* \return  Can_ReturnType
* \retval  CAN_OK or CAN_NOT_OK
* \usedresources
*
***************************************************************************************************
*/
FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_SetCtrlMode_Start(CONST(uint8,AUTOMATIC) Controller_u8)
{
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
								  specific register structure type */
    volatile uint32 *NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[Controller_u8].HwNodeId_u8]))->NCR);

    /* Disable all the pending messages for a node */
    rba_Can_CancelTxRequests(Controller_u8);

    /* Reset the Init bit  */
    *NodePtr_pvu32 &= ~(RBA_CAN_REG_NCR_INIT);

    #if (CANDRV_LITE_CONFIGURATION != STD_OFF)
    rba_Can_Status_ast[Controller_u8].RequestedState_en  = CANIF_CS_STARTED;
    rba_Can_Status_ast[Controller_u8].ControllerState_en = CANIF_CS_STARTED;
    #endif

    return CAN_OK;
}

/**
***************************************************************************************************
* rba_Can_SetCtrlMode_Stop - This functions stops the controller.
*                            This function sets the init bit in NCR register for particular node.
*
* \param Controller_u8 - Logical Node Id whose init bit has to be reset.
*
* \seealso
* \return  Can_ReturnType
* \retval  CAN_OK or CAN_NOT_OK
* \usedresources
***************************************************************************************************
*/
FUNC(Can_ReturnType,CAN_CODE)  rba_Can_SetCtrlMode_Stop (CONST(uint8,AUTOMATIC) Controller_u8)
{
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
								  specific register structure type */
    volatile uint32 *NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[Controller_u8].HwNodeId_u8]))->NCR);

    /* set the Init bit  */
    *NodePtr_pvu32 |= RBA_CAN_REG_NCR_INIT;

    #if (CANDRV_LITE_CONFIGURATION != STD_OFF)
    rba_Can_Status_ast[Controller_u8].RequestedState_en  = CANIF_CS_STOPPED;
    rba_Can_Status_ast[Controller_u8].ControllerState_en = CANIF_CS_STOPPED;
    #endif

    return CAN_OK;
}

/**
***************************************************************************************************
* rba_Can_SetCtrlMode_Sleep - Currently Sleep mode is not supported for this controller.
*
* \param Controller_u8 - Logical Node Id.
*
* \seealso
* \return  Can_ReturnType
* \retval  CAN_OK or CAN_NOT_OK
* \usedresources
***************************************************************************************************
*/
FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_SetCtrlMode_Sleep (CONST(uint8,AUTOMATIC) Controller_u8)
{
    (void) Controller_u8;
    return CAN_OK;
}

/**
***************************************************************************************************
* rba_Can_SetCtrlMode_WakeUp - Currently Wake mode is not supported for this controller.
*
* \param Controller_u8 - Logical Node Id.
*
* \seealso
* \return  Can_ReturnType
* \retval  CAN_OK or CAN_NOT_OK
* \usedresources
***************************************************************************************************
*/
FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_SetCtrlMode_WakeUp(CONST(uint8,AUTOMATIC) Controller_u8)
{
    (void) Controller_u8;
    return CAN_OK;
}

#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
/**
***************************************************************************************************
* rba_Can_MainFunction_Mode -  This function will check whether the controller mode has
*                              changed and will call the Callback function.
*                              We check the requested state for each node.
*                              The field "requested state" is supposed to be SET by CAN COMMON
*                              functions when a transition call has been made.
*                              This stores the DESIRED new state of the CAN.
*                              Here we check if the desired (requested) state is really reached.
*                              If yes, save the state in the "ControllerState" and callback.
*
* \param
* \seealso - CAN-Common set controller mode.
* \usedresources
***************************************************************************************************
*/
FUNC(void,CANDRV_CODE) rba_Can_MainFunction_Mode(void)
{
    /* Loop over all nodes Variable*/
    uint8 index_u8;

    /*Variable to hold the number of nodes in current configuration*/
    uint8  rba_Can_Max_Nodes_u8;

    rba_Can_Max_Nodes_u8   =  rba_Can_PBPtr_pcst->Number_Nodes_u8;

    /* Check for all nodes */
    for (index_u8 = 0; index_u8 < rba_Can_Max_Nodes_u8; index_u8++)
    {
        /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                      Controller Base address has to be typecasted to Node/Controller
                                      specific register structure type */
        volatile uint32* NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[index_u8].HwNodeId_u8]))->NCR);

        /* a local copy of the requested state*/
        CanIf_ControllerModeType Requested_State_en = CANIF_CS_UNINIT;

        /* Variable to obtain the return value For State Transition*/
        CanIf_ControllerModeType ReportedState_en = CANIF_CS_UNINIT;

        SchM_Enter_Can_StartStop_NoNest(); /* protection needed to access the shared field */

        if(rba_Can_Status_ast[index_u8].StateTransition_b == TRUE)  /* true If a state transition call to us has been made*/
        {
            /* copy the field to a local var. irq safe*/
            Requested_State_en = rba_Can_Status_ast[index_u8].RequestedState_en;
        }
        SchM_Exit_Can_StartStop_NoNest(); /* protection needed to access the shared field */

        switch (Requested_State_en)  /*check if the requested state is really confirmed by the hw */
        {
            case CANIF_CS_STARTED:
            {
                /* Check whether the controller has started */
                if((*NodePtr_pvu32 & RBA_CAN_REG_NCR_INIT) == RBA_CAN_RESET_VALUE)
                {
                    /* The state has changed */
                    ReportedState_en = CANIF_CS_STARTED;
                }
                break;
            }
            case CANIF_CS_STOPPED:
            {
                /* Check whether the controller has Stopped */
                if((*NodePtr_pvu32 & RBA_CAN_REG_NCR_INIT) != RBA_CAN_RESET_VALUE)
                {
                    /* The state has changed */
                    ReportedState_en = CANIF_CS_STOPPED;
                }
                break;
            }

            case CANIF_CS_SLEEP:
            {
                #if(CAN_WAKEUP_PROCESSING != WAKEUP_OFF)
                    #error "RBA_CAN Wakeup not implemented"
                #else
                    /*dummy implementation*/
                    ReportedState_en = CANIF_CS_SLEEP;
                #endif
                break;
            }

            default: /* also when not init */
            break;
        }

        /* State transition is successful */
        if(ReportedState_en != CANIF_CS_UNINIT)
        {
            SchM_Enter_Can_StartStop_NoNest(); /* protection needed to access the shared field */

            /* The requested state transition is successful. Clear the flag so we don't check again. */
            rba_Can_Status_ast[index_u8].StateTransition_b = FALSE;

            /* finally save the confirmed state change in the Controller state*/
            rba_Can_Status_ast[index_u8].ControllerState_en = ReportedState_en;

            SchM_Exit_Can_StartStop_NoNest(); /* protection needed to access the shared field */

            /* Invoke CanIf_ControllerModeIndication */
            CanIf_ControllerModeIndication(index_u8, ReportedState_en);
        }
    }
}
#endif

#define RBA_CAN_STOP_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"
/*This API is placed under SPRAM section since this can be invoked dynamically at any point of time */
/**
***************************************************************************************************
* rba_Can_Write - This function will transmit the given contents(data) on the bus.
*
* \param Hth_uo        - Transmit handle of Can Driver.
* \param PduInfo_cpcst - Pdu Information to be transmitted.
*  Return Value        - CAN_OK, CAN_NOT_OK, CAN_BUSY
*
* \seealso             CAN-API description
* \usedresources
***************************************************************************************************
*/
FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_Write (VAR(Can_HwHandleType,AUTOMATIC) Hth_uo,CONSTP2CONST(Can_PduType,AUTOMATIC,CANDRV_APPL_DATA) PduInfo_cpcst)
{
    VAR(uint32, AUTOMATIC) bufferNo_u32;                                         /* Buffer Number*/
    VAR(uint32, AUTOMATIC) mirrorMOFCR_u32;                                      /* temporary Mofcr register*/
    VAR(uint32, AUTOMATIC) tmpMOAR_u32;                                          /* temporary Moar Register*/
    #if (RBA_CAN_FDCAN)

    VAR(uint32, AUTOMATIC) idx_u32;                                              /* Counter */
    volatile P2VAR(uint32, AUTOMATIC, AUTOMATIC) adData_pvu32;                   /* Data pointer to the DATA registers */
    VAR(uint8, AUTOMATIC) dataWords_u8;                                         /* Number of words (32bits) of data to be written in the register */
    VAR(uint32, AUTOMATIC) msgData_u32[16];                                      /*Local Variable to hold data bytes if FD is enabled*/

    #else
    VAR(uint32, AUTOMATIC) msgData_u32[2];                                       /*Local Variable to hold data bytes if FD is disabled*/
    #endif
    P2CONST(Can_HardwareHandleType_tst, AUTOMATIC, CANDRV_CFG_CONST) hoh_pst;    /* Message Configuration structure */
    P2VAR(rba_Can_Reg_MsgObj_tst, AUTOMATIC, AUTOMATIC) msgObj_pst;              /* Message object structure */
    P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst;                 /* Base address pointer*/
    VAR(uint8, AUTOMATIC) tempDlc_u8;                                            /* Data byte length*/
    VAR(uint8, AUTOMATIC) msgDlc_u8;                                             /* Encoded value of DLC to be transmitted on CAN frame*/
    Can_ReturnType status_en = CAN_BUSY;
    P2VAR(uint8, AUTOMATIC, AUTOMATIC) sduData_pvu8;                             /*pointer to the sdu in PduInfo_cpcst*/
    P2VAR(uint32, AUTOMATIC, AUTOMATIC) sduData_pvu32;                            /*pointer to the sdu in PduInfo_cpcst type casted to word pointer*/
    hoh_pst   = &(rba_CanDrvConfigPtr_pcst->ControllerConfig->HardwareHandle_pcst[Hth_uo]); /* Address of Msg structure */

    bufferNo_u32     =(rba_Can_MsgBuffer_au8[Hth_uo]);         /* Find Buffer number */

    if(hoh_pst->Mcan_Support_u8 == RBA_CAN_MCAN_SUPPORT)
    {
        BaseAddressPtr_pst = rba_Can_BaseAddress_cpst;
    }
    else
    {
        BaseAddressPtr_pst = rba_Can_BaseAddress_Mcanr_cpst;
    }

    msgObj_pst = &(BaseAddressPtr_pst->MO[bufferNo_u32]);      /* Address to Msg object*/

    /*Report DET error if more than 8 data bytes is requested for a standard message object and DET switch is ON*/
    RBA_CAN_DET_REPORT_ERROR_NOTOK((((msgObj_pst->MOFCR & RBA_CAN_REG_MOFCR_MMC_STD) == RBA_CAN_RESET_VALUE)  && (PduInfo_cpcst->length > RBA_CAN_MAX_DATA_LENGTH_NFD)),
                                   CAN_INSTANCE_ID,RBA_CAN_APIID_WRITE, RBA_CAN_E_PARAM_DLC )

    /*Report DET error if more than 64 data bytes is requested for either a standard message object OR FD message object and DET switch is ON*/
    RBA_CAN_DET_REPORT_ERROR_NOTOK((PduInfo_cpcst->length > RBA_CAN_MAX_DATA_LENGTH_FD),
                                   CAN_INSTANCE_ID,RBA_CAN_APIID_WRITE, RBA_CAN_E_PARAM_DLC )

    SchM_Enter_Can_Tx_NoNest(); /* protection needed to access the shared field */

    /* Check whether the requested buffer is free, */
    if(((msgObj_pst->MOCTR & RBA_CAN_REG_MOCTR_TXRQ ) != RBA_CAN_REG_MOCTR_TXRQ) && (Can_MsgStatus_MP[Hth_uo] == RBA_CAN_RESET_VALUE))
    {
        status_en = CAN_OK;

        /*Update the Global variable as configured */
        Can_MsgStatus_MP[Hth_uo] = RBA_CAN_TX_CONFIGURED;
    }

    /* Enable all CPU interrupts.*/
    SchM_Exit_Can_Tx_NoNest(); /* protection needed to access the shared field */

    if(status_en == CAN_OK)
    {
        /*Copy Txpduid to Global Variable*/
        rba_Can_TxpduID_uo[hoh_pst->Handle_uo]=PduInfo_cpcst->swPduHandle;

        /* Clear MSG valid bit */
        /* Clear previous  transmission sucessfull bit(TXPND bit) */
        /* Set NEWDAT */
        msgObj_pst->MOCTR = (RBA_CAN_REG_MOCTR_MSGVAL | RBA_CAN_REG_MOCTR_NEWDAT_SET) ;

        /* Transmit the Identifier passed by CanIf */
        /* Read the value */
        tmpMOAR_u32 = msgObj_pst->MOAR;

        /* Check whether  MsgID  Standard ID */
        if(hoh_pst->Idtype_u8 ==(uint8)CAN_STD)
        {
            /* Copy  MsgID to the temp variable */
            tmpMOAR_u32= ((tmpMOAR_u32 & (~((uint32)RBA_CAN_STD_ID_MASK << RBA_CAN_ID_MASK)))|((uint32)(PduInfo_cpcst->id) << RBA_CAN_ID_MASK));
        }
        else /*The Identifier is Extended Identifier */
        {
            /* Copy  MsgID to the temp variable */
            tmpMOAR_u32= ((tmpMOAR_u32 & (~(uint32)RBA_CAN_EXD_ID_MASK)) |PduInfo_cpcst->id);
        }
        /* Update MOAR Register */
        msgObj_pst->MOAR = tmpMOAR_u32;

        /*Store the lenght of data bytes to local variable tempDlc_u8*/
        tempDlc_u8 = PduInfo_cpcst->length;

        if(((msgObj_pst->MOFCR & RBA_CAN_REG_MOFCR_MMC_STD) == RBA_CAN_RESET_VALUE)  && (tempDlc_u8 > RBA_CAN_MAX_DATA_LENGTH_NFD))
        {
            /* If the request for length(For Tx) is greater than 8 data bytes for standard message object then limit it to 8*/
            tempDlc_u8 = RBA_CAN_MAX_DATA_LENGTH_NFD;
        }
        else if(((msgObj_pst->MOFCR & RBA_CAN_REG_MOFCR_MMC_STD) == RBA_CAN_REG_MOFCR_MMC_FD)  && (tempDlc_u8 > RBA_CAN_MAX_DATA_LENGTH_FD))
        {
            /* If the request for length(For Tx) is greater than 64 data bytes for FD message object then limit it to 64*/
            tempDlc_u8 = RBA_CAN_MAX_DATA_LENGTH_FD;
        }
        else
        {
            /*do nothing and retain the same value for tempDlc_u8*/
        }

        /*Retrieve the encoded value of 4 bit DLC to be transmitted on CAN frame*/
        msgDlc_u8 = rba_Can_Length2Dlc_au8[tempDlc_u8];

        /*Clear the previous DLC code*/
        mirrorMOFCR_u32 = msgObj_pst->MOFCR;

        /*Clear the previous DLC code*/
        mirrorMOFCR_u32 =((mirrorMOFCR_u32 & ~((uint32) RBA_CAN_DLC_LEN_MASK << RBA_CAN_DLC_PANCTR_MASK)) |((uint32)msgDlc_u8 << RBA_CAN_DLC_PANCTR_MASK)) ;

        /* Update MOFCR Register */
        msgObj_pst->MOFCR = mirrorMOFCR_u32;

        /*Get the sdu data pointer in the PduInfo_cpcst*/
        sduData_pvu8 = PduInfo_cpcst->sdu ;

        #if (RBA_CAN_FDCAN)
        /* Retrieve the Number of words(32 bits) of data to be written in the register. */
        dataWords_u8 = rba_Can_Dlc2LengthInWords_au8[msgDlc_u8];
        #endif

        /*Check if the address in pointer sduData_pvu8 is word alligned. If yes do Word copy to reduce runtime. Else do Byte Copy.*/
        /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required to check if the data pointer PduInfo_cpcst->sdu address is word aligned. */
        if (((uint32)sduData_pvu8 & RBA_CAN_MOD_BY_FOUR) != RBA_CAN_RESET_VALUE)
        {
            /*If address is not word alligned or DLC other than 8, do byte copy. This is a more probable condition and hence placed in the 'if' block*/
            /* MR12 RULE 11.3 VIOLATION: Warning is "Not Critical" because msgData_u32 is a local pointer variable whose alignment and memory allocation is ascertained. */
            rba_BswSrv_MemCopy8((uint8 *)msgData_u32, sduData_pvu8, tempDlc_u8);
        }

        else
        {
            /* MR12 RULE 11.5 VIOLATION : Warning is "Not Critical" because Data alignment is checked before using this pointer. The pointer cast is required here for performing Word copy of data.*/
            sduData_pvu32 = (uint32 *)(void *)sduData_pvu8;
            #if (RBA_CAN_FDCAN)
            /*If FD CAN is enabled, copy all data words */
            for(idx_u32=0;idx_u32<(uint32)dataWords_u8;idx_u32++)
            {
                *(msgData_u32 + idx_u32) = *(sduData_pvu32 + idx_u32);
            }
            #else
            /*If FD CAN is not enabled, just copy 2 data words (8 bytes) */
            *(msgData_u32) = *(sduData_pvu32);
            *(msgData_u32 + RBA_CAN_INCREMENT_ONE) = *(sduData_pvu32 + RBA_CAN_INCREMENT_ONE);
            #endif
        }

        /*Copy first 8 bytes to DATA registers from local array msgData_u32*/
        /* MR12 RULE 9.1 VIOLATION: Warning is "Not Critical". msgData_u32 is declared at this point. */
        (msgObj_pst->MODATAL) = *(msgData_u32);                          /*Copy first 4 bytes of data to MODATAL*/
        (msgObj_pst->MODATAH) = *(msgData_u32 + RBA_CAN_INCREMENT_ONE);  /*Copy next 4 bytes of data to MODATAH*/

        #if (RBA_CAN_FDCAN)
        /*If FD CAN is enabled , copy the remaining bytes to the extended DATA registers*/
        if(tempDlc_u8 > RBA_CAN_MAX_DATA_LENGTH_NFD)
        {
            VAR(uint32, AUTOMATIC) len_copy1_u32;  /*Variable which holds the number of data bytes/ data words to be copied for Bottom pointer(9 to 36 data bytes) buffer number's extended data register*/
            VAR(uint32, AUTOMATIC) len_copy2_u32;  /*Variable which holds the number of data bytes/ data words to be copied for Top pointer(37 to 64 data bytes) buffer number's extended data registers*/

            if(dataWords_u8 > RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD)
            {
                len_copy1_u32 = RBA_CAN_MAX_DATA_LENGTH_BOT_FD_IN_WORD;
                len_copy2_u32 = dataWords_u8 - RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD;
            }
            else
            {
                len_copy1_u32 = dataWords_u8 - RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD;
                len_copy2_u32 = RBA_CAN_RESET_VALUE;
            }

            /* Get the base address of Data Registers to store the next 8 to 36 databytes*/
            adData_pvu32 = &(BaseAddressPtr_pst->MO[hoh_pst->Buffer_Bot_u8].MOFCR);

            for(idx_u32=0;idx_u32<len_copy1_u32;idx_u32++)
             {
               /* Copy Data to the buffer */
               *(adData_pvu32 +idx_u32) = *(msgData_u32 +idx_u32 + RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD);
             }

            /* Get the base address of Data Registers to store the last 36 to 64 data bytes*/
            adData_pvu32 = &(BaseAddressPtr_pst->MO[hoh_pst->Buffer_Top_u8].MOFCR);

            for(idx_u32=0;idx_u32<len_copy2_u32;idx_u32++)
             {
               /* Copy Data to the buffer */
               *(adData_pvu32 +idx_u32) = *(msgData_u32 +idx_u32 + RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD);
             }

        }
        #endif

        /*Set MSGVAL and TXRQ */
        msgObj_pst->MOCTR = (RBA_CAN_REG_MOCTR_MSGVAL_SET | RBA_CAN_REG_MOCTR_TXRQ_SET);

        #if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
        rba_Can_Debug_Variables_st.rba_Can_Write_OK_Ctr_u32++;/*Increment Counter Variable*/
        #endif
    }
    #if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
    else
    {
        rba_Can_Debug_Variables_st.rba_Can_Write_Busy_Ctr_u32++; /*Increment Counter variable*/
    }
    #endif

    return status_en;
}

#define RBA_CAN_STOP_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

/**
***************************************************************************************************
* rba_Can_PolingProcessing_Tx - This functions will check the status of Message and call
*                               corresponding Callback functions if the message is sucessfully
*                               transmitted on the bus
*
* \seealso             CAN-API description
* \usedresources
***************************************************************************************************
*/
#if (CAN_TX_PROCESSING == CAN_AR_POLLING)
FUNC(void, CAN_CODE) rba_Can_PolingProcessing_Tx(void)
{
    VAR(uint32, AUTOMATIC) bufferNo_u32;
    VAR(uint32, AUTOMATIC) msgObjCTRreg_u32;                            /*Temp. MSGCTR Reg. Value */
    VAR(uint16, AUTOMATIC) index_u16;
    P2VAR(rba_Can_Reg_MsgObj_tst, AUTOMATIC, AUTOMATIC) msgObj_pst;
    uint16 rba_Can_Tx_Poll_Handles_u16;                                 /*Variable to hold the number of Polling Tx handles in current configuration*/
    VAR(PduIdType,AUTOMATIC) local_Tx_Pdu_id_u16;                       /*Local variable to hold Tx pdu id*/
    P2CONST(Can_HardwareHandleType_tst, AUTOMATIC, CANDRV_CFG_CONST) hoh_pst; /* Message Configuration structure */
    P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst;        /*Base address pointer*/

    rba_Can_Tx_Poll_Handles_u16 = rba_Can_PBPtr_pcst->Number_TxPollHandles_u16;

    for(index_u16 = 0; index_u16 < rba_Can_Tx_Poll_Handles_u16; index_u16++)
    {
        /*Check the message is configured for Tx*/
        if(Can_MsgStatus_MP[index_u16] == (uint8)RBA_CAN_TX_CONFIGURED)
        {
            hoh_pst = &(rba_CanDrvConfigPtr_pcst->ControllerConfig->HardwareHandle_pcst[index_u16]); /* Address of Msg structure */

            if(hoh_pst->Mcan_Support_u8 == RBA_CAN_MCAN_SUPPORT)
            {
                BaseAddressPtr_pst = rba_Can_BaseAddress_cpst;
            }
            else
            {
                BaseAddressPtr_pst = rba_Can_BaseAddress_Mcanr_cpst;
            }

            /* Buffer number */
            bufferNo_u32     = rba_Can_MsgBuffer_au8[index_u16];

            /* Address of Messageobject structure  */
            msgObj_pst       = &(BaseAddressPtr_pst->MO[bufferNo_u32]);

            msgObjCTRreg_u32 = msgObj_pst->MOCTR;

            /* Check for pending confirmation */
            if((msgObjCTRreg_u32 & RBA_CAN_REG_MOCTR_TXPND )== RBA_CAN_REG_MOCTR_TXPND )
            {
                /*save the pdu id in local variable before reseting the Can_MsgStatus_MP flag */
                local_Tx_Pdu_id_u16 = rba_Can_TxpduID_uo[index_u16];

                /* Reset  Transmit Pending  bit */
                msgObj_pst->MOCTR = RBA_CAN_REG_MOCTR_TXPND;

                /*Reset the Tx configured bit*/
                Can_MsgStatus_MP[index_u16] = RBA_CAN_RESET_VALUE;

                CanIf_TxConfirmation(local_Tx_Pdu_id_u16);

                #if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
                rba_Can_Debug_Variables_st.rba_Can_Polling_Tx_Ctr_u32++;/*Increment Counter Variable*/
                #endif
            }
        }
    }
}
#endif

/**
***************************************************************************************************
* rba_Can_BusErrorHandler - This functions will check the whether the node is Busoff and Invoke the
*                           the  Callback function
*
* \seealso             CAN-API description
* \usedresources
***************************************************************************************************
*/

FUNC(void,CAN_CODE) rba_Can_BusErrorHandler(CONST(uint8,AUTOMATIC) Controller_u8)
{
    VAR(uint32, AUTOMATIC) nodeSTreg_u32    ;  /*Copy of Node Status Register        */
    VAR(uint32, AUTOMATIC) nodeCRreg_u32    ;  /*Copy of Node Control Register       */
    volatile uint32 *NodePtr_pvu32;

    /* Initialize the Node  */
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
                                  specific register structure type */
    NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[Controller_u8].HwNodeId_u8]))->NSR);

    /*Copy Node Status to Local Variable */
    nodeSTreg_u32 =*NodePtr_pvu32;

    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
                                  specific register structure type */
    NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[Controller_u8].HwNodeId_u8]))->NCR);

    /*Copy Node Control Value to Local Variable */
    nodeCRreg_u32 = *NodePtr_pvu32;

    if (((nodeSTreg_u32 & RBA_CAN_REG_NSR_BOFF) == RBA_CAN_REG_NSR_BOFF) || (((nodeCRreg_u32 & RBA_CAN_REG_NCR_INIT) == RBA_CAN_REG_NCR_INIT) &&
        (rba_Can_Status_ast[Controller_u8].ControllerState_en == CANIF_CS_STARTED)))
    {
        /* todo: read err counters and correctly classify the bus error (boff, err passive)*/

        /* Transit to STOPPED mode */
        SchM_Enter_Can_StartStop_NoNest(); /* protection needed to access the shared field */
        rba_Can_Status_ast[Controller_u8].ControllerState_en = CANIF_CS_STOPPED;
        SchM_Exit_Can_StartStop_NoNest(); /* protection needed to access the shared field */

        /* Inform CanIf */
        CanIf_ControllerBusOff(Controller_u8);
    }
    #if (CAN_ERRORPASSIVE_SUPPORT == STD_ON)
    else if ((rba_CanDrvConfigPtr_pcst->CanIf_ControllerErrorPassive != NULL_PTR) &&
            ((nodeSTreg_u32 & RBA_CAN_REG_NSR_EWRN) ==  RBA_CAN_REG_NSR_EWRN))
    {
        /*Invoke Error passive call back function*/
        (rba_CanDrvConfigPtr_pcst->CanIf_ControllerErrorPassive)(Controller_u8);
    }
    #endif
    else
    {
        /* No bus error or error passive. Nothing to do */
    }
}


/**
***************************************************************************************************
* rba_Can_PolingProcessing_Rx - This functions will check the whether the new Message is arrived
*                               and call the  Callback function
*
* \seealso             CAN-API description
* \usedresources
***************************************************************************************************
*/
#if (CAN_RX_PROCESSING == CAN_AR_POLLING)
FUNC(void,CAN_CODE) rba_Can_PolingProcessing_Rx(void)
{
    P2CONST(Can_HardwareHandleType_tst, AUTOMATIC, CANDRV_CFG_CONST) hoh_pst;
    P2VAR(rba_Can_Reg_MsgObj_tst, AUTOMATIC, AUTOMATIC) msgObj_pst; /* Message object structure */
    VAR(uint32, AUTOMATIC) index_u32;
    VAR(uint32, AUTOMATIC) msgId_u32;
    VAR(uint8, AUTOMATIC) msgDlc_u8;
    #if (RBA_CAN_FDCAN)
    VAR(uint32, AUTOMATIC) idx_u32=0;           /* Counter */
    volatile P2VAR(uint32, AUTOMATIC, AUTOMATIC) data_pvu32;   /* Data pointer*/
    VAR(uint8, AUTOMATIC) dataWords_u8;         /* Number of words (32bits) of data to be written in the register */
    VAR(uint32, AUTOMATIC) msgData_u32[16];       /*Variable to hold data bytes if FD is enabled*/
    #else
    VAR(uint32, AUTOMATIC) msgData_u32[2];        /*Variable to hold data bytes if FD is disabled*/
    #endif
    VAR(uint8, AUTOMATIC) tempDlc_u8;
    VAR(uint32, AUTOMATIC) tmp_MOCTR_u32 ;      /* Temporary MOCTR Value*/
    VAR(uint32, AUTOMATIC) bufferNo_u32;        /* Buffer number */

    VAR(uint32, AUTOMATIC) tempMOAR_u32;        /* Temporary MOAR reg. Value */
    VAR(uint8, AUTOMATIC)  cnt_read_u8;         /* Counter for number of  tries to Read Message Object Buffer if
                                                   Data is overwritten by Can Controller while Copying */
    uint16 rba_Can_Tx_Handles_u16;              /*Variable to hold the number of Tx handles in current configuration*/
    uint16 rba_Can_Rx_Poll_Handles_u16;         /*Variable to hold the number of (Tx handles + Rx polling handles) in current configuration*/
    P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst; /*Base address pointer*/
    P2CONST(uint8, AUTOMATIC, AUTOMATIC) CanSduPtr_u8;/*CAN message data pointer to provide in CanIf_RxIndication*/


    rba_Can_Tx_Handles_u16 = rba_Can_PBPtr_pcst->Number_TxHandles_u16;

    rba_Can_Rx_Poll_Handles_u16 = (rba_Can_PBPtr_pcst->Number_TxHandles_u16 + rba_Can_PBPtr_pcst->Number_RxPollHandles_u16);

    for(index_u32=rba_Can_Tx_Handles_u16; index_u32 < rba_Can_Rx_Poll_Handles_u16; index_u32++)
    {

        bufferNo_u32     = rba_Can_MsgBuffer_au8[index_u32];        /* Find Buffer number */

        hoh_pst   =  &(rba_CanDrvConfigPtr_pcst->ControllerConfig->HardwareHandle_pcst[index_u32]);

        if(hoh_pst->Mcan_Support_u8 == RBA_CAN_MCAN_SUPPORT)
        {
            BaseAddressPtr_pst = rba_Can_BaseAddress_cpst;
        }
        else
        {
            BaseAddressPtr_pst = rba_Can_BaseAddress_Mcanr_cpst;
        }

        msgObj_pst = &(BaseAddressPtr_pst->MO[bufferNo_u32]);      /* Pointer to Msg object */

        /* Check whether the message new data bit is set */
        if ( RBA_CAN_REG_MOCTR_NEWDAT == (msgObj_pst->MOCTR & RBA_CAN_REG_MOCTR_NEWDAT))
        {
            /* Disable all CPU interrupts. Interrupts routed to the PCP are not effected.*/
            SchM_Enter_Can_Rx_NoNest(); /* protection needed to access the shared field */

            cnt_read_u8 = 0;

            do
            {
                /* Clear NewDat */
                msgObj_pst->MOCTR = RBA_CAN_REG_MOCTR_NEWDAT ;

                /* Copy Data length from buffer ->msgDlc */
                msgDlc_u8=(uint8)(msgObj_pst->MOFCR >> RBA_CAN_DLC_PANCTR_MASK);

                if(((msgObj_pst->MOFCR & RBA_CAN_REG_MOFCR_MMC_STD) == RBA_CAN_RESET_VALUE)  && (msgDlc_u8 > RBA_CAN_MAX_DATA_LENGTH_NFD))
                {
                    /* If the received length is greater than 8 data bytes for standard message object then limit it to 8*/
                    msgDlc_u8 = RBA_CAN_MAX_DATA_LENGTH_NFD;
                }

                /*Decode the 4 bit DLC value received via CAN frame for retrieving the actual number of datta bytes to be copied*/
                tempDlc_u8   = rba_Can_Dlc2Length_au8[msgDlc_u8];

                *(msgData_u32) = (msgObj_pst->MODATAL);                              /*Copy MODATAL to the data array*/
                *(msgData_u32 + RBA_CAN_INCREMENT_ONE) = (msgObj_pst->MODATAH);      /*Copy MODATAH to the data array*/

                #if (RBA_CAN_FDCAN)
                /*retrieve the number of data words to be copied*/
                dataWords_u8 = rba_Can_Dlc2LengthInWords_au8[msgDlc_u8];

                if(dataWords_u8 > RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD)
                {
                   VAR(uint32, AUTOMATIC) len_copy1_u32;  /*Variable which holds the number of data words(32bits) to be copied for Bottom pointer(9 to 36 data bytes) buffer number's extended data register*/
                   VAR(uint32, AUTOMATIC) len_copy2_u32;  /*Variable which holds the number of data words(32bits) to be copied for Top pointer(37 to 64 data bytes) buffer number's extended data registers*/

                   if(dataWords_u8 > RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD)
                   {
                      len_copy1_u32 = RBA_CAN_MAX_DATA_LENGTH_BOT_FD_IN_WORD;
                      len_copy2_u32 = dataWords_u8 - RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD;
                   }
                   else
                   {
                      len_copy1_u32 = dataWords_u8 - RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD;
                      len_copy2_u32 = RBA_CAN_RESET_VALUE;
                   }

                   /* Retrieve the base address of CAN registers used to store the data bytes from 8 to 36 of an FD Can messages */
                   data_pvu32 = &(BaseAddressPtr_pst->MO[hoh_pst->Buffer_Bot_u8].MOFCR);

                   for(idx_u32=0;idx_u32<len_copy1_u32;idx_u32++)
                   {
                       /* Copy Data to the buffer */
                       *(msgData_u32 + idx_u32 + RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD) = *(data_pvu32 +idx_u32);
                   }

				  /* Retrieve the base address of CAN registers used to store the data bytes from 36 to 64 of an FD Can messages */
                   data_pvu32 = &(BaseAddressPtr_pst->MO[hoh_pst->Buffer_Top_u8].MOFCR);

                   for(idx_u32=0;idx_u32<len_copy2_u32;idx_u32++)
                   {
                      /* Copy Data to the buffer */
                       *(msgData_u32 + idx_u32 + RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD) = *(data_pvu32 +idx_u32);
                   }
                }
                #endif

                /* Copy ID form Buffer to temporary variable */
                tempMOAR_u32 = msgObj_pst->MOAR;

                if((msgObj_pst->MOAR & RBA_CAN_REG_MOAR_IDE_EXD)==RBA_CAN_REG_MOAR_IDE_EXD)
                {
                    /*Reset MIDE bit and take only msgID*/
                    msgId_u32=(tempMOAR_u32 & (uint32)RBA_CAN_EXD_ID_MASK);
                }
                else
                {
                    /*Reset MIDE bit and take only msgID*/
                    msgId_u32=((tempMOAR_u32 & (uint32)RBA_CAN_EXD_ID_MASK) >> RBA_CAN_ID_MASK);
                }

                /* Update FDF bit to message ID which needs to be given to upper layer(CanIf) during Rx indication
                   If the CanIdtype is of unit32 type then FD or Non FD information is provided by 30th bit
                   If the CanIdtype is of unit16 type then FD or Non FD information is provided by 14th bit*/
                #if(CAN_EXTENDED_ID == STD_ON)
                msgId_u32 |= (((msgObj_pst->MOFCR) & RBA_CAN_REG_MOFCR_FDF) << RBA_CAN_FD_CLSC_EXT_OFFSET);
                #else
                msgId_u32 |= (((msgObj_pst->MOFCR) & RBA_CAN_REG_MOFCR_FDF) << RBA_CAN_FD_CLSC_STD_OFFSET);
                #endif

                /* Increment the  Read Try Counter */
                cnt_read_u8++ ;

                /* Make a Local Copy of NEWDAT for Data Consistency */
                tmp_MOCTR_u32 = msgObj_pst->MOCTR;
            }
            /* Check to Ensure that while Copying the Data from Message Object Control Register to
               Local Memory, the Message Object is not overwritten by CAN Controller.  If it is
               overwritten, then this Loop, Resets the NEWDAT bit and tries to read the Message Object
               Register again for a Maximum number of 3 times. In case of eventual failure,
                return value of  CAN_RX_DATA_CORRUPT is passed
            */
            while(      ((tmp_MOCTR_u32 & (RBA_CAN_REG_MOCTR_NEWDAT|RBA_CAN_REG_MOCTR_RXUPD)) != RBA_CAN_RESET_VALUE)
                     &&  (cnt_read_u8 <= RBA_CAN_RX_RETRY)
                  );

            /* Clear  Receive sucessfull bit RXPND bit */
            msgObj_pst->MOCTR = (RBA_CAN_REG_MOCTR_RXPND);

            SchM_Exit_Can_Rx_NoNest(); /* protection needed to access the shared field */

            /* MR12 RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here as Autosar dictates the data pointer passed in CanIf_RxIndication should be a (uint8 *) type */
            CanSduPtr_u8 = (const uint8 *)msgData_u32 ;

            /*Message is sucessfully received on the bus */
            CanIf_RxIndication( hoh_pst->CanIfHrh_uo,(Can_IdType)msgId_u32,tempDlc_u8,CanSduPtr_u8);

            #if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
			rba_Can_Debug_Variables_st.rba_Can_Polling_Rx_Ctr_u32++;  /*Increment Counter Variable*/
            #endif
        }
    }
}
#endif

#define RBA_CAN_STOP_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"
/******ISRs ******/
/*The below API's under this block are placed under SPRAM section since all API's related to ISR's*/
/**
***************************************************************************************************
* rba_Can_Transfer_ISR_MCAN - Interrupt Service routine for Transmission/Reception for all
*                             MCAN nodes. This function is ISR for transmission of a
*                             message/reception of message and is invoked by CPU on sucessfull
*                             transmit/reception if interrupt is enabled and it services all the
*                             pending interrupts for all the MCAN nodes and invokes the callback
*                             function configured.
*
* \param
* \seealso
* \usedresources
***************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_Transfer_ISR_MCAN(void)
{
  #ifdef RBA_CAN_MCAN
  if(rba_Can_PBPtr_pcst->Number_TxHandles_MCAN_u16 != 0)
  {
    rba_Can_Tx_Isr(rba_Can_BaseAddress_cpst, rba_Can_MsgInBuffer_au32, rba_Can_Tx_Handle_Mspnd_u8, rba_Can_Tx_Handle_Bit_Offset_u32);
  }

    rba_Can_Rx_Isr(rba_Can_BaseAddress_cpst, rba_Can_MsgInBuffer_au32, rba_Can_Tx_Handle_Mspnd_u8, rba_Can_Tx_Handle_Bit_Offset_u32, rba_Can_PBPtr_pcst->Number_TxHandles_MCAN_u16);
  #endif
}

/**
***************************************************************************************************
* rba_Can_Transfer_ISR_MCANR - Interrupt Service routine for Transmission/Reception for all
*                             MCANR nodes. This function is ISR for transmission of a
*                             message/reception of message and is invoked by CPU on sucessfull
*                             transmit/reception if interrupt is enabled and it services all the
*                             pending interrupts for all the MCANR nodes and invokes the callback
*                             function configured.
*
* \param
* \seealso
* \usedresources
***************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_Transfer_ISR_MCANR(void)
{
  #ifdef RBA_CAN_MCANR
    if(rba_Can_PBPtr_pcst->Number_TxHandles_MCANR_u16 != 0)
    {
      rba_Can_Tx_Isr(rba_Can_BaseAddress_Mcanr_cpst, rba_MCanr_MsgInBuffer_au32, rba_MCanr_Tx_Handle_Mspnd_u8, rba_MCanr_Tx_Handle_Bit_Offset_u32);
    }

      rba_Can_Rx_Isr(rba_Can_BaseAddress_Mcanr_cpst, rba_MCanr_MsgInBuffer_au32, rba_MCanr_Tx_Handle_Mspnd_u8, rba_MCanr_Tx_Handle_Bit_Offset_u32, rba_Can_PBPtr_pcst->Number_TxHandles_MCANR_u16);
  #endif
}

/**
***************************************************************************************************
* rba_Can_Tx_Isr -   This API is invoked whenever interrupt occurs on MCAN or MCANR Nodes
*                    after successful transmission of message on message objects
*                    configured in Interrupt mode
*
* \param BaseAddressPtr_pst          - Base address pointer for wither MCAN or MCANR+ controller
* \param rba_Can_TxPduId_Ptr_pu32    - Pointer to variable which returns the handle number by taking
*                                      buffer number as input
* \param rba_Can_Tx_MSPND_u8         - MSPND index variabele
* \param rba_Can_Tx_MSPND_Offset_u32 - MSPND offset value
* \seealso
* \usedresources
***************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_Tx_Isr (P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst, P2CONST(uint32,AUTOMATIC,CAN_VAR) rba_Can_TxPduId_Ptr_pu32,
                                    VAR(uint8, AUTOMATIC) rba_Can_Tx_MSPND_u8, VAR(uint32, AUTOMATIC) rba_Can_Tx_MSPND_Offset_u32)
{
#if(CAN_TX_INTERRUPT == STD_ON)
    /*Start of run time measurement*/
    TIMETRACK_START()

    P2VAR(rba_Can_Reg_MsgObj_tst, AUTOMATIC, AUTOMATIC) msgObj_pst;      /* Message object pointer structure */
    VAR(uint32, AUTOMATIC) msgIndex_u32;                                /* Temp Message Index Variable*/
    VAR(uint32, AUTOMATIC) idx_u32;                                     /* Counter*/
    VAR(uint32, AUTOMATIC) numBuffer_u32=0;                             /* Buffer number */
    VAR(uint32, AUTOMATIC) msgPnd_u32;                                  /* Temp Message pending Variable */
    VAR(uint32, AUTOMATIC) msgHandle_u32;                               /* CAN message Handle */
    VAR(PduIdType,AUTOMATIC) local_Tx_Pdu_id_u16;                       /*Local variable to hold Tx pdu id*/

    /*Transmit Interrupt is set in MSID registers beginning from 0th index */
    for(idx_u32=0;idx_u32<=rba_Can_Tx_MSPND_u8;idx_u32++)
    {
        /* Copy Index to a local variable */
        msgPnd_u32= BaseAddressPtr_pst->MSPND[idx_u32];

        /*Mask the msgPnd_u32 value to get only TX interrupts*/
        if(idx_u32 == rba_Can_Tx_MSPND_u8)
        {
            msgPnd_u32 = ((~(uint32)rba_Can_Tx_MSPND_Offset_u32) & msgPnd_u32 );
        }
        /*check whether the msgpnd has valid value*/
        if(msgPnd_u32 !=(uint32)RBA_CAN_REG_MSPND_RESET)
        {
            /* Service all the pending transmit Interrupts*/
            msgIndex_u32 = rba_Can_FindFirstInterrupt(msgPnd_u32);

            /* Check whether the msgindex is <= 31 */
            while(msgIndex_u32 !=(uint32)RBA_CAN_MSPND_REG_SIZE)
            {
                /*Calculate Buffer Number from Index Value*/
                numBuffer_u32=(msgIndex_u32+(RBA_CAN_MSPND_REG_SIZE * idx_u32)) ;

                /*Find Message handle */
                msgHandle_u32= rba_Can_TxPduId_Ptr_pu32[numBuffer_u32];

                /*Initialize the Message Object */
                msgObj_pst = &(BaseAddressPtr_pst->MO[numBuffer_u32]);

                /* Reset  Transmit Pending  bit */
                msgObj_pst->MOCTR = RBA_CAN_REG_MOCTR_TXPND;

                /* Reset Message Pending Bit */
                msgPnd_u32 &= ~(uint32)(RBA_CAN_REG_MSPND_SET<< msgIndex_u32);

                /*Clear the MsgPending Register*/
                BaseAddressPtr_pst->MSPND[idx_u32] = ~(uint32)(RBA_CAN_REG_MSPND_SET<< msgIndex_u32);

                /*save the pdu id in local variable before reseting the Can_MsgStatus_MP flag */
                local_Tx_Pdu_id_u16 = rba_Can_TxpduID_uo[msgHandle_u32];

                /*Reset the Tx configured bit */
                Can_MsgStatus_MP[msgHandle_u32] =(uint8) RBA_CAN_RESET_VALUE;

                CanIf_TxConfirmation(local_Tx_Pdu_id_u16);

                /* Service all the pending transmit Interrupts*/
                /* Check whether the msgindex is <= 31 */
                msgIndex_u32 = rba_Can_FindFirstInterrupt(msgPnd_u32);

               #if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
                rba_Can_Debug_Variables_st.rba_Can_Tx_Isr_Ctr_u32++;    /*Increment Counter Variable*/
               #endif
            }
        }

    }

    /*End of run time measurement*/
    TIMETRACK_FINISH(RBA_CANFUNC_TX_ISR)
#else
    (void)BaseAddressPtr_pst;
    (void)rba_Can_TxPduId_Ptr_pu32;
    (void)rba_Can_Tx_MSPND_u8;
    (void)rba_Can_Tx_MSPND_Offset_u32;
#endif
}

/**
***************************************************************************************************
* rba_Can_Rx_Isr -   This API is invoked whenever interrupt occurs on MCAN or MCANR Nodes
*                    after successful reception of message on message objects
*                    configured in Interrupt mode
*
* \param BaseAddressPtr_pst          - Base address pointer for wither MCAN or MCANR+ controller
* \param rba_MCanr_TxPduId_Ptr_pu32  - Pointer to variable which returns the handle number by
*                                      taking buffer number as input
* \param rba_Can_Rx_MSPND_u8         - MSPND index variabele
* \param rba_Can_Rx_MSPND_Offset_u32 - MSPND offset value
* \param rba_Can_Tx_Handles_Count_u16- Tx handles count
* \seealso
* \usedresources
***************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_Rx_Isr(P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst, P2CONST(uint32,AUTOMATIC,CAN_VAR) rba_MCanr_TxPduId_Ptr_pu32,
                                   VAR(uint8, AUTOMATIC) rba_Can_Rx_MSPND_u8, VAR(uint32, AUTOMATIC) rba_Can_Rx_MSPND_Offset_u32, VAR(uint16, AUTOMATIC) rba_Can_Tx_Handles_Count_u16)
{
#if(CAN_RX_INTERRUPT == STD_ON)
    /*Start of run time measurement*/
    TIMETRACK_START()

    VAR(uint32, AUTOMATIC) msgIndex_u32;           /* Message Index Value*/
    VAR(uint32, AUTOMATIC) idx_u32;                /* Counter Variable */
    VAR(uint32, AUTOMATIC) numBuffer_u32=0;        /* Buffer Number */
    VAR(uint32, AUTOMATIC) msgPnd_u32;             /* Message pending value */
    VAR(uint32, AUTOMATIC) msgId_u32;              /* CAN message Identifier */
    VAR(uint32, AUTOMATIC) tmp_MOCTR_u32 ;         /* Temporary MOCTR Value*/
    VAR(uint32, AUTOMATIC) msgHandle_u32;         /* CAN message Handle  */
    VAR(uint8, AUTOMATIC) cnt_read_u8 = 0;        /* count readout retries */
    VAR(uint8, AUTOMATIC)  msgDlc_u8;             /* CAN message data length */
    VAR(uint8, AUTOMATIC)  tempDlc_u8;            /* Variable to hold DLC during data copy */
    P2CONST(Can_HardwareHandleType_tst, AUTOMATIC, CANDRV_CFG_CONST) msgDetails_pst; /* Message configuration structure */
    P2VAR(rba_Can_Reg_MsgObj_tst, AUTOMATIC, AUTOMATIC) msgObj_pst;                  /* Message Object structure */
    #if (RBA_CAN_FDCAN)
    VAR(uint32, AUTOMATIC) ct_u32;                 /* Counter */
    volatile P2VAR(uint32, AUTOMATIC, AUTOMATIC) data_pvu32;  /* CAN message data pointer */
    VAR(uint8, AUTOMATIC) dataWords_u8;         /* Number of words (32bits) of data to be written in the register */
    VAR(uint32, AUTOMATIC) msgData_u32[16];       /*Variable to hold data bytes if FD is enabled*/
    #else
    VAR(uint32, AUTOMATIC) msgData_u32[2];        /*Variable to hold data bytes if FD is disabled*/
    #endif
    P2CONST(uint8, AUTOMATIC, AUTOMATIC) CanSduPtr_u8; /*CAN message data pointer to provide in CanIf_RxIndication*/


    /*idx: Point the Index to Receive pending Registers */
    for ( idx_u32 = rba_Can_Rx_MSPND_u8; idx_u32 < RBA_CAN_NUM_MSPND_REG; idx_u32++ )
    {
        /* Copy Index to a local variable */
        msgPnd_u32 = BaseAddressPtr_pst->MSPND[idx_u32];

        /*Mask the msgPnd_u32 value to get only RX interrupts*/
        if((idx_u32 == rba_Can_Rx_MSPND_u8) && (rba_Can_Tx_Handles_Count_u16 != RBA_CAN_RESET_VALUE))
        {
                msgPnd_u32 = ((uint32)rba_Can_Rx_MSPND_Offset_u32 & msgPnd_u32 );
        }

        /*check whether the msgpnd has valid value*/
        if(msgPnd_u32 != (uint32)RBA_CAN_REG_MSPND_RESET)
        {
            /* Service all the pending receive Interrupts*/
            msgIndex_u32=rba_Can_FindFirstInterrupt(msgPnd_u32);

            /* Check whether the msgindex is <= 31 */
            while(msgIndex_u32 !=(uint32)RBA_CAN_MSPND_REG_SIZE )
            {
                /*Calculate Buffer Number from Index Value*/
                /* 32 is number of bits per register */
                numBuffer_u32 = msgIndex_u32+(RBA_CAN_MSPND_REG_SIZE * idx_u32) ;

                /*Find Message handle */
                msgHandle_u32 = rba_MCanr_TxPduId_Ptr_pu32[numBuffer_u32];

                /*Initilize Message structure */
                msgDetails_pst = &(rba_CanDrvConfigPtr_pcst->ControllerConfig->HardwareHandle_pcst[msgHandle_u32]);

                /*Initialize the Message Object */
                msgObj_pst = &(BaseAddressPtr_pst->MO[numBuffer_u32]);

                SchM_Enter_Can_Rx_NoNest(); /* protection needed to access the shared field */

                do
                {
                    /* Reset NewData Bit */
                    msgObj_pst->MOCTR = RBA_CAN_REG_MOCTR_NEWDAT ;

                    /* Copy Data length from buffer ->msgDlc */
                    msgDlc_u8 = (uint8)(msgObj_pst->MOFCR >> RBA_CAN_DLC_PANCTR_MASK);

                    if(((msgObj_pst->MOFCR & RBA_CAN_REG_MOFCR_MMC_STD) == RBA_CAN_RESET_VALUE)  && (msgDlc_u8 > RBA_CAN_MAX_DATA_LENGTH_NFD))
                    {
                        /* If the received length is greater than 8 data bytes for standard message object then limit it to 8*/
                        msgDlc_u8 = RBA_CAN_MAX_DATA_LENGTH_NFD;
                    }

                    /*Decode the 4 bit DLC value received via CAN frame for retrieving the actual number of datta bytes to be copied*/
                    tempDlc_u8   = rba_Can_Dlc2Length_au8[msgDlc_u8];

                    /* Copy 8 Data bytes to the buffer */
                    *(msgData_u32)                         = (msgObj_pst->MODATAL);          /*Copy MODATAL to the data array*/
                    *(msgData_u32 + RBA_CAN_INCREMENT_ONE) = (msgObj_pst->MODATAH);          /*Copy MODATAH to the data array*/

                    #if (RBA_CAN_FDCAN)

                    /*retrieve the number of data words to be copied*/
                    dataWords_u8 = rba_Can_Dlc2LengthInWords_au8[msgDlc_u8];

                    if(dataWords_u8 > RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD)
                    {
                       VAR(uint32, AUTOMATIC) len_copy1_u32;  /*Variable which holds the number of data words(32bits) to be copied for Bottom pointer(9 to 36 data bytes) buffer number's extended data register*/
                       VAR(uint32, AUTOMATIC) len_copy2_u32;  /*Variable which holds the number of data words(32bits) to be copied for Top pointer(37 to 64 data bytes) buffer number's extended data registers*/

                       if(dataWords_u8 > RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD)
                       {
                          len_copy1_u32 = RBA_CAN_MAX_DATA_LENGTH_BOT_FD_IN_WORD;
                          len_copy2_u32 = dataWords_u8 - RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD;
                       }
                       else
                       {
                          len_copy1_u32 = dataWords_u8 - RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD;
                          len_copy2_u32 = RBA_CAN_RESET_VALUE;
                       }

                       /* Retrieve the base address of CAN registers used to store the data bytes from 8 to 36 of an FD Can messages */
                       data_pvu32 = &(BaseAddressPtr_pst->MO[msgDetails_pst->Buffer_Bot_u8].MOFCR);

                       for(ct_u32=0;ct_u32<len_copy1_u32;ct_u32++)
                       {
                         /* Copy Data to the buffer */
                           *(msgData_u32 + ct_u32 + RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD) = *(data_pvu32 + ct_u32);
                       }

                       /* Retrieve the base address of CAN registers used to store the data bytes 36 to 64 of an FD Can messages */
                       data_pvu32 = &(BaseAddressPtr_pst->MO[msgDetails_pst->Buffer_Top_u8].MOFCR);

                       for(ct_u32=0;ct_u32<len_copy2_u32;ct_u32++)
                       {
                          /* Copy Data to the buffer */
                           *(msgData_u32 + ct_u32 + RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD) = *(data_pvu32 + ct_u32);
                       }
                    }
                    #endif

                    /* Copy ID form Buffer to msgID */
                    msgId_u32 = msgObj_pst->MOAR;

                    if(RBA_CAN_REG_MOAR_IDE_EXD == (msgObj_pst->MOAR & RBA_CAN_REG_MOAR_IDE_EXD))
                    {
                        msgId_u32 =(msgId_u32 & RBA_CAN_EXD_ID_MASK);
                    }
                    else
                    {
                        /*Reset MIDE bit and take only msgID*/
                        msgId_u32 =((msgId_u32 & RBA_CAN_EXD_ID_MASK)>> RBA_CAN_ID_MASK);
                    }

                    /* Update FDF bit to message ID which needs to be given to upper layer(CanIf) during Rx indication
                       If the CanIdtype is of unit32 type then FD or Non FD information is provided by 30th bit
                       If the CanIdtype is of unit16 type then FD or Non FD information is provided by 14th bit*/
                    #if(CAN_EXTENDED_ID == STD_ON)
                    msgId_u32 |= (((msgObj_pst->MOFCR) & RBA_CAN_REG_MOFCR_FDF) << RBA_CAN_FD_CLSC_EXT_OFFSET);
                    #else
                    msgId_u32 |= (((msgObj_pst->MOFCR) & RBA_CAN_REG_MOFCR_FDF) << RBA_CAN_FD_CLSC_STD_OFFSET);
                    #endif

                    /* Reset Message Pending Bit */
                    msgPnd_u32 &= ~(uint32)(RBA_CAN_REG_MSPND_SET << msgIndex_u32);

                    /* Clear the MsgPending Register */
                    BaseAddressPtr_pst->MSPND[idx_u32] = ~(uint32)(RBA_CAN_REG_MSPND_SET<< msgIndex_u32);

                    /* Increment the  Read Try Counter */
                    cnt_read_u8++;

                    /* Make a Local Copy of NEWDAT for Data Consistency */
                    tmp_MOCTR_u32 = msgObj_pst->MOCTR;

                }
                /* Check to Ensure that while Copying the Data from Message Object Control Register to
                   Local Memory, the Message Object is not overwritten by CAN Controller.  If it is
                   overwritten, then this Loop, Resets the NEWDAT bit and tries to read the Message Object
                   Register again for a Maximum number of 3 times. In case of eventual failure,
                   the CallBack Function is not called.
                */
                while(    ((tmp_MOCTR_u32 & (RBA_CAN_REG_MOCTR_NEWDAT|RBA_CAN_REG_MOCTR_RXUPD)) != RBA_CAN_RESET_VALUE)
                       && (cnt_read_u8 <= RBA_CAN_RX_RETRY)
                     ) ;

                /* Reset NewData Bit */
                msgObj_pst->MOCTR = RBA_CAN_REG_MOCTR_RXPND ;

                SchM_Exit_Can_Rx_NoNest(); /* protection needed to access the shared field */

                /* MR12 RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here as Autosar dictates the data pointer passed in CanIf_RxIndication should be a (uint8 *) type */
                CanSduPtr_u8 = (const uint8 *)msgData_u32 ;

                /* Check if call back function is configured */
                if(((tmp_MOCTR_u32 & (RBA_CAN_REG_MOCTR_NEWDAT|RBA_CAN_REG_MOCTR_RXUPD)) == RBA_CAN_RESET_VALUE)
                    && (cnt_read_u8 <= RBA_CAN_RX_RETRY))
                {
                    CanIf_RxIndication(msgDetails_pst->CanIfHrh_uo,(Can_IdType)msgId_u32,tempDlc_u8,CanSduPtr_u8);

                    #if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
                    rba_Can_Debug_Variables_st.rba_Can_Rx_Isr_Ctr_u32++; /*Increment Counter Variable*/
                    #endif
                }

                /* Service all the pending receive Interrupts*/
                /* Check whether the msgindex is <= 31 */
                msgIndex_u32=rba_Can_FindFirstInterrupt(msgPnd_u32);

                /* Reset the re-try error counter for the current message */
                cnt_read_u8 = 0;

            }
        }
    }

    /*End of run time measurement*/
    TIMETRACK_FINISH(RBA_CANFUNC_RX_ISR)
#else
    (void)BaseAddressPtr_pst;
    (void)rba_MCanr_TxPduId_Ptr_pu32;
    (void)rba_Can_Rx_MSPND_u8;
    (void)rba_Can_Rx_MSPND_Offset_u32;
    (void)rba_Can_Tx_Handles_Count_u16;
#endif
}

#if(CAN_BUSOFF_PROCESSING == CAN_AR_INTERRUPT)
/**
***************************************************************************************************
* rba_Can_Busoff_Isr - Interrupt Service routine for all Nodes for Busoff.
*                      This function is Interrupt Service Routine for busoff on  all CAN nodes,
*                      it will invoke the callback function configured and sets the Busoff bit on
*                      Global Node status variable.
*
* \seealso
* \usedresources
***************************************************************************************************
*/
FUNC(void,CAN_CODE) rba_Can_Busoff_Isr(void)
{
    VAR(uint32, AUTOMATIC) idx_u32;

    /* Check for Number of nodes configured */
    for(idx_u32 = 0; idx_u32 < CAN_MAX_NODES; idx_u32++)
    {
        rba_Can_BusErrorHandler(idx_u32);
    }
}
#endif

/**
 ***************************************************************************************************
 * rba_Can_FindFirstInterrupt -  Returns the First Pending Interrupt value for given Register
 *                               Value and this function is invoked by rba_Can_Tx_Isr and
 *                               rba_Can_Rx_Isr. This function is internal function and it
 *                               calculates the first pending interrupt and returns the calculated
 *                               value.
 *
 * \param   -   xReg_u32   Value of Message Pending Register
 * \return
 * \retval  -  Calculated first pending Interrupt
 * \seealso         CAN-API description
 * \usedresources
 ***************************************************************************************************
 */
static FUNC (uint32, CAN_CODE) rba_Can_FindFirstInterrupt(
                                                          VAR(uint32,AUTOMATIC) xReg_u32
                                                         )
{
    VAR(uint32, AUTOMATIC) xLeading0s_u32 = RBA_CAN_MSPND_REG_SIZE;

    /* if xReg_u32 is 0, do nothing */
    if (xReg_u32 != RBA_CAN_RESET_VALUE)
    {
        /* count number of leading zeroes in xReg_u32 and subtract result from 31 to get first "1"*/
        asm volatile("clz %0, %1        \n\
                      rsub %0, %0, 31 "
                      : "=d"(xLeading0s_u32) : "d"(xReg_u32));
    }

    return(xLeading0s_u32);
}

#define RBA_CAN_STOP_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

/***************************************************************************************************
 * rba_Can_CancelTxRequests - This function is invoked to disable all the pending Transmit messages
 *
 * param Controller_u8     - Logical Value of Controller
 * seealso
 * usedresources
 ***************************************************************************************************
 */
FUNC(void, CAN_CODE) rba_Can_CancelTxRequests( CONST(uint8,AUTOMATIC) Controller_u8  )
{
    /* Message Details structure */
    P2CONST(Can_HardwareHandleType_tst, AUTOMATIC, AUTOMATIC) msgDetails_pcst;

    /* Message object structure */
    P2VAR(rba_Can_Reg_MsgObj_tst, AUTOMATIC, AUTOMATIC) msgObj_pst;

    /* Buffer Number */
    VAR(uint32, AUTOMATIC) bufferNo_u32;

    /* loop index */
    VAR(uint8_least, AUTOMATIC) idx_qu8;

    /*Variable to hold the number of Tx handles in current configuration*/
    uint16 rba_Can_Tx_Handles_u16;

    P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst; /*Base address pointer*/

    rba_Can_Tx_Handles_u16 = rba_Can_PBPtr_pcst->Number_TxHandles_u16;

    /* Check for all transmit message handles */
    for(idx_qu8 = 0; idx_qu8 < rba_Can_Tx_Handles_u16; idx_qu8++)
    {
        /* Address of Msg structure */
        msgDetails_pcst = &(rba_CanDrvConfigPtr_pcst->ControllerConfig->HardwareHandle_pcst[idx_qu8]);

        if(msgDetails_pcst->Mcan_Support_u8 == RBA_CAN_MCAN_SUPPORT)
        {
            BaseAddressPtr_pst = rba_Can_BaseAddress_cpst;
        }
        else
        {
            BaseAddressPtr_pst = rba_Can_BaseAddress_Mcanr_cpst;
        }
        #if(CAN_NODE_CALIBRATION == STD_ON)                            /*If Node Calibration is ON then access NodeId as the value returned by the Calibratable function pointer*/
        if(msgDetails_pcst->pCanNodeFunc_pfct() == Controller_u8)
        #else                                                          /*If Node Calibration is OFF then access NodeId as NodeId_u8*/
        if(msgDetails_pcst->Node_u8 == Controller_u8)
        #endif
        {
            /* Find Buffer number */
            bufferNo_u32 = (rba_Can_MsgBuffer_au8[idx_qu8]);

            /* Address to Msg object */
            msgObj_pst = &(BaseAddressPtr_pst->MO[bufferNo_u32]);

            SchM_Enter_Can_Tx_NoNest();/* protection needed to access the shared field */

            /* Reset the Tx configured bit */
            Can_MsgStatus_MP[idx_qu8] = (uint8) RBA_CAN_RESET_VALUE;

            /* Reset MSGVAL and TXRQ bit and TXPND bit */
            msgObj_pst->MOCTR = (RBA_CAN_REG_MOCTR_MSGVAL | RBA_CAN_REG_MOCTR_TXRQ | RBA_CAN_REG_MOCTR_TXPND);

            /* Set MSG valid bit and Reset RTSEL bit */
            msgObj_pst->MOCTR = (RBA_CAN_REG_MOCTR_MSGVAL_SET | RBA_CAN_REG_MOCTR_RTSEL);

            SchM_Exit_Can_Tx_NoNest(); /* protection needed to access the shared field */
        }
    }
}

#if (CAN_CHANGE_BAUDRATE_API == STD_ON)
/**
***************************************************************************************************
* rba_Can_ChangeBaudrate -  Changes the baudrate for given CAN Device.
*                           This  function changes the baudrate of a node for valid baudrates
*                           which are configured in Baudrate configuration table. This function
*                           is called from CAN common. This change baudrate function requires to
*                           set the controller to initialization mode and change baudrate register
*                           and then to normal mode.
*                           This is required in case if application layer wants to change the baudrate
*                           Implementation: search through the brates config table one line tht
*                           fits the controller id and the desired brate
*
* \param ControllerIdx_u8 -   CAN device number
* \param BaudRate_u32     -   Baudrate
*
* \return
* \retval   Std_ReturnType
* \retval E_OK   if the Baudrate is changed sucessfully
* \retval E_NOT_OK  if unable to change the requested Baudrate
*
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
FUNC(Std_ReturnType,CAN_CODE) rba_Can_ChangeBaudrate(uint8 ControllerIdx_u8, const uint32 BaudRate_u32)
{
    uint8 index_u8;
    /*Variable to hold the number of Baudrates allowed in current configuration*/
    uint8 rba_Can_Baudrate_Config_u8;
    Std_ReturnType status_en = E_NOT_OK;

    #if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* MISRA RULE 11.3 VIOLATION: Warning is "Not Critical". The pointer cast is required here since
                                  Controller Base address has to be typecasted to Node/Controller
                                  specific register structure type */
    volatile uint32 *NodePtr_pvu32 = &(((rba_Can_Reg_Node_tst*)(rba_Can_NodeBA[rba_CanDrvConfigPtr_pcst->ControllerConfig->Node_pcst[ControllerIdx_u8].HwNodeId_u8]))->NCR);

    /*Report DET error if INIT bit is reset and DET switch is ON*/
    RBA_CAN_DET_REPORT_ERROR_ENOTOK((*NodePtr_pvu32 & RBA_CAN_REG_NCR_INIT) != RBA_CAN_REG_NCR_INIT,
                                   CAN_INSTANCE_ID,RBA_CAN_APIID_CHANGEBAUDRATE, RBA_CAN_E_TRANSITION)
    #endif

    rba_Can_Baudrate_Config_u8 = rba_Can_PBPtr_pcst->Number_Baudrate_Config_u8;

    /* search through the brates config table one line tht fits the controller id and the desired brate*/
    for(index_u8 = 0; index_u8 < rba_Can_Baudrate_Config_u8; index_u8++)
    {
        if( (rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[index_u8].Bdrate_u32 == BaudRate_u32) &&
            (ControllerIdx_u8 == rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[index_u8].NodeId_u8))
        {
            uint32 NodeId_u32 = ControllerIdx_u8;

            SchM_Enter_Can_SetBaud_NoNest(); /* protection needed to access the shared field */

            /* save the newly found brate config idx for this controller -> to be the current one*/
            rba_Can_NodeIdx_To_BaudRateConfigIdx_au8[ControllerIdx_u8] = index_u8;

            /* Enable to write timing registers */
            rba_Can_SetConfigChangeEnable(NodeId_u32);

            rba_Can_InternalSetBaudRate(ControllerIdx_u8);

            rba_Can_ClearConfigChangeEnable(NodeId_u32);

            SchM_Exit_Can_SetBaud_NoNest(); /* protection needed to access the shared field */

            status_en = E_OK;
            break; /* we are ok here. abort the loop because it makes no sense to continue */
        }
    }

    return status_en;
}

#endif

#if (CAN_CHANGE_BAUDRATE_API == STD_ON)
/**
***************************************************************************************************
* rba_Can_CheckBaudrate - Checks  if the baudrate is configured for the particular node.
*                         This  function checks if the baudrate is configured for node in the
*                         Baudrate configuration table.
*
* \param ControllerIdx_u8 -  CAN device number
* \param BaudRate_u32     -   Baudrate
*
* \return  Std_ReturnType
* \retval E_OK     -  if the Baudrate is configured for the node in Baudrate configuration table
* \retval E_NOT_OK -  if the Baudrate is not configured for the particular node in Baudrate
*                      configuration table
*
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
FUNC(Std_ReturnType,CAN_CODE) rba_Can_CheckBaudrate(uint8 ControllerIdx_u8, const uint32 BaudRate_u32)
{
    uint8 index_u8;
    Std_ReturnType status_en = E_NOT_OK;

    /*Variable to hold the number of Baudrates allowed in current configuration*/
    uint8 rba_Can_Baudrate_Config_u8;

    rba_Can_Baudrate_Config_u8 = rba_Can_PBPtr_pcst->Number_Baudrate_Config_u8;

    /* search through the brates config table one line tht fits the controller id and the desired brate*/
    for(index_u8 = 0; index_u8 < rba_Can_Baudrate_Config_u8; index_u8++)
    {
        if( (rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[index_u8].Bdrate_u32 == BaudRate_u32) &&
            (ControllerIdx_u8 == rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[index_u8].NodeId_u8))
        {
            status_en = E_OK;
            break; /* we are ok here. abort the loop because it makes no sense to continue */
        }
    }

    return status_en;
}
#endif

#if (CAN_SET_BAUDRATE_API == STD_ON)
/**
***************************************************************************************************
* rba_Can_SetBaudrate -     Changes the baudrate for given CAN Device.
*                           This  function changes the baudrate of a node based on the BaudrateConfigID
*                           passed of the configured Baudrate configuration table. This function
*                           is called from CAN common. This function requires to
*                           set the controller to initialization mode and change baudrate register
*                           and then switch back to normal mode.
*                           This API is required in case if application layer wants to change the baudrate in runtime.
*                           Implementation: search through the brates config table for the BaudrateConfigID and
*                           controller id and set the brate parameters from the corresponding configuration
*                           in the registers.
*
* \param ControllerIdx_u8 -   CAN device number
* \param BaudRate_u32     -   Baudrate
*
* \return
* \retval   Std_ReturnType
* \retval E_OK   if the Baudrate is changed sucessfully
* \retval E_NOT_OK  if unable to change to the requested Baudrate
*
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
FUNC(Std_ReturnType,CAN_CODE) rba_Can_SetBaudrate( uint8 ControllerIdx_u8, uint16 BaudRateConfigID_u16 )
{
    uint8 index_u8;
    Std_ReturnType status_en = E_NOT_OK;

    /*Variable to hold the number of Baudrates allowed in current configuration*/
    uint8 rba_Can_Baudrate_Config_u8;

    rba_Can_Baudrate_Config_u8 = rba_Can_PBPtr_pcst->Number_Baudrate_Config_u8;

    /* search through the brates config table one line tht fits the controller id and the desired brate*/
    for(index_u8 = 0; index_u8 < rba_Can_Baudrate_Config_u8; index_u8++)
    {
        if((ControllerIdx_u8 == rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[index_u8].NodeId_u8) && (rba_CanDrvConfigPtr_pcst->Controller_Baud_Rate_Parameters[index_u8].BaudRateConfigID_u16 == BaudRateConfigID_u16))
        {
            uint32 NodeId_u32 = ControllerIdx_u8;

            SchM_Enter_Can_SetBaud_NoNest(); /* protection needed to access the shared field */

            /* save the newly found brate config idx for this controller -> to be the current one*/
            rba_Can_NodeIdx_To_BaudRateConfigIdx_au8[ControllerIdx_u8] = index_u8;

            /* Enable to write timing registers */
            rba_Can_SetConfigChangeEnable(NodeId_u32);

            rba_Can_InternalSetBaudRate(ControllerIdx_u8);

            rba_Can_ClearConfigChangeEnable(NodeId_u32);

            SchM_Exit_Can_SetBaud_NoNest(); /* protection needed to access the shared field */

            status_en = E_OK;
            break; /* we are ok here. abort the loop because it makes no sense to continue */
        }
    }

    return status_en;
}
#endif
#define RBA_CAN_STOP_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_TC27XX.18.0.1; 1     26.08.2015 ROP6KOR
*   CSCRM00955900 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_TC27XX.18.0.1; 0     18.08.2015 ROP6KOR
*   CSCRM00955889 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_TC27XX.18.0.0; 3     09.07.2015 ROP6KOR
*   Updated the file
* 
* AR40_TC27XX.18.0.0; 2     07.07.2015 ROP6KOR
*   CSCRM00794079: CAN Node parameter for Can frames should be calibratable.
* 
* AR40_TC27XX.18.0.0; 1     30.06.2015 ROP6KOR
*   CSCRM00868276 : Changes in BAMF to make a full incremental build behaviour 
*   possible with BCT processing.
*   CSCRM00882601 : Run-Time Optimization accessing CAN HW registers Word-wise 
*   (uint32) instead of byte-wise (uint8).
*   CSCRM00794084: CAN-Baudrate should be a calibratable value.
*   CSCRM00934405 : In rba_Can_SetCtrlMode_Start Remove the DET check for 
*   whether the controller is in INIT mode.
*   CSCRM00896417: Adding new element to rba_Can_Error_Report_tst to 
*   differentiate CAN IP version
* 
* AR40_TC27XX.18.0.0; 0     26.06.2015 ROP6KOR
*   CSCRM00882601 : Run-Time Optimization accessing CAN HW registers Word-wise 
*   (uint32) instead of byte-wise (uint8).
*   CSCRM00794084: CAN-Baudrate should be a calibratable value.
*   CSCRM00934405 : In rba_Can_SetCtrlMode_Start Remove the DET check for 
*   whether the controller is in INIT mode.
*   CSCRM00896417: Adding new element to rba_Can_Error_Report_tst to 
*   differentiate CAN IP version
* 
* AR40_TC27XX.17.10.0; 1     28.05.2015 ROP6KOR
*   CSCRM00794019: FilterMask should be calibratable.
*   Code Size optimization: Optionally enable rba_Can_Tx_Isr and rba_Can_Rx_Isr 
*   functions only if any HardwareObjects are configured as Interrupt.
* 
* AR40_TC27XX.17.10.0; 0     26.05.2015 ROP6KOR
*   CSCRM00835354 : Design new AR4.2.1 API Can_SetBaudrate as existing API 
*   Can_ChangeBaudrate does not consider CAN-FD baudrates.
* 
* AR40_TC27XX.17.0.0; 0     08.04.2015 ROP6KOR
*   CSCRM00794061: Remove Rx and Tx callout from the driver
* 
* AR40_TC27XX.16.0.1; 0     27.02.2015 SMD5KOR
*   CSCRM00764661: Transceiver Delay compensation feature supported for FD 
*   baudrate >= 2Mbps
* 
* $
**********************************************************************************************************************
</BASDKey>*/
