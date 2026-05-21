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
* $Namespace_:\Comp\CanNm$
* $Class_____:C$
* $Name______:CanNm_RequestBusSynchronization$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm_Inl.h"
#include "CanIf.h"
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANIF_AR_RELEASE_MINOR_VERSION) || (CANIF_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : CanNm_RequestBusSynchronization
 
 Description      : This is the AUTOSAR interface to trigger non-periodic NM PDU transmission.
 * \param               nmChannelHandle - Identification of the NM-channel
 Return value     : NM_E_OK - No error
                  : NM_E_NOT_OK - NM PDU transmission has failed
                  : NM_E_NOT_EXECUTED - API is not executed
 ***************************************************************************************************/

/* Configuration of CanNm_RequestBusSynchronization is optional and available only if
   CANNM_BUS_SYNCHRONIZATION_ENABLED is set to TRUE and CANNM_PASSIVE_MODE_ENABLED is off. */
#if ((CANNM_BUS_SYNCHRONIZATION_ENABLED != STD_OFF) && (CANNM_PASSIVE_MODE_ENABLED == STD_OFF))
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(Nm_ReturnType, CANNM_CODE) CanNm_RequestBusSynchronization(
                                                                CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                               )
{
    /* pointer to configuration data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)  ConfigPtr_pcs;

    /* pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA)    RamPtr_ps;

    /* Return Value of the API */
    VAR(uint8_least, AUTOMATIC) RetVal_ui;

    /* Variable to hold the Network Handle of CanNm */
    VAR(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle;

    /**** End Of Declarations ****/

    /* Receive CanNm Channel Index from the received ComM ChannelID */
    CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

    /********************************* Start: DET *************************************/

    /* Report DET if Network Handle is Invalid */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_NetworkHandle >= CANNM_NUMBER_OF_CHANNELS),
                            nmChannelHandle, CANNM_SID_REQUESTBUSSYNCHRONIZATION, CANNM_E_INVALID_CHANNEL)

    /* Report DET if CANNM is Uninitialized */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_RamData_s[CanNm_NetworkHandle].State_u8 == NM_STATE_UNINIT),
                            nmChannelHandle, CANNM_SID_REQUESTBUSSYNCHRONIZATION, CANNM_E_NO_INIT)

    /*********************************  End: DET  *************************************/

    /* set the pointer to RAM structure of Channel CanNm_NetworkHandle */
    RamPtr_ps = &CanNm_RamData_s[CanNm_NetworkHandle];

    /* if CanNm is in Network Mode or if Transmission ability is disabled */
    if ((RamPtr_ps->Mode_u8 == (uint8)NM_MODE_NETWORK) && (RamPtr_ps->stCanNmComm != FALSE))
    {
        /* Initialize pointer to configuration structure */
        ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];

        /* Copy the User data */
        CanNm_UpdateTxPdu(ConfigPtr_pcs,RamPtr_ps);

        /* Transmit the PDU */
        RetVal_ui = CanIf_Transmit(ConfigPtr_pcs->TxPduId, &(RamPtr_ps->Pdu_s));

        /* check if transmission triggering is successful */
        if(RetVal_ui == E_OK)
        {
            /* Return successful operation */
            RetVal_ui = NM_E_OK;
        }
        else
        {
            /* Report DEM that the Transmission has failed */
            #if (CANNM_CANIF_TRANSMIT_ERROR != STD_OFF)
            Dem_ReportErrorStatus(CANNM_DEM_EVENTID_CANIF_TRANSMIT_ERROR , DEM_EVENT_STATUS_FAILED);
            #endif
        }
    }
    else
    {
        /* API call is allowed in Network Mode or if Transmission ability is disabled */
        RetVal_ui = NM_E_NOT_EXECUTED;
    }

    return((Nm_ReturnType)RetVal_ui);
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00855712;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582038	[CanNm AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   for AWB 1.6.0 templates are updated.
*   Comments updated in all files.
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00443707 : TX Confirmation to the modules should happen with 
*   TxConfirmationId  of that module
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   AR40.4.0.0 release
* 
* AR40.3.0.0; 2     21.03.2012 KNA1COB
*   Req:CSCRM00396524:[ComStd]Add registration of output artifacts to BAMF 
*   files.
*   Req:CSCRM00388880:[COMSTD]Introduce CamecCase typing for OAWscripts.
*   Req:CSCRM00389300:[ComStd] The Communication components shall support the 
*   BAMF (Build action manifest file) concept of the CDG.
*   Req:CSCRM00367575:[CANNM4.0] P1 single CanNm_MainFunction.
*   Req:CSCRM00367577:[CANNM4.0] P2 Misc Code Change - 1.
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* AR40.3.0.0; 0     05.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE
* 
* $
*********************************************************************************************************
</BASDKey>*/
