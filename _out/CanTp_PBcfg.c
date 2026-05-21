/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

 #include "CanTp_Priv.h"
 #include "PduR_CanTp.h"
 #include "CanIf.h"
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


#define CANTP_START_SEC_RAM_CLEARED
#include "CanTp_Cfg_MemMap.h"
static VAR ( CanTp_ChanRamData_t, CANTP_VAR_NOINIT ) CanTp_ChanRamData_a[CANTP_CONNCHAN_NUM*2u];


#define CANTP_STOP_SEC_RAM_CLEARED
#include "CanTp_Cfg_MemMap.h"

#define CANTP_START_SEC_ROM_CONST
#include "CanTp_Cfg_MemMap.h"
   
 
   
   

static CONST ( CanTp_RxPduConf_t, CANTP_CONST ) CanTp_RxPduConfParam_cs[] =
{
     /*  Addr Format         1st Idx     Tot num of Idx */
    {CANTP_STANDARD,           0,           1},
    {CANTP_STANDARD,           1,           1},
    {CANTP_STANDARD,           2,           1},
    {CANTP_EXTENDED,           3,           2},
    {CANTP_EXTENDED,           5,           2}
};
  


static CONST ( CanTp_RxPdu2ConnConf_t, CANTP_CONST ) CanTp_RxPdu2ConnParam_cs[] =
{
    /*  Ext Addr        Rx Conn Idx         Tx Conn Idx */
    {   0x0,              5,              CANTP_CONN_NUM},
    {   0x0,              11,              0},
    {   0x0,              10,              CANTP_CONN_NUM},
    {   0x12,              6,              1},
    {   0xDF,              7,              CANTP_CONN_NUM},
    {   0x12,              8,              2},
    {   0xDF,              9,              CANTP_CONN_NUM}
};

CONST ( CanTp_ExtRxFcPduConf_t, CANTP_CONST ) CanTp_ExtRxFcPdu2TxConnParam_cs[] =
{
    {  CanTpConf_CanTpRxFcNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0,		CanTpConf_CanTpTxNSdu_OBD_ON_CAN_PduR2CanTp_Tx },
    {  CanTpConf_CanTpRxFcNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0,		CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx },
    {  CanTpConf_CanTpRxFcNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0,		CanTpConf_CanTpTxNSdu_UDS_ON_CAN_RDPI_PduR2CanTp_Tx }
};
  
static CONST ( CanTp_ConnConf_t, CANTP_CONST ) CanTp_ConnConfParam_cs[] =
{
    {
        0,                          /* Channel Id */
        CANTP_STANDARD,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_OBD_ON_CAN_Tx_0x7E8,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRDestPdu_OBD_ON_CAN_PduR2CanTp_Tx_Dest,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        0,                          /* Timeout Index */
        0,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0x0,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        1,                          /* Channel Id */
        CANTP_EXTENDED,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF1_Dest,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0xF1,                       /* Extended Addressing for Transmit */
        1,                          /* Timeout Index */
        0,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        2,                          /* Channel Id */
        CANTP_EXTENDED,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF4_Dest,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0xF4,                       /* Extended Addressing for Transmit */
        1,                          /* Timeout Index */
        0,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        3,                          /* Channel Id */
        CANTP_STANDARD,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x7E8,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2CanTp_Tx_Dest,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        1,                          /* Timeout Index */
        0,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        3,                          /* Channel Id */
        CANTP_STANDARD,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_RDPI_Tx_0x7E8,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRDestPdu_UDS_ON_CAN_RDPI_PduR2CanTp_Tx_Dest,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        1,                          /* Timeout Index */
        0,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        0,                          /* Channel Id */
        CANTP_STANDARD,             /* Addressing format of this connection */
        CANTP_FUNCTIONAL,             /* Communication Type */
        CANTP_PADDINGON,            /* Padding Activation Status */
        CANTP_NO_TX,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRSrcPdu_OBD_ON_CAN_CanTp2PduR_Func_Rx_Src,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        2,                          /* Timeout Index */
        0,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0x0,						/* CanTp Padding Value */
        FALSE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        1,                          /* Channel Id */
        CANTP_EXTENDED,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Phys_Rx_ExtdAdr_0xF1_Src,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0xF1,                       /* Extended Addressing for Transmit */
        3,                          /* Timeout Index */
        1,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        1,                          /* Channel Id */
        CANTP_EXTENDED,             /* Addressing format of this connection */
        CANTP_FUNCTIONAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CANTP_NO_TX,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Func_Rx_ExtdAdr_0xF1_Src,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        3,                          /* Timeout Index */
        1,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        FALSE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        2,                          /* Channel Id */
        CANTP_EXTENDED,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Phys_Rx_ExtdAdr_0xF4_Src,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0xF4,                       /* Extended Addressing for Transmit */
        3,                          /* Timeout Index */
        1,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        2,                          /* Channel Id */
        CANTP_EXTENDED,             /* Addressing format of this connection */
        CANTP_FUNCTIONAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CANTP_NO_TX,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Func_Rx_ExtdAdr_0xF4_Src,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        3,                          /* Timeout Index */
        1,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        FALSE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        3,                          /* Channel Id */
        CANTP_STANDARD,             /* Addressing format of this connection */
        CANTP_FUNCTIONAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CANTP_NO_TX,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Func_Rx_Src,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        3,                          /* Timeout Index */
        2,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        FALSE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    },
    {
        3,                          /* Channel Id */
        CANTP_STANDARD,             /* Addressing format of this connection */
        CANTP_PHYSICAL,             /* Communication Type */
        CANTP_PADDINGTXON,            /* Padding Activation Status */
        CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x7E8,                          /* Tx N-PDU Id or Tx FC N-PDU Id */
        PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Phys_Rx_Src,                          /* Rx N-SDU Id or Tx Conf Id */
        0,                          /* STmin Offest for Tx-NSdu */
        0,                          /* STMin used in transmission of Frames, if FC is not supported*/
        0x0,                       /* Extended Addressing for Transmit */
        3,                          /* Timeout Index */
        2,                          /* Rx Connection Other Params */
        CANTP_CANFD_PARAM(8)        /* Tx Data Length */
        0xAA,						/* CanTp Padding Value */
        TRUE,	 					/* Support for Transmission/Reception of Flow Control Frames in this connection*/
        FALSE                        /*  Transmit Cancel Support of this  connection */
    }
};
  
        
static CONST ( CanTp_TimingsConf_t, CANTP_CONST ) CanTp_TimingsConfParam_cs[] =
{
    {
        25000,                       /* AS/AR Timeout */
        75000,                       /* BS/BR Timeout */
        0,                       /* CS/CR Timeout */
        0						/* CanIfRetry Timeout for SF/FF */
    },
    {
        1000000,                       /* AS/AR Timeout */
        1000000,                       /* BS/BR Timeout */
        0,                       /* CS/CR Timeout */
        0						/* CanIfRetry Timeout for SF/FF */
    },
    {
        25000,                       /* AS/AR Timeout */
        0,                       /* BS/BR Timeout */
        150000,                       /* CS/CR Timeout */
        0						/* CanIfRetry Timeout for SF/FF */
    },
    {
        1000000,                       /* AS/AR Timeout */
        0,                       /* BS/BR Timeout */
        1000000,                       /* CS/CR Timeout */
        0						/* CanIfRetry Timeout for SF/FF */
    }
};
  

static CONST ( CanTp_RxConnConf_t, CANTP_CONST ) CanTp_RxConnConfParam_cs[] =
{
    {
        0x0,                         /* STmin */
        0x0,                         /* Block Size */
        0x0                          /* Max. no. of FC WT allowed */
    },
    {
        0x2,                         /* STmin */
        0x0,                         /* Block Size */
        0xF                          /* Max. no. of FC WT allowed */
    },
    {
        0x0,                         /* STmin */
        0x0,                         /* Block Size */
        0xF                          /* Max. no. of FC WT allowed */
    }
};

CONST ( CanTp_ConfigType, CANTP_CONST ) CanTp_ConfigParam_cs =
{
    CanTp_RxPduConfParam_cs,
    CanTp_RxPdu2ConnParam_cs,
    CanTp_ConnConfParam_cs,
    CanTp_TimingsConfParam_cs,
    CanTp_RxConnConfParam_cs,
    CanTp_ChanRamData_a
};

#define CANTP_STOP_SEC_ROM_CONST
#include "CanTp_Cfg_MemMap.h"

