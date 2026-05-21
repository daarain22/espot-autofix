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
* $Name______:CanIf_SetChannelMode$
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

/****************************************************************************************************************/
/* Function name    : CanIf_SetPduMode                                                                          */
/* Syntax           : FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetPduMode(
                                                                        VAR(uint8,AUTOMATIC)Controller,
                                                                        VAR(CanIf_PduSetModeType,AUTOMATIC)PduModeRequest
                                                                        )                                       */
/* Description      : This service sets the requested mode at all L-PDUs of the predefined CAN controller.      */
/* Parameter        : Controller, PduModeRequest                                                                */
/* Return value     : E_OK / E_NOT_OK                                                                           */
/****************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetPduMode(
                                                    VAR(uint8,AUTOMATIC) Controller,
                                                    VAR(CanIf_PduSetModeType,AUTOMATIC) PduModeRequest
                                                 )
{
    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_Temp;

    VAR(Std_ReturnType, AUTOMATIC ) Status;

    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;
    #endif

    #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    P2CONST (boolean, AUTOMATIC,AUTOMATIC) PNCtrlsPtr_Temp;
    P2VAR (boolean, AUTOMATIC,AUTOMATIC) PNCtrl_Flag_Ptr_Temp;
    #endif

    #if(CANIF_VARIANT_INFO == 1)
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_Num_Controllers = CANIF_NUM_CONTROLLERS_0;
    #endif
    ControllerState_Temp = CanIf_ControllerState_0;
    #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    PNCtrlsPtr_Temp = CanIf_PNTxPdu_Config_Ctrl_a_0;
    PNCtrl_Flag_Ptr_Temp = CanIf_PNTxPdu_CntrlFlg_a_0;
    #endif

    #else
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_Num_Controllers = CanIf_ConfigSetPtr->NumControllers;
    #endif
    ControllerState_Temp = CanIf_ConfigSetPtr->CtrlStatePtr;
    #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    PNCtrlsPtr_Temp = CanIf_ConfigSetPtr->PNCtrlsInCfgPtr;
    PNCtrl_Flag_Ptr_Temp = CanIf_ConfigSetPtr->PNCtrlsStatusPtr;
    #endif
    #endif

    Status = E_OK;

    /* If the CAN Interface is uninitialized, report to DET and return E_NOT_OK */
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_SET_PDU_MODE_SID,CANIF_E_UNINIT)

    /* If the Channel is invalid, report to DET and return E_NOT_OK */
    CANIF_DET_REPORT_ERROR_NOK((Controller >= CanIf_Num_Controllers),
                                                CANIF_SET_PDU_MODE_SID, CANIF_E_PARAM_CONTROLLER)


    /* Set the Channel mode in a global variable
     * Get the base address from the controller state structure*/

    /*Enter critical section*/
    SchM_Enter_CanIf_ControllerState();

#if(CANIF_VARIANT_INFO == 1)
    ControllerState_Temp = CanIf_ControllerState_0 + Controller;
#else
    ControllerState_Temp = (CanIf_ConfigSetPtr->CtrlStatePtr) + Controller;
#endif

    /* Check the requested channel mode */
    switch(PduModeRequest)
    {

        case CANIF_SET_ONLINE     :
            ControllerState_Temp->ChannelMode  = CANIF_GET_ONLINE;
            #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
            /*Enter critical section*/
            SchM_Enter_CanIf_PNPduStatusNoNest();

            if(*(PNCtrlsPtr_Temp +Controller) == TRUE)
            {
                *(PNCtrl_Flag_Ptr_Temp +Controller) = TRUE;
            }

            /*Enter critical section*/
            SchM_Exit_CanIf_PNPduStatusNoNest();
            #endif
            break;
      /* FC_VariationPoint_START */
        #if(CANIF_LITE_CONFIGURATION == STD_OFF)
      /* FC_VariationPoint_END */
            /* Check current channel mode and set receive path to offline */
        case CANIF_SET_RX_OFFLINE :

            /* if receive path of the corresponding channel is disabled */
            switch(ControllerState_Temp->ChannelMode)
            {
                case CANIF_GET_RX_ONLINE:
                    /* FC_VariationPoint_START */
                #if (CANIF_USER_TP_TX_OFFLINE_MODE != STD_OFF)
                case CANIF_GET_TX_TP_ONLINE:
                case CANIF_GET_TX_USER_TP_ONLINE:
                #endif
                    /* FC_VariationPoint_END */
                ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE;
                break;

                case CANIF_GET_ONLINE:
                ControllerState_Temp->ChannelMode = CANIF_GET_TX_ONLINE;
                break;

                case CANIF_GET_OFFLINE :
                case CANIF_GET_TX_ONLINE:
                break;

                case CANIF_GET_OFFLINE_ACTIVE:
                {
                    /*No change, since RX was already disabled*/
                }
                break;

                case CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE:
                {
                    /*With this, RX will be disabled but TX is still simulated*/
                    ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE_ACTIVE;
                }
                break;

                default:
                break;
            }

            break;

        case CANIF_SET_TX_ONLINE  :

            /* Check the current Channel mode and set it accordingly */
            switch(ControllerState_Temp->ChannelMode)
            {
                case CANIF_GET_RX_ONLINE:
                   /* FC_VariationPoint_START */
                #if (CANIF_USER_TP_TX_OFFLINE_MODE != STD_OFF)
                case CANIF_GET_TX_TP_ONLINE:
                case CANIF_GET_TX_USER_TP_ONLINE:
                #endif
                    /* FC_VariationPoint_END */
                ControllerState_Temp->ChannelMode = CANIF_GET_ONLINE;
                #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
                /*Enter critical section*/
                SchM_Enter_CanIf_PNPduStatusNoNest();

                if(*(PNCtrlsPtr_Temp +Controller) == TRUE)
                {
                    *(PNCtrl_Flag_Ptr_Temp +Controller) = TRUE;
                }

                /*Exit critical section*/
                SchM_Exit_CanIf_PNPduStatusNoNest();
                #endif
                break;

                case CANIF_GET_OFFLINE :
                ControllerState_Temp->ChannelMode = CANIF_GET_TX_ONLINE;
                #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
                /*Enter critical section*/
                SchM_Enter_CanIf_PNPduStatusNoNest();
                if(*(PNCtrlsPtr_Temp +Controller) == TRUE)
                {
                    *(PNCtrl_Flag_Ptr_Temp +Controller) = TRUE;
                }
                /*Exit critical section*/
                SchM_Exit_CanIf_PNPduStatusNoNest();
                #endif
                break;

                case CANIF_GET_ONLINE:
                case CANIF_GET_TX_ONLINE:
                break;

                case CANIF_GET_OFFLINE_ACTIVE:
                {
                    /*Only TX is enabled here, since RX was already disabled*/
                    ControllerState_Temp->ChannelMode = CANIF_GET_TX_ONLINE;
                }
                break;

                case CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE:
                {
                    /*With this, both TX and RX are enabled.*/
                    ControllerState_Temp->ChannelMode = CANIF_GET_ONLINE;
                }
                break;

                default:
                break;
            }

            break;
         /* FC_VariationPoint_START */
        /* End of #if(CANIF_LITE_CONFIGURATION == STD_OFF) */
        #endif
         /* FC_VariationPoint_END */
        case CANIF_SET_OFFLINE    :
            ControllerState_Temp->ChannelMode  = CANIF_GET_OFFLINE;

 /* FC_DeviationPoint_START */
            #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
            CanIf_ClearTxChannelBuffer(Controller);
            #endif

            break;
          /* FC_VariationPoint_START */
        #if(CANIF_LITE_CONFIGURATION == STD_OFF)
          /* FC_VariationPoint_END */
        case CANIF_SET_RX_ONLINE  :

            /* Check the current Channel mode and set it accordingly */
            switch(ControllerState_Temp->ChannelMode)
            {
                case CANIF_GET_TX_ONLINE:
                case CANIF_GET_ONLINE:
                ControllerState_Temp->ChannelMode  = CANIF_GET_ONLINE;
                break;

                case CANIF_GET_OFFLINE :
                ControllerState_Temp->ChannelMode = CANIF_GET_RX_ONLINE;
                break;

                case CANIF_GET_RX_ONLINE:
                /* FC_VariationPoint_START */
                #if (CANIF_USER_TP_TX_OFFLINE_MODE != STD_OFF)
                case CANIF_GET_TX_TP_ONLINE:
                case CANIF_GET_TX_USER_TP_ONLINE:
                break;
                #endif
                /* FC_VariationPoint_END */

                case CANIF_GET_OFFLINE_ACTIVE:
                {
                    /*Only RX is enabled here, since TX is still Simulated */
                    ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE;
                }
                break;

                case CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE:
                {
                    /*No change, since RX is already enabled.*/

                }
                break;

                default:
                break;
            }

            break;

        case CANIF_SET_TX_OFFLINE :

            /* Check the current Channel mode and set it accordingly */
            switch(ControllerState_Temp->ChannelMode)
            {
                case CANIF_GET_TX_ONLINE:
                    /* Disable the channel  */
                ControllerState_Temp->ChannelMode  = CANIF_GET_OFFLINE;
                break;

                case CANIF_GET_ONLINE:
                    /* FC_VariationPoint_START */
                #if (CANIF_USER_TP_TX_OFFLINE_MODE != STD_OFF)
                case CANIF_GET_TX_TP_ONLINE:
                case CANIF_GET_TX_USER_TP_ONLINE:
                #endif
                    /* FC_VariationPoint_END */
                    /* Enable the reception and disable the transmit path of channel */
                ControllerState_Temp->ChannelMode = CANIF_GET_RX_ONLINE;
                break;

                case CANIF_GET_OFFLINE_ACTIVE:
                {
                    ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE;
                }
                break;

                case CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE:
                {
                    ControllerState_Temp->ChannelMode = CANIF_GET_RX_ONLINE;
                }
                break;

                case CANIF_GET_OFFLINE :
                case CANIF_GET_RX_ONLINE:

                default:
                break;
            }

            break;
            /* FC_VariationPoint_START */
        #if (CANIF_USER_TP_TX_OFFLINE_MODE != STD_OFF)
        case CANIF_SET_TX_TP_ONLINE :

            /* Check the current Channel mode and set it accordingly */
            switch(ControllerState_Temp->ChannelMode)
            {
                case CANIF_GET_TX_ONLINE:
                case CANIF_GET_ONLINE:
                case CANIF_GET_OFFLINE :
                case CANIF_GET_RX_ONLINE:
                case CANIF_GET_TX_USER_TP_ONLINE:
                case CANIF_GET_OFFLINE_ACTIVE:
                case CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE:
                ControllerState_Temp->ChannelMode = CANIF_GET_TX_TP_ONLINE;
                break;

                default:
                break;
            }

            break;

        case CANIF_SET_TX_USER_TP_ONLINE :

            /* Check the current Channel mode and set it accordingly */
            switch(ControllerState_Temp->ChannelMode)
            {
                case CANIF_GET_TX_ONLINE:
                case CANIF_GET_ONLINE:
                case CANIF_GET_OFFLINE :
                case CANIF_GET_RX_ONLINE:
                case CANIF_GET_TX_TP_ONLINE:
                case CANIF_GET_OFFLINE_ACTIVE:
                case CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE:
                ControllerState_Temp->ChannelMode = CANIF_GET_TX_USER_TP_ONLINE;
                break;

                default:
                break;
            }

            break;
        /* End of #if(CANIF_USER_TP_TX_OFFLINE_MODE != STD_OFF) */
        #endif
            /* FC_VariationPoint_END */

        case CANIF_SET_TX_OFFLINE_ACTIVE  :
        {
            /* Check the current Channel mode and set it accordingly */
            switch(ControllerState_Temp->ChannelMode)
            {
                case CANIF_GET_OFFLINE:
                {
                    ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE_ACTIVE;
                }
                break;

                case CANIF_GET_OFFLINE_ACTIVE:
                {
                    /*No change in Pdu mode*/
                }
                break;

                case CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE:
                {
                    /*No change in Pdu mode*/
                }
                break;

                case CANIF_GET_ONLINE:
                {
                    ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE;
                }
                break;

                case CANIF_GET_RX_ONLINE:
                {
                    ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE;
                }
                break;

                case CANIF_GET_TX_ONLINE:
                {
                    ControllerState_Temp->ChannelMode = CANIF_GET_OFFLINE_ACTIVE;
                }
                break;

                default:
                break;

            }

        }
        break;
    
            /* FC_VariationPoint_START */
        /* End of #if(CANIF_LITE_CONFIGURATION == STD_OFF) */
        #endif
            /* FC_VariationPoint_END */
        default :
            Status = E_NOT_OK;
            break;
    }

    /*Exit critical section*/
    SchM_Exit_CanIf_ControllerState();

    return (Status);

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
} /* End of CanIf_SetChannelMode() */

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
* AR40.9.0.0; 0     27.09.2013 KHS4KOR
*   CSCRM00515861	[CanIf4.0]Support of OFFLINE_ACTIVE modes
*   CSCRM00540043	[ComStd_CanIf] move function switch from function declaration 
*   into function definition
*   CSCRM00570851	[CanIf4.0] remove compiler warnings in CanIf COMP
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
