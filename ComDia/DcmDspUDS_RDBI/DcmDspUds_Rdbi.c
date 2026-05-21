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
* $Namespace_:\Comp\Dcm$
* $Class_____:C$
* $Name______:DcmDspUds_Rdbi$
* $Variant___:AR40.10.0.0$
* $Revision__:8$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rdbi_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (Dcm_StRdbi_ten       ,DCM_VAR) Dcm_stRdbi_en;                  /* State of RDBI statemachine        */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint16             ,DCM_VAR) Dcm_RdbiReqDidNb_u16; /* Number of requested DIDs          */
VAR (uint16             ,DCM_VAR) Dcm_NumOfIndices_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint32            ,DCM_VAR) Dcm_TotalLength_u32;
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (Dcm_OpStatusType, DCM_VAR) Dcm_DspReadDidOpStatus_u8;  /* Variable to store the opstatus*/
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR (Dcm_DIDIndexType_tst,DCM_VAR) s_Dcm_idxRdbiDidIndexType_st; /*Store the index of DID of either Dcm_DidConfig or Dcm_DIDRangeCOnfig structure*/

#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"



#if ((DCM_CFG_DSP_NVRAM_ENABLED != DCM_CFG_OFF)&& ((DCM_CFG_RDBIPAGEDBUFFERSUPPORT == DCM_CFG_OFF)))
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(boolean      ,DCM_VAR) Dcm_flgNvmReadPending_b;
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#if((DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)||(DCM_CFG_LIMITRDBIRESPTOBUFSIZE != DCM_CFG_OFF))
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_MsgLenType,         DCM_VAR)  Dcm_DspRdbiMaxRespLen_u32;  /* Maximum Response length */
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_RdbiIni : Initialisation function for RDBI Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC (void,DCM_CODE) Dcm_Dsp_RdbiIni (void)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8;
    VAR(Std_ReturnType,AUTOMATIC) dataCondChkRetVal_u8;
    VAR(Std_ReturnType,AUTOMATIC) dataReadIfcRetVal_u8;
    P2CONST(Dcm_DIDConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrDidConfig;
    P2CONST(Dcm_DataInfoConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrSigConfig;
    P2CONST(Dcm_SignalDIDSubStructConfig_tst,AUTOMATIC, DCM_INTERN_DATA ) ptrControlSigConfig;

    /* Initialisation of local variables */
    dataCondChkRetVal_u8 = E_OK;
    dataReadIfcRetVal_u8 = E_OK;
    dataNegResCode_u8 = 0x0;
    ptrDidConfig =&Dcm_DIDConfig[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16];
    ptrSigConfig  = &Dcm_DspDataInfo_st[ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].idxDcmDspDatainfo_u16];
    ptrControlSigConfig = &Dcm_DspDid_ControlInfo_st[ptrSigConfig->idxDcmDspControlInfo_u16];

#if ((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#if((DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)||(DCM_CFG_DSP_READ_ASYNCH_FNC_ENABLED != DCM_CFG_OFF))
    /* If there are any PENDING operations */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if((Dcm_DspReadDidOpStatus_u8 == DCM_PENDING) && (Dcm_flgDspDidRangePending_b == FALSE))
    {
#if (DCM_CFG_DIDSUPPORT != DCM_CFG_OFF)
        /* If Asynchronous interfaces are used for this active Signal */
        if((ptrSigConfig->usePort == USE_DATA_ASYNCH_CLIENT_SERVER)    ||
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
            (ptrSigConfig->usePort == USE_DATA_RDBI_PAGED_FNC)         ||
#endif
            (ptrSigConfig->usePort == USE_DATA_ASYNCH_FNC))
        {
            /* If the Condition check operation is pending */
            if((Dcm_stRdbi_en == DCM_RDBI_GET_LENGTH) && (ptrControlSigConfig->adrCondChkRdFnc_cpv!=NULL_PTR))
            {
                /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                dataCondChkRetVal_u8 = (*(CondChkReadFunc2_pfct)(ptrControlSigConfig->adrCondChkRdFnc_cpv))(DCM_CANCEL, &dataNegResCode_u8);
            }
            /* If the Read operation is pending */
            if((Dcm_stRdbi_en == DCM_RDBI_GET_DATA)&&       \
               (ptrSigConfig->adrReadFnc_cpv!=NULL_PTR))
            {
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
                if(ptrSigConfig->usePort == USE_DATA_RDBI_PAGED_FNC)
                {
                    /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                    dataReadIfcRetVal_u8 = (*(ReadFunc9_ptr)(ptrSigConfig->adrReadFnc_cpv))(DCM_CANCEL,NULL_PTR,NULL_PTR,&dataNegResCode_u8);
                }
                else
#endif
                {
                    /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                    dataReadIfcRetVal_u8 = (*(ReadFunc2_ptr)(ptrSigConfig->adrReadFnc_cpv))(DCM_CANCEL,NULL_PTR);
                }

            }
        }
#endif
    }
#endif
#endif
#if (DCM_CFG_DIDRANGE_EXTENSION != DCM_CFG_OFF)
    /*Check if any pending operations*/
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if((Dcm_DspReadDidOpStatus_u8 == DCM_PENDING) && (Dcm_flgDspDidRangePending_b!=FALSE))
    {
        dataReadIfcRetVal_u8 = (Dcm_DIDRangeConfig_cast[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16].adrReadFnc_pfct) (s_Dcm_idxRdbiDidIndexType_st.dataRangeDid_16,NULL_PTR,DCM_CANCEL,NULL_PTR,&dataNegResCode_u8);
    }
#endif
    /* Set RDBI state machine to DCM_RDBI_IDLE */
    Dcm_stRdbi_en         = DCM_RDBI_IDLE;
    Dcm_StLenCalc_en      = DCM_LENCALC_STATUS_INIT;
    Dcm_GetDataState_en      = DCM_GETDATA_STATUS_INIT;
    Dcm_DidSignalIdx_u16 = 0x0;
    Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
#if ((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
	/*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_flgDspDidRangePending_b=FALSE;
#endif
#if ((DCM_CFG_DSP_NVRAM_ENABLED != DCM_CFG_OFF)&& ((DCM_CFG_RDBIPAGEDBUFFERSUPPORT == DCM_CFG_OFF)))
	/*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_flgNvmReadPending_b = FALSE;
#endif

    Dcm_ResetDIDIndexstruct(&s_Dcm_idxRdbiDidIndexType_st);     /*This function is invoked to reset all the elements of DID index structure to its default value*/
    Dcm_PeriodicSchedulerRunning_u8=0;
    (void)dataCondChkRetVal_u8;
    (void)dataReadIfcRetVal_u8;
    (void)dataNegResCode_u8;
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


/**
 **************************************************************************************************
 * Dcm_Dsp_GetTotalLengthOfDIDs:
 *
 * Calculate the complete length of the DIDs in the request of an RDBI request.  This calculation is the heart
 * of the module. It takes into consideration the current support of the requested DIDs and determines the
 * indexes of the DIDIs. All supported DIDs have a belonging Index in the Dcm_DIDConfig which gets stored to
 * the request buffer. The length is then used to determine the position in which the real data fetching
 * function starts to write their answer to the buffer.
 *
 * The function takes care of the fact that the configured functions can return DCM_E_PENDING during the
 * processing and can therefore restart the calculation at any point in the processing.
 *
 * \param uint8* adrSourceIds_pu8: Pointer to the buffer holding the DIDs of the request. This buffer gets
 *                          overwritten with indexes of the DID in the Dcm_DIDConfig
 *        uint16 nrDids_u16: Number of IDs in the Buffer to which adrSourceIds_pu8 points
 *    uint16* adrNumOfIndices_pu16: In this the number of accepted DIDs gets returned to the calling function in case of success
 *     uint16* adrTotalLength_pu32 In this the overall length of the answer gets returned to the calling function in case of success
 *             dataNegRespCode_u8: Pointer to a Byte in which to store a negative Response code in case of detection of
 *                          an error in the request.
 *
 * \retval
 *      DCM_LENCALC_RETVAL_OK: Calculation finished successfully
 *   DCM_LENCALC_RETVAL_ERROR: Calculation detected an error. The Negative Response code is set
 * DCM_LENCALC_RETVAL_PENDING: Calculation needs more time to finish
 * \seealso
 *
 **************************************************************************************************
 */

/* Variables of the function Dcm_DspGetTotalLengthOfDIDs_en */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (Dcm_LenCalc_ten, DCM_VAR) Dcm_StLenCalc_en;           /* Variable to store the state of the function               */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
P2VAR (uint8,DCM_VAR,DCM_INTERN_DATA) Dcm_IdxList_pu8;    /* Pointer pointing to the DIDs in the request               */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint32 ,DCM_VAR)  Dcm_NumberOfBytesInResponse_u32; /* Variable to store the total length of all valid DIDs      */
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint16 ,DCM_VAR)  Dcm_NumberOfProcessedDIDs_u16;   /* Variable to track number of DIDs in the request processed */
VAR (uint16 ,DCM_VAR)  Dcm_NumberOfAcceptedDIDs_u16;    /* Variable to store number of valid DIDs in the request     */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint16,  DCM_VAR) s_dataDID_u16;                /*Static Variable to hold the requested DID*/
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC (Dcm_LenCalcRet_ten,DCM_CODE) Dcm_DspGetTotalLengthOfDIDs_en (P2VAR (uint8,AUTOMATIC,DCM_INTERN_DATA) adrSourceIds_pu8,
                                                                   VAR (uint16,AUTOMATIC) nrDids_u16,
                                                                   P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA) adrNumOfIndices_pu16,
                                                                   P2VAR (uint32,AUTOMATIC,DCM_INTERN_DATA) adrTotalLength_pu32,
                                                                   P2VAR (Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8)
{
    VAR (Dcm_LenCalcRet_ten, AUTOMATIC) dataRetVal_u8;            /* read interface return value */
    P2CONST(Dcm_DIDConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrDidConfig;
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
    VAR (boolean, AUTOMATIC) flagRdbi_PgdPort_b;    /*Variable to indicate if the DID has an port of type USE_RDBI_PAGED_FNC*/
    P2CONST(Dcm_DataInfoConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrSigConfig;
#endif
    dataRetVal_u8 = DCM_LENCALC_RETVAL_OK;
    ptrDidConfig =&Dcm_DIDConfig[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16];

    if (Dcm_StLenCalc_en == DCM_LENCALC_STATUS_INIT)
    {
        Dcm_NumberOfBytesInResponse_u32 = 0;
        Dcm_NumberOfProcessedDIDs_u16   = 0;
        Dcm_NumberOfAcceptedDIDs_u16    = 0;
        Dcm_IdxList_pu8                   = adrSourceIds_pu8;
        Dcm_DidSignalIdx_u16            = 0x0;
        Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETINDEX;
    }

    while ((dataRetVal_u8 == DCM_LENCALC_RETVAL_OK) &&
            (Dcm_NumberOfProcessedDIDs_u16 < nrDids_u16) &&
            ((Dcm_StLenCalc_en == DCM_LENCALC_STATUS_GETINDEX) ||
                    (Dcm_StLenCalc_en == DCM_LENCALC_STATUS_GETLENGTH) ||
                    (Dcm_StLenCalc_en == DCM_LENCALC_STATUS_GETSUPPORT)))
    {
        if (Dcm_StLenCalc_en == DCM_LENCALC_STATUS_GETINDEX)
        {

            VAR (Std_ReturnType, AUTOMATIC) dataFuncRetVal_en;            /* read interface return value */

            /* Variable to store DID  from the request */
            /* MR12 RULE VIOLATION:  Right operand of shift operator is greater than or equal to the width of the underlying type-Storing data in a uint32 variable for storing DID in a single variable */
            s_dataDID_u16 = (uint16)(((uint16)(adrSourceIds_pu8[Dcm_NumberOfProcessedDIDs_u16 * 2]))<<8u)+
                    (uint16)((uint16)(adrSourceIds_pu8[(Dcm_NumberOfProcessedDIDs_u16 * 2)+1]));

            /* Check if the DID sent from tester is configured in Server s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16 */
            dataFuncRetVal_en = Dcm_GetIndexOfDID(s_dataDID_u16, &s_Dcm_idxRdbiDidIndexType_st);

#if(DCM_CFG_DSP_NUMISDIDAVAIL>0)
			/*MR12 RULE VIOLATION: The is required for implementation*/
            if ((dataFuncRetVal_en == E_OK) && (s_Dcm_idxRdbiDidIndexType_st.dataRange_b == FALSE))
            {
                ptrDidConfig =&Dcm_DIDConfig[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16];
                /* Check if the DID is supported in current variant */
                if(*Dcm_DIDIsAvail[ptrDidConfig->idxDIDSupportedFnc_u16] != NULL_PTR)
                {
                    if((*(IsDIDAvailFnc_pf)(Dcm_DIDIsAvail[ptrDidConfig->idxDIDSupportedFnc_u16]))(s_dataDID_u16)!=E_OK)
                    {
                        dataFuncRetVal_en = E_NOT_OK;
                    }
                }
            }
#endif


            if (dataFuncRetVal_en==E_OK)
            {
                Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETSUPPORT;
                Dcm_DidSignalIdx_u16 = 0x0;
            }
            /* If the DID is not supported */
            else
            {
                /* (dataFuncRetVal_en==DCM_E_REQUEST_NOT_ACCEPTED) */
                /* Skip this id */
                Dcm_NumberOfProcessedDIDs_u16++;
                /* Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETINDEX  (no change of state required) */
            }
        }
        if (Dcm_StLenCalc_en == DCM_LENCALC_STATUS_GETSUPPORT)
        {
            VAR (Dcm_SupportRet_t, AUTOMATIC) dataSupportInfo_st; /* Variable to store the return value */
            /* Calling the API to check support for the DID */
            ptrDidConfig =&Dcm_DIDConfig[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16];
            dataSupportInfo_st=Dcm_GetSupportOfIndex (&s_Dcm_idxRdbiDidIndexType_st, DCM_SUPPORT_READ,dataNegRespCode_u8 );
            switch (dataSupportInfo_st)
            {
                case DCM_SUPPORT_OK:
                    Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETLENGTH;
                    Dcm_DidSignalIdx_u16 = 0x0;
                    break;

                case DCM_SUPPORT_SESSION_VIOLATED:
                    Dcm_NumberOfProcessedDIDs_u16++;
                    Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETINDEX;
                    break;
                case DCM_SUPPORT_SECURITY_VIOLATED:
                    /* Reset the state */
                    Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
                    dataRetVal_u8 = DCM_LENCALC_RETVAL_ERROR;
                    break;

                case DCM_SUPPORT_CONDITION_VIOLATED:
                    /* If negative response code is DCM_E_REQUESTOUTOFRANGE */
                    if (*dataNegRespCode_u8 == DCM_E_REQUESTOUTOFRANGE)
                    {
                        Dcm_NumberOfProcessedDIDs_u16++;
                        Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETINDEX;
                    }
                    else
                    {
                        Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
                        dataRetVal_u8 = DCM_LENCALC_RETVAL_ERROR;
                    }
                    break;
                case DCM_SUPPORT_CONDITION_PENDING:
                    dataRetVal_u8 = DCM_LENCALC_RETVAL_PENDING;
                    break;
                default:
                    /* Reset the state and set negative response code */
                    Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
                    *dataNegRespCode_u8 = DCM_E_GENERALREJECT;
                    dataRetVal_u8 = DCM_LENCALC_RETVAL_ERROR;
                    break;
            }
        }
        if (Dcm_StLenCalc_en == DCM_LENCALC_STATUS_GETLENGTH)
        {
            VAR (uint32,AUTOMATIC) dataLength_u32; /* Local variable of store length of DID */
            VAR (Std_ReturnType, AUTOMATIC) dataFuncRetVal_en; /* Local variable to store function return value */
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
			/*MR12 RULE VIOLATION: The is required for implementation*/
            flagRdbi_PgdPort_b = FALSE;
#endif
            ptrDidConfig =&Dcm_DIDConfig[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16];
            /* Calling the function to get the length of DID */
            dataFuncRetVal_en=Dcm_GetLengthOfDIDIndex(s_Dcm_idxRdbiDidIndexType_st,&dataLength_u32,s_dataDID_u16);

            if (dataFuncRetVal_en==E_OK )
            {
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
                /*Check if the DID has use port of USE_RDBI_PAGED_FNC type*/
                ptrSigConfig= &Dcm_DspDataInfo_st[ptrDidConfig->adrDidSignalConfig_pcst[0].idxDcmDspDatainfo_u16];
                if(ptrSigConfig->usePort==USE_DATA_RDBI_PAGED_FNC)
                {
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    flagRdbi_PgdPort_b=TRUE;
                }
#endif

                if (dataLength_u32>0u)
                {
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    if(((dataLength_u32 + DCM_RDBI_SIZE_DID) <= Dcm_DspRdbiMaxRespLen_u32)||(TRUE==flagRdbi_PgdPort_b))
                    {
#endif
#if (DCM_CFG_LIMITRDBIRESPTOBUFSIZE != DCM_CFG_OFF)
                        if (((Dcm_NumberOfBytesInResponse_u32 + dataLength_u32 + 2u) > Dcm_DspRdbiMaxRespLen_u32) && (Dcm_NumberOfAcceptedDIDs_u16 == 0u))
                        {
                            /* Send NRC 0x14 */
                            *dataNegRespCode_u8 = DCM_E_RESPONSE_TOO_LONG;
                            dataRetVal_u8 = DCM_LENCALC_RETVAL_ERROR;
                            Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
                        }
                        else if((Dcm_NumberOfBytesInResponse_u32 + dataLength_u32 + ((Dcm_NumberOfAcceptedDIDs_u16 + 1) *2 )) > Dcm_DspRdbiMaxRespLen_u32)
                        {
                            /* Do nothing and exit out of loop */
                            dataRetVal_u8 = DCM_LENCALC_RETVAL_OK;
                            break;
                        }
                        else
#endif
                        {

                            /* Update the number of bytes in response length */
                            Dcm_NumberOfBytesInResponse_u32 = (uint32)(Dcm_NumberOfBytesInResponse_u32 + dataLength_u32); /* length of data */

                            /* Update the accepted and processed DIDs */
                            Dcm_NumberOfAcceptedDIDs_u16 ++;
                            Dcm_NumberOfProcessedDIDs_u16++;

                            /* Write the Did back to the communication buffer in case if it is a range of DID(never goes faster than reading the DIDs)*/
                            *Dcm_IdxList_pu8= (uint8)(s_dataDID_u16>>8u);
                            /* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
                            Dcm_IdxList_pu8++;
                            *Dcm_IdxList_pu8= (uint8)s_dataDID_u16;
                            /* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
                            Dcm_IdxList_pu8++;

                            Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETINDEX;
                        }
#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
                    }
                    else
                    {
                        *dataNegRespCode_u8    = DCM_E_RESPONSE_TOO_LONG;
                        dataRetVal_u8          = DCM_LENCALC_RETVAL_ERROR;
                        Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
                    }
#endif
                }
                /* If length is zero */
                else
                {
                    /* skip this ID since length is zero */
                    Dcm_NumberOfProcessedDIDs_u16++;
                    Dcm_StLenCalc_en = DCM_LENCALC_STATUS_GETINDEX;
                }
            }
            /* check for infrastructural errors*/
            else if(dataFuncRetVal_en == DCM_INFRASTRUCTURE_ERROR)
            {
                *dataNegRespCode_u8    = DCM_E_GENERALREJECT;
                dataRetVal_u8          = DCM_LENCALC_RETVAL_ERROR;
                Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
            }
            /* If any error occurs while calculating length */
            else if (dataFuncRetVal_en == E_NOT_OK)
            {
                /* Set the negative response code and return value */
                *dataNegRespCode_u8    = DCM_E_GENERALREJECT;
                dataRetVal_u8          = DCM_LENCALC_RETVAL_ERROR;
                Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
            }
            else if (dataFuncRetVal_en == DCM_E_PENDING)
            {
                dataRetVal_u8 = DCM_LENCALC_RETVAL_PENDING;
            }
            else
            {
                if(*dataNegRespCode_u8 == 0x00)
                {
                    *dataNegRespCode_u8    = DCM_E_GENERALREJECT;
                }
                Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
                dataRetVal_u8          = DCM_LENCALC_RETVAL_ERROR;
            }
        }
    }
    /* if return value is DCM_LENCALC_RETVAL_OK */
    if (dataRetVal_u8 == DCM_LENCALC_RETVAL_OK)
    {
        /* Update the total length , number of valid DIDs  and reset the state to DCM_LENCALC_STATUS_INIT */
        *adrTotalLength_pu32    = Dcm_NumberOfBytesInResponse_u32;
        *adrNumOfIndices_pu16   = Dcm_NumberOfAcceptedDIDs_u16;
        Dcm_StLenCalc_en = DCM_LENCALC_STATUS_INIT;
    }
    return (dataRetVal_u8);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#if(DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_MsgType,            DCM_VAR)  Dcm_DspRdbiRespBufPtr_u8;     /* Pointer to the response buffer */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_MsgLenType,         DCM_VAR)  s_Dcm_FilledLengthCurrentPage_u32;
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#if (DCM_SEPARATEBUFFERFORTXANDRX_ENABLED == DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(uint8,                  DCM_VAR)  Dcm_DspRdbiDidBuffer_au8[DCM_CFG_RDBIREQUESTBUFFERSIZE]; /* Temporary buffer to store the DIDs in request buffer */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (Std_ReturnType, DCM_VAR) s_dataReadRetVal_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(boolean,                DCM_VAR)  Dcm_RdbiFirstPageSent_b;       /* Whether first page is sent or not? */
static VAR(boolean,                DCM_VAR)  s_Dcm_PagedDid_b;      /*Flag to indicate if DID is sent as a part of response or not yet*/
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_RDBIUpdatePage :
 *  This function is used to update the Page length and the Response buffer pointer .
 *
 * \param           PageBufPtr    Pointer to response buffer
 *                  PageLen       Page length which can be filled
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

static FUNC(void,DCM_CODE) Dcm_Dsp_RDBIUpdatePage(
                                                    VAR(Dcm_MsgType,AUTOMATIC) PageBufPtr,
                                                    VAR(Dcm_MsgLenType,AUTOMATIC) PageLen
                                                  );

static FUNC(void,DCM_CODE) Dcm_Dsp_RDBIUpdatePage(
                                                    VAR(Dcm_MsgType,AUTOMATIC) PageBufPtr,
                                                    VAR(Dcm_MsgLenType,AUTOMATIC) PageLen
                                                  )
{
    /* Update the Response length and the Response buffer pointer */
    Dcm_DspRdbiMaxRespLen_u32 = PageLen;
    Dcm_DspRdbiRespBufPtr_u8  = PageBufPtr;

}


/**
 **************************************************************************************************
 * Dcm_Dsp_RDBITriggerProcessPage :
 *  This function is used to trigger the process page .
 *
 * \param           PageBufPtr    Pointer to response buffer
 *                  PageLen       Page length which can be filled
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
static FUNC(Dcm_GetDataRet_ten,DCM_CODE) Dcm_Dsp_RDBITriggerProcessPage(VAR(Dcm_MsgLenType,AUTOMATIC) PageLen);
static FUNC(Dcm_GetDataRet_ten,DCM_CODE) Dcm_Dsp_RDBITriggerProcessPage(VAR(Dcm_MsgLenType,AUTOMATIC) PageLen)
{
    /* If first page is not sent yet */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if(Dcm_RdbiFirstPageSent_b == FALSE)
    {
        /* Set the variable to TRUE indicating first page is being sent */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_RdbiFirstPageSent_b = TRUE;
    }

    /* Send the page for transmission */
    Dcm_ProcessPage(PageLen);
    /*Reset the filled page length to zero, since the response is triggered*/
    s_Dcm_FilledLengthCurrentPage_u32 = 0x0;

    return DCM_GETDATA_PAGED_BUFFER_TX;
}

/**
 **************************************************************************************************
 * Dcm_Dsp_RDBIUpdatePage :
 *  This function is used to update the Page length and the Response buffer pointer .
 *
 * \param           PageBufPtr    Pointer to response buffer
 *                  PageLen       Page length which can be filled
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
static FUNC(void,DCM_CODE) Dcm_Dsp_RDBICancelPagebufferHandling(void);
static FUNC(void,DCM_CODE) Dcm_Dsp_RDBICancelPagebufferHandling(void)
{
    /* Check if first page is already sent or not */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if(Dcm_RdbiFirstPageSent_b == FALSE)
    {
        /* Do nothing since NRC is already set by DcmAppl_DcmReadDataNRC */
        /*Reset the filled page length to zero, since the response is triggered*/
        s_Dcm_FilledLengthCurrentPage_u32 = 0x0;

    }
    /* First page is already sent so NRC cannot be set */
    else
    {
        /* Call process page with zero length to stop the response transmission immediately */
        Dcm_ProcessPage(0);
        /*Reset the filled page length to zero, since the response is triggered*/
        s_Dcm_FilledLengthCurrentPage_u32 = 0x0;
        /* Report development error "DCM_E_NO_WRITE_ACCESS " to DET module if the DET module is enabled */
        DCM_DET_ERROR(DCM_RDBI_ID , DCM_E_WRONG_STATUSVALUE)
        /* Move the state to default state */
        Dcm_GetDataState_en=DCM_GETDATA_STATUS_INIT;
    }
}

/**
 **************************************************************************************************
 * Dcm_Dsp_RDBIClearbuffer :
 *  This function is used to clear the buffer pointer.
 *
 * \param           adrTargetBuffer_pu8    Pointer to response buffer
 *                  adrTotalLength_u32     Length of data which is to be cleared
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
static FUNC(void,DCM_CODE) Dcm_Dsp_RDBIClearbuffer(P2VAR (uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8,VAR (uint32,DCM_INTERN_DATA) adrTotalLength_u32);
static FUNC(void,DCM_CODE) Dcm_Dsp_RDBIClearbuffer(P2VAR (uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8,VAR (uint32,DCM_INTERN_DATA) adrTotalLength_u32)
{
    /*Initialize the target buffer with zero for all data bytes of the DIDs*/
    DCM_MEMSET(adrTargetBuffer_pu8, (sint32)DCM_CFG_SIGNAL_DEFAULT_VALUE, adrTotalLength_u32);
}

/**
 **************************************************************************************************
 * Dcm_GetTypeofDID :
 *  This function is used to find out the type of DID, if the DID is a normal or a PAGED DID.
 *
 * \param           idxDidIndexType_st    Pointer to DID index structure definition.
 *
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
static FUNC(void,DCM_CODE) Dcm_GetTypeofDID(P2VAR (Dcm_DIDIndexType_tst,AUTOMATIC,DCM_INTERN_DATA ) idxDidIndexType_st)
{
    P2CONST(Dcm_DIDConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrDidConfig;
    P2CONST(Dcm_DataInfoConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrSigConfig;
    ptrDidConfig =&Dcm_DIDConfig[idxDidIndexType_st->idxIndex_u16];
    ptrSigConfig  = &Dcm_DspDataInfo_st[ptrDidConfig->adrDidSignalConfig_pcst[0].idxDcmDspDatainfo_u16];
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(TRUE != idxDidIndexType_st->dataRange_b)
    {
        if(ptrSigConfig->usePort==USE_DATA_RDBI_PAGED_FNC)
        {
            /*MR12 RULE VIOLATION: The is required for implementation*/
            idxDidIndexType_st->flagPageddid_b=TRUE;
            /*MR12 RULE VIOLATION: The is required for implementation*/
            s_Dcm_PagedDid_b=TRUE;
        }
    }
}

/**
 **************************************************************************************************
 * Dcm_GetTypeofDID :
 *  This function is used to find out the type of DID, if the DID is a normal or a PAGED DID.
 *
 * \param           idxDidIndexType_st    Pointer to DID index structure definition.
 *
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
static FUNC(Std_ReturnType,DCM_CODE) Dcm_GetPagedDIDData(P2VAR (Dcm_DIDIndexType_tst,AUTOMATIC,DCM_INTERN_DATA ) idxDidIndexType_st,
                                                         P2VAR (uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8);
static FUNC(Std_ReturnType,DCM_CODE) Dcm_GetPagedDIDData(P2VAR (Dcm_DIDIndexType_tst,AUTOMATIC,DCM_INTERN_DATA ) idxDidIndexType_st,
                                                         P2VAR (uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8)
{
    VAR (uint32,DCM_INTERN_DATA) databufferSize_u32;
    P2CONST(Dcm_DIDConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrDidConfig;
    P2CONST(Dcm_DataInfoConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrSigConfig;
    ptrDidConfig =&Dcm_DIDConfig[idxDidIndexType_st->idxIndex_u16];
    ptrSigConfig  = &Dcm_DspDataInfo_st[ptrDidConfig->adrDidSignalConfig_pcst[0].idxDcmDspDatainfo_u16];
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(s_Dcm_PagedDid_b==TRUE)
    {
        /*Calculate the length of available Transmission buffer*/
        /*If first page reduce 2 bytes since, 2 bytes of DID needs to be triggered from the Get_Data function*/
        databufferSize_u32 = (Dcm_DspRdbiMaxRespLen_u32-s_Dcm_FilledLengthCurrentPage_u32-2uL);
    }
    else
    {
        /*Calculate the length of available Transmission buffer*/
        /*If intermediate or last page no need to reduce the buffer size by 2 since the complete buffer is available for data*/
        databufferSize_u32 = (Dcm_DspRdbiMaxRespLen_u32-s_Dcm_FilledLengthCurrentPage_u32);
    }
    /*Clear the buffer and provide it to application.*/
    if(s_dataReadRetVal_u8 != DCM_E_PENDING)
    {
        /*Clear the buffer before providing the buffer to application*/
        Dcm_Dsp_RDBIClearbuffer(&adrTargetBuffer_pu8[0],databufferSize_u32);
    }

    if(NULL_PTR != ptrSigConfig->adrReadFnc_cpv)
    {
        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        s_dataReadRetVal_u8 = (*(ReadFunc9_ptr)(ptrSigConfig->adrReadFnc_cpv))(Dcm_DspReadDidOpStatus_u8, &adrTargetBuffer_pu8[0],&databufferSize_u32,&idxDidIndexType_st->dataNegRespCode_u8);
        /*Update the Data provided by application in length information*/
        idxDidIndexType_st->dataSignalLengthInfo_u32 = databufferSize_u32;
    }
    else
    {
        s_dataReadRetVal_u8=E_NOT_OK;
    }

    if(DCM_E_RDBI_DATA_PENDING==s_dataReadRetVal_u8)
    {
        if((databufferSize_u32==0x0uL)|| (databufferSize_u32 < 0x8uL) || (databufferSize_u32 > Dcm_DspRdbiMaxRespLen_u32))
        {
            /*Invalid condition set NRC*/
            s_dataReadRetVal_u8 = E_NOT_OK;
            /*Update the Data provided by application in length information*/
            idxDidIndexType_st->dataSignalLengthInfo_u32 = 0;
        }
    }
    else if(DCM_E_PENDING==s_dataReadRetVal_u8)
    {
        s_dataReadRetVal_u8 = DCM_E_PENDING;
    }
    else if(E_OK==s_dataReadRetVal_u8)
    {
        if(databufferSize_u32==0x0uL)
        {
            /*Invalid condition set NRC*/
            s_dataReadRetVal_u8 = E_NOT_OK;
            /*Update the Data provided by application in length information*/
            idxDidIndexType_st->dataSignalLengthInfo_u32 = 0;
        }
    }
    else
    {
        s_dataReadRetVal_u8 = E_NOT_OK;
        /*Update the Data provided by application in length information*/
        idxDidIndexType_st->dataSignalLengthInfo_u32 = 0;
    }

    return s_dataReadRetVal_u8;
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 **************************************************************************************************
 * Dcm_GetData_en:
 *
 * This function calculated the answer to the request based on the indexes of the originally requested and
 * supported DIDs of the request. It processes the data from back to front because we use the message buffer
 * as the intermediate memory for the indexes. The insertion point is calculated based on the adrTotalLength_pu32 of
 * the return message as it was calculated by the function Dcm_DspGetTotalLengthOfDIDs_en.
 *
 * \param  *uint8     adrIdBuffer_pcu8: Pointer to the buffer holding the indexes
 *         *uint8 adrTargetBuffer_pu8: Pointer to which the answer shall be written
 *           uint16 nrIndex_u16: Number of indexes in the adrIdBuffer_pcu8
 *        uint16   adrTotalLength_pu32: The number of bytes we expect for the complete message
 *
 * \retval
 *             DCM_GETDATA_RETVAL_OK: Calculation successfully finished
 *  DCM_GETDATA_RETVAL_INTERNALERROR: Fatal internal error during calculation
 *        DCM_GETDATA_RETVAL_PENDING: More time is required to calculate the final answer
 * \seealso Dcm_DspGetTotalLengthOfDIDs_en
 *
 **************************************************************************************************
 */
/* Variables of Dcm_GetData */


#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (Dcm_GetData_ten, DCM_VAR) Dcm_GetDataState_en;        /* Variable to store the state of the function */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (Std_ReturnType, DCM_VAR)        s_dataReadIfcRetVal_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint16 ,DCM_VAR)  Dcm_GetDataNumOfIndex_u16;          /* Variable to store the number of valid DIDs */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint16, DCM_VAR)        s_dataDynamicID_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint32 ,DCM_VAR)  Dcm_GetDataTotalLength_u32;         /* Variable to store the total length of all the DIDs */
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC (Dcm_GetDataRet_ten,DCM_CODE) Dcm_GetData_en (P2CONST (uint8, AUTOMATIC,DCM_INTERN_CONST) adrIdBuffer_pcu8,
                                                   P2VAR (uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8,
                                                   VAR (uint16,DCM_INTERN_DATA) nrIndex_u16,
                                                   P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8
                                                   )
{
	VAR (uint16, AUTOMATIC) idxLoop_u16;
    VAR (Std_ReturnType,AUTOMATIC) dataNrcRetval_u8;				/* Variable to hold return value of DcmAppl_DcmGetDataNrc*/
    VAR (Dcm_GetDataRet_ten, AUTOMATIC) dataRetVal_u8;              /* read interface return value */
    static VAR (uint32 ,DCM_VAR)  Dcm_GetDataLengthOfCurrentData_u32; /* Variable to store the data length of a DID being read */
    /* Initialization of local variables */

    dataRetVal_u8  = DCM_GETDATA_RETVAL_OK;
    dataNrcRetval_u8 = E_OK;
    *dataNegRespCode_u8 = 0x0;


    if (Dcm_GetDataState_en == DCM_GETDATA_STATUS_INIT)
    {
        /* Store the number of DIDs and total length */
        Dcm_GetDataNumOfIndex_u16  = 0;
        Dcm_GetDataState_en            = DCM_GETDATA_STATUS_GETLENGTH;
        Dcm_GetDataLengthOfCurrentData_u32 = 0x0;
        s_Dcm_FilledLengthCurrentPage_u32 = 0x0;
        s_dataReadIfcRetVal_u8 = E_OK;

#if (DCM_SEPARATEBUFFERFORTXANDRX_ENABLED == DCM_CFG_OFF)
        /*Copy the request buffer to a temporary location, if same buffer is used for Tx and Rx*/
        for(idxLoop_u16=0;idxLoop_u16 < (nrIndex_u16 * 2);idxLoop_u16++)
        {
            Dcm_DspRdbiDidBuffer_au8[idxLoop_u16] = adrIdBuffer_pcu8[idxLoop_u16];
        }
#endif
    }
    /* Loop till the data corresponding to all DIDs are read successfully and stored in response buffer */
    while ((Dcm_GetDataNumOfIndex_u16 < nrIndex_u16) &&
            ((Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETDATA) ||
            (Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETLENGTH)) &&
            (dataRetVal_u8          == DCM_GETDATA_RETVAL_OK))
    {

        VAR (uint32,AUTOMATIC) posnTarget_u32;
        posnTarget_u32 = 0x0;

        if (Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETLENGTH)
        {
            VAR (Std_ReturnType, AUTOMATIC) dataFuncRetVal_en; /* Variable to store return value */

#if (DCM_SEPARATEBUFFERFORTXANDRX_ENABLED == DCM_CFG_OFF)
                /* MR12 RULE 12.2,10.7 VIOLATION: Right operand of shift operator is greater than or equal to the width of the underlying type */
            s_dataDynamicID_u16 = (uint16)((Dcm_DspRdbiDidBuffer_au8[((Dcm_GetDataNumOfIndex_u16)*2u)]<<(uint8)8u) + (Dcm_DspRdbiDidBuffer_au8[((Dcm_GetDataNumOfIndex_u16)*2u)+1u]));
#else
                /* MR12 RULE 12.2,10.7 VIOLATION: Right operand of shift operator is greater than or equal to the width of the underlying type */
            s_dataDynamicID_u16 = (uint16)((adrIdBuffer_pcu8[((Dcm_GetDataNumOfIndex_u16)*2u)]<<(uint8)8u) +  (adrIdBuffer_pcu8[((Dcm_GetDataNumOfIndex_u16)*2u)+1u]));
#endif

            /*Reset the DID indexes*/
            Dcm_ResetDIDIndexstruct(&s_Dcm_idxRdbiDidIndexType_st);


            /* Check if the DID sent from tester is configured in Server s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16 */
            dataFuncRetVal_en = Dcm_GetIndexOfDID(s_dataDynamicID_u16, &s_Dcm_idxRdbiDidIndexType_st);

            if(E_OK == dataFuncRetVal_en)
            {
                /* Calling function to get the length of DID and the DID parameter is passed with a null since index is sufficient for the
                 * normal DID, The DID value can be obtained from the Dcm_DIDConfig and where as for a range of DID this parameter has to
                 * be passed with the DID value */

                dataFuncRetVal_en=Dcm_GetLengthOfDIDIndex (s_Dcm_idxRdbiDidIndexType_st,&Dcm_GetDataLengthOfCurrentData_u32,s_dataDynamicID_u16);
				/*MR12 RULE VIOLATION: The is required for implementation*/
				if(s_Dcm_idxRdbiDidIndexType_st.dataRange_b!= FALSE)
				{
					/*In case of RANGE DID the index represents the DID and not the index in DID RANGE CONFIG structure,
					 * since the index in the structure will give the complete range of the DID and not the actual DID*/
					s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16=s_dataDynamicID_u16;
					/*Update the length of the data to be obtained from application*/
					s_Dcm_idxRdbiDidIndexType_st.dataSignalLengthInfo_u32 = Dcm_GetDataLengthOfCurrentData_u32;
				}

            }

            switch (dataFuncRetVal_en)
            {
                /* If length is obtained correctly */
                case (Std_ReturnType)E_OK:
                            Dcm_GetDataState_en = DCM_GETDATA_STATUS_GETDATA;

                            /*Check whether the DID is a normal DID or a paged DID*/
                            Dcm_GetTypeofDID(&s_Dcm_idxRdbiDidIndexType_st);

                            /* Reset the Signal index */
                            Dcm_DidSignalIdx_u16 = 0x0;
                            break;
                case (Std_ReturnType)DCM_E_PENDING:
                            dataRetVal_u8 = DCM_GETDATA_RETVAL_PENDING;
                            break;
                case (Std_ReturnType)E_NOT_OK:

                case (Std_ReturnType)DCM_INFRASTRUCTURE_ERROR:
                default:
                            dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                            /* Reset the state */
                            Dcm_GetDataState_en = DCM_GETDATA_STATUS_INIT;
                            /*Reset the DID indexes*/
                            Dcm_ResetDIDIndexstruct(&s_Dcm_idxRdbiDidIndexType_st);
                            break;
            }
        }

        if (Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETDATA)
        {

            /*Update the status of the opstatus variable passed*/
            s_Dcm_idxRdbiDidIndexType_st.dataopstatus_b = Dcm_DspReadDidOpStatus_u8;

            /*Check if the DID is a normal DID or not*/
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if(s_Dcm_idxRdbiDidIndexType_st.flagPageddid_b!= TRUE)
            {
                /*Did is a normal DID, hence calculate the position based on the number of DID response filled and the total datalength*/
                posnTarget_u32 = s_Dcm_FilledLengthCurrentPage_u32 + 2uL;

                /*The DID is a normal DID, so use Dcm_GetDIDData() to obtain the Data from the application*/
                s_dataReadIfcRetVal_u8 = Dcm_GetDIDData(&s_Dcm_idxRdbiDidIndexType_st,&adrTargetBuffer_pu8[posnTarget_u32]);
            }
            else
            {
                /*DID is a paged DID, hence calculate the length based on if the DID has been triggered
                 *  as a part of response in a page already or is it intermediate page, if intermediate page the position is from zero*/
                /* MR12 RULE VIOLATION: The right hand operand of '&&' or '||' has side effects - The statements inside needs to be executed only if all the conditions are satisfied */
                if(s_Dcm_PagedDid_b==TRUE)
                {
                    posnTarget_u32 = s_Dcm_FilledLengthCurrentPage_u32 + 2uL;
                }
                else
                {
                    posnTarget_u32 = 0x0;
                }

                /*The DID is a Paged DID, so use Dcm_GetPagedDIDData() to obtain the Data from the application, this function
                 * will be invoked multiple times inorder to obtain the data*/
                s_dataReadIfcRetVal_u8 = Dcm_GetPagedDIDData(&s_Dcm_idxRdbiDidIndexType_st,&adrTargetBuffer_pu8[posnTarget_u32]);
            }

            switch (s_dataReadIfcRetVal_u8)
            {
                case (Std_ReturnType)E_OK:
                {
                    Dcm_GetDataState_en = DCM_GETDATA_STATUS_GETLENGTH;

                    if(s_Dcm_idxRdbiDidIndexType_st.dataNegRespCode_u8 == 0x0)
                    {
                        /**Check if the DID is a normal DID or a paged DID*/
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        if(s_Dcm_idxRdbiDidIndexType_st.flagPageddid_b != TRUE)
                        {
                            /*Store the DID in the buffer in case of normal DID*/
                            posnTarget_u32=(posnTarget_u32-2u);
                            adrTargetBuffer_pu8[posnTarget_u32]   = (uint8)((s_dataDynamicID_u16)>>8u);
                            adrTargetBuffer_pu8[posnTarget_u32+1u] = (uint8)((s_dataDynamicID_u16));

                            /*Update the length filled in the current page including the DID size*/
                            s_Dcm_FilledLengthCurrentPage_u32 = s_Dcm_FilledLengthCurrentPage_u32 + Dcm_GetDataLengthOfCurrentData_u32 + 2u;
                        }
                        else
                        {
                            /*MR12 RULE VIOLATION: The is required for implementation*/
                            if(s_Dcm_PagedDid_b==TRUE)
                            {
                                /*Store the paged DID in the buffer in case the application returns E_OK in first call itself, this happens if
                                 * the user configures a paged function whose size is less than the available buffer size*/
                                posnTarget_u32=(posnTarget_u32-2u);
                                adrTargetBuffer_pu8[posnTarget_u32]   = (uint8)((s_dataDynamicID_u16)>>8u);
                                adrTargetBuffer_pu8[posnTarget_u32+1u] = (uint8)((s_dataDynamicID_u16));
                                s_Dcm_FilledLengthCurrentPage_u32 += 2u;
								/*MR12 RULE VIOLATION: The is required for implementation*/
                                s_Dcm_PagedDid_b=FALSE;
                            }
                            s_Dcm_FilledLengthCurrentPage_u32 = ((s_Dcm_FilledLengthCurrentPage_u32) + (s_Dcm_idxRdbiDidIndexType_st.dataSignalLengthInfo_u32));
                        }
                        /*Increment the did counter since one of the DID  response is filled and updated in buffer*/
                        Dcm_GetDataNumOfIndex_u16++;
                        /*Trigger process page if Data greater than 7 bytes is available or if the last page*/
                        if(((s_Dcm_FilledLengthCurrentPage_u32 ) >= 7u)||(Dcm_GetDataNumOfIndex_u16==nrIndex_u16))
                        {
                            dataRetVal_u8=Dcm_Dsp_RDBITriggerProcessPage((s_Dcm_FilledLengthCurrentPage_u32 ));
                        }

                        /*Set the opstatus to pending, since more data is expected from the application*/
                        Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                    }
                    else
                    {
                        /*Cancel paged buffer processing with the NRC set by application if firstpage is yet to be transmitteed.*/
                        *dataNegRespCode_u8=s_Dcm_idxRdbiDidIndexType_st.dataNegRespCode_u8;
                        /*Cancel the paged buffer processing since the conditions are not correct*/
                        Dcm_Dsp_RDBICancelPagebufferHandling();

                        /*Return internal error to RDBI service*/
                        dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                    }
                    /*Reset the DID indexes structure*/
                    Dcm_ResetDIDIndexstruct(&s_Dcm_idxRdbiDidIndexType_st);
                    break;
                }
                case (Std_ReturnType)DCM_E_RDBI_DATA_PENDING:
                {
                    /*If the DID is a paged DID*/
                    /*Trigger process page if Data greater than 7 bytes is available*/
                    if(s_Dcm_idxRdbiDidIndexType_st.dataNegRespCode_u8 == 0x0)
                    {
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        if(s_Dcm_PagedDid_b==TRUE)
                        {
                            /*Store the DID in the buffer*/
                            posnTarget_u32=(posnTarget_u32-2u);
                            adrTargetBuffer_pu8[posnTarget_u32]   = (uint8)((s_dataDynamicID_u16)>>8u);
                            adrTargetBuffer_pu8[posnTarget_u32+1u] = (uint8)((s_dataDynamicID_u16));
                            s_Dcm_FilledLengthCurrentPage_u32 += 2u;
							/*MR12 RULE VIOLATION: The is required for implementation*/
                            s_Dcm_PagedDid_b=FALSE;
                        }
                        s_Dcm_FilledLengthCurrentPage_u32 = ((s_Dcm_FilledLengthCurrentPage_u32) + (s_Dcm_idxRdbiDidIndexType_st.dataSignalLengthInfo_u32));

                        if((s_Dcm_FilledLengthCurrentPage_u32) >= 7u)
                        {
                            dataRetVal_u8=Dcm_Dsp_RDBITriggerProcessPage((s_Dcm_FilledLengthCurrentPage_u32));
                        }

                        /*Set the opstatus to pending, since more data is expected from the application*/
                        Dcm_DspReadDidOpStatus_u8 = DCM_PENDING;
                    }
                    else
                    {
                        /*Cancel paged buffer processing with the NRC set by application if firstpage is yet to be transmitteed.*/
                        *dataNegRespCode_u8=s_Dcm_idxRdbiDidIndexType_st.dataNegRespCode_u8;
                        /*Cancel the paged buffer processing since the conditions are not correct*/
                        Dcm_Dsp_RDBICancelPagebufferHandling();
                        /*Reset the DID indexes structure*/
                        Dcm_ResetDIDIndexstruct(&s_Dcm_idxRdbiDidIndexType_st);
                        /*Return internal error to RDBI service*/
                        dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                    }
                    break;
                }
                case (Std_ReturnType)DCM_E_PENDING:
                {
                    dataRetVal_u8 = DCM_GETDATA_RETVAL_PENDING;
                    break;
                }
                case (Std_ReturnType)DCM_E_REQUEST_ENV_NOK:
                {
                    *dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
                    dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                    /* Reset the state */
                    Dcm_GetDataState_en = DCM_GETDATA_STATUS_INIT;
                    /*Reset the DID indexes structure*/
                    Dcm_ResetDIDIndexstruct(&s_Dcm_idxRdbiDidIndexType_st);

                    break;
                }
                case (Std_ReturnType)E_NOT_OK:
                {

                    if(s_Dcm_idxRdbiDidIndexType_st.dataNegRespCode_u8 == 0x0)
                    {
                        /*ReadData Application function has returned E_NOT_OK, Invoke DcmAppl to obtain the NRC value to be passed on to the tester*/
                        dataNrcRetval_u8 = DcmAppl_DcmReadDataNRC(s_dataDynamicID_u16,posnTarget_u32,dataNegRespCode_u8);

                        if((dataNrcRetval_u8!=E_OK)||(*dataNegRespCode_u8 == 0x0))
                        {
                            *dataNegRespCode_u8 = DCM_E_GENERALREJECT;
                        }
                    }
                    else
                    {
                        /*NRC is already set by the application*/
                        *dataNegRespCode_u8 = s_Dcm_idxRdbiDidIndexType_st.dataNegRespCode_u8;
                    }


                }
                /* MR12 RULE 16.3 VIOLATION: Break statement in case E_NOT_OK is intentionally not inculded-for optimized code*/
                default:
                {
                    /*Cancel the paged buffer processing since the conditions are not correct*/
                    Dcm_Dsp_RDBICancelPagebufferHandling();
                    dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                    /* Reset the state */
                    Dcm_GetDataState_en = DCM_GETDATA_STATUS_INIT;
                    /*Reset the DID indexes structure*/
                    Dcm_ResetDIDIndexstruct(&s_Dcm_idxRdbiDidIndexType_st);

                    break;
                }
            }
        }
    }
    if (dataRetVal_u8 == DCM_GETDATA_RETVAL_OK)
    { /* If all are correctly processed we need to set our status back to init for the next call */
        Dcm_GetDataState_en=DCM_GETDATA_STATUS_INIT;
    }
    return dataRetVal_u8;
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#else
/**
 **************************************************************************************************
 * Dcm_GetData_en:
 *
 * This function calculated the answer to the request based on the indexes of the originally requested and
 * supported DIDs of the request. It processes the data from back to front because we use the message buffer
 * as the intermediate memory for the indexes. The insertion point is calculated based on the adrTotalLength_pu32 of
 * the return message as it was calculated by the function Dcm_DspGetTotalLengthOfDIDs_en.
 *
 * \param  *uint8     adrIdBuffer_pcu8: Pointer to the buffer holding the indexes
 *         *uint8 adrTargetBuffer_pu8: Pointer to which the answer shall be written
 *           uint16 nrIndex_u16: Number of indexes in the adrIdBuffer_pcu8
 *        uint16   adrTotalLength_pu32: The number of bytes we expect for the complete message
 *
 * \retval
 *             DCM_GETDATA_RETVAL_OK: Calculation successfully finished
 *  DCM_GETDATA_RETVAL_INTERNALERROR: Fatal internal error during calculation
 *        DCM_GETDATA_RETVAL_PENDING: More time is required to calculate the final answer
 * \seealso Dcm_DspGetTotalLengthOfDIDs_en
 *
 **************************************************************************************************
 */

/* Variables of Dcm_GetData */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (Dcm_GetData_ten, DCM_VAR) Dcm_GetDataState_en;        /* Variable to store the state of the function */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (Std_ReturnType, DCM_VAR) s_dataLengthFnc_retVal_u8; /* Local variable to store return value */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (Std_ReturnType, DCM_VAR) s_dataReadIfcVal_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint16 ,DCM_VAR)  Dcm_GetDataNumOfIndex_u16;          /* Variable to store the number of valid DIDs */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint16, DCM_VAR) s_dataID_u16;
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint32 ,DCM_VAR)  Dcm_GetDataTotalLength_u32;         /* Variable to store the total length of all the DIDs */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint32,DCM_VAR) s_posnTargetSig_u32;
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint32,DCM_VAR) s_datalengthinfo_u32;   /* local variable to store the datalength information for all the variable length
                                                               signals to determine the position of the buffer to handle the dynamicity in variable length signals*/
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC (Dcm_GetDataRet_ten,DCM_CODE) Dcm_GetData_en (P2CONST (uint8, AUTOMATIC,DCM_INTERN_CONST) adrIdBuffer_pcu8,
    P2VAR (uint8, AUTOMATIC,DCM_INTERN_DATA) adrTargetBuffer_pu8,
    VAR (uint16,DCM_INTERN_DATA) nrIndex_u16,
    P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) dataNegRespCode_u8,
    VAR (uint32,DCM_INTERN_DATA) adrTotalLength_pu32
    )
{

    /* Local variables to read the signals */
    P2CONST(Dcm_DIDConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrDidConfig;
    P2CONST(Dcm_DataInfoConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrSigConfig;
    P2CONST(Dcm_SignalDIDSubStructConfig_tst,AUTOMATIC, DCM_INTERN_DATA ) ptrControlSigConfig;
    P2VAR(void,AUTOMATIC, DCM_INTERN_DATA)  ptrRDBIFnc;

#if (DCM_CFG_DIDRANGE_EXTENSION != DCM_CFG_OFF)
    VAR (uint16,AUTOMATIC) dataLength_u16;
#endif

#if((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#if(DCM_CFG_DSP_READ_SR_ENABLED!=DCM_CFG_OFF)
    VAR (uint16, AUTOMATIC) nrElements_u16;
    VAR (uint16, AUTOMATIC) idxLoop_u16;
    VAR (uint32, AUTOMATIC) dataSignal_u32;
#endif
#if(DCM_CFG_DSP_READ_UINT16_SR_ENABLED != DCM_CFG_OFF)
    VAR (uint16, AUTOMATIC) dataSignal_u16;
#endif
#if(DCM_CFG_DSP_READ_SINT16_SR_ENABLED != DCM_CFG_OFF)
    VAR (sint16, AUTOMATIC) dataSignal_s16;
#endif
#if(DCM_CFG_DSP_READ_SINT32_SR_ENABLED != DCM_CFG_OFF)
    VAR (sint32, AUTOMATIC) dataSignal_s32;
#endif
#if(DCM_CFG_DSP_READ_SINT8_SR_ENABLED != DCM_CFG_OFF)
    VAR (sint8,  AUTOMATIC) dataSignal_s8;
#endif
#if(DCM_CFG_DSP_READ_BOOLEAN_SR_ENABLED != DCM_CFG_OFF)
    VAR (boolean,AUTOMATIC) dataSignal_b;
#endif
#if(DCM_CFG_DSP_READ_UINT8_SR_ENABLED != DCM_CFG_OFF)
    VAR (uint8,  AUTOMATIC) dataSignal_u8;
#endif
#endif


    VAR (Std_ReturnType,AUTOMATIC) dataNrcRetval_u8;/* Variable to hold return value of DcmAppl_DcmGetDataNrc*/
    VAR (Dcm_GetDataRet_ten, AUTOMATIC) dataRetVal_u8;            /* read interface return value */
    static VAR(uint32 ,DCM_VAR)  Dcm_GetDataLengthOfCurrentData_u32; /* Variable to store the data length of a DID being read */

    /* Initialization of local variables */
#if((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#if(DCM_CFG_DSP_READ_BOOLEAN_SR_ENABLED != DCM_CFG_OFF)
    dataSignal_b   = FALSE;
#endif
#if(DCM_CFG_DSP_READ_UINT8_SR_ENABLED != DCM_CFG_OFF)
    dataSignal_u8  = 0x0u;
#endif
#if(DCM_CFG_DSP_READ_UINT16_SR_ENABLED != DCM_CFG_OFF)
    dataSignal_u16 = 0x0u;
#endif
#if(DCM_CFG_DSP_READ_SR_ENABLED != DCM_CFG_OFF)
    dataSignal_u32 = 0x0u;
#endif
#if(DCM_CFG_DSP_READ_SINT8_SR_ENABLED != DCM_CFG_OFF)
    dataSignal_s8  = 0x0;
#endif
#if(DCM_CFG_DSP_READ_SINT16_SR_ENABLED != DCM_CFG_OFF)
    dataSignal_s16 = 0x0;
#endif
#if(DCM_CFG_DSP_READ_SINT32_SR_ENABLED != DCM_CFG_OFF)
    dataSignal_s32 = 0x0;
#endif
#endif

    dataRetVal_u8     = DCM_GETDATA_RETVAL_OK;
    dataNrcRetval_u8 = E_OK;
    *dataNegRespCode_u8 = 0x0;

    if (Dcm_GetDataState_en == DCM_GETDATA_STATUS_INIT)
    {
        /* Store the number of DIDs and total length */
        Dcm_GetDataNumOfIndex_u16  = nrIndex_u16;
        Dcm_GetDataTotalLength_u32 = adrTotalLength_pu32;
        Dcm_GetDataState_en            = DCM_GETDATA_STATUS_GETLENGTH;
        s_dataReadIfcVal_u8    = E_OK;
        s_dataLengthFnc_retVal_u8 = E_OK;
        s_datalengthinfo_u32 = 0;

    }
    /* Loop till the data corresponding to all DIDs are read successfully and stored in response buffer */
    while ((Dcm_GetDataNumOfIndex_u16>0) &&
            ((Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETDATA) ||
                    (Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETLENGTH)) &&
                    (dataRetVal_u8          == DCM_GETDATA_RETVAL_OK))
    {
        if (Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETLENGTH)
        {
            VAR (Std_ReturnType, AUTOMATIC) dataFuncRetVal_en; /* Variable to store return value */
            /* MR12 RULE VIOLATION:  Right operand of shift operator is greater than or equal to the width of the underlying type-Storing data in a uint32 variable for storing DID in a single variable */
            s_dataID_u16 = (uint16)((uint16)((uint16)adrIdBuffer_pcu8[((Dcm_GetDataNumOfIndex_u16-1)*2u)]<<(uint8)8) +
                    ((uint16)adrIdBuffer_pcu8[((Dcm_GetDataNumOfIndex_u16-1u)*2u)+1u]));


            /*Function call to check if the requested DID is available with in any of the Range parameters*/

            /*this index is used if the DID falls in any of the DID range*/
            /* Check if the DID sent from tester is configured in Server s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16 */
            dataFuncRetVal_en = Dcm_GetIndexOfDID(s_dataID_u16, &s_Dcm_idxRdbiDidIndexType_st);
            if(dataFuncRetVal_en ==  E_OK)
            {
                /* Calling function to get the length of DID and the DID parameter is passed with a null since index is sufficient for the
                 * normal DID, The DID value can be obtained from the Dcm_DIDConfig and where as for a range of DID this parameter has to
                 * be passed with the DID value */
                dataFuncRetVal_en=Dcm_GetLengthOfDIDIndex (s_Dcm_idxRdbiDidIndexType_st,&Dcm_GetDataLengthOfCurrentData_u32,s_dataID_u16);
            }

            switch (dataFuncRetVal_en)
            {
                /* If length is obtained correctly */
                /* MR12 RULE VIOLATION:This is required for implemetation.*/
                case E_OK:
                    Dcm_GetDataState_en = DCM_GETDATA_STATUS_GETDATA;
                    /* Reset the Signal index */
                    Dcm_DidSignalIdx_u16 = 0x0u;
                    s_datalengthinfo_u32 = 0x0u;
                    break;
                case DCM_E_PENDING:
                    dataRetVal_u8 = DCM_GETDATA_RETVAL_PENDING;
                    break;
                    /* MR12 RULE VIOLATION:This is required for implemetation.*/
                case E_NOT_OK:

                case DCM_INFRASTRUCTURE_ERROR:
                default:
                    dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                    /* Reset the state */
                    Dcm_GetDataState_en = DCM_GETDATA_STATUS_INIT;
                    break;
            }
        }
        if (Dcm_GetDataState_en == DCM_GETDATA_STATUS_GETDATA)
        {


#if (DCM_CFG_DSP_NVRAM_ENABLED != DCM_CFG_OFF)
            VAR (Std_ReturnType, AUTOMATIC) dataNvmGetErrorRetVal_u8;
            VAR (Std_ReturnType, AUTOMATIC) dataNvmReadBlockRetVal_u8;
            VAR (NvM_RequestResultType, AUTOMATIC) dataRequestResult_u8;
#endif
            VAR (uint32,AUTOMATIC) posnTarget_u32= (Dcm_GetDataTotalLength_u32 - Dcm_GetDataLengthOfCurrentData_u32);
#if(DCM_CFG_DSP_READ_VARIABLE_LENGTH!=DCM_CFG_OFF)
            VAR (uint16, AUTOMATIC) dataSignallength_u16; /* Local variable to store the length for a particular signal */
#endif
            VAR (uint32, AUTOMATIC) dataSignallength_u32; /* Local variable to store the length for a particular signal */
            /*Initialize the target buffer with zero for all data bytes of the DIDs*/
            ptrDidConfig =&Dcm_DIDConfig[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16];
#if(DCM_CFG_DSP_READ_VARIABLE_LENGTH!=DCM_CFG_OFF)
            dataSignallength_u16 = 0x0;
#endif
            dataSignallength_u32 = 0x0;

            if (s_dataReadIfcVal_u8 !=DCM_E_PENDING)
            {
                DCM_MEMSET(&adrTargetBuffer_pu8[posnTarget_u32], (sint32)DCM_CFG_SIGNAL_DEFAULT_VALUE, Dcm_GetDataLengthOfCurrentData_u32);
            }
			/*MR12 RULE VIOLATION: The is required for implementation*/
            if(s_Dcm_idxRdbiDidIndexType_st.dataRange_b == FALSE)
            {
#if (DCM_CFG_DIDSUPPORT != DCM_CFG_OFF)
                /* Call ReadFnc for all DID data elements */
                /* MR12 RULE VIOLATION: Loop control variable, Dcm_DidSignalIdx_u16, has file scope. MISRA C:2012 Rule-14.2 */
                for(;Dcm_DidSignalIdx_u16 < ptrDidConfig->nrSig_u16; Dcm_DidSignalIdx_u16++)
                {
                    ptrSigConfig  = &Dcm_DspDataInfo_st[ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].idxDcmDspDatainfo_u16];
                    ptrControlSigConfig = &Dcm_DspDid_ControlInfo_st[ptrSigConfig->idxDcmDspControlInfo_u16];
                    if(((s_dataLengthFnc_retVal_u8==E_OK)&&(s_dataReadIfcVal_u8==E_OK)) || (s_dataLengthFnc_retVal_u8==DCM_E_PENDING))
                    {
						/*MR12 RULE VIOLATION: The is required for implementation*/
                        if(FALSE != ptrSigConfig->dataFixedLength_b)
                        {
                            /*This portion is executed only for fixed length signal in a DID*/
                            s_posnTargetSig_u32 = (posnTarget_u32+(ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16/8));

                            /* If the signal is the last boolean signal in a byte or if the boolean signal is the last signal of the DID, increment the data length by 1*/
                            /* If the signal is the last boolean signal in a byte or if the boolean signal is the last signal of the DID, increment the data length by 1*/
                            if((ptrSigConfig->dataType_en==DCM_BOOLEAN) &&         \
                                    (((Dcm_DidSignalIdx_u16==(ptrDidConfig->nrSig_u16-1)))   ||                                      \
                                            (((ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16/8) !=              \
                                                    (ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16+1].posnSigBit_u16/8)))))

                            {
                                s_datalengthinfo_u32+=1u;
                            }
                            else if (ptrSigConfig->dataType_en!=DCM_BOOLEAN)
                            {
                                s_datalengthinfo_u32  = ((ptrSigConfig->dataSize_u16/8) + (ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16/8));
                            }
                            else
                            {
                                /* Do nothing */
                            }
                            s_dataLengthFnc_retVal_u8 = E_OK;
                        }
                        else
                        {
#if(DCM_CFG_DSP_READ_VARIABLE_LENGTH!=DCM_CFG_OFF)
                            /*This portion is executed only for variable length signal in a DID, to determine the target position for filling the Data in
                             * the buffer for all the signals based on the length returned by the application*/
                            /*If the DID is a DDDI the length returned will be bytes, where as for a normal DID it will be in bits.*/
							/*MR12 RULE VIOLATION: The is required for implementation*/
                            if(FALSE==ptrDidConfig->dataDynamicDid_b)
                            {
                                /* Get the length from the configured API */
								/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                s_dataLengthFnc_retVal_u8 = (*(ReadDataLengthFnc1_pf)(ptrControlSigConfig->adrReadDataLengthFnc_pfct))(&dataSignallength_u16);
                                dataSignallength_u32 = (uint32)dataSignallength_u16;
                            }
                            else
                            {
                                /* Get the length from the configured API */
								/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                s_dataLengthFnc_retVal_u8 = (*(ReadDataLengthFnc2_pf)(ptrControlSigConfig->adrReadDataLengthFnc_pfct))(&(dataSignallength_u32));
                            }

                            if(E_OK==s_dataLengthFnc_retVal_u8)
                            {
                                /* If the length received in more than the configured maximum length for a length
                               then return E_NOT_OK */
#if ((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#if(DCM_CFG_READDATALENGTH_BITS!=DCM_CFG_OFF)
								/*MR12 RULE VIOLATION: The is required for implementation*/
                                if((ptrDidConfig->dataDynamicDid_b == FALSE) &&  \
                                        ((dataSignallength_u32 > ptrSigConfig->dataSize_u16) ||(dataSignallength_u32==0u)))
#else
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
									if(((ptrDidConfig->dataDynamicDid_b) == FALSE) &&  \
                                            (((dataSignallength_u32*8) > (ptrSigConfig->dataSize_u16)) ||(dataSignallength_u32==0u)))
#endif
#else
                                        /*MR12 RULE VIOLATION: The is required for implementation*/
										if(((ptrDidConfig->dataDynamicDid_b) == FALSE)   &&  (((dataSignallength_u32 * 8) > (ptrSigConfig->dataSize_u16)) ||(dataSignallength_u32==0u)))
#endif
                                            /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                        {
                                            s_dataReadIfcVal_u8 = E_NOT_OK;
                                            /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. */
                                            break;
                                        }
                            }
                            else
                            {

                                /* MR12 RULE 13.5 VIOLATION: The right hand operand of '&&' or '||' has side effects - The statements inside needs to be executed only if all the conditions are satisfied */
                                if(((ptrSigConfig->usePort == USE_DATA_SYNCH_CLIENT_SERVER)    || (ptrSigConfig->usePort == USE_DATA_ASYNCH_CLIENT_SERVER))   &&  (Dcm_IsInfrastructureErrorPresent_b(s_dataLengthFnc_retVal_u8) != FALSE))
                                {
                                    s_dataReadIfcVal_u8=DCM_INFRASTRUCTURE_ERROR;
                                }
                                /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                else if(DCM_E_PENDING==s_dataLengthFnc_retVal_u8)
                                {
                                    s_dataReadIfcVal_u8 = DCM_E_PENDING;
                                }
                                else
                                {
                                    s_dataReadIfcVal_u8 = E_NOT_OK;
                                }
                                /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. */
                                break;
                            }
							/*MR12 RULE VIOLATION: The is required for implementation*/
                            if(FALSE == ptrDidConfig->dataDynamicDid_b)
                            {
#if ((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#if(DCM_CFG_READDATALENGTH_BITS!=DCM_CFG_OFF)
                                Dcm_ConvBitsToBytes(&dataSignallength_u32);
#endif
#endif
                            }
                            s_posnTargetSig_u32 = (uint32)(posnTarget_u32+s_datalengthinfo_u32);
                            s_datalengthinfo_u32 = (uint32)(s_datalengthinfo_u32+dataSignallength_u32);
#endif
                        }
                    }

                    /* Find the port configured for the Signal */
                    if ((ptrSigConfig->adrReadFnc_cpv)!= NULL_PTR)
                    {
                        ptrRDBIFnc=ptrSigConfig->adrReadFnc_cpv;
                        /* Read operation is synchronous */
                        if((ptrSigConfig->usePort ==USE_DATA_SYNCH_FNC) ||          \
                                (ptrSigConfig->usePort == USE_DATA_SYNCH_CLIENT_SERVER))
                        {
#if(DCM_CFG_DSP_READ_SYNCH_FNC_ENABLED != DCM_CFG_OFF)
                            /* Dcm437: Call function to check if conditions are fulfilled to read the DID */
                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                            s_dataReadIfcVal_u8 = (*(ReadFunc1_pfct)(ptrRDBIFnc))(&adrTargetBuffer_pu8[s_posnTargetSig_u32]);
#endif
                        }
#if((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#if(DCM_CFG_DSP_READ_ASYNCH_FNC_ENABLED != DCM_CFG_OFF)
                        /* Read operation is Asynchronous */
                        else if((ptrSigConfig->usePort == USE_DATA_ASYNCH_FNC) ||
                                (ptrSigConfig->usePort == USE_DATA_ASYNCH_CLIENT_SERVER))
                        {
                            /* Dcm437: Call function to check if conditions are fulfilled to read the DID */
                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                            s_dataReadIfcVal_u8 = (*(ReadFunc2_ptr)(ptrRDBIFnc))(Dcm_DspReadDidOpStatus_u8, &adrTargetBuffer_pu8[s_posnTargetSig_u32]);
                        }
#endif
                        else
                        {
#if(DCM_CFG_DSP_READ_SR_ENABLED != DCM_CFG_OFF)
                            /* Sender Receiver interfaces are used for reading */
                            if(ptrSigConfig->usePort == USE_DATA_SENDER_RECEIVER)
                            {
                                /* Check for the type of signal */
                                /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                switch(ptrSigConfig->dataType_en)
                                {
#if(DCM_CFG_DSP_READ_BOOLEAN_SR_ENABLED != DCM_CFG_OFF)
                                    case DCM_BOOLEAN:
                                    {   /* Read boolean signal */
                                        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                        s_dataReadIfcVal_u8 = (*(ReadFunc3_pfct)(ptrRDBIFnc))(&dataSignal_b);
                                        /* Reset the variable before using */
                                        dataSignal_u32 = 0x0u;

                                        /* Copy the data if the signal read is set */
                                        if(dataSignal_b != FALSE)
                                        {
                                            dataSignal_u32 = 0x01u;
                                        }
                                        /* Store the read signal before proceeding to next signal */
                                        Dcm_StoreSignal(ptrSigConfig->dataType_en,
                                                (ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16),
                                                &adrTargetBuffer_pu8[posnTarget_u32], dataSignal_u32,
                                                ptrSigConfig->dataendianness_en);
                                        break;
                                    }
#endif
#if(DCM_CFG_DSP_READ_UINT8_SR_ENABLED != DCM_CFG_OFF)
                                    case DCM_UINT8:
                                    {
                                        nrElements_u16 = (uint16)((uint32)ptrSigConfig->dataSize_u16/8u);

                                        if(ptrSigConfig->dataSize_u16 == 8)
                                        {   /* Read uint8 signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc1_pfct)(ptrRDBIFnc))(&dataSignal_u8);
                                            Dcm_DspArraySignal_au8[0] = dataSignal_u8;
                                        }
                                        else /* Array of UINT8 */
                                        {   /* Read uint8 array of signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc1_pfct)(ptrRDBIFnc))(Dcm_DspArraySignal_au8);
                                        }
                                        /* Copy the signals to Global buffer */
                                        for(idxLoop_u16=0; ((idxLoop_u16 < nrElements_u16)&&(s_dataReadIfcVal_u8 == E_OK)); idxLoop_u16++)
                                        {
                                            dataSignal_u32 = (uint32)Dcm_DspArraySignal_au8[idxLoop_u16];
                                            /* Store the read signal before proceeding to next signal */
                                            Dcm_StoreSignal(ptrSigConfig->dataType_en,
                                                    (uint16)((ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16+(uint16)(idxLoop_u16*8u))),
                                                    &adrTargetBuffer_pu8[posnTarget_u32], dataSignal_u32,
                                                    ptrSigConfig->dataendianness_en);
                                        }
                                        break;
                                    }
#endif
#if(DCM_CFG_DSP_READ_UINT16_SR_ENABLED != DCM_CFG_OFF)
                                    case DCM_UINT16:
                                    {
                                        nrElements_u16 = (uint16)((uint32)(ptrSigConfig->dataSize_u16)/16u);

                                        if(ptrSigConfig->dataSize_u16 == 16)
                                        {   /* Read uint8 signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc4_pfct)(ptrRDBIFnc))(&dataSignal_u16);
                                            Dcm_DspArraySignal_au16[0] = dataSignal_u16;
                                        }
                                        else
                                        {   /* Read uint16 array of signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc4_pfct)(ptrRDBIFnc))(Dcm_DspArraySignal_au16);
                                        }
                                        /* Copy the signals to Global buffer */
                                        for(idxLoop_u16=0; ((idxLoop_u16 < nrElements_u16)&&(s_dataReadIfcVal_u8 == E_OK)); idxLoop_u16++)
                                        {
                                            dataSignal_u32 = (uint32)Dcm_DspArraySignal_au16[idxLoop_u16];
                                            /* Store the read signal before proceeding to next signal */
                                            Dcm_StoreSignal(ptrSigConfig->dataType_en,
                                                    (uint16)((ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16+(uint32)(idxLoop_u16*16u))),
                                                    &adrTargetBuffer_pu8[posnTarget_u32], dataSignal_u32,
                                                    ptrSigConfig->dataendianness_en);
                                        }
                                        break;
                                    }
#endif
#if(DCM_CFG_DSP_READ_UINT32_SR_ENABLED != DCM_CFG_OFF)
                                    case DCM_UINT32:
                                    {
                                        nrElements_u16 = (uint16)((uint32)(ptrSigConfig->dataSize_u16)/32u);

                                        if(ptrSigConfig->dataSize_u16 == 32)
                                        {   /* Read uint32 signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc5_pfct)(ptrRDBIFnc))(&dataSignal_u32);
                                            Dcm_DspArraySignal_au32[0] = dataSignal_u32;
                                        }
                                        else
                                        {   /* Read uint32 array of signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc5_pfct)(ptrRDBIFnc))(Dcm_DspArraySignal_au32);
                                        }
                                        /* Copy the signals to Global buffer */
                                        for(idxLoop_u16=0; ((idxLoop_u16 < nrElements_u16)&&(s_dataReadIfcVal_u8 == E_OK)); idxLoop_u16++)
                                        {
                                            dataSignal_u32 = Dcm_DspArraySignal_au32[idxLoop_u16];
                                            /* Store the read signal before proceeding to next signal */
                                            Dcm_StoreSignal(ptrSigConfig->dataType_en,
                                                    (uint16)((ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16+(uint16)(idxLoop_u16*32u))),
                                                    &adrTargetBuffer_pu8[posnTarget_u32], dataSignal_u32,
                                                    ptrSigConfig->dataendianness_en);
                                        }
                                        break;
                                    }
#endif
#if(DCM_CFG_DSP_READ_SINT8_SR_ENABLED != DCM_CFG_OFF)
                                    case DCM_SINT8:
                                    {
                                        nrElements_u16 = (uint16)((uint32)ptrSigConfig->dataSize_u16/8u);

                                        if(ptrSigConfig->dataSize_u16 == 8)
                                        {   /* Read sint8 signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc6_pfct)(ptrRDBIFnc))(&dataSignal_s8);
                                            Dcm_DspArraySignal_as8[0] = dataSignal_s8;
                                        }
                                        else
                                        {   /* Read sint8 array of signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc6_pfct)(ptrRDBIFnc))(Dcm_DspArraySignal_as8);
                                        }
                                        /* Copy the signals to Global buffer */
                                        for(idxLoop_u16=0; ((idxLoop_u16 < nrElements_u16)&&(s_dataReadIfcVal_u8 == E_OK)); idxLoop_u16++)
                                        {
                                            dataSignal_u32 = (uint32)Dcm_DspArraySignal_as8[idxLoop_u16];
                                            /* Store the read signal before proceeding to next signal */
                                            Dcm_StoreSignal(ptrSigConfig->dataType_en,
                                                    (uint16)((ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16+(uint32)(idxLoop_u16*8u))),
                                                    &adrTargetBuffer_pu8[posnTarget_u32], dataSignal_u32,
                                                    ptrSigConfig->dataendianness_en);
                                        }
                                        break;
                                    }
#endif
#if(DCM_CFG_DSP_READ_SINT16_SR_ENABLED != DCM_CFG_OFF)
                                    case DCM_SINT16:
                                    {
                                        nrElements_u16 = (uint16)((uint32)(ptrSigConfig->dataSize_u16)/16u);

                                        if(ptrSigConfig->dataSize_u16 == 16)
                                        {   /* Read sint8 signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc7_pfct)(ptrRDBIFnc))(&dataSignal_s16);
                                            Dcm_DspArraySignal_as16[0] = dataSignal_s16;
                                        }
                                        else
                                        {   /* Read sint16 array of signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc7_pfct)(ptrRDBIFnc))(Dcm_DspArraySignal_as16);
                                        }
                                        /* Copy the signals to Global buffer */
                                        for(idxLoop_u16=0; ((idxLoop_u16 < nrElements_u16)&&(s_dataReadIfcVal_u8 == E_OK)); idxLoop_u16++)
                                        {
                                            dataSignal_u32 = (uint32)Dcm_DspArraySignal_as16[idxLoop_u16];
                                            /* Store the read signal before proceeding to next signal */
                                            Dcm_StoreSignal(ptrSigConfig->dataType_en,
                                                    (uint16)((ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16+(uint16)(idxLoop_u16*16u))),
                                                    &adrTargetBuffer_pu8[posnTarget_u32], dataSignal_u32,
                                                    ptrSigConfig->dataendianness_en);
                                        }
                                        break;
                                    }
#endif
#if(DCM_CFG_DSP_READ_SINT32_SR_ENABLED != DCM_CFG_OFF)
                                    case DCM_SINT32:
                                    {
                                        nrElements_u16 = (uint16)((uint32)(ptrSigConfig->dataSize_u16)/32u);

                                        if(ptrSigConfig->dataSize_u16 == 32)
                                        {   /* Read sint8 signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc8_pfct)(ptrRDBIFnc))(&dataSignal_s32);
                                            Dcm_DspArraySignal_as32[0] = dataSignal_s32;
                                        }
                                        else
                                        {   /* Read sint32 array of signal */
                                            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
                                            s_dataReadIfcVal_u8 = (*(ReadFunc8_pfct)(ptrRDBIFnc))(Dcm_DspArraySignal_as32);
                                        }
                                        /* Copy the signals to Global buffer */
                                        for(idxLoop_u16=0; ((idxLoop_u16 < nrElements_u16)&&(s_dataReadIfcVal_u8 == E_OK)); idxLoop_u16++)
                                        {
                                            dataSignal_u32 = (uint32)Dcm_DspArraySignal_as32[idxLoop_u16];
                                            /* Store the read signal before proceeding to next signal */
                                            Dcm_StoreSignal(ptrSigConfig->dataType_en,
                                                    (uint16)((ptrDidConfig->adrDidSignalConfig_pcst[Dcm_DidSignalIdx_u16].posnSigBit_u16+(uint16)(idxLoop_u16*32u))),
                                                    &adrTargetBuffer_pu8[posnTarget_u32], dataSignal_u32,
                                                    ptrSigConfig->dataendianness_en);
                                        }
                                        break;
                                    }
#endif
                                    default:
                                    {   /* Dummy default case */
                                        break;
                                    }
                                }
                            }
#endif
                        }
#endif
                        if(s_dataReadIfcVal_u8!=E_OK)
                        {
                            /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. */
                            break;
                        }
                    }
#if (DCM_CFG_DSP_NVRAM_ENABLED != DCM_CFG_OFF)
                    else if(ptrSigConfig->usePort == USE_BLOCK_ID)

                    {
						/*MR12 RULE VIOLATION: The is required for implementation*/
                        if(Dcm_flgNvmReadPending_b== FALSE)
                        {
                            dataNvmReadBlockRetVal_u8=NvM_ReadBlock(ptrSigConfig->dataNvmBlockId_u16,&adrTargetBuffer_pu8[s_posnTargetSig_u32]);
                            if(dataNvmReadBlockRetVal_u8 != E_OK)
                            {
                                Dcm_flgNvmReadPending_b= FALSE;
                                s_dataReadIfcVal_u8 =E_NOT_OK;
                            }
                            else
                            {
                                /*MR12 RULE VIOLATION: The is required for implementation*/
                                Dcm_flgNvmReadPending_b= TRUE;
                                s_dataReadIfcVal_u8 =DCM_E_PENDING;
                            }
                            /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. */
                            break;
                        }
                        else
                        {
                            dataNvmGetErrorRetVal_u8= NvM_GetErrorStatus(ptrSigConfig->dataNvmBlockId_u16,&dataRequestResult_u8);
							/*MR12 RULE VIOLATION: The is required for implementation*/
                            Dcm_flgNvmReadPending_b =FALSE;
                            if(dataNvmGetErrorRetVal_u8 != E_OK)
                            {
                                s_dataReadIfcVal_u8 =E_NOT_OK;
                                /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. */
                                break;
                            }
                            else
                            {
                                /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                if((dataRequestResult_u8 == NVM_REQ_INTEGRITY_FAILED) || (dataRequestResult_u8 == NVM_REQ_NV_INVALIDATED) ||
                                        (dataRequestResult_u8 == NVM_REQ_CANCELED) || (dataRequestResult_u8 == NVM_REQ_REDUNDANCY_FAILED) ||
                                        (dataRequestResult_u8 == NVM_REQ_RESTORED_FROM_ROM) || (dataRequestResult_u8 == NVM_REQ_NOT_OK))
                                {
                                    s_dataReadIfcVal_u8 =DCM_E_REQUEST_ENV_NOK;
                                }
                                else if(dataRequestResult_u8 == NVM_REQ_PENDING)
                                {
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                    Dcm_flgNvmReadPending_b =TRUE;
                                    s_dataReadIfcVal_u8 = DCM_E_PENDING;
                                }
                                else if(dataRequestResult_u8==NVM_REQ_OK)
                                {
                                    s_dataReadIfcVal_u8 =E_OK;
                                }
                                else
                                {
                                    s_dataReadIfcVal_u8 =E_NOT_OK;
                                }
                                /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                if(dataRequestResult_u8!=NVM_REQ_OK)
                                {
                                    /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. */
                                    break;
                                }
                            }
                        }
                    }
#endif
                    else
                    {
                        /*Dummy Else clause to remove MISRA warnings*/
                    }
                }

                switch (s_dataReadIfcVal_u8)
                {
                    /* MR12 RULE VIOLATION:This is required for implementation*/
                    case E_OK:
                    {
                        posnTarget_u32=(posnTarget_u32-2u);
                        adrTargetBuffer_pu8[posnTarget_u32]   = (uint8)((ptrDidConfig->dataDid_u16)>>8u);
                        adrTargetBuffer_pu8[posnTarget_u32+1u] = (uint8)((ptrDidConfig->dataDid_u16));
                        /* Updating the length to be filled */
                        Dcm_GetDataTotalLength_u32 = (Dcm_GetDataTotalLength_u32 - (Dcm_GetDataLengthOfCurrentData_u32 + 2u));
                        /* Updating the number of DIDs for which data has to be read  */
                        Dcm_GetDataNumOfIndex_u16--;
                        Dcm_GetDataState_en=DCM_GETDATA_STATUS_GETLENGTH;
                        break;
                    }
                    case DCM_E_PENDING:
                    {
                        dataRetVal_u8 = DCM_GETDATA_RETVAL_PENDING;
                        break;
                    }

                     /* MR12 RULE VIOLATION:This is required for implementation*/
                    case DCM_E_REQUEST_ENV_NOK:
                    {
                        if(E_OK == s_dataLengthFnc_retVal_u8)
                        {
                            dataNrcRetval_u8 = DcmAppl_DcmReadDataNRC(s_dataID_u16,s_posnTargetSig_u32,dataNegRespCode_u8);
                        }

                        if((dataNrcRetval_u8!=E_OK)||(*dataNegRespCode_u8 == 0x0))
                        {
                            *dataNegRespCode_u8 = DCM_E_GENERALREJECT;
                        }

                        dataRetVal_u8 =DCM_GETDATA_RETVAL_INVALIDCONDITIONS;
                        /* Reset the state */
                        Dcm_GetDataState_en = DCM_GETDATA_STATUS_INIT;
                        Dcm_DidSignalIdx_u16 = 0x0;
                        break;
                    }
                    /* MR12 RULE VIOLATION:This is required for implementation*/
                    case E_NOT_OK:
                    {
                        /*ReadData Application function has returned E_NOT_OK, Invoke DcmAppl to obtain the NRC value to be passed on to the tester*/
                        if(E_OK == s_dataLengthFnc_retVal_u8)
                        {
                            dataNrcRetval_u8 = DcmAppl_DcmReadDataNRC(s_dataID_u16,s_posnTargetSig_u32,dataNegRespCode_u8);
                        }

                        if((dataNrcRetval_u8!=E_OK)||(*dataNegRespCode_u8 == 0x0))
                        {
                            *dataNegRespCode_u8 = DCM_E_GENERALREJECT;
                        }
                    }
                    /* MR12 RULE 16.3 VIOLATION: Break statement in case E_NOT_OK is intentionally not inculded-for optimized code*/
                    default:
                    {
                        dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                        /* Reset the state */
                        Dcm_GetDataState_en = DCM_GETDATA_STATUS_INIT;
                        Dcm_DidSignalIdx_u16 = 0x0;
                        break;
                    }
                }
#endif
            }
            else
            {
#if (DCM_CFG_DIDRANGE_EXTENSION != DCM_CFG_OFF)
                if ((Dcm_DIDRangeConfig_cast[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16].adrReadFnc_pfct)!= NULL_PTR)
                {
                    *dataNegRespCode_u8=0x0;
                    s_dataReadIfcVal_u8 = (*(Dcm_DIDRangeConfig_cast[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16].adrReadFnc_pfct))
                                                                                    (s_dataID_u16,&adrTargetBuffer_pu8[posnTarget_u32],Dcm_DspReadDidOpStatus_u8,&dataLength_u16,dataNegRespCode_u8);


                    switch (s_dataReadIfcVal_u8)
                    {
						/* MR12 RULE 10.3 VIOLATION: The return types are part of enum variable*/
                        case E_OK:
                        {
                            posnTarget_u32=(posnTarget_u32-2u);
                            adrTargetBuffer_pu8[posnTarget_u32]   = (uint8)(s_dataID_u16>>8u);
                            adrTargetBuffer_pu8[posnTarget_u32+1u] = (uint8)(s_dataID_u16);
                            /* Updating the length to be filled */
                            Dcm_GetDataTotalLength_u32 = (Dcm_GetDataTotalLength_u32 - (Dcm_GetDataLengthOfCurrentData_u32 + 2u));
                            /* Updating the number of DIDs for which data has to be read  */
                            Dcm_GetDataNumOfIndex_u16--;
                            Dcm_GetDataState_en=DCM_GETDATA_STATUS_GETLENGTH;
                            Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                            break;
                        }
                        case DCM_E_PENDING:
                        {
#if ((DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
                            /*MR12 RULE VIOLATION: The is required for implementation*/
                            Dcm_flgDspDidRangePending_b = TRUE;
#endif
                            dataRetVal_u8 = DCM_GETDATA_RETVAL_PENDING;
                            break;
                        }
                        case E_NOT_OK:
                        {
                            /* MR12 RULE VIOLATION: Break statement in case E_NOT_OK is intentionally not inculded-for optimized code*/
                            /*ReadData Application function has returned E_NOT_OK, Invoke DcmAppl to obtain the NRC value to be passed on to the tester*/
                            dataNrcRetval_u8 = DcmAppl_DcmReadDataNRC(s_dataID_u16,0x0,dataNegRespCode_u8);
                            if((dataNrcRetval_u8!=E_OK)||(*dataNegRespCode_u8 == (uint8)0x0))
                            {
                                *dataNegRespCode_u8 = DCM_E_GENERALREJECT;
                            }
                        }
						/* MR12 RULE 16.3 VIOLATION: The previous case statement need not break as activities in default state also needs to be executed*/
                        default:
                        {
                            /* MR12 RULE VIOLATION: Break statement in case E_NOT_OK is intentionally not inculded-for optimized code*/
                            dataRetVal_u8 = DCM_GETDATA_RETVAL_INTERNALERROR;
                            /* Reset the state */
                            Dcm_GetDataState_en = DCM_GETDATA_STATUS_INIT;
                            Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                            break;
                        }
                    }
                }
#endif
            }
        }
    }
    if (dataRetVal_u8 == DCM_GETDATA_RETVAL_OK)
    { /* If all are correctly processed we need to set our status back to init for the next call */
        Dcm_GetDataState_en=DCM_GETDATA_STATUS_INIT;
    }
    return dataRetVal_u8;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/**
 **************************************************************************************************
 * Dcm_DcmReadDataByIdentifier (Dcm253):
 *  The ReadDataByIdentifier service allows the client to request data record values from the server
 *  identified by one or more dataIdentifiers.
 *  Function is called by DSD, when ReadDataByIdentifier request is received (SID set to 0x22),
 *  this service provided in DSP module and configured in DCM identifier table.
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC (void,DCM_CODE) Dcm_DcmReadDataByIdentifier (P2VAR (Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR (Dcm_NegativeResponseCodeType, AUTOMATIC) dataNegRespCode_u8; /* Local variable for Negative response code */

    /* Initialisation of local variables */
    dataNegRespCode_u8             =    0x0;

    /* On the first service call */
    if (Dcm_stRdbi_en == DCM_RDBI_IDLE)
    {
        /* Check the request length: */
        /* - Minimum request length must be a DID length */
        /* - Request length must be even */
        if ((pMsgContext->reqDataLen < DCM_RDBI_SIZE_DID) ||
            ((pMsgContext->reqDataLen & 0x0001u) != 0uL))
        {
            /* Invalid Request Length --> Set corresponding Negative response code */
            dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
            Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
        }
        /* If request length is correct */
        else
        {
            /* Get number of requested DIDs within the request */
            /* (at this place pMsgContext->reqDataLen is necessarily even) */
            Dcm_RdbiReqDidNb_u16 = (uint16)(pMsgContext->reqDataLen / DCM_RDBI_SIZE_DID);

            /* Dcm638: If a maximum number of DIDs within one request was configured (non zero)  */
            /* and if the number of requested DIDs in the request exceeds this maximum allowed   */
            if ((DCM_CFG_MAXDIDTOREAD != 0u) &&
                (Dcm_RdbiReqDidNb_u16 > DCM_CFG_MAXDIDTOREAD))
            {
                /* Set Negative response code "Incorrect Message Length Or invalid format" */
                dataNegRespCode_u8  = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
            }
            else
            {
                Dcm_stRdbi_en = DCM_RDBI_GET_LENGTH;
            }
        }
    }
    if (Dcm_stRdbi_en == DCM_RDBI_GET_LENGTH)
    {
        /* Local variable to store return value of function Dcm_DspGetTotalLengthOfDIDs_en */
        VAR (Dcm_LenCalcRet_ten, AUTOMATIC) dataFuncRetVal_en;
#if((DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)||(DCM_CFG_LIMITRDBIRESPTOBUFSIZE != DCM_CFG_OFF))
        Dcm_DspRdbiMaxRespLen_u32 = (pMsgContext->resMaxDataLen);
#endif
        /* Calling API to get the total length of DIDs */
        dataFuncRetVal_en = Dcm_DspGetTotalLengthOfDIDs_en (&pMsgContext->reqData[0],
                                                   Dcm_RdbiReqDidNb_u16,
                                                   &Dcm_NumOfIndices_u16,
                                                   &Dcm_TotalLength_u32,
                                                   &dataNegRespCode_u8);
        switch (dataFuncRetVal_en)
        {
            case DCM_LENCALC_RETVAL_OK:
                /* Calculate total length after adding space for the DIDs in the response */
                Dcm_TotalLength_u32 = (uint32)(Dcm_TotalLength_u32 + (2 * Dcm_NumOfIndices_u16));

                /* Calculate total response length */
                pMsgContext->resDataLen = (Dcm_MsgLenType)Dcm_TotalLength_u32;

#if (DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
                /*Check if the data fits within the can frames maximum possible data size allowed by protocol using multiple frames*/
				/*MR12 RULE VIOLATION: The is required for implementation*/
                if(Dcm_Dsld_CheckTotalResponseLength(pMsgContext->resDataLen) != FALSE)
                {
                      /* Initializing the filled response length in page and the total filled response length */
                      s_Dcm_FilledLengthCurrentPage_u32 = 0x0;

                      /*Variable set to false to indicate that the first page is not set*/
					  /*MR12 RULE VIOLATION: The is required for implementation*/
                      Dcm_RdbiFirstPageSent_b = FALSE;

                      /* Move the RDBI state machine to get Data from the application*/
                      Dcm_stRdbi_en = DCM_RDBI_GET_DATA;

                      Dcm_adrUpdatePage_pfct = &Dcm_Dsp_RDBIUpdatePage;

                      /* Call the DCM API and start Paged processing */
                      Dcm_StartPagedProcessing(pMsgContext);

                 }
                 else
                 {
                      /* Response buffer exceeded - set negative response code */
                      dataNegRespCode_u8     = DCM_E_RESPONSE_TOO_LONG;
                      Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
                 }
    #else
                /* Check if data fit into response buffer */
                if (Dcm_TotalLength_u32<= pMsgContext->resMaxDataLen)
                {
                    Dcm_stRdbi_en = DCM_RDBI_GET_DATA;
                }
                /* If the total response length is greater than available buffer length */
                else
                {
                    /* Set negative response code */
                    dataNegRespCode_u8  = DCM_E_RESPONSE_TOO_LONG;
                    Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
                }
    #endif
                Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                break;
            case DCM_LENCALC_RETVAL_PENDING:
                /* Do nothing and call again */
                Dcm_DspReadDidOpStatus_u8 = DCM_PENDING;
                break;
            case DCM_LENCALC_RETVAL_ERROR:
                /* Keep Negative response code of sub-function */
                Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
                Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                break;
            default:
                /* Set Negative response code  */
                dataNegRespCode_u8  = DCM_E_GENERALREJECT;
                Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
                Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                break;
        }
    }
    if (Dcm_stRdbi_en == DCM_RDBI_GET_DATA)
    {
        /* Check if number of valid DIDs (DIDs supported and which has data) is zero */
        if (Dcm_NumOfIndices_u16==0)
        {
            /* Set Negative response code for non supported ID */
            dataNegRespCode_u8  = DCM_E_REQUESTOUTOFRANGE;
            Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
        }
        else
        {
            VAR (Dcm_GetDataRet_ten, AUTOMATIC) dataFuncRetVal_en; /* Local variable to store the return value */
            /* Calling function to read data corresponding to the valid DIDs in request  */
#if (DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
            dataFuncRetVal_en= Dcm_GetData_en(&pMsgContext->reqData[0],
                                                Dcm_DspRdbiRespBufPtr_u8,
                                                Dcm_NumOfIndices_u16,
                                                &dataNegRespCode_u8
                                             );
#else
            dataFuncRetVal_en= Dcm_GetData_en(&pMsgContext->reqData[0],
                                                 pMsgContext->resData,
                                                 Dcm_NumOfIndices_u16,
                                                 &dataNegRespCode_u8,
                                                 Dcm_TotalLength_u32
                                              );
#endif

            switch (dataFuncRetVal_en)
            {
                case DCM_GETDATA_RETVAL_OK:
                    /* Set final response length */
                    pMsgContext->resDataLen =  Dcm_TotalLength_u32;
                    /* Reset Signal Index to 0 */
                    Dcm_DidSignalIdx_u16 = 0x0;
                    /* Send positive response */
                    Dcm_ProcessingDone (pMsgContext);

                    /* Update the state machine status to DCM_RDBI_IDLE */
                    Dcm_stRdbi_en = DCM_RDBI_IDLE;
                    Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                    break;
                case DCM_GETDATA_RETVAL_PENDING:
                    /* do nothing and call again */
                    Dcm_DspReadDidOpStatus_u8 = DCM_PENDING;
                    break;
                case DCM_GETDATA_RETVAL_INVALIDCONDITIONS:
                    dataNegRespCode_u8  = DCM_E_CONDITIONSNOTCORRECT;
                    Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
                    Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                    break;
#if (DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF)
                case DCM_GETDATA_PAGED_BUFFER_TX:
                    /*Do Nothing here, state machine is handle with paged buffer transmission*/

                    break;
#endif
                case DCM_GETDATA_RETVAL_INTERNALERROR:
                default:
                    /* Set Negative response code "internal error" */
                    if(0x0 == dataNegRespCode_u8)
                    {
                        dataNegRespCode_u8  = DCM_E_GENERALREJECT;
                    }
                    else
                    {
                        /*Do Nothing NRC is already set by the application */
                    }
                    Dcm_stRdbi_en = DCM_RDBI_NEG_RESP;
                Dcm_DspReadDidOpStatus_u8 = DCM_INITIAL;
                break;
            }
        }
    }

    /* If any error was encountered, i.e. negative response code is set */
    if (Dcm_stRdbi_en == DCM_RDBI_NEG_RESP)
    {
        /* Reset Signal Index */
        Dcm_DidSignalIdx_u16 = 0x0;
        Dcm_SetNegResponse (pMsgContext, dataNegRespCode_u8);
        Dcm_ProcessingDone (pMsgContext);

        /* Update the state machine status to DCM_RDBI_IDLE */
        Dcm_stRdbi_en = DCM_RDBI_IDLE;
    }

    return;
}


/**
 *************************************************************************************************************************************************************
 * Dcm_GetActiveRDBIDid:
 *
 * This API returns the active DID being processed when RDBI service request is being processed. This function is called from the Dcm API Dcm_GetActiveDid
 *
 *
 * \param     uint16* dataDid_u16 : Parameter for updating of the DID under processing. The DID value returned is valid only if return value is E_OK.
 * \retval    Std_ReturnType : E_OK : The DID under processing is a normal DID.The parameter dataDid_u16 contains valid DID value in this case.
 *                             E_NOT_OK: The DID under processing is a range DID. The parameter dataDid_u16 contains invalid data in this case.
 * \seealso
 *
 **************************************************************************************************************************************************************
 */
FUNC(Std_ReturnType,DCM_CODE) Dcm_GetActiveRDBIDid(P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) dataDid_u16)
{
    VAR(Std_ReturnType,AUTOMATIC) dataRetVal_u8; /* Variable to store the return value */
    P2CONST(Dcm_DIDConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrDidConfig;
    ptrDidConfig =&Dcm_DIDConfig[s_Dcm_idxRdbiDidIndexType_st.idxIndex_u16];

    /* Initialisation of local variables  */
    dataRetVal_u8 = E_NOT_OK;

    /* Check if the DID currently under process is a normal DID */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if(s_Dcm_idxRdbiDidIndexType_st.dataRange_b==FALSE)
    {
#if (DCM_CFG_DIDSUPPORT != DCM_CFG_OFF )
        /* Update the DID value currently under process */
        *dataDid_u16 = ptrDidConfig->dataDid_u16;
#endif
        /* Update the return value to E_OK */
        dataRetVal_u8 = E_OK;
    }
    return (dataRetVal_u8);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif


/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 8     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 7     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 6     01.07.2015 GET1COB
*   CSCRM00909614
* 
* AR40.10.0.0; 5     14.05.2015 CRA4KOR
*   CSCRM00836371
* 
* AR40.10.0.0; 4     19.04.2015 GET1COB
*   CSCRM00783074
* 
* AR40.10.0.0; 3     18.03.2015 GET1COB
*   CSCRM00783074
* 
* AR40.10.0.0; 2     17.03.2015 MER3KOR
*   CSCRM00783074
* 
* AR40.10.0.0; 1     17.02.2015 PJR4KOR
*   CSCRM00649704
* 
* AR40.10.0.0; 0     13.02.2015 GET1COB
*   CSCRM00747026
* 
* AR40.9.0.0; 4     06.01.2015 MER3KOR
*   CSCRM00741196
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
