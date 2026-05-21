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

#include "DcmDspUDS_DID.h"

#if(DCM_DSP_UDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if (DCM_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)

#include "rba_memlay.h"
#include "rba_Memlay_IbChk.h"
#include "rte_dcm.h"            /* For Dcm_GetSesCtrlType() */
#include "rba_BswSrv.h"
#include "Mcu.h"
#include "Det.h"
/* */
#if (RBA_MEMLAY_IBCHK_MAX_NUMMER > 13)
#error The number of bits returned for the DIDs F1F2 and F1F3 needs to be adapted in the configuration to match to longest possible DID length.
#endif

/* Memlay Interface for time consuming functions */
#define     DCMDSPUDS_DID_REQUESTIBCHK_INACTIVE 0
#define     DCMDSPUDS_DID_REQUESTIBCHK_REQUESTED 1
#define     DCMDSPUDS_DID_REQUESTIBCHK_PERFORMED 2
// implicit initialisation of Message DcmDspUds_DID_requestIBChk = DCMDSPUDS_DID_REQUESTIBCHK_INACTIVE done by the system

/* States for Check in NvMROM */
#define     DCMDSPUDS_DID_CALIBID_CHK_TRY_READ_RAM_BLOCK 10
#define     DCMDSPUDS_DID_CALIBID_CHK_WRITE_TO_NVM 20
#define     DCMDSPUDS_DID_CALIBID_CHK_FINISHED 30

/* start state */
static enum DcmDspUds_DID_NvMFirstInit DcmDspUds_DID_NvMFirstInit_en = DCMDSPUDS_DID_NVMFIRSTINIT_CHECK_CALIBID_e;
/* next state */
static enum DcmDspUds_DID_NvMFirstInit DcmDspUds_DID_NvMFirstInit_NextState_en;
/* pointer to current blockin EEP */
static DcmDspUDS_DID_NvM_Config_t *currentConfigBlockPtr;

void DcmDspUds_DID_NvMFirstInit_Write(DcmDspUDS_DID_NvM_Config_t* currentBlock, enum DcmDspUds_DID_NvMFirstInit NextState_en);
static void DcmDspUds_DID_u32ToByteBuffer(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data, uint32 value);


/**
 * The RAM for the VIN
 */
uint8 DcmDspUds_DID_VIN_a[DCMDSPUDS_DID_VIN_LEN];
const uint8 DcmDspUds_DID_VIN_ca[DCMDSPUDS_DID_VIN_LEN] = {0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F};

/**
 * The RAM-BLOCK for CALIBID
 */
uint8 DcmDspUds_DID_CALIBID_a[DCMDSPUDS_DID_CALIBID_LEN];


/**
 * Config for the CALIBID DID 0xF182
 */
static DcmDspUDS_DID_NvM_Config_t DcmDspUDS_CALIBID_nvmConfig =
{
NvMConf_NvMBlockDescriptor_DCM_CALIBID, /* The NVM-Block ID */
DcmDspUds_DID_CALIBID_a, /* Pointer to RAM */
DCMDSPUDS_DID_CALIBID_LEN, /* Length */
DcmDspUDS_DID_NvM_Init_e, /* init to Init_e always */
0 /* read function was not called by now */
};

/**
 * Config for the VIN DID 0xF190
 */
static DcmDspUDS_DID_NvM_Config_t DcmDspUDS_VIN_nvmConfig =
{
NvMConf_NvMBlockDescriptor_DCM_VIN, /* The NVM-Block ID */
DcmDspUds_DID_VIN_a, /* Pointer to RAM */
DCMDSPUDS_DID_VIN_LEN, /* Length */
DcmDspUDS_DID_NvM_Init_e, /* init to Init_e always */
0 /* read function was not called by now */
};

/**
 * The Function configured for the read operation of DID F190
 */

Std_ReturnType DcmDspUds_DID_VIN_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    Std_ReturnType retVal = E_NOT_OK;
    retVal = DcmDspUDS_DID_NvM_Read(&DcmDspUDS_VIN_nvmConfig, Data);
    /* Below code is only for testing Remember NRC code and no customer project should take this as reference */
    if(retVal == E_OK)
    {
        if((*Data) == 0x4f)
		{
			DcmDspUDS_DID_RememberNRC(DCM_E_CONDITIONSNOTCORRECT);
			retVal = E_NOT_OK;
		}
		else if((*Data) == 0x5f)
		{
			DcmDspUDS_DID_RememberNRC(DCM_E_GENERALREJECT);
			retVal = E_NOT_OK;
		}
		else
		{

		}
    }
    else
    {

    }
    return retVal;
}

Std_ReturnType DcmDspUds_DID_VIN_Write(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data, P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
    return DcmDspUDS_DID_NvM_Write(&DcmDspUDS_VIN_nvmConfig,Data,ErrorCode);
}


/**************************************************************************************************************************/
/* 0xF182 CALID -> CALIBRATION IDENTIFICATIONS DATA from "SAE J1979-DA", no ISO14229 spec. so I use cust. spec. DID 0xF182
* Read the CALID: 0xF182
* DCM_E_PENDING shall never be send. The data need to be copyied from a RAM-mirror or from a calibration label immediately within this function call.
* E_NOT_OK: CALID is not available
* E_OK: CALID was written to the pointer to which "data" points with exactly the length as returned by
* Exactly as many bytes as returned by sizeof(CALIBID) will be written
* CALID shall report up to 16 printable ASCII characters.
* Padding is not performed for this interface since this is protocol specific.
*/
Std_ReturnType DcmDspUds_DID_CALID_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    rba_BswSrv_MemCopy8(Data,CALIBID,sizeof(CALIBID));
    return E_OK;
}







/**************************************************************************************************************************/
/**************************** repairShopCodeOrTesterSerialNumberDataIdentifier DID F198 ***********************************/
/*** RSCOTSN is 10 Byte long, read-write, ASCII, Replace Value is 0x20  ***************************************************/
/**************************************************************************************************************************/
/**
 * The RAM for the RSCOTSN: repairShopCodeOrTesterSerialNumberDataIdentifier F198
 */
uint8 DcmDspUds_DID_RSCOTSN_a[DCMDSPUDS_DID_RSCOTSN_LEN];
const uint8 DcmDspUds_DID_RSCOTSN_ca[DCMDSPUDS_DID_RSCOTSN_LEN]={0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20};

/**
 * Config for the RSCOTSN: repairShopCodeOrTesterSerialNumberDataIdentifier F198
 */
static DcmDspUDS_DID_NvM_Config_t DcmDspUDS_RSCOTSN_nvmConfig =
{ NvMConf_NvMBlockDescriptor_DCM_RSCOTSN, /* The NVM-Block ID */
DcmDspUds_DID_RSCOTSN_a, /* Pointer to RAM */
DCMDSPUDS_DID_RSCOTSN_LEN, /* Length */
DcmDspUDS_DID_NvM_Init_e, /* init to Init_e always */
0 /* read function was not called by now */
};

/**
 * The Function configured for the read operation of DID F198
 */
Std_ReturnType DcmDspUds_DID_RSCOTSN_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    //mba2si: "Dcm_GetVin(Data);" is only testcode to get VIN as OBD service via 0xF198 RSCOTSN.
    //Dcm_GetVin(Data);
    return DcmDspUDS_DID_NvM_Read(&DcmDspUDS_RSCOTSN_nvmConfig, Data);
}

/**************************************************************************************************************************/
/*********************************   programmingDateDataIdentifier F199   *************************************************/
/*** PD is 8 Byte long, read-write, ASCII, Replace Value is 0x20  *********************************************************/
/**************************************************************************************************************************/
/**
 * The RAM for the PD: programmingDateDataIdentifier F199
 */
uint8 DcmDspUds_DID_PD_a[DCMDSPUDS_DID_PD_LEN];
const uint8 DcmDspUds_DID_PD_ca[DCMDSPUDS_DID_PD_LEN]={0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20};

/**
 * Config for the PD: programmingDateDataIdentifier F199
 */
static DcmDspUDS_DID_NvM_Config_t DcmDspUDS_PD_nvmConfig =
{ NvMConf_NvMBlockDescriptor_DCM_PD,/* The NVM-Block ID */
DcmDspUds_DID_PD_a, /* Pointer to RAM */
DCMDSPUDS_DID_PD_LEN, /* Length */
DcmDspUDS_DID_NvM_Init_e, /* init to Init_e always */
0 /* read function was not called by now */
};

/**
 * The Function configured for the read operation of DID F199
 */
Std_ReturnType DcmDspUds_DID_PD_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    return DcmDspUDS_DID_NvM_Read(&DcmDspUDS_PD_nvmConfig, Data);
}

/**************************************************************************************************************************/
/* F186 ActiveDiagnosticSessionDataIdentifier */

Std_ReturnType DcmDspUds_DID_ADSDID_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal;
    VAR(Dcm_SesCtrlType,AUTOMATIC) SessId;

    /* get current active session Id */
    retVal = Dcm_GetSesCtrlType(&SessId);

    /* and copy it to the response buffer if no error was returned */
    if(retVal == E_OK)
    {
        Data[0] = (uint8)SessId;
    }

    return retVal;
}

/**************************************************************************************************************************/
/* F196 EROTANDID -> exhaustRegulationOrTypeApprovalNumberDataIdentifier
* Read the EROTAN: 0xF196
* DCM_E_PENDING shall never be send. The data need to be copyied from a RAM-mirror or from a calibration label immediately within this function call.
* E_NOT_OK: EROTAN is not available
* E_OK: EROTAN was written to the pointer to which "data" points with exactly the length as returned by Dcm_GetEROTANLength.
* Exactly as many bytes as returned by Dcm_GetEROTANLength will be written
* EROTAN shall report up to 17 printable ASCII characters.
* Padding is not performed for this interface since this is protocol specific.
*/
Std_ReturnType DcmDspUds_DID_EROTAN_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    rba_BswSrv_MemCopy8(Data,EROTAN,sizeof(EROTAN));
    return E_OK;
}

/**************************************************************************************************************************/
/* F1F0 System Supplier CB Identification */

Std_ReturnType DcmDspUds_DID_SSCBIdentification_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr;
    Std_ReturnType retVal=E_NOT_OK;
    if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_CB0_SUBID,RBA_CBCONF_VERSION_ID,&InfTab_EntryPtr)==E_OK)
    {
        uint32 i;
        uint8 * temp_p;
        uint16 len=InfTab_EntryPtr->xInfTabLenght_u16;
        if (len>RBA_CBCONF_VERSION_ID_MAX_LENGTH)
        {
            len = RBA_CBCONF_VERSION_ID_MAX_LENGTH;
        }
        temp_p=InfTab_EntryPtr->adrInfTabCont_pv;
        for (i = 0; i < len; i++)
        {
            Data[i] = temp_p[i];
        }
        retVal=E_OK;
    }
    return retVal;
}

Std_ReturnType DcmDspUds_DID_SSCBIdentification_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA)DidLength)
{
    Std_ReturnType retVal=E_NOT_OK;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr;
    if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_CB0_SUBID,RBA_CBCONF_VERSION_ID,&InfTab_EntryPtr)==E_OK)
    {
        *DidLength=InfTab_EntryPtr->xInfTabLenght_u16;
        if (*DidLength>RBA_CBCONF_VERSION_ID_MAX_LENGTH)
        {
            *DidLength=RBA_CBCONF_VERSION_ID_MAX_LENGTH;
        }
        *DidLength=(*DidLength)<<3u; /* Convert bytes to bits */
        retVal=E_OK;
    }
    return retVal;
}

/**************************************************************************************************************************/
/* F1F1 System Supplier BootCtrl Identification*/
Std_ReturnType DcmDspUds_DID_SSBootCtrlIdentification_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr;
    Std_ReturnType retVal = E_NOT_OK;
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, RBA_MEMLAY_BOOTCTRL_VERSION, &InfTab_EntryPtr))
    {
        uint32 i;
        uint8* dataPtr;
        dataPtr = (uint8*) InfTab_EntryPtr->adrInfTabCont_pv;
        for (i = 0; i < InfTab_EntryPtr->xInfTabLenght_u16; i++)
        {
            Data[i] = dataPtr[i];
        }
        retVal = E_OK;
    }
    return retVal;
}

Std_ReturnType DcmDspUds_DID_SSBootCtrlIdentification_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA)DidLength)
{
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr;
    Std_ReturnType retVal = E_NOT_OK;
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, RBA_MEMLAY_BOOTCTRL_VERSION, &InfTab_EntryPtr))
    {
        *DidLength = (uint16) (InfTab_EntryPtr->xInfTabLenght_u16 << 3u);
        retVal = E_OK;
    }
    return retVal;
}

/**************************************************************************************************************************/
/* F1F2 System Supplier TypTeile Numbers of all valid Infoblocks -> creates varying length depending on available blocks */
/* Length configuration in arxml: (10 Bytes per TTNr +  1 Byte Block ID) * RBA_MEMLAY_IBCHK_MAX_NUMMER * 8 ==> length in bits */

Std_ReturnType DcmDspUds_DID_SSInfoBlockTTNumbers_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    Std_ReturnType retVal;
    if (DcmDspUds_DID_IBChkRequest() == E_OK)
    {

        uint32 i;
        uint32 insertPosition = 0;

        for (i = 0; i < RBA_MEMLAY_IBCHK_MAX_NUMMER; i++)
        {
            if ((rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkState_u32 != 0) && (rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkError_u32 == 0))
            {
                uint32 j;
                rba_MemLay_IB_InfoBlk_tst *infoBlockPtr;
                infoBlockPtr = (rba_MemLay_IB_InfoBlk_tst*) rba_MemLay_IbChk_ResultTable_st[i].adrTestBlkStart_u32;
                Data[insertPosition] = (uint8) rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkID_u32;
                insertPosition++;

                for (j = 0; j < sizeof(infoBlockPtr->TTNr_u8); j++)
                {
                    Data[insertPosition] = infoBlockPtr->TTNr_u8[j];
                    insertPosition++;
                }
            }
        }

        retVal = E_OK;
    }
    else
    {
        retVal = DCM_E_PENDING;
    }
    return retVal;

}

Std_ReturnType DcmDspUds_DID_SSInfoBlockTTNumbers_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA)DidLength)
{
    Std_ReturnType retVal;
    if (DcmDspUds_DID_IBChkRequest() == E_OK)
    {

        uint32 i;
        uint32 lengthInByte = 0;
        for (i = 0; i < RBA_MEMLAY_IBCHK_MAX_NUMMER; i++)
        {
            if ((rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkState_u32 != 0) && (rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkError_u32 == 0))
            {
                rba_MemLay_IB_InfoBlk_tst *infoBlockPtr;
                infoBlockPtr = (rba_MemLay_IB_InfoBlk_tst*) rba_MemLay_IbChk_ResultTable_st[i].adrTestBlkStart_u32;
                lengthInByte += sizeof(infoBlockPtr->TTNr_u8) + 1;
            }
        }
        *DidLength = (uint16) (lengthInByte << 3);
        retVal = E_OK;
    }
    else
    {
        retVal = DCM_E_PENDING;
    }
    return retVal;

}

/**************************************************************************************************************************/
/* F1F3 System Supplier  Infoblock test results-> creates varying length depending on available blocks */
/* Length configuration in arxml: (12 Bytes per IB Info +  1 Byte Block ID) * RBA_MEMLAY_IBCHK_MAX_NUMMER * 8 ==> length in bits */

static void DcmDspUds_DID_u32ToByteBuffer(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data, uint32 value)
{
    Data[0] = (uint8)((value & 0xFF000000) >> 24);
    Data[1] = (uint8)((value & 0x00FF0000) >> 16);
    Data[2] = (uint8)((value & 0x0000FF00) >> 8);
    Data[3] = (uint8)((value & 0x000000FF));
}

Std_ReturnType DcmDspUds_DID_SSInfoBlockTestResults_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
    Std_ReturnType retVal;
    if (DcmDspUds_DID_IBChkRequest() == E_OK)
    {

        uint32 i;
        uint32 insertPosition = 0;
        for (i = 0; i < RBA_MEMLAY_IBCHK_MAX_NUMMER; i++)
        {
            if (rba_MemLay_IbChk_ResultTable_st[i].adrTestBlkStart_u32 != 0)
            {
                Data[insertPosition] = (uint8) rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkID_u32;
                insertPosition++;

                DcmDspUds_DID_u32ToByteBuffer(&Data[insertPosition], rba_MemLay_IbChk_ResultTable_st[i].adrTestBlkStart_u32);
                insertPosition += 4;
                DcmDspUds_DID_u32ToByteBuffer(&Data[insertPosition], rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkState_u32);
                insertPosition += 4;
                DcmDspUds_DID_u32ToByteBuffer(&Data[insertPosition], rba_MemLay_IbChk_ResultTable_st[i].flgTestBlkError_u32);
                insertPosition += 4;
            }
        }
        retVal = E_OK;
    }
    else
    {
        retVal = DCM_E_PENDING;
    }
    return retVal;

}

Std_ReturnType DcmDspUds_DID_SSInfoBlockTestResults_ReadDataLength(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA)DidLength)
{
    Std_ReturnType retVal;
    if (DcmDspUds_DID_IBChkRequest() == E_OK)
    {
        uint32 i;
        uint32 lengthInByte = 0;
        for (i = 0; i < RBA_MEMLAY_IBCHK_MAX_NUMMER; i++)
        {
            if (rba_MemLay_IbChk_ResultTable_st[i].adrTestBlkStart_u32 != 0)
            {
                lengthInByte += 13;
            }
        }
        *DidLength = (uint16) (lengthInByte << 3);
        retVal = E_OK;
    }
    else
    {
        retVal = DCM_E_PENDING;
    }
    return retVal;
}

/**
 * Request the calculation of the rba_MemLay_IbChk_ResultTable_st based on the current flash memory content
 * @return
 * Returns: @retval E_OK Calculation finished
 *          @retval DCM_E_PENDING Calculation takes more time
 */
Std_ReturnType DcmDspUds_DID_IBChkRequest(void)
{
    if (DcmDspUds_DID_requestIBChk == DCMDSPUDS_DID_REQUESTIBCHK_INACTIVE)
    {
        DcmDspUds_DID_requestIBChk = DCMDSPUDS_DID_REQUESTIBCHK_REQUESTED;
        return DCM_E_PENDING;
    }
    else if (DcmDspUds_DID_requestIBChk == DCMDSPUDS_DID_REQUESTIBCHK_PERFORMED)
    {
        /*once ib check is done then there is no need to do it one more time. */
        //DcmDspUds_DID_requestIBChk = DCMDSPUDS_DID_REQUESTIBCHK_INACTIVE;
        return E_OK;
    }
    else /* (DcmDspUds_DID_requestIBChk==DCMDSPUDS_DID_REQUESTIBCHK_REQUESTED) */
    {
        return DCM_E_PENDING;
    }
}

/**
 * This function is a temporary solotion for missing NvM_FirstInit.
 *
 * We use as example CALIBID.
 * CALIBID is a calibrationlabel but it must be read from CB also.
 * If CB is avtive in programming Session CB don't has access to calibrationlabel and so
 * CALIBID must be stored in NvM from drive-SW.
 *
 * We check first the RAM-Block, if NvM_ReadAll is able to restore CALIBID the RAM Block is not 0. Do nothing.
 * -> If RAM Block is 0 than perfom NvM_WriteBlock and store calibrationlabel CALIBID to NvM.
 *
 * You can add easy more Blocks to this function add for this in DcmDspUds_DID_NvMFirstInit the new states.
 *
 * Important see NvM-konfiguration from CALIBID to have same behaviour
 *
 */
void DcmDspUds_DID_NvMFirstInit_bg(void)
{

    uint8 DcmDspUds_DID_NvMRamBlockValid = TRUE;
    uint16 loop_u16;

    //For testing  how fast NvM reads and writes
    //TODO:3.9.2013 mba2si. Delete this, it's only for testing
    static uint32 dcmdspuds_timer_start = 0;
    static uint32 dcmdspuds_timer_stop  = 0;

    /* if check for NvMFirstInit was not done, do it now */
    if (DcmDspUds_DID_NvMFirstInit_en != DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e)
    {
        //For testing  how fast NvM reads and writes
        //TODO:3.9.2013 mba2si. Delete this, it's only for testing
        if (dcmdspuds_timer_start == 0)
        {
            dcmdspuds_timer_start = Mcu_Rb_GetTIM0;
        }
        ///////////////////////////////////////////////////////////

        /***********************************************************************************************/
        /********** state for polling nvm result *******************************************************/
        /***********************************************************************************************/

        /***********************************************************************************************/
        /* this state is set after every read or write command to NVM                                  */
        /* after successfull result next state is set                                                  */
        if (DcmDspUds_DID_NvMFirstInit_en == DCMDSPUDS_DID_NVMFIRSTINIT_POLL_NVM_e)
        {
            VAR(NvM_RequestResultType, AUTOMATIC) requestResult;
            /* request result */
            if (NvM_GetErrorStatus(currentConfigBlockPtr->blockId, &requestResult) == E_OK)
            {
                if (requestResult == NVM_REQ_PENDING)
                {
                    /* Wait for NVM*/
                }
                else if (requestResult == NVM_REQ_OK)
                {
                    /* set next state */
                    DcmDspUds_DID_NvMFirstInit_en = DcmDspUds_DID_NvMFirstInit_NextState_en;
                    //For testing  how fast NvM reads and writes
                   //TODO:3.9.2013 mba2si. Delete this, it's only for testing
                   if (dcmdspuds_timer_stop == 0)
                   {
                       dcmdspuds_timer_stop = Mcu_Rb_GetTIM0;
                   }
                   ///////////////////////////////////////////////////////////
                }
                else
                {
                    /* error case, add NvM result from  NvM_GetErrorStatus with offset DCM_E_DID_NVM_GETERRORSTATUS */
                    /* make DET Entry and avoiding MISRA Warning */
                    PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, (uint8)(DCM_E_DID_NVM_GETERRORSTATUS + requestResult)));
                    /* Give up for this operation cycle*/
                    DcmDspUds_DID_NvMFirstInit_en = DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e;

                }
            }
            else
            {
                /* error case, NvM_GetErrorStatus return E_NOT_OK, NvM is not isInitialized or ...., please have a look into NvM */
                /* Error: DET Entry and avoiding MISRA Warning */
                PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, DCM_E_DID_NVM_GETERRORSTATUS_NOT_OK));
                /* Give up for this operation cycle*/
                DcmDspUds_DID_NvMFirstInit_en = DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e;
            }
        }

        /***********************************************************************************************/
        /********** Perform Checks                       ***********************************************/
        /***********************************************************************************************/

        /***********************************************************************************************/
        /* check CALIBID RAM-Block, if differences between NvM RAM Block and CALIBID perform DcmDspUds_DID_NvMFirstInit_Write     */
        if (DcmDspUds_DID_NvMFirstInit_en == DCMDSPUDS_DID_NVMFIRSTINIT_CHECK_CALIBID_e)
        {
            /*
             * Check RAM-Block after NvM_ReadAll()
             * if differences between NvM RAM Block and CALIBID write calibration label CALIBID via NvM to EEP
             * */
            for (loop_u16 = 0; loop_u16 < DcmDspUDS_CALIBID_nvmConfig.length; loop_u16++)
            {
                /* loop over all RAM Blocks and CALIBID elements and check */
                /* CALIBID is defined as array */
                if (DcmDspUDS_CALIBID_nvmConfig.data[loop_u16] != CALIBID[loop_u16])
                {   // one value is diffrent, clear marker and jump out, NvM_Write nessary
                    DcmDspUds_DID_NvMRamBlockValid = FALSE;
                    break;
                }
                else
                {
                    /* set next state, if more RAM Blocks has to be checked set to next RAM Block DCMDSPUDS_DID_NVMFIRSTINIT_CHECK_.... */
                    DcmDspUds_DID_NvMFirstInit_en = DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e;
                    /* For testing  how fast NvM reads and writes */
                    /* TODO:3.9.2013 mba2si. Delete this, it's only for testing */
                    if (dcmdspuds_timer_stop == 0)
                    {
                        dcmdspuds_timer_stop = Mcu_Rb_GetTIM0;
                    }
                }
            }

            if(!DcmDspUds_DID_NvMRamBlockValid)
            {
                /* Init the RAM Block with content fof calibrationlabel CALIBID, RAM Block data will be written to EEP */
                rba_BswSrv_MemCopy8(DcmDspUds_DID_CALIBID_a,CALIBID,sizeof(CALIBID));
                /* write and set next state, if more RAM Blocks has to be checked set the next RAM Block DCMDSPUDS_DID_NVMFIRSTINIT_CHECK_.... */
                DcmDspUds_DID_NvMFirstInit_Write(&DcmDspUDS_CALIBID_nvmConfig, DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e);
            }
        }
        else
        {
            /* something went wrong, stop initialization */
            DcmDspUds_DID_NvMFirstInit_NextState_en = DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e;
        }
    }
}

/**
 *
 */
void DcmDspUds_DID_NvMFirstInit_Write(DcmDspUDS_DID_NvM_Config_t* currentBlock, enum DcmDspUds_DID_NvMFirstInit NextState_en)
{
    currentConfigBlockPtr = currentBlock;

    /* write current block */
    if (NvM_WriteBlock(currentConfigBlockPtr->blockId, NULL_PTR) == E_OK)
    {

        DcmDspUds_DID_NvMFirstInit_en = DCMDSPUDS_DID_NVMFIRSTINIT_POLL_NVM_e; /* -> poll nvm */
        DcmDspUds_DID_NvMFirstInit_NextState_en = NextState_en; /* save next state, is set after nvm polling */
    }
    /* error */
    else
    {
        /* this state should never entered, set DET-Error*/
        /* give up for this operation cycle */
        DcmDspUds_DID_NvMFirstInit_en = DCMDSPUDS_DID_NVMFIRSTINIT_DONE_e;
        /* Error: DET Entry and avoiding MISRA Warning */
        PARAM_UNUSED(Det_ReportError(DCM_MODULE_ID, DCM_INSTANCE_ID, DCM_DID_ID, DCM_E_DID_NVMFIRSTINIT_WRITE));
    }
}

void DcmDspUds_DID_bg(void)
{
  uint8 loopctr_u8;
  if (DcmDspUds_DID_requestIBChk == DCMDSPUDS_DID_REQUESTIBCHK_REQUESTED)
  {
    for (loopctr_u8 = 0; loopctr_u8 < RBA_MEMLAY_IBCHK_MAX_NUMMER; loopctr_u8++)
    {
      rba_MemLay_IbChk_ResultTable_st[loopctr_u8].flgTestBlkID_u32=0;
      rba_MemLay_IbChk_ResultTable_st[loopctr_u8].adrTestBlkStart_u32=0;
      rba_MemLay_IbChk_ResultTable_st[loopctr_u8].flgTestBlkState_u32=0;
      rba_MemLay_IbChk_ResultTable_st[loopctr_u8].flgTestBlkError_u32=0;
    }
    rba_MemLay_IbChk(RBA_MEMLAY_IBCHK_BOOT_TIME);
    DcmDspUds_DID_requestIBChk = DCMDSPUDS_DID_REQUESTIBCHK_PERFORMED;
  }
}


/***************************************************************************************************************/
/***************************************************************************************************************/
/* Interface to DiaBas                                                                                         */
/***************************************************************************************************************/
/***************************************************************************************************************/

/**
 * Read the VIN 0xF190
 * E_NOT_OK: VIN is not available / VIN was not written
 * E_OK: VIN was written to the pointer to which "data" points.
 * Exactly 17 Bytes will be written.
 * DCM_E_PENDING shall never be send. The data need to be copyied from a RAM-mirror immediatly in the same time slot
 * If the data are not availilabe return E_NOT_OK immediatly
 * Each of the 17 characters in each VIN shall be one of the letters in the set:
 * [ABCDEFGHJKLMNPRSTUVWXYZ] ($41 - $48, $4A - $4E, $50, $52 - $5A), or a numeral in the set: [0123456789] ($30 - $39).
 */
Std_ReturnType Dcm_GetVin(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)data)
{
    rba_BswSrv_MemCopy8(data,DcmDspUds_DID_VIN_a,DCMDSPUDS_DID_VIN_LEN);
    return E_OK;
}

/**
 * Read the length of the EROTAN 0xF196
 * The length needs to be returned immediatly.
 * The length shall not exceed 17 Bytes  */

uint8 Dcm_GetEROTANLength(void)
{
    return sizeof(EROTAN);
}
/**
 * Read the EROTAN: 0xF196
 * DCM_E_PENDING shall never be send. The data need to be copyied from a RAM-mirror or from a calibration label immediately within this function call.
 * E_NOT_OK: EROTAN is not available
 * E_OK: EROTAN was written to the pointer to which "data" points with exactly the length as returned by Dcm_GetEROTANLength.
 * Exactly as many bytes as returned by Dcm_GetEROTANLength will be written
 * EROTAN shall report up to 17 printable ASCII characters.
 * Padding is not performed for this interface since this is protocol specific.
 */
Std_ReturnType Dcm_GetEROTAN(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)data)
{
    rba_BswSrv_MemCopy8(data,EROTAN,sizeof(EROTAN));
    return E_OK;
}

/**
 * Read the number of CALIBIDS available in DCM (UDS name: ADIDID 0xF182)
 */
uint8 Dcm_GetNumOfCALIBIDs(void)
{
    return 1;
}

/**
 * Read the length of the CALIBID denoted by the idNumber
 * The length needs to be returned immediatly.
 * The length shall not exceed 16 Bytes
 * The parameter idNumber shall be in the range of 0 to Dcm_GetNumOfCALIBIDs()-1
 */
uint16 Dcm_GetCALIBIDLength(uint8 idNumber)
{
    uint16 retVal;
    if (idNumber == 0)
    {
        retVal = sizeof(CALIBID);
    }
    else
    {
        retVal = 0;
    }
    return retVal;
}

/**
 * Read the CALIBID: (UDS name: ADIDID 0xF182)
 * DCM_E_PENDING shall never be send. The data need to be copyied from a RAM mirror or calibration label immediately within this function call.
 * Exactly as many bytes as returned by Dcm_GetCALIBIDLength(idNumber)will be written for the function call to Dcm_GetCALIBID(idNumber, *data) to the address data is pointing to
 * Dcm_GetCALIBID shall report up to 16 printable ASCII characters.
 * Padding is not performed for this interface since this is protocol specific.
 * E_NOT_OK: CALIBID is not available
 * E_OK: CALIBID was written to the pointer to which "data" points.
 */
Std_ReturnType Dcm_GetCALIBID(uint8 idNumber, P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)data)
{
    Std_ReturnType retVal=E_NOT_OK;
    if (idNumber==0)
    {
        rba_BswSrv_MemCopy8(data,CALIBID,sizeof(CALIBID));
        retVal=E_OK;
    }
    return retVal;
}


/**
 * The Function configured for the read operation of DID 0x1004 -> rba_OsShell_Cntr20msTask
 */
Std_ReturnType DcmDspUds_DID_Cntr20msTask_Read(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{

    /* BigEndian */
    Data[0] = (uint8)(rba_OsShell_Cntr20msTask >> 8);
    Data[1] = (uint8)(rba_OsShell_Cntr20msTask);
    return (E_OK);
}



#endif
#endif

