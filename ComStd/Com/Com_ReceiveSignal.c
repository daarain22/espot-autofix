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
* $Name______:Com_ReceiveSignal$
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
 Function name    : Com_ReceiveSignal
 Syntax           : uint8 Com_ReceiveSignal(Com_SignalIdType SignalId,Com_ApplicationDataRefType   SignalDataPtr)
 Description      : Service for receiving the signal, This API copies the data to the application buffer
 Parameter        : SignalId -> Id of the Signal
                  : SignalDataPtr -> Pointer to the address where signal data needs to be copied.
 Return value     : E_OK/COM_SERVICE_NOT_AVAILABLE
***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8, COM_CODE) Com_ReceiveSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId,P2VAR(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr)
{
    VAR(uint8, AUTOMATIC) Status;  /* Return status */
    VAR(Com_SigBuffIndexType, AUTOMATIC) SigBuff_Index;
    VAR(uint32, AUTOMATIC) RxNewVal;
    Com_RxSigConstPtrType RxSigConstPtr;  /* Local pointer holds the address of Rx signal static configuration */
    VAR(uint8, AUTOMATIC) Type; /* Local variable holds the signal type */

    Status = E_OK;
    RxNewVal = 0;



    /* Start: Det */

    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_ReceiveSignal, COM_E_UNINIT)

    COM_REPORT_ERROR1((SignalId >= COM_NUM_RX_SIGNALS), COMServiceId_ReceiveSignal, COM_E_PARAM)

    COM_REPORT_ERROR1((SignalDataPtr == NULL_PTR), COMServiceId_ReceiveSignal, COM_E_PARAM_POINTER)

    /* End: Det */

    RxSigConstPtr = &Com_RxSig[SignalId];
    SigBuff_Index = RxSigConstPtr->SigBuff_Index;
    /* Type = RxSigConstPtr->General.Type */
    Type = Com_GetValue(GEN,_TYPE,RxSigConstPtr->General);
    /*Check if Ipdu Group is started*/
    if(!(COM_CheckRxIPduStatus(RxSigConstPtr->IpduRef)))
    {
        /*This part will be executed when IPDU Group is Stopped (old value will be returned)*/
        Status = COM_SERVICE_NOT_AVAILABLE;
    }
    /* Copy the SigBuffer data into SignalDataPtr*/

    switch(Type)
    {
        /*Locks are required here, as the signal buffer may be updated in Com_RxIndication() ,
          which may be called in interrupt context. */
        case COM_UINT8:
            {
                RxNewVal = (uint32)Com_SigType_u8[SigBuff_Index];
                 *(uint8*)SignalDataPtr =  (uint8)RxNewVal;
            }
            break;

        case COM_UINT16:
            {
                #if (CPU_TYPE == CPU_TYPE_8)
                SchM_Enter_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                RxNewVal = (uint32)Com_SigType_u16[SigBuff_Index];
                #if (CPU_TYPE == CPU_TYPE_8)
                SchM_Exit_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                *(uint16*)SignalDataPtr =  (uint16)RxNewVal;
            }
            break;

        case COM_SINT8:
            {
                RxNewVal = (uint32)Com_SigType_u8[SigBuff_Index];
                *(sint8*)SignalDataPtr =  (sint8)RxNewVal;
            }
            break;
        case COM_SINT16:
            {
                #if (CPU_TYPE == CPU_TYPE_8)
                SchM_Enter_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                RxNewVal = (uint32)Com_SigType_u16[SigBuff_Index];
                #if (CPU_TYPE == CPU_TYPE_8)
                SchM_Exit_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                *(sint16*)SignalDataPtr =  (sint16)RxNewVal;
            }
            break;
        case COM_UINT32:
            {
                #if (CPU_TYPE != CPU_TYPE_32)
                SchM_Enter_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                RxNewVal = (uint32)Com_SigType_u32[SigBuff_Index];
                #if (CPU_TYPE != CPU_TYPE_32)
                SchM_Exit_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                *(uint32*)SignalDataPtr =  (uint32)RxNewVal;
            }
            break;
        case COM_SINT32:
            {
                #if (CPU_TYPE != CPU_TYPE_32)
                SchM_Enter_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                RxNewVal = (uint32)Com_SigType_u32[SigBuff_Index];
                #if (CPU_TYPE != CPU_TYPE_32)
                SchM_Exit_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                *(sint32*)SignalDataPtr =  (sint32)RxNewVal;
            }
            break;
            /* FC_VariationPoint_START */
#ifdef COM_FLOAT32SUPP
        case COM_FLOAT32:
            {
                #if (CPU_TYPE != CPU_TYPE_32)
                SchM_Enter_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                RxNewVal = Com_SigType_u32[SigBuff_Index];
                #if (CPU_TYPE != CPU_TYPE_32)
                SchM_Exit_Com_RxSigBuff(RECEIVESIGNAL);
                #endif
                /* Convert the 32 bit stream  into float value */
                rba_BswSrv_MemCopy((float32 *)SignalDataPtr,&RxNewVal,4);
            }
            break;
#endif /* #ifdef COM_FLOAT32SUPP */
            /* FC_VariationPoint_END */
        case COM_BOOLEAN:
            {
                RxNewVal = (uint32)Com_SigType_u8[SigBuff_Index];
                *(boolean*)SignalDataPtr =  (boolean)RxNewVal;
            }
            break;
        case COM_UINT8_N:
            {
                /*Copy each byte into the SignalDataPtr from Signal buffer  */
                /* The locks inside the function Com_ByteCopy() are removed.
                 * Hence locks are used here
                 */
                SchM_Enter_Com_RxSigBuff(RECEIVESIGNAL);
                Com_ByteCopy((uint8*)SignalDataPtr,&Com_SigType_u8[SigBuff_Index],
                             (uint32)RxSigConstPtr->BitSize);
                SchM_Exit_Com_RxSigBuff(RECEIVESIGNAL);
            }
            break;
            /* FC_VariationPoint_START */
#ifdef COM_RXSIG_FLOAT64SUPP
    case COM_FLOAT64:
        /* FLOAT64 signal */
        {
            float64 RxNewVal_f64;
            SchM_Enter_Com_RxSigBuff(RECEIVESIGNAL);
            RxNewVal_f64 = Com_SigType_f64[SigBuff_Index];
            SchM_Exit_Com_RxSigBuff(RECEIVESIGNAL);
            *(float64*)SignalDataPtr =  (float64)RxNewVal_f64;

        }
        break;
#endif
/* FC_VariationPoint_END */
        default:
            break;
    }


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
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00782409	[ComStd][COM] Support Callout out of an I-PDU callout, 
*   AR.4.0.3 [COM381], [COM346],...
*   CSCRM00792708	Com4.0: Porting AR4016.2.0 tasks into CI repo
*   CSCRM00781519	[Com 4.0] Provide missing features needed for GM-IOT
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
* AR40.14.1.0; 1     08.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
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
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00587991	[SOMEIP] BMW 35up Ethernet Com Float support (64 Bit)
*   CSCRM00591803	[Com]Update ParamDefs of Components to prevent BCT warnings 
*   due to unused AR mandatory parameters
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
* 
* $
*********************************************************************************************************
</BASDKey>*/
