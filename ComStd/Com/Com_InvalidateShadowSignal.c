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
* $Name______:Com_InvalidateShadowSignal$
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
 Function name    : Com_InvalidateShadowSignal
 Syntax           : void Com_InvalidateShadowSignal(Com_SignalIdType   SignalId)
 Description      : Service for Invalidating the shadow signal (i.e Group signal)
 Parameter        : SignalId
 Return value     : None
***************************************************************************************************/
#ifdef COM_TX_SIGNALGROUP
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_InvalidateShadowSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId)
{
#ifdef COM_TxGrpSigInvalid
    Com_TxGrpSigConstPtrType    TxGrpSigConstPtr;
    VAR(Com_TxGrpSigBuffIndexType, AUTOMATIC) GrpSigBuff_Index;
    VAR(uint32, AUTOMATIC) TxGrpSig_NewVal;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;



    /* Start: Det */
    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_InvalidateShadowSignal, COM_E_UNINIT)
    COM_REPORT_ERROR((SignalId >= COM_NUM_TX_GRPSIGNALS), COMServiceId_InvalidateShadowSignal, COM_E_PARAM)
    /* End: Det */

    TxGrpSigConstPtr = &Com_TxGrpSig[SignalId];
    ConstByteValue_u8 = TxGrpSigConstPtr->txGrpSigFields;
    SchM_Enter_Com_TxGrpSigBuffer();

    /* As per the SWS Page 42/43 (V2.1), we are supposed to call the Com_SendSignal( ) i.e Com_UpdateShadowSignal */
    /* As per COM286:By this call no send request shall be initiated */
    /*As per COM288, there is statement as "For processing, a Data invalid value must have been configured" */
    /* Pack the data invalid value into the shadow buffer for normal signals*/
    /*no call to UpdateShadow Signal is required for the same*/
    /* if(TxGrpSigConstPtr->txGrpSigFields.DataInvalidType)) */
    if(Com_GetValue(TXGRPSIG,_INVACTION,ConstByteValue_u8))
    {

        TxGrpSig_NewVal = TxGrpSigConstPtr -> DataInvalid_Val;
        GrpSigBuff_Index = TxGrpSigConstPtr->TxGrpSigBuff_Index;
        /* switch((TxGrpSigConstPtr->txGrpSigFields.Type) >> 1) */
        switch(Com_GetValue(TXGRPSIG,_TYPE,ConstByteValue_u8) >> 1)
        {

          case 0x00:
          /* UINT08 signal */
          Com_TxGrpSigType_u8[GrpSigBuff_Index]  = (uint8)TxGrpSig_NewVal;
          break;

          case 0x01:
          /* UINT16 signal */
          Com_TxGrpSigType_u16[GrpSigBuff_Index]  = (uint16)TxGrpSig_NewVal;
          break;

             /* UINT32 signal */
          case 0x02:
          /* FC_VariationPoint_START */
           /* FLOAT32 signal */
          case (COM_FLOAT32 >> 1):
          /* FC_VariationPoint_END */
          Com_TxGrpSigType_u32[GrpSigBuff_Index]  = TxGrpSig_NewVal;
          break;

          case 0x03:
          /*Boolean Signal*/
          Com_TxGrpSigType_u8[GrpSigBuff_Index]  = (uint8)TxGrpSig_NewVal;
          break;

          case 0x04:
          /* UINT8_N signal */
          Com_ByteCopyInit(&Com_TxGrpSigType_u8[GrpSigBuff_Index],
                                           TxGrpSig_NewVal,(uint32)TxGrpSigConstPtr->BitSize);
          break;
         default:
              break;

       }
    }
    SchM_Exit_Com_TxGrpSigBuffer();

#else
    (void)SignalId;
#endif /* #ifdef COM_TxGrpSigInvalid */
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
* AR40.8.0.0; 0     05.07.2013 BIJ4KOR
*   CSCRM00514166 : [Com40] Optimize critical sections - refactor Tx part 
*   handling
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00439152 : [COM4.0]Disable/enable  Rx/Tx Pdu processing via XCP
* 
* $
*********************************************************************************************************
</BASDKey>*/
