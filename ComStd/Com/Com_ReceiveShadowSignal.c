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
* $Name______:Com_ReceiveShadowSignal$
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
 Function name    : Com_ReceiveShadowSignal
 Syntax           : void Com_ReceiveShadowSignal(Com_SignalIdType SignalId,void*   SignalDataPtr)
 Description      : Service for receiving the shadow Signal
 Parameter        : SignalId -> Id of the signal
                  : SignalDataPtr -> Pointer to the the signal data
 Return value     : None
 ***************************************************************************************************/
#ifdef COM_RX_SIGNALGROUP
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ReceiveShadowSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId,P2VAR(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr)
{
    VAR(uint32, AUTOMATIC) RxNewVal_GrpSig;
    VAR(uint8, AUTOMATIC) SigType;
    VAR(Com_RxGrpSigBuffIndexType, AUTOMATIC) GrpSigBuff_Index;
    Com_RxGrpSigConstPtrType RxGrpSigConstPtr;
    /* FC_VariationPoint_START */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
    float64 RxNewVal_GrpSig_f64;
#endif
/* FC_VariationPoint_END */
    /* Start: Det */

    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_ReceiveShadowSignal, COM_E_UNINIT)

    COM_REPORT_ERROR((SignalId >= COM_NUM_RX_GRPSIGNALS), COMServiceId_ReceiveShadowSignal, COM_E_PARAM)

    COM_REPORT_ERROR((SignalDataPtr == NULL_PTR), COMServiceId_ReceiveShadowSignal, COM_E_PARAM_POINTER)


    /* The last known value has to be given back even if IPDU Group is stopped*/
    /*So No need of checking Ipdu Group Status*/
    /*if Signal Type is not Uint8[n] */

    RxGrpSigConstPtr = &Com_RxGrpSig[SignalId];
    /* SigType = RxGrpSigConstPtr->rxGrpSigFields.Type */
    SigType = Com_GetValue(RXGRPSIG,_TYPE,RxGrpSigConstPtr->rxGrpSigFields);
    GrpSigBuff_Index = RxGrpSigConstPtr->RxGrpSigBuff_Index;
    /*To avoid misra warning*/
    RxNewVal_GrpSig = 0;
    /* FC_VariationPoint_START */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
    RxNewVal_GrpSig_f64 = 0;
#endif
/* FC_VariationPoint_END */
    SchM_Enter_Com_RxGrpSigBuff();
    if(SigType != (uint8)COM_UINT8_N)
    {

        switch(SigType >> 1)
        {

        case 0x00:
            /* UINT08 signal */
            RxNewVal_GrpSig = (uint32)Com_RxGrpSigType_u8[GrpSigBuff_Index];
            break;

        case 0x01:
            /* UINT16 signal */
            RxNewVal_GrpSig = (uint32)Com_RxGrpSigType_u16[GrpSigBuff_Index] ;
            break;

        case 0x02:
            /* UINT32 signal */
            /* FC_VariationPoint_START */
        case (COM_FLOAT32 >> 1):
            /* FLOAT32 signal */
            /* FC_VariationPoint_END */
            RxNewVal_GrpSig = (uint32)Com_RxGrpSigType_u32[GrpSigBuff_Index] ;
            break;

        case 0x03:
            /*Boolean Signal*/
            RxNewVal_GrpSig =  (uint32)Com_RxGrpSigType_u8[GrpSigBuff_Index] ;

            break;
            /* FC_VariationPoint_START */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
    case (COM_FLOAT64 >> 1):
        /* FLOAT64 signal */
        RxNewVal_GrpSig_f64 =  (float64)Com_RxGrpSigType_f64[GrpSigBuff_Index] ;
        break;
#endif
/* FC_VariationPoint_END */
        default:
            break;

        }


        /* Copy Com_RxNewVal to the SignalDataPtr*/
        switch(SigType)
        {
        case COM_UINT8: *(uint8*)SignalDataPtr =  (uint8)RxNewVal_GrpSig;
        break;
        case COM_UINT16:*(uint16*)SignalDataPtr =  (uint16)RxNewVal_GrpSig;
        break;
        case COM_UINT32:*(uint32*)SignalDataPtr =  (uint32)RxNewVal_GrpSig;
        break;
        case COM_SINT8: *(sint8*)SignalDataPtr =  (sint8)RxNewVal_GrpSig;
        break;
        case COM_SINT16:*(sint16*)SignalDataPtr =  (sint16)RxNewVal_GrpSig;
        break;
        case COM_SINT32:*(sint32*)SignalDataPtr =  (sint32)RxNewVal_GrpSig;
        break;
        case COM_BOOLEAN:*(boolean*)SignalDataPtr =  (boolean)RxNewVal_GrpSig;
        break;
        /* FC_VariationPoint_START */
#ifdef COM_GRPSIGFLOAT32SUPP
        case COM_FLOAT32:
            /* Convert the 32 bit stream into float value */
           rba_BswSrv_MemCopy((float32 *)SignalDataPtr,&RxNewVal_GrpSig,4);
        break;
#endif /* COM_GRPSIGFLOAT32SUPP */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
        case COM_FLOAT64:*(float64*)SignalDataPtr =  (float64)RxNewVal_GrpSig_f64;
        break;
#endif
/* FC_VariationPoint_END */
        default:
            break;
        }
    }
    /*Else of Uint8[n] check */
    else
    {
        Com_ByteCopy((uint8*)SignalDataPtr,&(Com_RxGrpSigType_u8[GrpSigBuff_Index]),(uint32)RxGrpSigConstPtr->BitSize);
    }
    SchM_Exit_Com_RxGrpSigBuff();
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif




#if defined(COM_RX_SIGNALGROUP) && defined(COM_RxSigGrpInvalid)

/***************************************************************************************************
 Function name    : Com_ValidateRxSignalGroup
 Syntax           : void Com_ValidateRxSignalGroup(Com_RxIntSignalGroupIdType SignalGrpId, const uint8 *Src)
 Description      : Internal function for checking invalid values for given signal group
 Parameter        : SignalGrpId - Signal Group Id to be validated
                    Src         - IPdu buffer pointer
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint8,COM_CODE) Com_ValidateRxSignalGroup(VAR(Com_RxIntSignalGroupIdType, AUTOMATIC) SignalGrpId,P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Src)
                {

    Com_RxGrpSigConstPtrType RxGrpSigConstPtr; /* Local pointer to Rx GroupSignal static configuration */
    Com_RxSigGrpConstPtrType RxSigGrpConstPtr; /* Local pointer to Rx SignalGroup static configuration */
    VAR(uint16_least, AUTOMATIC) Idx_GrpSig_ui;
    VAR(uint32, AUTOMATIC) RxNewVal_GrpSig;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(uint8, AUTOMATIC) ValidateSigGrp_b;

    ValidateSigGrp_b = COM_SET;
    RxNewVal_GrpSig = 0;

    RxSigGrpConstPtr = &Com_RxSigGrp[SignalGrpId];
    RxGrpSigConstPtr= &Com_RxGrpSig[RxSigGrpConstPtr->FirstGrpSig_Index];
    for(Idx_GrpSig_ui = (uint32)RxSigGrpConstPtr->No_Of_GrpSig; Idx_GrpSig_ui !=0;Idx_GrpSig_ui--)
    {
        ConstByteValue_u8 = RxGrpSigConstPtr->rxGrpSigFields;
        /* if(RxGrpSigConstPtr->rxGrpSigFields.GrpSigInvalid != COM_NONE) */
        if(Com_GetValue(RXGRPSIG,_INVACTION,ConstByteValue_u8) != COM_NONE)
        {
            VAR(uint8, AUTOMATIC) SigType;
            /* SigType = RxGrpSigConstPtr->rxGrpSigFields.Type */
            SigType = Com_GetValue(RXGRPSIG,_TYPE,ConstByteValue_u8);
            /*Unpack the group signal value */
            if(SigType == (uint8)COM_UINT8_N)
            {
                RxNewVal_GrpSig = Com_UnpackOpaqueSignal(RxGrpSigConstPtr->Bit_Pos ,RxGrpSigConstPtr->BitSize,Src);
            /* FC_VariationPoint_START */
            }
            else if(SigType == COM_FLOAT64)
            {
            /* FC_VariationPoint_END */
                /* Do nothing */
            }
            else
            {
                /*     RxNewVal_GrpSig = Com_UnpackSignal((uint8)Com_GetValue(RXGRPSIG,_ENDIANESS,ConstByteValue_u8),
                        RxGrpSigConstPtr->Bit_Pos ,RxGrpSigConstPtr->BitSize,
                        Src); */
                RxNewVal_GrpSig = Com_UnpackSignal((uint8)Com_GetValue(RXGRPSIG,_ENDIANESS,ConstByteValue_u8),
                        RxGrpSigConstPtr->Bit_Pos ,RxGrpSigConstPtr->BitSize,
                        Src);
            }

            /* The fact that this function is called indicates that invalid value is configured for
             * one of the group signal
             */
            /* Sign Extension if the signal is of Negative */
            if(((SigType & 0x01) == 0x01)  /* check Sign type */
                    &&  ((RxNewVal_GrpSig & (uint32)(1<<((RxGrpSigConstPtr->BitSize) - 1)))!=0)
            )
            {
                RxNewVal_GrpSig = Com_PerformSignExtension(RxNewVal_GrpSig,RxGrpSigConstPtr->BitSize);

            }
            /* For Float signals the invalid value is type casted to UNIT32 before comparing */
/* FC_VariationPoint_START */
            if ((RxGrpSigConstPtr->DataInvalid_Val == RxNewVal_GrpSig) && (SigType != COM_FLOAT64))
/* FC_VariationPoint_END */
            {
                ConstByteValue_u8 = RxSigGrpConstPtr->rxSignalGrpFields;
                /* if ( RxSigGrpConstPtr->rxSignalGrpFields.GrpSigInvalid == (uint8)COM_REPLACE) */
                if ( Com_GetValue(RXSIGGRP,_INVACTION,ConstByteValue_u8) == (uint8)COM_REPLACE)
                {
                    /* ReplaceValue */
                    /*  set the flag to Replace all the Group Signals(Com_RxNewVal_GrpSig) which is under
                 the same Signal Group with Initial value */
                    ValidateSigGrp_b = (uint8)COM_REPLACE_TO_INIT;
                }
#ifdef COM_RxSigGrpInvalidNotify
                else
                {
                    Com_RxSigGrpRamPtrType RxSigGrpRamPtr;     /* Local pointer to Rx SignalGroup status structure */
                    /* group signal with invalid value is detected,signal group data should be discarded */
                    RxSigGrpRamPtr = &Com_RxSignalGrpFlag[SignalGrpId];
                    /* If invalid action is NOTIFY */
                    /* Check for invalid notification, only if SigGrpNotify_Flag is TRUE ie invalid notifcation
                     * function not called yet..
                     * The invalid notification function should be called only once for signal group
                     */
                    ValidateSigGrp_b = (uint8)COM_RESET;
                    /* if(RxSigGrpRamPtr ->rxSigGrpRAMFields.SigGrpNotify_Flag != COM_FALSE) */
                    if((Com_GetRamValue(RXSIGGRP,_SIGNOTIF,RxSigGrpRamPtr ->rxSigGrpRAMFields) != (uint8)COM_FALSE))
                    {
                        /* RxSigGrpRamPtr ->rxSigGrpRAMFields.SigGrpNotify_Flag = COM_FALSE */
                        Com_SetRamValue(RXSIGGRP,_SIGNOTIF,RxSigGrpRamPtr ->rxSigGrpRAMFields,(uint8)COM_FALSE);

                        /* Call Invalid notification for the whole Signal Group as soon as the
                         * first group signal with invalid value is encountered
                         */
                        if(RxSigGrpConstPtr->DataInvalid_Indication_Cbk != NULL_PTR)
                        {
                            RxSigGrpConstPtr->DataInvalid_Indication_Cbk();
                        }
                    }
                }
#endif /* #ifdef COM_RxSigGrpInvalidNotify */
                /* Break out of the for loop, as no more processing of group signals is required  */
                break;
            }

        }
        RxGrpSigConstPtr++;
    }
    return(ValidateSigGrp_b);

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #if defined(COM_RX_SIGNALGROUP) && defined(COM_RxSigGrpInvalid) */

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
* AR40.15.2.0; 0     04.12.2014 BSH4KOR
*   CSCRM00690795	[FrIf] Fr_GeneralTypes limits FlexRay to 256 PDUs so extend to
*    uint16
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
* AR40.10.0.0; 3     01.01.2014 KHS4KOR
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
