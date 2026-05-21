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
* $Name______:Com_TxConfirmation$
* $Variant___:AR40.18.0.0$
* $Revision__:2$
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
 Function name    : Com_TxConfirmation
 Syntax           : void Com_TxConfirmation(PduIdType TxPduId)
 Description      : Service called by the lower layer after the PDU has been transmitted on the network.
 Parameter        : TxPduId -> Id of the Tx Ipdu
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_TxConfirmation(VAR(PduIdType, AUTOMATIC) TxPduId)
{

    /* Start: Det */
    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_TxConfirmation, COM_E_UNINIT)

    COM_REPORT_ERROR((TxPduId >= COM_NUM_TX_IPDU), COMServiceId_TxConfirmation, COM_E_PARAM)
    /* End: Det */

    /* Check if Ipdu Group is started / Stopped */
    if(COM_CheckTxIPduStatus(TxPduId))
    {

        /* Call the internal function Com_ProcessTxConfirmation, to process this TxConfirmation */
        Com_ProcessTxConfirmation(TxPduId);
    }
    /*End of Checking IpduGroup Started/Stopped */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/* Internal INLINE function is called to process the TxConfirmation */
FUNC(void, COM_CODE) Com_ProcessTxConfirmation(VAR(PduIdType, AUTOMATIC) TxPduId)
{

    Com_TxIpduRamPtrType TxIpduRamPtr;
    Com_TxIpduConstPtrType TxIPduConstPtr;
    VAR(uint16, AUTOMATIC) ConstByteValue_u16;
#ifdef COM_TxIPduNotification
    VAR(uint8, AUTOMATIC) notifyFlag_u8;
#endif /* #ifdef COM_TxIPduNotification */

#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
    VAR(uint8, AUTOMATIC) updBitFlag_u8;
#endif /* #if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit)) */

#ifdef COM_TxIPduNotification
    notifyFlag_u8 = COM_RESET;    /*Initializing to COM_RESET*/
#endif /* #ifdef COM_TxIPduNotification */

#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
    updBitFlag_u8 = COM_RESET; /*Initializing to COM_RESET*/
#endif /* #if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit)) */
    TxIPduConstPtr = &Com_TxIpdu[TxPduId];
    TxIpduRamPtr = &Com_TxIpduRam_s[TxPduId];
    ConstByteValue_u16 = TxIPduConstPtr->txIPduFields;

        /*Update the Min Delay Time has to be updated in Com_TxConfirmation() as page number 49 of V3.0 (7.4.5.4)*/
        /* Load the MDT timer, if
             * 1)MDT is configured for the IPdu.
             * 2)MDT is not set to zero, because of Tx timeout.(If Tx timeout happens then MDT timer is set to zero in
             *  cyclic task. In this case,delayed confirmation should not set the MDT again.  )
             */
            SchM_Enter_Com_TxIpduProtArea(TXCONFIRMATION);
            if ((TxIPduConstPtr->Min_Delay_Time_Fact != 0) && (TxIpduRamPtr ->Com_MinDelayTick != 0))
            {

#ifdef COM_TXPDU_DEFERREDPROCESSING
                /* If IPdu is transmitted due to event triggered request, then add an offset of 1 from Com_MainfunctionRouteSignals
                 * This is required because TxConrimation can come immediately , which loads MDT timer.
                 * Now this would be reduced by 1 immediately in next cyclic task, leading to early timeout of MDT timer.
                 */
                /* TxIpduRamPtr ->Com_MinDelayTick = TxIPduConstPtr->Min_Delay_Time_Fact + TxIpduRamPtr->Com_TxFlags.EvenTriggeredTx */
                TxIpduRamPtr ->Com_MinDelayTick = TxIPduConstPtr->Min_Delay_Time_Fact ;
#else
			/* If IPdu is transmitted due to event triggered request, then add an offset of 1.
			 * This is required because TxConrimation can come immediately , which loads MDT timer.
			 * Now this would be reduced by 1 immediately in next cyclic task, leading to early timeout of MDT timer.
			 */
			TxIpduRamPtr ->Com_MinDelayTick = TxIPduConstPtr->Min_Delay_Time_Fact + Com_GetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags);
#endif /* COM_TXPDU_DEFERREDPROCESSING */
                /* As the event transmission from Com_mainfunctionrouteSignals could be asyncrhonous with Com_MainfunctionTx,
                 * the MDT value is loaded with an offset 1 to protect counter from early expiry */
                if((Com_GetValue(TXIPDU,_ISGWPDU,ConstByteValue_u16) != (uint8)COM_FALSE)&&
                        (Com_GetRamValue(TXIPDU,_GWPDUTRANS,TxIpduRamPtr->Com_TxFlags) == (uint8)COM_SET))
                {
                    TxIpduRamPtr ->Com_MinDelayTick++;
                    /* TxIpduRamPtr->Com_TxFlags.EvenTriggeredTx = COM_RESET */
                    Com_SetRamValue(TXIPDU,_GWPDUTRANS,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
                }
            }

            if(TxIpduRamPtr->Com_n != 0)
            {
                --TxIpduRamPtr->Com_n;
            }
            if(TxIpduRamPtr->Com_n == 0)
            {
                /* TxIpduRamPtr->Com_TxFlags.TxConfirFlag = COM_SET */
                Com_SetRamValue(TXIPDU,_CONFIR,TxIpduRamPtr->Com_TxFlags,(uint16)COM_SET);  /*This is checked in Com_MainFunctionTx()*/
                /*This Flag has to be set to START only in SendIpdu() i,e just before Sending the IPDU*/
                /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_STOP */
                Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint16)COM_STOP);
    #ifdef COM_TxIPduNotification
                /* if(TxIPduConstPtr->txIPduFields.Signal_Processing == COM_IMMEDIATE) */
                if(Com_GetValue(TXIPDU,_SIGPROC,ConstByteValue_u16) == (uint8)COM_IMMEDIATE)
                {
                    notifyFlag_u8 = COM_SET;
                }
    #endif /* #ifdef COM_TxIPduNotification */
    #ifdef COM_TxIPduTimeOut
                /* if(TxIPduConstPtr->txIPduFields.NoneModeTimeOut != (uint8)COM_FALSE) */
                if(Com_GetValue(TXIPDU,_NONETOSTATUS,ConstByteValue_u16) != (uint8)COM_FALSE)
                {
                    /* The timer is reset at the TX confirmation for the IPdu with only None mode configured */
                    TxIpduRamPtr->Com_TickTxTimeout = TxIPduConstPtr->Timeout_Fact;
                    /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_START */
                    Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint16)COM_START);
                }
    #endif
                /* If the parameter ComTxIPduClearUpdateBit of an I-PDU is configured to Confirma-tion, the AUTOSAR COM module
                 * shall clear all update-bits of all contained signals and signal groups after this I-PDU was sent out
                 *  via PduR_ComTransmit, PduR_ComTransmit returned E_OK and the I-PDU was successfully confirmed*/
    #if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
                /*  if(TxIPduConstPtr->txIPduFields.ClearUpdBit == (uint8)COM_CLRUPDATEBIT_CONFIRMATION)*/
                if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u16) == (uint16)COM_CLRUPDATEBIT_CONFIRMATION)
                {
                    updBitFlag_u8 = COM_SET;
                }
    #endif /* #if defined ((COM_TxSigUpdateBit)||defined(COM_TxSigGrpUpdateBit)) */
            }

    #if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
            if(updBitFlag_u8 == COM_SET)
            {
                Com_ClearUpdateBits(TxIPduConstPtr);
            }
    #endif /* #if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit)) */
            SchM_Exit_Com_TxIpduProtArea(TXCONFIRMATION);


    #ifdef COM_TxIPduNotification
            if(notifyFlag_u8 == COM_SET)
            {
                /* Notification callback function for IPDU.
                 * This function is generated through code generator.
                 * Individual signal and signal group notifications functions are called from within this function.
                 * If IPDU has configured TX notification callback funcion, this function
                 * is also called from the generated function
                 */

                if(TxIPduConstPtr->Notification_Cbk != NULL_PTR)
                {
                    TxIPduConstPtr->Notification_Cbk();
                }
            }
    #endif /* #ifdef COM_TxIPduNotification */
}


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 2     31.07.2015 BSH4KOR
*   CSCRM00881937	[ComStd][Com]BASDKey updates in ComStd Modules
*   CSCRM00893937	[ComStd] Rename Warning message according name change in 
*   BCT-Version
*   CSCRM00782247	[ComStd][Com] Coding Guideline cleanup
*   CSCRM00881967	[CUBAS][Com] Change of naming pattern for Init structures for 
*   modules that support postbuild, PostBuildVariationCriterion
*   CSCRM00881994	[CUBAS] [ComStd, AR4.0][Com] #pragma PRQA_MESSAGES_OFF is not 
*   allowed!
*   CSCRM00882012	[CUBAS] [ComStd, AR4.0][Com] Removal of PARAM_UNUSED macros
*   CSCRM00882024	[ComStd][Com] Calibration parameters should have configurable 
*   names
*   CSCRM00895818	[Com AR40] Porting of Triggering of transmission shall be made
*    switchable changes to main path
*   CSCRM00896438	[Com AR40] Support of Com115 and Com492 for GMIoT
*   CSCRM00902183	[ComStd] Update latest available SysDescImporter scripts in 
*   AR40.18.0.0 major release
*   CSCRM00910219	[ComStd]Fix all the test cases pending in AR40.17.1.0
*   CSCRM00938201	[CUBAS] [ComStd, AR4.0] activities to make a full incremental 
*   build behaviour possible with BCT processing
*   CSCRM00958260	[Com] To solve defect CSCRM00957588
* 
* AR40.18.0.0; 1     15.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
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
