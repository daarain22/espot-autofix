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
* $Class_____:H$
* $Name______:rba_Can_GeneralTypes$
* $Variant___:AR40_TC27XX.18.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_CAN_GENERAL_TYPES_H
#define RBA_CAN_GENERAL_TYPES_H

#include "rba_Can_Reg.h"
#include "Can_GeneralTypes.h"
#include "Can_Cfg.h"

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/* HOH configuration */
typedef struct
{
#if (CAN_CALIBRATION == STD_ON)
    P2FUNC(Can_IdType, TYPEDEF ,pCanIdFunc_pfct)(void); /*Function pointer which returns the value of Can Id in case of Calibration is ON*/
#else
    Can_IdType  Id_uo;          /*Can Id value configured for particular message object in case of calibration is OFF*/
#endif
#if (CAN_CALIBRATION == STD_ON)
    P2FUNC(Can_AcceptanceMask, TYPEDEF ,pCanFiltermaskFunc_pfct)(void); /*Function pointer which returns the value of Can Id in case of Calibration is ON*/
#else
    Can_AcceptanceMask  AcceptanceMask_u32;            /*Can Filter mask vaklue configured*/
#endif
    Can_HwHandleType   Handle_uo;          /*Can Hardware message objects configured*/
    uint8   Buffer_u8;                     /*Buffer number configured for Can hardware message object*/
#if (RBA_CAN_FDCAN)
    uint8   Buffer_Bot_u8;                 /*Buffer number configured for Can hardware message object to hold the 8 to 35 data bytes in case of FD CAN frame*/
    uint8   Buffer_Top_u8;                 /*Buffer number configured for Can hardware message object to hold the 36 to 63 data bytes in case of FD CAN frame*/
#endif
#if (CAN_NODE_CALIBRATION == STD_ON)
    P2FUNC(uint8, TYPEDEF ,pCanNodeFunc_pfct)(void); /*Function pointer which returns the logical ControllerID value in case Calibration is ON*/
#else
    uint8   Node_u8;                       /*Node Id on which the message object is configured*/
#endif
    uint8   Direction_u8;                  /*Direction for communication i.e Message object configured for transmission or reception*/
    uint8   Idtype_u8;                     /*Determines the Id type whether it is standard or extended Id type*/
    Can_HwHandleType   CanIfHrh_uo;        /*CanIfHrh value on which Rx indication has to be given for Rx message objects*/
    uint8   Mcan_Support_u8;               /*Message object configured for MCAN or MCANR+ controller*/
    boolean Interrupt_b;                   /*Determines whether the message object is configured on interrupt mode or polling mode*/
}Can_HardwareHandleType_tst;

/* Node Configuration */
typedef struct
{
    uint8  HwNodeId_u8;         /* the actual  id of the HW node in the main controller; NOT the configured node idx */
#if (CAN_CALIBRATION == STD_ON)
    P2FUNC(uint16, TYPEDEF ,pCanBaudrateFunc_pfct)(void); /*Function pointer which returns the value of Baudrate ConfigID in case Calibration parameter is ON*/
#else
    uint8  DefaultBdrateIdx_u8; /* index of the default baud rate selected at startup. index in the  Can_BaudRateTable*/
#endif
}Can_NodeConfigType_tst;

typedef struct
{
    uint32 Bdrate_u32;                         /*Baud rate configured for particular node*/
    uint32 FdBdrate_u32;                       /*Fd Baudrate configured for particular node if configured*/
    uint32 Nominal_BaudRateRegValue_u32;       /*NBTR or NBTEVR register value to be configured for Nominal baudrate operation*/
    uint32 Fd_BaudrateRegValue_u32;            /*FNBTR register value to be configured for FD operation*/
    uint32 Fd_Delay_Comp_Offset_u32;           /*Transceiver delay compensation offset value in time quantas*/
    uint16 BaudRateConfigID_u16;               /*Unique BaudrateConfigID configured for the Baudrate configuration*/
    uint8  NodeId_u8;                          /*Logical Node Id*/
    uint8  HwNodeId_u8;                        /*The actual  id of the HW node in the main controller; NOT the configured node idx */
    boolean FdSupport_b;                       /*Parameter which decides whether Fast data operation is supported or Not for coresponding Nominal baud rate*/
    boolean FdCanControllerTxBitRateSwitch_b;  /*Parameter which decides whether Fast data Transmission is enabled for Node*/
}rba_Can_BaudRateConfigType_tst;

typedef struct
{
    uint16 Number_TxHandles_u16;      /*Number of Tx handles configured*/
    uint16 Number_RxHandles_u16;      /*Number of Rx handles configured*/
    uint16 Number_TxPollHandles_u16;  /*Number of Tx polling handles configured*/
    uint16 Number_RxPollHandles_u16;  /*Number of Rx polling handles configured*/
    uint16 Number_TxHandles_MCAN_u16; /*Number of Tx handles configured for MCAN*/
    uint16 Number_TxHandles_MCANR_u16;/*Number of Tx handles configured for MCANR+*/
    uint8  Number_Baudrate_Config_u8; /*Number of baudrates configured for all nodes for particular configuration*/
    uint8  Number_Nodes_u8;           /*Number of nodes in particular configuration*/
    uint8  Number_Configuration_u8;   /*Configuration number index value*/
}rba_Can_PB_Parameters_tst;

#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
/*CAN Error register and Node Status */
typedef struct
{
    uint32          rba_Can_Nsr_u32;		   /*Node Status Register*/
    uint32          rba_Can_Necnt_u32;         /*Node Error Counter Register*/
    Can_IPType_ten  Can_IPType_en;             /*The IP (architecture type) of the CAN hardware*/
}rba_Can_Error_Report_tst;
#endif

typedef struct
{
    #if (CANDRV_LITE_CONFIGURATION == STD_OFF)
    rba_Can_Error_Report_tst NodeStatus_st;
    #endif
    boolean StateTransition_b;
    CanIf_ControllerModeType	RequestedState_en;
    CanIf_ControllerModeType	ControllerState_en;
}rba_Can_StatusType_tst;

#endif


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_TC27XX.18.0.0; 3     09.07.2015 ROP6KOR
*   Updated the comments
* 
* AR40_TC27XX.18.0.0; 2     07.07.2015 ROP6KOR
*   CSCRM00794079: CAN Node parameter for Can frames should be calibratable
*   
* 
* AR40_TC27XX.18.0.0; 1     29.06.2015 ROP6KOR
*   CSCRM00896417: Adding new element to rba_Can_Error_Report_tst to 
*   differentiate CAN IP version
* 
* AR40_TC27XX.18.0.0; 0     26.06.2015 ROP6KOR
*   CSCRM00882601 : Run-Time Optimization accessing CAN HW registers Word-wise 
*   (uint32) instead of byte-wise (uint8).
* 
* AR40_TC27XX.17.10.0; 3     29.05.2015 ROP6KOR
*   Updated comments.
* 
* AR40_TC27XX.17.10.0; 2     28.05.2015 ROP6KOR
*   Updated comments.
* 
* AR40_TC27XX.17.10.0; 1     28.05.2015 ROP6KOR
*   CSCRM00794019: FilterMask should be calibratable.
*   
* 
* AR40_TC27XX.17.10.0; 0     26.05.2015 ROP6KOR
*   CSCRM00835354 : Modified struct rba_Can_BaudRateConfigType_tst.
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
