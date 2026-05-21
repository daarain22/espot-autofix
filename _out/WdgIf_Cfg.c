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
 /*TRACE[WDGIF003] WdgIf shall not add functionality not abstract from properties from watchdog drivers*/
#include "WdgIf.h"

#if (WDGIF_DEV_ERROR_DETECT==STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif /*(WDGIF_DEV_ERROR_DETECT==STD_ON)*/


#include "rba_IoExtCy327.h"
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


 /*
 ***************************************************************************************************
 * Constants
 ***************************************************************************************************
 */

#define WDGIF_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
#include "WdgIf_MemMap.h"

/* TRACE[WDGIF018] Use DeviceIndex for selection of watchdog drivers if more then one driver*/
/* TRACE[WDGIF013] Use uint8 for Device ID*/

CONST(WdgIf_DeviceType, WDGIF_CONST_FAST_UNSPECIFIED) WdgIf_Device[WDGIF_NUMBER_OF_DEVICES] =
{   /*  WdgIf_SetModefptr                  , WdgIf_Triggerfptr                             */

    {   &Wdg_6_IfxUc1Cpu0_SetMode          , &Wdg_6_IfxUc1Cpu0_SetTriggerCondition        },
    {   &Wdg_6_IfxUc1Cpu1_SetMode          , &Wdg_6_IfxUc1Cpu1_SetTriggerCondition        },
    {   &Wdg_6_IfxUc1Cpu2_SetMode          , &Wdg_6_IfxUc1Cpu2_SetTriggerCondition        },
    {   &Wdg_6_IfxUc1Safety_SetMode        , &Wdg_6_IfxUc1Safety_SetTriggerCondition      }
};

#define WDGIF_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
#include "WdgIf_MemMap.h"



 /*
 ***************************************************************************************************
 * Function Definitions
 ***************************************************************************************************
 */


#define WDGIF_START_SEC_CODE
#include "WdgIf_MemMap.h"

/* Legacy Functions: */

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_RequestQuery(void)
{
    return rba_IoExtCy327_RequestQuery();
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetResponseTime(VAR(uint32,AUTOMATIC) tiResponseTime_u32)
{
    return rba_IoExtCy327_SetRespTime(tiResponseTime_u32);
}

/************************************************************************************************************************
* Name              :   WdgIf_Rb_GetRequest
* Description       :   Invokes a call to rba_IoExtCy327_GetRequest.
                        If a stabi IC e.g. rba_IoExtCy327 is configured as External Watchdog Module,
						then WdgIf_Rb_GetReq invoke a call
						to rba_IoExtCy327_GetRequest();
* Parameters[in]    :   Structure type WdgIf_RequestType_t which is typecast to
						Structure type WdgIf_Rb_RequestType_tst when provided to stabi IC API
						e.g. rba_IoExtCy327_GetRequest
* Limitations       :   None
* Return Value      :   Std_ReturnType
* Note              :   Input parameter for rba_IoExtCy327_GetRequest is a new structure of type
                        WdgIf_Rb_RequestType_tst. Thus WdgIf_Rb_GetRequest provides type cast while invoking the call.
						Ex: rba_IoExtCy327_GetRequest((WdgIf_Rb_RequestType_tst*)xRequest_pst);
************************************************************************************************************************/
FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRequest(P2VAR(WdgIf_RequestType_t,AUTOMATIC,WDGIF_APPL_DATA)xRequest_pst)
{
/* MISRA RULE 11.4 VIOLATION: CSCRM00522972: Type casting is required as per the change request. More info is provided in the CSCRM. */
    return rba_IoExtCy327_GetRequest((WdgIf_Rb_RequestType_tst*)xRequest_pst);
}

/************************************************************************************************************************
* Name              :   WdgIf_Rb_GetReq
* Description       :   Invokes a call to rba_IoExtCy327_GetRequest not rba_IoExtCy327_GetReq.
                        e.g. If a stabi IC rba_IoExtCy327 is configured as External Watchdog Module, then WdgIf_Rb_GetReq
						invoke a call to rba_IoExtCy327_GetRequest()
						Note: As rba_IoExtCy327_GetReq API is not availabe for COMP: WdgIf AR40.3.1,
						the function invokes rba_IoExtCy327_GetRequest() instead.
* Parameters[in]    :   Structure of type WdgIf_Rb_RequestType_tst
* Limitations       :   None
* Return Value      :   Std_ReturnType
************************************************************************************************************************/
FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetReq(P2VAR(WdgIf_Rb_RequestType_tst,AUTOMATIC,WDGIF_APPL_DATA)xRequest_pst)
{
    return rba_IoExtCy327_GetRequest(xRequest_pst);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetResponse (VAR(uint32,AUTOMATIC) xResponseValue_u32)
{
    return rba_IoExtCy327_SetResponse(xResponseValue_u32);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_Transmit(void)
{
    return rba_IoExtCy327_Transmit();
}

FUNC(void, WDGIF_CODE) WdgIf_Rb_WatchDogHandle(void)
{
    rba_IoExtCy327_WD_Hdl();
}

FUNC(uint32, WDGIF_CODE) WdgIf_Rb_WatchDogAnswer(VAR(uint8,AUTOMATIC) xQuery_u8)
{
    return rba_IoExtCy327_WD_Answer(xQuery_u8);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRegCanTdi(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b)
{
    return rba_IoExtCy327_GetReg_Can_Tdi(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRegInitWdr(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b)
{
    return rba_IoExtCy327_GetReg_Init_Wdr(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRegWda(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b)
{
    return rba_IoExtCy327_GetReg_Wda(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetWda(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b)
{
    return rba_IoExtCy327_Get_Wda(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetRegCanTdi(VAR(boolean,AUTOMATIC) isActive_b)
{
    return rba_IoExtCy327_SetReg_Can_Tdi(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetRegInitWdr(VAR(boolean,AUTOMATIC) isActive_b)
{
    return rba_IoExtCy327_SetReg_Init_Wdr(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetReg_Tst0(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b)
{
    return rba_IoExtCy327_GetReg_Tst0(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetReg_Tst0(VAR(boolean,AUTOMATIC) isActive_b)
{
    return rba_IoExtCy327_SetReg_Tst0(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetReg_Tst1(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b)
{
    return rba_IoExtCy327_GetReg_Tst1(isActive_b);
}

FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetReg_Tst1(VAR(boolean,AUTOMATIC) isActive_b)
{
    return rba_IoExtCy327_SetReg_Tst1(isActive_b);
}

#define WDGIF_STOP_SEC_CODE
#include "WdgIf_MemMap.h"



#define WDGIF_START_SEC_CODE_FAST
#include "WdgIf_MemMap.h"
/* TRACE[WDGIF047] Mandatory Interfaces Wdg_SetMode, Wdg_SetTriggerCondition Impemented*/
/* TRACE[WDGIF048] Optional Interface Det_ReportError used*/

/************************************************************************************************************************
* Name              :   WdgIf_SetMode
* Description       :   Map the service WdgIf_SetMode to the service Wdg_SetMode of
*                       the corresponding Watchdog driver
* Parameters[in]    :   Device index to identify the watchdog driver instance,
*                       WdgMode(Watchdog driver mode)
* Limitations       :   None
* Return Value      :   Std_ReturnType
************************************************************************************************************************/
/* TRACE[WDGIF042],[WDGIF043] Sets the current mode of the watchdog driver */
/* TRACE[WDGIF026] Inteface to provide Mode Switching*/
FUNC(Std_ReturnType, WDGIF_CODE_FAST) WdgIf_SetMode(VAR(uint8,AUTOMATIC) DeviceIndex, VAR(WdgIf_ModeType,AUTOMATIC) WdgMode)
{
    VAR(Std_ReturnType,AUTOMATIC) ReturnStatus;
    /* TRACE[WDGIF028] Perform Check for Device Index ID*/
    
    if (DeviceIndex >= WDGIF_NUMBER_OF_DEVICES)
    {   /* TRACE[WDGIF032] Perform reporting of Detected development errors*/
        /* TRACE[WDGIF031] Perform checking of DET parameters*/
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(WDGIF_MODULE_ID, WDGIF_INSTANCE_ID, WDGIF_SETMODE_SERVICEID, WDGIF_E_PARAM_DEVICE);
        return E_NOT_OK;
    }

    /* TRACE[WDGIF057] Return value from Wdg_SetMode as return from WdgIf_SetMode*/
	ReturnStatus = WdgIf_Device[DeviceIndex].SetMode(WdgMode);
    return ReturnStatus;
}

/************************************************************************************************************************
* Name              :	WdgIf_SetTriggerCondition
* Description       :   Map the service WdgIf_SetTriggerCondition to the service
*                       Wdg_SetTriggerCondition of the corresponding Watchdog driver
* Parameters[in]    :   Device Index to identify the watchdog driver instance,
*                       Timeout value for setting the trigger counter
* Limitations       :   None
* Return Value	    :	Void
************************************************************************************************************************/
/* TRACE[WDGIF044],[WDGIF045] Sets the trigger condition to reset the watchdog timeout counter*/
/* TRACE[WDGIF026] Inteface to provide Trigger*/
FUNC(void, WDGIF_CODE_FAST) WdgIf_SetTriggerCondition(VAR(uint8,AUTOMATIC) DeviceIndex, VAR(uint16,AUTOMATIC) Timeout)
{
    /* TRACE[WDGIF028] Perform Check for Device Index ID*/
    
    if (DeviceIndex >= WDGIF_NUMBER_OF_DEVICES)
    {
        /* TRACE[WDGIF032] Perform reporting of Detected development errors*/
        /* TRACE[WDGIF031] Perform checking of DET parameters*/
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(WDGIF_MODULE_ID, WDGIF_INSTANCE_ID, WDGIF_TRIGGER_SERVICEID, WDGIF_E_PARAM_DEVICE);
        return;
    }

    WdgIf_Device[DeviceIndex].SetTriggerCondition(Timeout);
    return;
}

#define WDGIF_STOP_SEC_CODE_FAST
#include "WdgIf_MemMap.h"



#define WDGIF_START_SEC_CODE_SLOW
#include "WdgIf_MemMap.h"
/************************************************************************************************************************
* Name              :	WdgIf_GetVersionInfo
* Description       :   Returns the version information of the WdgIf module
* Parameters[in]    :	None
* Limitations       :   None
* Return Value      :	Pointer to where to store the version information of WdgIf module
************************************************************************************************************************/
/* TRACE[WDGIF046] Returns the version info of WdgIf module*/
FUNC(void, WDGIF_CODE_SLOW) WdgIf_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, WDGIF_APPL_DATA)VersionInfoPtr)
{

    /* TRACE[WDGIF058] Check for NULL pointer */
    
    if (VersionInfoPtr == NULL_PTR)
    {
        /* TRACE[WDGIF032] Perform reporting of Detected development errors*/
        /* TRACE[WDGIF031] Perform checking of DET parameters*/
        /* As per AUTOSAR spec of DET, the function 'Det_ReportError' always returns E_OK. So the return value can be ignored, and hence it is type casted to type void.*/
        (void)Det_ReportError(WDGIF_MODULE_ID, WDGIF_INSTANCE_ID, WDGIF_GETVERSIONINFO_SERVICEID, WDGIF_E_INV_POINTER);
        return;
    }
	

    /* TRACE[WDGIF035] Return a fixed format or Version Info*/
    VersionInfoPtr->vendorID = WDGIF_VENDOR_ID;
    VersionInfoPtr->moduleID = WDGIF_MODULE_ID;
    VersionInfoPtr->sw_major_version = WDGIF_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = WDGIF_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = WDGIF_SW_PATCH_VERSION;

    return;
}
#define WDGIF_STOP_SEC_CODE_SLOW
#include "WdgIf_MemMap.h"


