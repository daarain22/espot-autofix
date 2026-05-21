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
 * $Name______:DcmDspUds_Wmba$
 * $Variant___:AR40.10.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/


#include "DcmDspUds_Wmba_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_WRITEMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)

#include "DcmDspUds_Wmba_Priv.h"

/* Global variable declarations */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DspWmbaStates_ten,DCM_VAR) Dcm_stDspStateWmba_en;   	/* WMBA state */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_OpStatusType,  DCM_VAR) Dcm_stWmbaOpstatus_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint32,            DCM_VAR) Dcm_adrMemoryAddress_u32; 	/*Variable to store the memory address requested by the tester*/
static VAR(uint32,            DCM_VAR) Dcm_nrWriteMemoryLength_u32; 	/*Variable to store the memory length requested by the tester*/
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint16,            DCM_VAR) Dcm_idxDspWmba_u16; 	/* Variable to store the idxLoop_u8 of the Memory address in Dcm_WMBAConfig_cast table */
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint8,  DCM_VAR) Dcm_nrMemDataSize_u8;  				/* variable for storing the data record dataSize_u16*/
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint8,  DCM_VAR) Dcm_nrMemAddrSize_u8;  				/* variable for storing the memory address dataSize_u16*/
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static FUNC (Dcm_WmbaSupportRet_t,DCM_CODE) Dcm_WmbaSupportOfIndex_u8 (VAR (uint16,AUTOMATIC) idxLoop_u8,
                                        				 P2VAR (Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) adrNegRespCode_pu8);
static FUNC (Std_ReturnType,DCM_CODE) Dcm_GetIndexOfWmba_u8(VAR   (uint32,AUTOMATIC) dataMemAddr_u32,
									   	   	   	  VAR   (uint32,AUTOMATIC) dataMemLength_u32,
									   	   	   	  P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA) idxLoop_u8);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dcm_WMBAIni : Initialisaton function for Write Memory By Address (0x3D) Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_WMBAIni (void)
{
	if(DCM_PENDING == Dcm_stWmbaOpstatus_u8)
	{
	(void)(DcmAppl_Dcm_WriteMemory(DCM_CANCEL,Dcm_WMBAConfig_cast[Dcm_idxDspWmba_u16].dataMemoryValue_u8,Dcm_adrMemoryAddress_u32,Dcm_nrWriteMemoryLength_u32,
											NULL_PTR));
	}

	/* Initialize the state of WMBA to IDLE */
	Dcm_stDspStateWmba_en = DCM_DSP_WMBA_IDLE;

	/* Reset the OpStatus */
	Dcm_stWmbaOpstatus_u8 = DCM_INITIAL;

}



/**
 **************************************************************************************************
 * Dcm_WmbaSupportOfIndex_u8:
 *
 * Calculate if the ID at position idxLoop_u8 in the Dcm_DIDConfig is supported at this point in time or not.
 *
 * \param     idxLoop_u8: idxLoop_u8 in Dcm_DIDConfig
 *            direction: check for read or write support:     DCM_SUPPORT_READ,    DCM_SUPPORT_WRITE
 *            adrNegRespCode_pu8: Pointer to a Byte in which to store a negative Response code in case of detection of
 *                         an error in the request.
 *
 * \retval
 * DCM_SUPPORT_OK,                ID is supported
 * DCM_SUPPORT_SESSION_VIOLATED,  ID is not supported in the current session; negative response code is set to adrNegRespCode_pu8
 * DCM_SUPPORT_SECURITY_VIOLATED, ID is not supported in the current security level; negative response code is set to adrNegRespCode_pu8
 * DCM_SUPPORT_CONDITION_VIOLATED,ID is not supported as per configured callback function; negative response code is set to adrNegRespCode_pu8
 * DCM_SUPPORT_CONDITION_PENDING  checking needs more time. call again.
 * \seealso
 *
 **************************************************************************************************
 */

static FUNC (Dcm_WmbaSupportRet_t,DCM_CODE) Dcm_WmbaSupportOfIndex_u8 (VAR (uint16,AUTOMATIC) idxLoop_u8,
                                        				 P2VAR (Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) adrNegRespCode_pu8)
{

	VAR (uint32,AUTOMATIC) dataSessionMask_u32;   /* Variable to hold the configured sessions value */
	VAR (uint32,AUTOMATIC) dataSecurityMask_u32;  /* Variable to hold the configured security value */
	P2CONST(Dcm_WMBAConfig_tst,AUTOMATIC,DCM_INTERN_CONST) adrWmbaConfig_pcst; /* Pointer to WmBA configuration */
	VAR (Dcm_WmbaSupportRet_t, AUTOMATIC) dataRetVal_en; /* return value of this function */
	VAR (Std_ReturnType,   AUTOMATIC) dataModeChkRetval_u8; /*Return value of mode rule check API*/
	VAR (Std_ReturnType,   AUTOMATIC) stGetMemAccess_u8; /* Return value of Memory access check API */
	VAR(boolean,AUTOMATIC)						isModeChkRetval_b;	  /*Return value of mode rule check API*/

	/* Initialize local variables */
	dataRetVal_en = DCM_WMBA_SUPPORT_OK;  /* Return value of this function */
    *adrNegRespCode_pu8     = 0x00;
	adrWmbaConfig_pcst = &Dcm_WMBAConfig_cast[idxLoop_u8];

	/*Copy the session and security level of WMBA configured*/
	dataSessionMask_u32 = adrWmbaConfig_pcst -> dataAllowedSessWrite_u32;
	dataSecurityMask_u32 = adrWmbaConfig_pcst -> dataAllowedSecWrite_u32;

	/* Check if the Write is allowed in the active session*/
	if ((Dcm_DsldGetActiveSessionMask_u32 () & dataSessionMask_u32) != 0x0uL)
	{
		/* Check if the Write is allowed in the active security level*/
		if ((Dcm_DsldGetActiveSecurityMask_u32 () & dataSecurityMask_u32) != 0x0uL)
		{
		    /*MR12 RULE VIOLATION: The is required for implementation*/
			isModeChkRetval_b=TRUE;	/*Initialize to TRUE*/
						if(adrWmbaConfig_pcst->adrUserMemWriteModeRule_pfct!=NULL_PTR)
			{
				/* Call the configured API to check for conditions before writing to the memory location */
				dataModeChkRetval_u8 =(*adrWmbaConfig_pcst->adrUserMemWriteModeRule_pfct)(adrNegRespCode_pu8,Dcm_adrMemoryAddress_u32,Dcm_nrWriteMemoryLength_u32,DCM_SUPPORT_WRITE);
			}
			else
			{
				/* Call the DcmAppl API to check for conditions before writing to the memory location */
				dataModeChkRetval_u8 =DcmAppl_UserMemoryRangeModeRuleService(adrNegRespCode_pu8,Dcm_adrMemoryAddress_u32,Dcm_nrWriteMemoryLength_u32,DCM_SUPPORT_WRITE);
			}
			/* If the mode rule returns TRUE , ignore the NRC value */
			if((dataModeChkRetval_u8!=E_OK)||(*adrNegRespCode_pu8 !=0x00))
			{
				if(*adrNegRespCode_pu8 ==0x00)
				{
					*adrNegRespCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
					dataRetVal_en = DCM_WMBA_SUPPORT_CONDITION_VIOLATED;
				}
				/*MR12 RULE VIOLATION: The is required for implementation*/
				isModeChkRetval_b = FALSE;
			}
#if (DCM_CFG_DSP_MODERULEFORWRITEMEMORY != DCM_CFG_OFF)
			if((*adrNegRespCode_pu8==0x00)&&(NULL_PTR != adrWmbaConfig_pcst->addrWmbaModeRuleChkFnc_pfct))
			{
				isModeChkRetval_b = (*(adrWmbaConfig_pcst->addrWmbaModeRuleChkFnc_pfct))(adrNegRespCode_pu8);
			}
#endif

			/* Check whether the NRC is set by mode rule*/
			/*MR12 RULE VIOLATION: The is required for implementation*/
			if((*adrNegRespCode_pu8 == 0x00u) && (FALSE != isModeChkRetval_b))
			{
				/* The DcmAppl  function to check the memory access permission*/
				stGetMemAccess_u8 = DcmAppl_DcmGetPermissionForMemoryAccess_u8(Dcm_adrMemoryAddress_u32,Dcm_nrWriteMemoryLength_u32,DCM_SUPPORT_WRITE);
				if(stGetMemAccess_u8== E_OK)
				{
					dataRetVal_en = DCM_WMBA_SUPPORT_OK;
				}
				else
				{
					*adrNegRespCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
					dataRetVal_en = DCM_WMBA_SUPPORT_CONDITION_VIOLATED;
				}
			}
		}
		/* If write is not supported in active security level */
		else
		{
			*adrNegRespCode_pu8 = DCM_E_SECURITYACCESSDENIED;
			dataRetVal_en       = DCM_WMBA_SUPPORT_SECURITY_VIOLATED;
		}
	}
	/* If write is not supported in active session */
	else
	{
		*adrNegRespCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
		dataRetVal_en       = DCM_WMBA_SUPPORT_SESSION_VIOLATED;
	}
	return dataRetVal_en;
}

/**
 **************************************************************************************************
 * Dcm_GetIndexOfWmba_u8:
 *
 * Calculate the idxLoop_u8 of an MemoryAddress received from the tester in the Dcm_GetIndexOfWmba_u8
 *
 * \param      	dataMemAddr_u32				:	It is the address from which the tester has requested for write request
 *             	dataMemLength_u32				:	The length of the data to be written from the start of dataMemAddr_u32
 *			   	idxLoop_u8(Out parameter)	:   Index of Dcm_WMBAConfig_cast where the memory address is found.
 * \retval
 *              E_OK						: idxLoop_u8 successfully calculated
 * 				DCM_E_REQUEST_NOT_ACCEPTED	: Memory address was not found.
 * \seealso:
 *
 **************************************************************************************************
 */

static FUNC (Std_ReturnType,DCM_CODE) Dcm_GetIndexOfWmba_u8(VAR   (uint32,AUTOMATIC) dataMemAddr_u32,
									   	   	   	  VAR   (uint32,AUTOMATIC) dataMemLength_u32,
									   	   	   	  P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA) idxLoop_u8)
{

	VAR (uint16,         AUTOMATIC) dataSize_u16;
	VAR (uint16,         AUTOMATIC) idxWmba_u16;
	VAR (Std_ReturnType, AUTOMATIC) dataRetVal_en;
	dataRetVal_en=DCM_E_REQUEST_NOT_ACCEPTED;

	dataSize_u16 = Dcm_WmbacalculateTableSize_u16();

	if(0 != dataMemLength_u32)
	{

	      for(idxWmba_u16 = 0;idxWmba_u16<dataSize_u16;idxWmba_u16++)
	      {
		      if((dataMemAddr_u32 >= Dcm_WMBAConfig_cast[idxWmba_u16].dataWriteMemoryRangeLow_u32) && ((dataMemAddr_u32 + (dataMemLength_u32-1uL))<=(Dcm_WMBAConfig_cast[idxWmba_u16].dataWriteMemoryRangeHigh_u32)))
		      {
			       *idxLoop_u8 = idxWmba_u16;
			       dataRetVal_en = E_OK;
			       break;
		      }
	      }
	}

	return (dataRetVal_en);
}

/**
 **************************************************************************************************
 * Dcm_DcmWriteDataByAddress : Write Data By Address (0x3D) Service
 * WMBA service is used to write the Data using a physical memory address
* 					sent in the request by the tester
 *
 * \param           pMsgContext: Pointer to message structure
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */



FUNC(void,DCM_CODE) Dcm_DcmWriteMemoryByAddress (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{

	VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8; /* Variable to store Negative response code */
	VAR(Std_ReturnType,AUTOMATIC)   dataRetGetIdxWmba_u8;      /* Variable to store the return from Binary Search function */
	VAR (Dcm_WriteMemoryRet_t,  AUTOMATIC) dataWriteReturnVal_en;  				/* variable for storing the memory address dataSize_u16*/
	VAR (Dcm_WmbaSupportRet_t,  AUTOMATIC) dataRetWriteSupport_en;
	VAR (uint8,  AUTOMATIC) idxLoop_u8;

	/*Initialization of Local Variables*/
	dataWriteReturnVal_en = DCM_WRITE_FAILED;
	dataNegResCode_u8 = 0x0;

	/* WMBA State Machine */
	if(Dcm_stDspStateWmba_en == DCM_DSP_WMBA_IDLE)
	{
		/* Check for the minimum request length equal to 0x04 bytes as 1 byte addressAndLengthFormatIdentifier
		and  one byte of memoryAddress, one byte of memorySize and one byte of dataRecord is mandatory in WMBA request */
		if(pMsgContext->reqDataLen >= DCM_DSP_WMBA_MINREQLEN)
		{
			/* Extract the memory address and data record dataSize_u16 information from the request buffer */
			Dcm_nrMemAddrSize_u8 = ((pMsgContext->reqData[0])& (0xFu));
			Dcm_nrMemDataSize_u8 = (uint8)(((pMsgContext->reqData[0])& (0xF0u))>>4u);
			Dcm_stDspStateWmba_en = DCM_DSP_WMBA_VALDATALEN;
		}
		else
		{
			/*Set NRC Request Length incorrect */
			dataNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
		}
	}
	/* WMBA State Machine */
	if(Dcm_stDspStateWmba_en == DCM_DSP_WMBA_VALDATALEN)
	{
		/*address and data dataSize_u16 cannot be 0 bytes and beyond 4 bytes(Implicit requirement as callout to Dcm_WriteMemory has address and data
		 * dataSize_u16 parameter is of type uint32)*/
		if((0!=Dcm_nrMemAddrSize_u8)&&(0!=Dcm_nrMemDataSize_u8)&&(Dcm_nrMemDataSize_u8 <=4)&&(Dcm_nrMemAddrSize_u8<=4))
		{
			/*Calculate the Memory address to write requested by the tester*/
			Dcm_GetMemoryInfo(Dcm_nrMemAddrSize_u8,&(pMsgContext->reqData[1]),&Dcm_adrMemoryAddress_u32);
			/*Calculate the memory dataSize_u16 requested by the tester*/
			Dcm_GetMemoryInfo(Dcm_nrMemDataSize_u8,&(pMsgContext->reqData[Dcm_nrMemAddrSize_u8+1]),&Dcm_nrWriteMemoryLength_u32);

			/*Total Length Check*/
			if(pMsgContext->reqDataLen == (Dcm_nrMemAddrSize_u8 + Dcm_nrMemDataSize_u8 + Dcm_nrWriteMemoryLength_u32 + 1u))
			{
				/* Check if the Memory Address sent from tester is configured in the Server */
				dataRetGetIdxWmba_u8 = Dcm_GetIndexOfWmba_u8(Dcm_adrMemoryAddress_u32,Dcm_nrWriteMemoryLength_u32,&Dcm_idxDspWmba_u16);


				if(E_OK == dataRetGetIdxWmba_u8)
				{
					Dcm_stDspStateWmba_en = DCM_DSP_WMBA_CHECKACCESS;
				}
				else
				{
					/*Set NRC 0x31 addressAndLengthFormat-Identifier is not applicable */
					dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
				}
			}
			else
			{
				/*Set NRC 0x13 TOTAL Length check has failed */
				dataNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
			}
		}
		else
		{
			/*Set NRC 0x31 addressAndLengthFormat-Identifier is not applicable */
			dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
		}
	}

	if(Dcm_stDspStateWmba_en == DCM_DSP_WMBA_CHECKACCESS)
	{
		/*Check for Total length received by the tester*/

		/* Call the function to see if there is a write support at the address requested by tester */
		dataRetWriteSupport_en = Dcm_WmbaSupportOfIndex_u8(Dcm_idxDspWmba_u16,&dataNegResCode_u8);
		/* If the conditions of writing is supported */
		if(dataRetWriteSupport_en == DCM_WMBA_SUPPORT_OK)
		{

			/* Move the state to Write the DID data record */
			Dcm_stDspStateWmba_en = DCM_DSP_WMBA_WRITEDATAREC;

		}
		/*  SESSION_VIOLATED or SECURITY_VIOLATED or CONDITION_VIOLATED */
		else
		{   /* Nothing to do here as NRC will be set by Dcm_WmbaSupportOfIndex_u8 */
		}
	}

	if(Dcm_stDspStateWmba_en == DCM_DSP_WMBA_WRITEDATAREC)
	{
		/*All the conditions met, Place a call out to Dcm_WriteMemory*/

		dataWriteReturnVal_en= DcmAppl_Dcm_WriteMemory(Dcm_stWmbaOpstatus_u8,Dcm_WMBAConfig_cast[Dcm_idxDspWmba_u16].dataMemoryValue_u8,Dcm_adrMemoryAddress_u32,Dcm_nrWriteMemoryLength_u32,
												&(pMsgContext->reqData[Dcm_nrMemDataSize_u8 + Dcm_nrMemAddrSize_u8 + 1]));


		if(DCM_WRITE_OK==dataWriteReturnVal_en)
		{
			Dcm_stWmbaOpstatus_u8=DCM_INITIAL;

		}

		else if(DCM_WRITE_PENDING==dataWriteReturnVal_en)
		{
			Dcm_stWmbaOpstatus_u8=DCM_PENDING;

		}
		else
		{
			/*Write has failed*/
			Dcm_stWmbaOpstatus_u8=DCM_INITIAL;
			dataNegResCode_u8 =	DCM_E_GENERALPROGRAMMINGFAILURE;
		}

	}


	if((DCM_WRITE_OK==dataWriteReturnVal_en)&&(dataNegResCode_u8==0))
	{

		/* Set final response length, in the below statement 1 is added for the Address and Length Format Identifier)*/
		pMsgContext->resDataLen =  Dcm_nrMemDataSize_u8 + Dcm_nrMemAddrSize_u8 + 1;

		/*Copy the response based on the dataSize_u16 of Dcm_nrMemDataSize_u8 and Dcm_nrMemDataSize_u8*/

		for(idxLoop_u8=Dcm_nrMemDataSize_u8 + Dcm_nrMemAddrSize_u8+1;idxLoop_u8!=0;idxLoop_u8--)
		{
			/*Copy the memory address and memory dataSize_u16 in to the buffer from the request buffer to
			 * response buffer using bottom up approach*/
			pMsgContext->resData[idxLoop_u8-1] = pMsgContext->reqData[idxLoop_u8-1];

		}

		/* Finish processing of service */
		Dcm_ProcessingDone(pMsgContext);

		/* Reset the state of WMBA state machine to IDLE */
		Dcm_stDspStateWmba_en  = DCM_DSP_WMBA_IDLE;
		Dcm_stWmbaOpstatus_u8 = DCM_INITIAL;

	}
	/* Check if Negative response is set */
	if(dataNegResCode_u8 != 0)
	{
		/* Call the DCM API to set the negative response */
		Dcm_SetNegResponse(pMsgContext, dataNegResCode_u8);
		/* Reset the state of WMBA state machine to IDLE */
		Dcm_stDspStateWmba_en  = DCM_DSP_WMBA_IDLE;
		/* Finish processing of service */
		Dcm_ProcessingDone(pMsgContext);

	}
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.8.0.0; 6     17.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 5     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 4     19.05.2014 GET1COB
*   CSCRM00653655
* 
* AR40.8.0.0; 3     15.05.2014 CRA4KOR
*   CSCRM00656883
* 
* AR40.8.0.0; 2     15.04.2014 GET1COB
*   CSCRM00656134
* 
* AR40.8.0.0; 1     13.03.2014 GET1COB
*   CSCRM00633091
* 
* AR40.8.0.0; 0     13.02.2014 GET1COB
*   CSCRM00600136
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
