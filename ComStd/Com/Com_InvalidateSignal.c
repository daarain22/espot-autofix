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
* $Name______:Com_InvalidateSignal$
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
 Function name    : Com_InvalidateSignal
 Syntax           : uint8 Com_InvalidateSignal(Com_SignalIdType   SignalId)
 Description      : Service for Invalidating the signal
 Parameter        : SignalId -> Id of the signal
 Return value     : E_OK/COM_SERVICE_NOT_AVAILABLE
***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8, COM_CODE) Com_InvalidateSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId)
{
#ifdef COM_TxInvalid
    Com_TxSigConstPtrType TxSigConstPtr;    /* Pointer to Tx Signal static configuration */
    Com_TxIpduConstPtrType TxIPduConstPtr;  /* Pointer to Tx Ipdu static configuration */
    VAR(uint16_least, AUTOMATIC) IpduId_ui;
    VAR(PduLengthType, AUTOMATIC) ByteNo_u8;

#endif
    VAR(uint8, AUTOMATIC) Status;

    Status = E_OK;

    /* Start: Det */

    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_InvalidateSignal, COM_E_UNINIT)

    COM_REPORT_ERROR1((SignalId >= COM_NUM_TX_SIGNALS), COMServiceId_InvalidateSignal, COM_E_PARAM)

    /* End: Det */

    /* As per the SWS Page 42/43 (V2.1), supposed to call the Com_SendSignal( )  */

/* FC_VariationPoint_START */
    if(SignalId){}
/* FC_VariationPoint_END */
    /* checking if the IpduGroup is started is checked in Com_SendSignal() so no need of checking it in this API */

    /*As per COM203, there is statement as "For processing, a Data invalid value must have been configured" */
#ifdef COM_TxInvalid

    TxSigConstPtr = &Com_TxSig[SignalId];

    IpduId_ui = TxSigConstPtr->IpduRef;
    TxIPduConstPtr = &Com_TxIpdu[IpduId_ui];

    /*Copy the Invalid value to all the Bytes of this signal in Ipdu buffer */
    /*if(TxSigConstPtr ->txSignalFields.DataInvalidType)*/
    if(Com_GetValue(TXSIG,_INVACTION,TxSigConstPtr ->txSignalFields))
    {
        uint8 type_u8;
        /* type_u8 = TxSigConstPtr->General.Type */
        type_u8 = Com_GetValue(GEN,_TYPE,TxSigConstPtr->General);
        if((type_u8) != (uint8)COM_UINT8_N)
        {
            /* Call Com_SendSignal( ) internally
             * Call Com_SendSignal( ), with the signal Id and pass Address of Data */
            Status = Com_SendSignal(SignalId, &TxSigConstPtr->DataInvalid_Val);
        }
        else
        {
            /*Find the ByteNo_u8 of the IPDU buffer*/
            ByteNo_u8 = (PduLengthType)(TxSigConstPtr->Bit_Pos>>3);
            /* Enter exclusive area here */
            SchM_Enter_Com_TxIpduProtArea(INVALIDATESIGNAL);
                Com_ByteCopyInit((TxIPduConstPtr->BuffPtr + ByteNo_u8),
                        TxSigConstPtr->DataInvalid_Val,(uint32)TxSigConstPtr->BitSize);
            SchM_Exit_Com_TxIpduProtArea(INVALIDATESIGNAL);
            /* Exit exclusive area here */
            Status = Com_SendSignal(SignalId, (TxIPduConstPtr->BuffPtr + ByteNo_u8));
        }
    }
#endif  /* #ifdef COM_TxInvalid  */

    /* Note: if Ipdu Group is stopped, then the Com_SendSignal( ) will return COM_SERVICE_NOT_AVAILABLE */
    return (Status);
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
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
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00782409	[ComStd][COM] Support Callout out of an I-PDU callout, 
*   AR.4.0.3 [COM381], [COM346],...
*   CSCRM00792708	Com4.0: Porting AR4016.2.0 tasks into CI repo
*   CSCRM00781519	[Com 4.0] Provide missing features needed for GM-IOT
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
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
* AR40.6.0.0; 1     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* $
*********************************************************************************************************
</BASDKey>*/
