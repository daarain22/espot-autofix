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
* $Name______:CanIf_SetController$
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

/*Can.h included for Can_SetControllerMode()*/
#include "Can.h"
#if (!defined(CAN_AR_RELEASE_MAJOR_VERSION) || (CAN_AR_RELEASE_MAJOR_VERSION != CANIF_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CAN_AR_RELEASE_MINOR_VERSION) || (CAN_AR_RELEASE_MINOR_VERSION != CANIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

/*********************************************************************************************************************/
/* Function name : CanIf_SetControllerMode                                                                           */
/* Syntax        : FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetControllerMode(
                                                                              VAR (uint8,AUTOMATIC)Controller,
                                                                              VAR(CanIf_ControllerModeType,AUTOMATIC) ControllerMode                                                                            )                                        */
/* Description   : This service calls the corresponding CAN driver service for changing of the CAN controller mode.  */
/* Parameter     : Controller, ControllerMode                                                                        */
/* Return value  : E_OK / E_NOT_OK                                                                                   */
/*********************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetControllerMode(
                                                            VAR (uint8,AUTOMATIC) Controller,
                                                            VAR(CanIf_ControllerModeType,AUTOMATIC) ControllerMode
                                                        )
{
    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_Temp;

    /* Transition mode of the can driver */
    VAR(Can_StateTransitionType,AUTOMATIC) Mode;
    /* FC_VariationPoint_START */
    #if(CANIF_LITE_CONFIGURATION == STD_OFF)
    /* FC_VariationPoint_END */
    VAR(Can_StateTransitionType,AUTOMATIC) Int_Mode;
    /* FC_VariationPoint_START */
    #endif
    /* FC_VariationPoint_END */
    /* Return value of a Can_SetControllerMode() of CAN driver*/
    VAR(Can_ReturnType,AUTOMATIC) CanStatus;

    /* Return value indicating the status of operation */
    VAR(Std_ReturnType, AUTOMATIC ) Status;

    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;
    #endif

    /*To store the controller state (Device mode)*/
    VAR (CanIf_ControllerModeType, AUTOMATIC) DeviceMode_Temp;

    #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    P2VAR(uint8,AUTOMATIC, AUTOMATIC) NewRxMsgPtr_Temp;
    P2VAR(uint8,AUTOMATIC,AUTOMATIC) WkpEventPtr_Temp;
    #endif

    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    P2VAR(CanIf_NotifStatusType,AUTOMATIC,AUTOMATIC) TxConfPtr_Temp;
    #endif

    #if(CANIF_VARIANT_INFO == 1)
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_Num_Controllers = CANIF_NUM_CONTROLLERS_0;
    #endif
    ControllerState_Temp = CanIf_ControllerState_0;
    #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    NewRxMsgPtr_Temp = CanIf_NewMsg_Rx;
    WkpEventPtr_Temp = CanIf_WakeUp_Event;
    #endif

    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfPtr_Temp = CanIf_TxConf_State;
    #endif

    #else
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_Num_Controllers = CanIf_ConfigSetPtr->NumControllers;
    #endif
    ControllerState_Temp = CanIf_ConfigSetPtr->CtrlStatePtr;
    #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    NewRxMsgPtr_Temp = CanIf_ConfigSetPtr->NewRxMsgPtr;
    WkpEventPtr_Temp = CanIf_ConfigSetPtr->WkpEventPtr;
    #endif

    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfPtr_Temp = CanIf_ConfigSetPtr->TxConfStatusPtr;
    #endif
    #endif

    /* Initialization */
    Status = E_OK;
    Mode = CAN_T_SLEEP;

    /* If CAN Interface is uninitialized, report to DET and return E_NOT_OK */
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_SET_CONTROLLER_SID,CANIF_E_UNINIT)

    /* If Controller is invalid, report to DET and return E_NOT_OK */
    CANIF_DET_REPORT_ERROR_NOK((Controller >= CanIf_Num_Controllers), CANIF_SET_CONTROLLER_SID,CANIF_E_PARAM_CONTROLLERID)


    /* Set the transition mode for the Can Driver */
    if(CANIF_CS_STARTED == ControllerMode)
    {
        Mode = CAN_T_START;
    }
    else if(CANIF_CS_STOPPED == ControllerMode)
    {
        Mode = CAN_T_STOP;
    }
    else if(CANIF_CS_SLEEP == ControllerMode)
    {
        Mode = CAN_T_SLEEP;

        /*Reset the wakeup / validation status of the controller */
        #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)

        /*Enter critical section*/
        SchM_Enter_CanIf_NewMsgRxWkpEvtNoNest();

        *(NewRxMsgPtr_Temp + Controller) = CANIF_RESET;
        *(WkpEventPtr_Temp + Controller) = CANIF_RESET;

        /*Leave critical section*/
        SchM_Exit_CanIf_NewMsgRxWkpEvtNoNest();
        #endif
    }
    else
    {
        /* Executed when ControllerMode is different */
        Status = E_NOT_OK;
    }
    if(Status == E_OK)
    {
        /* FC_VariationPoint_START */
        #if(CANIF_LITE_CONFIGURATION == STD_OFF)
        /* FC_VariationPoint_END */
        /* Initialize the pointer to ControllerState
         * Get the ppinter from base address*/

        /*Enter critical section*/
        SchM_Enter_CanIf_ControllerState();


        #if(CANIF_VARIANT_INFO ==1)
        ControllerState_Temp = CanIf_ControllerState_0 + Controller;
        #else
        ControllerState_Temp = (CanIf_ConfigSetPtr->CtrlStatePtr)  + Controller;
        #endif

        /*Make a local copy of ControllerState_Temp->DeviceMode*/
        DeviceMode_Temp = ControllerState_Temp->DeviceMode;

        /*Exit critical section*/
        SchM_Exit_CanIf_ControllerState();

        /* If Controller is not initialised, report to Det, return E_NOT_OK and exit the function*/
        CANIF_DET_REPORT_ERROR_NOK((CANIF_CS_UNINIT == DeviceMode_Temp),
                                    CANIF_SET_CONTROLLER_SID, CANIF_E_PARAM_CONTROLLERMODE)

        /* Started --> Sleep */
        if((CANIF_CS_STARTED == DeviceMode_Temp) && (CANIF_CS_SLEEP == ControllerMode))
        {
            Int_Mode = CAN_T_STOP;

            /* Stop the can controller */
            CanStatus = Can_SetControllerMode(Controller, Int_Mode);

            if(CanStatus == CAN_NOT_OK)
            {
                Status = E_NOT_OK;
            }
        }

        /* Sleep --> Started */
        else if ((CANIF_CS_SLEEP == DeviceMode_Temp) && (CANIF_CS_STARTED == ControllerMode))
        {
            Int_Mode = CAN_T_WAKEUP;

            CanStatus = Can_SetControllerMode(Controller, Int_Mode);

            if(CanStatus == CAN_NOT_OK)
            {
                Status = E_NOT_OK;
            }
        }
        else
        {
        }
        /* FC_VariationPoint_START */
        /* End of #if(CANIF_LITE_CONFIGURATION == STD_OFF) */
        #endif
        /* FC_VariationPoint_END */
        if(Status == E_OK)
        {
       /* FC_DeviationPoint_START */
            #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
  //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */

            /*  check whether can driver is started */
            if(Mode == CAN_T_START)
            {
                /* Clear the Tx buffer */
                CanIf_ClearBuffer(Controller, CANIF_TRANSMIT);
            }
            #endif
            /* Set the CAN controller mode */
            CanStatus = Can_SetControllerMode(Controller, Mode);

            if(CanStatus == CAN_NOT_OK)
            {
                Status = E_NOT_OK;
            }
            else
            {

                /*Enter critical section*/
                SchM_Enter_CanIf_ControllerState();

                /* Update the current controller mode in CanIf_ControllerStateType structure*/
                ControllerState_Temp->DeviceMode = ControllerMode;

                /*Update the local copy of Device mode before using it*/
                DeviceMode_Temp = ControllerState_Temp->DeviceMode;

                /*Exit critical section*/
                SchM_Exit_CanIf_ControllerState();

                #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
                if (CANIF_CS_STARTED == DeviceMode_Temp)
                {
                    /* Enter Critical Section */
                    SchM_Enter_CanIf_TxRxNotifNoNest();

                    /* Reset Tx Confirmation state for each controller*/
                    *(TxConfPtr_Temp + Controller) = CANIF_NO_NOTIFICATION;

                    /* Leave Critical Section */
                    SchM_Exit_CanIf_TxRxNotifNoNest();

                }
                #endif


            }
        }
    } /* End of if(Status == E_OK) condition */
    return(Status);

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
} /* End of CanIf_SetControllerMode() */

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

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
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00723242	[ComStd][CanIf] CAN-FD support 64 Bytes
*   CSCRM00717205	[ComStd][CanIf][CanSm]Remove valid warnings which were 
*   identified in MISRA QAC.
*   CSCRM00712606	[ComStd][Can] Activation of INPUT_VALIDATION1 in the AR4.0 
*   COMP specific BAMF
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
