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
* $Name______:CanNm_TxConfirmation$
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
 Function name    : CanNm_TxConfirmation
 Description      : This is the AUTOSAR interface to notify confirmation of a tranmsitted NM message over CAN.
                    This function is called by the CanIf after a CAN NM I-PDU has been transmitted
 param            :   TxPduId - Identification of the NM-channel
 Return value     : None
 ***************************************************************************************************/

/* CanNm_TxConfirmation is available only if CANNM_IMMEDIATE_TXCONF_ENABLED is set to FALSE */
#if (CANNM_IMMEDIATE_TXCONF_ENABLED == STD_OFF)
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_TxConfirmation( VAR(PduIdType, AUTOMATIC) TxPduId )
{
    #if (CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
    /* pointer to configuration data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)  ConfigPtr_pcs;
    #endif

    /* Pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA)  RamPtr_ps;

    /**** End Of Declarations ****/

    /********************************* Start: DET *************************************/

    /* Report DET if TxPduId is Invalid */
    CANNM_DET_REPORT_ERROR((TxPduId >= CANNM_NUMBER_OF_CHANNELS),
                            (uint8)TxPduId, CANNM_SID_TXCONFIRMATION, CANNM_E_INVALID_PDUID)

    /* Report DET if CANNM is Uninitialized */
    CANNM_DET_REPORT_ERROR((CanNm_RamData_s[TxPduId].State_u8 == NM_STATE_UNINIT),
                            (uint8)TxPduId, CANNM_SID_TXCONFIRMATION, CANNM_E_NO_INIT)

    /*********************************  End: DET  *************************************/

    #if (CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
    /* Initialize pointer to configuration structure */
    ConfigPtr_pcs = &CanNm_ConfigData_cs[TxPduId];
    #endif

    /* Initialize pointer to RAM structure */
    RamPtr_ps = &CanNm_RamData_s[TxPduId];

    /* Start timeout timer if transmission has not stopped */
    if(RamPtr_ps->MsgTxStatus_b != FALSE)
    {
        RamPtr_ps->PrevMsgTimeoutTimestamp = RamPtr_ps->ctSwFrTimer;
    }

    /* Set the transmit confirmation status */
    RamPtr_ps->TxConfirmation_b = TRUE;

    #if (CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
    PduR_CanNmTxConfirmation(ConfigPtr_pcs->PduRId);
    #endif

    return;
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
* $
*********************************************************************************************************
</BASDKey>*/
