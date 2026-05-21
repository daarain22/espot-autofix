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
* $Class_____:H$
* $Name______:Com_Types$
* $Variant___:AR40.18.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef COM_TYPES_H
#define COM_TYPES_H

/**
 * \defgroup COM_TYPES_H
 * This interface provides the public exported types of Com module.\n
 * To use this interface include the header <b>Com_Types.h</b>
 */

/**
 * @ingroup COM_TYPES_H
 * This structure is contains the Transmission Mode information \n
 *
 * typedef struct\n
 * {\n
 *   uint16              TimePeriodFact;     Time Period Factor\n
 *   uint16              TimeOffsetFact;     Time Offset Factor\n
 *   uint16              RepetitionPeriodFact; Repetition Period Factor\n
 *   uint8               NumOfRepetitions;   Number of repetitions\n
 *   uint8               Mode;               Transmission Mode\n
 * }Com_TransModeInfo;
 */
typedef struct
{
    uint16              TimePeriodFact;
    uint16              TimeOffsetFact;
    uint16              RepetitionPeriodFact;
    uint8               NumOfRepetitions;
    /* FC_VariationPoint_START */
#ifdef COM_MIXEDPHASESHIFT
    uint8               Mode:7;               /*Transmission Mode*/
    uint8               MixedPhaseShift:1;    /* If Mode is MIXED , then this bit will indicate whether Phase Shift
                                                is enabled on event*/
#else
    /* FC_VariationPoint_END */
    uint8               Mode;
    /* FC_VariationPoint_START */
#endif /* #ifdef COM_MIXEDPHASESHIFT */
    /* FC_VariationPoint_END */
}Com_TransModeInfo;


typedef struct
{
    unsigned int isEventTrig:1;            /* Flag to tell if the call to Com_SendIpdu is from Event/ Proc function */
    unsigned int isModeChangd:1;        /* Flag to tell if Mode change has happened for the Ipdu */
    unsigned int sigTransProp:1;        /* Flag to tell if signal transfer property is triggered/pending */
    unsigned int isTimeoutReq:1;        /* Flag to tell if Timeout monitoring is required */
    unsigned int isTriggerIpduSend:1;     /* Flag to tell if call is from Com_TriggerIpduSend API */
    unsigned int isGwIpduSend:1;     /* Flag to tell if call is from Com_TriggerIpduSend API */

}Com_SendIpduInfo;
/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the current TxMode State.\n
 *
 * typedef P2CONST( Com_TransModeInfo, AUTOMATIC, COM_APPL_CONST)  Com_TMConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST( Com_TransModeInfo, AUTOMATIC, COM_APPL_CONST)  Com_TMConstPtrType;

/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Tx Signals \n
 *
 * typedef struct\n
 * {\n
 *   #ifdef COM_TxInvalid\n
 *      uint32                  DataInvalid_Val;    DataInvalid Value\n
 *   #endif\n
 *      uint32                  Init_Val;           Initial Value\n
 *
 *   #ifdef COM_TxSigUpdateBit\n
 *      Com_BitpositionType     Update_Bit_Pos;     Update Bit Position of the signal\n
 *   #endif\n
 *      Com_BitpositionType     Bit_Pos;            Bit Position of the signal\n
 *      Com_BitsizeType         BitSize;            BitSize of the signal if Signal Type is != uint8_N\n
 *                                                   Len of the Signal if Signal Type is == uint8_N\n
 *   #ifdef COM_TxFilters\n
 *      Com_FilterType          Filter_Index;       Index to the Filter Array depending on Filter Algorithm\n
 *   #endif\n
 *
 *   #ifdef COM_SigTriggeredOnChange\n
 *      Com_OldValType          OldValue_Index;     Index to old value of the signal\n
 *   #endif\n
 *
 *      Com_IpduIdType          IpduRef;            Ipdu Refernce Id\n
 *      uint8                   General;            Type/Endianess of the signal\n
 *      uint8                   txSignalFields;     Transfer Property/FilterAlgorithm of the signal\n
 *
 * }Com_TxSigType;
 */
typedef struct
{
#ifdef COM_TxInvalid
    uint32                  DataInvalid_Val;
#endif /* #if Com_TxInvalid */
    uint32                  Init_Val;

#ifdef COM_TxSigUpdateBit
    Com_BitpositionType     Update_Bit_Pos;
#endif

    Com_BitpositionType     Bit_Pos;

    Com_BitsizeType         BitSize;

#ifdef COM_TxFilters
    /* Filter */
    Com_FilterType          Filter_Index;
#endif

#ifdef COM_SigTriggeredOnChange
    Com_OldValType          OldValue_Index;
#endif

    Com_IpduIdType          IpduRef;
/*
typedef struct
{
    uint8 Type:4;        DataType
    uint8 Endianess:1;   Endianess
    uint8 Not_Used:3;
}Com_GeneralType;
*/
    uint8         General;
/*
typedef struct
{
    uint8 TransProp : 2;          Transfer Property of signal
    uint8 FilterAlgorithm : 4;    Filter Algorithm of signal
    uint8 DataInvalidType : 1;    DataInvalid Action
    uint8 TimeOutEnabled: 1;      Check If time out is configured
}Com_TxSigPropType;
*/
    uint8          txSignalFields;

}Com_TxSigType;
/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx signal static configuration.\n
 *
 * typedef P2CONST( Com_TxSigType, AUTOMATIC, COM_APPL_CONST)  Com_TxSigConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST (Com_TxSigType, AUTOMATIC, COM_APPL_CONST) Com_TxSigConstPtrType;


/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Rx Signals \n
 *
 * typedef struct\n
 * {\n
 *   #ifdef COM_RxSignalNotify\n
 *      P2FUNC(void, COM_APPL_CODE, Notification_Cbk)(void);    Notification Signal part\n
 *   #endif\n
 *   #ifdef COM_RxSigInvalidNotify\n
 *      P2FUNC(void, COM_APPL_CODE, Sig_DataInvalid_Indication_Cbk)(void);    Invalid Notification\n
 *   #endif\n
 *   #ifdef COM_RxSigInvalid\n
 *      uint32                  DataInvalid_Val;    DataInvalid Value\n
 *   #endif\n
 *      uint32                  Init_Val;           Initial Value\n
 *
 *   #ifdef COM_RxSigUpdateBit\n
 *      Com_BitpositionType     Update_Bit_Pos;     Update Bit Position of the signal\n
 *   #endif\n
 *       Com_BitpositionType     Bit_Pos;            Bit Position of the signal\n
 *       Com_SigBuffIndexType    SigBuff_Index;      Index to signal buffer\n
 *       Com_BitsizeType         BitSize;            BitSize of the signal if Signal Type is != uint8_N\n
 *                                                  Len of the Signal if Signal Type is == uint8_N\n

 *
 *   #ifdef COM_RxFilters\n
 *      Com_FilterType          Filter_Index;       Index to the Filter Array depending on Filter Algorithm\n
 *   #endif\n
 *      Com_IpduIdType          IpduRef;            Ipdu Refernce Id\n
 *      uint8                   General;            Type/Endianess of the signal\n
 *      uint8                   rxSignalFields;     Transfer Property/DataTimeoutAction/DataInvalidAction/FilterAlgorithm of the signal\n
 *
 * }Com_RxSigType;
 */
typedef struct
{
#ifdef COM_RxSignalNotify
    /* Notification Signal part */
    P2FUNC(void, COM_APPL_CODE, Notification_Cbk)(void);
#endif
#ifdef COM_RxSigInvalidNotify
    P2FUNC(void, COM_APPL_CODE, Sig_DataInvalid_Indication_Cbk)(void);
#endif /* #ifdef COM_RxSigInvalidNotify */
#ifdef COM_RxSigInvalid
    uint32                  DataInvalid_Val;
#endif /* #ifdef COM_RxSigInvalid */
    uint32                  Init_Val;
#ifdef COM_RxSigUpdateBit
    Com_BitpositionType     Update_Bit_Pos;
#endif
    Com_BitpositionType     Bit_Pos;
    Com_SigBuffIndexType    SigBuff_Index;
    Com_BitsizeType         BitSize;
#ifdef COM_RxFilters
    /* Filter */
    Com_FilterType          Filter_Index;
#endif

    Com_IpduIdType          IpduRef;
/*
typedef struct
{
    uint8 Type:4;        DataType
    uint8 Endianess:1;   Endianess
    uint8 Not_Used:3;
}Com_GeneralType;
*/
    uint8         General;
/*
typedef struct
{
    uint8 DataInvalidType:2;    Data Invalid Action
    uint8 FilterAlgorithm:4;    Filter Algorithm
    uint8 DataTimeoutType:1;    DataTimeout Action
    uint8 IsGwSignal:1;            is gateway signal
}Com_RxSigPropType;
*/
    uint8  rxSignalFields;

}Com_RxSigType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Rx signal static configuration.\n
 *
 * typedef P2CONST( Com_RxSigType, AUTOMATIC, COM_APPL_CONST)  Com_RxSigConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST (Com_RxSigType, AUTOMATIC, COM_APPL_CONST) Com_RxSigConstPtrType;



/* Structure for Tx Signal Group  */
#ifdef COM_TX_SIGNALGROUP
/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Tx Signal Groups \n
 *
 * typedef struct\n
 * {\n
 *   #ifdef COM_TxSigGrpUpdateBit\n
 *      Com_BitpositionType     Update_Bit_Pos;         Update Bit Position of the signal group\n
 *   #endif\n
 *      Com_IpduIdType          IpduRef;                Ipdu Refernce Id\n
 *      Com_TxIntGrpSignalIdType    FirstGrpSig_Index;  Index to First Group Signal in the Signal group\n
 *      Com_NoOfTxGrpSignalType     No_Of_GrpSig;           No Of Group Signals present in the Signal group\n
 *      uint8                   txSignalGrpFields;      Properties of Tx Signal Group\n
 * }Com_TxSigGrpType;
 */
typedef struct
{
#ifdef COM_TxSigGrpUpdateBit
    Com_BitpositionType     Update_Bit_Pos;
#endif
    Com_IpduIdType              IpduRef;
    Com_TxIntGrpSignalIdType    FirstGrpSig_Index;
    Com_NoOfTxGrpSignalType     No_Of_GrpSig;
/*
typedef struct
{
    uint8 TransProp:2;          Transfer Property of a SignalGroup
    uint8 Endianess:1;          Endianess of the Signal group
    uint8 TimeOutEnabled: 1;    time out is confifured
    uint8 FilterEvalReq:1;      Filter Evaluation required
    uint8 Not_Used:3;
}Com_TxSigGrpPropType;
*/
    uint8     txSignalGrpFields;

}Com_TxSigGrpType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx signal group static configuration.\n
 *
 * typedef P2CONST( Com_TxSigGrpType, AUTOMATIC, COM_APPL_CONST)  Com_TxSigGrpConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST (Com_TxSigGrpType, AUTOMATIC, COM_APPL_CONST) Com_TxSigGrpConstPtrType;
#endif



#ifdef COM_RX_SIGNALGROUP

/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Rx Signal Groups \n
 *
 * typedef struct\n
 * {\n
 *   #ifdef COM_RxSignalGrpNotify\n
 *      P2FUNC(void, COM_APPL_CODE, Notification_Cbk)(void);    Notification Signal part\n
 *   #endif\n
 *   #ifdef COM_RxSigGrpInvalidNotify\n
 *      P2FUNC(void, COM_APPL_CODE, DataInvalid_Indication_Cbk)(void);    Invalid Notification\n
 *   #endif\n
 *    #ifdef COM_RxSigGrpUpdateBit\n
 *      Com_BitpositionType         Update_Bit_Pos;         Update Bit Position of the signal group\n
 *   #endif\n
 *      Com_IpduIdType              IpduRef;                Ipdu Refernce Id\n
 *      Com_RxIntGrpSignalIdType    FirstGrpSig_Index;      Index to First Group Signal in the Signal group\n
 *      Com_NoOfRxGrpSignalType     No_Of_GrpSig;           No Of Group Signals present in the Signal group\n
 *      uint8                       rxSignalGrpFields;      Properties of Signal Group\n
 * }Com_RxSigGrpType;
 */
typedef struct
{
#ifdef COM_RxSignalGrpNotify
    /* Notification Signal part */
     P2FUNC(void, COM_APPL_CODE, Notification_Cbk)(void);
#endif
#ifdef COM_RxSigGrpInvalidNotify
    P2FUNC(void, COM_APPL_CODE, DataInvalid_Indication_Cbk)(void);
#endif /* #ifdef COM_RxSigGrpInvalidNotify */

#ifdef COM_RxSigGrpUpdateBit
    Com_BitpositionType         Update_Bit_Pos;
#endif
    Com_IpduIdType              IpduRef;

    Com_RxIntGrpSignalIdType    FirstGrpSig_Index;

    Com_NoOfRxGrpSignalType     No_Of_GrpSig;
#ifdef COM_SIGNALGROUPGATEWAY
    uint16   numOfGwSrcGrpSignals;
#endif /* COM_SIGNALGROUPGATEWAY */
    /* Last byte in the IPdu to which the signal group spans till */
    PduLengthType lastByte_u8;
/*
typedef struct
{
    uint8 DataInvalidType:2;     DataInvalid Action
    uint8 DataTimeoutType:1;     DataTimeout Action
    uint8 Not_Used:5;
}Com_RxSigGrpPropertyType;
*/
    uint8                       rxSignalGrpFields;

}Com_RxSigGrpType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Rx signal group static configuration.\n
 *
 * typedef P2CONST( Com_RxSigGrpType, AUTOMATIC, COM_APPL_CONST)  Com_RxSigGrpConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST (Com_RxSigGrpType, AUTOMATIC, COM_APPL_CONST) Com_RxSigGrpConstPtrType;
#endif


#ifdef COM_TX_SIGNALGROUP

/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Tx Group Signals \n
 *
 * typedef struct\n
 * {\n
 *   #ifdef COM_TxGrpSigInvalid\n
 *      uint32                  DataInvalid_Val;    DataInvalid Value\n
 *   #endif\n
 *      uint32                  Init_Val;           Initial Value\n
 *      Com_BitpositionType     Bit_Pos;            Bit Position of the signal\n
 *      Com_TxGrpSigBuffIndexType   TxGrpSigBuff_Index;   Group Signal Buffer Index\n
 *      Com_TxIntSignalGroupIdType  SigGrpRef;      Signal Group Id
 *      Com_BitsizeType         BitSize;            BitSize of the signal\n
 *
 *   #ifdef COM_TxFilters\n
 *      Com_FilterType          Filter_Index;       Index to the Filter Array depending on Filter Algorithm\n
 *      uint8                   Filter_Algo;        Filter Algorithm of the Group Signal
 *   #endif\n
 *
 *   #ifdef COM_SigGrpTriggeredOnChange\n
 *      Com_OldValType          OldValue_Index;     Index to old value of the signal\n
 *   #endif\n
 *
 *      uint8                   txGrpSigFields;     Type/Endianess/FilterAlgorithm of the signal\n
 *
 * }Com_TxGrpSigType;
 */

typedef struct
{

#ifdef COM_TxGrpSigInvalid
    uint32                      DataInvalid_Val;
#endif /* #ifdef COM_RxSigGrpInvalid */
    uint32                      Init_Val;
    Com_BitpositionType         Bit_Pos;
    Com_TxGrpSigBuffIndexType   TxGrpSigBuff_Index;

    Com_TxIntSignalGroupIdType  SigGrpRef;

    Com_BitsizeType             BitSize;
#ifdef COM_TxFilters
    /* Filter */
    Com_FilterType          Filter_Index;
    uint8                   Filter_Algo;
#endif

#ifdef COM_SigGrpTriggeredOnChange
    Com_OldValType          OldValue_Index;
#endif
/*
typedef struct
{
    uint8 Type:4;           DataType
    uint8 Endianess:1;      Endianess of Grp signal
    uint8 TransProp : 1;    Flag to store if the group signal contributes to the evaluation of transfer property signal group
    uint8 GrpSigInvalid:1;  Indicates if the group signal has configured invalid value
    uint8 Not_Used:1;
}Com_TxGrpSigPropertyType;
*/
    uint8    txGrpSigFields;

}Com_TxGrpSigType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx group signal static configuration.\n
 *
 * typedef P2CONST( Com_TxGrpSigType, AUTOMATIC, COM_APPL_CONST)  Com_TxGrpSigConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST (Com_TxGrpSigType, AUTOMATIC, COM_APPL_CONST) Com_TxGrpSigConstPtrType;
#endif

#ifdef COM_RX_SIGNALGROUP
/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Rx Group Signals \n
 *
 * typedef struct\n
 * {\n
 *   #ifdef COM_RxSigGrpInvalid\n
 *      uint32                  DataInvalid_Val;    DataInvalid Value\n
 *   #endif\n
 *      uint32                  Init_Val;           Initial Value\n
 *      Com_BitpositionType     Bit_Pos;            Bit Position of the signal\n
 *      Com_RxGrpSigBuffIndexType   RxGrpSigBuff_Index;   Group Signal Buffer Index\n
 *      Com_RxIntSignalGroupIdType  SigGrpRef;      Signal Group Id
 *      Com_BitsizeType         BitSize;            BitSize of the signal\n

 *      uint8                   rxGrpSigFields;     Type/Endianess of the group signal\n
 *
 * }Com_RxGrpSigType;
 */
typedef struct
{
#ifdef COM_RxSigGrpInvalid
    uint32                      DataInvalid_Val;
#endif /* #ifdef COM_RxSigGrpInvalid */
    uint32                      Init_Val;
    Com_BitpositionType         Bit_Pos;
    Com_RxGrpSigBuffIndexType    RxGrpSigBuff_Index;

    Com_RxIntSignalGroupIdType  SigGrpRef;

    Com_BitsizeType             BitSize;
/*
typedef struct
{
    uint8 Type:4;               DataType
    uint8 Endianess:1;          Endianess of grp signal
    uint8 GrpSigInvalid:1;      Has group signal configured invalid value
    uint8 Not_Used:2;
}Com_RxGrpSigPropertyType;
*/
    uint8     rxGrpSigFields;

}Com_RxGrpSigType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Rx group signal static configuration.\n
 *
 * typedef P2CONST( Com_RxGrpSigType, AUTOMATIC, COM_APPL_CONST)  Com_RxGrpSigConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST (Com_RxGrpSigType, AUTOMATIC, COM_APPL_CONST) Com_RxGrpSigConstPtrType;
#endif

/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Tx IPDU \n
 *
 * typedef struct\n
 * {\n
 *      P2VAR(uint8, TYPEDEF, COM_APPL_DATA) BuffPtr;  Pointer to the Ipdu Buffer\n
 *      P2CONST(Com_TransModeInfo, TYPEDEF,COM_APPL_CONST) Com_TMConstPtr;  Pointer to Transfer mode information\n
 *   #ifdef COM_TxIPduCallOuts\n
 *      P2FUNC(boolean, COM_APPL_CODE, CallOut)(PduIdType, P2VAR(uint8, TYPEDEF, COM_APPL_DATA)); Ipdu Callout Function\n
 *   #endif\n
 *   #ifdef COM_TxIPduNotification\n
 *      P2FUNC(void, COM_APPL_CODE, Notification_Cbk)(void); Notification callback function for IPDU\n
 *   #endif\n
 *   #ifdef COM_ERRORNOTIFICATION \n
 *      P2FUNC(void, COM_APPL_CODE, NotificationError_Cbk)(void); Error Notification part\n
 *   #endif\n
 *   #ifdef COM_TxIPduTimeOutNotify\n
 *      P2FUNC(void, COM_APPL_CODE, TimeOutNotification_Cbk)(void); Timeout Notification part\n
 *   #endif\n
 *   #ifdef COM_TXDOUBLEBUFFER
 *      P2VAR(uint8, TYPEDEF, COM_APPL_DATA) LocalBuffPtr;      Pointer to the Local Ipdu Buffer\N
 *   #endif\n
 *      uint16                  Size;               Size in Bits\n
 *   #ifdef COM_TxIPduTimeOut\n
 *      uint16                  Timeout_Fact;       Support Tx IPDU Timeout \n
 *   #endif\n
 *      uint16                  Min_Delay_Time_Fact;        MinDelay Time factor\n
 *      uint16                  No_Of_Sig_Ref;      No Of Signals present in the IPDU\n
 *   #ifdef COM_TX_SIGNALGROUP\n
 *      uint16                  No_Of_SigGrp_Ref;   No of Signal Groups present in the IPDU\n
 *   #endif\n
 *       PduIdType               PdurId;             Lower Layer ID\n
 *       Com_TxIntSignalIdType   TxSigId_Index;        Index to First Signal within this Ipdu\n
 *   #ifdef COM_TX_SIGNALGROUP\n
 *      Com_TxIntSignalGroupIdType  FirstTxSigGrp_Index;   Index to First Signal Group within this Ipdu\n
 *   #endif\n
 *      uint8                   txIPduFields;       Transmission Type\n
 *      uint8                   PaddingByte;        Padding Byte\n
 *
 * }Com_TxIpduInfo;
 */
typedef struct
{
    P2VAR(uint8, TYPEDEF, COM_APPL_DATA) BuffPtr;

    P2CONST(Com_TransModeInfo, TYPEDEF,COM_APPL_CONST) Com_TMConstPtr;
#ifdef COM_TxIPduCallOuts
    /*Ipdu Callout Function*/
    P2FUNC(boolean, COM_APPL_CODE, CallOut)(PduIdType, P2VAR(uint8, TYPEDEF, COM_APPL_DATA));
#endif
#ifdef COM_TxIPduNotification
        /*
         * Notification callback function for IPDU. This function is generated through code generator.
         * Individual signal and signal group notifications functions are called from within this function.
         */
        P2FUNC(void, COM_APPL_CODE, Notification_Cbk)(void);
#endif /* #ifdef COM_TxIPduNotification */

#ifdef COM_ERRORNOTIFICATION
    /* Error Notification part*/
    P2FUNC(void, COM_APPL_CODE, NotificationError_Cbk)(void);
#endif

#ifdef COM_TxIPduTimeOutNotify
    /* Timeout Notification part*/
    P2FUNC(void, COM_APPL_CODE, TimeOutNotification_Cbk)(void);
#endif


#ifdef COM_TXDOUBLEBUFFER
    P2VAR(uint8, TYPEDEF, COM_APPL_DATA) LocalBuffPtr;
#endif

    PduLengthType                  Size;

#ifdef COM_TxIPduTimeOut
    uint16                  Timeout_Fact;
#endif /* #ifdef COM_TxIPduTimeOut */

    uint16                  Min_Delay_Time_Fact;

    uint16                  No_Of_Sig_Ref;
#ifdef COM_TX_SIGNALGROUP
    uint16                  No_Of_SigGrp_Ref;
#endif
    PduIdType               PdurId;
    Com_TxIntSignalIdType   TxSigId_Index;
#ifdef COM_TX_SIGNALGROUP
    Com_TxIntSignalGroupIdType  FirstTxSigGrp_Index;
#endif
/*
typedef struct
{
    uint16 Signal_Processing:1;          DEFERRED/IMMEDIATE
    uint16 TMSCalclation:2;              Transmission mode status
                                        COM_MODE_VALID          If both the modes are configured
                                        COM_TRUEMODE_VALID      If TRUE mode is configured
                                        COM_FALSEMODE_VALID     If FALSE mode is configured
                                        COM_MODE_INVALID        If both the modes are not configured
    uint16 NoneModeTimeOut:1;            Deadline monitering for the IPdu for TX mode none
    uint16 ClearUpdBit:2 ;               Status of where to clear update bit
    uint16 FilterEvalReq:1               Filter evaluation required
    uint16 IsDynPdu:1;                   Is Ipdu of Dynamic type
    uint16 IsGwDestPdu:1;                  If the Ipdu has Gw destination signal
    uint16 IsCalloutFrmTrigTrans:1        Tells if the callout is from Com_triggerTransmit
    uint16 IsLargeDataPdu:1             Tells if the Pdu is of Large data TP pdu
    uint16 isCancelTransmitSupported:1  Tells if the Pdu supports CancelTransmit
    uint16 Not_Used:5;                   Unused bits
}Com_TxIpduFlagType;
*/

    uint16                    txIPduFields;
    uint8                   PaddingByte;

}Com_TxIpduInfo;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx IPDU static configuration.\n
 *
 * typedef P2CONST( Com_TxIpduInfo, AUTOMATIC, COM_APPL_CONST)  Com_TxIpduConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST(Com_TxIpduInfo, AUTOMATIC, COM_APPL_CONST) Com_TxIpduConstPtrType;



/* Time out information structure for signals/signal groups with update-bit */
#if (defined(COM_RxSigUpdateTimeout) || defined(COM_RxSigGrpUpdateTimeout))
/**
 * @ingroup COM_TYPES_H
 * This structure contains the Time out information for signals\n
 *
 * typedef struct\n
 * {\n
 *   #ifdef COM_RxUpdateTimeoutNotify\n
 *      P2FUNC(void, COM_APPL_CODE, TimeOutNotification_Cbk)(void); Notification function for timeout\n
 *   #endif\n
 *      uint16          First_Timeout;    First timeout value\n
 *      uint16          Timeout;          Ttimeout value\n
 *      uint16          SigId;            Signal Id\n
 * }Com_SignalTimeoutInfo;
 */
typedef struct
{
    /* Error Notification part*/
#ifdef COM_RxUpdateTimeoutNotify
    P2FUNC(void, COM_APPL_CODE, TimeOutNotification_Cbk)(void);
#endif /* #ifdef COM_RxUpdateTimeoutNotify */
    uint16          First_Timeout;
    uint16          Timeout;
    uint16          SigId;
}Com_SignalTimeoutInfo;

/**
 * @ingroup COM_TYPES_H
 * This structure contains the Time out information for signals/signal groups with update-bit\n
 *
 * typedef struct\n
 * {\n
 *      P2CONST(Com_SignalTimeoutInfo, TYPEDEF, COM_APPL_CONST) TimeoutInfo_Ref;    Reference to timeout information structure for all signals/signal groups, with update-bit\n
 *      P2VAR(uint16,TYPEDEF, COM_APPL_DATA) TimeoutTicks_p;    Pointer to timer array\n
 *      uint8           numWithUpdateBit;       Number of signals/signal groups with update-bit, with enabled deadline monitoring\n
 * }Com_UpdatebitTimeoutInfo;
 */
typedef struct
{
    /* Reference to timeout information structure for all signals/signal groups, with update-bit */
    P2CONST(Com_SignalTimeoutInfo, TYPEDEF, COM_APPL_CONST) TimeoutInfo_Ref;
    P2VAR(uint16,TYPEDEF, COM_APPL_DATA) TimeoutTicks_p;
    uint8           numWithUpdateBit;
}Com_UpdatebitTimeoutInfo;

#endif /* #if (defined(COM_RxSigUpdateTimeout) || defined(COM_RxSigGrpUpdateTimeout)) */




/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for Rx IPDU \n
 *
 * typedef struct\n
 * {\n
 *      P2VAR(uint8, TYPEDEF, COM_APPL_DATA) BuffPtr;  Pointer to the Ipdu Buffer\n
 *   #ifdef  COM_RxSigUpdateTimeout\n
 *      P2CONST(Com_UpdatebitTimeoutInfo, TYPEDEF, COM_APPL_CONST) SignalTimeout_Ref;   Pointer to timeout information structure for signals with update-bits, within the IPdu\n
 *   #endif\n
 *   #ifdef  COM_RxSigGrpUpdateTimeout\n
 *      P2CONST(Com_UpdatebitTimeoutInfo, TYPEDEF, COM_APPL_CONST) SignalGrpTimeout_Ref;    Pointer to timeout information structure for signal groups with update-bits, within the IPdu\n
 *   #endif
 *   #ifdef COM_RxIPduCallOuts\n
 *      P2FUNC(boolean, COM_APPL_CODE, CallOut)(PduIdType, P2CONST(uint8, TYPEDEF, COM_APPL_CONST)); Ipdu Callout Function\n
 *   #endif\n
 *   #ifdef COM_RxIPduTimeoutNotify\n
 *      P2FUNC(void, COM_APPL_CODE, TimeOutNotification_Cbk)(void); Timeout Notification part\n
 *   #endif\n
 *   #ifdef COM_RxIPduNotification\n
 *      P2FUNC(void, COM_APPL_CODE, Notification_Cbk)(void); Notification callback function for IPDU\n
 *   #endif\n
 *      uint16                  Size;               Size in Bits\n
 *   #ifdef COM_RxIPduTimeout\n
 *      uint16                  FirstTimeout_Factor; First time out value after IPDU group start\n
 *      uint16                  Timeout_Fact;       Support Rx IPDU Timeout \n
 *   #endif\n
 *      uint16                  No_Of_Sig_Ref;      No Of Signals present in the IPDU\n
 *   #ifdef COM_RX_SIGNALGROUP\n
 *      uint16                  No_Of_SigGrp_Ref;   No of Signal Groups present in the IPDU\n
 *   #endif\n
 *      Com_RxIntSignalIdType   RxSigId_Index;        Index to First Signal within this Ipdu\n
 *    #ifdef COM_RX_SIGNALGROUP\n
 *      Com_RxIntSignalGroupIdType  FirstRxSigGrp_Index;        Index to First Signal Group within this Ipdu\n
 *    #endif\n
 *      uint8        rxIPduFields;   Transmission Type\n
 * }Com_RxIpduInfo;
 */
typedef struct
{
    P2VAR(uint8, TYPEDEF, COM_APPL_DATA) BuffPtr;
#ifdef  COM_RxSigUpdateTimeout
    P2CONST(Com_UpdatebitTimeoutInfo, TYPEDEF, COM_APPL_CONST) SignalTimeout_Ref;
#endif /* #ifdef  COM_RxSigUpdateTimeout */
#ifdef  COM_RxSigGrpUpdateTimeout
    P2CONST(Com_UpdatebitTimeoutInfo, TYPEDEF, COM_APPL_CONST) SignalGrpTimeout_Ref;
#endif /* #ifdef  COM_RxSigGrpUpdateTimeout */


#ifdef COM_RxIPduCallOuts
    P2FUNC(boolean, COM_APPL_CODE, CallOut)(PduIdType, P2CONST(uint8, TYPEDEF, COM_APPL_CONST));
#endif

#ifdef COM_RxIPduTimeoutNotify
    /* Timeout Notification part*/
    P2FUNC(void, COM_APPL_CODE, TimeOutNotification_Cbk)(void);
#endif
#ifdef COM_RxIPduNotification
        /*
         * Notification callback function for IPDU. This function is generated through code generator.
         * .
         */
        P2FUNC(void, COM_APPL_CODE, RxNotification_Cbk)(void);
#endif /* #ifdef COM_RxIPduNotification */

    PduLengthType                  Size;
#ifdef COM_RxIPduTimeout
    uint16                  FirstTimeout_Factor;
    uint16                  Timeout_Fact;
#endif /* #ifdef COM_RxIPduTimeout */
    uint16                  No_Of_Sig_Ref;      /*No Of Signals present in the IPDU*/
#ifdef COM_RX_SIGNALGROUP
    uint16                  No_Of_SigGrp_Ref;   /*No of Signal Groups present in the IPDU*/
#endif
    Com_RxIntSignalIdType   RxSigId_Index;        /*Index to First Signal within this Ipdu*/
#ifdef COM_RX_SIGNALGROUP
    Com_RxIntSignalGroupIdType  FirstRxSigGrp_Index;        /*Index to First Signal Group within this Ipdu*/
#endif
#ifdef COM_SIGNALGATEWAY
    uint16     numOfGwSrcSignals;
#endif /* #ifdef COM_SIGNALGATEWAY  */
#ifdef COM_SIGNALGROUPGATEWAY
    uint16   numOfGwSrcSignalGrps;
#endif /* #ifdef COM_SIGNALGROUPGATEWAY*/

/*
typedef struct
{
    uint8 Signal_Processing:1;              Signal Processing of each signal within the IPDU
    uint8 Notify_Cbk:1;                     If any of the Signal within the Ipdu has
                                            Notification cbk configured
    uint8   copyForDeferredProcessing:1;    Is Pdu Deferred processing
    uint8 IsDynPdu:1                           Is dynamic Ipdu
    uint8 Not_Used:4;                       Not used Bit field

}Com_RxIpduFlagType;
*/
    uint8        rxIPduFields;   /*Transmission Type*/

}Com_RxIpduInfo;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Rx IPDU static configuration.\n
 *
 * typedef P2CONST( Com_RxIpduInfo, AUTOMATIC, COM_APPL_CONST)  Com_RxIpduConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST(Com_RxIpduInfo, AUTOMATIC, COM_APPL_CONST) Com_RxIpduConstPtrType;



/**
 * @ingroup COM_TYPES_H
 * This structure contains the information for IPDU Group \n
 *
 * typedef struct\n
 * {\n
 *      uint16      FirstIpdu_Index;     First ipdu index in the group \n
 *      uint16      NoOfPdus;            No. of ipdus in a particular group\n
 * }Com_IpduGrpInfo;
 */
typedef struct
{
    uint16 FirstIpdu_Index;
    uint16 NoOfPdus;

}Com_IpduGrpInfo;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the IPDU Group static configuration.\n
 *
 * typedef P2CONST( Com_IpduGrpInfo, AUTOMATIC, COM_APPL_CONST)  Com_IPduGrpConstPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2CONST(Com_IpduGrpInfo, AUTOMATIC, COM_APPL_CONST) Com_IPduGrpConstPtrType;

/**
 * @ingroup COM_TYPES_H
 * This structure contains the Tx signal flags \n
 *
 * typedef struct\n
 * {\n
 *      uint8   txSigRAMFields; \n
 * }Com_TxSignalFlagType;
 */
typedef struct
{
    uint8 txSigRAMFields;

}Com_TxSignalFlagType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx Signal dynamic configuration.\n
 *
 * typedef P2CONST( Com_TxSignalFlagType, AUTOMATIC, COM_APPL_CONST)  Com_TxSigRamPtrType;\n
 */
typedef P2VAR( Com_TxSignalFlagType, AUTOMATIC, COM_APPL_DATA)  Com_TxSigRamPtrType;

#ifdef COM_TX_SIGNALGROUP
/**
 * @ingroup COM_TYPES_H
 * This structure contains the Tx group signal flags \n
 *
 * typedef struct\n
 * {\n
 *      uint8   txGrpSigRAMFields; \n
 * }Com_TxGrpSignalFlagType;
 */
typedef struct
{
    uint8 txGrpSigRAMFields;

}Com_TxGrpSignalFlagType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx Group Signal dynamic configuration.\n
 *
 * typedef P2CONST( Com_TxGrpSignalFlagType, AUTOMATIC, COM_APPL_CONST)  Com_TxGrpSigRamPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2VAR( Com_TxGrpSignalFlagType, AUTOMATIC, COM_APPL_DATA)  Com_TxGrpSigRamPtrType;

#endif


/**
 * @ingroup COM_TYPES_H
 * This structure contains the Rx signal flags \n
 *
 * typedef struct\n
 * {\n
 *      uint8   rxSigRAMFields;     Flag used to check if there was any Data Timeout for the signal\n
 * }Com_RxSignalFlagType;
 */
typedef struct
{
    uint8 rxSigRAMFields;

}Com_RxSignalFlagType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Rx Signal dynamic configuration.\n
 *
 * typedef P2CONST( Com_RxSignalFlagType, AUTOMATIC, COM_APPL_CONST)  Com_RxSigRamPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2VAR( Com_RxSignalFlagType, AUTOMATIC, COM_APPL_DATA)  Com_RxSigRamPtrType;




#ifdef COM_RX_SIGNALGROUP
/**
 * @ingroup COM_TYPES_H
 * This structure contains the Rx signal group flags \n
 *
 * typedef struct\n
 * {\n
 *      uint8   rxSigGrpRAMFields; \n
 * }Com_RxSignalGrpFlagType;
 */
typedef struct
{
    uint8 rxSigGrpRAMFields;

}Com_RxSignalGrpFlagType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Rx Signal Group dynamic configuration.\n
 *
 * typedef P2CONST( Com_RxSignalGrpFlagType, AUTOMATIC, COM_APPL_CONST)  Com_RxSigGrpRamPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2VAR( Com_RxSignalGrpFlagType, AUTOMATIC, COM_APPL_DATA)  Com_RxSigGrpRamPtrType;
#endif


#ifdef COM_TX_SIGNALGROUP
#if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY)
/**
 * @ingroup COM_TYPES_H
 * This structure contains the Tx signal group flags \n
 *
 * typedef struct\n
 * {\n
 *      uint8   txSigGrpRAMFields; \n
 * }Com_TxSignalGrpFlagType;
 */
typedef struct
{
    uint8 txSigGrpRAMFields;

}Com_TxSignalGrpFlagType;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx Signal Group dynamic configuration.\n
 *
 * typedef P2CONST( Com_TxSignalGrpFlagType, AUTOMATIC, COM_APPL_CONST)  Com_TxSigGrpRamPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2VAR( Com_TxSignalGrpFlagType, AUTOMATIC, COM_APPL_DATA)  Com_TxSigGrpRamPtrType;
#endif /* #if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY) */
#endif

/**
 * @ingroup COM_TYPES_H
 * This is the Tx IPDU RAM structure \n
 *
 * typedef struct\n
 * {\n
 *      Com_TMConstPtrType  CurrentTxModePtr;       Current Tx Mode state of the Tx IPDU\n
 *   #ifdef COM_TP_IPDUTYPE \n
 *      PduLengthType       TxTPIPduLength; \n      Current Transmission TP Length\n
*    #endif  #ifdef COM_TP_IPDUTYPE \n
 *      uint16              Com_MinDelayTick;       Minimum Delay Tick for the Tx IPDU\n
 *      uint16              Com_TMSTrueCounter_u8;  Variable for keeping track of how many signals have TMS state as TRUE\n
 *      uint16              Com_Tick_Tx;            Tick for the Tx IPDU\n
 *      uint16              Com_n_Tick_Tx;          For Mixed Mode this Tick is used if N>0\n
 *   #ifdef COM_TxIPduTimeOut\n
 *      uint16              Com_TickTxTimeout;      Tick for the Tx Confirmation\n
 *   #endif\n
 *      uint8               Com_n;                  For Number of Repetition, this has to be updated only if
 *                                                  there is a request from RTE (i.e ComSendSignal, Com_SendSignalGroup)\n
 *      uint8               Com_TransMode;          Variable which holds the LatestTransmissionMode and TxModeState of each signal\n
 *      uint8               Com_TxFlags;            Variable to hold the Tx flags\n
 * }Com_TxIpduRamData;
 */
typedef struct
{
    Com_TMConstPtrType CurrentTxModePtr;
#ifdef COM_TP_IPDUTYPE
    PduLengthType       TxTPIPduLength;
#endif /* #ifdef COM_TP_IPDUTYPE */
    uint16              Com_MinDelayTick;
    uint16              Com_Tick_Tx;
    uint16              Com_TMSTrueCounter_u8;
    uint16              Com_n_Tick_Tx;
#ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT
    uint16                 Com_DynLength;
#endif
#ifdef COM_TxIPduTimeOut
    uint16              Com_TickTxTimeout;
#endif /* #ifdef COM_TxIPduTimeOut */
    uint16              Com_TxFlags;
    uint8               Com_n;
    uint8                Com_TransMode;


}Com_TxIpduRamData;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Tx IPDU dynamic configuration.\n
 *
 * typedef P2CONST( Com_TxIpduRamData, AUTOMATIC, COM_APPL_CONST)  Com_TxIpduRamPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2VAR( Com_TxIpduRamData, AUTOMATIC, COM_APPL_DATA)  Com_TxIpduRamPtrType;

/*END:  RAM structure for TX IPDU */

/**
 * @ingroup COM_TYPES_H
 * This is the Rx IPDU RAM structure \n
 *
 * typedef struct\n
 * {\n
 *      PduLengthType   RxIPduLength;
 *  #ifdef COM_TP_IPDUTYPE \n
 *      PduLengthType   RxTPIPduLength; \n  Current Reception Tp Length\n
 *  #endif #ifdef COM_TP_IPDUTYPE\n
 *   #ifdef COM_RxIPduTimeout\n
 *      uint16              RxTicks_u16;      Counter for timeout\n
 *   #endif\n
 *      uint8               RxFlags;            Variable to hold the Tx flags
 * }Com_RxIpduRamData;
 */
typedef struct
{
    PduLengthType   RxIPduLength;
#ifdef COM_TP_IPDUTYPE
    PduLengthType   RxTPIPduLength;
#endif /* #ifdef COM_TP_IPDUTYPE */
#ifdef COM_RxIPduTimeout
    uint16          RxTicks_u16;
#endif /* #ifdef COM_RxIPduTimeout */
    uint8  RxFlags;

}Com_RxIpduRamData;

/**
 * @ingroup COM_TYPES_H
 * This type defines a pointer type that points to the Rx IPDU dynamic configuration.\n
 *
 * typedef P2CONST( Com_RxIpduRamData, AUTOMATIC, COM_APPL_CONST)  Com_RxIpduRamPtrType;\n
 */
/* The Below typedef can be used as local variable only */
typedef P2VAR( Com_RxIpduRamData, AUTOMATIC, COM_APPL_DATA)  Com_RxIpduRamPtrType;

typedef struct
{
    P2VAR(PduIdType, TYPEDEF, COM_APPL_DATA) RxGwQueuePtr;
    VAR(Com_RxGwQueueIndexType, COM_VAR) Com_RxGwQueueWrite_ux;
    VAR(Com_RxGwQueueIndexType, COM_VAR) Com_RxGwQueueRead_ux;
}Com_RxGwQueueRAMType;

/* The Below typedef can be used as local variable only */
typedef P2VAR( Com_RxGwQueueRAMType, AUTOMATIC, COM_APPL_DATA)  Com_RxGwQueuePtrType;

typedef struct
{
    Com_SignalIdType GwMap_DestId;

}Com_GwMapSigConfigType;

/* The Below typedef can be used as local variable only */
typedef P2CONST( Com_GwMapSigConfigType, AUTOMATIC, COM_APPL_CONST)   Com_GwMapSigConfPtrType;

#ifdef COM_TX_SIGNALGROUP
typedef struct
{
    Com_TxIntGrpSignalIdType GwMap_DestGrpSigId;

}Com_GwMapGrpSigConfigType;

/* The Below typedef can be used as local variable only */
typedef P2CONST( Com_GwMapGrpSigConfigType, AUTOMATIC, COM_APPL_CONST)   Com_GwMapGrpSigConfPtrType;

#endif /* #ifdef COM_TX_SIGNALGROUP */

#endif


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 2     15.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.18.0.0; 1     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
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
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
