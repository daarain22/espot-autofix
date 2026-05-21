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
* $Namespace_:\Comp\Can$
* $Class_____:H$
* $Name______:Can$
* $Variant___:AR40_COMMON.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef CAN_H
#define CAN_H

/* global declarations */
#include "ComStack_Types.h"
#include "EcuM_Cbk.h"
#include "Can_GeneralTypes.h"
#include "Can_Cfg.h"
#include "Can_Prv.h"
#include "rba_Can_GeneralTypes.h"

/*
 ***************************************************************************************************
 * Constants definition
 ***************************************************************************************************
 */
/* Specifies the InstanceId ot this module instance. If only one instance is present it shall have the Id 0. */
#define CAN_INSTANCE_ID      (0UL)


/* The standard common published information */
#define CAN_MODULE_ID        (80)
#define CAN_VENDOR_ID        (6)
/* CAN SW SPECIFICATION VERSION */
#define CAN_SW_MAJOR_VERSION (18)
#define CAN_SW_MINOR_VERSION (0)
#define CAN_SW_PATCH_VERSION (1)
/* AUTOSAR SPECIFICATION VERSION */
#define CAN_AR_RELEASE_MAJOR_VERSION (4)
#define CAN_AR_RELEASE_MINOR_VERSION (0)
#define CAN_AR_RELEASE_PATCH_VERSION (2)

/* Reset Value */
#define CAN_RESET_VALUE     (0)

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/*message direction*/
typedef enum
{
    CAN_TX,
    CAN_RX
}Can_DirectionType_ten;

typedef struct
 {
    const Can_NodeConfigType_tst *Node_pcst;
    const Can_HardwareHandleType_tst *HardwareHandle_pcst;
 }Can_ControllerBaudrateConfigType;

/* This is the type of the external data structure
containing the overall initialization data for the CAN driver
and SFR settings affecting all controllers.
Furthermore it contains pointers to controller configuration structures.
The contents of the initialization data structure are CAN hardware specific. */
typedef struct
{
    void ( *EcuM_CheckWakeup) (EcuM_WakeupSourceType WakeupSource);
    void ( *CanIf_ControllerErrorPassive) (uint8 Controller);
    const Can_ControllerBaudrateConfigType *ControllerConfig;
    const rba_Can_BaudRateConfigType_tst  *Controller_Baud_Rate_Parameters;
    const rba_Can_PB_Parameters_tst   *Controller_PB_Parameters;
}Can_ConfigType;

/*callout function type*/
typedef struct
{
    boolean (* HohCalloutFunc) (Can_HwHandleType Hoh,
                                          Can_IdType CanId,
                                          uint8 CanDlc,
                                          const uint8 *CanSduPtr
                                          );
}Can_CalloutFuncType_tst;

/*
 ***************************************************************************************************
 * Variables declaration

 ***************************************************************************************************
 */
#define CAN_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include "Can_MemMap.h"

extern const Can_ConfigType Can_DriverConfiguration_acst[];

extern const Can_ControllerBaudrateConfigType Can_Controller_acst[];

#define CAN_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include "Can_MemMap.h"
/*
 ***************************************************************************************************
 * API extern declaration
 ***************************************************************************************************
 */

#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/*Module initialization function*/
extern void Can_Init(const Can_ConfigType *Config_pcst);
#if(CAN_VERSION_INFO_API == STD_ON)
/*Get Version info function*/
extern void Can_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif
/*Set controller mode function*/
extern Can_ReturnType Can_SetControllerMode (uint8 Controller_u8, Can_StateTransitionType Transition_en);

/*Disable controller interrupts function*/
extern void Can_EnableControllerInterrupts(uint8 Controller_u8);
/*Enable controller interrupts function*/
extern void Can_DisableControllerInterrupts(uint8 Controller_u8);

/* Check WakeUp for a given controller function */
extern Std_ReturnType Can_CheckWakeup(uint8 Controller_u8);

/*CAN Mainfunction write function*/
extern void Can_MainFunction_Write(void);

/*CAN Mainfunction Read function*/
extern void Can_MainFunction_Read(void);

/*CAN Mainfunction Busoff function*/
extern void Can_MainFunction_BusOff(void);

/*CAN Mainfunction Wakeup function*/
extern void Can_MainFunction_Wakeup(void);

/* Main function mode function */
extern void Can_MainFunction_Mode(void);

/* API to check if the requested baudrate is configured for the particular node */
extern Std_ReturnType Can_CheckBaudrate( uint8 Controller_u8, const uint32 dBaudRate_u32);

/* API to changes the baudrate for given CAN Device */
extern Std_ReturnType Can_ChangeBaudrate( uint8 Controller_u8, const uint32 dBaudRate_u32);

/* API to changes the baudrate for given CAN Device.Also supports FD baudrate.*/
extern Std_ReturnType Can_SetBaudrate(uint8 Controller_u8, uint16 BaudRateConfigID_u16);

/*API to check the specific bit status for particular time duration and return the status*/
extern Can_ReturnType Can_CheckBitStatus(const volatile Can_RegType* Reg_puo, Can_RegType MaskVal_uo, Can_RegType ChkVal_uo, Can_RegType timeout_uo);

#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

#define CAN_START_SEC_SPRAM_CODE
#include "Can_MemMap.h"

/*CAN transmit function*/
extern Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo);

#define CAN_STOP_SEC_SPRAM_CODE
#include "Can_MemMap.h"

/**************************************************************************************************/
#endif /*CAN_H*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_COMMON.18.0.1; 0     28.08.2015 ROP6KOR
*   Updated Version information
* 
* AR40_COMMON.18.0.0; 0     30.06.2015 ROP6KOR
*   CSCRM00896417: Adding new element to rba_Can_Error_Report_tst to 
*   differentiate CAN IP version
* 
* AR40_COMMON.17.10.0; 1     28.05.2015 ROP6KOR
*   Updated version information.
* 
* AR40_COMMON.17.10.0; 0     26.05.2015 ROP6KOR
*   CSCRM00835354 : Design new AR4.2.1 API Can_SetBaudrate as existing API 
*   Can_ChangeBaudrate does not consider CAN-FD baudrates.
* 
* AR40_COMMON.17.0.0; 0     27.04.2015 ROP6KOR
*   Updated CAN_SW_VERSION
* 
* AR40_COMMON.16.0.1; 0     27.02.2015 SEG6KOR
*   Change of Software Patch version
* 
* AR40_COMMON.16.0.0; 0     30.12.2014 VNU5KOR
*   Version Info updated
* 
* AR40_COMMON.15.10.0; 0     05.11.2014 SMD5KOR
*   CSCRM00615756: CAN-FD support 64 Bytes
* 
* AR40_COMMON.15.0.0; 0     20.10.2014 VNU5KOR
*   Version Info Updated
* 
* AR40_COMMON.14.0.0; 0     19.06.2014 VNU5KOR
*   CSCRM00679351 : Can_CheckBitStatus-datatype 'Can_RegType' for all CPU types
* 
* $
**********************************************************************************************************************
</BASDKey>*/

