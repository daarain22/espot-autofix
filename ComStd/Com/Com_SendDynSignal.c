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
* $Name______:Com_SendDynSignal$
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
#ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8, COM_CODE) Com_SendDynSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId, P2CONST(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr,
        VAR(uint16, AUTOMATIC) Length)
{
    Com_TxIpduRamPtrType TxIpduRamPtr;    /* Local pointer to hold the Tx ipdu status information */
    Com_TxIpduConstPtrType TxIPduConstPtr;
    Com_TxSigConstPtrType TxSigConstPtr;
    VAR(uint16_least, AUTOMATIC) IpduId_ui;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(uint8, AUTOMATIC) Status;  /* Return status */
    VAR(uint8, AUTOMATIC) Type;
    VAR(boolean, AUTOMATIC) TransProp_bool;
    VAR(boolean, AUTOMATIC) TransmitIPdu;

#ifdef COM_TxFilters
    /* To check if the current signal update has changed the TMS of the IPDU */
    VAR(boolean, AUTOMATIC) TMSChangeIndication;
#endif /* #ifdef COM_TxFilters */

    /* Start: Det */

    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_SendDynSignal, COM_E_UNINIT)

    COM_REPORT_ERROR1((SignalId >= COM_NUM_TX_SIGNALS), COMServiceId_SendDynSignal, COM_E_PARAM)

    COM_REPORT_ERROR1((SignalDataPtr == NULL_PTR), COMServiceId_SendDynSignal, COM_E_PARAM_POINTER)

    /* End: Det */
#ifdef COM_TxFilters
    TMSChangeIndication = COM_FALSE;
#endif/* #ifdef COM_TxFilters */
    Status = E_OK;
    TransmitIPdu = COM_FALSE;
    TransProp_bool = COM_FALSE;
    TxSigConstPtr = &Com_TxSig[SignalId];
    ConstByteValue_u8 = TxSigConstPtr->General;
    /*     Type = TxSigConstPtr->General.Type; */
    Type = Com_GetValue(GEN,_TYPE,ConstByteValue_u8);

    IpduId_ui = TxSigConstPtr->IpduRef;
    TxIPduConstPtr = &Com_TxIpdu[IpduId_ui];
    TxIpduRamPtr = &Com_TxIpduRam_s[IpduId_ui];

    /* Check whether the large data pdu flag has been reset */
    if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET)
    {

	/* If the application requests with length greater than the maximum length of the signal */
	if((Length <= TxSigConstPtr->BitSize) && ((uint8)COM_UINT8_DYN == Type))
	{
		VAR(PduLengthType, AUTOMATIC) ByteNo_u8;

		/* Find the ByteNo_u8 of the IPDU buffer */
		/* The locks here is to protect 1. The Tx Ipdu buffer data update, 2. Dynamic signal length update */
		SchM_Enter_Com_TxIpduProtArea(SENDDYNSIGNAL);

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
		if(Length != 0)
		{
            /* Find the ByteNo_u8 of the IPDU buffer */
            ByteNo_u8 = (PduLengthType)(TxSigConstPtr->Bit_Pos>>3);
			Com_ByteCopy((TxIPduConstPtr->BuffPtr + ByteNo_u8),(const uint8*)SignalDataPtr,(uint32)Length);
		}

		/* The dynamic Length of the Ipdu, is updated here */
		TxIpduRamPtr->Com_DynLength= Length;
		SchM_Exit_Com_TxIpduProtArea(SENDDYNSIGNAL);

		/* Load txSignalFields value to get the signal transfer property */
		ConstByteValue_u8 = TxSigConstPtr->txSignalFields;
		/* if (TxSigConstPtr->txSignalFields.TransProp == (uint8)COM_TRIGGERED) */
		if (Com_GetValue(TXSIG,_TP,ConstByteValue_u8) == (uint8)COM_TRIGGERED)
		{
			TransProp_bool = COM_TRUE;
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
			/* The Dynamic signal can have ALWAYS/NEVER as filter algorithm.
			 * Evaluate TMS only if IPDU doesnt have a fixed Transmission Mode during configuration time and the signal contributes
           	   to TMS calculation
           	 */
			/* 	if(TxSigConstPtr->txSignalFields.FilterAlgorithm != (uint8)COM_NOTCONFIGURED) */
			if(Com_GetValue(TXSIG,_FILTRALG,ConstByteValue_u8) != (uint8)COM_NOTCONFIGURED)
			{
				/* Com_SigTxChangeMode() returns COM_TRUE, if TMS changes,
				 * Here the value sent is '0' as filter algorithm can only be always/never */
				TMSChangeIndication = Com_SigTxChangeMode((Com_IpduIdType)IpduId_ui,(uint16)SignalId,0,(boolean)COM_FALSE);
				/* If the latest TX mode is MIXED mode, then transmit the IPDU only if the signal transfer property is
				 * TRIGGERED. If this signal TX request causes mode change & signal transfer property is PENDING, then do
				 * not transmit the IPDU. because IPDU will be transmitted immediately, due to periodic part of MIXED
				 * mode.
				 * If latest TX mode is DIRECT , then transmit the IPDU either because of TRIGGERED transfer property of
				 * the signal OR IPDU mode change.
				 */

				if((TransProp_bool != COM_FALSE) ||(TMSChangeIndication != COM_FALSE))
				{
					/* if(TxIpduRamPtr->Com_TransMode.LatestTransMode == COM_TXMODE_MIXED) */
					if(((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) == COM_TXMODE_MIXED) && (TransProp_bool != COM_FALSE))
							/* || (TxIpduRamPtr->Com_TransMode.LatestTransMode == COM_TXMODE_DIRECT) */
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
				/* (TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED) */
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
			/* (TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED) */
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
					/* if(TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)&&(TxSigConstPtr->txSignalFields.TimeOutEnabled == COM_TRUE)) */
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
					/* if(TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)&&(TxSigConstPtr->txSignalFields.TimeOutEnabled == COM_TRUE)) */
					if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED)
						&& (Com_GetValue(TXSIG,_TOENABLED,ConstByteValue_u8)== (uint8)COM_TRUE))
					{
						sendIpduFlag_u16.isTimeoutReq = COM_TRUE;
					}
	#endif
					Com_SendIpdu((PduIdType)IpduId_ui,sendIpduFlag_u16);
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
		Status = E_NOT_OK;
	}

       }/* if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET) */
       else
       {
           Status = COM_BUSY;
       }

	return Status;
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /*#ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT*/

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
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00823946;CSCRM00827954;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM0
*   0835835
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
* AR40.10.0.0; 1     26.12.2013 KHS4KOR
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
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00585613	[COM40]Generate correct symbolic names for ComSignal, 
*   ComSignalGroup and ComGroupSignal
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582024	[Com] oAW TypeSystem BugFix
*   CSCRM00584437	BugFix: [Com4.0] Fix problem with timing of Rx Timeout 
*   notification call
*   CSCRM00582034 [Com AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* $
*********************************************************************************************************
</BASDKey>*/
