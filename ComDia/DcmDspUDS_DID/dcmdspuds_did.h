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
#ifndef DCMDSPUDS_DID_H_
#define DCMDSPUDS_DID_H_
#include "common.h"
#include "compiler.h"

#include "DCM.h"
#include "NvM.h"
#include "signals.h"
#include "DcmDspUDS_DID_dat.h"
#include "DcmDspUDS_msg.h"
#include "DcmDspUDS_DID_gen.h"
#include "DcmDspUDS_DID_manual.h"
#include "ATS.h"
#include "AVS.h"
#include "DcmDspUds_DID_Cfg.h"
#include "DcmDspUds_Uds_Inf.h"


/***************************************************************/
/* DET API IDs and DET error ids for DID-Module                */
/* API ID, last used API ID in DcmCore is DCM_WDBI_ID = 0x9E   */
/***************************************************************/
#define DCM_DID_ID                           0xE0
#define DCM_DID_AVS_ID                       0xE1

/******************************************************************************/
/* ERROR IDS for COMDIA NVM interfaces, last used ERROR ID in DcmCore is 0x1C */
/* keep after DCM_E_DID_NVM_GETERRORSTATUS next 16 numbers free.              */
/* Some NvM Return values will be add to DCM_E_DID_NVM_GETERRORSTATUS         */
/******************************************************************************/
#define DCM_E_DID_NVM_GETERRORSTATUS         0x90
#define DCM_E_DID_NVMFIRSTINIT_WRITE         0xA0
#define DCM_E_DID_NVM_WRITE                  0xA1
#define DCM_E_DID_NVM_WRITE2                 0xA2
#define DCM_E_DID_NVM_READ                   0xA3
#define DCM_E_DID_NVM_READ2                  0xA4
#define DCM_E_DID_NVM_READSIGNAL             0xA5
#define DCM_E_DID_NVM_GETERRORSTATUS_NOT_OK  0xA6

/******************************************************************************/
/* ERROR IDS for AVS COMDIA interfaces                                        */
/******************************************************************************/
/* This is a offset avsid will be added */
#define DCM_E_DID_AVS_COMDIA_SETNOERRET      0x00
/* This is a offset avsid will be added */
#define DCM_E_DID_AVS_COMDIA_STORENOERRET    0x50
/*************************************************/
#define DCM_E_DID_AVS_COMDIA_GETTER             0xC0
#define DCM_E_DID_AVS_COMDIA_SETTER             0xC1
#define DCM_E_DID_AVS_COMDIA_STORE              0xC2
#define DCM_E_DID_AVS_COMDIA_GETTER_CONFIGERROR 0xC3
#define DCM_E_DID_AVS_COMDIA_NRCRANGE           0xC4


/* Memlay Interface for NvM first initialization */
enum DcmDspUds_DID_NvMFirstInit
{
    DCMDSPUDS_DID_NVMFIRSTINIT_CHECK_CALIBID_e = 0,
    DCMDSPUDS_DID_NVMFIRSTINIT_POLL_NVM_e,
    DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e
};


enum DcmDspUDS_DID_NvM_readWriteState
{
    DcmDspUDS_DID_NvM_Init_e = 0,
    DcmDspUDS_DID_NvM_ReadWriteBlock_e,
    DcmDspUDS_DID_NvM_PollStatus_e,
    DcmDspUDS_DID_NvM_ReadWriteSuccess_e,
    DcmDspUDS_DID_NvM_Error_e
};

typedef struct
{
  NvM_BlockIdType blockId; /* The NVM-Block ID for this DID */
  uint8* data; /* Pointer to the data for this DID */
  uint8 length; /* number of bytes in the array to which "data" points */
  enum DcmDspUDS_DID_NvM_readWriteState readWriteState_en; /* init to Init_e always */
  uint16 functionCallCounter; /* counter for the number of calls, init 0 always */
} DcmDspUDS_DID_NvM_Config_t;


/**
 ***************************************************************************************************
 * DcmDspUds_Did_chkIsoNRCRange - Checks ISO NRC Range and return it.
 *
 * If not add the customer specific switch case here *
 *
 * This function checks ISO NRC Range and return it.
 *
 * \param
 *          AVS_errorReason_t  avsErrorReason    : Errorcode received from AVS
 *
 * \retval
 *          Dcm_NegativeResponseCodeType         : if avsErrorReason is in ISO-Range then return ISO-Range,
 *                                                 if not add customer specific switch case and return a customer specific value.
 *
 *
 ***************************************************************************************************
 */
Dcm_NegativeResponseCodeType DcmDspUds_Did_chkIsoNRCRange(AVS_errorReason_t avsErrorReason);



/**
 * a function swapping two bytes at the position xValue_pu8. The address needs not to be alligned.
 */
FUNC(void,DCM_CODE) DcmDspUds_DID_SwapBytes16( P2VAR(uint8, AUTOMATIC, DCM_INTERN_DATA) xValue_pu8);
/**
 * a function swapping four bytes at the position xValue_pu8. The address needs not to be alligned.
 */
FUNC(void,DCM_CODE) DcmDspUds_DID_SwapBytes32( P2VAR(uint8, AUTOMATIC, DCM_INTERN_DATA) xValue_pu8);


/**
 * A general function to read a signal of DiagInf into the communication buffer
 */
FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_DID_ReadSignal(uint8* Data, Signals_Num_t signalNumber);

/**
 * A general function to set an ATS with a two byte value.
 * Hint: The conversion from uint16 to sint16 is performed in this function.
 */
Std_ReturnType DcmDspUds_DID_SetActVal_u16(uint8 numActrID_u8, uint16 dValue_u16, Dcm_NegativeResponseCodeType * errorCode_pu8);

/**
 * A general function to set an ATS with a one byte value.
 */
Std_ReturnType DcmDspUds_DID_SetActVal_u8(uint8 numActrID_u8, uint8 dValue_u8, Dcm_NegativeResponseCodeType * errorCode_pu8);

/**
 * A general function to disable an actuator value (ATS)
 */
Std_ReturnType DcmDspUds_DID_DisableActVal(uint8 numActrID_u8, Dcm_NegativeResponseCodeType * errorCode_pu8);

/**
 * A general function to read the current value of an ATS (one byte)
 */
Std_ReturnType DcmDspUds_DID_ReadActVal_u8(uint8 numActrID_u8, uint8 * Data);

/**
 * * A general function to read the current value of an ATS (two byte)
 */
Std_ReturnType DcmDspUds_DID_ReadActVal_u16(uint8 numActrID_u8, uint8 * Data);

/**
 * * A general function to freeze current state of ATS (one byte)
 */

Std_ReturnType DcmDspUds_DID_FrzCurState_u8(uint8 numActrID_u8, Dcm_NegativeResponseCodeType* errorCode_pu8);

/**
 * * A general function to freeze current state of ATS (two byte)
 */
Std_ReturnType DcmDspUds_DID_FrzCurState_u16(uint8 numActrID_u8, Dcm_NegativeResponseCodeType* errorCode_pu8);

/**
 * * A general function to reset to default for ATS
 */
Std_ReturnType DcmDspUds_DID_ResetToDefault(uint8 numActrID_u8, Dcm_NegativeResponseCodeType * errorCode_pu8);

/**
 ***************************************************************************************************
 * DcmDspUds_DID_ResetActVal - Utility for Disable replacement of actuator value without feedback
 * to tester
 ***************************************************************************************************
 */
LOCAL_INLINE void DcmDspUds_DID_ResetActVal(uint8 numActrID_u8);
LOCAL_INLINE void DcmDspUds_DID_ResetActVal(uint8 numActrID_u8)
{
    /* Disable actuator value: */
    PARAM_UNUSED(ATS_SetIntvValEx(0, FALSE, numActrID_u8, FALSE));
}



/**
 ***************************************************************************************************
 * DcmDspUds_DID_GetAvsId - Utility for Read adjustment value
 *
 ***************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_GetAvsId(AVS_Id_t idAdjVal, uint16 expNumBytes_u16, uint8 * data_pu8);


/**
 ***************************************************************************************************
 * DcmDspUds_DID_SetAvsId - Utility for setting adjustment value
 *
 ***************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_SetAvsId(AVS_Id_t idAdjVal, uint16 numSrcBytes_u16, uint8 * srcBuf_pu8, Dcm_NegativeResponseCodeType * errorCode_pu8 );


/**
 ***************************************************************************************************
 * DcmDspUds_DID_StoreAvsId -  Utility for set and store adjustment values
 *
 ***************************************************************************************************
 */

Std_ReturnType DcmDspUds_DID_StoreAvsId(AVS_Id_t idAdjVal, uint16 numSrcBytes_u16, uint8 * srcBuf_pu8, Dcm_NegativeResponseCodeType * errorCode_pu8);



Std_ReturnType DcmDspUDS_DID_NvM_Read(DcmDspUDS_DID_NvM_Config_t* nvmConfig, uint8 * Data);

Std_ReturnType DcmDspUDS_DID_NvM_Write(DcmDspUDS_DID_NvM_Config_t* nvmConfig, uint8 * Data, Dcm_NegativeResponseCodeType * errorCode_pu8);

/**
 ****************************************************************************************************
 * A function to init messages after protokoll change, is called by DcmAppl_DcmStartProtocol();
 *
 ****************************************************************************************************
 */
void DcmDspUds_DID_Init(void);



#endif /* DCMDSPUDS_DID_H_ */
