/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanIf$
* $Class_____:C$
* $Name______:CanIf_Priv$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/****************************************************************************************************/
/*                                  Include Section                                                 */
/****************************************************************************************************/

#include "CanIf_Priv.h"

/***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* Flag to check if CANIF is Initialized(TRUE) or Not Initialized (FALSE)*/
#define CANIF_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
VAR(boolean, CANIF_VAR) CanIf_Init_Flag = FALSE;
#define CANIF_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"

/*The below part of the code shall be enabled only for Pre-Compile.
 * For Post-build, the extern declarations are available in CanIf_Cfg.h*/
/*-----------------------------------------------------------------------------*/
#if(CANIF_VARIANT_INFO == 1)
/* Store the CanIds set by the function CanIf_SetDynamicTxPduId() */
/* FC_DeviationPoint_START */
#if (CANIF_DYNAMIC_ID != STD_OFF)
 /* FC_DeviationPoint_END */

   /* FC_CODE_START */
 //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
 /* FC_CODE_END */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_32
#include "CanIf_MemMap.h"
VAR(uint32, CANIF_VAR) CanIf_Dynamic_CanTxPdu_CanId_0[CANIF_NUM_DYNAMIC_CANTXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_32
#include "CanIf_MemMap.h"
#endif

/* Store the Device Mode and Channel Mode of each controller*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
VAR(CanIf_ControllerStateType, CANIF_VAR) CanIf_ControllerState_0[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"

/* TxBuffer Array */
 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
VAR(uint8, CANIF_VAR) CanIf_TxBuffer_0[CANIF_TXBUFFER_SIZE_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"


/* Array to hold the transmit buffer allocation status */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
VAR(boolean, CANIF_VAR) CanIf_TxBufferAllocated_0[CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"

#define CANIF_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
/*Array to hold the BASIC HTH status*/
VAR(boolean, CANIF_VAR) CanIf_HTHBusyStatusFlag_a_b_0[CANIF_NUM_BASIC_HTH_0];
#define CANIF_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanIf_MemMap.h"
#endif

/* RxBuffer Array */
/* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
 /* FC_DeviationPoint_END */

  /* FC_CODE_START */
 //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
  /* FC_CODE_END */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
VAR(uint8, CANIF_VAR) CanIf_RxBuffer_0[CANIF_RXBUFFER_SIZE_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
#endif

/* Store the Notification Status of each CanTxPduId  */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
VAR(CanIf_NotifStatusType, CANIF_VAR) CanIf_TxNotification_0[CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"


#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
/* Store the Notification Status of each CanRxPduId  */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
VAR(CanIf_NotifStatusType, CANIF_VAR) CanIf_RxNotification_0[CANIF_NUM_CANRXPDUIDS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif

#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
/* Array to hold the transmit confirmation status */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
VAR(CanIf_NotifStatusType, CANIF_VAR) CanIf_TxConf_State[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
#endif

#if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
/* To store the wakeup events */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
VAR(uint8, CANIF_VAR) CanIf_WakeUp_Event[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"

/* To store the status of a new Rx message */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"
VAR(uint8, CANIF_VAR) CanIf_NewMsg_Rx[CANIF_NUM_CONTROLLERS_0];
#define CANIF_STOP_SEC_VAR_CLEARED_8
#include "CanIf_MemMap.h"


#endif

#endif
/*-----------------------------------------------------------------------------*/


/*Trcv LUT*/
#if (CANIF_TRCV_DRV_CFG != STD_OFF)
#define CANIF_START_SEC_CONST_8
#include "CanIf_MemMap.h"
CONST (uint8, CANIF_CONST) CanIf_Trcv_LUT[CANIF_NUM_TRANSCEIVERS] = {CANIF_TRCV_LUT};
#define CANIF_STOP_SEC_CONST_8
#include "CanIf_MemMap.h"
#endif


#if (CANIF_VARIANT_INFO ==2)
/*This hold the current config set details*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"
P2CONST(CanIf_ConfigType, AUTOMATIC, AUTOMATIC) CanIf_ConfigSetPtr;
#define CANIF_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "CanIf_MemMap.h"


/*To hold the index of the active config set*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for testing / debugging */
#define CANIF_START_SEC_VAR_FAST_CLEARED_8
#include "CanIf_MemMap.h"
VAR(uint8, AUTOMATIC) CanIf_ActiveCfgSet;
#define CANIF_STOP_SEC_VAR_FAST_CLEARED_8
#include "CanIf_MemMap.h"
#endif


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00893279;CSCRM00835761;CSCRM00878627;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00670223	[ComStd][CanIf][AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration ans measurement data in A2L
*   CSCRM00669664	[CUBAS][CanIf] CDG-SMT identification in BAMF
*   CSCRM00671602	[CanIf AR40]Updating J1939Tp_CanIf_Aspects.ext file
*   CSCRM00686084	[ComStd][CanIf]Ignore the CanFD bit in CanIf
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 1     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00611680	[CanIf][AR40]Change MemMap tags from __SPRAM to __DEFAULT
*   CSCRM00601711	[CanIf] Multi-Core Support
*   CSCRM00588419	[CanIf4.0] Defect correction [Can] pending Rx indication will 
*   be processed by next Can Rx interrupt
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00610596	[CanIf AR40]Add J1939Tp in the IF case of 
*   CanIf_CfgC_TxPduCfg.xpt
*   CSCRM00599582	[CanIf]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00605299	[CanIf AR40]To fix code generation issues in CanIf
*   CSCRM00608086	[ComStd]CanIf: Service for CanIfTxPduTargetPduId -> 
*   CanIfTxPduId conversion - Improvement
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00581166	[CanIf AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582101	[CanIf AR40]Correction in CanIf header file structure.
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 1     08.07.2013 KHS4KOR
*   CSCRM00525201	[CanTp][CanIf] ComStd should use symbolic name references for 
*   Diagnosis path
*   CSCRM00541941	[CanTp][CanIf AR40]Introduction of null checks for optional 
*   parametres in CanTp_CanIf_Aspects.ext
*   CSCRM00505883	[ComStd][CANIF] Introduction of PostBuildSelectable for 
*   Master/Slave use-case
*   CSCRM00533002	[CanIf] provide getRxHandleNumber(PduName) function in oAW
*   CSCRM00542753	[J1939Tp][CanIf] ComStd should use symbolic name references 
*   for Diagnosis path
*   CSCRM00537048	[CanIf_AR4.0]Bugfix for CanIf_Transmit()
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00525201	[CanTp][CanIf] ComStd should use symbolic name references for 
*   Diagnosis path
*   CSCRM00541941	[CanTp][CanIf AR40]Introduction of null checks for optional 
*   parametres in CanTp_CanIf_Aspects.ext
*   CSCRM00505883	[ComStd][CANIF] Introduction of PostBuildSelectable for 
*   Master/Slave use-case
*   CSCRM00533002	[CanIf] provide getRxHandleNumber(PduName) function in oAW
*   CSCRM00542753	[J1939Tp][CanIf] ComStd should use symbolic name references 
*   for Diagnosis path
*   CSCRM00537048	[CanIf_AR4.0]Bugfix for CanIf_Transmit()
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS modules
* 
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00492400 [CanIf AR40]Update OAW scripts due to discontinuation of CUBEC
*    compatiblity support.
*   CSCRM00409784 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
* 
* $
*********************************************************************************************************
</BASDKey>*/
