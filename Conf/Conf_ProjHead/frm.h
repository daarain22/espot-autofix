/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/


/**
 ***************************************************************************************************
 * \moduledescription
 * Public headerfile of FRM module.
 *
 * \scope          API
 ***************************************************************************************************
 */
#ifndef _FRM_H
#define _FRM_H


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
//#include   "frm_pub.h"
//#include   "frmsch_pub.h"
//#ifndef _LIBRARYABILITY_H
//#include "frm_auto_conf.h"
//#include "frm_appl.h"
//#endif
#include "common_project.h"
#include "dsm.h"

/* Definations for error and non plausible types */
#define FRM_ERRVAL_U8       MAXUINT8
#define FRM_NEUTVAL_U8      ((MAXUINT8 -1))

#define FRM_ERRVAL_S8       MAXSINT8
#define FRM_NEUTVAL_S8      MINSINT8

#define FRM_ERRVAL_U16       MAXUINT16
#define FRM_NEUTVAL_U16      ((MAXUINT16 -1))

#define FRM_ERRVAL_S16       MAXSINT16
#define FRM_NEUTVAL_S16      MINSINT16

#define FRM_ERRVAL_U32       MAXUINT32
#define FRM_NEUTVAL_U32      ((MAXUINT32 -0x1ul))

#define FRM_ERRVAL_S32       MAXSINT32
#define FRM_NEUTVAL_S32      MINSINT32

#define FRMSCH_EVENT_TX             0x4
#define FRMSCH_EVENT_RX             0x5

/* added from can_pub.h */
#define CAN_RX_OK                0x01u     /**< CAN Msg Rx Sucessful */
#define CAN_RX_OVRFLW            0x02u     /**< CAN Msg Rx overwritten */

#define CAN_A                     0        /**< Node A on MultiCAN */
#define CAN_B                     1        /**< Node B on MultiCAN */

#define CAN_NUM_MAXNODES          2        /**< Maximum Nodes available */
#define CAN_DPRAM_NOERROR 0
#define CAN_DPRAM_ERROR   1

#define CAN_NODE_DISABLE_BP      0x200u    /**< Node Disable Bitposition */

#define FRM_RXMODE1_START 6
#define FRM_RXMODE2_START 25
#define FRM_RXMODE3_START 47

#define FRM_RXMODE1_END 19
#define FRM_RXMODE2_END 39
#define FRM_RXMODE3_END 59

#define COM_TEMPCELS_60	-60


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/* --- constant values (for use in frm_conf.xml) ------------------------------------------------ */
//extern  uint32 Frm_0x00; /*definition is coming from swadp*/
extern const uint32 Frm_0x01;
extern const uint32 Frm_0x02;
extern const uint32 Frm_0x03;
extern const uint32 Frm_0x04;
extern const uint32 Frm_0x07;
extern const uint32 Frm_0x0E;
extern const uint32 Frm_0x3E;
extern const uint32 Frm_0x3F;
extern const uint32 Frm_0x64;
extern const uint32 Frm_0x7F;
extern const uint32 Frm_0x0F;
extern const uint32 Frm_0x1FF;
extern const uint32 Frm_0x1F;
extern const uint32 Frm_0x1C;
extern const uint32 Frm_0x1E;
extern const uint32 Frm_0xFE00;
extern const uint32 Frm_0xFF00;
extern const uint32 Frm_0xE4;
extern const uint32 Frm_0xFA;
extern const uint32 Frm_0xFB;
extern const uint32 Frm_0x7FE;
extern const uint32 Frm_0x7FF;
extern const uint32 Frm_0xF9;
extern const uint32 Frm_0xFD;
extern const uint32 Frm_0xB9;
extern const uint32 Frm_0x80;

extern const uint32 Frm_0xFF;
extern const uint32 Frm_0x1FE;
extern const uint32 Frm_0x1FD;
extern const uint32 Frm_0x3FA;
extern const uint32 Frm_0x3FC;
extern const uint32 Frm_0x3FD;
extern const uint32 Frm_0x3FE;
extern const uint32 Frm_0x3FF;
extern const uint32 Frm_0x1FFF;
extern const uint32 Frm_0x1F40;
extern const uint32 Frm_0x1FFE;
extern const uint32 Frm_0xFFE;
extern const uint32 Frm_0xFFF;
extern const uint32 Frm_0xFFFF;
extern const uint32 Frm_0x3FFF;
extern const uint32 Frm_0x3FFE;
extern const uint32 Frm_0xFFFFF;
extern const uint32 Frm_0xFFFFE;
extern const uint32 Frm_0xFFFFFF;
extern const uint32 Frm_0xFFFFFFFF;

//extern const uint32 Frm_0xFE;
extern const uint32 Frm_0xFFFC;
extern const uint32 Frm_0xFFFD;
extern const uint32 Frm_0xFFFE;
extern const uint32 Frm_0xFFFFFFFE;

/* Types of error */
/* Important do not change the order as the values are interpreted as bit values */
typedef enum
{
FRM_PREMERROR=0x00,             /* Preliminary Error detected due to Schduler timeout*/
FRM_FINALDEFECT=0x01,           /* Final defect registered by DSM module */
FRM_ALLOW_DSM_HEALING=0x02      /* Allow DSM healing */
}Frm_defectstate_t;

/* Bit message details */
/*---------------------*/

struct Frm_MsgBit_str
{
uint32 bitmsgadr_u32;   /* Message Address */
uint8  bitpos_u8;     /* bitposition of the message in the Can frame */
uint8  bitinfo_u8;    /* bitpos of message  and Update error value during the PREM error*/
const uint16 mode_u16;      /* Modes in which message is active */
const bool*  errorval_pb;   /* Error value of the message (Rx) */
const DSM_FIdType * Fidtype_s; /* FID number used for send messages*/
void (*bitmsg_pfn) (bool rawbitval_b,const struct Frm_MsgBit_str *msgBit_ps,void*  userconfig_pv);
/* pointer to the message callout function */

};

typedef  struct Frm_MsgBit_str Frm_MsgBit_t;

/* Frm_Msg_t structure gives the details of the message */
/*------------------------------------------------------*/
 typedef  struct
{
uint32   msgadr_u32;   /* Message Address */
uint8    bitpos_u8;    /* Specify the offset from bit0 of the IPDU to bit 0 of the message    */
uint8    sizeinbits_u8;/* Specifies in bits the size of the static  length message in an IPDU */
uint8    cdatatype_u8; /* cdatatype data type of the message according to C lang */
const uint32*   minval_pu32;   /* Minimum value */
const uint32*   maxval_pu32;   /* Maximum value */
const uint32*   nplval_pu32;   /* non plausible value */
const uint32*   neuval_pu32;   /* neutral value */
const uint32*   errval_pu32;   /* Errror type to be sent */
const DSM_FIdType * Fidtype_s; /* FID number */
bool*    neucond_pb;         /* Condition bit to be checked for sending of the neutral value */
const uint16 mode_u16;          /* represents in which mode the msg is active.*/
}Frm_Msg_t;


/**********************************************************/
/* Conversion formula structure                           */
/**********************************************************/

typedef  struct        /* For Phy conv      For Simp con*/
{                           /*-------------------------------*/
    const sint32  *slope_ps32;     /* slope parameter    Shift val  */
    const sint32   *offsetval_ps32; /* offset parameter   offset val */
    uint32   dFactRes_u32;  /* res of slope       Mul factor */
    uint32   dIntRes_u32;   /* res of int         Div factor */
}Frm_Conv_t;

/**********************************************************/
/* DSM update structure details                           */
/**********************************************************/
typedef  struct
{
    const DSM_DFCType * dfctype_s;
    uint32      *stDeb_pu32;
}Frm_Dsm_t;

/**********************************************************/
/* Message property structure */
/**********************************************************/

struct Frm_MsgProp_str
{
    const Frm_Msg_t *msgstr_ps;       /* Pointer to the message structure */
    const Frm_Conv_t *conv_ps;        /* pointer to the message callout function */
    void (*msg_pfn) (uint32 rawval_u32,const struct Frm_MsgProp_str *msgProp_ps,void*  userconfig_pv);
};

typedef  struct Frm_MsgProp_str  Frm_MsgProp_t;

/**********************************************************/
/* IPDU (Interaction layer protocol data unit) structure */
/**********************************************************/
struct  Frm_Ipdu_str
{
    uint8 frmhdl_u8;                    /*Frm handle*/
    uint8 bitarrysize_u8;               /* bit array size */
    uint8 msgarrysize_u8;               /* number of elements in an IPDU */
    bool  swapbytes_b ;   /* Swap to correct the different endianness in the ntw */
    const Frm_MsgBit_t    *msgbit_ps;   /* pointer to an array of bit structure */
    const Frm_MsgProp_t   *msgprop_ps;  /*Pointer to the msg prop structure */
    const uint32          canid_u32;           /* CAN ID */
    const uint8*  dlc_pu8;              /* DLC */
    const Frm_Dsm_t *dlcdsmaddr_ps; /* pointer to the DSM structure for DLC error */
    const Frm_Dsm_t *chkdsmaddr_ps; /* pointer to the DSM structure for checksum error */
    const Frm_Dsm_t *ctrdsmaddr_ps; /* pointer to the DSM structure for message counter error */
    void (*ipdu_pfn) (uint8* buffer_pu8,const struct Frm_Ipdu_str *ipdu_ps);/* pointer to message callout function */
    uint8* buffer_pa;              /* Pointer to user configurable data */
    void*  userconfig_pv;  /* User specific config pointer */
    uint16 canhdl_u16;                  /* Can handle */
};

typedef  struct  Frm_Ipdu_str  Frm_Ipdu_t;

typedef enum
{
AC01,
ACC01,
ACC05,
AIRBG01,
AIRBG02,
AWD02,
BEM01,
CCP_MO_CRO_01,
CCP_MO_CRO_02,
CCP_MO_DTO_01,
CCP_MO_DTO_02,
CHRSM01,
DIA01,
DSP01,
DSP02,
DSP03,
EINH01,
ENG01,
ENG02,
ENG03,
ENG04,
ENG06,
ENG07,
ENG08,
ENG09,
ENG10_V6,
ENG15PAG,
ENG18,
ENGCOD01,
EPB01,
ESP01,
ESP02,
ESP03,
ESP05,
ESP07FR,
ESPK10,
FLS01,
GBX01,
GBX02,
GBX03,
GBX04,
GW05,
GW11,
GWFWK01,
ISO_Funktionaler_Req_Aggregate,
ISO_Funktionaler_Req_All,
ISO_Funktionaler_Req_OBD,
ISO_MO_01_Req,
ISO_MO_01_Resp,
KSY02,
LH01,
LS01,
LVL02,
LWI01,
NMHIGH_RX,
NMHIGH_TX,
OBD01,
SCU01,
STH01,
STIGN01,
STS01,
SYS01,
TRLR01,
TSK01,
TSK02,
TSK03,
TSK04,
TSK05,
WBA01,
WBA02,
WIV01,
FRM_SCHED_MAX_MESSAGES_E
} Frmsch_handles_t;

typedef enum
{
NMHMO01,
MOF_TSK_06_TX_HANDLE
} dummy_Frmsch_handles_t;  /* this enum is added just to satify the build */


/*
 ***************************************************************************************************
 * RAM Type Declarations
 ***************************************************************************************************
 */
 /* Typedef of message structure for message counter type of messages */
#ifndef _Frm_MsgCtr_t_DEF
#define _Frm_MsgCtr_t_DEF
typedef struct
{
   uint8  frm_msgctr_u8;   /* Message counter value */
   uint8  frm_ctrprd_u8;   /* Counter to keep track if same message counter value is received */
}Frm_MsgCtr_t;
#endif

typedef struct {
                uint8  schedCount_u8;       /*Schedule Count*/
                uint8  schedInitValue_u8;   /*Schedule InitValue*/
                const uint16 mode_u16;    /* Modes in which message is active */
                const uint8  *schedTimeout_u8;      /*Schedule Timeout*/
                const DSM_DFCType *dfctype_s; /* Dsm Default type*/
                uint32 *stDeb_pu32;           /* Time difference between two send/Receive call */
              } FrmSch_SchedMsgTab_t;


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* Functions */
/* --------- */
/*Function to Convert Int value to CAN vale : phy conv method */
extern uint32 Frm_PhyConvINT2CAN       ( sint32 msgval
                               , const sint32 slope_s32
                               , const sint32 trans_off_s32
                               , const uint32 dFactRes_u32
                               , const uint32 dIntRes_u32
                               );



/*Function to Convert CAN value to Int value : phy conv method*/
extern sint32 Frm_PhyConvCAN2INT( uint32 msgval,
                            const sint32 slope_s32,
                            const sint32 trans_off_s32,
                            const uint32 dFactRes_u32,
                            const uint32 dIntRes_u32
                          );

/* Function to Reset the Checksum DSM Dt value */
extern void Frm_ResetChkDSMDtValue (uint8 frmhdl_u8);

/* Reset the period counter */
extern void Frm_ResetPeriodCtr ( uint8 frmhdl_u8 );

extern bool FrmSch_EnableFrame(uint8 framehdl_u8);

extern bool FrmSch_DisableFrame(uint8 framehdl_u8);

extern bool FrmSch_DisTimeoutDsmRep (uint8 framehdl_u8,uint8 errorstate_u8);

extern uint8 FrmSch_EventTransfer(uint8 frmHandle_u8,uint8 direction_u8);

extern bool FrmSch_GetEnableFrameStatus(uint8 framehdl_u8);

extern bool FrmSch_GetNewMsg(uint8 framehdl_u8);

extern bool FrmSch_GetFrmRxOnce(uint8 framehdl_u8);

extern void FrmSch_DisTxFrmEnTimerCnt (uint8 framehdl_u8);

extern void FrmSch_EnTxFrmEnTimerCnt (uint8 framehdl_u8);

extern void FrmSch_InitTimeoutDsm( uint stResult,bool stTest,uint stDebounce, uint stAttributes );

extern uint8 Can_ReadMsgBuffer(uint16 msgHandle_u16);

extern uint8 Can_ReceiveMsg
(uint16 msgHandle_u16, uint32 *msgId_pu32, uint8 *msgDlc_pu8 , uint8 *msgData_pu8);

extern bool FrmSch_EnTimeoutDsmRep (uint8 framehdl_u8);

extern const uint32 Frm_0x00_cu32;

/* Extern definations for ipdu table values */
extern const  Frm_Ipdu_t  Frm_Ipdu_acs [];

extern uint8  Can_MsgBuffer_u8[];

#define CAN_MSG_OBJ_LEN_E    0x01

/** Enable the  requested message */
extern bool Can_EnableMsg(uint16 msgHandle_u16);


/** Can_DisableMsg the  requested message */
extern bool Can_DisableMsg(uint16 msgHandle_u16);

#define CAN_MSG_DONOT_ALLOC_BUFFER  0x10u  /**< Do not allocate buffer to message Bit position */

typedef struct
{
   uint16 msgHandle_u16;                  /**< Message handle*/
   uint8  deviceNo_u8;                    /**< Node number   */
   const uint32 *msgID_pcu32;             /**< Message Identifier */
   uint32 msgAcceptMask_u32;              /**< Acceptance mask */
   uint8  msgIdType_u8;                   /**< Identifier Type */
   uint8  msgDir_u8;                      /**< Message Direction */
   uint8  msgDlc_u8;                      /**< Message Data Length */
   uint8  moMode_u8;                      /**< Message object mode */
   uint16 destnObj_u16;                   /**< Destination object */
   bool   Intr_b;                         /**< Interrupt/Polling */
   void(*MsgCallback)(uint16 msgHandle_u16,uint32 *msgId_pu32,uint8 *msgDlc_pu8,uint8 *msgData_pu8);
}Can_MsgConfig_t;

extern const Can_MsgConfig_t Can_MsgDetails_cs[];

//extern const sint32 Frm_0x01_cs32;
//extern const sint32 Frm_0x00_cs32;
//extern const sint32 Frm_tTempCels_60;

extern bool Can_StartNode(uint8 node_u8);

/* _FRM_H */
#endif
