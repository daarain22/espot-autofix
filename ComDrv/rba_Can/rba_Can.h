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
* $Name______:rba_Can$
* $Variant___:AR40_TC27XX.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_CAN_H
#define RBA_CAN_H

/**************************************************************************************************/
/*                            Include Section                                                     */
/**************************************************************************************************/
/* Can Driver header file */
#include "Can.h"
#include "rba_Can_Cfg_Time.h"
#include "rba_Can_Reg.h"

/*
 **************************************************************************************************
 * Defines
 **************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Data Types
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Constants

 ***************************************************************************************************
 */
#define RBA_CAN_START_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

/* the base addresses, declared in the cfg file */
extern CONST(uint32, CAN_CONST) rba_Can_NodeBA[];

#define RBA_CAN_STOP_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CONST_8
#include "rba_Can_MemMap.h"

/* The conversion of input data length to encoded format of 4 bit DLC to be transmitted on the CAN framee */
extern CONST(uint8, CAN_CONST) rba_Can_Length2Dlc_au8[];

/* The conversion of encoded format of DLC to number of data bytes which is required for data copy and also the
 * same is provided to upper layer */
extern CONST(uint8, CAN_CONST) rba_Can_Dlc2Length_au8[];

/* The conversion of encoded format of DLC to number of data words which is required for data copy */
extern CONST(uint8, CAN_CONST) rba_Can_Dlc2LengthInWords_au8[];

#define RBA_CAN_STOP_SEC_DEFAULT_CONST_8
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

/* rba_Can_Status_ast is Can Controller Software Status.
** Controller software status can be one of the following
**    CANIF_CS_UNINIT = 0,
**    CANIF_CS_STOPPED,
**    CANIF_CS_STARTED,
**    CANIF_CS_SLEEP,
** Do not confuse with controller hardware operational mode.
** Controller Hardware can be in one of the follwing operational modes
** SLEEP,NORMAL,CONFIG,SNOOP,LBACK
*/
extern VAR(rba_Can_StatusType_tst,CANDRV_VAR) rba_Can_Status_ast[CAN_MAX_NODES] ;

#define RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define RBA_CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
/**
 ***************************************************************************************************
 * rba_Can_CancelTxRequest
 * \Description : Cancels the currently pending TX transactions. Used typically during bus off recovery.
 * \param-     msgDetails is a pointer to Can Hardware Handle
 * \return     void
 * \retval     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CANDRV_CODE) rba_Can_CancelTxRequests(CONST(uint8,AUTOMATIC) Controller_u8);

/**
 ***************************************************************************************************
 * rba_Can_Init
 * \Description : This function initializes the low level uc Specific part of the driver.
 * \param      Can_ConfigType - ptr to configuration
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CANDRV_CODE) rba_Can_Init(P2CONST(Can_ConfigType,AUTOMATIC,CANDRV_CFG_CONST) Config_pcst);

/**
***************************************************************************************************
* rba_Can_InitMsgBuffer
* \Description : This function initializes all the message buffers for
*                transmission or reception operation based on the configuration done.
* \param      hoh_t - ptr to hardware handle
*             buffer_u32 - buffer number to be initialized
*             idx_u32 - The index of the configured message handle
* \return     void
* \seealso
* \usedresources
***************************************************************************************************
*/
extern FUNC(void,CAN_CODE) rba_Can_InitMsgBuffer(
                           P2CONST(Can_HardwareHandleType_tst,AUTOMATIC,AUTOMATIC) hoh_pcst,
                           uint32 buffer_u32,
                           uint32 idx_u32
                      );

/**
 ***************************************************************************************************
 * rba_Can_BusErrorHandler
 * \Description : This function checks for error events on the controller with given id.
 * \param      controller_u8 - Controller Id.
 * \return     void
 * \retval     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CANDRV_CODE) rba_Can_BusErrorHandler(CONST(uint8,AUTOMATIC) Controller_u8);

/**
 ***************************************************************************************************
 * rba_Can_SetCtrlMode_Start
 * \Description : This functions starts the controller.
 * \param   Controller_u8 - Id of the Controller to be started
 * \return  Can_ReturnType
 * \retval  CAN_OK or CAN_NOT_OK
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_SetCtrlMode_Start(CONST(uint8,AUTOMATIC) Controller_u8);

/**
 ***************************************************************************************************
 * rba_Can_SetCtrlMode_Stop
 * \Description This functions stops the controller.
 * \param   Controller_u8 - Id of the Controller to be stopped.
 * \return  Can_ReturnType
 * \retval  CAN_OK or CAN_NOT_OK
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_SetCtrlMode_Stop (CONST(uint8,AUTOMATIC) Controller_u8);

/**
 ***************************************************************************************************
 * rba_Can_SetCtrlMode_Sleep-
 * \Description This functions sets the controller to sleep mode.
 * \param   Controller_u8 - Id of the Controller.
 * \return  Can_ReturnType
 * \retval  CAN_OK or CAN_NOT_OK
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_SetCtrlMode_Sleep (CONST(uint8,AUTOMATIC) Controller_u8);

/**
 ***************************************************************************************************
 * rba_Can_SetCtrlMode_WakeUp
 * \Description This functions stops the controller in case of wakeup
 * \param   Controller_u8 - Id of the Controller to be wokenup.
 * \return  Can_ReturnType
 * \retval  CAN_OK or CAN_NOT_OK
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_SetCtrlMode_WakeUp(CONST(uint8,AUTOMATIC) Controller_u8);

/**
 ***************************************************************************************************
 * rba_Can_PolingProcessing_Rx
 * \Description : This functions will check the whether the new Message is arrived and if it is, calls
 * the  Callback function
 * \return     void
 * \retval     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CANDRV_CODE) rba_Can_PolingProcessing_Rx(void);

/**
 ***************************************************************************************************
 * rba_Can_PolingProcessing_Tx
 * \Description : called from main fct tx
 * \return     void
 * \retval     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CANDRV_CODE) rba_Can_PolingProcessing_Tx(void);

/**
***************************************************************************************************
* rba_Can_ChangeBaudrate -  Changes the baudrate for given CAN Device.
*
* This  function changes the baudrate of a node for valid baudrates which are configured
* in Baudrate configuration table.
* This function is called from CAN common. This change baudrate function requires to set the controller to initialization mode
* and change baudrate register and then to normal mode.
* This is required in case if application layer wants to change the baudrate
*  Implementation: search through the brates config table one line tht fits the controller id and the desired brate
* \param node_u8         CAN device number
* \param dBaudRate_u32   Baudrate
* \return
* \retval   Std_ReturnType
* \retval E_OK   if the Baudrate is changed sucessfully
* \retval E_NOT_OK  if unable to change the requested Baudrate
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
extern FUNC(Std_ReturnType,CAN_CODE)  rba_Can_ChangeBaudrate(uint8 ControllerIdx_u8, const uint32 BaudRate_u32);

/**
***************************************************************************************************
* rba_Can_CheckBaudrate - Checks  if the baudrate is configured for the particular node.
* This  function checks if the baudrate is configured for node in the Baudrate configuration table.
* \param node_u8         CAN device number
* \param dBaudRate_u32   Baudrate
* \return
* \retval   Std_ReturnType
* \retval E_OK   if the Baudrate is configured for the node in Baudrate configuration table
* \retval E_NOT_OK  if the Baudrate is not configured for the particular node in Baudrate
*   configuration table
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
extern FUNC(Std_ReturnType,CAN_CODE)  rba_Can_CheckBaudrate(uint8 ControllerIdx_u8, const uint32 BaudRate_u32);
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
extern FUNC(Std_ReturnType,CAN_CODE) rba_Can_SetBaudrate( uint8 ControllerIdx_u8, uint16 BaudRateConfigID_u16 );

/**
 ***************************************************************************************************
 * rba_Can_InternalSetBaudRate
 * \Description This function sets the controller bit timing and baudrate prescaler registers to
 * the given values.
 * \param   :  Controller_u8 - Controller id
 * \return     void
 * \retval     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
*/
extern FUNC(void,CANDRV_CODE) rba_Can_InternalSetBaudRate(CONST(uint8,AUTOMATIC) ControllerIdx_u8);

/* Port Initialization - generated in cfg*/
extern FUNC(void,CANDRV_CODE) rba_Can_InitPort(uint8 Config_Number_u8);

/**
 ***************************************************************************************************
 * rba_Can_MainFunction_Mode - This functions will check the whether the controller mode has changed and
 * call the Callback function
 *
 *
 * \seealso         CAN-API description
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CANDRV_CODE) rba_Can_MainFunction_Mode(void);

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
extern FUNC(void,CAN_CODE) rba_Can_MainFunction_NodeStatus(void);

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
extern FUNC(rba_Can_Error_Report_tst,CAN_CODE) rba_Can_GetNodeStatus( uint8 Controller_u8);
#endif

#define RBA_CAN_STOP_SEC_DEFAULT_CODE
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Can_Write
 * \Description : This functions will transmit the given contents on the bus
 * \param        : msgDetails -  TX Handle.
 * \param        : pduInfo - Pointer to SDU user memory, DLC and Identifier.
 * \return       : Can_ReturnType
 * \retval       : CAN_OK,CAN_BUSY ,CAN_NOT_OK(in case of HW error)
 * \seealso         CAN-API description
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(Can_ReturnType,CANDRV_CODE) rba_Can_Write (VAR(Can_HwHandleType,AUTOMATIC) Hth_uo,CONSTP2CONST(Can_PduType,AUTOMATIC,CANDRV_APPL_DATA) PduInfo_cpcst);

/**
 ***************************************************************************************************
 * rba_Can_Busoff_Isr - Interrupt Service routine for all Nodes for Busoff.
 *
 * This function is Interrupt Service Routine for busoff on  all CAN nodes,it will invoke
 *the callback function configured and sets the Busoff bit on Global Node status variable.
 *
 * \seealso         CAN-API description
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CAN_CODE) rba_Can_Busoff_Isr(void);

/**
 ***************************************************************************************************
 * rba_Can_Transfer_ISR_MCAN-Interrupt Service routine for Transmission/Reception for all MCAN nodes.
 *
 * This function is ISR for transmission of a message/reception of message and is invoked by CPU
 * on sucessfull transmit/reception if interrupt is enabled and it services all the pending
 * interrupts for all the MCAN nodes and invokes the callback function configured.
 ***************************************************************************************************
 */
extern FUNC(void,CAN_CODE) rba_Can_Transfer_ISR_MCAN(void);

/**
 ***************************************************************************************************
 * rba_Can_Transfer_ISR_MCANR-Interrupt Service routine for Transmission/Reception for all MCAN nodes.
 *
 * This function is ISR for transmission of a message/reception of message and is invoked by CPU
 * on sucessfull transmit/reception if interrupt is enabled and it services all the pending
 * interrupts for all the MCANR nodes and invokes the callback function configured.
 ***************************************************************************************************
 */
extern FUNC(void,CAN_CODE) rba_Can_Transfer_ISR_MCANR(void);

#define RBA_CAN_STOP_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"

/**************************************************************************************************/
/* these macros must be defined to nothing if no TIME runtime measurements are needed.
   if time measurements are needed then they must call the correct functions.
   their correct definition is in CanTiming.h
*/
  #ifndef TIMETRACK_INIT
	#define TIMETRACK_INIT()
	#define TIMETRACK_START()
	#define TIMETRACK_FINISH(x)
	#define TIMETRACK_FINISH_ISR(x)
  #endif
/**************************************************************************************************/
#endif /*RBA_CAN_H*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_TC27XX.18.0.1; 0     18.08.2015 ROP6KOR
*   CSCRM00955900 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_TC27XX.18.0.0; 0     26.06.2015 ROP6KOR
*   CSCRM00882601 : Run-Time Optimization accessing CAN HW registers Word-wise 
*   (uint32) instead of byte-wise (uint8).
* 
* AR40_TC27XX.17.10.0; 0     26.05.2015 ROP6KOR
*   CSCRM00835354 : Design new AR4.2.1 API Can_SetBaudrate as existing API 
*   Can_ChangeBaudrate does not consider CAN-FD baudrates.
* 
* AR40_TC27XX.17.0.0; 0     08.04.2015 ROP6KOR
*   CSCRM00794061: Remove Rx and Tx callout from the driver
* 
* AR40_TC27XX.15.0.0; 0     03.11.2014 SMD5KOR
*   CSCRM00710503: Software Support for IFX Dev3 D step
*   CSCRM00615756: CAN-FD support 64 Bytes IFX
*   CSCRM00547509: Software support of CAN Driver for for IFX2 Device(A and B 
*   step)
* 
* AR40_TC27XX.5.1.0; 0     29.04.2014 SMD5KOR
*   CSCRM00643209: [CUBAS_IFX_CAN disable COMP_CalloutFunc_acst() support
*   CSCRM00643300: [ComDrv_CAN] provide ErrorPassive and GetNodeStatus features
* 
* AR40_TC27XX.5.0.0; 0     28.01.2014 SMD5KOR
*   CSCRM00570231:	PreRelease for IFX Dev. 4
*   CSCRM00610477:	Resolve Code Review issues in COMP : rba_Can / 
*   AR40_TC27XX.4.2.0; 1
*   CSCRM00610555:	Modify ISR-Processing
*   CSCRM00613179:	Support Component Health-Status
* 
* AR40_TC27XX.4.2.0; 0     27.09.2013 SMD5KOR
*   CSCRM00528874: Implementation of review findings
*   CSCRM00523765: Implementation of module specific memmap and integration to 
*   bsw_memmap header file
*   CSCRM00545254: Multicore support for IFX Can driver
*   CSCRM00570764: Removal of compiler warnings
*   CSCRM00577479: DEM timeout indication correction in rba_Can component for 
*   IFX
*   CSCRM00577475: Can calibration feature made compatible for RTE update
* 
* AR40_TC27XX.4.1.0; 0     29.08.2013 SMD5KOR
*   CSCRM00501644
*   CSCRM00522262
* 
* AR40_TC27XX.4.0.0; 0     25.06.2013 SMD5KOR
*   [CSCRM00519490]: CAN Driver shall support Postbuild selectable
* 
* $
**********************************************************************************************************************
</BASDKey>*/
