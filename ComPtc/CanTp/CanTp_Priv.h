/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanTp$
* $Class_____:H$
* $Name______:CanTp_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _CANTP_PRIV_H
#define _CANTP_PRIV_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanTp_Cfg.h"
#include "CanTp_Cfg_SchM.h"
#include "CanTp.h"
#include "CanTp_Cbk.h"
#include "rba_BswSrv.h"
/*
 ***************************************************************************************************
 *    Internal Defines
 ***************************************************************************************************
 */

/* Main State variable of CanTp Module */
#define     CANTP_OFF                   0
#define     CANTP_ON                    1

/* Frame Types of CanTp Module */
#define     CANTP_SF_HIGHNIBBLE         0x00u
#define     CANTP_FF_HIGHNIBBLE         0x10u
#define     CANTP_CF_HIGHNIBBLE         0x20u
#define     CANTP_FC_HIGHNIBBLE         0x30u
#define     CANTP_FT_UNDEFINED          0x80u

#define     CANTP_MAXDLCLEN             8u
#define     CANTP_DLCERROR              0xFF

/* Maximum Length of Payload possible in SF/FF/CF */
#define     CANTP_SF_MAXLEN             7u
#define     CANTP_FF_MAXLEN             6u
#define     CANTP_CF_MAXLEN             7u

/* PCI Size of SF/CF/FC */
#define     CANTP_CF_PCISIZE            1u
#define     CANTP_FC_PCISIZE            3u
#define     CANTP_SF_PCISIZE            1u

/* Maximum Payload Supported by CanTp for Transfer */
#define     CANTP_MAXPAYLOAD            0xFFFu
#define     CANTP_CANFD_MAXPAYLOAD      0xFFFFu

/* Maximum Block Size on the bus */
#define     CANTP_MAXBLOCKSIZE          0xFFu

/* Address Type/Format */
#define     CANTP_STANDARD              0u
#define     CANTP_EXTENDED              1u
#define     CANTP_MIXED                 1u

/* Channel Transmission Mode supported */
#define     CANTP_HALFDUPLEX            0
#define     CANTP_FULLDUPLEX            1

/* Unexpected PDU handling*/
#define		CANTP_IGNORE 				0
#define 	CANTP_TERMINATETRANSFER		1

/* CanTp with enabling of FULL_DUPLEX defines two structures for each Channel, one for Rx and Tx
   These defines below help to define which structure is for Rx and Tx. For example, if there are
   three channels, CanTp_ChanRamData_t would be created with 6 objects where the objects as as follows
   0 - Channel 0 - Rx
   1 - Channel 0 - Tx
   2 - Channel 1 - Rx
   3 - Channel 1 - Tx
   4 - Channel 2 - Rx
   5 - Channel 2 - Tx
   Index in Structure for Channel's Rx Struct = (Channel Index * 2) + CANTP_RX_CHANNEL
   Index in Structure for Channel's Tx Struct = (Channel Index * 2) + CANTP_TX_CHANNEL */
#define CANTP_RX_CHANNEL				0
#define CANTP_TX_CHANNEL				1

/* Undefined Notification Type for Error Handling */
#define     CANTP_NTFRSLT_UNDEFINED     0xFF

/* Invalid STmin value to denote that First FC-CTS is not yet received */
#define     CANTP_INVALID_STMIN         0xFFFFFFFFu

#define      CANTP_NO_TX                0
/* FC Handling Compiler Switch -
        CANTP_FC_ADAPTABLE - CanTp shall use the Block Size and STmin from every FC - CTS
        CANTP_FC_FIXED - CanTp shall use the Block Size and STmin only from the first FC - CTS */
#define     CANTP_FC_ADAPTABLE          0
#define     CANTP_FC_FIXED              1

/* Macro to encapsulate the access to address format */
#if (CANTP_ADDRFMT_STATIC_ENABLE == CANTP_ON)
#define CANTP_GETADDRFMT(AddrFmt)     (CANTP_ADDRFMT_STATIC)
#else
#define CANTP_GETADDRFMT(AddrFmt)     (AddrFmt)
#endif

/* Macro to encapsulate the access to padding activation */
#if (CANTP_PADACT_STATIC_ENABLE == CANTP_ON)
#define CANTP_GETPADACT(PadAct)     (CANTP_PADACT_STATIC)
#else
#define CANTP_GETPADACT(PadAct)     (PadAct)
#endif

#define CANTP_MEMSET(xDest_pv,xPattern_u32,numBytes_u32)   			rba_BswSrv_MemSet((xDest_pv),(xPattern_u32),(uint32)(numBytes_u32))
#define CANTP_MEMCOPY(xDest_pv,xSrc_pcv,numBytes_u32)			    rba_BswSrv_MemCopy((xDest_pv),(xSrc_pcv),(uint32)(numBytes_u32))
/*
 ***************************************************************************************************
 *    Internal Type definitions
 ***************************************************************************************************
 */

/*Enumerator type to define the type of error in received Frame*/
typedef enum
{
	CANTP_NO_ERROR = 0,
	CANTP_SN_ERROR,
	CANTP_UNEXP_PDU
} CanTp_PduErrorType;
/* State machine of a TP channel */
typedef enum
{
    CANTP_IDLE = 0,
    CANTP_RECEPTION,
    CANTP_TRANSMISSION
} CanTp_StateType;

/* State machine of Tx Rx CanTp channel */
typedef enum
{
    /* Idle State */
    CANTP_TXRX_IDLE = 0,

    /* Internal Reception States */
    CANTP_RX_REQUESTRECEIVED,
    CANTP_RX_WAITFORTXCONFIRM,
    CANTP_RX_PCF,
    CANTP_RX_CANIFRETRY,
    CANTP_RX_PROCESSINRXIND,
    /* Internal Transmission States */
    CANTP_TX_TRANSMITREQUEST,
    CANTP_TX_WAITFORSTMIN,
    CANTP_TX_WAITFORFC,
    CANTP_TX_WAITFORTXCONFIRM,
    CANTP_TX_SENDCF,
    CANTP_TX_CANIFRETRY

} CanTp_InternalStateType;

/* Commnnication Types Supported */
typedef enum
{
    CANTP_PHYSICAL = 0,
    CANTP_FUNCTIONAL
} CanTp_CommType;

/* Padding Type Supported */
typedef enum
{
    CANTP_PADDINGOFF = 0,
    CANTP_PADDINGTXON,
    CANTP_PADDINGON
} CanTp_PaddingType;

/* Flow Status Type Supported */
typedef enum
{
    CANTP_FC_CTS = 0,
    CANTP_FC_WT,
    CANTP_FC_OVFLW,
    CANTP_FC_UNDEFINED
} CanTp_FlowStatusType;

#if( CANTP_RX_PDU_NUM > 0 )
/* Rx N-PDU Configuration */
typedef struct
{
    uint8                       AddrFmt_u8;             /* Addr Format ( CANTP_EXTENDED/CANTP_STANDARD/CANTP_MIXED ) */
    uint8                       FirstIdx_u8;            /* 1st Idx in CanTp_RxPdu2ConnConf_t Struct for this Rx N-PDU */
    uint8                       NumofIdx_u8;            /* No. of supported Idx for this Rx N-PDU (sequential) */
} CanTp_RxPduConf_t;

/* Rx N-PDU to Connection Configuration Mapping Structure */
typedef struct
{
    uint8                       RxNTaTxNSa_u8;          /* Extended Address received during reception */
    uint8                       RxConnIdx_u8;           /* Rx Connection for this combination of N-PDU Id and N-Ta */
    uint8                       TxConnIdx_u8;           /* Tx Connection for this combination of N-PDU Id and N-Sa */
} CanTp_RxPdu2ConnConf_t;

#endif
/* Connection Configuration Structure */
typedef struct
{
    uint8                       ChanIdx_u8;             /* Channel Index for this Connection in CanTp_ChanRamData_t */
    uint8                       AddrFmt_u8;             /* Addr Format ( CANTP_EXTENDED/CANTP_STANDARD/CANTP_MIXED ) */
    CanTp_CommType              CommTyp_e;              /* Communication Type ( CANTP_PHYSICAL or CANTP_FUNCTIONAL ) */
    CanTp_PaddingType           PadAct_e;               /* Padding Activation ( ON, OFF, TXON) */
    PduIdType                   TxNPduId;               /* Transmit N-PDU for this Connection */
    PduIdType                   NSduId;                 /* N-Sdu Id for this Connection */
#if( CANTP_TXCONN_NUM > 0)
    uint8                       STminOffset_u8;         /* Offset for STmin, if OSTimer used is CyclicCount */
    uint32						STminNoFC_u32;			/* STMin used in transmission of Frames, if FC is not supported*/
#endif
    uint8                       RxNSaTxNTa_u8;          /* Extended Address to be used during transmission */
    uint8                       TimeOutIdx_u8;          /* Timeout Index for this Connection in CanTp_TimingsConf_t */
#if( CANTP_RXCONN_NUM > 0)
    uint8                       AddtPrmIdx_u8;          /* Rx Conn. Params Idx for this Conn. in CanTp_RxConnConf_t */
#endif
#if CANTP_CFG_CANFD_SUPPORTED
	uint8                       TxDl;                   /* Max CAN frame data length for Tx */
#endif
	uint8                       PadValue_u8;            /* Value to be padded in unused bytes when padding is ON */
    boolean						FCSupported_b;			/* FC transmitted and received in this connection */
#if( CANTP_TXCONN_NUM > 0)
    boolean                     TCEnable_b;             /* Transmit Cancellation enable for this connection */
#endif

} CanTp_ConnConf_t;

/* Timings Configuration Structure */
typedef struct
{
    uint32                      AsArTo_u32;             /* As or Ar Timeout */
    uint32                      BsBrTo_u32;             /* Bs or Br Timeout */
    uint32                      CsCrTo_u32;             /* Cs or Cr Timeout */
    uint32 						SF_FF_RetryTmr_u32;		/* RetryTimeout for SF/FF */
} CanTp_TimingsConf_t;

/* Rx Connection Configuration Structure */
typedef struct
{
    uint8                       STmin_u8;               /* Seperation Time in ms */
    uint8                       BSmax_u8;               /* Maximum BS configured for receive */
    uint8                       MaxFCWT_u8;             /* Maximum no. of FC WT tolerated */
} CanTp_RxConnConf_t;


/* Extended Structure to help search all Tx Connections which share the same { Rx FC N-Pdu Id and N-Sa } combination */
typedef struct
{
    PduIdType                   RxFcNPduId;             /* Rx FC N-Pdu Id */
    uint8                       TxConnIdx;              /* Index to Tx Connection within CanTp_ConnConfParam_cs */
} CanTp_ExtRxFcPduConf_t;

/* Channel Ram Data Structure */
typedef struct
{
    CanTp_StateType                                TpState_e;     /* Main state of the channel */
    CanTp_InternalStateType                        IntTpState_e;  /* Int CanTp State for Rx/Tx Process of a channel */
    CanTp_FlowStatusType                           FlowStatus_e;  /* Flow Status of Flow Control Frames */
    PduIdType                                      ActConn_u8;    /* Index of the currently active connection */
    uint8                                          BlockSize_u8;  /* Block Size for transfer */
    uint8                                          CurSeqNum_u8;  /* Current Sequence Number */
    uint8                                          ctNoOfFcWT_u8; /* No. of FC WT Frames sent */
    CanTp_PduErrorType							   Error_u8;      /* Received Frame Error Detection Indication */
#if ( CANTP_TC != STD_OFF )
    boolean                                        TxRxIndctn_b;  /* Flag for New Rx Pdu or Tx Request */
#endif
    boolean                                        NewRxPdu_b;    /* Arrival of New Pdu during ongoing reception */
    uint16                                         ToTNoOfCF_u16; /* Total no. of CF required be transferred */
    PduLengthType                                  ReqTrnLen_u16; /* Total Transfer Length during Transfer (Rx/Tx) */
    uint16                                         WtForFc_u16;   /* Total no of CF before waiting/sending another FC */
    PduLengthType                                  CurTrnLen_u16; /* Current Transfer Length */
    PduLengthType                                  ApplRemBufLen; /* Total length remaining in the application buffer */
    PduLengthType								   CFFilledLength;/* Length of data filled in current CF*/
    uint32                                         TimerStrt_u32; /* Timestamp of Free Running Timer during events */
    uint32                                         STmin_u32;     /* STmin for this channel */
    boolean 									   ApplBufAvail_b;
    PduInfoType                                    PduInfo_s;     /* PDU Info Struct to be passed to CanIf */
#if ( CANTP_TC == STD_ON )
    boolean                                        TxCancel_b;    /* Transmit Cancellation Flag */
#endif
    boolean 									   retrySF_FF_b;  /* This flag is set if retry for SF/FF is required */
#if CANTP_CFG_CANFD_SUPPORTED
	uint8                                          RxDl;          /* CanFd Support: Receive Data Length */
#endif
    uint8                                          TxBuffer_a[CANTP_CFG_CANFD_MAX_TX_DL]; /* Tx buffer per Channel */
    uint8                                          RxBuffer_a[CANTP_CFG_CANFD_MAX_RX_DL]; /* Rx Buffer per Channel */

} CanTp_ChanRamData_t;


typedef struct
{
#if( CANTP_RX_PDU_NUM > 0 )
    P2CONST( CanTp_RxPduConf_t, TYPEDEF, CANTP_APPL_CONST )      RxPduConf_pcs;   /* Ptr to Rx Pdu Conf Structure */
    P2CONST( CanTp_RxPdu2ConnConf_t, TYPEDEF, CANTP_APPL_CONST ) RxPdu2Conn_pcs;  /* Ptr to Rx Pdu to Conn Conf Struct */
#endif
    P2CONST( CanTp_ConnConf_t, TYPEDEF, CANTP_APPL_CONST )       ConnConf_pcs;    /* Ptr to Conn Conf Struct */
    P2CONST( CanTp_TimingsConf_t, TYPEDEF, CANTP_APPL_CONST )    TimingsConf_pcs; /* Ptr to Timings Conf Struct */
#if (CANTP_RXCONN_NUM > 0)
    P2CONST( CanTp_RxConnConf_t, TYPEDEF, CANTP_APPL_CONST )     RxConnConf_pcs;  /* Ptr to Rx Conn Param Struct */
#endif
    P2VAR( CanTp_ChanRamData_t, TYPEDEF, CANTP_APPL_DATA )       ChanRamData_ps;  /* Ptr to Channel Ram data struct */
} CanTp_ConfigType;

/*
 ***************************************************************************************************
 *    Module Specific External data
 ***************************************************************************************************
 */

#define CANTP_START_SEC_RAM_CLEARED
#include "CanTp_Cfg_MemMap.h"
/* Main State variable of CanTp Module */
extern VAR( uint8, CANTP_VAR )                                  CanTp_MainState;

#if ( CANTP_OSTIMER_USE != FALSE )
extern VAR( uint32, CANTP_VAR )                                 CanTp_PrevTick_u32;
#endif

/* Free Running Timer of CanTp Module in MicroSeconds */
extern VAR( uint32, CANTP_VAR )                                 CanTp_FRT_u32;

#if ( CANTP_CHANGEPARAMETERREQUEST == STD_ON )
/* Array of STmin values per Rx Connection placed in the RAM to enable Change Parameter Request */
extern VAR ( uint8, CANTP_VAR_NOINIT ) CanTp_STmin_au8[CANTP_CONN_NUM-CANTP_TXCONN_NUM];

/* Array of new STmin values per Rx Connection to be updated with Change Parameter API is invoked */
extern VAR ( uint8, CANTP_VAR_NOINIT ) CanTp_BS_au8[CANTP_CONN_NUM-CANTP_TXCONN_NUM];
#endif
#define CANTP_STOP_SEC_RAM_CLEARED
#include "CanTp_Cfg_MemMap.h"

#define CANTP_START_SEC_ROM_CONST
#include "CanTp_Cfg_MemMap.h"
#if (CANTP_SHARED_FC != STD_OFF)
extern CONST ( CanTp_ExtRxFcPduConf_t, CANTP_CONST ) CanTp_ExtRxFcPdu2TxConnParam_cs[CANTP_NUM_SHARED_FC];
#endif

/* Global Conf Structure */
extern CONST ( CanTp_ConfigType, CANTP_CONST )                    CanTp_ConfigParam_cs;

/* Ptr to Global Conf Structure */
extern CONSTP2CONST( CanTp_ConfigType, CANTP_CONST, CANTP_CONST ) CanTp_ConfigParam_pcs;

/* CANFD SUPPORT */
extern CONST(uint8, CANTP_CONST) CanTp_CanDlTable[];

#define CANTP_STOP_SEC_ROM_CONST
#include "CanTp_Cfg_MemMap.h"


#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

FUNC( void, CANTP_CODE ) CanTp_SendFC(
                                              P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA ) ChanRamData_ps,
                                              VAR( uint8, AUTOMATIC )                                  STmin_u8
                                            );
#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/*-------------------------------------------------------*/
/* CANFD SUPPORT */
/*-------------------------------------------------------*/

#define CANTP_MIN(a,b)           ( ((a) < (b)) ? (a) : (b) )
#define CANTP_MAX(a,b)           ( ((a) > (b)) ? (a) : (b) )
#define CANTP_STATIC_ASSERT(cond) CANTP_CAT(typedef uint8 cantp_static_assert_,__LINE__)[(2 * ((uint8)(!!(cond)))) - 1]
#define CANTP_CAT(a,b)            CANTP_CAT2(a,b)
#define CANTP_CAT2(a,b)           a##b

#if CANTP_CFG_CANFD_SUPPORTED
  #define CANTP_CANFD_PARAM(x)    (x),
#else
  #define CANTP_CANFD_PARAM(x)
#endif

/* optional pointers to write data are proposed by MISRA to be made const  */
/* This function enforces useage of that pointer (without generating code) */
LOCAL_INLINE void CanTp_UsePtr(void *par)
{
    void *tmp;
    tmp = par;
    (void) tmp;
}

LOCAL_INLINE FUNC(boolean, CANTP_CODE) CanTp_IsCanFdSupported(void)
{
	return CANTP_CFG_CANFD_SUPPORTED;
}


LOCAL_INLINE uint8 CanTp_GetCanDl(uint32 FrameLen)
{
#if CANTP_CFG_CANFD_SUPPORTED
	return CanTp_CanDlTable[FrameLen];
#else
    return (uint8)FrameLen;
#endif
}

LOCAL_INLINE uint8 CanTp_GetRxDl(const CanTp_ChanRamData_t *ChanRamData)
{
	(void) ChanRamData;

#if CANTP_CFG_CANFD_SUPPORTED
	return ChanRamData->RxDl;
#else
    return 8;
#endif
}

LOCAL_INLINE uint8 CanTp_GetTxDl(const CanTp_ConnConf_t* Conn)
{
	(void) Conn;

#if CANTP_CFG_CANFD_SUPPORTED
	return Conn->TxDl;
#else
    return 8;
#endif
}

LOCAL_INLINE void CanTp_SetRxDl(CanTp_ChanRamData_t *ChanRamData, uint8 RxDl)
{
	(void) ChanRamData;
	(void) RxDl;

	CanTp_UsePtr(ChanRamData);
#if CANTP_CFG_CANFD_SUPPORTED
	ChanRamData->RxDl = RxDl;
#endif
}

LOCAL_INLINE uint8 CanTp_GetPciOffset(const CanTp_ConnConf_t* Conn)
{

	/* Verify Assumptions */
    /* MR12 RULE 10.5 VIOLATION: Performing addressing format.- This is required to update the addressing format in PCI information,so we have to cast boolean value to unsigned type */
    CANTP_STATIC_ASSERT(CANTP_STANDARD == 0u);
    CANTP_STATIC_ASSERT(CANTP_EXTENDED == 1u);
	CANTP_STATIC_ASSERT(CANTP_MIXED    == 1u);

    (void)Conn;

	/* Address Format can be used as PCI offset */
	return CANTP_GETADDRFMT(Conn->AddrFmt_u8);
}


LOCAL_INLINE uint8 CanTp_GetPayloadSF(const CanTp_ConnConf_t* Conn, uint8 CanDl)
{
	VAR( uint8, AUTOMATIC )      Payload;

    Payload = CanDl - 1 - CanTp_GetPciOffset(Conn);
	if (CanTp_IsCanFdSupported())
	{
		if (CanDl > 8)
		{
			Payload = Payload - 1;
		}
	}
	return Payload;
}


LOCAL_INLINE uint8 CanTp_GetPayloadFF(const CanTp_ConnConf_t* Conn, PduLengthType MsgLen, uint8 CanDl)
{
	VAR( uint8, AUTOMATIC )      Payload;

    Payload = CanDl - 2 - CanTp_GetPciOffset(Conn);
	if (CanTp_IsCanFdSupported())
	{
		if (MsgLen > 0xFFF)
		{
			Payload = Payload - 4;
		}
	}
	return Payload;
}


LOCAL_INLINE PduLengthType CanTp_GetNoOfCF(const CanTp_ConnConf_t* Conn, PduLengthType MsgLen, uint8 CanDl)
{
	VAR( uint32, AUTOMATIC )     Len;

	/* Verify Assumptions */
	/* MR12 RULE 10.5 VIOLATION: Performing payload check.- This is required to update the payload in PCI information of frames,So we have to cast boolean value to unsigned type  */
	CANTP_STATIC_ASSERT((0xFFFFFFFFu - 4u) >= CANTP_CANFD_MAXPAYLOAD);

	Len = MsgLen;
	if (CanTp_IsCanFdSupported())
	{
    	if (Len > 0xFFFu)
		{
			Len = Len + 4u;
		}
	}
	return (PduLengthType)(Len  / (CanDl - 1 - CanTp_GetPciOffset(Conn)));
}



LOCAL_INLINE uint8 CanTp_GetPayloadLastCF(const CanTp_ConnConf_t* Conn, PduLengthType MsgLen, uint8 CanDl )
{
	VAR( uint32, AUTOMATIC )     Len;

	Len = MsgLen;
	if (CanTp_IsCanFdSupported())
	{
    	if (Len > 0xFFFu)
		{
			Len = Len + 4u;
		}
	}
	return (uint8)((Len  % (CanDl - 1u - CanTp_GetPciOffset(Conn))) + 1u);
}


#endif /* _CANTP_PRIV_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 3     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 2     10.07.2015 CLH2SI
*   CSCRM00938605
* 
* AR40.10.0.0; 1     16.06.2015 DDO5KOR
*   CSCRM00856578
* 
* AR40.10.0.0; 0     29.05.2015 DDO5KOR
*   CSCRM00671514_CanFD_Feature_Verified_by_Koegel Udo
* 
* AR40.9.0.0; 0     17.09.2014 PJR4KOR
*   CSCRM00716299
* 
* AR40.8.0.0; 1     20.02.2014 NAL2KOR
*   CSCRM00616392_CanTpMem_xxxFunctions
* 
* AR40.8.0.0; 0     17.01.2014 NAL2KOR
*   CSCRM00530599_CanTpCanIfRetry
* 
* AR40.7.0.0; 8     27.12.2013 NAL2KOR
*   CSCRM00604491_MisraWarningCorrection
* 
* AR40.7.0.0; 7     21.11.2013 VEU2COB
*   CSCRM00533938
* 
* AR40.7.0.0; 6     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

