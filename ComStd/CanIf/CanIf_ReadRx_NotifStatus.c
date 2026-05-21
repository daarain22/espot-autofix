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
* $Name______:CanIf_ReadRx_NotifStatus$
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
/* Function name    : CanIf_ReadRx_NotifStatus                                                                  */
/* Syntax           : FUNC(CanIf_NotifStatusType, CANIF_CODE)
                                                CanIf_ReadRxNotifStatus(VAR(PduIdType, AUTOMATIC) CanRxPduId)   */
/* Description      : This service provides the status of the CAN Rx L-PDU requested by CanRxPduId. This API
                      service notifies the upper layer about any receive indication event to the corresponding
                      requested CAN LPDU.                                                                       */
/* Parameter        : CanRxPduId                                                                                */
/* Return value     : CANIF_TX_RX_NOTIFICATION / CANIF_NO_NOTIFICATION                                          */
/****************************************************************************************************************/

#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(CanIf_NotifStatusType, CANIF_CODE) CanIf_ReadRxNotifStatus(VAR(PduIdType, AUTOMATIC) CanRxPduId)
{
    /* Pointer to HRH configuration */
    P2CONST(CanIf_HrhConfigType, AUTOMATIC, CANIF_CFG_CONST) HrhCfg_pcs;

    /* Pointer to Rx Pdu configuration */
    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CFG_CONST) RxPduCfg_pcs;

    /* Return Value of the API */
    VAR(uint8_least, AUTOMATIC) NotifStatus;


    VAR (uint16_least, CANIF_CONST) CanIf_Num_CanRxPduId;

    P2VAR(CanIf_NotifStatusType, AUTOMATIC,AUTOMATIC) RxNotifPtr_Temp;

    #ifdef CANIF_MULTIPLE_VARIANTS_ENABLED
    P2VAR(uint8, AUTOMATIC, CANIF_APPL_CONST) SearchStatusPtr;

    VAR(PduIdType, AUTOMATIC) CanRxPduId_Temp;
    #endif


    /* If CAN Interface is uninitialized, report to DET and return CANIF_NO_NOTIFICATION */
    CANIF_DET_REPORT_ERROR_NO_NOTIF((FALSE == CanIf_Init_Flag), CANIF_READ_RX_NOTIF_STATUS_SID,CANIF_E_UNINIT)


    #if(CANIF_VARIANT_INFO == 1)
    CanIf_Num_CanRxPduId = CANIF_NUM_CANRXPDUIDS_0;
    RxPduCfg_pcs = CanIf_RxPduConfig_0;
    HrhCfg_pcs = CanIf_HrhConfig_0;
    RxNotifPtr_Temp = CanIf_RxNotification_0;

    #else
    CanIf_Num_CanRxPduId = CanIf_ConfigSetPtr->NumCanRxPduId;
    RxPduCfg_pcs = CanIf_ConfigSetPtr->RxPduConfig;
    HrhCfg_pcs = CanIf_ConfigSetPtr->HrhConfig;
    RxNotifPtr_Temp = CanIf_ConfigSetPtr->RxNotifPtr;
    #endif

    #ifndef CANIF_MULTIPLE_VARIANTS_ENABLED
    /* If CanRxPduId is invalid, report to DET and return CANIF_NO_NOTIFICATION */
    CANIF_DET_REPORT_ERROR_NO_NOTIF((CanRxPduId >= CanIf_Num_CanRxPduId), CANIF_READ_RX_NOTIF_STATUS_SID,
                                                                                            CANIF_E_INVALID_RXPDUID)
    #endif

    #ifdef CANIF_MULTIPLE_VARIANTS_ENABLED
    CanRxPduId_Temp = CanIf_SearchRxPduId(CanIf_ConfigSetPtr->RxPduConfig, CanIf_Num_CanRxPduId, CanRxPduId, &SearchStatusPtr);

    CANIF_DET_REPORT_ERROR_NO_NOTIF((SearchStatusPtr == 0xFF), CANIF_READ_RX_NOTIF_STATUS_SID,
                                                                                        CANIF_E_INVALID_RXPDUID)

    CanRxPduId = CanRxPduId_Temp;
    #endif

    /* Initialize pointer to Rx L-PDU structure
     * Get the location by using the Base address of Rx-Pdu structure*/
    #if(CANIF_VARIANT_INFO == 1)
    RxPduCfg_pcs = CanIf_RxPduConfig_0 + CanRxPduId;
    #else
    RxPduCfg_pcs = CanIf_ConfigSetPtr->RxPduConfig + CanRxPduId;
    #endif


    /* Initialize pointer to HRH configuration structure
     * Get the location by using the Base address of the HRH structure*/
    #if(CANIF_VARIANT_INFO == 1)
    HrhCfg_pcs = CanIf_HrhConfig_0 + (RxPduCfg_pcs)->HrhRef;
    #else
    HrhCfg_pcs = (CanIf_ConfigSetPtr->HrhConfig) + ((RxPduCfg_pcs)->HrhRef);
    #endif


    /* Initialisation of the return value*/
    NotifStatus = CANIF_NO_NOTIFICATION;

    /* Check if the Notification status can be read */
    if((HrhCfg_pcs->ReadRxPdu == CANIF_READ_NOTIFSTATUS_DATA) || (HrhCfg_pcs->ReadRxPdu == CANIF_READ_NOTIFSTATUS))
    {
        /* Enter Critical Section */
        SchM_Enter_CanIf_TxRxNotifNoNest();

        /* Copy the notification status */
        NotifStatus = *(RxNotifPtr_Temp + CanRxPduId);

        /* Reset the global variable holding the notification status */
        *(RxNotifPtr_Temp + CanRxPduId) = CANIF_NO_NOTIFICATION;

        /* Leave Critical Section */
        SchM_Exit_CanIf_TxRxNotifNoNest();

    }

    return ((CanIf_NotifStatusType)NotifStatus);

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}/* End of CanIf_ReadRx_NotifStatus() */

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
* AR40.6.0.0; 1     01.01.2013 MOR5COB
*   MISRA changes
* 
* AR40.6.0.0; 0     31.12.2012 MOR5COB
*   MISRA warnings removed
* 
* $
*********************************************************************************************************
</BASDKey>*/
