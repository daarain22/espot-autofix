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
* $Name______:Com_Priv$
* $Variant___:AR40.18.0.2$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef COM_PRIV_H
#define COM_PRIV_H

/**
 * \defgroup COM_PRIV_H    Com_Priv - Private Function of Com.
 * \n
 */

#include "Com_Cfg_SchM.h"
#if (!defined(SCHM_AR_RELEASE_MAJOR_VERSION) || (SCHM_AR_RELEASE_MAJOR_VERSION != COM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SCHM_AR_RELEASE_MINOR_VERSION) || (SCHM_AR_RELEASE_MINOR_VERSION != COM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "Com_Types.h"

#include "rba_BswSrv.h"

#ifdef COM_ARSRVLIB_SUPPORT
#include "Bfx.h"
#endif /* #ifndef COM_ARSRVLIB_SUPPORT */
/**
 * @ingroup COM_PRIV_H
 *
 * Inline function sets TMS data in to be accessesd via CurrentTxModePtr after evaluating TMS mode for the IPdu
 */

static INLINE FUNC(void, COM_CODE) Com_SetCurrentTxModePtr(Com_TxIpduRamPtrType TxIpduRamPtr,Com_TxIpduConstPtrType TxIPduConstPtr, uint16 TMSStatus,uint8 ModeRequested);
static INLINE FUNC(void, COM_CODE) Com_UpdateRxSignalBuffer(Com_RxSigConstPtrType RxSigConstPtr,VAR(uint32, AUTOMATIC) RxNewVal_Sig);
#ifdef COM_RX_SIGNALGROUP
static INLINE FUNC(void, COM_CODE) Com_UpdateRxGroupSignalSecondBuffer(Com_RxGrpSigConstPtrType RxGrpSigConstPtr,VAR(uint32, AUTOMATIC) RxNewVal);
#endif
/**
 * @ingroup COM_PRIV_H
 * Macro to convert bits to Bytes
 *
 */
#define COM_BITS_TO_BYTES(BITS) ((BITS)>>3u)

/**
 * @ingroup COM_PRIV_H
 *
 *  Endianes type: Little endian
 */
#define COM_LITTLEENDIAN    0u
/**
 * @ingroup COM_PRIV_H
 *
 *  Endianes type: Big Endian
 */
#define COM_BIGENDIAN       1u
/**
 * @ingroup COM_PRIV_H
 *
 * Endianes type:  Opaque
 */
#define COM_OPAQUE            0u

#if (CPU_BYTE_ORDER == LOW_BYTE_FIRST)
#define COM_CPU_ENDIANNESS COM_LITTLEENDIAN
#else
#define COM_CPU_ENDIANNESS COM_BIGENDIAN
#endif

/* Start: Internal #defines*/

/* If one of the feature (COM_RxSigInvalid,COM_RxFilters,COM_RxSigUpdateBit) is enabled, then it would be required to
 * to decide whether to copy the new signal value into the signal buffer, based on the various filter conditions and
    SETing and RESETing of the flag SigNotify_Flag for conditional notification.
 * If the above features are disabled, then signal value can be copied into signal buffer, without any check and while calling Signal
    notification, checking the status of SigNotify_Flag is avoided.
 */

/**
 * @ingroup COM_PRIV_H
 *
 * epsilon: Immediate
 */
/*
#define epsilon ((double)0.000000000009)
*/

/**
 * @ingroup COM_PRIV_H
 *
 * Ipdu processing: Immediate
 */
#define COM_IMMEDIATE   0u
/**
 * @ingroup COM_PRIV_H
 *
 * Ipdu processing:  Deffered
 */
#define COM_DEFERRED    1u

/**
 * @ingroup COM_PRIV_H
 *
 * Signal Property: Pending
 */
#define COM_PENDING     0u
/**
 * @ingroup COM_PRIV_H
 *
 *  Signal Property: Triggered
 */
#define COM_TRIGGERED   1u
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Property: Triggered on Change
 */
#define COM_TRIGGERED_ON_CHANGE   2u

/**
 * @ingroup COM_PRIV_H
 *
 * Type of ipdu: Tx
 */
#define COM_SENT        0u
/**
 * @ingroup COM_PRIV_H
 *
 * Type of ipdu: Rx
 */
#define COM_RECEIVE     1u

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status RESET
 */
#define COM_RESET       0u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status SET
 */
#define COM_SET         1u

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status value REPLACE_TO_INIT, for signal group
 * Action taken : The Signal group buffer is filled with init value
 */
#define COM_REPLACE_TO_INIT  2u

/*For Alive Counter and Checksum*/
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status PRESENT
 */
#define COM_PRESENT     0u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status NOTPRESENT
 */
#define COM_NOTPRESENT  1u

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status STOP
 */
#define COM_STOP        0u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status START
 */
#define COM_START       1u

/* Defines are arranged to optimise runtime during checks */
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Tx Ipdu mode status DIRECT
 */
#define COM_TXMODE_DIRECT      0x00
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Tx Ipdu mode status MIXED
 */
#define COM_TXMODE_MIXED       0x01
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Tx Ipdu mode status NONE
 */
#define COM_TXMODE_NONE        0x02
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Tx Ipdu mode status PERIODIC
 */
#define COM_TXMODE_PERIODIC    0x03

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Clear Update bit status - TRANSMIT
 */
#define     COM_CLRUPDATEBIT_TRANSMIT           1u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Clear Update bit status - TRIGGERTRANSMIT
 */
#define     COM_CLRUPDATEBIT_TRIGGERTRANSMIT    2u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Clear Update bit status - CONFIRMATION
 */
#define     COM_CLRUPDATEBIT_CONFIRMATION       3u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Clear Update bit status - NOT SET
 */
#define     COM_CLRUPDATEBIT_NONE               0u

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status - TRUE
 */
#define COM_TRUE        TRUE
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status - FALSE
 */
#define COM_FALSE       FALSE

/**
 * @ingroup COM_PRIV_H
 *
 *  Invalid value actions: None
 */
#define COM_NONE        0u
/**
 * @ingroup COM_PRIV_H
 *
 * Invalid value actions: Replace
 */
#define COM_REPLACE     1u
/**
 * @ingroup COM_PRIV_H
 *
 * Invalid value actions:  Notify
 */
#define COM_NOTIFY      2u

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Flag status - Bit is not used
 */
#define COM_NOT_USED    0u

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Signal filter status TRUE
 */
#define COM_FILTER_TRUE     1u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent Signal filter status FALSE
 */
#define COM_FILTER_FALSE      2u


#define COM_MAXIMUM_GWSYNC_REPITIONS 2

/* START: Signal Type */

/*
 * VERY IMPORTANT : Do not change the following hash defines.
 * These values are used in the code, to optimise the handling.
 * 1. All the odd values are used by signed types
 */
/**
 * @ingroup COM_PRIV_H
 *
 *  Signal Type UINT8
 */
#define COM_UINT8                           0x00
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type SINT8
 */
#define COM_SINT8                           0x01
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type UINT16
 */
#define COM_UINT16                          0x02
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type SINT16
 */
#define COM_SINT16                          0x03
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type UINT32
 */
#define COM_UINT32                          0x04
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type SINT32
 */
#define COM_SINT32                          0x05
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type BOOLEAN
 */
#define COM_BOOLEAN                         0x06

/**
 * @ingroup COM_PRIV_H
 *
 * NOTE : Signal Type COM_UNDEFTYPE, All the signed data types have '1' as LSB.
 * All the signed data types have special operation based on above check, Be care full in Adding a new Data type.
 */
#define COM_UNDEFTYPE                       0x07

/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type UINT8_N
 */
#define COM_UINT8_N                         0x08
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type COM_UINT8_DYN
 */
#define COM_UINT8_DYN                       0x0A
/* FC_VariationPoint_START */
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type COM_FLOAT32
 */
#define COM_FLOAT32                         0x0C

/**
 * @ingroup COM_PRIV_H
 *
 * Signal Type COM_FLOAT32
 */
#define COM_FLOAT64                         0x0E
/* FC_VariationPoint_END */
/* END: Signal Type */

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent DECODESIGNAL_NOT_OK
 */
#define COM_DECODESIGNAL_NOT_OK             1u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent ENCODESIGNAL_NOT_OK
 */
#define COM_ENCODESIGNAL_NOT_OK             2u

/* End: Internal #defines */

/* START: Signal Filter Type */

/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm ALWAYS
 */
#define COM_ALWAYS                          0u  /*If filter is not configured it should be COM_ALWAYS */
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm NEVER
 */
#define COM_NEVER                           1u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm MASKED_NEW_EQUALS_X
 */
#define COM_MASKED_NEW_EQUALS_X             2u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm MASKED_NEW_DIFFERS_X
 */
#define COM_MASKED_NEW_DIFFERS_X            3u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm MASKED_NEW_DIFFERS_MASKED_OLD
 */
#define COM_MASKED_NEW_DIFFERS_MASKED_OLD   4u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm NEW_IS_WITHIN_POS
 */
#define COM_NEW_IS_WITHIN_POS               5u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm NEW_IS_WITHIN_NEG
 */
#define COM_NEW_IS_WITHIN_NEG               6u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm NEW_IS_OUTSIDE_POS
 */
#define COM_NEW_IS_OUTSIDE_POS              7u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm NEW_IS_OUTSIDE_NEG
 */
#define COM_NEW_IS_OUTSIDE_NEG              8u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm ONE_EVERY_N
 */
#define COM_ONE_EVERY_N                     9u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent signal filter algorithm is not configured
 */
#define COM_NOTCONFIGURED                   10u

/* END: Signal Filter Type */

/* START: TMS calculation for IPDU */
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent IPdu has configured mode state TRUE and FALSE
 */
#define COM_MODE_VALID                      0u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent IPdu has configured mode state TRUE
 */
#define COM_TRUEMODE_VALID                  1u
/**
 * @ingroup COM_PRIV_H
 *
 * Macro used in code to represent IPdu has configured mode state FALSE
 */
#define COM_FALSEMODE_VALID                 2u

/* END: TMS calculation for IPDU */
/**
 * @ingroup COM_PRIV_H
 *
 * Masks used in the Code
 */
#define COM_SIGNEXT_MASK                    (uint32)0xFFFFFFFFu     /*Used for Sign Extention*/

/**
 * @ingroup COM_PRIV_H
 *
 * Mask used in the Code to identify the maximum unsigned long index of an array
 */
#define COM_MAX_U32_INDEX                   (uint32)0xFFFFFFFFu

/* END: Masks used in the Code */

/* Access MACROS */



/* Start: DET Checking macro */
#if(COM_CONFIGURATION_USE_DET == STD_ON)
    /**
     * @ingroup COM_PRIV_H
     *
     * Macro For functions with return type as 'void'
     */
    #define COM_REPORT_ERROR(CONDITION, API, ERROR)                                                             \
                                           if((CONDITION))                                                          \
                                           {                                                                      \
                                                Det_ReportError(COM_MODULE_ID, COM_INSTANCE_ID, (API), (ERROR)); \
                                                return;                                                           \
                                           }
      /**
       * @ingroup COM_PRIV_H
       *
       *  Macro For functions with return type as 'Std_ReturnType'
       */
    #define COM_REPORT_ERROR1(CONDITION, API, ERROR)                                                            \
                                           if((CONDITION))                                                          \
                                           {                                                                      \
                                                Det_ReportError(COM_MODULE_ID, COM_INSTANCE_ID, (API), (ERROR)); \
                                                return COM_SERVICE_NOT_AVAILABLE;                                                  \
                                           }

        /**
         * @ingroup COM_PRIV_H
         *
         * Macro For functions with return type as uint32
         */
    #define COM_REPORT_ERROR2(CONDITION, API, ERROR)                                                            \
                                           if((CONDITION))                                                          \
                                           {                                                                      \
                                                Det_ReportError(COM_MODULE_ID, COM_INSTANCE_ID, (API), (ERROR)); \
                                                return 0;                                     \
                                           }
        /**
        * @ingroup COM_PRIV_H
        *
        * Macro For functions with return type as BufReq_ReturnType
        */
    #define COM_REPORT_ERROR3(CONDITION, API, ERROR)                                                            \
                                       if((CONDITION))                                                          \
                                       {                                                                      \
                                           Det_ReportError(COM_MODULE_ID, COM_INSTANCE_ID, (API), (ERROR)); \
                                           return BUFREQ_E_NOT_OK;                                     \
                                       }

#else

    #define COM_REPORT_ERROR(CONDITION, API, ERROR)

    #define COM_REPORT_ERROR1(CONDITION, API, ERROR)

    #define COM_REPORT_ERROR2(CONDITION, API, ERROR)

    #define COM_REPORT_ERROR3(CONDITION, API, ERROR)

#endif
/* End: DET Checking macro */
/* FC_VariationPoint_START */
#if (COM_COMMON_TX_PERIOD == STD_ON)
/**
 * @ingroup COM_PRIV_H
 *
 * Macro to update the Cyclic ticks
 */
#define Com_UpdateComTickTx_TMS(CurrentTxModePtr)   ((Com_ReducedPeriod_u16 == 0)? \
                                ((CurrentTxModePtr) ->TimePeriodFact) : Com_ReducedPeriod_u16)

#else
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * Macro to update the Cyclic ticks
 */

#define Com_UpdateComTickTx_TMS(CurrentTxModePtr)   ((CurrentTxModePtr) ->TimePeriodFact)
/* FC_VariationPoint_START */
#endif /* COM_COMMON_TX_PERIOD */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * Macro to perform sign extension
 */
#define Com_PerformSignExtension(Value,Size)    (Value) | (COM_SIGNEXT_MASK << ((Size) - 1))

/*Macros for Bit-fields for RAM variables to Set the value*/
/* FC_VariationPoint_START */
/*
typedef struct
{
    uint16 PduStatus:1;              Flag gives the old status of the Pdu Activation status
    uint16 TxConfirFlag:1;         Used to check whether Confirmation for the Tx frame has been received or not
    uint16 TickTxTimeout_Flag:1;   Flag which tells whether Timer was started/Stopped
    uint16 MDT_Flag:1;             Flag which tells whether Minimum delay time has not completed
    uint16 EvenTriggeredTx:1;      Flag which stores the information whether IPdu is transmitted in event triggered
                                           call from Com_SendSignal/Com_SendSignalGroup/Com_SendDynSignal/Com_TriggerIpduSend
    uint16 IsGwTriggerred:1;       Flag which stores if there was a Trigger on the Gw Pdu
    uint16 IsTimeOutEnabled:1;     Flag which stores information if the Timeout timer has to be started for Ipdu.
    uint16 GwPduTransmitted:1;     Flag which stores information if the Gw Pdu is event triggered from Com_MainfunctionRouteSignals.
    uint16 isLargeDataPduFlag:1;   Flag which stores information if the Tp Pdu for large data pdu handling.
    uint16 Not_Used:7;             7 bits are not used
}Com_TxFlagType;
*/
/* FC_VariationPoint_END */

/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the PDU activation status of Tx IPdu
 */
/* The below macros transforms to --> Com_TxFlagType.PduStatus = 1 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_PDUSTATUS(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFFFE)) | (uint16)(BitVal))

#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 16-bit variable Data.
 * Argument 1: pointer to a 16-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */

#define Com_SetRamValue_TXIPDU_PDUSTATUS(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),0,(boolean)(BitVal))
#endif

/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the PDU activation status of Tx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_PDUSTATUS(ByteValue)         ((uint16)(ByteValue) & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 16-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXIPDU_PDUSTATUS(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),0)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the status of Tx confirmation of a Tx Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_CONFIR(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFFFD)) | (uint16)((BitVal)<<1))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXIPDU_CONFIR(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),1,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the status of Tx confirmation of a Tx Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_CONFIR(ByteValue)         ((uint16)((ByteValue)>>1) & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXIPDU_CONFIR(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),1)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the Time out status flag for Tx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_TICKTXTO(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFFFB)) | (uint16)((BitVal)<<2))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXIPDU_TICKTXTO(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),2,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Time out status flag for Tx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_TICKTXTO(ByteValue)         ((uint16)((ByteValue) >> 2) & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXIPDU_TICKTXTO(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the MDT flag for Tx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_MDT(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFFF7)) | (uint16)((BitVal)<<3))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXIPDU_MDT(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),3,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the MDT flag for Tx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_MDT(ByteValue)         ((uint16)((ByteValue) >>3)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */

#define Com_GetRamValue_TXIPDU_MDT(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),3)
#endif


 /**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the Tx value of the flag which stores the information whether IPdu is transmitted in event triggered\n
 *  call from Com_SendSignal/Com_SendSignalGroup/Com_SendDynSignal/Com_TriggerIpduSend
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_EVENTTRIG(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFFEF)) | (uint16)((BitVal)<<4))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXIPDU_EVENTTRIG(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),4,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *   This Macro unpacks and returns the Tx value of the flag which stores the information whether IPdu is transmitted in event triggered\n
 *  call from Com_SendSignal/Com_SendSignalGroup/Com_SendDynSignal/Com_TriggerIpduSend
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_EVENTTRIG(ByteValue)         ((uint16)((ByteValue) >>4)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXIPDU_EVENTTRIG(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),4)
#endif

/**
* @ingroup COM_PRIV_H
*
*  This Macro packs the flag value which stores the information whether a Gw IPdu is triggered for event transmission\n
*  The trigger can happen in Com_MainfunctionRouteSignals and Com_SendSignal/Com_SendSignalGroup
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_ISGWTRIGGRD(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFFDF)) | (uint16)((BitVal)<<5))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
* Argument 1: pointer to a 8-bit variable, where a bit should be modified
* Argument 2: position of the bit in the byte
* Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
* */
#define Com_SetRamValue_TXIPDU_ISGWTRIGGRD(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),5,(boolean)(BitVal))
#endif


/**
* @ingroup COM_PRIV_H
*
*   This Macro unpacks and returns the Tx value of the flag which stores the information whether IPdu is transmitted in event triggered\n
*  call by application OR Com_MainFunctionTx()
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_ISGWTRIGGRD(ByteValue)         ((uint16)((ByteValue) >>5)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
* Argument 1    : 8-bit Base variable, where should be read from.
* Argument 2    : bit position from, where the bit shall be read
* Return value    : Returns the bit value
* */
#define Com_GetRamValue_TXIPDU_ISGWTRIGGRD(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),5)
#endif

/**
* @ingroup COM_PRIV_H
*
*  This Macro packs the flag value which stores the information whether a Gw signal which triggered IPdu transmission has configured timeout\n
*  The trigger can happen in Com_MainfunctionRouteSignals and Com_SendSignal/Com_SendSignalGroup
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_ISTOENABLED(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFFBF)) | (uint16)((BitVal)<<6))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
* Argument 1: pointer to a 8-bit variable, where a bit should be modified
* Argument 2: position of the bit in the byte
* Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
* */
#define Com_SetRamValue_TXIPDU_ISTOENABLED(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),6,(boolean)(BitVal))
#endif


/**
* @ingroup COM_PRIV_H
*
*  This Macro unpacks and returns the flag value which stores the information whether a Gw signal which triggered IPdu transmission has configured timeout\n
*  The trigger can happen in Com_MainfunctionRouteSignals and Com_SendSignal/Com_SendSignalGroup
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_ISTOENABLED(ByteValue)         ((uint16)((ByteValue) >>6)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
* Argument 1    : 8-bit Base variable, where should be read from.
* Argument 2    : bit position from, where the bit shall be read
* Return value    : Returns the bit value
* */
#define Com_GetRamValue_TXIPDU_ISTOENABLED(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),6)
#endif


/**
* @ingroup COM_PRIV_H
*
*  This Macro packs the flag value which stores the information whether a Gw signal which triggered IPdu transmission has configured timeout\n
*  The trigger can happen in Com_MainfunctionRouteSignals and Com_SendSignal/Com_SendSignalGroup
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_GWPDUTRANS(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFF7F)) | (uint16)((BitVal)<<7))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
* Argument 1: pointer to a 8-bit variable, where a bit should be modified
* Argument 2: position of the bit in the byte
* Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
* */
#define Com_SetRamValue_TXIPDU_GWPDUTRANS(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),7,(boolean)(BitVal))
#endif


/**
* @ingroup COM_PRIV_H
*
*  This Macro unpacks and returns the flag value which stores the information whether a Gw signal which triggered IPdu transmission has configured timeout\n
*  The trigger can happen in Com_MainfunctionRouteSignals and Com_SendSignal/Com_SendSignalGroup
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_GWPDUTRANS(ByteValue)         ((uint16)((ByteValue) >>7)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
* Argument 1    : 8-bit Base variable, where should be read from.
* Argument 2    : bit position from, where the bit shall be read
* Return value    : Returns the bit value
* */
#define Com_GetRamValue_TXIPDU_GWPDUTRANS(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),7)
#endif

/**
* @ingroup COM_PRIV_H
*
*  This Macro packs the flag value which stores the information whether a Gw signal which triggered IPdu transmission has configured timeout\n
*  The trigger can happen in Com_MainfunctionRouteSignals and Com_SendSignal/Com_SendSignalGroup
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_LARGEDATAINPROG(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint16)0xFEFF)) | (uint16)((BitVal)<<8))
#else
/* Bfx_PutBit_u16u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
* Argument 1: pointer to a 8-bit variable, where a bit should be modified
* Argument 2: position of the bit in the byte
* Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
* */
#define Com_SetRamValue_TXIPDU_LARGEDATAINPROG(ByteValue,BitVal)         Bfx_PutBit_u16u8u8(&(ByteValue),8,(boolean)(BitVal))
#endif


/**
* @ingroup COM_PRIV_H
*
*  This Macro unpacks and returns the flag value which stores the information whether a Gw signal which triggered IPdu transmission has configured timeout\n
*  The trigger can happen in Com_MainfunctionRouteSignals and Com_SendSignal/Com_SendSignalGroup
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_LARGEDATAINPROG(ByteValue)        ((uint16)((ByteValue) >>8)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u16u8_u8 : Gets a bit at the variable Data at a described position BitPn.
* Argument 1    : 8-bit Base variable, where should be read from.
* Argument 2    : bit position from, where the bit shall be read
* Return value  : Returns the bit value
* */
#define Com_GetRamValue_TXIPDU_LARGEDATAINPROG(ByteValue)        Bfx_GetBit_u16u8_u8((ByteValue),8)
#endif


/* FC_VariationPoint_START */
/*
 typedef struct
{
    uint8 PduStatus:1;                Flag gives the old status of the Pdu Activation status
    uint8 Pdu_DMStatus:1;            Flag gives the old status of the Pdu Activation status
    uint8 RxIndicationFlag:1;       Flag used to Indicate that Ipdu was received
    uint8 IsRxGwIpduProcessed:1;       Flag used to Indicate if the Gw Ipdu is processed after its reception
    uint8 rxTPIPduFlag:1;           Flag used to Indicate the reception of TP Rx Ipdu
    uint8 Not_Used:3;               Not used Bit field

}Com_RxFlagType;
 */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the PDU activation status of Rx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXIPDU_PDUSTATUS(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFE)) | (uint8)(BitVal))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXIPDU_PDUSTATUS(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),0,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the PDU activation status of Rx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXIPDU_PDUSTATUS(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_RXIPDU_PDUSTATUS(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),0)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the Dead line monitoring Activation status for RxIPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXIPDU_DMSTATUS(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFD)) | (uint8)((BitVal)<<1))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXIPDU_DMSTATUS(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),1,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns  the Dead line monitoring Activation status for RxIPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXIPDU_DMSTATUS(ByteValue)         ((uint8)((ByteValue) >>1) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_RXIPDU_DMSTATUS(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),1)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the Rx indication status for RxIPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXIPDU_INDICATION(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFB)) | (uint8)((BitVal)<<2))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXIPDU_INDICATION(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),2,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns  the Rx indication status for RxIPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXIPDU_INDICATION(ByteValue)         ((uint8)((ByteValue) >>2)  & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_RXIPDU_INDICATION(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),2)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the processed status for Gw Rx Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXIPDU_GWPDU_TOBEPROCESSED(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xF7)) | (uint8)((BitVal)<<3))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXIPDU_GWPDU_TOBEPROCESSED(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),3,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the processed status for Gw Rx Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXIPDU_GWPDU_TOBEPROCESSED(ByteValue)         ((uint8)((ByteValue) >>3)  & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_RXIPDU_GWPDU_TOBEPROCESSED(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),3)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the processed status for Large data TP Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXIPDU_LARGEDATAINPROG(ByteValue,BitVal)        (ByteValue) = (((ByteValue) & ((uint8)0xEF)) | (uint8)((BitVal)<<4))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXIPDU_LARGEDATAINPROG(ByteValue,BitVal)        Bfx_PutBit_u8u8u8(&(ByteValue),4,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the processed status for Large data TP Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXIPDU_LARGEDATAINPROG(ByteValue)       ((uint8)((ByteValue) >>4)  & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1   : 8-bit Base variable, where should be read from.
 * Argument 2   : bit position from, where the bit shall be read
 * Return value : Returns the bit value
 * */
#define Com_GetRamValue_RXIPDU_LARGEDATAINPROG(ByteValue)       Bfx_GetBit_u8u8_u8((ByteValue),4)
#endif

/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 LatestTransMode:2;    Stores the Latest Transmission Mode of the IPDU
    uint8 TxModeState:2;        Stores the Transmission mode State i.e TRUE/FALSE
    uint8 MixedPhaseShift:1;    MixedPhaseShift status.If this is SET, then current mode is MixedPhaseShift
    uint8 Not_Used:3;           Not used Bit field
}Com_TransModeType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs Tx Ipdu Latest mode
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_LATESTMODE(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFC)) | (uint8)(BitVal))
#else
/* Bfx_PutBits_u8u8u8u8 : puts the bits, as per the bit pattern starting from a given position till the size in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bits should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: length of the bits
 * Argument 4: value of bits, bit pattern to be written
 * */
#define Com_SetRamValue_TXIPDU_LATESTMODE(ByteValue,BitVal)         Bfx_PutBits_u8u8u8u8(&(ByteValue),0,2,(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs Tx Ipdu Latest mode
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_LATESTMODE(ByteValue)         ((uint8)((ByteValue)) & (uint8)(0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetRamValue_TXIPDU_LATESTMODE(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,2)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs Tx Ipdu State(current)
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_TXMODESTATE(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xF3)) | (uint8)((BitVal)<<2))
#else
/* Bfx_PutBits_u8u8u8u8 : puts the bits, as per the bit pattern starting from a given position till the size in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bits should be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: length of the bits
 * Argument 4: value of bits, bit pattern to be written
 * */
#define Com_SetRamValue_TXIPDU_TXMODESTATE(ByteValue,BitVal)         Bfx_PutBits_u8u8u8u8(&(ByteValue),2,2,(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs Tx Ipdu Tx mode state(current)
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_TXMODESTATE(ByteValue)         ((uint8)((ByteValue) >>2) & (uint8)(0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetRamValue_TXIPDU_TXMODESTATE(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),2,2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs MIXEDPHASESHIFT status of the tx Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXIPDU_MIXEDPHASESHIFT(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xEF)) | (uint8)((BitVal)<<4))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXIPDU_MIXEDPHASESHIFT(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),4,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs MIXEDPHASESHIFT status of the tx Ipdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_MIXEDPHASESHIFT(ByteValue)         ((uint8)((ByteValue) >> 4) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXIPDU_MIXEDPHASESHIFT(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),4)
#endif


/* FC_VariationPoint_START */

/*
 typedef struct
{
    uint8 TrigOnChange:1;        Flag is set to indicating Signal Group to be transmitted
    uint8 IsGwUpdated:1;        Flag is set to indicating Signal Group to be transmitted
    uint8 Not_Used:7;            Not used Bit field

}Com_TxSignalGrpFlagType;

 */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs Triggered_on_Change status of Tx Signal Group
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXSIGGRP_TRIGONCHNG(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFE)) | (uint8)(BitVal))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXSIGGRP_TRIGONCHNG(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),0,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Triggered_on_Change status of Tx Signal Group
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXSIGGRP_TRIGONCHNG(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXSIGGRP_TRIGONCHNG(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),0)
#endif


#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXSIGGRP_ISGWUPDTD(ByteValue,BitVal)       (ByteValue) = (((ByteValue) & ((uint8)0xFD)) | (uint8)((BitVal)<<1))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXSIGGRP_ISGWUPDTD(ByteValue,BitVal)       Bfx_PutBit_u8u8u8(&(ByteValue),1,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Triggered_on_Change status of Tx Signal Group
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXSIGGRP_ISGWUPDTD(ByteValue)      ((uint8)((ByteValue) >> 1) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1   : 8-bit Base variable, where should be read from.
 * Argument 2   : bit position from, where the bit shall be read
 * Return value : Returns the bit value
 * */
#define Com_GetRamValue_TXSIGGRP_ISGWUPDTD(ByteValue)      Bfx_GetBit_u8u8_u8((ByteValue),1)
#endif

/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 SigGrpNotify_Flag:1;
    uint8 SigGrpFillBit:1
    uint8 Not_Used:7;               Not used Bit field

}Com_RxSignalGrpFlagType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the Notify flag for Rx Signal Groups
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXSIGGRP_SIGNOTIF(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFE)) | (uint8)(BitVal))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXSIGGRP_SIGNOTIF(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),0,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns  the Notify flag for Rx Signal Groups
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXSIGGRP_SIGNOTIF(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_RXSIGGRP_SIGNOTIF(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),0)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the fill bit status for Rx Signal Groups
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXSIGGRP_SIGNALFILLBIT(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFD)) | (uint8)(BitVal<<1))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXSIGGRP_SIGNALFILLBIT(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),1,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns  the fill bit status for Rx Signal Groups
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXSIGGRP_SIGNALFILLBIT(ByteValue)        ((uint8)((ByteValue)>>1) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1   : 8-bit Base variable, where should be read from.
 * Argument 2   : bit position from, where the bit shall be read
 * Return value : Returns the bit value
 * */
#define Com_GetRamValue_RXSIGGRP_SIGNALFILLBIT(ByteValue)        Bfx_GetBit_u8u8_u8((ByteValue),1)
#endif


/*
 typedef struct
{
    uint8 SigTxChangeMode:1;
    uint8 Not_Used:7;               Not used Bit field

}Com_TxGrpSignalFlagType;
 */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro packs the SigTxChangeMode status of a Tx Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXGRPSIG_SIGCHNGMODE(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFE)) | (uint8)(BitVal))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXGRPSIG_SIGCHNGMODE(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),0,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the SigTxChangeMode status  of a Tx Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXGRPSIG_SIGCHNGMODE(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXGRPSIG_SIGCHNGMODE(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),0)
#endif

/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 SigTxChangeMode:1;
    uint8 Not_Used:7;               Not used Bit field

}Com_TxSignalFlagType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the SigTxChangeMode status of a Tx Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_TXSIG_SIGCHNGMODE(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFE)) | (uint8)(BitVal))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_TXSIG_SIGCHNGMODE(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),0,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the SigTxChangeMode status  of a Tx Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXSIG_SIGCHNGMODE(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_TXSIG_SIGCHNGMODE(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),0)
#endif


/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 SigNotify_Flag:1;         Flag used for Conditional notification
    uint8 Sig_FillBit:1;            Flag used to know the status of Signal buffer
                                    COM_TRUE = Signal buffer updated
                                    COM_FALSE = Signal buffer not updated
    uint8 Not_Used:7;               Not used Bit field
}Com_RxSignalFlagType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the Notify flag for Rx Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXSIG_SIGNOTIF(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFE)) | (uint8)(BitVal))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXSIG_SIGNOTIF(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),0,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns  the Notify flag for Rx Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXSIG_SIGNOTIF(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_RXSIG_SIGNOTIF(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),0)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 * This Macro packs the Signal filled status flag for Rx Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_SetRamValue_RXSIG_SIGNALFILLBIT(ByteValue,BitVal)         (ByteValue) = (((ByteValue) & ((uint8)0xFD)) | (uint8)(BitVal<<1))
#else
/* Bfx_PutBit_u8u8u8 : Sets or clears a bit at a given position BitPn in the 8-bit variable Data.
 * Argument 1: pointer to a 8-bit variable, where a bit schould be modified
 * Argument 2: position of the bit in the byte
 * Argument 3: defines the new bit, 0 clears the bit and 1 sets the bit
 * */
#define Com_SetRamValue_RXSIG_SIGNALFILLBIT(ByteValue,BitVal)         Bfx_PutBit_u8u8u8(&(ByteValue),1,(boolean)(BitVal))
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Signal filled status flag for Rx Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_RXSIG_SIGNALFILLBIT(ByteValue)         ((uint8)((ByteValue)>>1) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetRamValue_RXSIG_SIGNALFILLBIT(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),1)
#endif

/* FC_VariationPoint_START */
/* These Set of Macros return the CONST BitField values */

/*
typedef struct
{
    uint16 Signal_Processing:1;  DEFERRED/IMMEDIATE
    uint16 TMSCalclation:2;      Transmission mode status
                                COM_MODE_VALID          If both the modes are configured
                                COM_TRUEMODE_VALID      If TRUE mode is configured
                                COM_FALSEMODE_VALID     If FALSE mode is configured
                                COM_MODE_INVALID        If both the modes are not configured
    uint16 NoneModeTimeOut:1;    Deadline monitering for the IPdu for TX mode none
    uint16 ClearUpdBit:2         Status of where to clear update bit
    uint16 FilterEvalReq:1       Filter evaluation required
    uint16 IsDynPdu:1;           Is Ipdu of Dynamic type
    uint16 IsGwDestPdu:1;          If the Ipdu has Gw destination signal
    uint16 IsCalloutFrmTrigTrans    Tells if the callout is from Com_triggerTransmit
    uint16 Not_Used:6;           Is Ipdu of Dynamic type
}Com_TxIpduFlagType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Signal Processing of the Tx and Rx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_SIGPROC(ByteValue)         ((uint16)(ByteValue) & ((uint16)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXIPDU_SIGPROC(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),0)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns TMS value of the Tx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_TMS(ByteValue)         ((uint16)((ByteValue) >>1) & ((uint16)0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_TXIPDU_TMS(ByteValue)         Bfx_GetBits_u16u8u8_u16((ByteValue),1,2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns None mode Dm status of the Tx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_NONETOSTATUS(ByteValue)         ((uint16)((ByteValue) >>3) & ((uint16)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXIPDU_NONETOSTATUS(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),3)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns ClearUpdateBit status of a Tx IPdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_CLRUPDBIT(ByteValue)         ((uint16)((ByteValue) >>4) & ((uint16)0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_TXIPDU_CLRUPDBIT(ByteValue)         Bfx_GetBits_u16u8u8_u16((ByteValue),4,2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns TMS value of the Tx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_FILTEREVALREQ(ByteValue)         ((uint16)((ByteValue) >>6) & ((uint16)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXIPDU_FILTEREVALREQ(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),6)
#endif


/**
* @ingroup COM_PRIV_H
*
*   This Macro unpacks and returns the Tx value of the flag which stores the information whether IPdu is transmitted in event triggered\n
*  call by application OR Com_MainFunctionTx()
*/
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetRamValue_TXIPDU_ISDYNIPDU(ByteValue)         ((uint16)((ByteValue) >>7)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
* Argument 1    : 8-bit Base variable, where should be read from.
* Argument 2    : bit position from, where the bit shall be read
* Return value    : Returns the bit value
* */
#define Com_GetRamValue_TXIPDU_ISDYNIPDU(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),7)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the information if the Tx IPDU is Gw Pdu (has Gw signals)
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_ISGWPDU(ByteValue)         ((uint16)((ByteValue) >>8)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXIPDU_ISGWPDU(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),8)
#endif
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the information if the Tx IPDU is Gw Pdu (has Gw signals)
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_ISCALLOUTFRMTRIGTRANS(ByteValue)         ((uint16)((ByteValue) >>9)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXIPDU_ISCALLOUTFRMTRIGTRANS(ByteValue)         Bfx_GetBit_u16u8_u8((ByteValue),9)
#endif
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the information if the Tx IPDU is Large data pdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_ISLARGEDATAPDU(ByteValue)        ((uint16)((ByteValue) >>10)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1   : 8-bit Base variable, where should be read from.
 * Argument 2   : bit position from, where the bit shall be read
 * Return value : Returns the bit value
 * */
#define Com_GetValue_TXIPDU_ISLARGEDATAPDU(ByteValue)        Bfx_GetBit_u16u8_u8((ByteValue),10)
#endif
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the information if the Tx IPDU is Large data pdu
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXIPDU_ISCANCELTRANSMITSUPPORTED(ByteValue)        ((uint16)((ByteValue) >>11)  & (uint16)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1   : 8-bit Base variable, where should be read from.
 * Argument 2   : bit position from, where the bit shall be read
 * Return value : Returns the bit value
 * */
#define Com_GetValue_TXIPDU_ISCANCELTRANSMITSUPPORTED(ByteValue)        Bfx_GetBit_u16u8_u8((ByteValue),11)
#endif
/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 Signal_Processing:1;  Signal Processing of each signal within the IPDU
    uint8 Notify_Cbk:1;         If any of the Signal within the Ipdu has Notification cbk configured then this Flag will be SET
     COM_TRUE : It is required to copy the data from the lower layer buffer to IPdu buffer, for later processing
     COM_FALSE : It is not required to copy the data from the lower layer buffer to IPdu buffer, for later processing

    uint8   copyForDeferredProcessing:1;
    uint8 IsDynPdu:1    Flag tells if it is a Dynamic Ipdu
    uint8 Not_Used:4;           Not used Bit field

}Com_RxIpduFlagType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Signal Processing of the Tx and Rx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXIPDU_SIGPROC(ByteValue)         ((uint8)(ByteValue) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXIPDU_SIGPROC(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),0)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Notification Cbk status of the Rx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXIPDU_NOTIFCBK(ByteValue)         ((uint8)((ByteValue) >>1) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXIPDU_NOTIFCBK(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),1)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Copy status for Signal Processing of a Rx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXIPDU_CPY4DEFRD(ByteValue)         ((uint8)((ByteValue) >>2) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXIPDU_CPY4DEFRD(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Copy status for Signal Processing of a Rx IPDU
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXIPDU_ISDYNPDU(ByteValue)         ((uint8)((ByteValue) >>3) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXIPDU_ISDYNPDU(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),3)
#endif

/* FC_VariationPoint_START */
/*
 typedef struct
{
    uint8 DataInvalidType:2;    DataInvalid Action
    uint8 FilterAlgorithm:4;    Filter Algorithm
    uint8 DataTimeoutType:1;    DataTimeout Action
    uint8 IsGwSignal:1;            is gateway signal
}Com_RxSigPropType;
*/
/* FC_VariationPoint_END */

/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Rx Signal Invalid Action
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIG_INVACTION(ByteValue)         (((uint8)(ByteValue)) & ((uint8)0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_RXSIG_INVACTION(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Signal Filter algorithm of a Tx/RX Signal
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIG_FILTRALG(ByteValue)         ((uint8)((ByteValue) >> 2) & (uint8)(0x0F))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_RXSIG_FILTRALG(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),2,4)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Rx Signal or Signal group Timeout Action
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIG_TOACTION(ByteValue)         (((uint8)((ByteValue) >> 6)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXSIG_TOACTION(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),6)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the
 * COM_TRUE = If Rx signal is ComGw Src signal
 * COM_FALSE = If Rx signal is not ComGw Src signal
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIG_ISGWSIG(ByteValue)         (((uint8)((ByteValue) >> 7)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXSIG_ISGWSIG(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),7)
#endif

/* FC_VariationPoint_START */
/*
 typedef struct
{
    uint8 TransProp : 2;          Transfer Property of a Signal/GroupSignal
    uint8 FilterAlgorithm : 4;    Filter Algorithm
    uint8 DataInvalidType : 1;    DataInvalid Action
    uint8 TimeOutEnabled: 1;        COM_TRUE : If time out is confifured
                                  COM_FALSE: If time out is not confifured for the signal

}Com_TxSigPropType;
 */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Transfer property of a Tx Signal
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIG_TP(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_TXSIG_TP(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Signal Filter algorithm of a Tx/RX Signal
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIG_FILTRALG(ByteValue)         ((uint8)((ByteValue) >> 2) & (uint8)(0x0F))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_TXSIG_FILTRALG(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),2,4)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Invalidation status for a Tx Signal
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIG_INVACTION(ByteValue)         ((uint8)((ByteValue) >> 6) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXSIG_INVACTION(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),6)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Tx Signal or Signal group Timeout enable status
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIG_TOENABLED(ByteValue)         (((uint8)((ByteValue) >> 7)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXSIG_TOENABLED(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),7)
#endif



/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 TransProp:2;          Transfer Property of a SignalGroup
    uint8 Endianess:1;          Endianess of the Signal group
    uint8 TimeOutEnabled: 1;      COM_TRUE : If time out is confifured
                                COM_FALSE: If time out is not confifured for the signal group
    uint8 FilterEvalReq:1;        COM_TRUE : If there exist group signal's with filter configured
                                COM_FALSE: If there don't exist group signal's with filter configured
    uint8 UpdBitConf:1            COM_TRUE, Configured, COM_FALSE, Not configured
    uint8 Not_Used:2;
}Com_TxSigGrpPropType;
 */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Transfer property of a Tx Signal Group
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIGGRP_TP(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_TXSIGGRP_TP(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Endianess of a Tx Signal Group
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIGGRP_ENDIANESS(ByteValue)         ((uint8)((ByteValue) >> 2) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXSIGGRP_ENDIANESS(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),2)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Tx Signal group Timeout enable status
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIGGRP_TOENABLED(ByteValue)         (((uint8)((ByteValue) >> 3)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXSIGGRP_TOENABLED(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),3)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Tx Signal group Timeout enable status
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIGGRP_FILTEREVALREQ(ByteValue)         (((uint8)((ByteValue) >> 4)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXSIGGRP_FILTEREVALREQ(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),4)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Tx Signal group Timeout enable status
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXSIGGRP_UPDBITCONF(ByteValue)         (((uint8)((ByteValue) >> 5)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXSIGGRP_UPDBITCONF(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),5)
#endif


/* FC_VariationPoint_START */
/*
 typedef struct
{
    uint8 DataInvalidType:2;    DataInvalid Action
    uint8 DataTimeoutType:1;    DataTimeout Action
    uint8 IsGwSigGrp:1
    uint8 UpdBitConf:1
    uint8 Not_Used:3;

}Com_RxSigGrpPropertyType;
 */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Rx Signal Invalid Action
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIGGRP_INVACTION(ByteValue)         (((uint8)(ByteValue)) & ((uint8)0x03))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_RXSIGGRP_INVACTION(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,2)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Rx Signal group Timeout Action
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIGGRP_TOACTION(ByteValue)         (((uint8)((ByteValue) >> 2)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXSIGGRP_TOACTION(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),2)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Rx Signal group gateway enabled status
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIGGRP_ISGWSIGGRP(ByteValue)       (((uint8)((ByteValue) >> 3)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1   : 8-bit Base variable, where should be read from.
 * Argument 2   : bit position from, where the bit shall be read
 * Return value : Returns the bit value
 * */
#define Com_GetValue_RXSIGGRP_ISGWSIGGRP(ByteValue)       Bfx_GetBit_u8u8_u8((ByteValue),3)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Rx Signal group gateway enabled status
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXSIGGRP_UPDBITCONF(ByteValue)       (((uint8)((ByteValue) >> 4)) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1   : 8-bit Base variable, where should be read from.
 * Argument 2   : bit position from, where the bit shall be read
 * Return value : Returns the bit value
 * */
#define Com_GetValue_RXSIGGRP_UPDBITCONF(ByteValue)       Bfx_GetBit_u8u8_u8((ByteValue),4)
#endif

/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 Type:4;               DataType
    uint8 Endianess:1;          Endianess of the signal
    uint8 UpdBitConf:1;         Update Bit configured
    uint8 Not_Used:2;

}Com_GeneralType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Signal Type of a Tx/RX Signals and Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_GEN_TYPE(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x0F))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_GEN_TYPE(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,4)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Signal Endianess of a Tx/RX Signals and Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_GEN_ENDIANESS(ByteValue)         ((uint8)((ByteValue) >> 4) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_GEN_ENDIANESS(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),4)
#endif

/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Signal Endianess of a Tx/RX Signals and Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_GEN_UPDBITCONF(ByteValue)         ((uint8)((ByteValue) >> 5) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_GEN_UPDBITCONF(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),5)
#endif


/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 Type:4;               DataType
    uint8 Endianess:1;          Endianess of the signal
    uint8 TransProp : 1;        Flag to store if the group signal contributes to the evaluation of
                                transfer property signal group
    uint8 GrpSigInvalid:1;      Indicates if the group signal has configured invalid value
    uint8 Not_Used:1;

}Com_TxGrpSigPropertyType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Signal Type of a Tx/RX Signals and Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXGRPSIG_TYPE(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x0F))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_TXGRPSIG_TYPE(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,4)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns the Signal Endianess of a Tx/RX Signals and Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXGRPSIG_ENDIANESS(ByteValue)         ((uint8)((ByteValue) >> 4) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXGRPSIG_ENDIANESS(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),4)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Tx Group Signal Transfer property
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXGRPSIG_TP(ByteValue)         ((uint8)((ByteValue) >> 5) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXGRPSIG_TP(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),5)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 *  This Macro unpacks and returns Invalidation status for a Tx Group signal
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_TXGRPSIG_INVACTION(ByteValue)         ((uint8)((ByteValue) >> 6) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_TXGRPSIG_INVACTION(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),6)
#endif


/* FC_VariationPoint_START */
/*
typedef struct
{
    uint8 Type:4;               DataType
    uint8 Endianess:1;          Endianess of the signal
    uint8 GrpSigInvalid:1;      Indicates if the group signal has configured invalid value
    uint8 Not_Used:2;
}Com_RxGrpSigPropertyType;
*/
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Signal Type of a Tx/RX Signals and Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXGRPSIG_TYPE(ByteValue)         ((uint8)(ByteValue) & (uint8)(0x0F))
#else
/* Bfx_GetBits_u8u8u8_u8 : Returns a sequence of the variable Data in form of a bitfield.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : Position of the first bit to be read out
 * Argument 3    : Length of the section, which should be read.
 * Return value    : Returns the bit pattern
 * */
#define Com_GetValue_RXGRPSIG_TYPE(ByteValue)         Bfx_GetBits_u8u8u8_u8((ByteValue),0,4)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns the Signal Endianess of a Tx/RX Signals and Group Signals
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXGRPSIG_ENDIANESS(ByteValue)         ((uint8)((ByteValue) >> 4) & (uint8)(0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXGRPSIG_ENDIANESS(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),4)
#endif


/**
 * @ingroup COM_PRIV_H
 *
 * This Macro unpacks and returns Invalidation status for a Tx Group signal
 */
#ifndef COM_ARSRVLIB_SUPPORT
#define Com_GetValue_RXGRPSIG_INVACTION(ByteValue)         ((uint8)((ByteValue) >> 5) & ((uint8)0x01))
#else
/* Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
 * Argument 1    : 8-bit Base variable, where should be read from.
 * Argument 2    : bit position from, where the bit shall be read
 * Return value    : Returns the bit value
 * */
#define Com_GetValue_RXGRPSIG_INVACTION(ByteValue)         Bfx_GetBit_u8u8_u8((ByteValue),5)
#endif

#define Com_SetUpdateBitValue(PduPtr,UpdBitPos,ByteNo_u8)                                                                         \
        /* Bfx_SetBit_u8u8 : Sets a bit at a defined position BitPn.
         * Argument 1    : pointer to the 8-bit variable, to be modified.
         * Argument 2    : position to be set
         * (UpdBitPos - (Com_BitpositionType)(ByteNo_u8 * 8)) =  Get the position of update bit in the byte
         * */                                                                                                            \
        Com_Setbit(((PduPtr)->BuffPtr + ByteNo_u8),((UpdBitPos) - (Com_BitpositionType)(ByteNo_u8 * 8)));                \

#define Com_ClearUpdateBitValue(PduPtr,UpdBitPos,ByteNo_u8)                                                                        \
            /* Bfx_ClrBit_u8u8 : Clears a bit at a defined position BitPn.
             * Argument 1    : pointer to the 8-bit variable, to be modified.
             * Argument 2    : position to be cleared
             * (UpdBitPos - (Com_BitpositionType)(ByteNo_u8 * 8)) ->  Get the position of update bit in the byte
             * */                                                                                                        \
        Com_Clearbit(((PduPtr)->BuffPtr + ByteNo_u8),((UpdBitPos) - (Com_BitpositionType)(ByteNo_u8 * 8)));\

#define Com_GetUpdateBitValue(dataPtr,UpdBitPos,ByteNo)                                                                                \
        /* Bfx_GetBit_u8u8_u8 : Bfx_GetBit_u8u8_u8 : Gets a bit at the variable Data at a described position BitPn.
             * Argument 1    : 8-bit Base variable, where should be read from.
             * ((dataPtr) + (ByteNo)) -> Data pointer pointing to the byte with update bit position
             * Argument 2    : bit position from, where the bit shall be read
             * ((UpdBitPos) - (Com_BitpositionType)((ByteNo) * 8)))-> Get the position of update bit in the byte
             * Return value    : Returns the bit value
             * */                                                                                                            \
        Com_Getbit(*((dataPtr) + (ByteNo)),((UpdBitPos) - (Com_BitpositionType)((ByteNo) * 8))) \

#ifdef COM_ARSRVLIB_SUPPORT
#define Com_Clearbit(ByteValue, Bitpos) Bfx_ClrBit_u8u8(ByteValue,Bitpos)
#else
#define Com_Clearbit(ByteValue, Bitpos) (*ByteValue) = ((uint8)(*ByteValue) & (~((uint8)(1u<<(Bitpos)))))
#endif /* #ifdef COM_ARSRVLIB_SUPPORT */

#ifdef COM_ARSRVLIB_SUPPORT
#define Com_Setbit(ByteValue, Bitpos) Bfx_SetBit_u8u8(ByteValue,Bitpos)
#else
#define Com_Setbit(ByteValue, Bitpos) (*ByteValue) = ((uint8)(*ByteValue) | ((uint8)(1u<<(Bitpos))))
#endif /* #ifdef COM_ARSRVLIB_SUPPORT */

#ifdef COM_ARSRVLIB_SUPPORT
#define Com_Getbit(ByteValue, Bitpos) Bfx_GetBit_u8u8_u8(ByteValue,Bitpos)
#else
#define Com_Getbit(ByteValue, Bitpos) (((ByteValue) & ((uint8)(1u << (Bitpos)))) != 0)
#endif /* #ifdef COM_ARSRVLIB_SUPPORT */

/**
 * @ingroup COM_PRIV_H
 *
 * Macro to concatenate ELEMENTTYPE,PROP with Com_GetValue_ and pass ByteValue
 */
#define Com_GetValue(ELEMENTTYPE,PROP,ByteValue)         Com_GetValue_##ELEMENTTYPE##PROP(ByteValue)
/**
 * @ingroup COM_PRIV_H
 *
 * Macro to concatenate ELEMENTTYPE,PROP with Com_GetRamValue_ and pass ByteValue
 */
#define Com_GetRamValue(ELEMENTTYPE,PROP,ByteValue)         Com_GetRamValue_##ELEMENTTYPE##PROP(ByteValue)
/**
 * @ingroup COM_PRIV_H
 *
 * Macro to concatenate ELEMENTTYPE,PROP with Com_SetRamValue_ and pass ByteValue,Value
 */
#define Com_SetRamValue(ELEMENTTYPE,PROP,ByteValue,Value)         Com_SetRamValue_##ELEMENTTYPE##PROP(ByteValue,Value)

/**
 * @ingroup COM_PRIV_H
 *
 * type define to Com_DirectionType to boolean
 */
typedef boolean Com_DirectionType;

/*To check if the IPdu group is started*/

/* FC_VariationPoint_START */
#ifdef COM_IPDUCONTROL_VIA_CALIBRATION
 /**
  * @ingroup COM_PRIV_H
  *
  * Macro to check if Tx Ipdu is Started /stopped with Calibration support enabled
  */
                                        /* (Com_TxIpduRam_s[IpduId].Com_TxFlags.PduStatus != COM_STOP)  */
#define COM_CheckTxIPduStatus(IpduId) (Com_GetRamValue(TXIPDU,_PDUSTATUS,Com_TxIpduRam_s[(IpduId)].Com_TxFlags) != COM_STOP) && (COM_CheckTxIPduCalibrationVarStatus((PduIdType)(IpduId)) >0)
#else
/* FC_VariationPoint_END */
 /**
  * @ingroup COM_PRIV_H
  *
  * Macro to check if Tx Ipdu is Started /stopped
  */
                                        /* (Com_TxIpduRam_s[IpduId].Com_TxFlags.PduStatus != COM_STOP)  */
#define COM_CheckTxIPduStatus(IpduId) (Com_GetRamValue(TXIPDU,_PDUSTATUS,Com_TxIpduRam_s[(IpduId)].Com_TxFlags) != COM_STOP)
/* FC_VariationPoint_START */
#endif
/* FC_VariationPoint_END */

/* FC_VariationPoint_START */
#ifdef COM_IPDUCONTROL_VIA_CALIBRATION
 /**
  * @ingroup COM_PRIV_H
  *
  * Macro to check if Rx Ipdu is Started /stopped with Calibration support enabled
  */
                                                /* (Com_RxIpduRam_s[IpduId].RxFlags.PduStatus != COM_STOP)  */
#define COM_CheckRxIPduStatus(IpduId)               (Com_GetRamValue(RXIPDU,_PDUSTATUS,Com_RxIpduRam_s[(IpduId)].RxFlags) != COM_STOP) &&  (COM_CheckRxIPduCalibrationVarStatus((PduIdType)(IpduId)) >0)
#else
/* FC_VariationPoint_END */
 /**
  * @ingroup COM_PRIV_H
  *
  * Macro to check if Rx Ipdu is Started /stopped
  */
                                                /* (Com_RxIpduRam_s[IpduId].RxFlags.PduStatus != COM_STOP)  */
#define COM_CheckRxIPduStatus(IpduId)               (Com_GetRamValue(RXIPDU,_PDUSTATUS,Com_RxIpduRam_s[(IpduId)].RxFlags) != COM_STOP)
/* FC_VariationPoint_START */
#endif
/* FC_VariationPoint_END */
 /**
  * @ingroup COM_PRIV_H
  *
  * Macro to check if Rx Ipdu deadline monitoring status is Started /stopped
  */
                                                /* (Com_RxIpduRam_s[IpduId].RxFlags.Pdu_DMStatus != COM_RESET)  */
#define COM_CheckRxIPduDMStatus(IpduId)              Com_GetRamValue(RXIPDU,_DMSTATUS,Com_RxIpduRam_s[(IpduId)].RxFlags) != COM_RESET

/* START: Internal Functions declarations */

 /**
  * @ingroup COM_PRIV_H
  *
  *  Service check if the Calibration variable value is set     \n
  *
  *  @param  IpduId - Id of the Tx Ipdu   \n
  *
  *  @return Boolean : Status value of the calibration variable \n
  */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
 FUNC(uint8, COM_CODE)  COM_CheckRxIPduCalibrationVarStatus(VAR(PduIdType, AUTOMATIC) IpduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
 /**
  * @ingroup COM_PRIV_H
  *
  *  Service check if the Calibration variable value is set     \n
  *
  *  @param  IpduId - Id of the Rx Ipdu   \n
  *
  *  @return Boolean : Status value of the calibration variable \n
  */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
 FUNC(uint8, COM_CODE)  COM_CheckTxIPduCalibrationVarStatus(VAR(PduIdType, AUTOMATIC) IpduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#ifdef COM_TXPDU_TIMEPERIOD_VIA_CALIBRATION

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8, COM_CODE)  COM_getTxIPduCyclePeriod(VAR(PduIdType, AUTOMATIC) IpduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif /* #ifdef COM_TXPDU_TIMEPERIOD_VIA_CALIBRATION */

/* FC_VariationPoint_START */
#ifdef COM_RXPDU_TIMEOUT_VIA_CALIBRATION
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint16, COM_CODE)  Com_GetRxIPduTimeoutCalibration(VAR(PduIdType, AUTOMATIC) IpduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #ifdef COM_RXPDU_TIMEOUT_VIA_CALIBRATION */
/* FC_VariationPoint_END */

 /**
  * @ingroup COM_PRIV_H
  *
  *  Service for copying the bytes from source to destination              \n
  *
  *  @param  dest - Pointer to Destination           \n
  *  @param  src - Pointer to source \n
  *  @param  Length - No.of bytes   \n
  *
  *  @return None \n
  */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ByteCopy(P2VAR(uint8, AUTOMATIC, COM_APPL_DATA) dest, P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) src,
                                    VAR(uint32, AUTOMATIC) Len);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 *  Service for copying the value passed to destination for UINT8_N Signal              \n
 *
 *  @param  dest - Pointer to Destination           \n
 *  @param  Init_Val - initial value \n
 *  @param  Length - No.of bytes   \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ByteCopyInit(P2VAR(uint8, AUTOMATIC, COM_APPL_DATA) dest,VAR(uint32, AUTOMATIC) Init_Val,VAR(uint32, AUTOMATIC) Len);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for packing the signal into Ipdubuffer              \n
 *
 *  @param  Endianess - Little Endian/Big Endian           \n
 *  @param  Bit_Pos -   Position of the signal in the ipdu \n
 *  @param  Bitsize -  Size of the signal   \n
 *  @param  Src_Buf -   Buffer where signal data is available \n
 *  @param  Dest_Buf -  ponter to buffer where the signal data needs to be packed \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_PackSignal(VAR(uint8, AUTOMATIC) Endianess,VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,VAR(Com_BitsizeType, AUTOMATIC) Bitsize,
                                    VAR(uint32, AUTOMATIC) Src_Buf,P2VAR(uint8, AUTOMATIC, COM_APPL_DATA) Dest_Buf);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_START */
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for packing the float64 signal/group signal into Ipdubuffer              \n
 *
 *  @param  Endianess - Little Endian/Big Endian           \n
 *  @param  Bit_Pos -   Position of the signal in the ipdu \n
 *  @param  Src_Buf -   Buffer where signal data is available \n
 *  @param  Dest_Buf -  ponter to buffer where the signal data needs to be packed \n
 *
 *  @return None \n
 */
#if (defined(COM_TXSIG_FLOAT64SUPP) || defined (COM_TXGRPSIG_FLOAT64SUPP))
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_PackFloatSignal(VAR(uint8, AUTOMATIC) Endianess, VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,
                VAR(float64,AUTOMATIC) Src, P2VAR(uint8, AUTOMATIC, COM_APPL_DATA) Dest_Buf);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #if (defined(COM_TXSIG_FLOAT64SUPP) || defined (COM_TXGRPSIG_FLOAT64SUPP)) */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for unpacking the signal from Ipdu Buffer              \n
 *
 *  @param  Endianess - Little Endian/Big Endian           \n
 *  @param  Bit_Pos -   Position of the signal in the ipdu \n
 *  @param  Bitsize -  Size of the signal   \n
 *  @param  Src_Buf -   Buffer where signal data is available \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint32, COM_CODE) Com_UnpackSignal(VAR(uint8, AUTOMATIC) Endianess,VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,
                                    VAR(Com_BitsizeType, AUTOMATIC) Bitsize,P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Src_Buf);

#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_START */
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for unpacking the signal from Ipdu Buffer              \n
 *
 *  @param  Endianess - Little Endian/Big Endian           \n
 *  @param  Bit_Pos -   Position of the signal in the ipdu \n
 *  @param  Src_Buf -   Buffer where signal data is available \n
 *
 *  @return float64 \n
 */
#if defined (COM_RXSIG_FLOAT64SUPP ) || defined(COM_RXGRPSIG_FLOAT64SUPP)
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(float64, COM_CODE) Com_UnPackFloatSignal(VAR(uint8, AUTOMATIC) Endianess, VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,
                P2CONST(uint8,AUTOMATIC,COM_APPL_DATA) Src_Buf);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #if defined (COM_RXSIG_FLOAT64SUPP ) || defined(COM_RXGRPSIG_FLOAT64SUPP) */
/* FC_VariationPoint_END */
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for unpacking a UINT8_N opaque signal from Ipdu Buffer              \n
 *
 *  @param  SignalLength - length of signal           \n
 *  @param  Bit_Pos -   Position of the signal in the ipdu \n
 *  @param  Src_Buf -   Buffer where signal data is available \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint32, COM_CODE) Com_UnpackOpaqueSignal(VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,VAR(Com_BitsizeType, AUTOMATIC) SignalLength,P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Src_Buf);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for Transmitting Tx Ipdu's              \n
 *
 *  @param  ComTxPduId- Id of the Tx ipdu,Timeouts           \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_SendIpdu(VAR(PduIdType, AUTOMATIC) ComTxPduId, VAR(Com_SendIpduInfo, AUTOMATIC) sendIpduFlag_u16);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for Transmission Mode Selector              \n
 *
 *  @param   TxIpduId- Id of the Tx ipdu           \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void,COM_CODE) Com_TxChangeMode(VAR(Com_IpduIdType, AUTOMATIC) TxIpduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#ifdef COM_TxFilters
/**
 * @ingroup COM_PRIV_H
 *
 *  This function evaluates the current TMS of the IPDU, based on the corresponding signal or signal group which is updated.   \n
 *
 *  @param   TxIpduId- Id of the Tx ipdu           \n
 *  @param   SignalId - Id of the signal           \n
 *  @param   TxNewVal - New signal value          \n
 *  @param   IsSignalGroup - boolean to check whether it is an SignalGroup or not        \n
 *
 *  @return  COM_TRUE
 *  @return  COM_FALSE
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(boolean,COM_CODE) Com_SigTxChangeMode(VAR(Com_IpduIdType, AUTOMATIC) TxIpduId,VAR(uint16, AUTOMATIC) SignalId,VAR(uint32, AUTOMATIC) TxNewVal,VAR(boolean, AUTOMATIC) IsSignalGroup);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif

#if (defined(COM_RxSigInvalid) || defined (COM_RxFilters))

/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function for checking invalid values for given signal group             \n
 *
 *  @param   SignalGrpId - Signal Group Id to be validated          \n
 *  @param   RxNewVal         - IPdu buffer pointer          \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(boolean,COM_CODE) Com_ValidateRxSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId,P2VAR(uint32, AUTOMATIC, COM_APPL_DATA) RxNewValPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif

/**
 * @ingroup COM_PRIV_H
 *
 *  Service to stop the ipdu             \n
 *
 *  @param   IpduId - Id of the ipdu         \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_TxIPduStop(VAR(Com_IpduIdType, AUTOMATIC) IpduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#ifdef COM_RX_SIGNALGROUP
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for copying the signal group contents from IPdu buffer to second buffer          \n
 *
 *  @param  ptr - pointer to Rx Signal group structure          \n
 *  @param  Buffer - Address where the data is available          \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
    FUNC(void, COM_CODE) Com_IpduBuffToSecondBuff(P2CONST(Com_RxSigGrpType, AUTOMATIC, COM_APPL_CONST) ptr  ,P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Buffer,VAR(uint8,AUTOMATIC)ValidateSigGrp_b);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

    /**
     * @ingroup COM_PRIV_H
     *
     *  Internal function for checking invalid values for given signal group         \n
     *
     *  @param  SignalGrpId - Signal Group Id to be validated          \n
     *  @param  Src         - IPdu buffer pointer         \n
     *
     *  @return None \n
     */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
    FUNC(uint8,COM_CODE) Com_ValidateRxSignalGroup(VAR(Com_RxIntSignalGroupIdType, AUTOMATIC) SignalGrpId,P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Src);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif
#ifdef COM_TX_SIGNALGROUP
    /**
     * @ingroup COM_PRIV_H
     *
     *  Internal function used for copying the Signal Group data from the shadow buffer to IPDU buffer       \n
     *
     *  @param  SignalGrpId - Id of the SignalGroup       \n
     *
     *  @return None \n
     */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
    FUNC(void, COM_CODE) Com_ShadowBuffToIpduBuff(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGrpId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif

#if (defined(COM_TxFilters) || defined(COM_RxFilters))
    /**
     * @ingroup COM_PRIV_H
     *
     *  Service used for filtering the signal depending on the conditions              \n
     *
     *  @param  Algorithm - Filter type           \n
     *  @param  NewVal  - New value for filtering \n
     *  @param  FilterIndex -  Filter Index \n
     *
     *  @return   COM_TRUE
     *  @return   COM_FALSE
     */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(boolean, COM_CODE) Com_Filter(VAR(uint32, AUTOMATIC) NewVal, VAR(uint8, AUTOMATIC) Algorithm, VAR(Com_FilterType, AUTOMATIC) FilterIndex,
        VAR(uint8,AUTOMATIC) callContext_u8);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif /* #if (defined(COM_TxFilters) || defined(COM_RxFilters)) */

/**
 * @ingroup COM_PRIV_H
 *
 *  Service called by the lower layer after an I-PDU has been received.      \n
 *
 *  @param  ComRxPduId - Id of the Rx ipdu       \n
 *  @param  Buff_Add - Pointer to the buffer where the received data is stored       \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ProcessRxIPdu(VAR(PduIdType, AUTOMATIC) ComRxPduId,P2CONST(PduInfoType, AUTOMATIC, COM_APPL_DATA) PduInfoPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used for clearing the update bits of signals and signal groups in the IPdu      \n
 *
 *  @param  TxIPduConstPtr - Pointer to Tx ipdu static configuration      \n
 *  @param  Buff_Add - Pointer to the buffer where the received data is stored       \n
 *
 *  @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC (void,COM_CODE) Com_ClearUpdateBits( Com_TxIpduConstPtrType TxIPduConstPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* END: Internal Functions declarations */

/**
 * @ingroup COM_PRIV_H
 *
 *  Internal function used updating the Rx signal gw queue      \n
 *
 *  @param  Com_SignalIdType - Value to be updated in the queue      \n
 *
 *  @return Std_ReturnType \n
 */

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(Std_ReturnType, COM_CODE) Com_WriteSigGwReceiveQueue(PduIdType ComRxPduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_PackRxSignalGwBufferData(Com_RxSigConstPtrType RxSigConstPtr,Com_SignalIdType l_TxGwDestId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#if defined COM_SIGNALGROUPGATEWAY && (defined (COM_RX_SIGNALGROUP) && defined (COM_TX_SIGNALGROUP))
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_PackRxSignalGrpGwBufferData(Com_RxGrpSigConstPtrType RxGrpSigConstPtr,Com_TxIntGrpSignalIdType l_TxGwDestId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif /* #if defined COM_SIGNALGROUPGATEWAY && (defined (COM_RX_SIGNALGROUP) && defined (COM_TX_SIGNALGROUP)) */

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ProcessTxConfirmation(VAR(PduIdType, AUTOMATIC) TxPduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"


/********************* START: Configuration Part ********************************/


/*  START:  Global Variables declaration */

/**
 * @ingroup COM_PRIV_H
 *
 * COM module status flag
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_StatusType,COM_VAR)          Com_Uninit_Flag;    /*COM module status flag*/
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Used to copy the data ptr and len of the Ipdu just befor PduR_ComTransmit() is called
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(PduInfoType,COM_VAR)             Com_PduInfo_s[];      /*Used to copy the data ptr and len of the Ipdu just befor PduR_ComTransmit() is called*/
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
#ifdef COM_RX_SIGNALGROUP
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Rx Signal group flags
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_RxSignalGrpFlagType,COM_VAR) Com_RxSignalGrpFlag[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
#endif
#ifdef COM_TX_SIGNALGROUP
#if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY)
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Tx Signal group flags
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_TxSignalGrpFlagType,COM_VAR) Com_TxSignalGrpFlag[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
#endif /* #if defined (COM_SigGrpTriggeredOnChange) || defined (COM_SIGNALGROUPGATEWAY) */
/*extern VAR(Com_GrpSignalFlagType,COM_VAR) Com_GrpSignalFlag[];*/
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Tx  group Signal flags
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_TxGrpSignalFlagType,COM_VAR) Com_TxGrpSignalFlag[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
#endif
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Rx Ipdu Ram flags
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_RxIpduRamData,COM_VAR)    Com_RxIpduRam_s[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Tx Ipdu Ram flags
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_TxIpduRamData,COM_VAR)    Com_TxIpduRam_s[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Tx signal flags
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_TxSignalFlagType,COM_VAR)   Com_TxSignalFlag[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Rx signal flags
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_RxSignalFlagType,COM_VAR)   Com_RxSignalFlag[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Counter for every Ipdu which gives number of Started Ipdu groups, this Ipdu is part of.
 */
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
extern VAR(uint8,COM_VAR)    Com_IpduCounter_s[];
#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Counter for every Ipdu which gives number of Deadline monitoring enbaled Rx Ipdu groups, this Ipdu is part of.
 */
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
extern VAR(uint8,COM_VAR)    Com_IpduCounter_DM[];
#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Details
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_TxSigType,COM_CONST)         Com_TxSig[];           /*Signal Details*/
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Signal Details
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_RxSigType,COM_CONST)         Com_RxSig[];           /*Signal Details*/
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Tx ipdu Details
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_TxIpduInfo,COM_CONST)      Com_TxIpdu[];        /*Tx ipdu Details*/
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Rx ipdu Details
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_RxIpduInfo,COM_CONST)      Com_RxIpdu[];        /*Rx ipdu Details*/
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Ipdu Group details
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_IpduGrpInfo,COM_CONST)     Com_IpduGrp[];          /*Ipdu Group details*/
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
#ifdef COM_TX_SIGNALGROUP
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Tx signal group flags
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_TxSigGrpType,COM_CONST)  Com_TxSigGrp[];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
#endif
#ifdef COM_RX_SIGNALGROUP
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Rx signal group flags
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_RxSigGrpType,COM_CONST)  Com_RxSigGrp[];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
#endif
/* Structure for GroupSignals */
#ifdef COM_TX_SIGNALGROUP
/*extern CONST(Com_GrpSigInfo,COM_CONST)  Com_GrpSig[];*/
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Tx  group signal flags
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_TxGrpSigType,COM_CONST)  Com_TxGrpSig[];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
#endif
#ifdef COM_RX_SIGNALGROUP
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Rx group signal flags
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_RxGrpSigType,COM_CONST)  Com_RxGrpSig[];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
#endif
/**
 * @ingroup COM_PRIV_H
 *
 * Bit mask table of size 33
 */
#define COM_START_SEC_CONST_32
#include "Com_MemMap.h"
extern CONST(uint32 ,COM_CONST) Com_BitMaskTable[];
#define COM_STOP_SEC_CONST_32
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Vector which hold the status of each Ipdugroup
 * bit value - 1 : Ipdu group started
 * bit value - 0 : Ipdu group stopped
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_IpduGroupVector, COM_VAR) Com_IpduGrpVector;
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Vector which hold the Deadline monitoring status of each Ipdugroup
 * bit value - 1 : Ipdu group started
 * bit value - 0 : Ipdu group stopped
 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_IpduGroupVector, COM_VAR) Com_IpduGrpVector_DM;
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Ipdu's placed in the order they occur in Ipdu groups
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_IpduIdType ,COM_CONST) Com_IPduGrp_IpduRef[] ;
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
/**
 * @ingroup COM_PRIV_H
 *
 * Structure which contains Tx mode NONE related values
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_TransModeInfo ,COM_CONST) Com_NONE_TransModeInfo;
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
/*  START:  Global Variables declaration */

#ifdef COM_RxIPduDeferredProcessing
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Buffers which holds a deferred Ipdu
 */
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
extern VAR(uint8,COM_VAR) Com_DeferredBuffer[];
#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
#endif /* COM_RxIPduDeferredProcessing */

/* FC_VariationPoint_START */
#if (COM_COMMON_TX_PERIOD == STD_ON)
/**
 * @ingroup COM_PRIV_H
 *
 * Value of reduced period
 */
#define COM_START_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
extern VAR(uint16,COM_VAR) Com_ReducedPeriod_u16;
#define COM_STOP_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
#endif /* COM_COMMON_TX_PERIOD */
/* FC_VariationPoint_END */

/**
 * @ingroup COM_PRIV_H
 *
 * Gw Rx Ipdu queue
 */
#define COM_START_SEC_VAR_INIT_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(PduIdType,COM_VAR)    Com_RxGwQueue_aux[];
#define COM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Com_MemMap.h"

/**
 * @ingroup COM_PRIV_H
 *
 * Structure for Gw Rx queue
 */
#define COM_START_SEC_VAR_INIT_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_RxGwQueueRAMType, COM_VAR) Com_RxGwQueue_S;
#define COM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Com_MemMap.h"

/**
 * @ingroup COM_PRIV_H
 *
 * Array of Signal gateway signal config structure
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_GwMapSigConfigType ,COM_CONST) Com_GwSigConfig[];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"

#ifdef COM_TX_SIGNALGROUP
/**
 * @ingroup COM_PRIV_H
 *
 * Array of Signal gateway group signal config structure
 */
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_GwMapGrpSigConfigType ,COM_CONST) Com_GwGrpSigConfig[];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"

#endif /* #ifdef COM_TX_SIGNALGROUP */

/*  END:  Global Variables declaration */

/* This INLINE function gives the Transmission mode details of a IPdu.
 * the below values are generated for each IPdu
----------------------------------------------------------------------------------------|
 * Mode                    |    Configuration details                            | Value        |
----------------------------------------------------------------------------------------|
 * COM_MODE_VALID        |    Both the TRUE and FALSE modes are configured.    |    00        |
 * COM_TRUEMODE_VALID    |    Only TRUE mode is configured                    |    01        |
 * COM_FALSEMODE_VALID    |    Only FALSE mode is configured                    |    10        |
 * COM_MODE_INVALID        |    Both the TRUE and FALSE mode are not configured    |    11        |
----------------------------------------------------------------------------------------|
This INLINE function checks the TMS generated values against the requested mode and performs action
|-------------|--------------|----------|--------------------------------------------------------------------------------------------------------|
|ModeRequested|Configured Mode values    |         Description                                           :      Action to be taken                |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    0       |      0        |      0   |  FALSE mode is requested and IPdu TMS is COM_MODE_VALID         : Increment to the false mode data       |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    0       |      0        |      1   |  FALSE mode is requested and IPdu TMS is COM_TRUEMODE_VALID     : Point to NONE mode data                   |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    0       |      1        |      0   |  FALSE mode is requested and IPdu TMS is COM_FALSEMODE_VALID     : Do nothing                                |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    0       |      1        |      1   |  FALSE mode is requested and IPdu TMS is COM_MODE_INVALID     : Do nothing                                |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    1       |      0        |      0   |  TRUE mode is requested and IPdu TMS is COM_MODE_VALID         : Do nothing                             |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    1       |      0        |      1   |  TRUE mode is requested and IPdu TMS is COM_TRUEMODE_VALID     : Do nothing                             |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    1       |      1        |      0   |  TRUE mode is requested and IPdu TMS is COM_FALSEMODE_VALID     : Point to NONE mode data                   |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|
|    1       |      1        |      1   |  TRUE mode is requested and IPdu TMS is COM_MODE_INVALID         : Do nothing                             |
|------------|---------------|----------|--------------------------------------------------------------------------------------------------------|

where 0 in column 1 stands for FALSE mode
and   1 in column 1 stands for TRUE mode
 */

/**
* @ingroup COM_PRIV_H
*
* Inline function sets TMS data in to be accessesd via CurrentTxModePtr after evaluating TMS mode for the IPdu.\n
*
* @param        TxIpduRamPtr - pointer to Txipdu ram data .\n
* @param        TxIPduConstPtr - pointer to Txipdu Rom data .\n
* @param        TMSStatus - pointer to transmission mode.\n
* @param        ModeRequested - mode requested.\n
*
* @return None \n
*/

static INLINE FUNC(void, COM_CODE) Com_SetCurrentTxModePtr(Com_TxIpduRamPtrType TxIpduRamPtr,Com_TxIpduConstPtrType TxIPduConstPtr, uint16 TMSStatus,uint8 ModeRequested)
    {

    /* Get the latest TM pointer */
    TxIpduRamPtr->CurrentTxModePtr = TxIPduConstPtr->Com_TMConstPtr;

    if((ModeRequested) == (uint8)COM_FALSE)
        {
            if((TMSStatus) == COM_TRUEMODE_VALID)
            {
                /*If yes,load NONE mode data */
                TxIpduRamPtr->CurrentTxModePtr = &Com_NONE_TransModeInfo ;
            }
            if((TMSStatus) == COM_MODE_VALID)
            {
                /*Increment to FALSE mode data, if the FALSE mode is configured */
                TxIpduRamPtr->CurrentTxModePtr++;
            }
        }
        else
        {
            if((TMSStatus) == COM_FALSEMODE_VALID)
            {
                TxIpduRamPtr->CurrentTxModePtr = &Com_NONE_TransModeInfo ;
            }
        }
    }

#ifdef COM_RX_SIGNALGROUP
/* This function is called to copy Group signal value into the Group signal Second buffer */
static INLINE FUNC(void, COM_CODE) Com_UpdateRxGroupSignalSecondBuffer(Com_RxGrpSigConstPtrType RxGrpSigConstPtr,VAR(uint32, AUTOMATIC) RxNewVal)
{
    uint8 Type;

    /* Type = RxGrpSigConstPtr->rxGrpSigFields.Type */
    Type = Com_GetValue(RXGRPSIG,_TYPE,RxGrpSigConstPtr->rxGrpSigFields);
    switch(Type >> 1)
    {
    case 0x00:
        /* UINT08 signal */
        Com_SecondRxGrpSigType_u8[RxGrpSigConstPtr->RxGrpSigBuff_Index] = (uint8)RxNewVal;
        break;

    case 0x01:
        /* UINT16 signal */
        Com_SecondRxGrpSigType_u16[RxGrpSigConstPtr->RxGrpSigBuff_Index] = (uint16)RxNewVal;
        break;

    case 0x02:
        /* UINT32 signal */
        /* FC_VariationPoint_START */
    case (COM_FLOAT32 >> 1):
    /* FLOAT32 signal */
    /* FC_VariationPoint_END */
        Com_SecondRxGrpSigType_u32[RxGrpSigConstPtr->RxGrpSigBuff_Index] = RxNewVal;
        break;

    case 0x03:
        /*Boolean Signal*/
        Com_SecondRxGrpSigType_u8[RxGrpSigConstPtr->RxGrpSigBuff_Index] = (uint8)RxNewVal;
        break;

    case 0x04:
        /* UINT8_N signal */
        Com_ByteCopyInit(&Com_SecondRxGrpSigType_u8[RxGrpSigConstPtr->RxGrpSigBuff_Index],
                RxNewVal,RxGrpSigConstPtr->BitSize);
        break;
    default:
        break;

    }
}
#endif

/* This function is called to copy signal value into the signal buffer and is used when signal value as a variable is being passed  */
static INLINE FUNC(void, COM_CODE) Com_UpdateRxSignalBuffer(Com_RxSigConstPtrType RxSigConstPtr,VAR(uint32, AUTOMATIC) RxNewVal_Sig)
{
    uint8 Type;

    /* Type = RxSigConstPtr->General.Type */
    Type     = Com_GetValue(GEN,_TYPE,RxSigConstPtr->General);
    switch(Type >> 1)
    {
    case 0x00:
        /* UINT08 signal */
        Com_SigType_u8[RxSigConstPtr->SigBuff_Index] = (uint8)RxNewVal_Sig;
        break;

    case 0x01:
        /* UINT16 signal */
        Com_SigType_u16[RxSigConstPtr->SigBuff_Index] = (uint16)RxNewVal_Sig;
        break;

    case 0x02:
    /* FC_VariationPoint_START */
        /* UINT32 signal */
    case (COM_FLOAT32 >> 1):
    /* FLOAT32 signal */
    /* FC_VariationPoint_END */
        Com_SigType_u32[RxSigConstPtr->SigBuff_Index] = RxNewVal_Sig;
        break;

    case 0x03:
        /*Boolean Signal*/
        Com_SigType_u8[RxSigConstPtr->SigBuff_Index] = (uint8)RxNewVal_Sig;
        break;

    case 0x04:
        /* UINT8_N signal */
        Com_ByteCopyInit(&Com_SigType_u8[RxSigConstPtr->SigBuff_Index],
                RxNewVal_Sig,RxSigConstPtr->BitSize);
        break;
    default:
        break;
    }
}

/*
static INLINE FUNC(boolean, COM_CODE) Com_AreDoubleValuesEqual(float64 input1_f64, float64 input2_f64, float64 Prs_f64)
{
        return (abs(x - y) < epsilon);
}
*/
/********************* END: Configuration Part ********************************/


#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.2; 0     24.09.2015 BSH4KOR
*   CSCRM00977787	[Com] Cycle time shall be calibratable for Rx frames too
* 
* AR40.18.0.0; 3     31.07.2015 BSH4KOR
*   CSCRM00881937	[ComStd][Com]BASDKey updates in ComStd Modules
*   CSCRM00893937	[ComStd] Rename Warning message according name change in 
*   BCT-Version
*   CSCRM00782247	[ComStd][Com] Coding Guideline cleanup
*   CSCRM00881967	[CUBAS][Com] Change of naming pattern for Init structures for 
*   modules that support postbuild, PostBuildVariationCriterion
*   CSCRM00881994	[CUBAS] [ComStd, AR4.0][Com] #pragma PRQA_MESSAGES_OFF is not 
*   allowed!
*   CSCRM00882012	[CUBAS] [ComStd, AR4.0][Com] Removal of PARAM_UNUSED macros
*   CSCRM00882024	[ComStd][Com] Calibration parameters should have configurable 
*   names
*   CSCRM00895818	[Com AR40] Porting of Triggering of transmission shall be made
*    switchable changes to main path
*   CSCRM00896438	[Com AR40] Support of Com115 and Com492 for GMIoT
*   CSCRM00902183	[ComStd] Update latest available SysDescImporter scripts in 
*   AR40.18.0.0 major release
*   CSCRM00910219	[ComStd]Fix all the test cases pending in AR40.17.1.0
*   CSCRM00938201	[CUBAS] [ComStd, AR4.0] activities to make a full incremental 
*   build behaviour possible with BCT processing
*   CSCRM00958260	[Com] To solve defect CSCRM00957588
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
* $
*********************************************************************************************************
</BASDKey>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
