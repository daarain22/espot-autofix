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
* $Name______:Com_ShadowBuffToIpduBuff$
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
 Function name    : Com_ShadowBuffToIpduBuff
 Syntax           : void Com_ShadowBuffToIpduBuff(Com_SignalGroupIdType SignalGrpId)
 Description      : Internal function used for copying the Signal Group data from the shadow buffer to IPDU buffer
 Parameter        : SignalGrpId -> Id of the SignalGroup
 Return value     : None
 ***************************************************************************************************/
#ifdef COM_TX_SIGNALGROUP
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ShadowBuffToIpduBuff(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGrpId)
{

    VAR(uint16_least, AUTOMATIC) index_ui;
    VAR(uint32,AUTOMATIC) TxGrpSig_NewVal;
    Com_TxIpduConstPtrType TxIPduConstPtr;
    Com_TxGrpSigConstPtrType TxGrpSigConstPtr;
    Com_TxSigGrpConstPtrType TxSigGrpConstPtr;
    VAR(uint8, AUTOMATIC) Type;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;

    TxSigGrpConstPtr =  &Com_TxSigGrp[SignalGrpId];
    TxGrpSigConstPtr= &Com_TxGrpSig[TxSigGrpConstPtr ->FirstGrpSig_Index];
    TxIPduConstPtr = &Com_TxIpdu[TxSigGrpConstPtr->IpduRef];

    /*To avoid misra warning*/
    TxGrpSig_NewVal = 0;

    for (index_ui =  (uint32)TxSigGrpConstPtr->No_Of_GrpSig; index_ui != 0; index_ui--)
    {

        ConstByteValue_u8 = TxGrpSigConstPtr->txGrpSigFields;
        /*     Type = TxGrpSigConstPtr->txGrpSigFields.Type; */
        Type = Com_GetValue(TXGRPSIG,_TYPE,ConstByteValue_u8);
        if(Type != (uint8)COM_UINT8_N)
        {

            /* Now copy the bytes to shadow buffer */
            /* Size of the shadow buffer */
            switch(Type >> 1)
            {
            case 0x00:
                /* UINT08 signal */
                TxGrpSig_NewVal = (uint32)Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index] ;
                break;

            case 0x01:
                /* UINT16 signal */
                TxGrpSig_NewVal = (uint32)Com_TxGrpSigType_u16[TxGrpSigConstPtr->TxGrpSigBuff_Index] ;
                break;

            case 0x02:
                /* UINT32 signal */
                /* FC_VariationPoint_START */
            case (COM_FLOAT32 >> 1):
                /* FLOAT32 signal */
                /* FC_VariationPoint_END */
                TxGrpSig_NewVal = Com_TxGrpSigType_u32[TxGrpSigConstPtr->TxGrpSigBuff_Index];
                break;

            case 0x03:
                /*Boolean Signal*/
                TxGrpSig_NewVal = (uint32)Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index] ;

                break;

            default:
                break;

            }
            /* FC_VariationPoint_START */
#ifdef COM_TXGRPSIG_FLOAT64SUPP
            if(Type == COM_FLOAT64)
            {
                /* Convert the float value into 32 bit stream and then pack the value */
/*                 Com_PackFloatSignal(TxGrpSigConstPtr->txGrpSigFields.Endianess,TxGrpSigConstPtr->Bit_Pos,
                        Com_TxGrpSigType_f64[TxGrpSigConstPtr->TxGrpSigBuff_Index], TxIPduConstPtr->BuffPtr); */
                Com_PackFloatSignal(Com_GetValue(TXGRPSIG,_ENDIANESS,ConstByteValue_u8),TxGrpSigConstPtr->Bit_Pos,
                        Com_TxGrpSigType_f64[TxGrpSigConstPtr->TxGrpSigBuff_Index], TxIPduConstPtr->BuffPtr);
            }
            else
#endif /* #ifdef COM_TXGRPSIG_FLOAT64SUPP */
            {
            /* FC_VariationPoint_END */
                /*Now Update the Ipdu buffer with the value obtained*/
/*                 Com_PackSignal(TxGrpSigConstPtr->txGrpSigFields.Endianess,TxGrpSigConstPtr->Bit_Pos,TxGrpSigConstPtr->BitSize,
                        TxGrpSig_NewVal,TxIPduConstPtr->BuffPtr); */
                Com_PackSignal(Com_GetValue(TXGRPSIG,_ENDIANESS,ConstByteValue_u8),TxGrpSigConstPtr->Bit_Pos,TxGrpSigConstPtr->BitSize,
                        TxGrpSig_NewVal,TxIPduConstPtr->BuffPtr);
                        /* FC_VariationPoint_START */
            }
/* FC_VariationPoint_END */
        }
        else
        {
            /* Now copy the Group Signal into the SignalDataPtr from Shadow Buffer*/
            Com_ByteCopy(TxIPduConstPtr->BuffPtr,&Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index],TxGrpSigConstPtr->BitSize);

        }


        TxGrpSigConstPtr++;
    }
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif /*#ifdef COM_TX_SIGNALGROUP*/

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
* AR40.6.0.0; 1     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* AR40.6.0.0; 0     27.12.2012 SMO2COB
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
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00439152 : [COM4.0]Disable/enable  Rx/Tx Pdu processing via XCP
* 
* $
*********************************************************************************************************
</BASDKey>*/
