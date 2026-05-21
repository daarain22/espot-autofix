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
* $Name______:Com_PackGwMappings$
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
#ifdef COM_SIGNALGATEWAY

/***************************************************************************************************
 Function name    : Com_PackRxSignalGwBufferData
 Syntax           : uint8 Com_CheckSigGwQueueEmpty(void)
 Description      : This function is called to
 * 1. Set Update bt if relevant
 * 2. copy the data from the Rx signal buffer and pack into Tx Ipdu buffer
 * 3. Evaluate transfer property of each signal and update the Tx Ipdu flag accordingly
 --------------------------------------------
 Parameter        : Com_RxSigConstPtrType RxSigConstPtr
                      :    Com_SignalIdType l_TxGwDestId
 Return value     : void
 ***************************************************************************************************/
FUNC(void, COM_CODE) Com_PackRxSignalGwBufferData(Com_RxSigConstPtrType RxSigConstPtr,Com_SignalIdType l_TxGwDestId)
{
    uint8 Type;
    Com_TxSigConstPtrType TxSigConstPtr;
    Com_TxIpduConstPtrType TxIPduConstPtr;
    VAR(Com_SigBuffIndexType, AUTOMATIC) RxSigBuff_Index;
    VAR(uint32, AUTOMATIC) TxNewVal;
    PduLengthType ByteNo_u8;

    TxSigConstPtr = &Com_TxSig[l_TxGwDestId];
    TxIPduConstPtr = &Com_TxIpdu[TxSigConstPtr->IpduRef];

    /* Type = RxSigConstPtr->General.Type */
    Type = Com_GetValue(GEN,_TYPE,TxSigConstPtr->General);
    RxSigBuff_Index = RxSigConstPtr->SigBuff_Index;
    TxNewVal = (uint32)0; /*To remove compiler warning "might be used uninitialized in this function*/

    /* Update bit handling */
    /* All the update bit conditions are handled here
     * 1.    If Update bit is configured on both the sides + Rx signal/Group received with set update bit ->
     * Set the Update bit on Tx side and clear it after transmission.
     * 2. If Update bit is configured on Rx side alone + Rx signal/Group received with set update bit ->
     * Routing shall happen without update bit*/
#ifdef COM_TxSigUpdateBit
    /* if(TxSigConstPtr->General.UpdBitConf != COM_FALSE) */
    if(Com_GetValue(GEN,_UPDBITCONF,TxSigConstPtr->General) != COM_FALSE)
    {
        /* Find the ByteNo_u8 of the IPDU buffer */
        ByteNo_u8 = (PduLengthType)(TxSigConstPtr->Update_Bit_Pos>>3);
        /* This macro sets the update bit value at the Update bit position */
        Com_SetUpdateBitValue(TxIPduConstPtr,TxSigConstPtr->Update_Bit_Pos,ByteNo_u8)
    }
#endif /* #ifdef COM_TxSigUpdateBit */
    /* Packing the data */
    if(Type != (uint8)COM_UINT8_N)
        {
            switch(Type)
            {
            case COM_SINT8:
            case COM_UINT8:
                /* Update the Src_Buf with the data i.e typecast the data to uint8*/
                TxNewVal = (uint32)Com_SigType_u8[RxSigBuff_Index];
                break;
            case COM_SINT16:
            case COM_UINT16:
                /* Update the Src_Buf with the data i.e typecast the data to uint16*/
                TxNewVal = (uint32)Com_SigType_u16[RxSigBuff_Index];
                break;

            case COM_BOOLEAN:
                /* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
                TxNewVal = (uint32)Com_SigType_u8[RxSigBuff_Index];
                break;

            case COM_SINT32:
            case COM_UINT32:
                /* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
                TxNewVal = Com_SigType_u32[RxSigBuff_Index];
                break;
                /* FC_VariationPoint_START */
#ifdef COM_FLOAT32SUPP
            case COM_FLOAT32:
                /* Convert the float value into 32 bit stream and then pack the value */
                rba_BswSrv_MemCopy(&TxNewVal,((const float32 *)Com_SigType_u32[RxSigBuff_Index]),4);
                break;
#endif /* #ifdef COM_FLOAT32SUPP */
                /* FC_VariationPoint_END */
            default:
                break;

            }
            /* The signal Endianess is obtained by this macro Com_GetValue(GEN,_ENDIANESS,ConstByteValue_u8)
             * The value of ConstByteValue_u8 must be loaded with TxSigConstPtr->General */
#ifdef COM_TXSIG_FLOAT64SUPP
            if(Type == COM_FLOAT64)
            {
                float64 TxNewVal_f64;
                TxNewVal_f64 = Com_SigType_f64[RxSigBuff_Index];
                /* Convert the float value into 32 bit stream and then pack the value */
                /* Com_PackFloatSignal(TxSigConstPtr->General.Endianess,TxSigConstPtr->Bit_Pos,
                        TxNewVal_f64, TxIPduConstPtr->BuffPtr); */
                Com_PackFloatSignal(Com_GetValue(GEN,_ENDIANESS,TxSigConstPtr->General),TxSigConstPtr->Bit_Pos,
                        TxNewVal_f64, TxIPduConstPtr->BuffPtr);
            }
            else
    #endif /* #ifdef COM_TXSIG_FLOAT64SUPP */
            {
                /* Com_PackSignal(TxSigConstPtr->General.Endianess,
                        TxSigConstPtr->Bit_Pos, TxSigConstPtr->BitSize,
                        TxNewVal,TxIPduConstPtr->BuffPtr); */
                Com_PackSignal(Com_GetValue(GEN,_ENDIANESS,TxSigConstPtr->General),
                        TxSigConstPtr->Bit_Pos, TxSigConstPtr->BitSize,
                        TxNewVal,TxIPduConstPtr->BuffPtr);
            }

        }
        else
        {
            /* Find the ByteNo_u8 of the IPDU buffer */
            ByteNo_u8 = (PduLengthType)(TxSigConstPtr->Bit_Pos>>3);
            /* UINT8_N signal */
            /* The locks inside the function Com_ByteCopy() are removed.
             * Hence locks are used here
             */
            Com_ByteCopy((TxIPduConstPtr->BuffPtr + ByteNo_u8),&Com_SigType_u8[RxSigBuff_Index],(uint32)TxSigConstPtr->BitSize);
        }
    /* This block performs Transfer property handling for a Gw signal  */
    {
        uint8 TransProp_bool;

        TransProp_bool = COM_FALSE;
        /* To get the signal Transfer property,The value of ConstByteValue_u8 must be loaded with
         * TxSigConstPtr->txSignalFields. */
        /*if (TxSigConstPtr->txSignalFields.TransProp == (uint8)COM_TRIGGERED)*/
        if (Com_GetValue(TXSIG,_TP,TxSigConstPtr->txSignalFields) == (uint8)COM_TRIGGERED)
        {
            TransProp_bool = COM_TRUE;
        }
        #ifdef COM_SigTriggeredOnChange
        /*     else if((TxSigConstPtr->txSignalFields.TransProp == (uint8)COM_TRIGGERED_ON_CHANGE)&&
                (Com_OldValTrigOnChng[TxSigConstPtr->OldValue_Index] != TxNewVal)) */
        else if((Com_GetValue(TXSIG,_TP,TxSigConstPtr->txSignalFields) == (uint8)COM_TRIGGERED_ON_CHANGE)&&
                (Com_OldValTrigOnChng[TxSigConstPtr->OldValue_Index] != TxNewVal))
        {
            TransProp_bool = COM_TRUE;
            Com_OldValTrigOnChng[TxSigConstPtr->OldValue_Index] = TxNewVal;

        }
        #endif
        else
        {
            /* Do Nothing */
        }
        /* If the signal contributed to a transmission; it is flagged @ Ipdu level and sent in Com_MainfunctionRouteSignals */
        if (TransProp_bool == COM_TRUE)
        {
            Com_SetRamValue(TXIPDU,_ISGWTRIGGRD,Com_TxIpduRam_s[TxSigConstPtr->IpduRef].Com_TxFlags, COM_TRUE);
            if(Com_GetValue(TXSIG,_TOENABLED,TxSigConstPtr->txSignalFields)== (uint8)COM_TRUE)
            {
                /* This flag is set to start Timeout monitoring in the next call of Com_MainfunctionRouteSignals */
                Com_SetRamValue(TXIPDU,_ISTOENABLED,Com_TxIpduRam_s[TxSigConstPtr->IpduRef].Com_TxFlags,(uint8)COM_TRUE);
            }
        }
    }

}
#endif /* #ifdef COM_SIGNALGATEWAY */

#if defined COM_SIGNALGROUPGATEWAY && (defined (COM_RX_SIGNALGROUP) && defined (COM_TX_SIGNALGROUP))
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/***************************************************************************************************
 Function name    : Com_PackRxSignalGrpGwBufferData
 Syntax           : void Com_PackRxSignalGrpGwBufferData(Com_RxGrpSigConstPtrType,Com_TxIntGrpSignalIdType)
 Description      : This function is called to
 * 1. Set Update bt if relevant
 * 2. copy the data from the Rx signal buffer and pack into Tx Ipdu buffer
 * 3. Evaluate transfer property of each signal and update the Tx Ipdu flag accordingly
 --------------------------------------------
 Parameter        : Com_RxGrpSigConstPtrType RxSigConstPtr
                  : Com_TxIntGrpSignalIdType l_TxGwDestId
 Return value     : void
 ***************************************************************************************************/
FUNC(void, COM_CODE) Com_PackRxSignalGrpGwBufferData( Com_RxGrpSigConstPtrType RxGrpSigConstPtr,Com_TxIntGrpSignalIdType l_TxGwDestId)
{
    Com_TxGrpSigConstPtrType  TxGrpSigConstPtr; /* Local pointer to hold the address of Tx GroupSignal static configuration */
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(uint8, AUTOMATIC) Type;                 /* Type of the GroupSignal */
    VAR(uint32, AUTOMATIC) TxNewVal;            /* Local variable to store the new value */
    VAR(Com_RxGrpSigBuffIndexType, AUTOMATIC) rxGrpSignalBuffIndex;
#if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY)
    Com_TxSigGrpRamPtrType TxSigGrpRamPtr;      /* Local pointer to hold the status of the SignalGroup */
#endif /* #if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY) */

    TxGrpSigConstPtr = &Com_TxGrpSig[l_TxGwDestId];
#if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY)
    TxSigGrpRamPtr = &Com_TxSignalGrpFlag[TxGrpSigConstPtr->SigGrpRef];
#endif /* #if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY) */

    /*Get the Bit field Byte value*/
    ConstByteValue_u8 = TxGrpSigConstPtr->txGrpSigFields;
    /*  Type = TxGrpSigConstPtr->txGrpSigFields.Type; */
    Type = Com_GetValue(RXGRPSIG,_TYPE,RxGrpSigConstPtr->rxGrpSigFields);
    TxNewVal = 0;
    rxGrpSignalBuffIndex = RxGrpSigConstPtr->RxGrpSigBuff_Index;
    /* Even if the IPDU Group is stopped this API will update the data in the Internal Buffer */
    if(Type != (uint8)COM_UINT8_N)
    {
        SchM_Enter_Com_TxGrpSigBuffer();
        switch(Type)
        {
        case COM_UINT8:
        case COM_SINT8:
            /* Update the Src_Buf with the data i.e typecast the data to uint8*/
            TxNewVal = (uint32)Com_SecondRxGrpSigType_u8[rxGrpSignalBuffIndex];
            Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint8)TxNewVal;
            break;


        case COM_UINT16:
        case COM_SINT16:
            /* Update the Src_Buf with the data i.e typecast the data to uint16*/
            TxNewVal = (uint32)Com_SecondRxGrpSigType_u16[rxGrpSignalBuffIndex];
            Com_TxGrpSigType_u16[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint16)TxNewVal;
            break;


        case COM_BOOLEAN:
            /* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
            TxNewVal = (uint32)Com_SecondRxGrpSigType_u8[rxGrpSignalBuffIndex];
            Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint8)TxNewVal;
            break;

        case COM_UINT32:
        case COM_SINT32:
            /* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
            TxNewVal = Com_SecondRxGrpSigType_u32[rxGrpSignalBuffIndex];
            Com_TxGrpSigType_u32[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint32)TxNewVal;
            break;
            /* FC_VariationPoint_START */
#ifdef COM_GRPSIGFLOAT32SUPP
        case COM_FLOAT32:
            /* Convert the float value into 32 bit stream and then pack the value into shadow buffer */
            /* Convert the float value into 32 bit stream and then pack the value */
            rba_BswSrv_MemCopy((&Com_TxGrpSigType_u32[TxGrpSigConstPtr->TxGrpSigBuff_Index]),&Com_SecondRxGrpSigType_u32[rxGrpSignalBuffIndex], 4);
            break;
#endif /* #ifdef COM_GRPSIGFLOAT32SUPP */
#ifdef COM_TXGRPSIG_FLOAT64SUPP
        case COM_FLOAT64:
            /* Pack the float value into float64 shadow buffer */
            Com_TxGrpSigType_f64[TxGrpSigConstPtr->TxGrpSigBuff_Index] = Com_SecondRxGrpSigType_f64[rxGrpSignalBuffIndex];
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
                &Com_SecondRxGrpSigType_u8[rxGrpSignalBuffIndex],(uint32)TxGrpSigConstPtr->BitSize);
        SchM_Exit_Com_TxGrpSigBuffer();

    }

    /* This is to flag the signal group, that a group signal within it was updated */
    /* TxSigGrpRamPtr ->txSigGrpRAMFields.IsGwUpdated = COM_TRUE */
    Com_SetRamValue(TXSIGGRP,_ISGWUPDTD,TxSigGrpRamPtr ->txSigGrpRAMFields,(uint8)COM_TRUE);

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif /* #if defined COM_SIGNALGROUPGATEWAY && (defined (COM_RX_SIGNALGROUP) && defined (COM_TX_SIGNALGROUP)) */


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
* AR40.16.0.0; 1     13.01.2015 BSH4KOR
*   CSCRM00759293	[CUBAS_Com]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00765398	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00719929	[COM 4.0]No immediate Com_IpduSend for EventSignals
*   CSCRM00765014	Com4.0: Fix Errata 4455 --> CSCRM00764822
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00719929	[COM 4.0]No immediate Com_IpduSend for EventSignals
*   CSCRM00765014	Com4.0: Fix Errata 4455 --> CSCRM00764822
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
*   CSCRM00761163	[ComStd][Integrate most current available SysDescrImporter 
*   from EMT]Integration activities for ComStd AR40.16.0.0
* 
* AR40.15.2.0; 1     08.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.15.2.0; 0     04.12.2014 BSH4KOR
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
