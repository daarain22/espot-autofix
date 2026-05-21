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

#ifndef _AVS_PUB_H
#define _AVS_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 * Public header file for module Avs
 *
 * \scope              INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Defines for DET-mechanism */

/* ModuleId A + V + S = EA. This number is used in hex as the module id */
#define AVS_MODULE_ID           0xEAEA

/* InstanceId will be same as AVS Id, but since there can only be 255 Instance Ids, we need
   a mapping function that maps the Instance Ids to AVS Ids. Currently this will just be a One to One
   mapping */

#define Avs_GetDetInstanceId(AvsId) ((uint8)(AvsId))

/* ApiIds */
/* ComDia interfaces */
#define AVS_COMDIA_GETTER       0x01
#define AVS_COMDIA_SETTER       0x02
#define AVS_COMDIA_STORE        0x03
/* ASW interfaces */
#define AVS_SET                 0x04
#define AVS_GET                 0x05

/* ErrorId: List all errors in AVS and give them Ids */
#define BUF_NULLPTR_ERR         0x01
#define INVLD_ID_ERR            0x02
#define NO_RAM_STORG_ERR        0x03
#define INCOR_BUFSIZE_ERR       0x04
#define INCOR_CFG_ERR           0x05
#define INCOR_DATALEN_ERR       0x06
#define INCOR_RET_TYP_ERR       0x07
/* Defines for the return parameters of the Avs_GetStatus function */

enum
{
   AVS_GETS_E_NOTSUPP_E=0,
   AVS_GETS_I_SUPP_E=1 ,
   AVS_GETS_E_NOCALLBACK_E=2,
   AVS_GETS_E_OUTOFRANGE_E=3
};

/* Defines for the return parameters of the Avs_GetInfo function */
enum
{
AVS_NON = 0,
AVS_POSTDRIVE = 1,
AVS_NONPOSTDRIVE = 2
};

#define AVS_GETCTLSIZE_E_NOTSUPP_E 0xFF

/*
stCfgAdjVal_b8:
Bit assignment: (MSB) 7 6 5 4 3 2 1 0 (LSB)   VALUE
                      | | | | | | | |         |
                      | | | | | | |  \_______ 1 => save in non volatile RAM
                      | | | | | | |           0 => do not save in non volatile RAM
                      | | | | | | |
                      | | | | | |  \_________ 1 => store adjustment value in postdrive
                      | | | | | |             0 => do not store adjustment value in postdrive
                      | | | | | |
                      | | | | |  \___________ 1 => element of type FLAG
                      | | | | |               0 => element not of type FLAG
                      | | | | |
                               \_____________ 1 => element with direct access
                                              0 => element with normal access (via
                                              moduleSet/moduleGet


*/

#define AVS_NONVOLATILE_BIT0          0x01    /* Save Adjustment in the non volatile RAM       */
#define AVS_SAVEINPOSTDRIVE_BIT1      0x02    /* Save Adjustment in the postdrive              */
#define AVS_FLAG_BIT2                 0x04    /* Adjustment Value of type FLAG                 */
#define AVS_DIRECTACCESS_BIT3         0x08    /* Adjustment Value with direct access (set/get) */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

typedef enum
{
    AVS_ERROR,
    AVS_SUCCEEDED
} AVS_Return_t;

enum
{
    AVS_STORE_ACCEPTED  = 0x0300FFFF,
    AVS_STORE_ERROR  = 0x0301FFFF
};
typedef sint32 AVS_StoreReturn_t;

enum
{
    AVS_GET_SUCCEEDED = 0x0100FFFF,
    AVS_GET_ERROR = 0x0101FFFF,
    AVS_GET_PENDING = 0x0102FFFF,
    AVS_GET_IMPL_ERR = 0x0103FFFF
};
typedef sint32 AVS_GetReturn_t;

enum
{
    AVS_SET_SUCCEEDED = 0x0200FFFF,
    AVS_SET_ERROR = 0x0201FFFF,
    AVS_SET_PENDING = 0x0202FFFF,
    AVS_SET_IMPL_ERR = 0x0203FFFF
};
typedef sint32  AVS_SetReturn_t;

/* Define an UINT8 for AVS to make sure ASW parses consciously */
typedef uint8 AVS_BufMSB_t;


typedef enum
{
AVS_OK,
AVS_NOT_OK,
AVS_PENDING_CD,
AVS_NOT_SUPPORTED
} AVS_ComDiaRet_t;

enum
{
//These DCM-like errors will be provided always and from first delivery on
AVS_E_ERRORCODE_ISO_START=0,
AVS_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT = 0x13,
AVS_E_CONDITIONSNOTCORRECT = 0x22,
AVS_E_REQUESTSEQUENCEERROR = 0x24,
AVS_E_REQUESTOUTOFRANGE = 0x31,
AVS_E_UPLOADDOWNLOADNOTACCEPTED = 0x70,
AVS_E_GENERALPROGRAMMINGFAILURE = 0x72,
AVS_E_RPMTOOHIGH = 0x81,
AVS_E_RPMTOOLOW = 0x82,
AVS_E_ENGINEISRUNNING = 0x83,
AVS_E_ENGINEISNOTRUNNING  = 0x84,
AVS_E_ENGINERUNTIMETOOLOW = 0x85,
AVS_E_TEMPERATURETOOHIGH = 0x86,
AVS_E_TEMPERATURETOOLOW = 0x87,
AVS_E_VEHICLESPEEDTOOHIGH = 0x88,
AVS_E_VEHICLESPEEDTOOLOW = 0x89,
AVS_E_THROTTLE_PEDALTOOHIGH = 0x8A,
AVS_E_THROTTLE_PEDALTOOLOW = 0x8B,
AVS_E_TRANSMISSIONRANGENOTINNEUTRAL = 0x8C,
AVS_E_TRANSMISSIONRANGENOTINGEAR = 0x8D,
AVS_E_BRAKESWITCH_NOTCLOSED = 0x8F,
AVS_E_SHIFTERLEVERNOTINPARK = 0x90,
AVS_E_TORQUECONVERTERCLUTCHLOCKED = 0x91,
AVS_E_VOLTAGETOOHIGH = 0x92,
AVS_E_VOLTAGETOOLOW = 0x93,
AVS_E_ERRORCODE_ISO_END=0x100
//AVS_E_CUSTOM_1=0x101,
//AVS_E_CUSTOM_2=0x102,
//AVS_E_CUSTOM_3=0x103
};
typedef sint32  AVS_errorReason_t;


typedef struct
{
    const uint8*  CalVal_u8;                    /* calibration value                            */
    uint8   *AdjVal_pu8;                        /* Element in RAM (EEP-Mirror or ADS-RAM)       */
    AVS_GetReturn_t(*ModGetFuncNew_pfn)(AVS_BufMSB_t* , AVS_errorReason_t*);
    AVS_SetReturn_t(*ModSetFuncNew_pfn)(AVS_BufMSB_t* , AVS_errorReason_t*);
    AVS_StoreReturn_t(*ModStoreFuncNew_pfn)(uint8*, AVS_errorReason_t*);
    uint    (*ModGetStatFunc_pfn)(void);        /* Function pointer to get status               */
    void    (*ModIniFuncNew_pfn)(void);        /* Functionpointer to ini-function w/o id as parameter  */
    uint16  xBlkIdx_u16;                        /* Block index                                  */
    uint16  xOfs_u16;                           /* Block internal offset in bytes               */
    uint16  numBytes_u16;                       /* Number of bytes                              */
    uint8   dataType_u8;                        /* DataType information                         */
    uint8   numCtlBytes_u8;                     /* Number of control bytes                      */
    bit8    stCfgAdjVal_b8;                     /* Configuration, description see above         */


} Avs_AdjValCfgTab_t;

typedef struct
{
    uint16  xBlkIdx_u16;                        /* Block index                                  */
    uint16  xOfs_u16;                           /* Block internal offset in bytes               */
    uint16  numBytes_u16;                       /* Number of bytes                              */
} Avs_EepInfo_t;


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__avs__LowSpeed__START
extern uint16 Avs_GetValueSize(AVS_Id_t idAvs);
extern uint8 Avs_GetValueType(AVS_Id_t idAvs);
extern uint8 Avs_GetCtlSize(AVS_Id_t idAvs);
extern AVS_Return_t Avs_GetEepInfo(AVS_Id_t idAvs, Avs_EepInfo_t* Avs_EepInfoStruct_s);
extern AVS_Return_t Avs_GetCalInfo(AVS_Id_t idAvs, uint8* calVal_u8);
extern uint8 Avs_GetInfo(AVS_Id_t idx);
extern bool Avs_IsPostdrive(AVS_Id_t idAvs);
extern bool Avs_GetStoreInfo(AVS_Id_t idAvs);
extern uint Avs_GetStatus(AVS_Id_t idAvs);
/* Interface to check if the AVS element is implemented according to the latest design */
/*new interfaces for ComDia */
extern AVS_ComDiaRet_t Avs_ComDia_Getter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16* lengthInfo_pu16, AVS_errorReason_t* errorReason);
extern AVS_ComDiaRet_t Avs_ComDia_Setter(AVS_Id_t id, AVS_BufMSB_t* adjValBuf, uint16 dataLength_u16, AVS_errorReason_t* errorReason);
extern AVS_ComDiaRet_t Avs_ComDia_Store(AVS_Id_t idAvs, uint8* stOrder_pu8, AVS_errorReason_t* errorReason);
__PRAGMA_USE__CODE__avs__LowSpeed__END


__PRAGMA_USE__CODE__avs__HighSpeed__START

/*new interfaces for ASW */
extern AVS_SetReturn_t Avs_Set (AVS_Id_t idAvs, AVS_BufMSB_t* buffer);
extern AVS_GetReturn_t Avs_Get (AVS_Id_t id, AVS_BufMSB_t* buffer);
__PRAGMA_USE__CODE__avs__HighSpeed__END

#endif /* _AVS_PUB_H */
