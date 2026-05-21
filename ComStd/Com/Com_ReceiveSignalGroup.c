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
* $Name______:Com_ReceiveSignalGroup$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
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
 Function name    : Com_ReceiveSignalGroup
 Syntax           : uint8 Com_ReceiveSignalGroup(Com_SignalGroupIdType    SignalGroupId)
 Description      : Service used to copy the SignalGroup content from IpduBuffer to Shadowbuffer
 Parameter        : SignalGroupId -> Id of the SignalGroup
 Return value     : E_OK/COM_SERVICE_NOT_AVAILABLE
 ***************************************************************************************************/
#ifdef COM_RX_SIGNALGROUP
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8, COM_CODE) Com_ReceiveSignalGroup(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGroupId)
{
    Com_RxSigGrpConstPtrType RxSigGrpConstPtr;
    Com_RxGrpSigConstPtrType RxGrpSigConstPtr; /* Local pointer to hold the address of the Rx GroupSignal static configuration */
    VAR(uint8, AUTOMATIC) Status_u8;
    VAR(Com_RxGrpSigBuffIndexType, AUTOMATIC) rxGrpSignalBuffIndex;
    VAR(uint8, AUTOMATIC) Type; /* Type of the signal */
    VAR(uint16_least, AUTOMATIC) index_ui;

    /* Start: Det */

    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_ReceiveSignalGroup, COM_E_UNINIT)

    COM_REPORT_ERROR1((SignalGroupId >= COM_NUM_RX_SIGNALGRP), COMServiceId_ReceiveSignalGroup, COM_E_PARAM)

    /* End: Det */

    Status_u8 = E_OK;
    RxSigGrpConstPtr = &Com_RxSigGrp[SignalGroupId];
    RxGrpSigConstPtr = &Com_RxGrpSig[RxSigGrpConstPtr->FirstGrpSig_Index];

    /* If IPDU Group is Stopped */
    if(!(COM_CheckRxIPduStatus(RxSigGrpConstPtr->IpduRef)))
    {
        Status_u8 = COM_SERVICE_NOT_AVAILABLE;
    }

    /* Lock the interrupts because second buffer could be updated by interrupt
     * in function Com_RxIndication()
     */
    /* The complete copy operation from the second buffer to primary buffer should be
     * interrupt safe,this is because, the whole signal group should be copied atomically
     * As the lock is around the loop for all the group signals the Interrupt locking time can vary depending on configuration
     */
    SchM_Enter_Com_RxGrpSigBuff();
    for (index_ui =  (uint32)RxSigGrpConstPtr->No_Of_GrpSig; index_ui != 0; index_ui--)
    {
        /* Type = RxGrpSigConstPtr->rxGrpSigFields.Type */
        Type =  Com_GetValue(RXGRPSIG,_TYPE,RxGrpSigConstPtr->rxGrpSigFields);
        rxGrpSignalBuffIndex = RxGrpSigConstPtr->RxGrpSigBuff_Index;

        switch(Type >>1)
        {
        case 0x00:
            /*COM_UINT8*/
            Com_RxGrpSigType_u8[rxGrpSignalBuffIndex] = Com_SecondRxGrpSigType_u8[rxGrpSignalBuffIndex];
            break;
        case 0x01:
            /*COM_UINT16*/
            Com_RxGrpSigType_u16[rxGrpSignalBuffIndex] = Com_SecondRxGrpSigType_u16[rxGrpSignalBuffIndex];
            break;

        case 0x02:
            /*COM_UINT32*/
            Com_RxGrpSigType_u32[rxGrpSignalBuffIndex] = Com_SecondRxGrpSigType_u32[rxGrpSignalBuffIndex];
            break;
            /* FC_VariationPoint_START */
        case (COM_FLOAT32 >> 1):
            /* FLOAT32 signal */
            Com_RxGrpSigType_u32[rxGrpSignalBuffIndex] = Com_SecondRxGrpSigType_u32[rxGrpSignalBuffIndex];
            break;
            /* FC_VariationPoint_END */
        case 0x03:
            /*COM_BOOLEAN*/
            Com_RxGrpSigType_u8[rxGrpSignalBuffIndex] = Com_SecondRxGrpSigType_u8[rxGrpSignalBuffIndex];
            break;
            /* FC_VariationPoint_START */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
        case (COM_FLOAT64 >> 1):
            /* FLOAT64 signal */
            Com_RxGrpSigType_f64[rxGrpSignalBuffIndex] = Com_SecondRxGrpSigType_f64[rxGrpSignalBuffIndex];
            break;
#endif
/* FC_VariationPoint_END */
        case 0x04:
            /* UINT8_N signal */
            Com_ByteCopy(&Com_RxGrpSigType_u8[rxGrpSignalBuffIndex],
                    &Com_SecondRxGrpSigType_u8[rxGrpSignalBuffIndex],RxGrpSigConstPtr->BitSize);
            break;
        default:
            break;
        }

        RxGrpSigConstPtr++;
    }
    /* VERY IMPORTANT: From COM461 PageNo:46, A call to Com_ReceiveSignalGroup() or Com_SendSignalGroup()
    on a signal group that belongs to a stopped I-PDU shall result in the return code COM_SERVICE_NOT_AVAILABLE
    to be returned as defined in COM459.
    The Com_ReceiveSignalGroup()call shall nevertheless copy the last known data
    (or the init value) of the I PDU to the shadow buffer */
    SchM_Exit_Com_RxGrpSigBuff();
    return (Status_u8);

    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00823946;CSCRM00827954;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM0
*   0835835
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00621295	[Com Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00675923	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00672785	[Com-AR40] Com_Constraints.ext: ComSignals - Validation Error
*   CSCRM00683412	[Com40]BSWDM shall contain the configured value fo the main 
*   cycle.
*   CSCRM00678330	[COM Ar40]BSW03/14 ComStack BMW Anpassung fuer _PduControl  
*   _PduCtrl_C - Platform
*   CSCRM00683522	[ComStd]BSW03/14 ComStack BMW Anpassung fuer 
*   Com_TriggerTransmit - Platform
*   CSCRM00682381	[ComStd]BSW03/14 ComStack BMW Anpassung fuer kein Warning bei 
*   konfiguierter aber nicht vorhandener PDU Gruppe - Platform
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
* AR40.10.0.0; 2     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594522	[ComStd]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00587994	[Com4.0] Multi-Core Support
*   CSCRM00612067	[Com 4.0] Fix Errata 3815
*   CSCRM00587988	[COM40]Optimize of Com_Cfg_SchM.h_tpl
* 
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00587991	[SOMEIP] BMW 35up Ethernet Com Float support (64 Bit)
*   CSCRM00591803	[Com]Update ParamDefs of Components to prevent BCT warnings 
*   due to unused AR mandatory parameters
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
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
* AR40.9.0.0; 0     27.09.2013 KHS4KOR
*   CSCRM00559905	BMW 35up Ethernet Com Float support
*   CSCRM00568069	[ComStd] Add missing input actions to ComStd BAMF file
*   CSCRM00575409	[COM AR40]Com_IsTxScheduled  shall work properly if caller 
*   works in a different task as com_mainfunctiontx
*   CSCRM00574762	[Com] BMW35up Ethernet Com validation errors
*   CSCRM00577381	Com 4.0: fix errata 3677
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
* $
*********************************************************************************************************
</BASDKey>*/
