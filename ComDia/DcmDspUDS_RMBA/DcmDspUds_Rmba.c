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
* $Name______:DcmDspUds_Rmba$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Rmba_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)

#include "DcmDspUds_Rmba_Priv.h"

/* Global varibale declaration */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DspRmbaStates_ten,DCM_VAR) Dcm_stDspStateRmba_en;   /* RMBA state */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint32,            DCM_VAR) Dcm_dataMemoryAddress_u32; /*Variable to store the memory address requested by the tester*/
static VAR(uint32,            DCM_VAR) Dcm_nrReadMemoryLength_u32; /*Variable to store the memory length requested by the tester*/
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint16,            DCM_VAR) Dcm_idxDspRmba_u16; /* Variable to store the index of the Memory address in Dcm_RMBAConfig_cast table */
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_OpStatusType,  DCM_VAR) Dcm_stRmbaOpstatus_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint8,  DCM_VAR) Dcm_dataMemdatasize_u8;  				/* variable for storing the data record size*/
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint8,  DCM_VAR) Dcm_dataMemaddrsize_u8;  				/* variable for storing the memory address size*/
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static FUNC (Dcm_RmbaSupportRet_t,DCM_CODE) Dcm_RmbaSupportOfIndex_u8 (VAR (uint16,AUTOMATIC) idxIndex_u16,
                                        				 	 P2VAR (Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) adrNegRespCode_pu8);
static FUNC (Std_ReturnType,DCM_CODE) Dcm_GetIndexOfRmba_u8(VAR   (uint32,AUTOMATIC) dataMemAddr_u32,
									   	   	   	  VAR   (uint32,AUTOMATIC) nrMemLength_u32,
									   	   	   	  P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA) idxIndex_u16);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_RMBAIni : Initialisation function for Read Memory By Address (0x23) Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_RMBAIni (void)
{

	if(DCM_PENDING == Dcm_stRmbaOpstatus_u8 )
	{
		(void)(DcmAppl_Dcm_ReadMemory(DCM_CANCEL,Dcm_RMBAConfig_cast[Dcm_idxDspRmba_u16].dataMemoryValue_u8,Dcm_dataMemoryAddress_u32,Dcm_nrReadMemoryLength_u32,
								NULL_PTR));
	}


	/* Initialize the state of Rmba to IDLE */
	Dcm_stDspStateRmba_en = DCM_DSP_RMBA_IDLE;

	/* Reset the OpStatus */
	Dcm_stRmbaOpstatus_u8 = DCM_INITIAL;

}

/**
 **************************************************************************************************
 * Dcm_RmbaSupportOfIndex_u8:
 *
 * Calculate if the Address Range at position idxIndex_u16 in the Dcm_RMBAConfig_cast is supported at this point in time or not.
 *
 * \param     idxIndex_u16: 			idxIndex_u16 in Dcm_RMBAConfig_cast
 *            adrNegRespCode_pu8: 		Pointer to a Byte in which to store a negative Response code in case of detection of
 * 		                        an error in the request.
 *
 * \retval
 * DCM_RMBA_SUPPORT_OK,                		Range of Address is supported
 * DCM_RMBA_SUPPORT_SESSION_VIOLATED,  		Range of Address is not supported in the current session; negative response code is set to adrNegRespCode_pu8
 * DCM_RMBA_SUPPORT_SECURITY_VIOLATED, 		Range of Address is not supported in the current security level; negative response code is set to adrNegRespCode_pu8
 *
 **************************************************************************************************
 */

static FUNC (Dcm_RmbaSupportRet_t,DCM_CODE) Dcm_RmbaSupportOfIndex_u8 (VAR (uint16,AUTOMATIC) idxIndex_u16,
                                        				 	 P2VAR (Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) adrNegRespCode_pu8)
{

	VAR (uint32,AUTOMATIC) 								dataSessionMask_u32;   				/* Variable to hold the configured sessions value */
	VAR (uint32,AUTOMATIC) 								dataSecurityMask_u32;  				/* Variable to hold the configured security value */
	P2CONST(Dcm_RMBAConfig_tst,AUTOMATIC,DCM_INTERN_CONST)adrRmbaConfig_pcst;						/* Pointer to RMBA configuration */
	VAR (Dcm_RmbaSupportRet_t, AUTOMATIC) 				dataRetVal_en; 						/* return value of this function */
	VAR (Std_ReturnType,   AUTOMATIC) 					dataModeChkRetval_u8; 				/*Return value of mode rule check API*/
	VAR(boolean,AUTOMATIC)						isModeChkRetval_b;	  /*Return value of mode rule check API*/
	VAR (Std_ReturnType,   AUTOMATIC) stGetMemAccess_u8; /* Return value of Memory access check API */

	/* Initialize local variables */
	dataRetVal_en = DCM_RMBA_SUPPORT_OK;
    *adrNegRespCode_pu8     = 0x00;
	adrRmbaConfig_pcst = &Dcm_RMBAConfig_cast[idxIndex_u16];

	/*Copy the session and security level of RMBA configured*/
	dataSessionMask_u32 = adrRmbaConfig_pcst -> dataAllowedSessRead_u32;
	dataSecurityMask_u32 = adrRmbaConfig_pcst -> dataAllowedSecRead_u32;

	/* Check if the Read is allowed in the active session*/
	if ((Dcm_DsldGetActiveSessionMask_u32 () & dataSessionMask_u32) != 0x0uL)
	{
		/* Check if the Read is allowed in the active security level*/
		if ((Dcm_DsldGetActiveSecurityMask_u32 () & dataSecurityMask_u32) != 0x0uL)
		{
		    /*MR12 RULE VIOLATION: The is required for implementation*/
			isModeChkRetval_b=TRUE;	/*Initialize to TRUE*/
			if(adrRmbaConfig_pcst->adrUserMemReadModeRule_pfct!=NULL_PTR)
			{
				/* Call the configured API to check for conditions before writing to the memory location */
				dataModeChkRetval_u8 =(*adrRmbaConfig_pcst->adrUserMemReadModeRule_pfct)(adrNegRespCode_pu8,Dcm_dataMemoryAddress_u32,Dcm_nrReadMemoryLength_u32,DCM_SUPPORT_READ);
			}
			else
			{
				/* Call the DcmAppl API to check for conditions before reading from the memory location */
				dataModeChkRetval_u8 = DcmAppl_UserMemoryRangeModeRuleService(adrNegRespCode_pu8,Dcm_dataMemoryAddress_u32,Dcm_nrReadMemoryLength_u32,DCM_SUPPORT_READ);
			}
			/* If the mode rule returns TRUE , ignore the NRC value */
			if((dataModeChkRetval_u8!=E_OK)||(*adrNegRespCode_pu8 !=0x00))
			{
				if(*adrNegRespCode_pu8 ==0x00)
				{
					*adrNegRespCode_pu8 = DCM_E_CONDITIONSNOTCORRECT;
					dataRetVal_en = DCM_RMBA_SUPPORT_CONDITION_VIOLATED;
				}
				/*MR12 RULE VIOLATION: The is required for implementation*/
				isModeChkRetval_b = FALSE;
			}

#if (DCM_CFG_DSP_MODERULEFORREADMEMORY != DCM_CFG_OFF)
			if((*adrNegRespCode_pu8==0x00) && (NULL_PTR != adrRmbaConfig_pcst->addrRmbaModeRuleChkFnc_pfct))
			{
				isModeChkRetval_b = (*(adrRmbaConfig_pcst->addrRmbaModeRuleChkFnc_pfct))(adrNegRespCode_pu8);
			}
#endif

			/* Check if NRC is set by Mode Rule check API */
			/*MR12 RULE VIOLATION: The is required for implementation*/
			if ((*adrNegRespCode_pu8 == 0x00u) && (FALSE != isModeChkRetval_b))
			{
				/* The DcmAppl function to check the memory access permission*/
				stGetMemAccess_u8 = DcmAppl_DcmGetPermissionForMemoryAccess_u8(Dcm_dataMemoryAddress_u32,Dcm_nrReadMemoryLength_u32,DCM_SUPPORT_READ);
				if(stGetMemAccess_u8== E_OK)
				{
					dataRetVal_en = DCM_RMBA_SUPPORT_OK;
				}
				else
				{
					*adrNegRespCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
					dataRetVal_en = DCM_RMBA_SUPPORT_CONDITION_VIOLATED;
				}
			}
		}
		/* If Read is not supported in active security level */
		else
		{
			*adrNegRespCode_pu8 = DCM_E_SECURITYACCESSDENIED;
			dataRetVal_en       = DCM_RMBA_SUPPORT_SECURITY_VIOLATED;
		}
	}
	/* If Read is not supported in active session */
	else
	{
		*adrNegRespCode_pu8 = DCM_E_REQUESTOUTOFRANGE;
		dataRetVal_en       = DCM_RMBA_SUPPORT_SESSION_VIOLATED;
	}
	return dataRetVal_en;
}

/**
 ****************************************************************************************************************
 * Dcm_GetIndexOfRmba_u8:
 *
 * Calculate the idxIndex_u16 of an MemoryAddress received from the tester in the Dcm_GetIndexOfRmba_u8
 *
 * \param      	dataMemAddr_u32				:	It is the address from which the tester has requested for read request
 *             	nrMemLength_u32				:	The length of the data to be read from the start of dataMemAddr_u32
 *			   	idxIndex_u16(Out parameter)	:   Index of Dcm_RMBAConfig_cast within which the range of memory address falls.
 * \retval
 *              E_OK						: idxIndex_u16 successfully calculated
 * 				DCM_E_REQUEST_NOT_ACCEPTED	: Memory address was not found.
 * \seealso:
 *
 ****************************************************************************************************************
 */

static FUNC (Std_ReturnType,DCM_CODE) Dcm_GetIndexOfRmba_u8(VAR   (uint32,AUTOMATIC) dataMemAddr_u32,
									   	   	   	  VAR   (uint32,AUTOMATIC) nrMemLength_u32,
									   	   	   	  P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA) idxIndex_u16)
{

	VAR (uint16,         AUTOMATIC) dataSize_u16;
	VAR (uint16,         AUTOMATIC) idxLoop_u16;
	VAR (Std_ReturnType, AUTOMATIC) dataRetVal_en;
	dataRetVal_en=DCM_E_REQUEST_NOT_ACCEPTED;

	dataSize_u16 = Dcm_RmbacalculateTableSize_u16();

	if(0 != nrMemLength_u32)
	{
	     for(idxLoop_u16 = 0;idxLoop_u16<dataSize_u16;idxLoop_u16++)
	    {
		     if((dataMemAddr_u32 >= Dcm_RMBAConfig_cast[idxLoop_u16].dataReadMemoryRangeLow_u32) && ((dataMemAddr_u32 + (nrMemLength_u32-1u))<=(Dcm_RMBAConfig_cast[idxLoop_u16].dataReadMemoryRangeHigh_u32)))
		     {
			     *idxIndex_u16 = idxLoop_u16;
			     dataRetVal_en = E_OK;
			     break;
		     }
	    }
	}
	 return (dataRetVal_en);
}

/**
 **************************************************************************************************
 * Dcm_DcmReadMemoryByAddress : Read Memory By Address (0x23) Service
 * RMBA service is used to read the Data using a physical memory address
* 					sent in the request by the tester
 *
 * \param           pMsgContext: Pointer to message structure
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */



FUNC(void,DCM_CODE) Dcm_DcmReadMemoryByAddress (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{

	VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8; /* Variable to store Negative response code */
	VAR(Std_ReturnType,				 AUTOMATIC) dataRetGetIdxRMBA_u8;      	   /* Variable to store the return from Binary Search function */
	VAR (Dcm_ReadMemoryRet_t,  		 AUTOMATIC)	dataReadReturnVal_en;       /* variable for storing the memory address size*/
	VAR (Dcm_RmbaSupportRet_t,  	 AUTOMATIC) dataRetReadSupport_en;

	/*Initialization of Local Variables*/
	dataReadReturnVal_en = DCM_READ_FAILED;
	dataNegResCode_u8=0x0;

	/* Rmba State Machine */
	if(Dcm_stDspStateRmba_en == DCM_DSP_RMBA_IDLE)
	{
		/* Check for the minimum request length equal to 0x03 bytes as 1 byte addressAndLengthFormatIdentifier
		and  one byte of memoryAddress, one byte of memorySize is mandatory in RMBA request */
		if(pMsgContext->reqDataLen >= DCM_DSP_RMBA_MINREQLEN)
		{
			/* Extract the memory address and data record size information from the request buffer */
			Dcm_dataMemaddrsize_u8 = ((pMsgContext->reqData[0])& (0xFu));
			Dcm_dataMemdatasize_u8 = (uint8)(((pMsgContext->reqData[0])& (0xF0u))>>4u);
			Dcm_stDspStateRmba_en = DCM_DSP_RMBA_VALDATALEN;
		}
		else
		{
			/*Set NRC Request Length incorrect */
			dataNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
		}
	}
	/* Rmba State Machine */
	if(Dcm_stDspStateRmba_en == DCM_DSP_RMBA_VALDATALEN)
	{
		/*address and data size cannot be 0 bytes and beyond 4 bytes(Implicit requirement as call of Dcm_ReadMemory for address and data
		 * size parameter is of type uint32)*/
		if((0!=Dcm_dataMemaddrsize_u8)&&(0!=Dcm_dataMemdatasize_u8)&&((Dcm_dataMemdatasize_u8 <=4)&&(Dcm_dataMemaddrsize_u8<=4)))
		{
			/*Total Length Check, 1 added is for the address length field format identifier field*/
			if(pMsgContext->reqDataLen == (Dcm_dataMemaddrsize_u8 + Dcm_dataMemdatasize_u8 + 1u))
			{
				/*Calculate the Memory address to write requested by the tester*/
				Dcm_GetMemoryInfo(Dcm_dataMemaddrsize_u8,&(pMsgContext->reqData[1]),&Dcm_dataMemoryAddress_u32);
				/*Calculate the memory size requested by the tester*/
				Dcm_GetMemoryInfo(Dcm_dataMemdatasize_u8,&(pMsgContext->reqData[Dcm_dataMemaddrsize_u8+1]),&Dcm_nrReadMemoryLength_u32);

			    /* Check if the Memory Address sent from tester is configured in the Server */
			    dataRetGetIdxRMBA_u8 = Dcm_GetIndexOfRmba_u8(Dcm_dataMemoryAddress_u32,Dcm_nrReadMemoryLength_u32,&Dcm_idxDspRmba_u16);


			    if(E_OK == dataRetGetIdxRMBA_u8)
			    {
			    	Dcm_stDspStateRmba_en = DCM_DSP_RMBA_CHECKACCESS;
			    }
			    else
			    {
				      /*Set NRC 0x31 Memory address is not configured or it is outside the boundaries of lower and upper limits */
				      dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
			    }
			}
			else
			{
			    /*Set NRC 0x31 Total Length check has failed */
			    dataNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
			}

		}
		else
		{
			/*Set NRC 0x31 addressAndLengthFormat-Identifier is not applicable */
			dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
		}
	}

	if(Dcm_stDspStateRmba_en == DCM_DSP_RMBA_CHECKACCESS)
	{

		/* Call the function to see if there is a Read support @ the address requested by tester */
		dataRetReadSupport_en = Dcm_RmbaSupportOfIndex_u8(Dcm_idxDspRmba_u16,&dataNegResCode_u8);

		/* If the conditions of writing is supported */
		if(dataRetReadSupport_en == DCM_RMBA_SUPPORT_OK)
		{

		    if (Dcm_nrReadMemoryLength_u32 <= pMsgContext->resMaxDataLen)
	        {
		      	/* Move the state to Read data record */
			    Dcm_stDspStateRmba_en = DCM_DSP_RMBA_READDATAREC;
		    }
			else
	        {
	        	/*Set the negative response indicating buffer length not sufficient*/
	        	dataNegResCode_u8 = DCM_E_RESPONSE_TOO_LONG;
	        }
		}
		/*  SESSION_VIOLATED or SECURITY_VIOLATED or MODE RULE CONDITION_VIOLATED */
		else
		{   /* Nothing to do here as NRC will be set by Dcm_RmbaSupportOfIndex_u8 */

		}
	}

	if(Dcm_stDspStateRmba_en == DCM_DSP_RMBA_READDATAREC)
	{
		/*All the conditions met, Place a call out to Dcm_ReadMemory*/

		dataReadReturnVal_en = DcmAppl_Dcm_ReadMemory (Dcm_stRmbaOpstatus_u8,Dcm_RMBAConfig_cast[Dcm_idxDspRmba_u16].dataMemoryValue_u8,
				Dcm_dataMemoryAddress_u32,Dcm_nrReadMemoryLength_u32,pMsgContext->resData);


		if(DCM_READ_OK == dataReadReturnVal_en)
		{
			Dcm_stRmbaOpstatus_u8=DCM_INITIAL;
		}
		else if(DCM_READ_PENDING==dataReadReturnVal_en)
		{
			Dcm_stRmbaOpstatus_u8=DCM_PENDING;
		}
		else
		{
			/*Read has failed*/
			dataNegResCode_u8 =	DCM_E_GENERALREJECT;
			Dcm_stRmbaOpstatus_u8=DCM_INITIAL;
		}

	}


	if((DCM_READ_OK==dataReadReturnVal_en)&&(dataNegResCode_u8==0))
	{
		/*Response is already filled by the application*/
		/* Set final response length */
        pMsgContext->resDataLen =  Dcm_nrReadMemoryLength_u32;
		/* Finish processing of service */
		Dcm_ProcessingDone(pMsgContext);
		/* Reset the state of WMBA state machine to IDLE */
		Dcm_stDspStateRmba_en  = DCM_DSP_RMBA_IDLE;
		Dcm_stRmbaOpstatus_u8 	 = DCM_INITIAL;
	}
	/* Check if Negative response is set */
	if(dataNegResCode_u8 != 0)
	{
		/* Call the DCM API to set the negative response */
		Dcm_SetNegResponse(pMsgContext, dataNegResCode_u8);
		/* Reset the state of WMBA state machine to IDLE */
		Dcm_stDspStateRmba_en  = DCM_DSP_RMBA_IDLE;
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
* AR40.8.0.0; 8     17.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 7     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 6     19.05.2014 GET1COB
*   CSCRM00653655
* 
* AR40.8.0.0; 5     15.05.2014 CRA4KOR
*   CSCRM00656883
* 
* AR40.8.0.0; 4     15.04.2014 GET1COB
*   CSCRM00656134
* 
* AR40.8.0.0; 3     13.03.2014 GET1COB
*   CSCRM00633091
* 
* AR40.8.0.0; 2     13.02.2014 GET1COB
*   CSCRM00600136
* 
* AR40.8.0.0; 1     16.01.2014 JKA1COB
*   CSCRM00579785
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
