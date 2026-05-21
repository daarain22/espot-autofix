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
* $Namespace_:\Comp\Com$
* $Class_____:C$
* $Name______:Com_TriggerIPDUSend$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_TriggerIPDUSend
 Syntax           : void Com_TriggerIPDUSend(PduIdType PduId)
 Description      : Service used within the Ipdu-Callout.
                    The I-PDU with the given ID is triggered for transmission
 Parameter        : PduId-> Id of the Tx ipdu
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_TriggerIPDUSend(VAR(PduIdType, AUTOMATIC) PduId)
{
#ifdef COM_TxIPduTimeOut
    Com_TxIpduConstPtrType TxIPduConstPtr;    /* Loca pointer to Tx ipdu static configuration */
#endif
    Com_TxIpduRamPtrType TxIpduRamPtr;          /* Local pointer to the Tx ipdu status structure */

    /* Start: Det */

    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_TriggerIpduSend, COM_E_UNINIT)

    COM_REPORT_ERROR((PduId >= COM_NUM_TX_IPDU), COMServiceId_TriggerIpduSend, COM_E_PARAM)

    /* End: Det */
    TxIpduRamPtr = &Com_TxIpduRam_s[PduId];

#ifdef COM_TxIPduTimeOut
    TxIPduConstPtr = &Com_TxIpdu[PduId];
#endif
    if(COM_CheckTxIPduStatus((PduId)))
    {
       /* Check whether the large data pdu flag has been reset */
       if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET)
       {
        /* All unused flags are reset here */
        Com_SendIpduInfo sendIpduFlag_u16 = {0,0,0,0,0,0};
        sendIpduFlag_u16.isEventTrig     =  COM_TRUE;
        /* Call Com_SendIpdu,for the Ipdu, indicating mode change */
        sendIpduFlag_u16.isModeChangd     =  COM_FALSE;
        /* For a MIXED Ipdu, as the signal transfer property information is not known.
         * It is assumed, for transmission from this APi,the signal transfer property is Pending */
        /* Time out monitoring cannot be performed for event part */
        /* The timeout handling should happen as usual*/
#ifdef COM_TxIPduTimeOut
        if(TxIPduConstPtr ->Timeout_Fact != 0)
        {
            sendIpduFlag_u16.isTimeoutReq = COM_TRUE;
        }
#endif
        sendIpduFlag_u16.isTriggerIpduSend = COM_TRUE;
        Com_SendIpdu((PduIdType)PduId,sendIpduFlag_u16);
       }

    }
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     15.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00514070;CSCRM00892826;CSCRM00882158;CSCRM00878614;CSCRM00874884;CSCRM0
*   0880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00585613	[COM40]Generate correct symbolic names for ComSignal, 
*   ComSignalGroup and ComGroupSignal
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582024	[Com] oAW TypeSystem BugFix
*   CSCRM00584437	BugFix: [Com4.0] Fix problem with timing of Rx Timeout 
*   notification call
*   CSCRM00582034 [Com AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00514166	[Com40] Optimize critical sections - refactor Tx part handling
*   CSCRM00543882	[ComStd AR40] Access method for calibration values must be 
*   accordingly AR40 Specification
*   CSCRM00540378	[ComStd] use SwAddrMethoden from CUCEL  CALIB and 
*   INTERNAL_VAR_INIT
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00514078 Fix the defect CSCRM00514007
*   CSCRM00491200 [Com40] Optimize critical sections
*   CSCRM00504738 [ComStd-AR40]Use of service lib functions instead of own 
*   implementations
* 
* AR40.6.0.0; 2     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* AR40.6.0.0; 1     27.12.2012 SMO2COB
*   Changes merged from AR40.6_2012-12
*   **For proper CSCRM info on files refer to the corresponding baselines 
*   checked in
*   CSCRM00463226
*   CSCRM00412503
*   CSCRM00471485
*   CSCRM00477499
*   CSCRM00484664
*   CSCRM00452338
*   CSCRM00463238
*   CSCRM00475678
*   CSCRM00471558
* 
* $
*********************************************************************************************************
</BASDKey>*/
