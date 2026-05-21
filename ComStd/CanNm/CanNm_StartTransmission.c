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
* $Name______:CanNm_StartTransmission$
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
 Function name    : CanNm_StartTransmission
 Syntax           : void CanNm_StartTransmission( const NetworkHandleType CanNm_NetworkHandle )
 Description      : This is the internal function of CanNm for starting transmission of Nm messages on CAN.
                    This function is called by the CanNm Main Function, CanNm_EnableCommunication and
                    CanNm_PassiveStartUp. This function will be called only if the Passive Mode is disabled.
 Parameter        : CanNm_NetworkHandle - Identification of the NM-channel
 Return value     : None
 ***************************************************************************************************/

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(void, CANNM_CODE) CanNm_StartTransmission(CONST(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle)
{
    /* Pointer to RAM data */
    P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps;

    /**** End Of Declarations ****/

    /* Initialize pointer to RAM structure */
    RamPtr_ps  = &CanNm_RamData_s[CanNm_NetworkHandle];

    /* Start transmission */
    RamPtr_ps->MsgTxStatus_b = TRUE;

    /* Message transmit confirmation not received */
    RamPtr_ps->TxConfirmation_b = FALSE;

    if(RamPtr_ps->ImmediateNmTx_u8 == 0)
    {
        /* Get value of message cycle offset time */
        RamPtr_ps->MsgCyclePeriod = CanNm_ConfigData_cs[CanNm_NetworkHandle].MsgCycleOffset;
    }
    else
    {
        /* First Pdu should be transmitted as soon as possible */
        RamPtr_ps->MsgCyclePeriod = 0;
    }
    /* Start monitoring message cycle offset time */
    RamPtr_ps->PrevMsgCycleTimestamp = RamPtr_ps->ctSwFrTimer;

    /* Start Timeout timer */
    RamPtr_ps->PrevMsgTimeoutTimestamp = RamPtr_ps->ctSwFrTimer;

    return;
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
* AR40.8.0.0; 0     27.05.2013 KHS4KOR
*   CSCRM00514113 [CANNM 40]:Implement Repeat Message Request feature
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
* $
*********************************************************************************************************
</BASDKey>*/
