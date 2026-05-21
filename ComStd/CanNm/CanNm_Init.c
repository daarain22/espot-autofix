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
* $Name______:CanNm_Init$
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
 Function name    : CanNm_Init
 Syntax           : void CanNm_Init( const CanNm_ConfigType* const cannmConfigPtr )
 Description      : This is the AUTOSAR interface for initialization called by EcuM.
 Parameter        : cannmConfigPtr - Pointer to the selected configuration structure
 Return value     : None
 ***************************************************************************************************/

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_Init(CONSTP2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) cannmConfigPtr)
{

    /* Pointer to Configuration Data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) ConfigPtr_pcs;

    /* Pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps;

    /* Pointer to Transmit buffer */
    P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) IndexPtr;

    /* variable to hold Channel handle */
    VAR(uint8_least, AUTOMATIC) Channel_ui;

    /* Byte position in the buffer */
    VAR(uint8_least, AUTOMATIC) Index_ui;

    /**** End Of Declarations ****/


    /* Initialize the configuration pointer to proper address */
    if (cannmConfigPtr != NULL_PTR)
    {
        /* Initialize the configuration pointer to proper address */
        ConfigPtr_pcs = cannmConfigPtr;

        /* Report DEM that the Initialization has passed */
        #if (CANNM_INIT_FAILED != STD_OFF)
        Dem_ReportErrorStatus(CANNM_DEM_EVENTID_INIT_FAILED , DEM_EVENT_STATUS_PASSED);
        #endif
    }
    else
    {
        /* Initialize pointer to default configuration structure */
        ConfigPtr_pcs = &CanNm_ConfigData_cs[0];

        /* Report DEM that the Initialization has failed */
        #if (CANNM_INIT_FAILED != STD_OFF)
        Dem_ReportErrorStatus(CANNM_DEM_EVENTID_INIT_FAILED , DEM_EVENT_STATUS_FAILED);
        #endif

    }
    /* Initialise gloabl configuration pointer, for later usage in the module */
    CanNm_GlobalConfigData_pcs = &CanNm_GlobalConfigData_cs;

#if (CANNM_EIRACALC_ENABLED != STD_OFF)
    /* Initialize the timers for all the PN's */
    for(Index_ui = 0; Index_ui < CANNM_NUMBER_OF_PNS; Index_ui++)
    {
        CanNm_PNTimer_au32[Index_ui] = 0;
    }
    /* Initialize the Current status of all the PN's */
    /* Initialize the EIRA Global status of all the PN's */
    for (Index_ui = 0;Index_ui < CANNM_PN_INFOLENGTH;Index_ui++)
    {
        CanNM_EIRACurrentStatus_au8[Index_ui] = 0;
        CanNM_EIRAGlobalStatus_au8[Index_ui] = 0;
    }
#endif

#if (CANNM_ERACALC_ENABLED != STD_OFF)
    /* Initialize the timers for all the PN's */
    for(Index_ui = 0; Index_ui < CANNM_NUMBER_OF_PNS * CANNM_NUMBER_OF_ERA_CHANNELS; Index_ui++)
    {
        CanNm_PNTimer_ERA_au32[Index_ui] = 0;
    }
    /* Initialize the Current status of all the PN's */
    /* Initialize the EIRA Global status of all the PN's */
    for (Index_ui = 0;Index_ui < CANNM_ERA_ARRAYSIZE;Index_ui++)
    {
        CanNM_ERAGlobalStatus_au8[Index_ui] = 0;
        CanNM_ERACurrentStatus_au8[Index_ui] = 0;
    }
#endif


    /* Initialize all the channels which are configured as active */
    for(Channel_ui = 0; Channel_ui < CANNM_NUMBER_OF_CHANNELS; Channel_ui++)
    {
        /* Check whether the channel can be initialized */
        if(ConfigPtr_pcs->stChannelActive_b != FALSE)
        {
            /* initialize pointer to RAM structure */
            RamPtr_ps = &CanNm_RamData_s[Channel_ui];

            /* Initialize CANNM in the bus-sleep mode */
            RamPtr_ps->Mode_u8 = NM_MODE_BUS_SLEEP;

            /* change the state machine to Bus Sleep state */
            RamPtr_ps->State_u8 = NM_STATE_BUS_SLEEP;

            /* Initialize CANNM internal global variables */
            RamPtr_ps->NetworkReqState_u8 = CANNM_NETWORK_RELEASED_E;
            RamPtr_ps->RxCtrlBitVector_u8 = 0x00;
            RamPtr_ps->TxCtrlBitVector_u8 = 0x00;
            RamPtr_ps->ImmediateNmTx_u8 = 0;
#if (CANNM_PN_ENABLED != STD_OFF)
            /*
             * If CanNmPnEnabled is TRUE the CanNm module shall set the value of the transmitted PNI bit to 1.
             * Since this info doesn't change dynamically, set the CBV in the init function itself
             * */
            if(CANNM_GetPnEnabledStatus(ConfigPtr_pcs))
            {
                RamPtr_ps->TxCtrlBitVector_u8 = RamPtr_ps->TxCtrlBitVector_u8 | CANNM_CBV_PNI_STATUS;
            }
            CANNM_ResetPnMsgFilteringStatus(RamPtr_ps);
            RamPtr_ps->PnHandleMultipleNetworkRequests_b = FALSE;
#endif

#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
            /* Initialise the Tx Repeat Message Status bit */
            RamPtr_ps->TxRptMsgStatus_b = FALSE;
#endif

            RamPtr_ps->RxIndication_b = FALSE;
            RamPtr_ps->TxConfirmation_b = FALSE;
            RamPtr_ps->stCanNmComm = TRUE;
            CANNM_RESET_REMOTE_SLEEP();

            /* Initialize the free running timer */
            RamPtr_ps->ctSwFrTimer = 0;

            /* Initialize data pointer */
            RamPtr_ps->Pdu_s.SduDataPtr = &(RamPtr_ps->TxBuffer_au8[0]);

            /* Initialize the length */
            RamPtr_ps->Pdu_s.SduLength = ConfigPtr_pcs->PduLength_u8;

            /* Copy the Node Id */
            if (ConfigPtr_pcs->NodeIdPos_u8 != CANNM_PDU_OFF)
            {
                RamPtr_ps->TxBuffer_au8[ConfigPtr_pcs->NodeIdPos_u8] = ConfigPtr_pcs->NodeId_u8;
            }

            /* Set the Control Bit Vector to 0x00 */
            if (ConfigPtr_pcs->ControlBitVectorPos_u8 != CANNM_PDU_OFF)
            {
                RamPtr_ps->TxBuffer_au8[ConfigPtr_pcs->ControlBitVectorPos_u8] = 0x00;
            }

            /* By default, set the User Bytes to 0xFF */
            if (ConfigPtr_pcs->UserDataLength_u8 != 0)
            {
                /* Calculate the buffer pointer to set the user bytes */
                IndexPtr = &(RamPtr_ps->TxBuffer_au8[ConfigPtr_pcs->PduLength_u8 - ConfigPtr_pcs->UserDataLength_u8]);

                for(Index_ui = 0; (Index_ui < ConfigPtr_pcs->UserDataLength_u8); Index_ui++)
                {
                    *(IndexPtr) = CANNM_DEFAULT_USER_BYTE;
                    IndexPtr++;
                    RamPtr_ps->UserDataBuffer_au8[Index_ui] = CANNM_DEFAULT_USER_BYTE;
                }
            }

            /* Stop transmission */
            RamPtr_ps->MsgTxStatus_b = FALSE;
        }

        ConfigPtr_pcs++;
    }

    return;
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

#if ((CANNM_PN_ENABLED != STD_OFF) && defined(BSWSIM))

/***************************************************************************************************
 Function name    : CanNm_SetPnState
 Syntax           : void CanNm_SetPnState(const NetworkHandleType nmChannelHandle,boolean state)
 Description      : This function sets the PN state in configuaration structure.
 Parameter        : nmChannelHandle - Identification of the NM-channel
                  : state - state of PN Enable sent through test application.
 Return value     : None
 ***************************************************************************************************/
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_SetPnState(const NetworkHandleType nmChannelHandle,boolean state)
{
    /* Variable to hold the Network Handle of CanNm */
    NetworkHandleType CanNm_NetworkHandle;

    /* Pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps;
    /* pointer to configuration data */
    P2VAR(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)  ConfigPtr_pcs;

    /* Receive CanNm Channel Index from the received ComM ChannelID */
    CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

    ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];
    /* Initialize pointer to RAM structure */
    RamPtr_ps = &CanNm_RamData_s[CanNm_NetworkHandle];

    //Change the const directly
    ConfigPtr_pcs->PnEnabled_b = state;
    if(state)
    {
        /* Change the state of the RAM variable as well */
        CANNM_SetPnMsgFilteringStatus(RamPtr_ps);
    }
    else
    {
        /* Change the state of the RAM variable as well */
        CANNM_ResetPnMsgFilteringStatus(RamPtr_ps);
    }
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

/***************************************************************************************************
 Function name    : CanNm_SetAllMessageKeepAwake
 Syntax           : void CanNm_SetAllMessageKeepAwake(const NetworkHandleType nmChannelHandle,boolean state)
 Description      : This function sets AllNmMessagesKeepAwake_b in configuaration structure.
 Parameter        : nmChannelHandle - Identification of the NM-channel
                  : state - state of PN Enable sent through test application.
 Return value     : None
 ***************************************************************************************************/
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_SetAllMessageKeepAwake(const NetworkHandleType nmChannelHandle,boolean state)
{
    /* Variable to hold the Network Handle of CanNm */
    NetworkHandleType CanNm_NetworkHandle;

    /* pointer to configuration data */
    P2VAR(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)  ConfigPtr_pcs;

    /* Receive CanNm Channel Index from the received ComM ChannelID */
    CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

    ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];

    //Change the const directly
    ConfigPtr_pcs->AllNmMessagesKeepAwake_b = state;

}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

/***************************************************************************************************
 Function name    : CanNm_SetPnHandleMultipleNetworkReqState
 Syntax           : void CanNm_SetPnHandleMultipleNetworkReqState(const NetworkHandleType nmChannelHandle,boolean state)
 Description      : Sets the multiple network request in configuration structure.
 Parameter        : nmChannelHandle - Identification of the NM-channel
                  : state - state of PN Enable sent through test application.
 Return value     : None
 ***************************************************************************************************/
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_SetPnHandleMultipleNetworkReqState(const NetworkHandleType nmChannelHandle,boolean state)
{
        /* Variable to hold the Network Handle of CanNm */
        NetworkHandleType CanNm_NetworkHandle;

        /* pointer to configuration data */
        P2VAR(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)  ConfigPtr_pcs;

        /* Receive CanNm Channel Index from the received ComM ChannelID */
        CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

        ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];

        //Change the const directly
        ConfigPtr_pcs->PnHandleMultipleNetworkRequests_b = state;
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
* AR40.14.1.0; 0     06.08.2014 BSH4KOR
*   CSCRM00687706	[CanNm AR40] : Support of Repeat Message Request Bit shall be 
*   statically configurable with use of CANNM_NODE_DETECTION_ENABLED switch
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513158 [CanNm40] Fix integration issues
*   CSCRM00499233 [NM40] Change certain validation ERROR to WARNING
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   for AWB 1.6.0 templates are updated.
*   Comments updated in all files.
* 
* AR40.6_2012-11; 0     05.12.2012 VHE4KOR
*   CSCRM00466347 : Wrong Id passed to Nm_PduRxIndication().
*   CSCRM00460912 : Implement feature CanNmImmediateNmTransmissions.
*   CSCRM00470383 : Partial Networking ERA Spontaneous Transmission of NM PDU.
*   CSCRM00470387 : ERA Implementation for Partial Networking.
* 
* AR40.5.0.0; 2     27.09.2012 KNA1COB
*   CSCRM00443838: [CanNm40] : Implement Basic Partial network feature
* 
* AR40.5.0.0; 1     24.09.2012 KNA1COB
*   CSCRM00439144 :  Remove vendor specific container CanNmGlobalTimerConfig
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00439144 : [CanNm4.0] Remove vendor specific container 
*   CanNmGlobalTimerConfig
* 
* $
*********************************************************************************************************
</BASDKey>*/
