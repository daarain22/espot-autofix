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
* $Name______:CanIf_CheckWakeup$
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

#if CANIF_TRCV_DRV_CFG!=STD_OFF
#include "CanTrcv.h"
#if (!defined(CANTRCV_AR_RELEASE_MAJOR_VERSION) || (CANTRCV_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANTRCV_AR_RELEASE_MINOR_VERSION) || (CANTRCV_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#if (CANIF_CTRL_WAKEUP_SUPPORT!=STD_OFF)
/*Can.h included for Can_CheckWakeup()*/
/*Version check done in CanIf_SetController.c*/
#include "Can.h"
#endif

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
/**************************************************************************************************************/
/* Function name    : CanIf_CheckWakeup                                                                       */
/* Syntax           : FUNC(Std_ReturnType, CANIF_CODE)
                                        CanIf_CheckWakeup (VAR(EcuM_WakeupSourceType, AUTOMATIC) WakeupSource)*/
/* Description      : Service checks whether an underlying CAN driver/CAN Transceiver driver already signals
                      an wakeup event by the CAN network.                                                     */
/* Parameter        : WakeupSource                                                                            */
/* Return value     : E_OK / E_NOT_OK                                                                         */
/**************************************************************************************************************/

#if (CANIF_WAKEUP_SUPPORT != STD_OFF)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_CheckWakeup (VAR(EcuM_WakeupSourceType, AUTOMATIC) WakeupSource)
{

    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_ps;

    /* Return value */
    VAR(uint8_least, AUTOMATIC) Ret_controller_ui;

    /* Return value of Can_CheckWakeup()*/
    VAR(uint8_least, AUTOMATIC) Ret_transceiver_ui;

    /* Return value of CanTrcv_CheckWakeup()*/
    VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

    /* Loop variable to check the LUT*/
    VAR(uint8_least, AUTOMATIC) LoopVar_ui;

    /* Flag to know whether a wakeup device was found*/
    VAR(boolean, AUTOMATIC) WkpDeviceFound;

    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;

    P2CONST(CanIf_WakeupLUT_Type,AUTOMATIC,AUTOMATIC) WkpLUTPtr_Temp;

    P2VAR(uint8,AUTOMATIC,AUTOMATIC) WkpEventPtr_Temp;

    /*To store the controller state (Device mode)*/
    VAR (CanIf_ControllerModeType, AUTOMATIC) DeviceMode_Temp;


    #if(CANIF_VARIANT_INFO == 1)
    ControllerState_ps = CanIf_ControllerState_0;
    CanIf_Num_Controllers = CANIF_NUM_CONTROLLERS_0;
    WkpLUTPtr_Temp = CanIf_Wakeup_LUT_0;
    WkpEventPtr_Temp = CanIf_WakeUp_Event;
    #else
    ControllerState_ps = CanIf_ConfigSetPtr->CtrlStatePtr;
    CanIf_Num_Controllers = CanIf_ConfigSetPtr->NumControllers;
    WkpLUTPtr_Temp = CanIf_ConfigSetPtr->WakeupLutPtr;
    WkpEventPtr_Temp = CanIf_ConfigSetPtr->WkpEventPtr;
    #endif



    /* Initialize the return value */
    Ret_controller_ui = CAN_NOT_OK;

    /* Initialize the return value */
    Ret_transceiver_ui = E_NOT_OK;

    /* Initialize the return value */
    RetValOfFuncs_ui = E_NOT_OK;

    /*Initialise the flag*/
    WkpDeviceFound = FALSE;

    /* If CAN Interface is uninitialized, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_CHECKWAKEUP_SID, CANIF_E_UNINIT)

       /*Loop through the Wakeup LUT to know the wakeup device*/
    /*Currently CANIF_NUM_CTRL_WAKEUP_DEVICES is hardcoded to 0. Re-analyse the code section when Ctrl wakeup is to be supported.*/
    for(LoopVar_ui = 0; LoopVar_ui < (CanIf_Num_Controllers); LoopVar_ui++)
    {
        /*If the WakeupSource is one of the Transceivers...*/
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


    /*Check if the controller is in SLEEP*/
    /*Call the Ctrl or Trcv functions only if a wakeup device has been found*/
    if(((DeviceMode_Temp == CANIF_CS_SLEEP) && (WkpDeviceFound == TRUE)))
    {


        #if (CANIF_TRCV_WAKEUP_SUPPORT!=STD_OFF)
        /*Call the CanTrcv API if the wakeup device was a Trcv*/
        Ret_transceiver_ui = CanTrcv_CheckWakeup((WkpLUTPtr_Temp +LoopVar_ui)->TransceiverId);
        #endif

        /* Check whether wakeup has been detected on the controller */
        #if (CANIF_CTRL_WAKEUP_SUPPORT!=STD_OFF)
        /*Call the CanTrcv API if the wakeup device was a Ctrl*/
        Ret_controller_ui = Can_CheckWakeup(LoopVar_ui);
        #endif


        if((Ret_transceiver_ui == E_OK)||(Ret_controller_ui == CAN_OK))
        {
            RetValOfFuncs_ui = E_OK;
        }
        else
        {
            /*Do nothing*/
        }


        /* Wakeup is detected */
        if((RetValOfFuncs_ui != E_NOT_OK) && (WkpDeviceFound == TRUE))
        {

            /*Enter critical section*/
            SchM_Enter_CanIf_ControllerState();

            /*Make the controllers to STOPPED here*/
            (ControllerState_ps +LoopVar_ui)->DeviceMode = CANIF_CS_STOPPED;

            /*Leave critical section*/
            SchM_Exit_CanIf_ControllerState();



            /*Enter critical section*/
            SchM_Enter_CanIf_NewMsgRxWkpEvtNoNest();

            /* Store the wakeup event */
            *(WkpEventPtr_Temp + LoopVar_ui) = CANIF_SET;

            /*Leave critical section*/
            SchM_Exit_CanIf_NewMsgRxWkpEvtNoNest();


            /* Indicate EcuM about Wakeup event */
            if(NULL_PTR != CanIf_Callback.User_SetWakeupEvent)
            {
                CanIf_Callback.User_SetWakeupEvent(WakeupSource);
            }

            /* Return E_OK */
            RetValOfFuncs_ui = E_OK;
        }
        else
        {
            /* Indicate EcuM that Wakeup is not detected */
            if(NULL_PTR != CanIf_Callback.User_SetWakeupEvent)
            {
                CanIf_Callback.User_SetWakeupEvent((EcuM_WakeupSourceType)CANIF_WAKEUP_SOURCE_CLEAR);
            }

            /*Return E_NOT_OK if wakeup was not detected*/
            RetValOfFuncs_ui = E_NOT_OK;
        }

    }
    else
    {
        /* Wakeup is not supported in modes other than CANIF_CS_SLEEP */
        /*If the device is not in SLEEP mode, then inform DET
         The condition for the DET macro is TRUE since, if the control reaches here,then it implies
         that the controller is not in SLEEP*/
        CANIF_DET_REPORT_ERROR_NOK(TRUE, CANIF_CHECKWAKEUP_SID, CANIF_E_CTRL_NOT_SLEEP);
    }


    return (RetValOfFuncs_ui);

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}/* End of CanIf_CheckWakeup() */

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
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00763718	[CanIf & Xcp] CanIf_Xcp_Aspects.ext file shall be updated.
*   CSCRM00762010	[ComStd][CanIf]: "null evaluation" error for optional enum 
*   values in AEEE-Pro tool
*   CSCRM00723839	[ComStd][CanIf] change DEM errors to DET according to AR4.0.3
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00759288	[ComStd][CanIf]: Data output declaration in BAMF
*   CSCRM00752755	[ComStd][CanIf] INPUT_VALIDATION fails for not generated Id's
*   CSCRM00752781	[ComStd][CanIf 4.0] - PDU for XCP shall have no DLC check --> 
*   Validator
*   CSCRM00766092	[CanIf 4.0]Stack overflow of BCT happens during code 
*   generation when the CanId range exceeds the value of 1052
*   CSCRM00637819	[ComStd][CanIf] validation error missing for CanIds
*   CSCRM00763480	[ComStd][CanIf] Update doors specifications for Aspice 
*   compliant
*   CSCRM00766065	[CanIf 4.0] rba_ArxmlGen_validate throws error when 
*   calibration is supported
* 
* AR40.10.0.0; 2     10.01.2014 KHS4KOR
*   CSCRM00614058	[CanIf]  CanTrcv AR version macros need to be updated as per 
*   latest definitions in CanIf_CheckWakeup.c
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
* $
*********************************************************************************************************
</BASDKey>*/
