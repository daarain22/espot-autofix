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
* $Name______:com_IpduBuffToShadowBuff$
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

#ifdef COM_RX_SIGNALGROUP
/***************************************************************************************************
 Function name    : Com_IpduBuffToSecondBuff
 Syntax           : void Com_IpduBuffToSecondBuff(P2CONST(Com_RxSigGrpType, AUTOMATIC, COM_APPL_CONST) ptr ,const uint8 *Buffer,VAR(uint8,AUTOMATIC)ValidateSigGrp_b)
 Description      : Internal function used for copying the signal group contents from IPdu buffer to second buffer
 Parameter        : ptr -> Rx Signal group ptr
                  : Buffer -> Address where the data is available
                  : ValidateSigGrp_b -> Flag to tell if the group signal value shoould be Initi value/received value in Buff
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/* Copy the signal group contents from IPdu buffer to second buffer */
/* MISRA RULE 81 VIOLATION: changing to cont not required */
FUNC(void, COM_CODE) Com_IpduBuffToSecondBuff(P2CONST(Com_RxSigGrpType, AUTOMATIC, COM_APPL_CONST) ptr ,P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Buffer,VAR(uint8,AUTOMATIC)ValidateSigGrp_b)
{
    Com_RxGrpSigConstPtrType RxGrpSigConstPtr; /* Local pointer to hold the address of Rx GroupSignal static configuration */
    VAR(uint8, AUTOMATIC) Type;  /* Type of the signal */
    VAR(uint16_least, AUTOMATIC) index_ui;

    RxGrpSigConstPtr = &Com_RxGrpSig[ptr->FirstGrpSig_Index];

    /* As the lock is around the loop for all the group signals the Interrupt locking time can vary*/
    SchM_Enter_Com_RxGrpSigSecBuff();
    for (index_ui =  (uint32)ptr->No_Of_GrpSig; index_ui != 0; index_ui--)
    {
        /* Type = RxGrpSigConstPtr->rxGrpSigFields.Type */
        Type = Com_GetValue(RXGRPSIG,_TYPE,RxGrpSigConstPtr->rxGrpSigFields);

        if(Type != (uint8)COM_UINT8_N)
        {
        /* FC_VariationPoint_START */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
            if(Type == COM_FLOAT64)
            {
                float64 RxNewVal_f64;
                if(ValidateSigGrp_b != COM_REPLACE_TO_INIT)
                {
                    /*     RxNewVal_f64 = Com_UnPackFloatSignal(RxGrpSigConstPtr->rxGrpSigFields.Endianess,RxGrpSigConstPtr->Bit_Pos,Buffer); */
                    RxNewVal_f64 = Com_UnPackFloatSignal(Com_GetValue(RXGRPSIG,_ENDIANESS,RxGrpSigConstPtr->rxGrpSigFields),
                            RxGrpSigConstPtr->Bit_Pos,Buffer);
                }
                else
                {
                    RxNewVal_f64 = Com_getfloat64InitValue(RxGrpSigConstPtr->Init_Val);
                }
                Com_SecondRxGrpSigType_f64[RxGrpSigConstPtr->RxGrpSigBuff_Index] = RxNewVal_f64;
            }
            else
#endif
            {
            /* FC_VariationPoint_END */
                VAR(uint32,AUTOMATIC) RxGrpSig_NewVal;
                /* Group signal is VALID,copy data from IPdu buffer */
                if(ValidateSigGrp_b != COM_REPLACE_TO_INIT)
                {
                    /* RxGrpSig_NewVal = Com_UnpackSignal(RxGrpSigConstPtr->rxGrpSigFields.Endianess,RxGrpSigConstPtr->Bit_Pos,RxGrpSigConstPtr->BitSize,
                            Buffer); */
                    RxGrpSig_NewVal = Com_UnpackSignal(Com_GetValue(RXGRPSIG,_ENDIANESS,RxGrpSigConstPtr->rxGrpSigFields),RxGrpSigConstPtr->Bit_Pos,RxGrpSigConstPtr->BitSize,
                            Buffer);

                    /* Sign Extension if the signal is of Negative (Check RxGrpSig_NewVal)
                     this is performed before hand so that the values are sign extended and properly obtained while reading */
                    if(Type&0x1)
                    {
                        if(((RxGrpSig_NewVal & (uint32)(1<<(RxGrpSigConstPtr->BitSize - 1)))!=0))
                        {
                            RxGrpSig_NewVal = Com_PerformSignExtension(RxGrpSig_NewVal,RxGrpSigConstPtr->BitSize);
                        }
                    }
                }
                else
                {
                    /*Group signal is Invalid,hence copy Init value */
                    RxGrpSig_NewVal = RxGrpSigConstPtr->Init_Val;
                }
                /* Now copy corresponding Group signal buffer with the received value*/
                Com_UpdateRxGroupSignalSecondBuffer(RxGrpSigConstPtr,RxGrpSig_NewVal);
            }
            /* FC_VariationPoint_START */
        }
        /* FC_VariationPoint_END */
        else
        {

            /* Group signal is VALID,copy data from IPdu buffer */
            if(ValidateSigGrp_b != COM_REPLACE_TO_INIT)
            {
                Com_ByteCopy(&Com_SecondRxGrpSigType_u8[RxGrpSigConstPtr->RxGrpSigBuff_Index],
                        (Buffer +(RxGrpSigConstPtr->Bit_Pos >> 3)),RxGrpSigConstPtr->BitSize);
            }
            /* The group signal is INVALID and replace action with Initial value is to be done  */
            else
            {
                Com_UpdateRxGroupSignalSecondBuffer(RxGrpSigConstPtr,RxGrpSigConstPtr->Init_Val);
            }
        }

        RxGrpSigConstPtr++;
    }
    SchM_Exit_Com_RxGrpSigSecBuff();

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #ifdef COM_RX_SIGNALGROUP */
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00514078 Fix the defect CSCRM00514007
*   CSCRM00491200 [Com40] Optimize critical sections
*   CSCRM00504738 [ComStd-AR40]Use of service lib functions instead of own 
*   implementations
* 
* $
*********************************************************************************************************
</BASDKey>*/
