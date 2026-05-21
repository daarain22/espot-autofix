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
* $Name______:Com_TriggerTransmit$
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
 Function name    : Com_TriggerTransmit
 Syntax           : Std_ReturnType Com_TriggerTransmit(PduIdType TxPduId,PduInfoType* PduInfoPtr)
 Description      : Service called by the lower layer when an AUTOSAR COM I-PDU shall be transmitted.
                    Within this function, AUTOSAR COM shall copy the contents of its I-PDU transmit
                    buffer to the L-PDU buffer given by PduInfoPtr.
 Parameter        : TxPduId -> id of the Tx ipdu
                  : PduInfoPtr -> Pointer to the address where the COM module shall copy the ipdu data and length information.
 Return value     : E_OK/E_NOT_OK
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(Std_ReturnType, COM_CODE) Com_TriggerTransmit(VAR(PduIdType, AUTOMATIC) TxPduId,P2VAR(PduInfoType, AUTOMATIC, COM_APPL_DATA) PduInfoPtr)
{

    Com_TxIpduConstPtrType TxIPduConstPtr;
    VAR(uint16_least, AUTOMATIC) Size;
    VAR(Std_ReturnType, AUTOMATIC) Status;
#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
#endif
#if defined (COM_TX_DYNAMIC_SIGNAL_SUPPORT) || defined (COM_TXDOUBLEBUFFER)
    Com_TxIpduRamPtrType TxIpduRamPtr;
#endif
    /* Start: Det */

    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_TriggerTransmit, COM_E_UNINIT)

    COM_REPORT_ERROR1((TxPduId >= COM_NUM_TX_IPDU), COMServiceId_TriggerTransmit, COM_E_PARAM)

    COM_REPORT_ERROR1((PduInfoPtr == NULL_PTR), COMServiceId_TriggerTransmit, COM_E_PARAM_POINTER)
    /* End: Det */

    TxIPduConstPtr = &Com_TxIpdu[TxPduId];
#if defined (COM_TX_DYNAMIC_SIGNAL_SUPPORT) || defined (COM_TXDOUBLEBUFFER)
    TxIpduRamPtr = &Com_TxIpduRam_s[TxPduId];
#endif
    Status = E_OK;
#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
    /* Only the first byte of txIPduFields is needed */
    ConstByteValue_u8 = (uint8)TxIPduConstPtr->txIPduFields;
#endif
    Size = (uint32)TxIPduConstPtr->Size;


    /*Check if Ipdu Group is started*/
    if(!(COM_CheckTxIPduStatus(TxPduId)))
    {
        /*This part will be executed when IPDU Group is Stopped (old value will be returned)*/
        Status = E_NOT_OK;
    }


    /* No MDT monitoring is required*/
    /* Dont check for Ipdu Group Stopped/Started i.e Normal reaction on Com_TriggerTransmit( )*/
#ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT
    /* The total Ipdu size will be sum of Ipdu static length and dynamic length for a dynamic IPdu.
     * The Dynamic length of the Ipdu is updated in the call to Com_SendDynSignal.*/
    /* if(COM_SET == TxIPduConstPtr->txIPduFields.IsDynPdu) */
    if(COM_SET == Com_GetRamValue(TXIPDU,_ISDYNIPDU,TxIPduConstPtr->txIPduFields))
    {
        Size = TxIPduConstPtr->Size + TxIpduRamPtr->Com_DynLength;
    }
#endif/*#ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT */

#ifdef COM_TXDOUBLEBUFFER
    {
        /*Call Com_ByteCopy() for Copying the Data of Tx Local buffer into the dataptr passed */
        /* The locks inside the function Com_ByteCopy() are removed.
         * Hence locks are used here
         */
        /* if((TxIpduRamPtr->Com_TransMode.LatestTransMode == COM_TXMODE_NONE) || (COM_SET == TxIPduConstPtr->txIPduFields.IsDynPdu)) */
        if ((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) == COM_TXMODE_NONE)
            ||(COM_SET == Com_GetRamValue(TXIPDU,_ISDYNIPDU,TxIPduConstPtr->txIPduFields)))
        {
            /* First copy the data to the IF buffer to avoid other core changing the data between */
            /* Enter critical section to prevent other processor writing to this buffer while it is being copied */
            SchM_Enter_Com_TxIpduProtArea(TRIGGERTRANSMIT);
            Com_ByteCopy(PduInfoPtr ->SduDataPtr,TxIPduConstPtr->BuffPtr,Size);

            /* Trigger Transmit is processed even if the IPDU Group is STOPPED*/
            /* If the parameter ComTxIPduClearUpdateBit of an I-PDU is configured to TriggerTransmit, the AUTOSAR COM module
             * shall clear all update-bits of all contained signals and signal groups
             * after the contents of this I-PDU was requested by a call to Com_TriggerTransmit.*/
#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
            /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit == (uint8)COM_CLRUPDATEBIT_TRIGGERTRANSMIT)*/
            if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u8) == (uint16)COM_CLRUPDATEBIT_TRIGGERTRANSMIT)
            {
                Com_ClearUpdateBits(TxIPduConstPtr);
            }
#endif /* #if defined ((COM_TxSigUpdateBit)||defined(COM_TxSigGrpUpdateBit)) */
            SchM_Exit_Com_TxIpduProtArea(TRIGGERTRANSMIT);
        }
        else
        {
            SchM_Enter_Com_TxPduDoubleBuffer();
            Com_ByteCopy(PduInfoPtr ->SduDataPtr,TxIPduConstPtr->LocalBuffPtr,Size);
            /* Trigger Transmit is processed even if the IPDU Group is STOPPED*/
            /* If the parameter ComTxIPduClearUpdateBit of an I-PDU is configured to TriggerTransmit, the AUTOSAR COM module
             * shall clear all update-bits of all contained signals and signal groups
             * after the contents of this I-PDU was requested by a call to Com_TriggerTransmit.*/
#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
            /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit == (uint8)COM_CLRUPDATEBIT_TRIGGERTRANSMIT)*/
            if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u8) == (uint16)COM_CLRUPDATEBIT_TRIGGERTRANSMIT)
            {
                Com_ClearUpdateBits(TxIPduConstPtr);
            }
#endif /* #if defined ((COM_TxSigUpdateBit)||defined(COM_TxSigGrpUpdateBit)) */
            SchM_Exit_Com_TxPduDoubleBuffer();

        }
        PduInfoPtr ->SduLength = (PduLengthType)Size;
    }

#else   /*Else of COM_TXDOUBLEBUFFER*/

    SchM_Enter_Com_TxIpduProtArea(TRIGGERTRANSMIT);
    Com_ByteCopy(PduInfoPtr->SduDataPtr,TxIPduConstPtr->BuffPtr,Size);
    PduInfoPtr ->SduLength = (PduLengthType)Size;
    /* Trigger Transmit is processed even if the IPDU Group is STOPPED*/
    /* If the parameter ComTxIPduClearUpdateBit of an I-PDU is configured to TriggerTransmit, the AUTOSAR COM module
     * shall clear all update-bits of all contained signals and signal groups
     * after the contents of this I-PDU was requested by a call to Com_TriggerTransmit.*/
#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
    /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit == (uint8)COM_CLRUPDATEBIT_TRIGGERTRANSMIT)*/
    if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u8) == (uint16)COM_CLRUPDATEBIT_TRIGGERTRANSMIT)
    {
        Com_ClearUpdateBits(TxIPduConstPtr);
    }
#endif /* #if defined ((COM_TxSigUpdateBit)||defined(COM_TxSigGrpUpdateBit)) */
    SchM_Exit_Com_TxIpduProtArea(TRIGGERTRANSMIT);

#endif  /*End of COM_TXDOUBLEBUFFER*/

    /* The callout is processed over the data given to the IF buffer
     * Note: As the data pointer given to application is a Pointer to variable, There are chances that application layer can update the data.
     * Any data update from application which happens over this target buffer are passed to the lower layer,
     * How ever this updated data is not stored in the local buffers of Com.
     * Impact: Application cannot assume that the data updates done in one Com Callout function will be preserved across different calls of Com callout. */
#ifdef COM_TxIPduCallOuts
    /*Call Ipdu_Callout*/
    if((Status != E_NOT_OK)&& (TxIPduConstPtr->CallOut != NULL_PTR) &&
                    (Com_GetValue(TXIPDU,_ISCALLOUTFRMTRIGTRANS,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE))
    {
        /* The Return Value from IPDU Callout shall be ignored */
        (void)TxIPduConstPtr->CallOut(TxPduId,PduInfoPtr->SduDataPtr);
    }
#endif


    return(Status);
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
* AR40.8.0.0; 1     02.07.2013 KHS4KOR
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00514166	[Com40] Optimize critical sections - refactor Tx part handling
*   CSCRM00543882	[ComStd AR40] Access method for calibration values must be 
*   accordingly AR40 Specification
*   CSCRM00540378	[ComStd] use SwAddrMethoden from CUCEL  CALIB and 
*   INTERNAL_VAR_INIT
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* $
*********************************************************************************************************
</BASDKey>*/
