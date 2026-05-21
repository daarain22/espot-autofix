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
 * $Name______:DcmDspUds_GetVIN$
 * $Variant___:AR40.10.0.0$
 * $Revision__:3$
 **********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Uds_Inf.h"

#if((DCM_CFG_VIN_SUPPORTED != DCM_CFG_OFF) && (DCM_CFG_DIDSUPPORT != DCM_CFG_OFF))

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 **********************************************************************************************************************
 * Dcm_GetVin :
 *  This function is called by DOIP for reading the VIN DID.
 *
 * \param           : *Data - pointer to the target buffer(17 bytes) provided by DOIP
 * \return          : Std_ReturnType
 * \retval          : E_OK - if the VIN DID is read successfully
 * 					  E_NOT_OK - if the VIN DID is not read successfully
 * \seealso
 * \usedresources
 **********************************************************************************************************************
 */

FUNC (Std_ReturnType,DCM_CODE) Dcm_GetVin (P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) Data)
{
	VAR (uint32,AUTOMATIC) dataSessionMask_u32;   /* Variable to hold the configured sessions value */
	VAR (uint32,AUTOMATIC) dataSecurityMask_u32;  /* Variable to hold the configured security value */
	P2CONST(Dcm_ExtendedDIDConfig_tst,AUTOMATIC,DCM_INTERN_CONST) adrExtendedConfig_pcst; /* Pointer to extended configuration */
	VAR(Dcm_DIDIndexType_tst,AUTOMATIC) idxVinDidIndexType_st;  		/* structure for DID index */
	VAR(uint16, AUTOMATIC) idxVinDidSignal_u16;						/* Signal index for the VIN DID */
	VAR (Std_ReturnType,   AUTOMATIC) dataCondChkRetVal_u8; /* Return value of Condition check API */
	VAR (Std_ReturnType,   AUTOMATIC) dataModeChkRetval_u8; /*Return value of mode rule check API*/
	VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8; 	/* variable for Negative response value */
	VAR(uint8, AUTOMATIC) dataStatusReturn_u8;							/* variable to hold the return value */
	VAR (boolean,   AUTOMATIC) flgModeRetVal_b; /*Return value of mode rule check API*/
    P2CONST(Dcm_DIDConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrDidConfig;
    P2CONST(Dcm_DataInfoConfig_tst,AUTOMATIC, DCM_INTERN_DATA )ptrSigConfig;
    P2CONST(Dcm_SignalDIDSubStructConfig_tst,AUTOMATIC, DCM_INTERN_DATA ) ptrControlSigConfig;

	/* Initialization of the variables */
	dataNegRespCode_u8=0;
	dataStatusReturn_u8=E_OK;
	idxVinDidSignal_u16=0;
	dataCondChkRetVal_u8 = E_OK;  /* Initialize to E_OK */
	/*MR12 RULE VIOLATION: The is required for implementation*/
	flgModeRetVal_b = TRUE;
	/* Call the API to get the index of the requested VIN DID */
	dataStatusReturn_u8 = Dcm_GetIndexOfDID(DCM_CFG_VIN_DID,&idxVinDidIndexType_st);
	ptrDidConfig = &Dcm_DIDConfig[idxVinDidIndexType_st.idxIndex_u16];
	ptrSigConfig  = &Dcm_DspDataInfo_st[ptrDidConfig->adrDidSignalConfig_pcst[idxVinDidSignal_u16].idxDcmDspDatainfo_u16];
	ptrControlSigConfig = &Dcm_DspDid_ControlInfo_st[ptrSigConfig->idxDcmDspControlInfo_u16];
#if(DCM_CFG_DSP_NUMISDIDAVAIL>0)
	/* Check if the DID is supported in current variant */
	/*MR12 RULE VIOLATION: The is required for implementation*/
	if((idxVinDidIndexType_st.dataRange_b ==FALSE) && (*Dcm_DIDIsAvail[ptrDidConfig->idxDIDSupportedFnc_u16] != NULL_PTR))
	{
		if((*(IsDIDAvailFnc_pf)(Dcm_DIDIsAvail[ptrDidConfig->idxDIDSupportedFnc_u16]))(DCM_CFG_VIN_DID)!=E_OK)
		{
			dataStatusReturn_u8 = E_NOT_OK;
		}
	}
#endif
	/* If the return value is E_OK */
	if(dataStatusReturn_u8 == E_OK)
	{

		adrExtendedConfig_pcst = ptrDidConfig->adrExtendedConfig_pcst;
		/* initialize the session and security masks */
		dataSessionMask_u32  = 0x0;
		dataSecurityMask_u32 = 0x0;

#if (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
		/* Copy the session and security levels for read configured */
		dataSessionMask_u32  = adrExtendedConfig_pcst->dataAllowedSessRead_u32;
		dataSecurityMask_u32 = adrExtendedConfig_pcst->dataAllowedSecRead_u32;
#endif


		/* Session check */
		/* Check if the DID is allowed to be read/written in the active session and in current active configuration set*/
		if ((Dcm_DsldGetActiveSessionMask_u32 () & dataSessionMask_u32) != 0x0uL)
		{
			/*  Security level check */
			if ((Dcm_DsldGetActiveSecurityMask_u32 () & dataSecurityMask_u32) != 0x0uL)
			{
			    /* MR12 RULE VIOLATION: Required for implentation */
			    /*MR12 RULE VIOLATION: The is required for implementation*/
				dataModeChkRetval_u8= (uint8)TRUE;	/*Initialize to TRUE*/

#if (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
				/* Call the Dcm Appl API in case to check for the VIN DID Read permissions */
				dataModeChkRetval_u8 = DcmAppl_UserDIDModeRuleService(&dataNegRespCode_u8,DCM_CFG_VIN_DID,DCM_SUPPORT_READ);
				/* Ignore the NRC if set in case the DcmAppl API returns TRUE */
				if((dataModeChkRetval_u8!=E_OK) || (dataNegRespCode_u8 !=0x00))
				{
					/*MR12 RULE VIOLATION: The is required for implementation*/
					flgModeRetVal_b =FALSE;
				}
#if(DCM_CFG_DSP_MODERULEFORDIDREAD !=DCM_CFG_OFF)
				/*MR12 RULE VIOLATION: The is required for implementation*/
				if((flgModeRetVal_b!=FALSE) && (NULL_PTR != adrExtendedConfig_pcst->adrRdbiModeRuleChkFnc_pfct))
				{
					/* Mode Rule Check */
					flgModeRetVal_b = (*(adrExtendedConfig_pcst->adrRdbiModeRuleChkFnc_pfct))(&dataNegRespCode_u8);
				}
#endif
				/*MR12 RULE VIOLATION: The is required for implementation*/
				if(FALSE != flgModeRetVal_b)
				{
					/* Loop through each signal of the DID and check for ConditionRead support */
					for(idxVinDidSignal_u16=0;((idxVinDidSignal_u16<ptrDidConfig->nrSig_u16)&&(dataNegRespCode_u8==0x0)&&(dataCondChkRetVal_u8==E_OK));idxVinDidSignal_u16++)
					{
					    ptrSigConfig  = &Dcm_DspDataInfo_st[ptrDidConfig->adrDidSignalConfig_pcst[idxVinDidSignal_u16].idxDcmDspDatainfo_u16];
					    ptrControlSigConfig = &Dcm_DspDid_ControlInfo_st[ptrSigConfig->idxDcmDspControlInfo_u16];
					    /* Check if the read function for the DID signal is available*/
						if((ptrSigConfig->adrReadFnc_cpv)!= NULL_PTR)
						{
							/* If the ConditionCheckRead function is configured */
							if(ptrControlSigConfig->adrCondChkRdFnc_cpv!= NULL_PTR)
							{
								/* Call function to check if conditions are fulfilled to read the DID */
								/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
									dataCondChkRetVal_u8 = (*(CondChkReadFunc1_pfct)(ptrControlSigConfig->adrCondChkRdFnc_cpv))(&dataNegRespCode_u8);
							}
						}
						else
						{
							/* If the read function for the requested DID is not configured */
							dataCondChkRetVal_u8 = E_NOT_OK;
						}
					}
				}
				else
				{
					/* ModeRuleCheck failed */
					dataStatusReturn_u8 = E_NOT_OK;
				}
#endif
			}
			else
			{
				/* Reading the VIN DID is not supported in the active security level */
				dataStatusReturn_u8 = E_NOT_OK;
			}
		}
		else
		{
			/* Reading the VIN DID is not supported in the active session */
			dataStatusReturn_u8 = E_NOT_OK;
		}
		if((dataStatusReturn_u8==E_OK)&& (dataCondChkRetVal_u8==E_OK) &&(dataNegRespCode_u8==0))
		{
		/* If the Conditions for reading the the VIN DID are correct and NRC is zero */
			/* Call the Dcm_GetDIDData() API to read the VIN DID */
			dataStatusReturn_u8=Dcm_GetDIDData(&idxVinDidIndexType_st,Data);
			idxVinDidIndexType_st.nrNumofSignalsRead_u16=0x0;	 /*Reset the number of signals read variable to zero for E_OK and E_NOT_OK case*/
			idxVinDidIndexType_st.dataSignalLengthInfo_u32=0x0; /*Reset the number of signals length information to zero*/
			if(dataStatusReturn_u8 !=E_OK)
			{
				/* The DID was not read successfully */
				dataStatusReturn_u8= E_NOT_OK;
			}
		}
		else
		{
			/* If the condition check read is not through or NRC is set */
			dataStatusReturn_u8= E_NOT_OK;
		}
	}
	else
	{
		dataStatusReturn_u8= E_NOT_OK;
	}

	return dataStatusReturn_u8;
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif  /* ((DCM_CFG_VIN_SUPPORTED != DCM_CFG_OFF) && (DCM_CFG_DIDSUPPORT != DCM_CFG_OFF)) */

/* FC_VariationPoint_START */
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 3     14.07.2015 WUG3ABT
 *   Checkout by wug3abt
 * 
 * AR40.10.0.0; 2     14.05.2015 CRA4KOR
 *   CSCRM00836371
 * 
 * AR40.10.0.0; 1     17.02.2015 PJR4KOR
 *   CSCRM00649704
 * 
 * AR40.10.0.0; 0     13.02.2015 GET1COB
 *   CSCRM00747026
 * 
 * AR40.8.0.0; 3     12.08.2014 PJR4KOR
 *   CSCRM00706773
 * 
 * AR40.8.0.0; 2     15.04.2014 GET1COB
 *   CSCRM00656134
 * 
 * AR40.8.0.0; 1     08.04.2014 GET1COB
 *   CSCRM00620659
 * 
 * AR40.8.0.0; 0     13.02.2014 GET1COB
 *   CSCRM00600136
 * 
 * AR40.7.0.0; 2     21.11.2013 GIN9COB
 *   CSCRM00598921
 * 
 * AR40.7.0.0; 1     14.11.2013 GIN9COB
 *   CSCRM00586062
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
