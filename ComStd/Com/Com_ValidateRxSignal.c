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
* $Name______:Com_ValidateRxSignal$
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
 Function name    : Com_ValidateRxSignal
 Syntax           : boolean Com_ValidateRxSignal(Com_SignalIdType SignalId, P2VAR(uint32, AUTOMATIC, COM_APPL_DATA) RxNewValPtr)
 Description      : Internal function used for validating Rx signal
 Parameter        : SignalId -> Id of the Signal
                  : P2VAR(uint32, AUTOMATIC, COM_APPL_DATA) RxNewValPtr -> Pointer to New Signal value
 Return value     : boolean
                    COM_TRUE : Copy new signal value in  to signal buffer
                    COM_FALSE : Do not copy new signal value in  to signal buffer
 ***************************************************************************************************/
#if (defined(COM_RxSigInvalid) || defined (COM_RxFilters))
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(boolean,COM_CODE) Com_ValidateRxSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId, P2VAR(uint32, AUTOMATIC, COM_APPL_DATA) RxNewValPtr)

{
    Com_RxSigConstPtrType RxSigConstPtr;    /* Local pointer to Rx Signal static configuration */
    Com_RxSigRamPtrType RxSigRamPtr;        /* Local poinetr to Rx Signal Status structure */
    VAR(boolean, AUTOMATIC) returnVal_b;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;

#ifdef COM_RxFilters
    VAR(boolean, AUTOMATIC) FilterReq_b;
#endif


    RxSigConstPtr = &Com_RxSig[SignalId];

    returnVal_b = COM_TRUE;
#ifdef COM_RxFilters
    FilterReq_b = COM_TRUE;
#endif
    RxSigRamPtr = &Com_RxSignalFlag[SignalId];
    ConstByteValue_u8 = RxSigConstPtr->rxSignalFields;
    /*Check For the Data Invalid Action and the value*/
#ifdef COM_RxSigInvalid
    {
        /* For Float signals the invalid value is type casted to UNIT32 before comaparing */
        /* Check if the signal has invalid value configured and the newly received value is invalid value */
        /*if (RxSigConstPtr->rxSignalFields.DataInvalidType != (uint8)COM_NONE) && (RxSigConstPtr->DataInvalid_Val == *RxNewValPtr))*/
        if ((Com_GetValue(RXSIG,_INVACTION,ConstByteValue_u8) != (uint8)COM_NONE) && (RxSigConstPtr->DataInvalid_Val == *RxNewValPtr))
        {
#ifdef COM_RxFilters
            /* Signal is invalid,and the Invalid Action is configured hence no further processing of signal */
            FilterReq_b = COM_FALSE;
#endif
            /* if (RxSigConstPtr->rxSignalFields.DataInvalidType == (uint8)COM_REPLACE) */
            if ((Com_GetValue(RXSIG,_INVACTION,ConstByteValue_u8) == (uint8)COM_REPLACE))
            {
                /* Read the initial value */
                /*Sign extension is performed on Init value during the below copy */
                /* This signal value is copied after this function returns */
                (*RxNewValPtr) = RxSigConstPtr->Init_Val;
                /* Normal signal notification happens for a signal */
                /* RxSigRamPtr ->rxSigRAMFields.SigNotify_Flag = COM_TRUE */
                Com_SetRamValue(RXSIG,_SIGNOTIF,RxSigRamPtr ->rxSigRAMFields,(uint8)COM_TRUE);
            }
            /* If invalid value is not configured ie if flag rxSignalFields.DataInvalidType is COM_NONE, then this
             * check is performed at the beginning itself.
             * Hence the other value will be COM_NOTIFY.
             */
#ifdef COM_RxSigInvalidNotify
            else
            {
                /* Signal is invalid,and the Invalid Action is configured
                 * hence do not copy new value of signal into signal buffer */
                returnVal_b = COM_FALSE;
                /* If this flag is set, do not call regular signal notification function */
                /* RxSigRamPtr ->rxSigRAMFields.SigNotify_Flag = COM_FALSE */
                Com_SetRamValue(RXSIG,_SIGNOTIF,RxSigRamPtr ->rxSigRAMFields,(uint8)COM_FALSE);
                /* Call Invalid Notification */
                if(RxSigConstPtr->Sig_DataInvalid_Indication_Cbk != NULL_PTR)
                {
                    RxSigConstPtr->Sig_DataInvalid_Indication_Cbk();
                }
                /* In this case, the signal buffer should contain the previous value of the signal,
                 * leave the signal buffer unchanged
                 */
            }
#endif /* #ifdef COM_RxSigInvalidNotify */
        }
    }
#endif /* #ifdef COM_RxSigInvalid */
#ifdef COM_RxFilters
    {
    VAR(uint8, AUTOMATIC) type_u8;
    /*     type_u8 = RxSigConstPtr->General.Type; */
    type_u8 = Com_GetValue(GEN,_TYPE,RxSigConstPtr->General);
        /*Signals with float property cannot have filter configured */
    /* FC_VariationPoint_START */
        if ((COM_TRUE == FilterReq_b) && (type_u8 != COM_FLOAT32))
        /* FC_VariationPoint_END */
            /* The signal is valid, hence perform filtering */
        {
            /* Get The Return value of the Filter which need not be returned if signal is invalid */
            /* The last parameter is Information from where the call to Com_Filter happens */
            /* NOTE on last parameter:
             * 1.Currently the values for the parameter callContext_u8 are COM_TRUE/COM_FALSE
             * 2.It is used only for filter ONE_EVERYN */
            /* FilterReq_b = Com_Filter((*RxNewValPtr), RxSigRamPtr ->rxSigRAMFields.FilterAlgorithm, RxSigConstPtr->Filter_Index,COM_TRUE); */
            FilterReq_b = Com_Filter((*RxNewValPtr), Com_GetValue(RXSIG,_FILTRALG,ConstByteValue_u8), RxSigConstPtr->Filter_Index,COM_TRUE);
            /* RxSigRamPtr ->rxSigRAMFields.SigNotify_Flag = FilterReq_b */
            Com_SetRamValue(RXSIG,_SIGNOTIF,RxSigRamPtr ->rxSigRAMFields,(uint8)FilterReq_b);
            returnVal_b = FilterReq_b;
        }
    }
#endif /* #ifdef COM_RxFilters   */

        return (returnVal_b);

    }
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #if (defined(COM_RxSigInvalid) || defined (COM_RxFilters)) */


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
* AR40.15.0.0; 0     16.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
* 
* AR40.14.0.0; 1     15.07.2014 KHS4KOR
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
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00641074	[ComStd 4.0]: Seperation of ComStd Configuration files for Xcp
*    testing purpose.
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00676217	[ComStd 4.0]: Integrate & Provide sources of all the tasks for
*    ComStd modules for AR40.12.0.0 Release.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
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
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00587991	[SOMEIP] BMW 35up Ethernet Com Float support (64 Bit)
*   CSCRM00591803	[Com]Update ParamDefs of Components to prevent BCT warnings 
*   due to unused AR mandatory parameters
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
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
* AR40.9.0.0; 0     27.09.2013 KHS4KOR
*   CSCRM00559905	BMW 35up Ethernet Com Float support
*   CSCRM00568069	[ComStd] Add missing input actions to ComStd BAMF file
*   CSCRM00575409	[COM AR40]Com_IsTxScheduled  shall work properly if caller 
*   works in a different task as com_mainfunctiontx
*   CSCRM00574762	[Com] BMW35up Ethernet Com validation errors
*   CSCRM00577381	Com 4.0: fix errata 3677
* 
* AR40.8.0.0; 0     10.07.2013 KHS4KOR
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
