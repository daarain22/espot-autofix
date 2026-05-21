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
* $Class_____:C$
* $Name______:Com_SendSignal$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"


/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_SendSignal
 Syntax           : uint8 Com_SendSignal(Com_SignalIdType SignalId, const void*   SignalDataPtr)
 Description      : Service updates the signal object identified by SignalId with the signal
                    referenced by the SignalDataPtr parameter.
 Parameter        : SignalId -> Id of the signal.
                  : SignalDataPtr -> The pointer to the address where the application data is available.
 Return value     : E_OK/COM_SERVICE_NOT_AVAILABLE
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8, COM_CODE) Com_SendSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId, P2CONST(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr)
{
    Com_TxIpduConstPtrType TxIPduConstPtr;
    Com_TxIpduRamPtrType TxIpduRamPtr;    /* Local pointer to hold the Tx ipdu status information */
    Com_TxSigConstPtrType TxSigConstPtr;
    VAR(uint32, AUTOMATIC) TxNewVal;
    VAR(uint16_least, AUTOMATIC) IpduId_ui;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(uint8, AUTOMATIC) Status;  /* Return status */
    VAR(uint8, AUTOMATIC) Type;
    VAR(boolean, AUTOMATIC) TransProp_bool;
    VAR( boolean, AUTOMATIC) TransmitIPdu;
    VAR(PduLengthType, AUTOMATIC) ByteNo_u8;
#ifdef COM_TxFilters
    /* To check if the current signal update has changed the TMS of the IPDU */
    VAR(boolean, AUTOMATIC) TMSChangeIndication;
#endif /* #ifdef COM_TxFilters */


    TxNewVal = (uint32)0; /*To remove compiler warning "might be used uninitialized in this function*/
#ifdef COM_TxFilters
    TMSChangeIndication = COM_FALSE;
#endif/* #ifdef COM_TxFilters */

    /* Start: Det */

    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_SendSignal, COM_E_UNINIT)

    COM_REPORT_ERROR1((SignalId >= COM_NUM_TX_SIGNALS), COMServiceId_SendSignal, COM_E_PARAM)

    COM_REPORT_ERROR1((SignalDataPtr == NULL_PTR), COMServiceId_SendSignal, COM_E_PARAM_POINTER)

    /* End: Det */

    Status = E_OK;
    TransmitIPdu = COM_FALSE;
    TransProp_bool = COM_FALSE;
    TxSigConstPtr = &Com_TxSig[SignalId];
    ConstByteValue_u8 = TxSigConstPtr->General;

    /* The signal type of the signal is obtained by the macro Com_GetValue(GEN,_TYPE,ConstByteValue_u8)
     * The value of ConstByteValue_u8 must be loaded with TxSigConstPtr->General */
    /*     Type = TxSigConstPtr->General.Type; */
    Type = Com_GetValue(GEN,_TYPE,ConstByteValue_u8);
    IpduId_ui = TxSigConstPtr->IpduRef;
    TxIPduConstPtr = &Com_TxIpdu[IpduId_ui];
    TxIpduRamPtr = &Com_TxIpduRam_s[IpduId_ui];

    /* Check whether the large data pdu flag has been reset */
    if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET)
    {

    /* Find the ByteNo_u8 of the IPDU buffer */

	SchM_Enter_Com_TxIpduProtArea(SENDSIGNAL);
    #ifdef COM_TxSigUpdateBit
	/*As per COM334: the signal has to be updated in Internal buffer even if IPDU Group is STOPPED*/
	/* Update bit if this bit is configured */
	/* if(TxSigConstPtr->General.UpdBitConf != COM_FALSE) */
	if(Com_GetValue(GEN,_UPDBITCONF,TxSigConstPtr->General) != COM_FALSE)
	{
        /* Find the ByteNo_u8 of the IPDU buffer */
        ByteNo_u8 = (PduLengthType)(TxSigConstPtr->Update_Bit_Pos>>3);
		/* This macro sets the update bit value at the Update bit position */
		Com_SetUpdateBitValue(TxIPduConstPtr,TxSigConstPtr->Update_Bit_Pos,ByteNo_u8)
	}
    #endif

	if(Type != (uint8)COM_UINT8_N)
	{
		switch(Type)
		{
		case COM_SINT8:
		case COM_UINT8:
			/* Update the Src_Buf with the data i.e typecast the data to uint8*/
			TxNewVal = (uint32)(*(P2CONST(uint8,AUTOMATIC,COM_APPL_DATA))SignalDataPtr);
			break;
		case COM_SINT16:
		case COM_UINT16:
			/* Update the Src_Buf with the data i.e typecast the data to uint16*/
			TxNewVal = (uint32)(*(P2CONST(uint16,AUTOMATIC,COM_APPL_DATA))SignalDataPtr);
			break;

		case COM_BOOLEAN:
			/* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
			TxNewVal = (uint32)(*(P2CONST(boolean,AUTOMATIC,COM_APPL_DATA))SignalDataPtr);
			break;

		case COM_SINT32:
		case COM_UINT32:
			/* Update the Src_Buf with the data i.e typecast the data to the uint32 variable*/
			TxNewVal = *(P2CONST(uint32, AUTOMATIC, COM_APPL_DATA))SignalDataPtr;
			break;
			/* FC_VariationPoint_START */
    #ifdef COM_FLOAT32SUPP
		case COM_FLOAT32:
			/* Convert the float value into 32 bit stream and then pack the value */
			rba_BswSrv_MemCopy(&TxNewVal,(const float32 *)SignalDataPtr,4);
			break;
    #endif /* #ifdef COM_FLOAT32SUPP */
			/* FC_VariationPoint_END */
		default:
			break;

		}
		/* The signal Endianess is obtained by this macro Com_GetValue(GEN,_ENDIANESS,ConstByteValue_u8)
		 * The value of ConstByteValue_u8 must be loaded with TxSigConstPtr->General */
		ConstByteValue_u8 = TxSigConstPtr->General;
		/* FC_VariationPoint_START */
    #ifdef COM_TXSIG_FLOAT64SUPP
		if(Type == COM_FLOAT64)
		{
			float64 TxNewVal_f64;
			TxNewVal_f64 = *(P2CONST(float64, AUTOMATIC, COM_APPL_DATA))SignalDataPtr;
			/* Convert the float value into 32 bit stream and then pack the value */
/*			Com_PackFloatSignal(TxSigConstPtr->General.Endianess,TxSigConstPtr->Bit_Pos,
					TxNewVal_f64, TxIPduConstPtr->BuffPtr); */
			Com_PackFloatSignal(Com_GetValue(GEN,_ENDIANESS,ConstByteValue_u8),TxSigConstPtr->Bit_Pos,
					TxNewVal_f64, TxIPduConstPtr->BuffPtr);
		}
		else
    #endif /* #ifdef COM_TXSIG_FLOAT64SUPP */
    /* FC_VariationPoint_END */
		{
/* 			Com_PackSignal(TxSigConstPtr->General.Endianess,
					TxSigConstPtr->Bit_Pos, TxSigConstPtr->BitSize,
					TxNewVal,TxIPduConstPtr->BuffPtr); */
			Com_PackSignal(Com_GetValue(GEN,_ENDIANESS,ConstByteValue_u8),
					TxSigConstPtr->Bit_Pos, TxSigConstPtr->BitSize,
					TxNewVal,TxIPduConstPtr->BuffPtr);
		}

	}
	else
	{
        /* Find the ByteNo_u8 of the IPDU buffer */
        ByteNo_u8 = (PduLengthType)(TxSigConstPtr->Bit_Pos>>3);
		/* The locks inside the function Com_ByteCopy() are removed.
		 * Hence locks are used here
		 */
		Com_ByteCopy((TxIPduConstPtr->BuffPtr + ByteNo_u8),(const uint8*)SignalDataPtr,(uint32)TxSigConstPtr->BitSize);
	}
	SchM_Exit_Com_TxIpduProtArea(SENDSIGNAL);

	/* To get the signal Transfer property,The value of ConstByteValue_u8 must be loaded with
	 * TxSigConstPtr->txSignalFields. */
	ConstByteValue_u8 = TxSigConstPtr->txSignalFields;
	/*if (TxSigConstPtr->txSignalFields.TransProp == (uint8)COM_TRIGGERED)*/
	if (Com_GetValue(TXSIG,_TP,ConstByteValue_u8) == (uint8)COM_TRIGGERED)
	{
		TransProp_bool = COM_TRUE;
	}
    #ifdef COM_SigTriggeredOnChange
	/* 	else if((TxSigConstPtr->txSignalFields.TransProp == (uint8)COM_TRIGGERED_ON_CHANGE)&&
			(Com_OldValTrigOnChng[TxSigConstPtr->OldValue_Index] != TxNewVal)) */
	else if((Com_GetValue(TXSIG,_TP,ConstByteValue_u8) == (uint8)COM_TRIGGERED_ON_CHANGE)&&
			(Com_OldValTrigOnChng[TxSigConstPtr->OldValue_Index] != TxNewVal))
	{
		TransProp_bool = COM_TRUE;
		Com_OldValTrigOnChng[TxSigConstPtr->OldValue_Index] = TxNewVal;

	}
    #endif
	else
	{
		/* Do Nothing */
	}

	/* Check if the Ipdu group containig this signal is started */
	if(COM_CheckTxIPduStatus(IpduId_ui))
	{
		/*Now check for the TMS*/
		/* Depending on the compiler switch combination, one of the BLOCK will be selected
		 * BLOCK - 1:
		 * This block is selected when Tx Filters are enabled.
		 * Tx Filters are enabled and hence based on the IPDU condition, TMS will be calculated.
		 * Based on TMS evaluation,signal trigger properties & latest IPDU TX mode , IPDU will be transmitted.
		 * If filter passes, then  TMSCalclation would have been initialised with COM_TMS_ALWAYSTRUE.
		 * BLOCK - 2:
		 * This block is selected if COM_TxFilters is disabled.
		 * In this block TMS calculation is not required as TMS is always TRUE.
		 */
		/* BLOCK-1 */
    #if (defined(COM_TxFilters))
		/* Evaluate TMS only if IPDU doesnt have a fixed TM during configuration time and the signal contributes
               to TMS calculation */
		/* 	if(TxSigConstPtr->txSignalFields.FilterAlgorithm != (uint8)COM_NOTCONFIGURED) */
		if(Com_GetValue(TXSIG,_FILTRALG,ConstByteValue_u8) != (uint8)COM_NOTCONFIGURED)
		{
			/* Com_SigTxChangeMode() returns COM_TRUE, if TMS changes */
			TMSChangeIndication = Com_SigTxChangeMode((Com_IpduIdType)IpduId_ui,(uint16)SignalId,TxNewVal,(boolean)COM_FALSE);
			/* If the latest TX mode is MIXED mode, then transmit the IPDU only if the signal transfer property is
			 * TRIGGERED. If this signal TX request causes mode change & signal transfer property is PENDING, then do
			 * not transmit the IPDU. because IPDU will be transmitted immediately, due to periodic part of MIXED
			 * mode.
			 * If latest TX mode is DIRECT , then transmit the IPDU either because of TRIGGERED transfer property of
			 * the signal OR IPDU mode change.
			 */
			if((TransProp_bool != COM_FALSE) ||(TMSChangeIndication != COM_FALSE))
			{
				/* if((TxIpduRamPtr->Com_TransMode.LatestTransMode == COM_TXMODE_MIXED)&&(TransProp_bool != COM_FALSE))
				 * || (TxIpduRamPtr->Com_TransMode.LatestTransMode == COM_TXMODE_DIRECT))*/
				if(((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) == COM_TXMODE_MIXED) && (TransProp_bool != COM_FALSE))
						|| (Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) == COM_TXMODE_DIRECT))
				{
					TransmitIPdu = COM_TRUE;
				}
			}

		}
		else
		{
			/* TM for IPDU will never change in run time because of the IPDU configuration.
			 * Hence send IPDU based on latest IPDU mode and signal trigger property.
			 */
			/* if(TransProp_bool != COM_FALSE)&& (TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)*/
			if ((TransProp_bool != COM_FALSE) && (Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED))
			{
				TransmitIPdu = COM_TRUE;
			}

		}
    #endif /* #if (defined(COM_TxFilters)) */

		/* BLOCK-2 */
    #if (!defined(COM_TxFilters))
		/* TM for IPDU will never change in run time because of the IPDU configuration.
		 * Hence send IPDU based on latest IPDU mode and signal trigger property.
		 */
		/* if(TransProp_bool != COM_FALSE)&& (TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)*/
		if ((TransProp_bool != COM_FALSE) && (Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED))
		{
			TransmitIPdu = COM_TRUE;
		}


    #endif /* #if (!defined(COM_TxFilters)) */

		if((TransmitIPdu != COM_FALSE)
    #ifdef COM_TxFilters
				|| (TMSChangeIndication == COM_TRUE)
    #endif
		  )
		{
    #ifdef COM_SIGNALGATEWAY
			if(Com_GetValue(TXIPDU,_ISGWPDU,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE)
			{
				/* For Tx Ipdus with Gw signals the event transmissions are done from Com_MainfunctionRouteSignals;
				 * The below step will raise a trigger in the next call of Com_MainfunctionRouteSignals, and the Tx Ipdu is transmitted.
				 * The Gw Ipdus which are cyclically triggered are sent from Com_mainfunctionTx */
                Com_SetRamValue(TXIPDU,_ISGWTRIGGRD,TxIpduRamPtr->Com_TxFlags,(uint8)COM_TRUE);
				if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED)
									&& (Com_GetValue(TXSIG,_TOENABLED,ConstByteValue_u8)== (uint8)COM_TRUE))
				{
					/* This flag is set to start Timeout monitoring in the next call of Com_MainfunctionRouteSignals */
                    Com_SetRamValue(TXIPDU,_ISTOENABLED,TxIpduRamPtr->Com_TxFlags,(uint8)COM_TRUE);
				}
			}
			else
			{
    #endif /* #ifdef COM_SIGNALGATEWAY */
				/* All unused flags are reset here */
				Com_SendIpduInfo sendIpduFlag_u16 = {0,0,0,0,0,0};
				/* this flag will be set,as call happens from Com_SendSignal  */
				sendIpduFlag_u16.isEventTrig 	=  COM_TRUE;
				/* Pass mode indication value to Com_SendIpdu */
    #ifdef COM_TxFilters
				sendIpduFlag_u16.isModeChangd 	=  TMSChangeIndication;
    #endif
				/* Signal transfer property */
				sendIpduFlag_u16.sigTransProp 	=  TransProp_bool;
				/* Set the flag if the signal contributes for Timeout and if the transmission mode is MIXED/DIRECT */
				// This below step is needed to be done before accessing ConstByteValue_u8
				/* 	ConstByteValue_u8 = TxSigConstPtr->txSignalFields; */
    #ifdef COM_TxIPduTimeOut
				/* if((TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)&&(TxSigConstPtr->txSignalFields.TimeOutEnabled== (uint8)COM_TRUE))*/
				if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED)
					&& (Com_GetValue(TXSIG,_TOENABLED,ConstByteValue_u8)== (uint8)COM_TRUE))
				{
					sendIpduFlag_u16.isTimeoutReq = COM_TRUE;
				}
    #endif
				Com_SendIpdu((PduIdType)IpduId_ui, sendIpduFlag_u16);
    #ifdef COM_SIGNALGATEWAY
			}
    #endif /* #ifdef COM_SIGNALGATEWAY */
		}
	}/*End of If IpduGroupStarted*/
	else
	{
		Status = COM_SERVICE_NOT_AVAILABLE;  /*COM461: Table 9*/
	}

    }
    else
    {
        /* The Tx Ipdu transmission of large pdu is in progress, hence no signal update is allowed.
         * Until the transmission is over */
        Status = COM_BUSY;
    }

    return Status;
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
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
* AR40.15.2.0; 0     04.12.2014 BSH4KOR
*   CSCRM00690795	[FrIf] Fr_GeneralTypes limits FlexRay to 256 PDUs so extend to
*    uint16
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00621295	[Com Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00675923	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00672785	[Com-AR40] Com_Constraints.ext: ComSignals - Validation Error
*   CSCRM00683412	[Com40]BSWDM shall contain the configured value fo the main 
*   cycle.
*   CSCRM00678330	[COM Ar40]BSW03/14 ComStack BMW Anpassung fuer _PduControl  
*   _PduCtrl_C - Platform
*   CSCRM00683522	[ComStd]BSW03/14 ComStack BMW Anpassung fuer 
*   Com_TriggerTransmit - Platform
*   CSCRM00682381	[ComStd]BSW03/14 ComStack BMW Anpassung fuer kein Warning bei 
*   konfiguierter aber nicht vorhandener PDU Gruppe - Platform
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 2     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594522	[ComStd]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00587994	[Com4.0] Multi-Core Support
*   CSCRM00612067	[Com 4.0] Fix Errata 3815
*   CSCRM00587988	[COM40]Optimize of Com_Cfg_SchM.h_tpl
* 
* $
*********************************************************************************************************
</BASDKey>*/
