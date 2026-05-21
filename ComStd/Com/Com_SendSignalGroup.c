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
* $Name______:Com_SendSignalGroup$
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
 Function name    : Com_SendSignalGroup
 Syntax           : uint8 Com_SendSignalGroup(Com_SignalGroupIdType SignalGroupId)
 Description      : Service copies the content of the associated shadow buffer to the associated
                    I-PDU buffer.Prior to this call, all group signals should be updated in the
                    shadow buffer by the call of Com_UpdateShadowSignal.
 Parameter        : SignalGroupId -> Id of the SignalGroup
 Return value     : E_OK/COM_SERVICE_NOT_AVAILABLE
 ***************************************************************************************************/
#ifdef COM_TX_SIGNALGROUP
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8, COM_CODE) Com_SendSignalGroup(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGroupId)
{
#ifdef COM_SigGrpTriggeredOnChange
    Com_TxSigGrpRamPtrType TxSigGrpRamPtr;     /* Local pointer to hold the address of SignalGroup status structure */
#endif
    Com_TxSigGrpConstPtrType TxSigGrpConstPtr; /* Local pointer to hold the address of Tx SignalGroup static configuration */
#if defined (COM_TxSigGrpUpdateBit) || defined (COM_SIGNALGROUPGATEWAY)
    Com_TxIpduConstPtrType TxIPduConstPtr;     /* Local pointer to hold the address of Tx ipdu static configuration */
#endif /* #if defined (COM_TxSigGrpUpdateBit) || defined (COM_SIGNALGROUPGATEWAY) */
    Com_TxIpduRamPtrType TxIpduRamPtr;           /* Local pointer to hold the address of Tx ipdu status structure */
    VAR(uint16_least, AUTOMATIC) IpduId_ui;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(uint8, AUTOMATIC) Status;              /* Return status */
    VAR(boolean, AUTOMATIC) TransmitIPdu;
    VAR(boolean, AUTOMATIC) TransProp_bool;
#ifdef COM_TxFilters
    /* To check if the current signal update has changed the TMS of the IPDU */
    VAR(boolean, AUTOMATIC) TMSChangeIndication;
#endif /* #ifdef COM_TxFilters */




    /* Start: Det */

    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_SendSignalGroup, COM_E_UNINIT)

    COM_REPORT_ERROR1((SignalGroupId >= COM_NUM_TX_SIGNALGRP), COMServiceId_SendSignalGroup, COM_E_PARAM)
    /* End: Det */
    Status = E_OK;
    TransmitIPdu = COM_FALSE;
    TransProp_bool = COM_FALSE;
    TxSigGrpConstPtr = &Com_TxSigGrp[SignalGroupId];
    IpduId_ui = Com_TxSigGrp[SignalGroupId].IpduRef;
#if defined (COM_TxSigGrpUpdateBit) || defined (COM_SIGNALGROUPGATEWAY)
    TxIPduConstPtr = &Com_TxIpdu[IpduId_ui];
#endif /* #if defined (COM_TxSigGrpUpdateBit) || defined (COM_SIGNALGROUPGATEWAY) */
    TxIpduRamPtr = &Com_TxIpduRam_s[IpduId_ui];
    ConstByteValue_u8 = TxSigGrpConstPtr->txSignalGrpFields;
#ifdef COM_TxFilters
    TMSChangeIndication = COM_FALSE;
#endif/* #ifdef COM_TxFilters */
#ifdef COM_SigGrpTriggeredOnChange
    TxSigGrpRamPtr = &Com_TxSignalGrpFlag[SignalGroupId];
#endif

    /* Check whether the large data pdu flag has been reset */
    if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET)
    {
        /* Pack: Shadow buffer to Ipdu Buffer */
        SchM_Enter_Com_TxIpduProtArea(SENDSIGNALGRP);
        Com_ShadowBuffToIpduBuff(SignalGroupId);

    #ifdef COM_TxSigGrpUpdateBit
        /* Update bit if this bit is configured */
	/* if(TxSigGrpConstPtr->txSignalGrpFields.UpdBitConf != COM_FALSE) */
	if(Com_GetValue(TXSIGGRP,_UPDBITCONF,TxSigGrpConstPtr->txSignalGrpFields) != COM_FALSE)
        {
    	VAR(PduLengthType, AUTOMATIC) ByteNo_u8;
            /*Find the Byte No, where the Update bit lies */
    	ByteNo_u8 = (PduLengthType)((TxSigGrpConstPtr->Update_Bit_Pos)>>3u);
    	/* This macro sets the update bit value at the Update bit position */
    	Com_SetUpdateBitValue(TxIPduConstPtr,TxSigGrpConstPtr->Update_Bit_Pos,ByteNo_u8)
        }
    #endif
        SchM_Exit_Com_TxIpduProtArea(SENDSIGNALGRP);

        /*if (TxSigGrpConstPtr->txSignalGrpFields.TransProp == (uint8)COM_TRIGGERED)*/
        if (Com_GetValue(TXSIGGRP,_TP,ConstByteValue_u8) == (uint8)COM_TRIGGERED)
        {
            TransProp_bool = COM_TRUE;
        }
    #ifdef COM_SigGrpTriggeredOnChange
        /* else if ((TxSigGrpConstPtr->txSignalGrpFields.TransProp == (uint8)COM_TRIGGERED_ON_CHANGE)&&(TxSigGrpRamPtr ->txSigGrpRAMFields.TrigOnChange != COM_FALSE)) */
        else if ((Com_GetValue(TXSIGGRP,_TP,ConstByteValue_u8) == (uint8)COM_TRIGGERED_ON_CHANGE)&&
                 (Com_GetRamValue(TXSIGGRP,_TRIGONCHNG,TxSigGrpRamPtr ->txSigGrpRAMFields) != (uint8)COM_FALSE))
        {
            TransProp_bool = COM_TRUE;
            /* Reset the flag, so that next transmission is not triggered unless one of the group signal value
             * changes
             */
            /* TxSigGrpRamPtr ->txSigGrpRAMFields.TrigOnChange = COM_FALSE */
            Com_SetRamValue(TXSIGGRP,_TRIGONCHNG,TxSigGrpRamPtr ->txSigGrpRAMFields,(uint8)COM_FALSE);
        }

    #endif /* #ifdef COM_SigGrpTriggeredOnChange */
        else
        {

        }
        /* As per COM461: Table 9 and Table 10: Even though the IpduGroup is Stopped the data
                        has to be Updated in Internal buffer */
        /* So Checking if the IPDU Group is started only after calling the packing function */
        if(COM_CheckTxIPduStatus(IpduId_ui))
        {
            /*Now check for the TMS*/
    #ifdef COM_TxFilters
            /* Evaluate TMS only if IPDU doesnt have a fixed TM during configuration time && the corresponding
             * signal group doesn't configure COM_TRIGGERED_ON_CHANGE(This is because filter configuration is
             * not supported for signal groups with COM_TRIGGERED_ON_CHANGE)
             * */
    	/* if (TxSigGrpConstPtr->txSignalGrpFields.FilterEvalReq != 0) */
            if (Com_GetValue(TXSIGGRP,_FILTEREVALREQ,TxSigGrpConstPtr->txSignalGrpFields) != 0)
            {
                /* Com_SigTxChangeMode() returns COM_TRUE, if TMS changes */
                TMSChangeIndication = Com_SigTxChangeMode((Com_IpduIdType)IpduId_ui,(uint16)SignalGroupId,
                        (uint32)0,(boolean)COM_TRUE);
                /* If the latest TX mode is MIXED mode, then transmit the IPDU only if the signal group transfer property is
                 * TRIGGERED. If this signal group TX request causes mode change & signal group transfer property is
                 * PENDING, then do not transmit the IPDU. because IPDU will be transmitted immediately, due to periodic
                 * part of MIXED mode.
                 * If latest TX mode is DIRECT , then transmit the IPDU either because of TRIGGERED transfer property of
                 * the sgnal group OR IPDU mode change.
                 */
                if((TransProp_bool != COM_FALSE) || (TMSChangeIndication != COM_FALSE))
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
                /* Check if the update of the signal group results in the event transmission of the IPdu , based on
                 * certain conditions
                 */
			/* if(TransProp_bool != COM_FALSE)&& (TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)*/
                if((TransProp_bool != COM_FALSE) && (Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED))
                {
                    /* Transmit the IPdu if the signal group is TRIGGERED & current TM of IPdu is MIXED or DIRECT */
                     TransmitIPdu = COM_TRUE;
                }
            }
    #else
                /* Check if the update of the signal group results in the event transmission of the IPdu , based on
                 * certain conditions
                 */
		/* if(TransProp_bool != COM_FALSE)&& (TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)*/
                 if((TransProp_bool != COM_FALSE) && (Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED))
                 {
                     /* Transmit the IPdu if the signal group is TRIGGERED & current TM of IPdu is MIXED or DIRECT */
                         TransmitIPdu = COM_TRUE;
                 }
    #endif /* #ifdef COM_TxFilters */

		if((TransmitIPdu != COM_FALSE)
    #ifdef COM_TxFilters
				|| (TMSChangeIndication == COM_TRUE)
    #endif
		  )
		{
    #ifdef COM_SIGNALGROUPGATEWAY
			if(Com_GetValue(TXIPDU,_ISGWPDU,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE)
			{
				/* For Tx Ipdus with Gw signals the event transmissions are done from Com_MainfunctionRouteSignals;
				 * The below step will raise a trigger in the next call of Com_MainfunctionRouteSignals, and the Tx Ipdu is transmitted.
				 * The Gw Ipdus which are cyclically triggered are sent from Com_mainfunctionTx */
                Com_SetRamValue(TXIPDU,_ISGWTRIGGRD,TxIpduRamPtr->Com_TxFlags,(uint8)COM_TRUE);
				if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED)
					&& (Com_GetValue(TXSIGGRP,_TOENABLED,ConstByteValue_u8) != (uint8)COM_FALSE))
				{
					/* This flag is set to start Timeout monitoring in the next call of Com_MainfunctionRouteSignals */
                    Com_SetRamValue(TXIPDU,_ISTOENABLED,TxIpduRamPtr->Com_TxFlags,(uint8)COM_TRUE);
				}
			}
			else
			{
    #endif /* #ifdef COM_SIGNALGROUPGATEWAY */
				/* All unused flags are reset here */
				Com_SendIpduInfo sendIpduFlag_u16 = {0,0,0,0,0,0};
				/* this flag will be set,as call happens from Com_SendSignalGroup  */
				sendIpduFlag_u16.isEventTrig 	=  COM_TRUE;
				/* Pass mode indication value to Com_SendIpdu */
	#ifdef COM_TxFilters
				sendIpduFlag_u16.isModeChangd 	=  TMSChangeIndication;
	#endif
				/* Signal transfer property */
				sendIpduFlag_u16.sigTransProp 	=  TransProp_bool;
				/* Set the flag if the signal contributes for Timeout and if the transmission mode is MIXED/DIRECT */
				// This below step is needed to be done before accessing ConstByteValue_u8
				/* 	ConstByteValue_u8 = TxSigGrpConstPtr->txSignalGrpFields; */
	#ifdef COM_TxIPduTimeOut
				/* if((TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)&&(TxSigGrpConstPtr->txSignalGrpFields.TimeOutEnabled != (uint8)COM_FALSE))*/
				if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED)
					&& (Com_GetValue(TXSIGGRP,_TOENABLED,ConstByteValue_u8) != (uint8)COM_FALSE))
				{
					sendIpduFlag_u16.isTimeoutReq = COM_TRUE;
				}
	#endif
				Com_SendIpdu((PduIdType)IpduId_ui, sendIpduFlag_u16);
    #ifdef COM_SIGNALGROUPGATEWAY
			}
    #endif /* #ifdef COM_SIGNALGATEWAY */
		}
        }
        else
        {
            Status = COM_SERVICE_NOT_AVAILABLE;
        }
    }/* if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET) */
    else
        {
            Status = COM_BUSY;
        }
    return (Status);

    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif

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
* AR40.15.2.0; 0     08.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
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
* $
*********************************************************************************************************
</BASDKey>*/
