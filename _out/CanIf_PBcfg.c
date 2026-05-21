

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


/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: CanIf / AR40.18.0.3                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.0.2.1                ECU Parameter Definition Version
 *

 </VersionHead>*/


/******************************************************************************/
/*                                  Include Section                                */
/******************************************************************************/

/* CanIf Private header */
#include "CanIf_Priv.h"











/* BusOff callback functions to Can State Manager */
#include "CanSM_Cbk.h"
#if (!defined(CANSM_AR_RELEASE_MAJOR_VERSION) || (CANSM_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANSM_AR_RELEASE_MINOR_VERSION) || (CANSM_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif











/*Function declaration for User DLC Error Notification */
extern FUNC (CanIf_DlcErrorReturnType, CANIF_APPL_CODE)ComScl_Appl_DlcErrorNotification (VAR(PduIdType,AUTOMATIC) ,VAR(uint8,AUTOMATIC));









/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */










#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_NMH_Motor_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_NMH_Motor_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_NMH_Motor_CanId_func(void)
{
    return (SchM_CData_Can_Can_NMH_Motor_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_NMH_Motor_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_NMH_Motor_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_OBD_ON_CAN_Tx_0x7E8_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId_func(void)
{
    return (SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_OBD_ON_CAN_Tx_0x7E8_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_OBD_ON_CAN_Tx_0x7E8_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x7E8_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x7E8_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x7E8_CanId_func(void)
{
    return (SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x7E8_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x7E8_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x7E8_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId_func(void)
{
    return (SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_CanId_func(void)
{
    return (SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_RDPI_Tx_0x7E8_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_RDPI_Tx_0x7E8_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_RDPI_Tx_0x7E8_CanId_func(void)
{
    return (SchM_CData_Can_Can_UDS_ON_CAN_RDPI_Tx_0x7E8_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_RDPI_Tx_0x7E8_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_UDS_ON_CAN_RDPI_Tx_0x7E8_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpTx_Var_APPL_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_XcpTx_Var_APPL_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpTx_Var_APPL_CanId_func(void)
{
    return (SchM_CData_Can_Can_XcpTx_Var_APPL_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_XcpTx_Var_APPL_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_XcpTx_Var_APPL_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpTx_Var_PT_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_XcpTx_Var_PT_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpTx_Var_PT_CanId_func(void)
{
    return (SchM_CData_Can_Can_XcpTx_Var_PT_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_XcpTx_Var_PT_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_XcpTx_Var_PT_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_Code_01_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_Code_01_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_Code_01_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_08_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_08_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_08_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_04_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_04_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_04_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_05_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_05_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_05_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WIV_01_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WIV_01_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WIV_01_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_01_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_01_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_01_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_07_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_07_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_07_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_03_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_03_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_03_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_03_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_03_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_03_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_04_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_04_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_04_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_09_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_09_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_09_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_06_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_06_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_06_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_02_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_02_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_02_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WBA_01_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WBA_01_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WBA_01_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_OBD_01_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_OBD_01_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_OBD_01_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_02_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_02_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_02_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId_func(void);
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_01_TX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId());
}
static uint8 SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_01_TX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_01_TX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

/* Tx PDUs Configuration */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
CONST(CanIf_TxPduInfo, CANIF_CONST) CanIf_TxPduConfig_0[]=
{
/*
   CanTxPduId, TargetTxPduId, CanTxPduId, Hth_Ref_Id, Controller, CanIdType,  User,  ReadTxPdu,  CbkIdx ,Tx_Buffer Offset , Start Indx , End Indx, HTHIndex, CanId,  DLC, isComULforPDUR
                                   Type                                                 Notify
                                                                                        Status
*/



{   CanIfConf_CanIfTxPduCfg_NMH_Motor,    0 ,   CANIF_STATIC    ,   NMH_Motor    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_NMH_Motor_CanId_func ,  &SchM_CData_CanIf_CanIf_NMH_Motor_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_OBD_ON_CAN_Tx_0x7E8,    CanTpConf_CanTpTxNPdu_OBD_ON_CAN_CanTp2CanIf_Tx_0x7E8 ,   CANIF_STATIC    ,   OBD_ON_CAN_Tx_0x7E8    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   CANTP,   FALSE, 0,  0,1,      
2,   0,        
&SchM_CData_Can_Can_OBD_ON_CAN_Tx_0x7E8_CanId_func ,  &SchM_CData_CanIf_CanIf_OBD_ON_CAN_Tx_0x7E8_Dlc_func, FALSE},
{   CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x7E8,    CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x7E8 ,   CANIF_STATIC    ,   OBD_ON_CAN_Tx_0x7E8    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   CANTP,   FALSE, 0,  9,1,      
2,   0,        
&SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x7E8_CanId_func ,  &SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x7E8_Dlc_func, FALSE},
{   CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4,    CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF4 ,   CANIF_STATIC    ,   UDS_ON_CAN_Tx_0x612    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   CANTP,   FALSE, 0,  18,3,      
4,   2,        
&SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_CanId_func ,  &SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4_Dlc_func, FALSE},
{   CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1,    CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF1 ,   CANIF_STATIC    ,   UDS_ON_CAN_Tx_0x612    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   CANTP,   FALSE, 0,  27,3,      
4,   2,        
&SchM_CData_Can_Can_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_CanId_func ,  &SchM_CData_CanIf_CanIf_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1_Dlc_func, FALSE},
{   CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_RDPI_Tx_0x7E8,    CanTpConf_CanTpTxNPdu_UDS_ON_CAN_RDPI_CanTp2CanIf_Tx ,   CANIF_STATIC    ,   OBD_ON_CAN_Tx_0x7E8    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   CANTP,   FALSE, 0,  36,5,      
5,   1,        
&SchM_CData_Can_Can_UDS_ON_CAN_RDPI_Tx_0x7E8_CanId_func ,  &SchM_CData_CanIf_CanIf_UDS_ON_CAN_RDPI_Tx_0x7E8_Dlc_func, FALSE},
{   CanIfConf_CanIfTxPduCfg_XcpTx_Var_APPL,    0 ,   CANIF_STATIC    ,   XcpTx_Var_APPL    ,   CANIF_CanIfCtrlCfg_APPL_CAN,   CANIF_STD,   XCP,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_XcpTx_Var_APPL_CanId_func ,  &SchM_CData_CanIf_CanIf_XcpTx_Var_APPL_Dlc_func, FALSE},
{   CanIfConf_CanIfTxPduCfg_XcpTx_Var_PT,    1 ,   CANIF_STATIC    ,   XcpTx_Var_PT    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   XCP,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_XcpTx_Var_PT_CanId_func ,  &SchM_CData_CanIf_CanIf_XcpTx_Var_PT_Dlc_func, FALSE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_Code_01_TX,    10 ,   CANIF_STATIC    ,   CanHwObject_Motor_Code_01_TX_0    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_Code_01_TX_0_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_Code_01_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_08_TX,    8 ,   CANIF_STATIC    ,   CanHwObject_Motor_08_TX_1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_08_TX_1_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_08_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_04_TX,    4 ,   CANIF_STATIC    ,   CanHwObject_Motor_04_TX_2    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_04_TX_2_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_04_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_05_TX,    5 ,   CANIF_STATIC    ,   CanHwObject_Motor_05_TX_3    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_05_TX_3_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_05_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_WIV_01_TX,    17 ,   CANIF_STATIC    ,   CanHwObject_WIV_01_TX_4    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_WIV_01_TX_4_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WIV_01_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_01_TX,    1 ,   CANIF_STATIC    ,   CanHwObject_Motor_01_TX_5    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_01_TX_5_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_01_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_07_TX,    7 ,   CANIF_STATIC    ,   CanHwObject_Motor_07_TX_6    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_07_TX_6_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_07_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_03_TX,    3 ,   CANIF_STATIC    ,   CanHwObject_Motor_03_TX_7    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_03_TX_7_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_03_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_03_TX,    14 ,   CANIF_STATIC    ,   CanHwObject_TSK_03_TX_8    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_TSK_03_TX_8_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_03_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_04_TX,    15 ,   CANIF_STATIC    ,   CanHwObject_TSK_04_TX_9    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_TSK_04_TX_9_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_04_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_09_TX,    9 ,   CANIF_STATIC    ,   CanHwObject_Motor_09_TX_10    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_09_TX_10_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_09_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_06_TX,    6 ,   CANIF_STATIC    ,   CanHwObject_Motor_06_TX_11    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_06_TX_11_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_06_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_02_TX,    2 ,   CANIF_STATIC    ,   CanHwObject_Motor_02_TX_12    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_Motor_02_TX_12_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_Motor_02_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_WBA_01_TX,    16 ,   CANIF_STATIC    ,   CanHwObject_WBA_01_TX_13    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_WBA_01_TX_13_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_WBA_01_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_OBD_01_TX,    11 ,   CANIF_STATIC    ,   CanHwObject_OBD_01_TX_14    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_OBD_01_TX_14_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_OBD_01_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_02_TX,    13 ,   CANIF_STATIC    ,   CanHwObject_TSK_02_TX_15    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_TSK_02_TX_15_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_02_TX_Dlc_func, TRUE},
{   CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_01_TX,    12 ,   CANIF_STATIC    ,   CanHwObject_TSK_01_TX_16    ,   CANIF_CanIfCtrlCfg_PT_CAN,   CANIF_STD,   PDUR,   FALSE, 0,  0xFFFF,      0xFF,       
    0xFF,   0,        
&SchM_CData_Can_Can_CanHwObject_TSK_01_TX_16_CanId_func ,  &SchM_CData_CanIf_CanIf_CanIfTxPduCfg_TSK_01_TX_Dlc_func, TRUE}};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"













#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_NMH_Rx_frames_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_NMH_Rx_frames_CanId_func(void)
{
    return (SchM_CData_Can_Can_NMH_Rx_frames_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId_func(void)
{
    return (SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId_func(void)
{
    return (SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId_func(void)
{
    return (SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId_func(void)
{
    return (SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId_func(void)
{
    return (SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId_func(void)
{
    return (SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId_func(void)
{
    return (SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static CanIf_CanIdType SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId_func(void)
{
    return (SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/* Rx Handle configuration */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
CONST(CanIf_HrhConfigType, CANIF_CONST) CanIf_HrhConfig_0[] =
{
/* HRHInfo          ,   Pdu/ListIdx,                NumCanIds/NumRanges ,     Controller,  ReadRxPduInfo ,       CanId */

{    CANIF_FULL    ,       0    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_NMH_Rx_frames_CanId_func},
{    CANIF_FULL    ,       8    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_ESP_05_RX_0_CanId_func},
{    CANIF_FULL    ,       9    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_LWI_01_RX_1_CanId_func},
{    CANIF_FULL    ,       10    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_EPB_01_RX_2_CanId_func},
{    CANIF_FULL    ,       11    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_SCU_01_RX_3_CanId_func},
{    CANIF_FULL    ,       12    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_STH_01_RX_4_CanId_func},
{    CANIF_FULL    ,       13    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Airbag_02_RX_5_CanId_func},
{    CANIF_FULL    ,       14    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Klemmen_Status_01_RX_6_CanId_func},
{    CANIF_FULL    ,       15    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Gateway_05_RX_7_CanId_func},
{    CANIF_FULL    ,       16    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Einheiten_01_RX_8_CanId_func},
{    CANIF_FULL    ,       17    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Gateway_11_RX_9_CanId_func},
{    CANIF_FULL    ,       18    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Getriebe_04_RX_10_CanId_func},
{    CANIF_FULL    ,       19    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Airbag_01_RX_11_CanId_func},
{    CANIF_FULL    ,       20    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Getriebe_02_RX_12_CanId_func},
{    CANIF_FULL    ,       21    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_LS_01_RX_13_CanId_func},
{    CANIF_FULL    ,       22    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Getriebe_01_RX_14_CanId_func},
{    CANIF_FULL    ,       23    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_ACC_01_RX_15_CanId_func},
{    CANIF_FULL    ,       24    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Klima_01_RX_16_CanId_func},
{    CANIF_FULL    ,       25    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Licht_hinten_01_RX_17_CanId_func},
{    CANIF_FULL    ,       26    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Kessy_02_RX_18_CanId_func},
{    CANIF_FULL    ,       27    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_BEM_01_RX_19_CanId_func},
{    CANIF_FULL    ,       28    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Kombi_01_RX_20_CanId_func},
{    CANIF_FULL    ,       29    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Kombi_02_RX_21_CanId_func},
{    CANIF_FULL    ,       30    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Diagnose_01_RX_22_CanId_func},
{    CANIF_FULL    ,       31    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Getriebe_03_RX_23_CanId_func},
{    CANIF_FULL    ,       32    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_ESP_02_RX_24_CanId_func},
{    CANIF_FULL    ,       33    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Anhaenger_01_RX_25_CanId_func},
{    CANIF_FULL    ,       34    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_ESP_03_RX_26_CanId_func},
{    CANIF_FULL    ,       35    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_OBD_Tankgeber_01_RX_27_CanId_func},
{    CANIF_FULL    ,       36    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_ESP_01_RX_28_CanId_func},
{    CANIF_FULL    ,       37    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_CanHwObject_Charisma_01_RX_29_CanId_func},
{    CANIF_FULL    ,       1    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7DF_CanId_func},
{    CANIF_FULL    ,       2    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_OBD_ON_CAN_Rx_0x7E0_CanId_func},
{    CANIF_FULL    ,       3    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F1_CanId_func},
{    CANIF_FULL    ,       4    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x6F4_CanId_func},
{    CANIF_FULL    ,       5    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_UDS_ON_CAN_Rx_0x441_CanId_func},
{    CANIF_FULL    ,       6    ,       1    ,   CANIF_CanIfCtrlCfg_APPL_CAN,   &SchM_CData_Can_Can_XcpRx_Cmd_APPL_CanId_func},
{    CANIF_FULL    ,       7    ,       1    ,   CANIF_CanIfCtrlCfg_PT_CAN,   &SchM_CData_Can_Can_XcpRx_Cmd_PT_CanId_func}
};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"











#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_NMH_Rx_frames_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_NMH_Rx_frames_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_NMH_Rx_frames_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7DF_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7DF_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7DF_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7E0_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7E0_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7E0_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F1_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F1_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F1_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F4_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F4_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F4_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x441_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x441_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x441_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_XcpRx_Cmd_APPL_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_XcpRx_Cmd_APPL_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_XcpRx_Cmd_APPL_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_XcpRx_Cmd_PT_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_XcpRx_Cmd_PT_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_XcpRx_Cmd_PT_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_05_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_05_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_05_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LWI_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LWI_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LWI_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_EPB_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_EPB_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_EPB_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_SCU_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_SCU_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_SCU_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_STH_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_STH_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_STH_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_02_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_02_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_02_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klemmen_Status_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klemmen_Status_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klemmen_Status_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_05_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_05_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_05_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Einheiten_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Einheiten_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Einheiten_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_11_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_11_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_11_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_04_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_04_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_04_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_02_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_02_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_02_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LS_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LS_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LS_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ACC_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ACC_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ACC_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klima_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klima_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klima_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Licht_hinten_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Licht_hinten_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Licht_hinten_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kessy_02_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kessy_02_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kessy_02_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_BEM_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_BEM_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_BEM_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_02_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_02_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_02_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Diagnose_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Diagnose_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Diagnose_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_03_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_03_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_03_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_02_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_02_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_02_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Anhaenger_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Anhaenger_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Anhaenger_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_03_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_03_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_03_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_OBD_Tankgeber_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_OBD_Tankgeber_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_OBD_Tankgeber_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Charisma_01_RX_Dlc_func(void);

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

static uint8 SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Charisma_01_RX_Dlc_func(void)
{
    return (SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Charisma_01_RX_Dlc());
}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
/* Rx PDUs Configuration */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
CONST(CanIf_RxPduConfigType, CANIF_CONST) CanIf_RxPduConfig_0[]=
{
/*     RxBufferOffset,  target ID,  RxPduId , HRH , CbkIdx, User,  DLC      */

{PduRConf_PduRSrcPdu_NMH_Rx_frames_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_NMH_Rx_frames,       0,   0,   PDUR,    &SchM_CData_CanIf_CanIf_NMH_Rx_frames_Dlc_func},
{CanTpConf_CanTpRxNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7DF ,   CanIfConf_CanIfRxPduCfg_OBD_ON_CAN_Rx_0x7DF,       31,   0,   CANTP,    &SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7DF_Dlc_func},
{CanTpConf_CanTpRxNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0 ,   CanIfConf_CanIfRxPduCfg_OBD_ON_CAN_Rx_0x7E0,       32,   0,   CANTP,    &SchM_CData_CanIf_CanIf_OBD_ON_CAN_Rx_0x7E0_Dlc_func},
{CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F1 ,   CanIfConf_CanIfRxPduCfg_UDS_ON_CAN_Rx_0x6F1,       33,   0,   CANTP,    &SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F1_Dlc_func},
{CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F4 ,   CanIfConf_CanIfRxPduCfg_UDS_ON_CAN_Rx_0x6F4,       34,   0,   CANTP,    &SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x6F4_Dlc_func},
{CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x441 ,   CanIfConf_CanIfRxPduCfg_UDS_ON_CAN_Rx_0x441,       35,   0,   CANTP,    &SchM_CData_CanIf_CanIf_UDS_ON_CAN_Rx_0x441_Dlc_func},
{0 ,   CanIfConf_CanIfRxPduCfg_XcpRx_Cmd_APPL,       36,   0,   XCP,    &SchM_CData_CanIf_CanIf_XcpRx_Cmd_APPL_Dlc_func},
{1 ,   CanIfConf_CanIfRxPduCfg_XcpRx_Cmd_PT,       37,   0,   XCP,    &SchM_CData_CanIf_CanIf_XcpRx_Cmd_PT_Dlc_func},
{PduRConf_PduRSrcPdu_ESP_05_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_05_RX,       1,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_05_RX_Dlc_func},
{PduRConf_PduRSrcPdu_LWI_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_LWI_01_RX,       2,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LWI_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_EPB_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_EPB_01_RX,       3,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_EPB_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_SCU_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_SCU_01_RX,       4,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_SCU_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_STH_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_STH_01_RX,       5,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_STH_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Airbag_02_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Airbag_02_RX,       6,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_02_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Klemmen_Status_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Klemmen_Status_01_RX,       7,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klemmen_Status_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Gateway_05_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Gateway_05_RX,       8,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_05_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Einheiten_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Einheiten_01_RX,       9,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Einheiten_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Gateway_11_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Gateway_11_RX,       10,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Gateway_11_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Getriebe_04_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_04_RX,       11,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_04_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Airbag_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Airbag_01_RX,       12,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Airbag_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Getriebe_02_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_02_RX,       13,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_02_RX_Dlc_func},
{PduRConf_PduRSrcPdu_LS_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_LS_01_RX,       14,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_LS_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Getriebe_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_01_RX,       15,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_ACC_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ACC_01_RX,       16,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ACC_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Klima_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Klima_01_RX,       17,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Klima_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Licht_hinten_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Licht_hinten_01_RX,       18,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Licht_hinten_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Kessy_02_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kessy_02_RX,       19,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kessy_02_RX_Dlc_func},
{PduRConf_PduRSrcPdu_BEM_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_BEM_01_RX,       20,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_BEM_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Kombi_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kombi_01_RX,       21,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Kombi_02_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kombi_02_RX,       22,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Kombi_02_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Diagnose_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Diagnose_01_RX,       23,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Diagnose_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Getriebe_03_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_03_RX,       24,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Getriebe_03_RX_Dlc_func},
{PduRConf_PduRSrcPdu_ESP_02_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_02_RX,       25,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_02_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Anhaenger_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Anhaenger_01_RX,       26,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Anhaenger_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_ESP_03_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_03_RX,       27,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_03_RX_Dlc_func},
{PduRConf_PduRSrcPdu_OBD_Tankgeber_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_OBD_Tankgeber_01_RX,       28,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_OBD_Tankgeber_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_ESP_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_01_RX,       29,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_ESP_01_RX_Dlc_func},
{PduRConf_PduRSrcPdu_Charisma_01_CanIf2PduR_Src ,   CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Charisma_01_RX,       30,   0,   PDUR,    &SchM_CData_CanIf_CanIf_CanIfRxPduCfg_Charisma_01_RX_Dlc_func}
};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



























/* CANIF callback configuration */
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
CONST(CanIf_CallbackFuncType, CANIF_CONST) CanIf_Callback =
{

    &CanSM_ControllerBusOff,
















    NULL_PTR,
    
    &CanSM_ControllerModeIndication,
    NULL_PTR,
    NULL_PTR,
    &CanSM_TransceiverModeIndication,
    
    &ComScl_Appl_DlcErrorNotification            

};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"


/* Global configuration structure */

#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
CONST(CanIf_ConfigType, CANIF_CONST) CanIf_Config =
{
    CanIf_TxPduConfig_0,
    CanIf_RxPduConfig_0,
    CanIf_HrhConfig_0,
    CANIF_NUM_CANTXPDUIDS_0,
    CANIF_NUM_CANRXPDUIDS_0,
    CANIF_NUM_DYNAMIC_CANTXPDUIDS_0,
    CANIF_NUM_CONTROLLERS_0

};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



