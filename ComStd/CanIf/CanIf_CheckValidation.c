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
* $Name______:CanIf_CheckValidation$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanIf_Priv.h"

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
/**********************************************************************************************************************/
/* Function name    : CanIf_CheckValidation                                                                           */
/* Syntax           : FUNC(Std_ReturnType, CANIF_CODE) CanIf_CheckValidation(
                                                                VAR(EcuM_WakeupSourceType, AUTOMATIC) WakeupSource)   */
/* Description      : Service is performed to validate a previous wakeup event. This service is called by the EcuM.   */
/* Parameter        : WakeupSource                                                                                    */
/* Return value     : E_OK / E_NOT_OK                                                                                 */
/**********************************************************************************************************************/

#if (CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_CheckValidation (VAR(EcuM_WakeupSourceType, AUTOMATIC) WakeupSource)
{
    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_ps;

    /* Return value */
    VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

    /* Loop variable to check the LUT*/
    VAR(uint8_least, AUTOMATIC) LoopVar_ui;

    /* Flag to know whether a wakeup device was found*/
    VAR(boolean, AUTOMATIC) WkpDeviceFound;

    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;

    /*To store the controller state (Device mode)*/
    VAR (CanIf_ControllerModeType, AUTOMATIC) DeviceMode_Temp;

    /*To store the controller state (Device mode)*/
    VAR (uint8, AUTOMATIC) NewMsgStatus_Temp;

    P2CONST(CanIf_WakeupLUT_Type,AUTOMATIC,AUTOMATIC) WkpLUTPtr_Temp;
    P2VAR(uint8,AUTOMATIC,AUTOMATIC) NewRxMsgPtr_Temp;
    P2VAR(uint8,AUTOMATIC,AUTOMATIC) WkpEventPtr_Temp;

    /* Initialize the return value */
    RetValOfFuncs_ui = E_NOT_OK;

    /*Initialise the flag*/
    WkpDeviceFound = FALSE;

    /* If CAN Interface is uninitialized, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_CHECKVALIDATION_SID, CANIF_E_UNINIT)

    #if(CANIF_VARIANT_INFO == 1)
    CanIf_Num_Controllers = CANIF_NUM_CONTROLLERS_0;
    WkpLUTPtr_Temp = CanIf_Wakeup_LUT_0;
    ControllerState_ps = CanIf_ControllerState_0;
    NewRxMsgPtr_Temp = CanIf_NewMsg_Rx;
    WkpEventPtr_Temp = CanIf_WakeUp_Event;
    #else
    CanIf_Num_Controllers = CanIf_ConfigSetPtr->NumControllers;
    WkpLUTPtr_Temp = CanIf_ConfigSetPtr->WakeupLutPtr;
    ControllerState_ps = CanIf_ConfigSetPtr->CtrlStatePtr;
    NewRxMsgPtr_Temp = CanIf_ConfigSetPtr->NewRxMsgPtr;
    WkpEventPtr_Temp = CanIf_ConfigSetPtr->WkpEventPtr;
    #endif


    /*Loop through the Wakeup LUT to know the device*/
    /*Currently CANIF_NUM_CTRL_WAKEUP_DEVICES is hardcoded to 0. Re-analyse the code section when Ctrl wakeup is to be supported.*/
    for(LoopVar_ui = 0; LoopVar_ui < CanIf_Num_Controllers; LoopVar_ui++)
    {
        /*If the WakeupSource is a valid one...*/
        if((WkpLUTPtr_Temp +LoopVar_ui)->WakeupSourceId == WakeupSource)
        {

            /*LoopVar_ui will contain the location of the entry in the table*/

            /*Update the Flag*/
            WkpDeviceFound = TRUE;

            /*Stop searching the LUT*/
            break;
        }
    }


    /*Report DET if no wakeup devices were found*/
    CANIF_DET_REPORT_ERROR_NOK((WkpDeviceFound == FALSE), CANIF_CHECKWAKEUP_SID, CANIF_E_PARAM_WAKEUPSOURCE)



    /*Enter critical section*/
    SchM_Enter_CanIf_ControllerState();

    /*Make a local copy of (ControllerState_ps +LoopVar_ui)->DeviceMode*/
    DeviceMode_Temp = (ControllerState_ps +LoopVar_ui)->DeviceMode;

    /*Leave critical section*/
    SchM_Exit_CanIf_ControllerState();



    /*Enter critical section*/
    SchM_Enter_CanIf_NewMsgRxWkpEvtNoNest();

    /*Make a local copy of *(NewRxMsgPtr_Temp + LoopVar_ui)*/
    NewMsgStatus_Temp = *(NewRxMsgPtr_Temp + LoopVar_ui);

    /*Leave critical section*/
    SchM_Exit_CanIf_NewMsgRxWkpEvtNoNest();


    /* Wakeup validation is supported only in CANIF_CS_STARTED Mode and a wakeup was detected*/
    if(((DeviceMode_Temp) == CANIF_CS_STARTED) && (WkpDeviceFound != FALSE))
    {
        /* Whether a new L-PDU was successful received */
        if(NewMsgStatus_Temp == CANIF_SET)
        {

            /*Enter critical section*/
            SchM_Enter_CanIf_NewMsgRxWkpEvtNoNest();

            /* Reset the wakeup event */
            *(WkpEventPtr_Temp + LoopVar_ui) = CANIF_RESET;

            /* Reset the new message received flag */
            *(NewRxMsgPtr_Temp + LoopVar_ui) = CANIF_RESET;

            /*Leave critical section*/
            SchM_Exit_CanIf_NewMsgRxWkpEvtNoNest();


            /* Indicate application about Wakeup condition */
            if(NULL_PTR != CanIf_Callback.User_ValidateWakeupEvent)
            {
                CanIf_Callback.User_ValidateWakeupEvent(WakeupSource);
            }

            /* Return E_OK */
            RetValOfFuncs_ui = E_OK;
        }
        else
        {
            /* New message is not received */
            if(NULL_PTR != CanIf_Callback.User_ValidateWakeupEvent)
            {
                CanIf_Callback.User_ValidateWakeupEvent((EcuM_WakeupSourceType)CANIF_WAKEUP_SOURCE_CLEAR);
            }

            /* Return E_NOT_OK */
            RetValOfFuncs_ui = E_NOT_OK;

        }

    }
    else
    {
        /* Wakeup validation is not supported in modes other than CANIF_CS_STARTED */
    }


    return (RetValOfFuncs_ui);

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}/* End of CanIf_CheckValidation() */

#define CANIF_STOP_SEC_CODE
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
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00492400 [CanIf AR40]Update OAW scripts due to discontinuation of CUBEC
*    compatiblity support.
*   CSCRM00409784 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
* 
* AR40.6.0.0; 0     31.12.2012 MOR5COB
*   MISRA warnings removed
* 
* AR40.4.0.0; 1     26.06.2012 KNA1COB
*   CSCRM00414307	[CUBAS] History info in C- and H- header
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
*   CSCRM00404491	[CANIF4.0] P1 Removal/Modification of APIs
*   CSCRM00371410	[CANIF4.0] P1 TxConfirmation Polling Support
*   CSCRM00404496	[CANIF4.0] P2 CanIfControllerModeIndication
*   CSCRM00404509	[CANIF4.0] P3 Modifications in Error Management
*   CSCRM00403996	[CanStackAR40]Support Change Baudrate feature as per CanSM SWS
*    Ar40 Rev 3
*   CSCRM00423946	[CANIF] Introduce support for J1939tp
* 
* $
*********************************************************************************************************
</BASDKey>*/
