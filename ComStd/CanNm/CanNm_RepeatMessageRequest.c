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
* $Name______:CanNm_RepeatMessageRequest$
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
 Function name    : CanNm_RepeatMessageRequest
 
 Description      : This is the AUTOSAR interface to request Network whenever ECU needs to
                    communicate, this interface shall be called
 Parameter        : nmChannelHandle - Identification of the NM-channel
 Return value     : NM_E_OK - No error
                  : NM_E_NOT_OK - Request for bus communication has failed
 ***************************************************************************************************/

#if(CANNM_NODE_DETECTION_ENABLED != STD_OFF)
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(Nm_ReturnType, CANNM_CODE) CanNm_RepeatMessageRequest(
                                                            CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                           )
{
    /* pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA)    RamPtr_ps;

    /* Variable to hold the Network Handle of CanNm */
    VAR(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle ;
    
    /* Return Value of the API */
    VAR(uint8_least, AUTOMATIC)    RetVal_ui;

    /**** End Of Declarations ****/

    /* Receive CanNm Channel Index from the received ComM ChannelID */
    CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

    /********************************* Start: DET *************************************/

    /* Report DET if CANNM is Uninitialised */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_RamData_s[CanNm_NetworkHandle].State_u8 == NM_STATE_UNINIT),
                            nmChannelHandle, CANNM_SID_REPEATMESSAGEREQUEST, CANNM_E_NO_INIT)

    /* Report DET if Network Handle is Invalid */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_NetworkHandle >= CANNM_NUMBER_OF_CHANNELS),
                            nmChannelHandle, CANNM_SID_REPEATMESSAGEREQUEST, CANNM_E_INVALID_CHANNEL)

    /*********************************  End: DET  *************************************/

    /* set the pointer to RAM structure of Channel CanNm_NetworkHandle */
    RamPtr_ps = &CanNm_RamData_s[CanNm_NetworkHandle];

    if ((NM_MODE_NETWORK == RamPtr_ps->Mode_u8) && (NM_STATE_REPEAT_MESSAGE != RamPtr_ps->State_u8))
    {
        /* store the Repeat Message request */
        RamPtr_ps->TxRptMsgStatus_b = TRUE;

        /* Trigger transmission of Repeat Message request next on the bus */
        RamPtr_ps->TxCtrlBitVector_u8 = ( RamPtr_ps->TxCtrlBitVector_u8 | CANNM_READ_RPTMSG_MASK );

        /* Return successful operation */
        RetVal_ui = NM_E_OK;

    }
    else
    {
        /* API is not executed as CanNm is not in Network mode */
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
* AR40.8.0.0; 0     27.05.2013 KHS4KOR
*   CSCRM00514113 [CANNM 40]:Implement Repeat Message Request feature
* 
* $
*********************************************************************************************************
</BASDKey>*/
