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
* $Name______:Com_TxChangeMode$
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
 Function name    : Com_TxChangeMode
 Syntax           : void Com_TxChangeMode(Com_IpduIdType TxIpduId)
 Description      : Internal function used for Transmission Mode Selector
 Parameter        : TxIpduId
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void,COM_CODE) Com_TxChangeMode(VAR(Com_IpduIdType, AUTOMATIC) TxIpduId)
{
    Com_TxIpduConstPtrType TxIPduConstPtr; /* Local pointer to hold the address of Tx ipdu static configuration */
    VAR(uint8, AUTOMATIC) LatestTransMode_u8;
    VAR(boolean, AUTOMATIC) Mode;
    Com_TxIpduRamPtrType TxIpduRamPtr; /* Local pointer to hold the address of the Tx ipdu status structure */

#ifdef COM_TxFilters
    Com_TxSigConstPtrType TxSigConstPtr; /* Local pointer to Tx signal static configuration */
    Com_TxSigRamPtrType TxSigRamPtr;     /* Local pointer to Tx signal status structure */
    VAR(uint16_least, AUTOMATIC) Index_ui;
    VAR(uint32, AUTOMATIC) TxNewVal;
    VAR(boolean, AUTOMATIC) Filter_Val;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(uint8, AUTOMATIC) FilterAlg_u8;  /* Filter type */
    VAR(uint8, AUTOMATIC) Type;   /* Signal Type */
#ifdef COM_TX_SIGNALGROUP
    Com_TxSigGrpConstPtrType    TxSigGrpConstPtr;     /* Local pointer to Tx SignalGroup static configuration */
    Com_TxGrpSigConstPtrType    TxGrpSigConstPtr;    /* Local pointer to Tx GroupSignal static configuration */
    VAR(uint16_least, AUTOMATIC) GrpSig_Index_ui;
    VAR(Com_TxGrpSigBuffIndexType, AUTOMATIC) GrpSigBuff_Index;
    Com_TxGrpSigRamPtrType TxGrpSigRamPtr;  /* Local pointer to Tx GroupSignal status structure */
#endif /* #ifdef COM_TX_SIGNALGROUP */
#endif /* #ifdef COM_TxFilters */

    /* Initialise Mode as TRUE, it could be the most probable case*/
    Mode = COM_TRUE;
    TxIPduConstPtr = &Com_TxIpdu[TxIpduId];
    TxIpduRamPtr = &Com_TxIpduRam_s[TxIpduId];
    TxIpduRamPtr->Com_TMSTrueCounter_u8 = 0;


#ifdef COM_TxFilters
    TxNewVal = 0;
#endif
    /* Call Filter for all signals and Group Signals in the IPDU */
#ifdef COM_TxFilters
    /* Only the first byte of txIPduFields is needed */
    ConstByteValue_u8 = (uint8)TxIPduConstPtr->txIPduFields;
    /* Check if Transmission Mode switch is possible by signal filter mechanism */
    /* if (TxIPduConstPtr->txIPduFields.FilterEvalReq != 0) */
    if (Com_GetValue(TXIPDU,_FILTEREVALREQ,ConstByteValue_u8) != 0 )
    {
        /* First check for the Signals */
        TxSigConstPtr = &Com_TxSig[TxIPduConstPtr->TxSigId_Index];
        TxSigRamPtr = &Com_TxSignalFlag[TxIPduConstPtr->TxSigId_Index];
        for(Index_ui = (uint32)TxIPduConstPtr->No_Of_Sig_Ref; Index_ui != 0; Index_ui--)
        {
            ConstByteValue_u8 = TxSigConstPtr->txSignalFields;
            /* FilterAlg_u8 = TxSigConstPtr->txSignalFields.FilterAlgorithm; */
            FilterAlg_u8 = Com_GetValue(TXSIG,_FILTRALG,ConstByteValue_u8);

            /* Check if the filter is configured, NOTE: If filter is not configured, then the Value will be COM_ALWAYS
                in the configuration and this means that the signal will not contribute to TMS calculation */
            if(FilterAlg_u8 != (uint8)COM_NOTCONFIGURED)
            {
                ConstByteValue_u8 = TxSigConstPtr->General;
                /*     Type = TxSigConstPtr->General.Type; */
                Type = Com_GetValue(GEN,_TYPE,ConstByteValue_u8);

                if(Type != (uint8)COM_UINT8_N)
                {
                    /* TxNewVal = Com_UnpackSignal(TxSigConstPtr->General.Endianess,TxSigConstPtr->Bit_Pos,TxSigConstPtr->BitSize,
                            TxIPduConstPtr ->BuffPtr); */
                    TxNewVal = Com_UnpackSignal(Com_GetValue(GEN,_ENDIANESS,ConstByteValue_u8),TxSigConstPtr->Bit_Pos,TxSigConstPtr->BitSize,
                            TxIPduConstPtr ->BuffPtr);

                    /* where Com_TxIpdu[Com_TxSig[*(Ipdu_Sig+i)].IpduRef]->BuffPtr is the address of IPDU buffer */
                }
                else
                {
                    TxNewVal = 0;
                    /*This variable will not be checked in Com_Filter, as the Algorithm for Uint8[n] will be only
                        ALWAYS or NEVER */
                }
                /* The last parameter is Information from where the call to Com_Filter happens */
                /* NOTE on last parameter:
                 * 1.Currently the values for the parameter callContext_u8 are COM_TRUE/COM_FALSE
                 * 2.It is used only for filter ONE_EVERYN */
                Filter_Val = Com_Filter(TxNewVal,FilterAlg_u8 , TxSigConstPtr->Filter_Index,COM_FALSE);
                if (Filter_Val != COM_FALSE)
                {
                    /* Increment TRUE counter , based on filter condition */
                    TxIpduRamPtr ->Com_TMSTrueCounter_u8++;
                }
                /* Store the latest filter state of the signal */
                /* TxSigRamPtr->txSigRAMFields.SigTxChangeMode = Filter_Val */
                Com_SetRamValue(TXSIG,_SIGCHNGMODE,TxSigRamPtr->txSigRAMFields,Filter_Val);
            }
            TxSigConstPtr++;
            TxSigRamPtr++ ;
        }

#ifdef COM_TX_SIGNALGROUP

        /* Secondly check for Group Signals */
        /* For Selection of the transmission mode the Group signals shall be treated as normal signals */
        TxSigGrpConstPtr = &Com_TxSigGrp[TxIPduConstPtr->FirstTxSigGrp_Index];
        for(Index_ui = (uint32)TxIPduConstPtr->No_Of_SigGrp_Ref; Index_ui!= 0 ; Index_ui--)
        {
            /* if (TxSigGrpConstPtr->txSignalGrpFields.FilterEvalReq != 0) */
            if(Com_GetValue(TXSIGGRP,_FILTEREVALREQ,TxSigGrpConstPtr->txSignalGrpFields) != 0)
            {

                /* Now check for each Group Signal of this signal group */
                TxGrpSigRamPtr = &Com_TxGrpSignalFlag[TxSigGrpConstPtr->FirstGrpSig_Index];
                TxGrpSigConstPtr = &Com_TxGrpSig[TxSigGrpConstPtr->FirstGrpSig_Index];
                for(GrpSig_Index_ui = (uint32)TxSigGrpConstPtr->No_Of_GrpSig;
                        GrpSig_Index_ui != 0; GrpSig_Index_ui--)
                {
                    /* Check if the filter is configured, NOTE: If filter is not configured,
                    then the Value will be COM_ALWAYS in the configuration */
                    if(TxGrpSigConstPtr->Filter_Algo != (uint8)COM_NOTCONFIGURED)
                    {
                        ConstByteValue_u8 = TxGrpSigConstPtr->txGrpSigFields;
                        /*     Type = TxGrpSigConstPtr->txGrpSigFields.Type; */
                        Type = Com_GetValue(TXGRPSIG,_TYPE,ConstByteValue_u8);
                        if(Type != (uint8)COM_UINT8_N)
                        {
                            GrpSigBuff_Index = TxGrpSigConstPtr->TxGrpSigBuff_Index;

                            switch(Type >> 1)
                            {
                            case 0x00:
                                /* UINT08 signal */
                                TxNewVal = (uint32)Com_TxGrpSigType_u8[GrpSigBuff_Index];
                                break;

                            case 0x01:
                                /* UINT16 signal */
                                TxNewVal = (uint32)Com_TxGrpSigType_u16[GrpSigBuff_Index] ;
                                break;

                            case 0x02:
                                /* UINT32 signal */
                                TxNewVal = Com_TxGrpSigType_u32[GrpSigBuff_Index] ;
                                break;

                            case 0x03:
                                /*Boolean Signal*/
                                TxNewVal =  (uint32)Com_TxGrpSigType_u8[GrpSigBuff_Index] ;

                                break;

                            default:
                                break;

                            }

                        }
                        else
                        {
                            TxNewVal = 0;
                        }
                        /* The last parameter is Information from where the call to Com_Filter happens */
                        /* NOTE on last parameter:
                         * 1.Currently the values for the parameter callContext_u8 are COM_TRUE/COM_FALSE
                         * 2.It is used only for filter ONE_EVERYN */
                        Filter_Val = Com_Filter(TxNewVal, TxGrpSigConstPtr->Filter_Algo,
                                TxGrpSigConstPtr->Filter_Index,COM_FALSE);


                        if (Filter_Val != COM_FALSE)
                        {
                            /* Increment TRUE counter , based on filter condition */
                            TxIpduRamPtr ->Com_TMSTrueCounter_u8++;
                        }
                        /* Store the latest filter state of the signal */
                        /* TxGrpSigRamPtr->txGrpSigRAMFields.SigTxChangeMode = Filter_Val */
                        Com_SetRamValue(TXGRPSIG,_SIGCHNGMODE,TxGrpSigRamPtr->txGrpSigRAMFields,Filter_Val);
                    }
                    TxGrpSigConstPtr++;
                    TxGrpSigRamPtr++;
                }
            }

            TxSigGrpConstPtr++;
        }
#endif /*COM_TX_SIGNALGROUP*/
        if (TxIpduRamPtr ->Com_TMSTrueCounter_u8 != 0)
        {
            /* If any signal/signal group evaluates filter as TRUE, then TM TRUE is selected for IPDU */
            Mode = COM_TRUE;
        }
        else
        {
            /* If all signal/signal group evaluates filter as FALSE, then TM FALSE is selected for IPDU */
            Mode = COM_FALSE;
        }
    }
#endif /*COM_TxFilters*/

    /* If a change of the TMS causes a change of the transmission mode for one I-PDU, the timer for the cycle
    time of the periodic and the Mixed Tx Mode shall be retstarted */

    /* Update the TxModeState with the Mode */
    /* TxIpduRamPtr->Com_TransMode.TxModeState = Mode */
    Com_SetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode,(uint8)Mode);

    /* Update the CurrentTxModePtr */
    /*Com_SetCurrentTxModePtr(TxIpduRamPtr,TxIPduConstPtr,TxIPduConstPtr->txIPduFields.TMSCalclation,Mode)*/
    Com_SetCurrentTxModePtr(TxIpduRamPtr,TxIPduConstPtr,Com_GetValue(TXIPDU,_TMS,TxIPduConstPtr->txIPduFields),Mode);

    /* Update the Com_LatestTransMode[TxIpduId] */
    /* TxIpduRamPtr->Com_TransMode.LatestTransMode = TxIpduRamPtr->CurrentTxModePtr->Mode */
    Com_SetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode,TxIpduRamPtr->CurrentTxModePtr->Mode);
    LatestTransMode_u8 = TxIpduRamPtr->CurrentTxModePtr->Mode;

    /* Reset the timers */
    /* This check is equivalent to
     * if(((LatestTransMode_u8 == COM_TXMODE_PERIODIC) ||
     *    (LatestTransMode_u8 == COM_TXMODE_MIXED)) )
     */
    if(LatestTransMode_u8 & COM_TXMODE_MIXED)
    {
        /*The function may be interrupted by Com_MainFunctionTx().This will lead to inconsistant data in Com_MainFunctionTx()
          So Interrupt is locked here.*/
        TxIpduRamPtr ->Com_Tick_Tx = Com_UpdateComTickTx_TMS(TxIpduRamPtr->CurrentTxModePtr);
        /*Below Initialize is done if Com_TxChangeMode() is called by Ipdu_GroupStart()*/
        TxIpduRamPtr ->Com_n_Tick_Tx = 0;
        /*This means there is no n Transmission, This will be updated in Com_SendSignal()and Com_SendSignalGroup()*/
        TxIpduRamPtr ->Com_n = 0;
        /* FC_VariationPoint_START */
#ifdef COM_MIXEDPHASESHIFT
        Com_SetRamValue(TXIPDU,_MIXEDPHASESHIFT,TxIpduRamPtr->Com_TransMode,(uint8)TxIpduRamPtr->CurrentTxModePtr->MixedPhaseShift);
#endif /* #ifdef COM_MIXEDPHASESHIFT */
        /* FC_VariationPoint_END */

    }
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/***************************************************************************************************
 Function name    : Com_SigTxChangeMode
 Syntax           : boolean Com_SigTxChangeMode(Com_IpduIdType TxIpduId, uint16 SignalId, uint32 TxNewVal, boolean IsSignalGroup)
 Description      : This function evaluates the current TMS of the IPDU, based on the corresponding signal or signal group which is updated.
 Parameter        : TxIpduId -> Id of the Tx ipdu
                  : SignalId -> Id of the signal
                  : TxNewVal -> New signal value
                  : IsSignalGroup -> boolean to check whether it is an SignalGroup or not
 Return value     : COM_TRUE/COM_FALSE
 ***************************************************************************************************/


#ifdef COM_TxFilters
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(boolean,COM_CODE) Com_SigTxChangeMode(VAR(Com_IpduIdType, AUTOMATIC) TxIpduId,VAR(uint16, AUTOMATIC) SignalId,VAR(uint32, AUTOMATIC) TxNewVal,VAR(boolean, AUTOMATIC) IsSignalGroup )
                                                                                        {
    Com_TxIpduConstPtrType TxIPduConstPtr;    /* Local pointer to Tx ipdu static configuration */
    Com_TxIpduRamPtrType TxIpduRamPtr;      /* Local pointer to Tx ipdu dynamic configuration */
    Com_TxSigConstPtrType   TxSigConstPtr;  /* Local pointer to Tx signal static configuration */
    Com_TxSigRamPtrType TxSigRamPtr;        /* Local pointer to Tx signal dynamic configuration */
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    VAR(boolean, AUTOMATIC) sig_TMSState;
    VAR(boolean, AUTOMATIC) ReturnValue;
    VAR(boolean, AUTOMATIC) Mode;

#ifdef COM_TX_SIGNALGROUP
    Com_TxGrpSigRamPtrType TxGrpSigRamPtr;        /* Local pointer to Tx GroupSignal dynamic configuration */
    Com_TxSigGrpConstPtrType TxSigGrpConstPtr;  /* Local pointer to Tx SignalGroup static configuration */
    Com_TxGrpSigConstPtrType TxGrpSigConstPtr;  /* Local pointer to Tx GroupSignal static configuration */
    VAR(uint32, AUTOMATIC) TxNewVal_GrpSig;
    VAR(Com_TxGrpSigBuffIndexType, AUTOMATIC) GrpSigBuff_Index;
    VAR(uint16_least, AUTOMATIC) GrpSig_Index_ui;
    VAR(uint8, AUTOMATIC) Type;
#endif /* #ifdef COM_TX_SIGNALGROUP */


    Mode = COM_FALSE;
    ReturnValue = COM_FALSE;
#ifdef COM_TX_SIGNALGROUP
    TxNewVal_GrpSig = 0;
#endif


    if(SignalId){} /*Unused parameter*/
    if(TxNewVal){} /*Unused parameter*/
    if(IsSignalGroup){} /*Unused parameter*/

    TxIpduRamPtr = &Com_TxIpduRam_s[TxIpduId];
    TxIPduConstPtr = &Com_TxIpdu[TxIpduId];
    /* Call Filter for all signals and Group Signals in the IPDU */
    SchM_Enter_Com_TxIpduProtArea(SIGTXCHANGEMODE);
#ifdef COM_TX_SIGNALGROUP
    if(IsSignalGroup == COM_TRUE)
    {

        TxSigGrpConstPtr = &Com_TxSigGrp[SignalId];
        /*Get the Bit field Byte value*/
        ConstByteValue_u8 = TxSigGrpConstPtr->txSignalGrpFields;
        TxGrpSigRamPtr = &Com_TxGrpSignalFlag[TxSigGrpConstPtr->FirstGrpSig_Index];
        TxGrpSigConstPtr = &Com_TxGrpSig[TxSigGrpConstPtr->FirstGrpSig_Index];
        for(GrpSig_Index_ui = (uint32)TxSigGrpConstPtr->No_Of_GrpSig; GrpSig_Index_ui !=0 ; GrpSig_Index_ui-- )
        {
            /* Check if the filter is configured, NOTE: If filter is not configured,
            then the Value will be COM_ALWAYS in the configuration */
            if((TxGrpSigConstPtr->Filter_Algo != (uint8)COM_NOTCONFIGURED) && (TxGrpSigConstPtr->Filter_Algo > COM_NEVER))
            {
                ConstByteValue_u8 = TxGrpSigConstPtr->txGrpSigFields;
                /*     Type = TxGrpSigConstPtr->txGrpSigFields.Type; */
                Type = Com_GetValue(TXGRPSIG,_TYPE,ConstByteValue_u8);
                if(Type != (uint8)COM_UINT8_N)
                {
                    GrpSigBuff_Index = TxGrpSigConstPtr->TxGrpSigBuff_Index;

                    switch(Type >> 1)
                    {
                    case 0x00:
                        /* UINT08 signal */
                        TxNewVal_GrpSig = (uint32)Com_TxGrpSigType_u8[GrpSigBuff_Index];
                        break;

                    case 0x01:
                        /* UINT16 signal */
                        TxNewVal_GrpSig = (uint32)Com_TxGrpSigType_u16[GrpSigBuff_Index] ;
                        break;

                    case 0x02:
                        /* UINT32 signal */
                        TxNewVal_GrpSig = Com_TxGrpSigType_u32[GrpSigBuff_Index] ;
                        break;

                    case 0x03:
                        /*Boolean Signal*/
                        TxNewVal_GrpSig =  (uint32)Com_TxGrpSigType_u8[GrpSigBuff_Index] ;

                        break;

                    default:
                        break;

                    }
                }
                else
                {
                    TxNewVal_GrpSig = 0;
                }
                /* The last parameter is Information from where the call to Com_Filter happens */
                /* NOTE on last parameter:
                 * 1.Currently the values for the parameter callContext_u8 are COM_TRUE/COM_FALSE
                 * 2.It is used only for filter ONE_EVERYN */
                sig_TMSState = Com_Filter(TxNewVal_GrpSig, TxGrpSigConstPtr->Filter_Algo,
                        TxGrpSigConstPtr->Filter_Index,COM_TRUE);

                /* Update TMS TRUE counter , only if filter state of the signal changes.
                 * Otherwise, TMS TRUE counter value remains unchanged.
                 */
                /* if(TxGrpSigRamPtr->txGrpSigRAMFields.SigTxChangeMode != sig_TMSState) */
                if (Com_GetRamValue(TXGRPSIG,_SIGCHNGMODE,TxGrpSigRamPtr->txGrpSigRAMFields)!= (uint8)sig_TMSState)
                {
                    if (sig_TMSState != COM_FALSE)
                    {
                        /* Signal has changed from FALSE to TRUE, hence increment TMS TRUE counter */
                        TxIpduRamPtr ->Com_TMSTrueCounter_u8++;
                    }
                    else
                    {
                        /* Signal has changed from TRUE to FALSE, hence decrement TMS TRUE counter */
                        TxIpduRamPtr ->Com_TMSTrueCounter_u8--;
                    }
                    /* TxGrpSigRamPtr->txGrpSigRAMFields.SigTxChangeMode = sig_TMSState */
                    Com_SetRamValue(TXGRPSIG,_SIGCHNGMODE,TxGrpSigRamPtr->txGrpSigRAMFields,sig_TMSState);
                }
            }
            TxGrpSigConstPtr++;
            TxGrpSigRamPtr++;
        }
    }
    else
#endif /*COM_TX_SIGNALGROUP*/
    {
        TxSigRamPtr = &Com_TxSignalFlag[SignalId];
        TxSigConstPtr = &Com_TxSig[SignalId];
        ConstByteValue_u8 = TxSigConstPtr->txSignalFields;
        /* if(TxSigConstPtr->txSignalFields.FilterAlgorithm > (uint8)COM_NEVER) */
        if(Com_GetValue(TXSIG,_FILTRALG,ConstByteValue_u8) > (uint8)COM_NEVER)
        {
            /* Evaluate current filter state of the signal */
            /* The last parameter is Information from where the call to Com_Filter happens */
            /* NOTE on last parameter:
             * 1.Currently the values for the parameter callContext_u8 are COM_TRUE/COM_FALSE
             * 2.It is used only for filter ONE_EVERYN */
            /*     sig_TMSState = Com_Filter(TxNewVal, TxSigConstPtr->txSignalFields.FilterAlgorithm,
                    TxSigConstPtr->Filter_Index,COM_TRUE); */
            sig_TMSState = Com_Filter(TxNewVal, Com_GetValue(TXSIG,_FILTRALG,ConstByteValue_u8),
                    TxSigConstPtr->Filter_Index,COM_TRUE);
            /* Update TMS TRUE counter , only if filter state of the signal changes.
             * Otherwise, TMS TRUE counter value remains unchanged.
             */
            /* if(TxSigRamPtr->txSigRAMFields.SigTxChangeMode != sig_TMSState) */
            if (Com_GetRamValue(TXSIG,_SIGCHNGMODE,TxSigRamPtr->txSigRAMFields)!= (uint8)sig_TMSState)
            {
                if (sig_TMSState != COM_FALSE)
                {
                    /* Signal has changed from FALSE to TRUE, hence increment TMS TRUE counter */
                    TxIpduRamPtr ->Com_TMSTrueCounter_u8++;
                }
                else
                {
                    /* Signal has changed from TRUE to FALSE, hence decrement TMS TRUE counter */
                    TxIpduRamPtr ->Com_TMSTrueCounter_u8--;
                }
                /* Update the latest filter state of the signal, if the signal filter state changes */
                /* TxSigRamPtr->txSigRAMFields.SigTxChangeMode = sig_TMSState */
                Com_SetRamValue(TXSIG,_SIGCHNGMODE,TxSigRamPtr->txSigRAMFields,sig_TMSState);

            }
        }

    }

    if (TxIpduRamPtr ->Com_TMSTrueCounter_u8 != 0)
    {
        /* After evaluating filter for current signal/signal group, check if one of the signal/signal group filter
         * state is TRUE
         * Otherwise init value for Mode ie COM_FALSE is used
         */
        Mode = COM_TRUE;
    }

    /* if(TxIpduRamPtr->Com_TransMode.TxModeState != Mode) */
    if((Com_GetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode) != Mode))
        /*If there is a Mode change detected for the IPdu */
    {

        ReturnValue = COM_TRUE;
        /* Update the Com_TxModeState with the Mode */
        /* TxIpduRamPtr->Com_TransMode.TxModeState = Mode */
        Com_SetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode,(uint8)Mode);

        /* Update the CurrentTxModePtr */
        /*Com_SetCurrentTxModePtr(TxIpduRamPtr,TxIPduConstPtr,TxIPduConstPtr->txIPduFields.TMSCalclation,Mode)*/
        Com_SetCurrentTxModePtr(TxIpduRamPtr,TxIPduConstPtr,Com_GetValue(TXIPDU,_TMS,TxIPduConstPtr->txIPduFields),Mode);
        /* TxIpduRamPtr->Com_TransMode.LatestTransMode = TxIpduRamPtr->CurrentTxModePtr->Mode */
        Com_SetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode,TxIpduRamPtr->CurrentTxModePtr->Mode);

        /* Note: Timer update because of mode change happens in Com_sendIpdu */
        /* FC_VariationPoint_START */
#ifdef COM_MIXEDPHASESHIFT
        /* Initialise MixedPhaseShift state, when IPdu tx mode is calculated in Com_IPduGroupStart() */
        Com_SetRamValue(TXIPDU,_MIXEDPHASESHIFT,TxIpduRamPtr->Com_TransMode,(uint8)TxIpduRamPtr->CurrentTxModePtr->MixedPhaseShift);
#endif /* #ifdef COM_MIXEDPHASESHIFT */
        /* FC_VariationPoint_END */
    }
    SchM_Exit_Com_TxIpduProtArea(SIGTXCHANGEMODE);
    return(ReturnValue);
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #ifdef COM_TxFilters */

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
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   CSCRM00759293	[CUBAS_Com]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00765398	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00719929	[COM 4.0]No immediate Com_IpduSend for EventSignals
*   CSCRM00765014	Com4.0: Fix Errata 4455 --> CSCRM00764822
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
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
* AR40.8.0.0; 1     10.07.2013 KHS4KOR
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
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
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
