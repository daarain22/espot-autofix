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
* $Name______:CanNm_PassiveStartup$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm_Priv.h"
#include "Nm_Cbk.h"
#if (!defined(NM_AR_RELEASE_MAJOR_VERSION) || (NM_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NM_AR_RELEASE_MINOR_VERSION) || (NM_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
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
 Function name    : CanNm_PassiveStartUp
 
 Description      : This is the AUTOSAR interface for triggering CANNM start up.
                    It is called either by ComM or by Nm Interface when NetworkStartIndication is given.
 Parameter        : nmChannelHandle - Identification of the NM-channel
 Return value     : NM_E_OK - No error
                  : NM_E_NOT_OK - Passive Startup of network management has failed
                  : NM_E_NOT_EXECUTED - Passive Startup of network management not allowed
 ***************************************************************************************************/

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(Nm_ReturnType, CANNM_CODE) CanNm_PassiveStartUp( CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle )
{
    /* pointer to configuration data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)   ConfigPtr_pcs;

    /* pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA)    RamPtr_ps;

    /* Return Value of the API */
    VAR(uint8_least, AUTOMATIC)     RetVal_ui;

    /* Variable to hold the Network Handle of CanNm */
    VAR(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle;

    /**** End Of Declarations ****/

    /* Receive CanNm Channel Index from the received ComM ChannelID */
    CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

    /********************************* Start: DET *************************************/

    /* Report DET if Network Handle is Invalid */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_NetworkHandle >= CANNM_NUMBER_OF_CHANNELS),
                            nmChannelHandle, CANNM_SID_PASSIVESTARTUP, CANNM_E_INVALID_CHANNEL)

    /* Report DET if CANNM is Uninitialized */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_RamData_s[CanNm_NetworkHandle].State_u8 == NM_STATE_UNINIT),
                            nmChannelHandle, CANNM_SID_PASSIVESTARTUP, CANNM_E_NO_INIT)

    /*********************************  End: DET  *************************************/

    /* initialize the pointer to RAM data structure */
    RamPtr_ps = &CanNm_RamData_s[CanNm_NetworkHandle];

    /* check if CanNm is in Bus Sleep mode */
    if(RamPtr_ps->State_u8 == NM_STATE_BUS_SLEEP)
    {
        /* set the pointer to Configuration structure of Channel nmChannelHandle */
        ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];

        /* Go to Network Mode */
        CanNm_ChangeState(RamPtr_ps, NM_STATE_REPEAT_MESSAGE, NM_MODE_NETWORK);

        /* Notify to the upper layer about changes of the CanNm states if configuration parameter
         CANNM_STATE_CHANGE_IND_ENABLED is set to TRUE */
        #if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
        Nm_StateChangeNotification(nmChannelHandle, NM_STATE_BUS_SLEEP, NM_STATE_REPEAT_MESSAGE);
        #endif

        /* start NM-Timeout time */
        CanNm_StartTimer(RamPtr_ps->ctNMTimeoutTimer);

        /* indicate NmIf about Network mode */
        Nm_NetworkMode(nmChannelHandle);

        #if (CANNM_PASSIVE_MODE_ENABLED == STD_OFF)
        /* start transmission */
        CanNm_StartTransmission(CanNm_NetworkHandle);
        #endif

        if (ConfigPtr_pcs->RepeatMessageTime != 0)
        {
            /* start Repeat Message timer */
            CanNm_StartTimer(RamPtr_ps->ctRepeatMessageTimer);
        }
        else
        {
            /* if network is released, goto Ready Sleep state */
            RamPtr_ps->State_u8 = NM_STATE_READY_SLEEP;

            /* Notify to the upper layer about changes of the CanNm states if configuration parameter
               CANNM_STATE_CHANGE_IND_ENABLED is set to TRUE */
            #if (CANNM_STATE_CHANGE_IND_ENABLED != STD_OFF)
            Nm_StateChangeNotification(nmChannelHandle, NM_STATE_REPEAT_MESSAGE, NM_STATE_READY_SLEEP);
            #endif

            /* Stop transmission */
            RamPtr_ps->MsgTxStatus_b = FALSE;
         }

         /* return successful transition */
         RetVal_ui = NM_E_OK;
    }
    else
    {
        /* the function call is not allowed in state other than Bus Sleep */
        /* service is rejected */
        RetVal_ui = NM_E_NOT_EXECUTED;
    }

    return((Nm_ReturnType)RetVal_ui);
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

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
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00403933	[CANNM4.0] P10 Version check
*   CSCRM00403934	[CANNM4.0] P11 CanNm_GetVersionInfo
*   CSCRM00403936	[CANNM4.0] P3 ChannelID harmonization
*   CSCRM00403939	[CANNM4.0] P4 CanNm_NetworkRelease
*   CSCRM00403940	[CANNM4.0] P5 CanNmTxConfirmationPduId
*   CSCRM00403942	[CANNM4.0] P6 Intramodule validations
*   CSCRM00403944	[CANNM4.0] P7 DEM
*   CSCRM00403945	[CANNM4.0] P8 DET
*   CSCRM00403946	[CANNM4.0] P9 RemoteSleepIndication
*   
*   
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   AR40.4.0.0 release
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
* AR40.01.00.00; 0     30.09.2011 PDA1COB
*   B_CANNM_AR40.1.0.0 Release
* 
* $
*********************************************************************************************************
</BASDKey>*/
