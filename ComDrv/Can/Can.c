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
* $Class_____:C$
* $Name______:Can$
* $Variant___:AR40_COMMON.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/

/* module import interface */
#include "Can.h"
#include "CanIf.h"
#include "CanIf_Cbk.h"
#include "rba_Can.h"
#include "Dem.h"
#if (CAN_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "rba_Can_Cfg_SchM.h"
#include "Can_Prv.h"



#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION != CAN_AR_RELEASE_MAJOR_VERSION))
    #error "CANIF AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANIF_AR_RELEASE_MINOR_VERSION) || (CANIF_AR_RELEASE_MINOR_VERSION != CAN_AR_RELEASE_MINOR_VERSION))
    #error "CANIF AUTOSAR minor version undefined or mismatched"
#endif


#if (CAN_DEV_ERROR_DETECT != STD_OFF)
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != CAN_AR_RELEASE_MAJOR_VERSION))
    #error "DET AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != CAN_AR_RELEASE_MINOR_VERSION))
    #error "DET AUTOSAR minor version undefined or mismatched"
#endif
#endif


#if(CAN_WAKEUP_PROCESSING != WAKEUP_OFF)
#error "As of this release the WAKE UP is not supported."
#endif

/*
***************************************************************************************************
* Constants definition
***************************************************************************************************
*/
/* State of Driver */
#define CAN_UNINIT  FALSE
#define CAN_READY   TRUE
#define CAN_START_SEC_DEFAULT_RAM0_CLEARED_32


#include "Can_MemMap.h"
/*Global pointer to Can_PBParameters_x[]*/
static const rba_Can_PB_Parameters_tst* Can_PBPtr_pcst;

#define CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_32
#include "Can_MemMap.h"
/*
***************************************************************************************************
* Type definitions
***************************************************************************************************
*/
typedef enum
{
    CAN_E_PARAM_POINTER=1,
    CAN_E_PARAM_HANDLE,
    CAN_E_PARAM_DLC,
    CAN_E_PARAM_CONTROLLER,
    CAN_E_UNINIT,
    CAN_E_TRANSITION,
    CAN_E_DATALOST,
    CAN_E_PARAM_BAUDRATE
} Can_FunctionDetType;

/*
***************************************************************************************************
* Variables definition
***************************************************************************************************
*/
#define CAN_START_SEC_SMALL_RAM0_INIT_8
#include "Can_MemMap.h"
/* Can_Init Global Variable */
static boolean Can_DriverState_MP = CAN_UNINIT;
#define CAN_STOP_SEC_SMALL_RAM0_INIT_8
#include "Can_MemMap.h"
/*
***************************************************************************************************
* used functions  definitions
***************************************************************************************************
*/

/**
***************************************************************************************************
* Can_Init - This functions will Initialise the CAN Driver module
*
* This function initialises all the static variables, global variables. The Can Init status variable is
* initialized to CANIF_CS_STOPPED and all Hardware controllers are initialized.
*
*
* \param Can_ConfigType    - Can_ConfigType structure will contains CANIF callback functions
*                             and configuration data
* \seealso         CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_Init(const Can_ConfigType *Config_pcst)
{
    /*Start of run time measurement*/
    TIMETRACK_START()
    TIMETRACK_INIT()

    /* Report good condition to production Error */
    Dem_ReportErrorStatus(CAN_E_TIME_OUT,DEM_EVENT_STATUS_PASSED);

    #if(CAN_DPRAM_CHECK != STD_OFF)
    Dem_ReportErrorStatus(DemConf_DemEventParameter_CAN_E_HW_ERROR,DEM_EVENT_STATUS_PASSED);
    #endif

    /*if confg pointer is null then report error and exit the function*/
    CAN_DET_REPORT_ERROR(Config_pcst==(Can_ConfigType *)NULL_PTR,CAN_INSTANCE_ID,CAN_APIID_INIT, CAN_E_PARAM_POINTER)

    /*if driver state is not CAN_UNINIT, then report error and exit the function*/
    CAN_DET_REPORT_ERROR(Can_DriverState_MP != CAN_UNINIT,CAN_INSTANCE_ID,CAN_APIID_INIT, CAN_E_TRANSITION)

    rba_Can_Init(Config_pcst);

    /* Initializing the Can_PBPtr_pcst value to the current configuration parameters*/
    Can_PBPtr_pcst = Config_pcst->Controller_PB_Parameters;

    /* Set the CAN Driver State to Ready */
    Can_DriverState_MP= CAN_READY;

    (void)(Can_DriverState_MP) ;
    (void)(Can_PBPtr_pcst);

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_INIT)
}
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_CheckBitStatus -    This function will check the status of bit set/clear and provides a wait
*                         time of one frame length.Returns CAN_OK if successful else CAN_NOT_OK
*                         i.e Utility function that polls a certain HW register and checks whether
*                         some bit is set. Returns OK if bit is set whithin specified time.
*                         very useful for busy waiting some fast HW changes
*                         Report to DEM error if it is CAN_NOT_OK.
*
* \param Reg_puo    - Register which holds the corresponding bit
* \param MaskVal_uo - Mask value
* \param ChkVal_uo  - Value to be checked against Reg_puo
* \param ChkVal_uo  - timeout_uo
*
* \return Can_ReturnType
* \retval CAN_OK, CAN_NOT_OK
*
* \seealso
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
Can_ReturnType Can_CheckBitStatus(const volatile Can_RegType* Reg_puo, Can_RegType MaskVal_uo, Can_RegType ChkVal_uo, Can_RegType timeout_uo)
{
    /*Start of run time measurement*/
    TIMETRACK_START()
    /* Return value */
    Can_ReturnType Status_en;
    TickType timeCpu;

    /* Initialization of local variable and usage to avoid warning  "unusage of variable without initialization" */
    timeCpu   = (TickType)CAN_RESET_VALUE;

    if(timeCpu != (TickType)CAN_RESET_VALUE)
    {}

    Status_en = CAN_NOT_OK;

    /* Read the timer value: */
    Can_Cfg_TimerStartusec(&timeCpu);

    do
    {
        if((*Reg_puo & MaskVal_uo) == ChkVal_uo)
        {
            Status_en = CAN_OK;
            break;
        }
        else
        {
            /* intentionally left blank */
        }
    /* MR12 RULE 10.4 VIOLATION: Warning is "Not Critical" since it depends on user implementation for checking whether timer is elapsed */
    }while(!(Can_Cfg_TimerElapsed(&timeCpu, timeout_uo)));

    if(Status_en == CAN_NOT_OK)
    {
        /* check once again, just in case, and report production Error */
        if((*Reg_puo & MaskVal_uo) != ChkVal_uo)
        {
            Dem_ReportErrorStatus(CAN_E_TIME_OUT,DEM_EVENT_STATUS_FAILED);
        }
        else
        {
            /*Good condition within a bad condition check*/
            Status_en= CAN_OK;
        }
    }
    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_CHECKBIT)
    return Status_en;
}
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_GetVersionInfo - This functions will Give the version of the S/W used
*
*
* \param   Std_VersionInfoType   Version structure
*
* \seealso         CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
#if(CAN_VERSION_INFO_API == STD_ON)
void Can_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{

    CAN_DET_REPORT_ERROR(VersionInfoPtr == NULL_PTR,CAN_INSTANCE_ID,CAN_APIID_INITCONTROLLER,CAN_E_PARAM_POINTER)
    VersionInfoPtr->vendorID = CAN_VENDOR_ID;
    VersionInfoPtr->moduleID = CAN_MODULE_ID;
    VersionInfoPtr->sw_major_version = CAN_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = CAN_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = CAN_SW_PATCH_VERSION;


}
#endif
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_DisableControllerInterrupts - This functions will disable all interrupts for a Node
* \param Controller_u8         - Node
*
* \seealso         CAN-API description
* \as of now nothing is implemented
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_DisableControllerInterrupts(uint8 Controller_u8)
{

   (void) Controller_u8 ;/*dummy implementation for backward compatibility*/

}
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
/**
***************************************************************************************************
* Can_EnableControllerInterrupts - This functions will Enable all interrupts for a Node
* \param Controller_u8         - Node
*
* \seealso         CAN-API description
* as of now nothing is implemented
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_EnableControllerInterrupts(uint8 Controller_u8)
{
    (void) Controller_u8 ;
    /*dummy implementation for backward compatibility*/

}   /*End of Can_EnableControllerInterrupts()*/
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_SetControllerMode - This functions will set the controller to the given mode
* \param Controller_u8         - Node
* \param Transition_en         - Mode Type
*  Return Value       : CAN_OK,CAN_NOT_OK
*
* \seealso         CAN-API description
* \usedresources
* Note: when CANLITE switch is active, simulate Sleep and WakeUp processing for CanSm, Sleep and WakeUp
* will be not supported. (for CanLite  Config this States are not available)
* Note: if CANLITE switch is active then also STOP is not supported.
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
Can_ReturnType Can_SetControllerMode (uint8 Controller_u8, Can_StateTransitionType Transition_en)
{
    Can_ReturnType returnVal_en = CAN_NOT_OK;  /* start pessimistic but safe*/

    #if (CANDRV_LITE_CONFIGURATION == STD_OFF)
    /*if true a state Transition might be possible. Will signal to rba can monitoring*/
    boolean stateTransitionPossible_b = FALSE;
    CanIf_ControllerModeType requestedState_en = CANIF_CS_UNINIT;
    #endif

    /*Start of run time measurement*/
    TIMETRACK_START()

    /*if driver state is not CAN_READY, then report error and exit the function*/
    CAN_DET_REPORT_ERROR_NOTOK(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,
    CAN_APIID_SETCONTROLLERMODE,CAN_E_UNINIT)
    /* Check for Max Controllers */
    CAN_DET_REPORT_ERROR_NOTOK(Controller_u8>= (Can_PBPtr_pcst->Number_Nodes_u8),CAN_INSTANCE_ID,CAN_APIID_SETCONTROLLERMODE,
    CAN_E_PARAM_CONTROLLER)
    /* Check for Max Transition */
    CAN_DET_REPORT_ERROR_NOTOK(Transition_en >= CAN_T_MAXTRANSITION,CAN_INSTANCE_ID,
    CAN_APIID_SETCONTROLLERMODE,CAN_E_TRANSITION)

    switch (Transition_en)
    {
        case CAN_T_START:
        {
            #if (CANDRV_LITE_CONFIGURATION == STD_OFF)
                /* Test for Stop mode..If not report DET error*/
                CAN_DET_REPORT_ERROR_NOTOK(rba_Can_Status_ast[Controller_u8].ControllerState_en != CANIF_CS_STOPPED,
                CAN_INSTANCE_ID,CAN_APIID_SETCONTROLLERMODE,CAN_E_TRANSITION)
            #endif
            if(CAN_OK == rba_Can_SetCtrlMode_Start(Controller_u8))
            {
                #if (CANDRV_LITE_CONFIGURATION == STD_OFF)
                requestedState_en = CANIF_CS_STARTED;
                stateTransitionPossible_b = TRUE;
                #endif

                returnVal_en = CAN_OK;
            }
            else
            {
                /* failed. nothing todo*/
            }
            break;
        }

    #if (CANDRV_LITE_CONFIGURATION == STD_OFF)
        case CAN_T_SLEEP:
        {
            /*Report DET error if CAN is not in stop and sleep mode*/
          CAN_DET_REPORT_ERROR_NOTOK(((rba_Can_Status_ast[Controller_u8].ControllerState_en!=CANIF_CS_STOPPED)&&
		  (rba_Can_Status_ast[Controller_u8].ControllerState_en!=CANIF_CS_SLEEP)),
            CAN_INSTANCE_ID,CAN_APIID_SETCONTROLLERMODE,CAN_E_TRANSITION)

            #if(CAN_WAKEUP_PROCESSING != WAKEUP_OFF)
            if(E_OK == rba_Can_SetCtrlMode_Sleep(Controller_u8))
            {
                    /* Update the RequestedState to CANIF_CS_SLEEP */
                    requestedState_en = CANIF_CS_SLEEP;
                    stateTransitionPossible_b = TRUE;
                    returnVal_en = CAN_OK;
            }
            else
            {
                /* failed. no action needed. */
            }
            #else
                requestedState_en = CANIF_CS_SLEEP;
                stateTransitionPossible_b = TRUE;
                returnVal_en = CAN_OK;
            #endif /*(CAN_WAKEUP_PROCESSING != WAKEUP_OFF)*/
            break;
        }
        case CAN_T_WAKEUP:
        {
            /*Report DET error if CAN is not in sleep mode*/
            CAN_DET_REPORT_ERROR_NOTOK(rba_Can_Status_ast[Controller_u8].ControllerState_en!=CANIF_CS_SLEEP,
            CAN_INSTANCE_ID,CAN_APIID_SETCONTROLLERMODE,CAN_E_TRANSITION)

            #if(CAN_WAKEUP_PROCESSING != WAKEUP_OFF)
            if(E_OK == rba_Can_SetCtrlMode_WakeUp(Controller_u8))
            {
                stateTransitionPossible_b = TRUE;
                requestedState_en = CANIF_CS_STOPPED;
                returnVal_en = CAN_OK;
            }
            else
            {
                /* failed. no action needed. */
            }
            #else     /*dummy implementation */
                requestedState_en = CANIF_CS_STOPPED;
                stateTransitionPossible_b = TRUE;
                returnVal_en = CAN_OK;
            #endif

            break;
        }
        case CAN_T_STOP:
        {
            /* No DET report as it is expected to have state transition from Start or Stop or Sleep */

            if (CAN_OK == rba_Can_SetCtrlMode_Stop(Controller_u8))
            {
                stateTransitionPossible_b = TRUE;
                requestedState_en = CANIF_CS_STOPPED;
                returnVal_en = CAN_OK;
            }
            else
            {
                 /* failed. nothing to do*/
            }
            break;
        }
    #endif  /* (CANDRV_LITE_CONFIGURATION == STD_OFF) */

        default:
        {
            returnVal_en = CAN_NOT_OK;
            break;
        }
    }

    #if (CANDRV_LITE_CONFIGURATION == STD_OFF)
    /* A state transition can be detected now. Signal it to rbaCan */
    if(stateTransitionPossible_b == TRUE)
    {
        SchM_Enter_Can_StartStop_NoNest();

        /* Signal to rba Can that a transition may be possible. He should check its own state in polling */
        rba_Can_Status_ast[Controller_u8].StateTransition_b = TRUE;
        rba_Can_Status_ast[Controller_u8].RequestedState_en = requestedState_en;

        SchM_Exit_Can_StartStop_NoNest();

        /* give a chance to mode polling to react fast to the changes performed in this function*/
        rba_Can_MainFunction_Mode();
    }
    #endif

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_SETCTRLMODE)

    return returnVal_en;
}   /*End of Can_SetControllerMode()*/
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_MainFunction_Mode - This functions will check the whether the controller mode has changed and call
* the  Callback function
*
*
* \seealso         CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_MainFunction_Mode(void)
{
    /*Start of run time measurement*/
    TIMETRACK_START()
#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
    /* Report to DET if Can is not initialized */
    CAN_DET_REPORT_ERROR(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,CAN_APIID_MAINFUNCTION_MODE,
    CAN_E_UNINIT)

    rba_Can_MainFunction_Mode();
#endif
    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_MAINMODE)
}
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_Write - This functions will transmit the given contents on the bus
*
* \param Hth         - Hardware Transmit Handle
* \param PduInfo     - Pointer to PDU, which shall be transmitted
*  Return Value       : CAN_OK,CAN_BUSY
*
* \seealso         CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_SPRAM_CODE
#include "Can_MemMap.h"
Can_ReturnType Can_Write (Can_HwHandleType Hth, const Can_PduType *PduInfo)
{
    Can_ReturnType Status_en;

    /*Start of run time measurement*/
    TIMETRACK_START()

    /* Start of Hardware independent code part */
    CAN_DET_REPORT_ERROR_NOTOK(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,CAN_APIID_WRITE,
    CAN_E_UNINIT)
    /* Check for Max Controllers */
    CAN_DET_REPORT_ERROR_NOTOK(Hth>=((Can_PBPtr_pcst->Number_TxHandles_u16) + (Can_PBPtr_pcst->Number_RxHandles_u16)),CAN_INSTANCE_ID,CAN_APIID_WRITE,
    CAN_E_PARAM_HANDLE)
    CAN_DET_REPORT_ERROR_NOTOK(PduInfo==NULL_PTR,CAN_INSTANCE_ID,CAN_APIID_WRITE,
    CAN_E_PARAM_POINTER)
    CAN_DET_REPORT_ERROR_NOTOK(PduInfo->sdu ==NULL_PTR,CAN_INSTANCE_ID,CAN_APIID_WRITE,
    CAN_E_PARAM_POINTER)

    Status_en = rba_Can_Write(Hth, PduInfo);

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_WRITE)
    return Status_en;
}   /*End of Can_Write()*/
#define CAN_STOP_SEC_SPRAM_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_MainFunction_Write - This functions will check the status of Message and call corresponding
*    Callback functions if the message is sucessfully transmitted on the bus
*
*
* \seealso         CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_MainFunction_Write(void)
{
#if(CAN_TX_PROCESSING ==CAN_AR_POLLING)
    /*Start of run time measurement*/
    TIMETRACK_START()

    /*if driver state is not CAN_READY, then report error and exit the function*/
    CAN_DET_REPORT_ERROR(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,CAN_APIID_MAINFUNCTION_WRITE,
    CAN_E_UNINIT)

    rba_Can_PolingProcessing_Tx();

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_MAINWRITE)
#endif
}   /*End of Can_MainFunction_Write()*/
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_MainFunction_Read - This functions will check the whether the new Message is arrived is for
*                         which controller types.
* \return     void
* \retval     void
* \seealso         CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_MainFunction_Read(void)
{
#if(CAN_RX_PROCESSING == CAN_AR_POLLING)
    /*Start of run time measurement*/
    TIMETRACK_START()

    /*if driver state is not CAN_READY, then report error and exit the function*/
    CAN_DET_REPORT_ERROR(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,CAN_APIID_MAINFUNCTION_READ,CAN_E_UNINIT)

    rba_Can_PolingProcessing_Rx();

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_MAINREAD)
#endif
}   /*End of Can_MainFunction_Read()*/
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_MainFunction_Busoff - This functions will check the whether the node is Busoff and Invoke the
* the  Callback function
*
*
* \seealso         CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_MainFunction_BusOff(void)
{
#if(CAN_BUSOFF_PROCESSING == CAN_AR_POLLING)
    uint8 index_u8;
    /*Start of run time measurement*/
    TIMETRACK_START()

    /*if driver state is not CAN_READY, then report error and exit the function*/
    CAN_DET_REPORT_ERROR(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,CAN_APIID_MAINFUNCTION_BUSOFF,CAN_E_UNINIT)
    /*loop through all the nodes*/
    for(index_u8 = 0;index_u8 < (Can_PBPtr_pcst->Number_Nodes_u8);index_u8++)
    {
        rba_Can_BusErrorHandler(index_u8);
    }

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_MAINBUSOFF)
#endif
}   /*End of Can_MainFunction_BusOff()*/
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_CheckBaudRate - Checks if the requested baudrate is configured for the particular node.
* \param Controller_u8   Node
* \param dBaudRate_u32   Baudrate
* \return
* \retval   Std_ReturnType
* \retval E_OK   if the requested Baudrate is configured for the node in Baudrate configuration table
* \retval E_NOT_OK  if the requested Baudrate is not configured for the particular node in Baudrate
*   configuration table
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
Std_ReturnType Can_CheckBaudrate( uint8 Controller_u8, const uint32 dBaudRate_u32)
{
#if(CAN_CHANGE_BAUDRATE_API==STD_ON)
    /*Start of run time measurement*/
    TIMETRACK_START()
    Std_ReturnType Status;    /* Function return value */
    /*Notify DET if Can is not initialised*/
    CAN_DET_REPORT_ERROR_ENOTOK(( Can_DriverState_MP != CAN_READY ),CAN_INSTANCE_ID,CAN_APIID_CHECKBAUDRATE,CAN_E_UNINIT)
    /*Notify DET if Controller Id is invalid*/
    CAN_DET_REPORT_ERROR_ENOTOK((Controller_u8>=(Can_PBPtr_pcst->Number_Nodes_u8)),CAN_INSTANCE_ID,CAN_APIID_CHECKBAUDRATE,CAN_E_PARAM_CONTROLLER)

	Status = rba_Can_CheckBaudrate(Controller_u8, dBaudRate_u32);

    /* If the requested baudrate is invalid, report to DET */
    CAN_DET_REPORT_ERROR_ENOTOK((Status == E_NOT_OK),CAN_INSTANCE_ID,CAN_APIID_CHECKBAUDRATE,CAN_E_PARAM_BAUDRATE)

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_CHECKBAUDRATE)
    return (Status);
#else
    (void)Controller_u8;
    (void)dBaudRate_u32;
    return (E_OK);
#endif
}
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_ChangeBaudRate -  Changes the baudrate for given CAN Device.
*
* This  function changes the baudrate of a node for valid baudrates which are configured
* in Baudrate configuration table.
*
* \param Controller_u8   Node
* \param dBaudRate_u32   Baudrate
* \return
* \retval   Std_ReturnType
* \retval E_OK   if the Baudrate is changed sucessfully
* \retval E_NOT_OK  if unable to change the requested Baudrate
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
Std_ReturnType Can_ChangeBaudrate( uint8 Controller_u8, const uint32 dBaudRate_u32)
{
#if(CAN_CHANGE_BAUDRATE_API==STD_ON)
    /*Start of run time measurement*/
    TIMETRACK_START()
    Std_ReturnType Status;    /* Function return value */

    /*Notify DET if Can is not initialised*/
    CAN_DET_REPORT_ERROR_ENOTOK((Can_DriverState_MP != CAN_READY),CAN_INSTANCE_ID,
            CAN_APIID_CHANGEBAUDRATE,CAN_E_UNINIT)

    /* Check for Max Controllers */
    CAN_DET_REPORT_ERROR_ENOTOK((Controller_u8 >= (Can_PBPtr_pcst->Number_Nodes_u8)),CAN_INSTANCE_ID,
            CAN_APIID_CHANGEBAUDRATE,CAN_E_PARAM_CONTROLLER)
#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
    /* Test for Stop mode..If not report DET error*/
    CAN_DET_REPORT_ERROR_ENOTOK((rba_Can_Status_ast[Controller_u8].ControllerState_en!=CANIF_CS_STOPPED),
    CAN_INSTANCE_ID,CAN_APIID_CHANGEBAUDRATE,CAN_E_TRANSITION)
#endif

	Status = rba_Can_ChangeBaudrate(Controller_u8, dBaudRate_u32);

    /*If the requested baudrate is invalid, report to DET*/
    CAN_DET_REPORT_ERROR_ENOTOK((Status==E_NOT_OK),CAN_INSTANCE_ID,CAN_APIID_CHANGEBAUDRATE,CAN_E_PARAM_BAUDRATE)

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_CHANGEBAUDRATE)
    return (Status);
#else
    (void)Controller_u8;
    (void)dBaudRate_u32;
    return (E_OK);
#endif
}
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/**
***************************************************************************************************
* Can_SetBaudRate -  Changes the baudrate for given CAN Device.
*
* This  function changes the baudrate of a node for valid baudrateConfigID which are configured
* in Baudrate configuration table.
*
* \param Controller_u8          Node
* \param BaudRateConfigID_u16   BaudrateConfigID
* \return
* \retval           Std_ReturnType
* \retval E_OK      if the Baudrate is changed sucessfully
* \retval E_NOT_OK  if unable to change to the requested Baudrate Configuration
* \seealso          CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
Std_ReturnType Can_SetBaudrate( uint8 Controller_u8, uint16 BaudRateConfigID_u16 )
{
#if(CAN_SET_BAUDRATE_API == STD_ON )
    /*Start of run time measurement*/
    TIMETRACK_START()
    Std_ReturnType Status;    /* Function return value */

    /*Notify DET if Can is not initialised*/
    CAN_DET_REPORT_ERROR_ENOTOK((Can_DriverState_MP != CAN_READY),CAN_INSTANCE_ID,
            CAN_APIID_SETBAUDRATE,CAN_E_UNINIT)

    /* Check for Max Controllers */
    CAN_DET_REPORT_ERROR_ENOTOK((Controller_u8 >= (Can_PBPtr_pcst->Number_Nodes_u8)),CAN_INSTANCE_ID,
            CAN_APIID_SETBAUDRATE,CAN_E_PARAM_CONTROLLER)
#if (CANDRV_LITE_CONFIGURATION == STD_OFF)
    /* Test for Stop mode..If not report DET error*/
    CAN_DET_REPORT_ERROR_ENOTOK((rba_Can_Status_ast[Controller_u8].ControllerState_en!=CANIF_CS_STOPPED),
    CAN_INSTANCE_ID,CAN_APIID_SETBAUDRATE,CAN_E_TRANSITION)
#endif

    Status = rba_Can_SetBaudrate(Controller_u8, BaudRateConfigID_u16);

    /*If the requested BaudRateConfigID is invalid, report to DET*/
    CAN_DET_REPORT_ERROR_ENOTOK((Status==E_NOT_OK),CAN_INSTANCE_ID,CAN_APIID_SETBAUDRATE,CAN_E_PARAM_BAUDRATE)

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_SETBAUDRATE)
    return (Status);
#else
    (void)Controller_u8;
    (void)BaudRateConfigID_u16;
    return (E_OK);
#endif
}

#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
/**
***************************************************************************************************
* Can_MainFunction_Wakeup - This functions will check the whetherthe node has wakedup and Invoke
* the Callback function
* \return     void
* \retval     void
* \seealso CAN-API description
* \usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
void Can_MainFunction_Wakeup(void)
{
#if(CAN_WAKEUP_PROCESSING == CAN_AR_POLLING)
    uint8 index_u8;
    /*Start of run time measurement*/
    TIMETRACK_START()

    /*if driver state is not CAN_READY, then report error and exit the function*/
    CAN_DET_REPORT_ERROR(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,CAN_APIID_MAINFUNCTION_WAKEUP,CAN_E_UNINIT)
    /*loop through all the nodes*/
    for(index_u8=0;index_u8<(Can_PBPtr_pcst->Number_Nodes_u8);index_u8++)
    {
        rba_Can_WakeUpHandler(index_u8);
    }

    /*End of run time measurement*/
    TIMETRACK_FINISH(CANFUNC_MAINWAKEUP)
#endif /* #if(CAN_WAKEUP_PROCESSING == CAN_AR_POLLING) */
}   /*End of Can_MainFunction_Wakeup()*/
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/***************************************************************************************************
* Can_CheckWakeup - This functions will check the whether the node has detected wakeup
* and return CAN_OK on true,else returns CAN_NOT_OK
*
*
* seealso CAN-API description
* usedresources
***************************************************************************************************
*/
#define CAN_START_SEC_DEFAULT_CODE
#include "Can_MemMap.h"
Std_ReturnType Can_CheckWakeup(uint8 Controller_u8)
{
#if(CAN_WAKEUP_PROCESSING != WAKEUP_OFF)
    /*if driver state is not CAN_READY, then report error and exit the function*/
    CAN_DET_REPORT_ERROR_NOTOK(Can_DriverState_MP != CAN_READY,CAN_INSTANCE_ID,CAN_APIID_CBK_WAKEUP,CAN_E_UNINIT)
    /* Check for Max Controllers */
    CAN_DET_REPORT_ERROR_NOTOK(Controller_u8 >= (Can_PBPtr_pcst->Number_Nodes_u8),CAN_INSTANCE_ID,CAN_APIID_CBK_WAKEUP,
    CAN_E_PARAM_CONTROLLER)

    return (rba_Can_Check_WakeUp(Controller_u8));
#else
   (void)Controller_u8;
   return(E_OK);
#endif /* #if(CAN_WAKEUP_PROCESSING != WAKEUP_OFF) */
}   /*End of Can_CheckWakeup()*/
#define CAN_STOP_SEC_DEFAULT_CODE
#include "Can_MemMap.h"

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_COMMON.18.0.1; 0     18.08.2015 ROP6KOR
*   CSCRM00955900 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_COMMON.17.10.0; 1     29.05.2015 ROP6KOR
*   added new enum CAN_E_PARAM_BAUDRATE in Can_FunctionDetType.
* 
* AR40_COMMON.17.10.0; 0     26.05.2015 ROP6KOR
*   CSCRM00835354 : Design new AR4.2.1 API Can_SetBaudrate as existing API 
*   Can_ChangeBaudrate does not consider CAN-FD baudrates.
* 
* AR40_COMMON.16.0.1; 0     27.02.2015 SEG6KOR
*   CSCRM00754382:Change of Macro name DemConf_DemEventParameter_CAN_E_TIMEOUT 
*   to CAN_E_TIME_OUT for DemEvent rework: dynamic creation plus FXD information
*    for DGS-EC MDG1
* 
* AR40_COMMON.15.10.0; 0     05.11.2014 SMD5KOR
*   CSCRM00615756: CAN-FD support 64 Bytes
* 
* AR40_COMMON.15.0.0; 1     30.09.2014 VNU5KOR
*   Macro names updated
* 
* AR40_COMMON.15.0.0; 0     23.09.2014 VNU5KOR
*   Macros added for runtime calculation
* 
* AR40_COMMON.14.0.0; 0     19.06.2014 VNU5KOR
*   CSCRM00679351 : Can_CheckBitStatus-datatype 'Can_RegType' for all CPU types
* 
* AR40_COMMON.8.0.0; 1     30.01.2014 SMD5KOR
*   Updated the file for MISRA warning comments
* 
* AR40_COMMON.8.0.0; 0     28.01.2014 SMD5KOR
*   CSCRM00610477:	Resolve Code Review issues
*   CSCRM00619249:	Moving rba_Can_CheckBitStatus to CAN Common
* 
* $
**********************************************************************************************************************
</BASDKey>*/
