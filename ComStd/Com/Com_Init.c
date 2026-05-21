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
* $Name______:Com_Init$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"


/* FC_VariationPoint_START */
/* There is an issue with QAC , due to which Error 3406 has to be suppressed. */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
VAR(Com_StatusType,COM_VAR)         Com_Uninit_Flag;
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/* FC_VariationPoint_END */

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/

/***************************************************************************************************
 Function name    : Com_Init
 Syntax           : void Com_Init(const Com_ConfigType* config)
 Description      : Service for initializing COM module
 Parameter        : config -> Pointer to Com module's configuration data
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_Init(P2CONST(Com_ConfigType, AUTOMATIC, COM_APPL_DATA) config)
                                        {

    Com_TxIpduRamPtrType          TxIpduRamPtr; /* Local pointer to hold the address of Tx ipdu status structure */
    Com_RxIpduRamPtrType          RxIPduRamPtr; /* Local pointer to hold the address of Rx ipdu status structure */
    Com_TxIpduConstPtrType        TxIPduConstPtr; /* Local pointer to hold the address of Tx ipdu static configuration */
    Com_RxIpduConstPtrType        RxIPduConstPtr; /* Local pointer to hold the address of Rx ipdu static configuration */
    Com_TxSigConstPtrType         TxSigConstPtr;  /* Local pointer to hold the address of Tx signal static configuration */
    Com_RxSigConstPtrType         RxSigConstPtr;  /* Local pointer to hold the address of Rx signal static configuration */
    VAR(uint16_least, AUTOMATIC)  Ipdu_Size_ui;  /* holds the size of ipdu */
    VAR(uint16_least, AUTOMATIC)  Idx_ui;
    VAR(uint16_least, AUTOMATIC)  Idx_ByteNSig_ui;
    VAR(uint32, AUTOMATIC)        SigNewVal;

#ifdef COM_TX_SIGNALGROUP
    VAR(uint16_least, AUTOMATIC)  Idx_SigGrp_ui;
    VAR(uint16_least, AUTOMATIC)  Idx_GrpSig_ui;
    Com_TxSigGrpConstPtrType      TxSigGrpConstPtr;
    Com_TxGrpSigConstPtrType      TxGrpSigConstPtr;
    VAR(uint32, AUTOMATIC)        TxGrpSig_NewVal;
#endif /* #ifdef COM_TX_SIGNALGROUP */

#if defined (COM_TxSigUpdateBit)|| defined(COM_TxSigGrpUpdateBit)
    VAR(Com_BitpositionType, AUTOMATIC) First_Bit;
    VAR(PduLengthType, AUTOMATIC) ByteNo_u8;
#endif

    VAR(uint8, AUTOMATIC)         First_Byte_u8;
    VAR(uint8, AUTOMATIC)         ConstByteValue_u8;
    VAR(uint8, AUTOMATIC)         Type;
#ifdef COM_SIGNALGATEWAY
    Com_RxSigRamPtrType           RxSigRamPtr;
#endif /* #ifdef COM_SIGNALGATEWAY */
#if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY)
    Com_RxGwQueuePtrType          l_RxGwQueuePtr_struc;
    l_RxGwQueuePtr_struc = &Com_RxGwQueue_S;
#endif /* #if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY) */
    /* Start: Det */
    COM_REPORT_ERROR((config != NULL_PTR), COMServiceId_Init, COM_E_PARAM_POINTER)
    /* End: Det */
    /* FC_VariationPoint_START */
    if(config){}
    /* smo2cob : Needs to be checked if Index_u8 < 2 passes or fails*/
    /* FC_VariationPoint_END */
#if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY)
    l_RxGwQueuePtr_struc->Com_RxGwQueueRead_ux = 0;
    l_RxGwQueuePtr_struc->Com_RxGwQueueWrite_ux = 0;
    l_RxGwQueuePtr_struc->RxGwQueuePtr = Com_RxGwQueue_aux;
#endif /* #if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY) */

    for (Idx_ui=0;Idx_ui < COM_NUM_ARR_IPDUGRPVECT ;Idx_ui++ )
    {
        Com_IpduGrpVector[Idx_ui] = (uint8)0;
        Com_IpduGrpVector_DM[Idx_ui] = (uint8)0;
    }

/* FC_VariationPoint_START */
#if (COM_COMMON_TX_PERIOD == STD_ON)
    /* Reset common IPDU Tx period feature , if active */
    Com_ReducedPeriod_u16 = 0;
#endif /* COM_COMMON_TX_PERIOD */
/* FC_VariationPoint_END */
    /* Start: Reset all Rx Flags */
    RxIPduRamPtr   = &Com_RxIpduRam_s[0];
    RxIPduConstPtr = &Com_RxIpdu[0];
    for(Idx_ui=0 ; Idx_ui < COM_NUM_RX_IPDU;Idx_ui++)
    {
        Com_IpduCounter_s[Idx_ui] = 0;
        Com_IpduCounter_DM[Idx_ui] = 0;
        /*Reset all the Rx Ipdu flags*/
        RxIPduRamPtr ->RxFlags = (uint8)0;
        RxIPduRamPtr ->RxIPduLength = 0;
        /* Here the Ipdu entry is popped out of the queue, The flag is reset to capture the changes in Com_RxIndication */
        Com_SetRamValue(RXIPDU,_GWPDU_TOBEPROCESSED,RxIPduRamPtr->RxFlags,(uint8)COM_FALSE);

        /* AUTOSAR COM shall initialize all signals on receiver side with
        the configured init values */
#ifdef COM_SIGNALGATEWAY
        RxSigRamPtr = &Com_RxSignalFlag[RxIPduConstPtr->RxSigId_Index];
#endif /* #ifdef COM_SIGNALGATEWAY  */
        RxSigConstPtr = &Com_RxSig[RxIPduConstPtr->RxSigId_Index];
        for(Idx_ByteNSig_ui =(uint32)(RxIPduConstPtr->No_Of_Sig_Ref);Idx_ByteNSig_ui !=0;Idx_ByteNSig_ui--)
        {
            /* Get the init value of the signal */
            /* Sign extension to be performed on Init value
             * But when a signed value is assigned to a uint32 variable,it is sign extended by default*/
/* FC_VariationPoint_START */
#ifdef COM_RXSIG_FLOAT64SUPP
                /* Type = RxSigConstPtr->General.Type */
                Type = Com_GetValue(GEN,_TYPE,RxSigConstPtr->General);
                if(Type == COM_FLOAT64)
                {
                    /* For float64 signals, RxSigConstPtr->Init_Val holds index to float array holding init values.*/
                    Com_SigType_f64[RxSigConstPtr->SigBuff_Index] = Com_getfloat64InitValue(RxSigConstPtr->Init_Val);
                }
                else
#endif /* #ifdef COM_RXSIG_FLOAT64SUPP */
                {
                /* FC_VariationPoint_END */
                    Com_UpdateRxSignalBuffer(RxSigConstPtr,RxSigConstPtr->Init_Val);
                /* FC_VariationPoint_START */
                }
                /* FC_VariationPoint_END */

#ifdef COM_RxFilters
#ifdef COM_F_MASKEDNEWDIFFERSOLD

            ConstByteValue_u8 = RxSigConstPtr->rxSignalFields;
            /*     if(RxSigConstPtr->rxSignalFields.FilterAlgorithm == (uint8)COM_MASKED_NEW_DIFFERS_MASKED_OLD) */
            if(Com_GetValue(RXSIG,_FILTRALG,ConstByteValue_u8) == (uint8)COM_MASKED_NEW_DIFFERS_MASKED_OLD)
            {
                Com_F_OldVal[RxSigConstPtr->Filter_Index] = RxSigConstPtr->Init_Val;
            }
#endif
#endif /* #ifdef COM_RxFilters */
#ifdef COM_SIGNALGATEWAY
            Com_SetRamValue(RXSIG,_SIGNALFILLBIT,RxSigRamPtr ->rxSigRAMFields,(uint8)COM_FALSE);
            RxSigRamPtr++;
#endif /* #ifdef COM_SIGNALGATEWAY */
            RxSigConstPtr++;
        }
#if defined (COM_SIGNALGROUPGATEWAY) && defined (COM_RX_SIGNALGROUP)
        {
            VAR(uint16_least, AUTOMATIC) limit_ui;
            limit_ui = (uint32)RxIPduConstPtr->FirstRxSigGrp_Index + (uint32)RxIPduConstPtr->No_Of_SigGrp_Ref;
            for(Idx_ByteNSig_ui = RxIPduConstPtr->FirstRxSigGrp_Index; Idx_ByteNSig_ui < limit_ui; Idx_ByteNSig_ui++)
            {
                Com_SetRamValue(RXSIGGRP,_SIGNALFILLBIT,Com_RxSignalGrpFlag[Idx_ByteNSig_ui].rxSigGrpRAMFields,(uint8)COM_FALSE);
            }
        }
#endif /* #if defined (COM_SIGNALGROUPGATEWAY) && defined (COM_RX_SIGNALGROUP) */

        /* As per this requirement there is no need of updating the Rx Shadowbuffer*/
        RxIPduRamPtr++;
        RxIPduConstPtr++;
    }
    /* End: Reset all Rx Falgs */


    /* START: Reset all IPDU Buffer with the padding Bytes */
    /*Update the bytes with Initial Value*/
    TxIpduRamPtr   = &Com_TxIpduRam_s[0];
    TxIPduConstPtr = &Com_TxIpdu[0];
    for(Idx_ui=0;Idx_ui<COM_NUM_TX_IPDU;Idx_ui++)
    {
        /*Update the IPDU buffer with Padding Bytes/Unused Area default*/
        Ipdu_Size_ui = (uint32)TxIPduConstPtr->Size;
        Com_IpduCounter_s[Idx_ui + COM_NUM_RX_IPDU] = 0;
        /*Reset all the Tx Flags*/
        TxIpduRamPtr ->Com_TxFlags = (uint8)0;
#ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT
        TxIpduRamPtr->Com_DynLength= 0;
#endif
        TxIpduRamPtr->CurrentTxModePtr = TxIPduConstPtr->Com_TMConstPtr;

        for(Idx_ByteNSig_ui=0;Idx_ByteNSig_ui<Ipdu_Size_ui;Idx_ByteNSig_ui++)
        {
            *((TxIPduConstPtr->BuffPtr) + Idx_ByteNSig_ui) = TxIPduConstPtr->PaddingByte;

        }
        /* Start: Reset all Tx Flags */

        /* Update Com_TxModeState[] to NONE */
        /* TxIpduRamPtr->Com_TransMode.TxModeState = COM_TRUE */
        Com_SetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode,(uint8)COM_TRUE);
        /* TxIpduRamPtr->Com_TransMode.LatestTransMode = COM_TXMODE_NONE */
        Com_SetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode,(uint8)COM_TXMODE_NONE);
        /*  TxIpduRamPtr->Com_TxFlags.EvenTriggeredTx = COM_RESET  */
        Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
        /*  TxIpduRamPtr->Com_TxFlags.IsGwTriggerred = COM_FALSE  */
        Com_SetRamValue(TXIPDU,_ISGWTRIGGRD,TxIpduRamPtr->Com_TxFlags,(uint8)COM_FALSE);
        /*  TxIpduRamPtr->Com_TxFlags.GwPduTransmitted= COM_RESET  */
        Com_SetRamValue(TXIPDU,_GWPDUTRANS,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
/* FC_VariationPoint_START */
#ifdef COM_MIXEDPHASESHIFT
        /* TxIpduRamPtr->Com_TransMode.MixedPhaseShift = COM_FALSE */
        Com_SetRamValue(TXIPDU,_MIXEDPHASESHIFT,TxIpduRamPtr->Com_TransMode,(uint8)COM_FALSE); /* Disable MixedPhaseShift by default */
#endif /* #ifdef COM_MIXEDPHASESHIFT */
/* FC_VariationPoint_END */
        /*Reset all other Tx Global variables including Min Delays*/
#ifdef COM_TxIPduTimeOut
        TxIpduRamPtr->Com_TickTxTimeout = 0;
#endif /* #ifdef COM_TxIPduTimeOut */

        TxIpduRamPtr->Com_TMSTrueCounter_u8 = 0;
        TxIpduRamPtr->Com_n = 0;

        TxIpduRamPtr->Com_MinDelayTick = 0; /*Minimum Delay Tick for the Tx IPDU's */

        /* End: Reset all Tx Flags */
        /* AUTOSAR COM shall initialize all signals on sender side with
        the configured init values */
        TxSigConstPtr = &Com_TxSig[TxIPduConstPtr->TxSigId_Index];
        for(Idx_ByteNSig_ui = TxIPduConstPtr->No_Of_Sig_Ref;Idx_ByteNSig_ui !=0;Idx_ByteNSig_ui--)
        {
            ConstByteValue_u8 = TxSigConstPtr->General;
            /* Type = TxSigConstPtr->General.Type */
            Type = Com_GetValue(GEN,_TYPE,ConstByteValue_u8);

            /* Sign extension to be performed on Init value
             * But when a signed value is assigned to a uint32 variable,it is sign extended by default*/
            SigNewVal = TxSigConstPtr->Init_Val;
            if(Type != (uint8)COM_UINT8_N)
            {
            /* FC_VariationPoint_START */
#ifdef COM_TXSIG_FLOAT64SUPP
                if(Type == COM_FLOAT64)
                {
                    /* Convert the float value into 32 bit stream and then pack the value */
                    /* Com_PackFloatSignal(TxSigConstPtr->General.Endianess,TxSigConstPtr->Bit_Pos,
                            Com_getfloat64InitValue(SigNewVal), TxIPduConstPtr->BuffPtr); */
                    Com_PackFloatSignal(Com_GetValue(GEN,_ENDIANESS,ConstByteValue_u8),TxSigConstPtr->Bit_Pos,
                            Com_getfloat64InitValue(SigNewVal), TxIPduConstPtr->BuffPtr);

                }
                else
#endif /*#ifdef COM_TXSIG_FLOAT64SUPP */
                {
                /* FC_VariationPoint_END */
                    /*Pack the signal with Initial Value*/
                    /* Com_PackSignal(TxSigConstPtr->General.Endianess,
                            TxSigConstPtr->Bit_Pos,TxSigConstPtr->BitSize,SigNewVal,TxIPduConstPtr->BuffPtr);*/
                    Com_PackSignal(Com_GetValue(GEN,_ENDIANESS,ConstByteValue_u8),
                            TxSigConstPtr->Bit_Pos,TxSigConstPtr->BitSize,SigNewVal,TxIPduConstPtr->BuffPtr);
                /* FC_VariationPoint_START */
                }
                /* FC_VariationPoint_END */

            }
            else
            {
                First_Byte_u8 = (uint8)(TxSigConstPtr->Bit_Pos>>3u);
                Com_ByteCopyInit((TxIPduConstPtr->BuffPtr + First_Byte_u8),SigNewVal,TxSigConstPtr->BitSize);
            }


            /* The old value of the filter is set to Initial value */


#ifdef COM_TxFilters
#ifdef COM_F_MASKEDNEWDIFFERSOLD

            ConstByteValue_u8 = TxSigConstPtr->txSignalFields;
            /* if(TxSigConstPtr->txSignalFields.FilterAlgorithm == (uint8)COM_MASKED_NEW_DIFFERS_MASKED_OLD) */
            if(Com_GetValue(TXSIG,_FILTRALG,ConstByteValue_u8) == (uint8)COM_MASKED_NEW_DIFFERS_MASKED_OLD)
            {
                Com_F_OldVal[TxSigConstPtr->Filter_Index] = SigNewVal;
            }

#endif
#endif /* #ifdef COM_TxFilters */

#ifdef COM_SigTriggeredOnChange
            ConstByteValue_u8 = TxSigConstPtr->txSignalFields;
            /* if(TxSigConstPtr->txSignalFields.TransProp == (uint8)COM_TRIGGERED_ON_CHANGE) */
            if(Com_GetValue(TXSIG,_TP,ConstByteValue_u8) == (uint8)COM_TRIGGERED_ON_CHANGE)
            {
                    Com_OldValTrigOnChng[TxSigConstPtr->OldValue_Index] = SigNewVal;
            }
#endif

#ifdef COM_TxSigUpdateBit
            /* Only the first byte of txIPduFields is needed */
            ConstByteValue_u8 = (uint8)TxIPduConstPtr->txIPduFields;
            /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit != (uint8)COM_CLRUPDATEBIT_NONE)*/
            if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u8) != (uint16)COM_CLRUPDATEBIT_NONE)
            {

                /* Clear Update bits*/
                /* if(TxSigConstPtr->General.UpdBitConf != COM_FALSE) */
                if(Com_GetValue(GEN,_UPDBITCONF,TxSigConstPtr->General) != COM_FALSE)
                {
                    /*Find the Byte No*/
                    ByteNo_u8 = (PduLengthType)(TxSigConstPtr->Update_Bit_Pos>>3u);
                    /*Find the First bit in that Byte*/
                    First_Bit = (Com_BitpositionType)(ByteNo_u8 * 8);
                    /*Update the Bit in IPDU Buffer*/
                    *(TxIPduConstPtr->BuffPtr + ByteNo_u8) = *(TxIPduConstPtr->BuffPtr + ByteNo_u8)
                                                            & (~(1u<<(TxSigConstPtr->Update_Bit_Pos - First_Bit)));
                }
            }

#endif/*COM_TxSigUpdateBit*/
            TxSigConstPtr++;
        }
#ifdef COM_TX_SIGNALGROUP
        /*Same SigId_Index_ui variable used for signals, is used for signal group part also to reduce local variable*/
        Idx_ByteNSig_ui = (uint32)TxIPduConstPtr->FirstTxSigGrp_Index + (uint32)TxIPduConstPtr->No_Of_SigGrp_Ref;
        TxSigGrpConstPtr = &Com_TxSigGrp[TxIPduConstPtr->FirstTxSigGrp_Index];
        for(Idx_SigGrp_ui=(uint32)TxIPduConstPtr->FirstTxSigGrp_Index; Idx_SigGrp_ui < Idx_ByteNSig_ui;Idx_SigGrp_ui++)
        {
#ifdef COM_SIGNALGROUPGATEWAY
            /* TxSigGrpRamPtr ->txSigGrpRAMFields.IsGwUpdated = COM_FALSE */
            Com_SetRamValue(TXSIGGRP,_ISGWUPDTD,Com_TxSignalGrpFlag[Idx_SigGrp_ui].txSigGrpRAMFields, COM_FALSE);
#endif /* #ifdef COM_SIGNALGROUPGATEWAY */
            TxGrpSigConstPtr= &Com_TxGrpSig[TxSigGrpConstPtr-> FirstGrpSig_Index];
            for(Idx_GrpSig_ui = (uint32)TxSigGrpConstPtr->No_Of_GrpSig;Idx_GrpSig_ui != 0;Idx_GrpSig_ui--)
            {
                /* Shadowbuffer of a signal Group(group signal buffers) on sender-side shall be initialized*/
                /* Sign extension to be performed on Init valu, when a signed value is assigned to a uint32 variable,
                 * it is sign extended by default*/
                TxGrpSig_NewVal = TxGrpSigConstPtr->Init_Val;

                /* Get the value of the ComSignaltype bit field */
                ConstByteValue_u8 = TxGrpSigConstPtr->txGrpSigFields;
                /* Type = TxGrpSigConstPtr->txGrpSigFields.Type */
                Type = Com_GetValue(TXGRPSIG,_TYPE,ConstByteValue_u8);

                if(Type != (uint8)COM_UINT8_N)
                {
                    switch(Type)
                    {
                    case COM_UINT8:
                    case COM_BOOLEAN:
                    case COM_SINT8:Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint8)TxGrpSig_NewVal;
                    break;
                    case COM_UINT16:
                    case COM_SINT16:Com_TxGrpSigType_u16[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = (uint16)TxGrpSig_NewVal;
                    break;
                    case COM_UINT32:
                    /* FC_VariationPoint_START */
                    /* Before packing the signal value, the float signal init value is converted
                     * into Integer value as per IEEE754 format in OAW */
                    case COM_FLOAT32:
                    /* FC_VariationPoint_END */
                    case COM_SINT32:Com_TxGrpSigType_u32[TxGrpSigConstPtr->TxGrpSigBuff_Index]  = TxGrpSig_NewVal;
                    break;
                    /* FC_VariationPoint_START */
#ifdef COM_TXGRPSIG_FLOAT64SUPP
                    case COM_FLOAT64:
                    /* FLOAT64 signal */
                    /* For float64 signals, TxGrpSig_NewVal holds index to float array holding init values.*/
                        Com_TxGrpSigType_f64[TxGrpSigConstPtr->TxGrpSigBuff_Index] = Com_getfloat64InitValue(TxGrpSig_NewVal);
                    break;
#endif /* #ifdef COM_TXGRPSIG_FLOAT64SUPP */
/* FC_VariationPoint_END */
                    default:
                        break;

                    }

                }

                else /* UINT8_N signal */
                {
                    Com_ByteCopyInit(&Com_TxGrpSigType_u8[TxGrpSigConstPtr->TxGrpSigBuff_Index],
                            TxGrpSig_NewVal,(uint32)TxGrpSigConstPtr->BitSize);
                }

                /*COM_230: The old value of the filter is set to Initial value */
#ifdef COM_TxFilters
#ifdef COM_F_MASKEDNEWDIFFERSOLD
                if(TxGrpSigConstPtr->Filter_Algo == (uint8)COM_MASKED_NEW_DIFFERS_MASKED_OLD)

                {
                    Com_F_OldVal[TxGrpSigConstPtr->Filter_Index] = TxGrpSig_NewVal;
                }

#endif
#endif /* #ifdef COM_TxFilters */
#ifdef COM_SigGrpTriggeredOnChange
                /* if(TxGrpSigConstPtr->txGrpSigFields.TransProp != (uint8)COM_FALSE) */
                if(Com_GetValue(TXGRPSIG,_TP,ConstByteValue_u8) != (uint8)COM_FALSE)
                {
                    Com_OldValTrigOnChng[TxGrpSigConstPtr->OldValue_Index] = TxGrpSig_NewVal;
                }
#endif
                TxGrpSigConstPtr++;
            }
#ifdef COM_SigGrpTriggeredOnChange
            /* if(TxSigGrpConstPtr->txSignalGrpFields.TransProp == (uint8)COM_TRIGGERED_ON_CHANGE) */
            if(Com_GetValue(TXSIGGRP,_TP,TxSigGrpConstPtr->txSignalGrpFields) == (uint8)COM_TRIGGERED_ON_CHANGE)
            {
                /* Com_TxSignalGrpFlag[Idx_SigGrp_ui].txSigGrpRAMFields.TrigOnChange = COM_FALSE */
                Com_SetRamValue(TXSIGGRP,_TRIGONCHNG,Com_TxSignalGrpFlag[Idx_SigGrp_ui].txSigGrpRAMFields,(uint8)COM_FALSE);
            }
#endif

            /*Copy the data which is present in Shadow buffer to IPDU buffer*/
            Com_ShadowBuffToIpduBuff((Com_SignalGroupIdType)Idx_SigGrp_ui);

#ifdef COM_TxSigGrpUpdateBit
            /* Only the first byte of txIPduFields is needed */
            ConstByteValue_u8 = (uint8)TxIPduConstPtr->txIPduFields;
            /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit != (uint8)COM_CLRUPDATEBIT_NONE)*/
            if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u8) != (uint16)COM_CLRUPDATEBIT_NONE)
            {

                /* Clear Update bits*/
                /* if(TxSigGrpConstPtr->txSignalGrpFields.UpdBitConf != COM_FALSE) */
                if(Com_GetValue(TXSIGGRP,_UPDBITCONF,TxSigGrpConstPtr->txSignalGrpFields) != COM_FALSE)
                {
                    /*Find the Byte No*/
                    ByteNo_u8 = (PduLengthType)(TxSigGrpConstPtr ->Update_Bit_Pos>>3u);
                    /*Find the First bit in that Byte*/
                    First_Bit = (Com_BitpositionType)(ByteNo_u8 * 8);

                    /*Update the Bit in IPDU Buffer*/
                    *(TxIPduConstPtr->BuffPtr + ByteNo_u8) = *(TxIPduConstPtr->BuffPtr + ByteNo_u8)
                                                            & (~(1u<<(TxSigGrpConstPtr ->Update_Bit_Pos - First_Bit)));
                }
            }
#endif  /*COM_TxSigGrpUpdateBit*/

            TxSigGrpConstPtr++;
        }

#endif  /*COM_TX_SIGNALGROUP*/

        TxIPduConstPtr++;
        TxIpduRamPtr++;

    } /*end of for(Idx_ui=0;Idx_ui<COM_NUM_TX_IPDUS;Idx_ui++)*/

    /* END: Reset all IPDU Buffer with the padding Bytes */



    /* Reset the UNINIT flag */
    Com_Uninit_Flag = COM_INIT;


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
*   CSCRM00690795	[FrIf] Fr_GeneralTypes limits FlexRay to 256 PDUs so extend to
*    uint16
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
* 
* $
*********************************************************************************************************
</BASDKey>*/
