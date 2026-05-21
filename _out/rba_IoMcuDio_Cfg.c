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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuDio.h"

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUDIO_START_SEC_NORMAL_CONST_16
#include "rba_IoMcuDio_Cfg_MemMap.h"

// Port signal IDs
const Port_PinType rba_IoMcuDio_PortPinId_ca[RBA_IOMCUDIO_NR_OF_DIO_CHANNELS] = 
{
    PortConf_PortPin_CRCMNSWT_I_D,
    PortConf_PortPin_ClthIntrLck_I_D,
    PortConf_PortPin_Clth_I_D,
    PortConf_PortPin_DIR_ThrVlv_O_T_B1,
    PortConf_PortPin_DIR_TrbCh_O_T_B1,
    PortConf_PortPin_DIS_ThrVlv_O_T_B1,
    PortConf_PortPin_DIS_TrbCh_O_T_B1,
    PortConf_PortPin_EpmCaSI1_I_D,
    PortConf_PortPin_HEGO_adS2B1BiDirRi,
    PortConf_PortPin_OilP2_I_D,
    RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN,
    PortConf_PortPin_RST5_IN_DIO,
    PortConf_PortPin_SMU_ErrorPin,
    PortConf_PortPin_Stm_LockSignal,
    PortConf_PortPin_Stm_StartSignal,
    PortConf_PortPin_T50Rx_I_D,
    PortConf_PortPin_rba_IoExtCj135_Isr_Toggle_Pin,
};

#define  RBA_IOMCUDIO_STOP_SEC_NORMAL_CONST_16
#include "rba_IoMcuDio_Cfg_MemMap.h"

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
