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
* $Name______:Com_UpdateShadowSignal$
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
 Function name    : Com_UpdateShadowSignal
 Syntax           : void Com_UpdateShadowSignal(Com_SignalIdType  SignalId,const void*   SignalDataPtr)
 Description      : Service updates a group signal with the data, referenced by SignalDataPtr
                    The update of the group signal data is done in the shadow buffer
 Parameter        : SignalId -> Id of the GroupSignal
                  : SignalDataPtr -> Pointer to the address where application data is available
 Return value     : None
 ***************************************************************************************************/

#ifdef COM_TX_SIGNALGROUP
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_UpdateShadowSignal(VAR(Com_SignalIdType, AUTOMATIC)  SignalId,P2CONST(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr)
{
#ifdef COM_SigGrpTriggeredOnChange
    Com_TxSigGrpRamPtrType TxSigGrpRamPtr;        /* Local pointer to hold the status of the SignalGroup */
#endif
    Com_TxGrpSigConstPtrType  TxGrpSigConstPtr; /* Local pointer to hold the address of Tx GroupSignal static configuration */
    VAR(uint32, AUTOMATIC) TxNewVal;            /* Local variable to store the new value */
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(uint8, AUTOMATIC) Type;                    /* Type of the GroupSignal */

    /* Start: Det */

    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_UpdateShadowSignal, COM_E_UNINIT)

    COM_REPORT_ERROR((SignalId >= COM_NUM_TX_GRPSIGNALS), COMServiceId_UpdateShadowSignal, COM_E_PARAM)

    COM_REPORT_ERROR((SignalDataPtr == NULL_PTR), COMServiceId_UpdateShadowSignal, COM_E_PARAM_POINTER)

    /* End: Det */
    TxGrpSigConstPtr = &Com_TxGrpSig[SignalId];

    /*Get the Bit field Byte value*/
    ConstByteValue_u8 = TxGrpSigConstPtr->txGrpSigFields;
    /*     Type = TxGrpSigConstPtr->txGrpSigFields.Type; */
    Type = Com_GetValue(TXGRPSIG,_TYPE,ConstByteValue_u8);
    TxNewVal = 0;
    /* Even if the IPDU Group is stopped this API will update the data in the Internal Buffer */
    if(Type != (uint8)COM_UINT8_N)
    {
        SchM_Enter_Com_TxGrpSigBuffer();
        switch(Type)
        {
        case COM_UINT8:
        case COM_SINT8:
            /* Update the Src_Buf with the data i.e typecast the data to uint8*/
            TxNewVal = (uint32)(*(P2CONST(uint8, AUTOMATIC, COM_APPL_DATA))SignalDataPtr);
            Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint8)TxNewVal;
            break;


        case COM_UINT16:
        case COM_SINT16:
            /* Update the Src_Buf with the data i.e typecast the data to uint16*/
            TxNewVal = (uint32)(*(P2CONST(uint16, AUTOMATIC, COM_APPL_DATA))SignalDataPtr);
            Com_TxGrpSigType_u16[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint16)TxNewVal;
            break;


        case COM_BOOLEAN:
            /* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
            TxNewVal = (uint32)(*(P2CONST(boolean,AUTOMATIC,COM_APPL_DATA))SignalDataPtr);
            Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint8)TxNewVal;
            break;

        case COM_UINT32:
        case COM_SINT32:
            /* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
            TxNewVal = *(P2CONST(uint32,AUTOMATIC,COM_APPL_DATA))SignalDataPtr;
            Com_TxGrpSigType_u32[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = TxNewVal;
            break;
            /* FC_VariationPoint_START */
#ifdef COM_GRPSIGFLOAT32SUPP
        case COM_FLOAT32:
            /* Convert the float value into 32 bit stream and then pack the value into shadow buffer */
            /* Convert the float value into 32 bit stream and then pack the value */
            rba_BswSrv_MemCopy((&Com_TxGrpSigType_u32[TxGrpSigConstPtr->TxGrpSigBuff_Index]),(const float32*)SignalDataPtr, 4);
            break;
#endif /* #ifdef COM_GRPSIGFLOAT32SUPP */
#ifdef COM_TXGRPSIG_FLOAT64SUPP
        case COM_FLOAT64:
            /* Pack the float value into float64 shadow buffer */
            Com_TxGrpSigType_f64[TxGrpSigConstPtr->TxGrpSigBuff_Index] = *(P2CONST(float64,AUTOMATIC,COM_APPL_DATA))SignalDataPtr;
            break;
#endif
/* FC_VariationPoint_END */
        default:
            break;

        }
        SchM_Exit_Com_TxGrpSigBuffer();

        /* Before updating endianess conversion should be performed */
        /* Update the Signal in the Shadow buffer, here you have to find the bitposition in the shadow
        buffer for this signal  */

#ifdef COM_SigGrpTriggeredOnChange
        TxSigGrpRamPtr = &Com_TxSignalGrpFlag[TxGrpSigConstPtr->SigGrpRef];
        /* Check if the group signal contributes to evaluation of transfer property of signal group */
        /* if((TxGrpSigConstPtr->txGrpSigFields.TransProp != (uint8)COM_FALSE)  && (Com_OldValTrigOnChng[TxGrpSigConstPtr->OldValue_Index] != TxNewVal)) */
        if((Com_GetValue(TXGRPSIG,_TP,ConstByteValue_u8) != (uint8)COM_FALSE)  && (Com_OldValTrigOnChng[TxGrpSigConstPtr->OldValue_Index] != TxNewVal))
        {
            /* Update the old value */
            Com_OldValTrigOnChng[TxGrpSigConstPtr->OldValue_Index] = TxNewVal;
            /* TxSigGrpRamPtr ->txSigGrpRAMFields.TrigOnChange = COM_TRUE */
            Com_SetRamValue(TXSIGGRP,_TRIGONCHNG,TxSigGrpRamPtr ->txSigGrpRAMFields,(uint8)COM_TRUE);
           }
#endif

    }
    else
    {
        /* The locks inside the function Com_ByteCopy() are removed.
         * Hence locks are used here
         * Copy the *SignalDataPtr to all the Bytes of this signal in Shadow buffer */
        SchM_Enter_Com_TxGrpSigBuffer();
        Com_ByteCopy(&Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index],
                (P2CONST(uint8, AUTOMATIC, COM_APPL_DATA))SignalDataPtr,(uint32)TxGrpSigConstPtr->BitSize);
        SchM_Exit_Com_TxGrpSigBuffer();

    }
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
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00782409	[ComStd][COM] Support Callout out of an I-PDU callout, 
*   AR.4.0.3 [COM381], [COM346],...
*   CSCRM00792708	Com4.0: Porting AR4016.2.0 tasks into CI repo
*   CSCRM00781519	[Com 4.0] Provide missing features needed for GM-IOT
* 
* AR40.15.2.0; 1     08.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.15.2.0; 0     04.12.2014 BSH4KOR
*   CSCRM00690795	[FrIf] Fr_GeneralTypes limits FlexRay to 256 PDUs so extend to
*    uint16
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
* $
*********************************************************************************************************
</BASDKey>*/
