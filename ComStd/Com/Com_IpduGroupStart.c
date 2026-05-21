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
* $Name______:Com_IpduGroupStart$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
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

    static INLINE FUNC(void, COM_CODE) Com_RxIPduStart(VAR(Com_IpduIdType, AUTOMATIC) IpduId,VAR(boolean, AUTOMATIC) Initialize);


    static INLINE FUNC(void, COM_CODE) Com_TxIPduStart(VAR(Com_IpduIdType, AUTOMATIC) IpduId,VAR(boolean, AUTOMATIC) Initialize);

/***************************************************************************************************
 Function name    : Com_IpduGroupControl
 Syntax           : void FUNC(void, COM_CODE) Com_IpduGroupControl( VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector, VAR(boolean, AUTOMATIC) initialize )
 Description      : Service for controlling the Ipdu groups
 Parameter        : Com_IpduGroupVector -> I-PDU group vector containing the activation state (stopped = 0/ started = 1) for all I-PDU groups.
                  : Initialize -> flag to request initialization of the I-PDUs which are newly started
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_IpduGroupControl( VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector, VAR(boolean, AUTOMATIC) initialize )
{

    P2CONST(Com_IpduIdType, AUTOMATIC, COM_APPL_CONST) IPduRefPtr;
    VAR(uint16, AUTOMATIC) Index_u8;
    VAR(uint8, AUTOMATIC) ByteVal_u8;
    VAR(Com_IpduGroupIdType, AUTOMATIC) IpduGrpId_u16;
    VAR (uint8,AUTOMATIC) BitOffset_u8;
    VAR (uint16,AUTOMATIC) NoofPdus_u16;
    VAR (boolean, AUTOMATIC) PduGrp_Status_b;
    Com_IPduGrpConstPtrType IPduGrpConstPtr; /* Local pointer to Ipdu Group static configuration */
    Com_TxIpduRamPtrType TxIPduRamPtr;       /* Local pointer to Tx Ipdu dynamic configuration */
    Com_RxIpduRamPtrType RxIPduRamPtr;       /* Local pointer to Rx Ipdu dynamic configuration */



    /* Start: Det */

    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_IpduGroupControl,  COM_E_UNINIT)

    COM_REPORT_ERROR(((initialize!=COM_TRUE) &&(initialize!=COM_FALSE)),COMServiceId_IpduGroupControl,COM_E_PARAM)

    /* End: Det */
    PduGrp_Status_b = COM_STOP;
    ByteVal_u8 = (uint8)0 ;

    /*If the Group vector is filling the non configured bits with some junk value,
     *  it might cause an exception in the software*/

    ipduGroupVector[COM_NUM_ARR_IPDUGRPVECT -1] &= ((uint8)(0xFF) >> (((COM_NUM_ARR_IPDUGRPVECT)* 8) - COM_NUM_TOTAL_IPDU_GRP));

    /*A call to the API Com_ReceptionDMControl is made to set the DM vector with the same value
     * as that of the IpduGrpVector*/

    Com_ReceptionDMControl(ipduGroupVector);

    if ((Com_Uninit_Flag == COM_INIT))
    {

        /* It needs to be checked if a DET check is required for the size of the array passed by the application */
        for (Index_u8 = 0; Index_u8 < COM_NUM_ARR_IPDUGRPVECT; Index_u8++)
        {
            if (Com_IpduGrpVector[Index_u8] != ipduGroupVector[Index_u8] )
            {
                /* Perform an XOR to find the Ipdu Groups which have changed the states */
                /* Does this action require interrupt protection*/

                ByteVal_u8 = (uint8)((Com_IpduGrpVector[Index_u8]) ^ (ipduGroupVector[Index_u8]));
                BitOffset_u8 = 0;

                /*If there are some Ipdu groups which have changed the status*/
                while(ByteVal_u8 > 0)
                {
                    /*Check for the status of the changed Ipdu groups and perform actions accordingly*/
                    /* Check if any of the IPdu Group is changed by performing right bit shift*/

                    if (ByteVal_u8 & ((uint8)1))
                    {

                        /*Get the Ipdu group Id if the status is changed*/
                        IpduGrpId_u16 = (8 *Index_u8)+ BitOffset_u8;

                        /* Handling a boolean variable needs to be checked here if it is correct*/

                        /* Get the latest status of the IPdu group */
                        PduGrp_Status_b = ((ipduGroupVector[Index_u8] >> BitOffset_u8) & ((uint8)(1))) ;
                        IPduGrpConstPtr = &Com_IpduGrp[IpduGrpId_u16];

                        IPduRefPtr = &Com_IPduGrp_IpduRef[IPduGrpConstPtr ->FirstIpdu_Index];
                        NoofPdus_u16 = IPduGrpConstPtr ->NoOfPdus;

                        while(NoofPdus_u16 > 0 )
                        {
                            /* If the latest state is 'Activate' increment the counter*/
                            if (PduGrp_Status_b)
                            {
                                Com_IpduCounter_s[*IPduRefPtr] ++;
                            }
                            /* If the latest state is 'De-Activate' decrement the counter*/
                            else
                            {
                                Com_IpduCounter_s[*IPduRefPtr] --;

                            }


                            IPduRefPtr++;
                            NoofPdus_u16--;
                        }/* while(NoofPdus_u16 > 0 ) */

                    } /* if (ByteVal_u8 & ((uint8)1)) */
                    BitOffset_u8 ++;
                    ByteVal_u8 = ByteVal_u8 >> 1;
                } /* while(ByteVal_u8 > 0) */

                /* update the status of the IPdu group */
                Com_IpduGrpVector[Index_u8] = ipduGroupVector[Index_u8] ;
            } /* if (Com_IpduGrpVector[Index_u8] != ipduGroupVector[Index_u8] ) */

        } /* End of For loop */
        RxIPduRamPtr   = &Com_RxIpduRam_s[0];
        for (Index_u8 = 0; Index_u8 < COM_NUM_RX_IPDU; Index_u8++)
        {
            /* If any of the Ipdu Group containing the IPdu is active */
            if (Com_IpduCounter_s[Index_u8] >0 )
            {
                /*If the state is changed from RESET to SET*/
                /*if (RxIPduRamPtr->RxFlags.PduStatus == 0)   */
                if (Com_GetRamValue(RXIPDU,_PDUSTATUS,RxIPduRamPtr->RxFlags) == 0)
                {

                    Com_RxIPduStart((Com_IpduIdType)Index_u8,initialize);

                    /* RxIPduRamPtr->RxFlags.PduStatus = COM_START  */
                    Com_SetRamValue(RXIPDU,_PDUSTATUS,RxIPduRamPtr->RxFlags,(uint8)COM_START);

                }
            }
            else
            {
                /*If the state is changed from SET to RESET*/
                /*if (RxIPduRamPtr->RxFlags.PduStatus != 0)   */
                if (Com_GetRamValue(RXIPDU,_PDUSTATUS,RxIPduRamPtr->RxFlags))
                {
                    /* RxIPduRamPtr ->RxFlags.RxIndicationFlag = COM_RESET */
                    Com_SetRamValue(RXIPDU,_INDICATION,RxIPduRamPtr->RxFlags,(uint8)COM_RESET);
                    /* RxIPduRamPtr->RxFlags.PduStatus = COM_STOP  */
                    Com_SetRamValue(RXIPDU,_PDUSTATUS,RxIPduRamPtr->RxFlags,(uint8)COM_STOP);
                    /*Large Pdu Rx status is reset, No further calls for this reception are processed*/
                    Com_SetRamValue(RXIPDU,_LARGEDATAINPROG,RxIPduRamPtr->RxFlags,(uint8)COM_STOP);
                }

            }

            RxIPduRamPtr++;
        } /*End of RxIpdu for loop */

        TxIPduRamPtr   = &Com_TxIpduRam_s[0];
        for (Index_u8 = 0; Index_u8 < COM_NUM_TX_IPDU; Index_u8++)
        {
            if (Com_IpduCounter_s[Index_u8 + COM_NUM_RX_IPDU] >0 )
            {
                /*If the state is changed from RESET to SET*/
                /*if (TxIPduRamPtr->RxFlags.PduStatus == 0)   */
                if (Com_GetRamValue(TXIPDU,_PDUSTATUS,TxIPduRamPtr ->Com_TxFlags) == 0)
                {
                    /* NOTE: This below order is to be maintained, to avoid any interrupt related race conditions.
                     * REASON: If the below function call is interrupted, by any other API,as the _PDUSTATUS is set after the function returns,
                     * the interrupting API returns without any effect */
                    Com_TxIPduStart((Com_IpduIdType)Index_u8,initialize);
                    /* TxIPduRamPtr->RxFlags.PduStatus = COM_START  */
                    Com_SetRamValue(TXIPDU,_PDUSTATUS,TxIPduRamPtr ->Com_TxFlags,(uint8)COM_START);
                    /* By default release the large Ipdu buffer lock, which is acquired in Com_SendIpdu */
                    Com_SetRamValue(TXIPDU,_LARGEDATAINPROG,TxIPduRamPtr ->Com_TxFlags,(uint8)COM_RESET);
                }
            }
            else
            {
                /*If the state is changed from SET to RESET*/
                /*if (TxIPduRamPtr->RxFlags.PduStatus != 0)   */
                if (Com_GetRamValue(TXIPDU,_PDUSTATUS,TxIPduRamPtr ->Com_TxFlags))
                {
                    /* NOTE     : This below order is to be maintained, to avoid any interrupt related race conditions.
                     * REASON: If the below function call is interrupted, by any other API,as the _PDUSTATUS is set before the function call,
                     * the interrupting API returns without any effect */
                    /* TxIPduRamPtr->RxFlags.PduStatus = COM_STOP  */
                    Com_SetRamValue(TXIPDU,_PDUSTATUS,TxIPduRamPtr ->Com_TxFlags,(uint8)COM_STOP);
                    Com_TxIPduStop((Com_IpduIdType)Index_u8);
                }

            }
            TxIPduRamPtr++;
        } /*  End of TxIpdu for loop  */
    }/* if ((Com_Uninit_Flag == COM_INIT)) */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/***************************************************************************************************
 Function name    : Com_ClearIpduGroupVector
 Syntax           : void Com_ClearIpduGroupVector(Com_IpduGroupVector ipduGroupVector)
 Description      : Service to clear Ipdu group vector
 Parameter        : Com_IpduGroupVector -> I-PDU group vector containing the activation state (stopped = 0/ started = 1) for all I-PDU groups.
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ClearIpduGroupVector(VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector)
{
    VAR(uint16, AUTOMATIC) Index_u8;

    for (Index_u8 = 0; Index_u8 < COM_NUM_ARR_IPDUGRPVECT; Index_u8++)
    {
        ipduGroupVector[Index_u8] = (uint8)0;
    }
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/***************************************************************************************************
 Function name    : Com_SetIpduGroup
 Syntax           : void Com_SetIpduGroup(Com_IpduGroupVector ipduGroupVector, Com_IpduGroupIdType IpduGroupId, boolean bitval)
 Description      : Service to set bit of the given Ipdu group vector that corresponds to the given I-PDU group.
 Parameter        : Com_IpduGroupVector -> I-PDU group vector containing the activation state (stopped = 0/ started = 1) for all I-PDU groups.
                  : IpduGroupId -> Id of the IpduGroup
                  : bitval --> New value of the corresponding bit
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_SetIpduGroup(VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector, VAR(Com_IpduGroupIdType, AUTOMATIC) IpduGroupId, VAR(boolean, AUTOMATIC) bitval )
{
    VAR(uint16, AUTOMATIC) Index_u8;
    VAR (uint8,AUTOMATIC) BitOffset_u8;

    Index_u8 = IpduGroupId >>3;
    BitOffset_u8 = (uint8)(IpduGroupId - (Index_u8 << 3)) ;

    if (bitval)
    {
        ipduGroupVector[Index_u8] = ipduGroupVector[Index_u8] | (uint8)(1 << BitOffset_u8);
    }
    else
    {
        ipduGroupVector[Index_u8] = ipduGroupVector[Index_u8] & (uint8)(~(1 << BitOffset_u8));
    }

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/***************************************************************************************************
 Function name    : Com_TxIPduStart
 Syntax           : void Com_TxIPduStart(Com_IpduIdType IpduId, boolean Initialize)
 Description      : Service to start the Tx ipdu
 Parameter        : IpduId -> Id of the ipdu
                  : Initialize -> flag to request initialization of the I-PDUs which are newly started
 Return value     : None
 ***************************************************************************************************/

static INLINE FUNC(void, COM_CODE) Com_TxIPduStart(VAR(Com_IpduIdType, AUTOMATIC) IpduId,VAR(boolean, AUTOMATIC) Initialize)
                                                                                                                                        {
    Com_TxSigConstPtrType   TxSigConstPtr;  /* Local pointer to Tx Signal static configuration */
    Com_TxIpduConstPtrType  TxIPduConstPtr; /* Local pointer to Tx ipdu static configuration */
    Com_TxIpduRamPtrType TxIpduRamPtr;        /* Local pointer to Tx ipdu dynamic configuration */
    VAR(uint16_least, AUTOMATIC) Index_Sig_ui;
    VAR(uint8, AUTOMATIC) LatestTransMode_u8;
#ifdef COM_TX_SIGNALGROUP
    Com_TxSigGrpConstPtrType TxSigGrpConstPtr;    /* Local pointer to Tx SignalGroup static configuration */
    VAR(uint16_least, AUTOMATIC) Index_SigGrp_ui;
#endif

#if defined (COM_TX_SIGNALGROUP) && defined(COM_TxFilters) && defined (COM_F_ONEEVERYN)
    Com_TxGrpSigConstPtrType TxGrpSigConstPtr;  /* Local pointer to Tx GroupSignal static configuration */
#endif



#if defined (COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit)
    VAR(PduLengthType, AUTOMATIC) ByteNo_u8;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
#endif

    TxIPduConstPtr = &Com_TxIpdu[IpduId];
    TxIpduRamPtr = &Com_TxIpduRam_s[IpduId];

    /*The below Initialize check should be only after Com_LatestTransMode is calculated */
    if(Initialize != FALSE)
    {

        TxSigConstPtr = &Com_TxSig[TxIPduConstPtr->TxSigId_Index];
        for(Index_Sig_ui = TxIPduConstPtr->No_Of_Sig_Ref;Index_Sig_ui != 0;Index_Sig_ui--)
        {

#ifdef COM_TxSigUpdateBit
            /* Only the first byte of txIPduFields is needed */
            ConstByteValue_u8 = (uint8)TxIPduConstPtr->txIPduFields;
            /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit != (uint8)COM_CLRUPDATEBIT_NONE)*/
            if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u8) != (uint16)COM_CLRUPDATEBIT_NONE)
            {

                /* Clear Update bits*/
                /* if(TxSigConstPtr->General.UpdBitConf != COM_FALSE) */
                if(Com_GetValue(GEN,_UPDBITCONF,TxSigConstPtr->General) != COM_FALSE)
                {
                    /*Find the Byte No, where the Update bit lies */
                    ByteNo_u8 = (PduLengthType)((TxSigConstPtr->Update_Bit_Pos)>>3u);
                    /* This macro clears the update bit value at the Update bit position */
                    Com_ClearUpdateBitValue(TxIPduConstPtr,TxSigConstPtr->Update_Bit_Pos,ByteNo_u8)

                }
            }
#endif/*COM_TxSigUpdateBit*/

            /* OCCURRENCE shall be set to zero by Com_IpduGroupStart*/
#ifdef COM_TxFilters
#ifdef COM_F_ONEEVERYN
            /*     if(TxSigConstPtr->txSignalFields.FilterAlgorithm == (uint8)COM_ONE_EVERY_N) */
            if(Com_GetValue(TXSIG,_FILTRALG,TxSigConstPtr->txSignalFields) == (uint8)COM_ONE_EVERY_N)
            {
                Com_OneEveryN[TxSigConstPtr->Filter_Index].Occurrence = 0;
            }

#endif
#endif

            TxSigConstPtr++;
        }

#ifdef COM_TX_SIGNALGROUP
        TxSigGrpConstPtr = &Com_TxSigGrp[TxIPduConstPtr ->FirstTxSigGrp_Index];
        for(Index_SigGrp_ui=(uint32)TxIPduConstPtr ->No_Of_SigGrp_Ref;Index_SigGrp_ui != 0;Index_SigGrp_ui--)
        {


#if defined(COM_TxFilters) && defined (COM_F_ONEEVERYN)
            TxGrpSigConstPtr= &Com_TxGrpSig[TxSigGrpConstPtr ->FirstGrpSig_Index];
            for(Index_Sig_ui = (uint32)TxSigGrpConstPtr ->No_Of_GrpSig;Index_Sig_ui !=0;Index_Sig_ui--)
            {

                /* OCCURRENCE shall be set to zero by Com_IpduGroupStart*/

                if( TxGrpSigConstPtr->Filter_Algo == (uint8)COM_ONE_EVERY_N)
                {
                    Com_OneEveryN[TxGrpSigConstPtr->Filter_Index].Occurrence = 0;
                }
                TxGrpSigConstPtr++;
            }
#endif /* #if defined(COM_TxFilters) && defined (COM_F_ONEEVERYN) */



            /* Clear Update bits*/
#ifdef COM_TxSigGrpUpdateBit
            /* Only the first byte of txIPduFields is needed */
            ConstByteValue_u8 = (uint8)TxIPduConstPtr->txIPduFields;
            /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit != (uint8)COM_CLRUPDATEBIT_NONE)*/
            if(Com_GetValue(TXIPDU,_CLRUPDBIT,ConstByteValue_u8) != (uint16)COM_CLRUPDATEBIT_NONE)
            {

                /* Clear Update bits*/
                /* if(TxSigGrpConstPtr->txSignalGrpFields.UpdBitConf != COM_FALSE) */
                if(Com_GetValue(TXSIGGRP,_UPDBITCONF,TxSigGrpConstPtr->txSignalGrpFields) != COM_FALSE)
                {
                    /*Find the Byte No, where the Update bit lies */
                    ByteNo_u8 = (PduLengthType)((TxSigGrpConstPtr ->Update_Bit_Pos)>>3u);
                    /* This macro clears the update bit value at the Update bit position */
                    Com_ClearUpdateBitValue(TxIPduConstPtr,TxSigGrpConstPtr ->Update_Bit_Pos,ByteNo_u8)
                }
            }
#endif  /*COM_TxSigGrpUpdateBit*/

            TxSigGrpConstPtr++;
        }
#endif

        /* Call Com_TxChangeMode( )
                    To calculate the Com_LatestTransMode[i] */
        Com_TxChangeMode(IpduId);
        /*Note: Even though if the Com_Tick_Tx is updated in Com_TxChangeMode(),
                                       it is once again updated in Ipdu Group Start i.e below*/
        /* LatestTransMode_u8 = TxIpduRamPtr->Com_TransMode.LatestTransMode */
        LatestTransMode_u8 = Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode);
        /* time period and offset attributes of IPDUs in
                           Periodic or Mixed Transmission Mode */
        /* The CurrentTxModePtr points to the structure information of the current TxModeState */
        if(LatestTransMode_u8 & COM_TXMODE_MIXED)
        {
            /*I.e first timeout factor*/
            TxIpduRamPtr->Com_Tick_Tx = TxIpduRamPtr->CurrentTxModePtr->TimeOffsetFact;
        }
        /* the minimum delay time attribute of IPDUs in
                       Direct/N-Times or Mixed Transmission Mode */
        /*Reset it to Zero i.e No Min delay check as soon as IpduGroup is started */
        TxIpduRamPtr->Com_MinDelayTick = 0;

        /*RESET all the Tx Confirmation and Tx timeout variables*/
        /*Reset it to Stop, Note: This Flag has to be set
                           to START only in SendIpdu() i,e just before Sending the IPDU*/
        /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_STOP */
        Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint8)COM_STOP);
        /*Reset it to RESET*/

        /* The AUTOSAR COM module shall start the transmission deadline monitoring timer
         ** for this I-PDU upon the start of the I-PDU group to which the I-PDU belongs to*/
#ifdef COM_TxIPduTimeOut
        /* if(TxIPduConstPtr->txIPduFields.NoneModeTimeOut != (uint8)COM_FALSE) */
        if(Com_GetValue(TXIPDU,_NONETOSTATUS,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE)
        {
            /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_START */
            Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint8)COM_START);
            TxIpduRamPtr->Com_TickTxTimeout = TxIPduConstPtr->Timeout_Fact;
        }
        else
#endif/* #ifdef COM_TxIPduTimeOut */
        {
            /*Reset the timer to Zero */
#ifdef COM_TxIPduTimeOut
            TxIpduRamPtr->Com_TickTxTimeout = 0;
#endif/* #ifdef COM_TxIPduTimeOut */
            /* TxIpduRamPtr->Com_TxFlags.TxConfirFlag = COM_RESET */
            Com_SetRamValue(TXIPDU,_CONFIR,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
        }


    }/*End of If(INITIALIZE)*/
    else
    {
        /* Check if IPDU group is TX group
         * Cyclic IPDU's will be sent out cyclically after the call of this API
         */
        TxIPduConstPtr = &Com_TxIpdu[IpduId];
#ifdef COM_TxIPduTimeOut
        TxIpduRamPtr = &Com_TxIpduRam_s[IpduId];
#endif
        /* Call Com_TxChangeMode( )
                        To calculate the Com_LatestTransMode[i] */
        Com_TxChangeMode((Com_IpduIdType)IpduId);
        /*Note: Eventhough if the Com_Tick_Tx is updated in Com_TxChangeMode(),
                                it is once again updated in Ipdu Group Start i.e below*/

        /* The AUTOSAR COM module shall start the transmission deadline monitoring timer
         ** for this I-PDU upon the start of the I-PDU group to which the I-PDU belongs to*/
#ifdef COM_TxIPduTimeOut
        /* if(TxIPduConstPtr->txIPduFields.NoneModeTimeOut != (uint8)COM_FALSE) */
        if(Com_GetValue(TXIPDU,_NONETOSTATUS,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE)
        {
            /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_START */
            Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint8)COM_START);
            TxIpduRamPtr->Com_TickTxTimeout = TxIPduConstPtr->Timeout_Fact;
        }
#endif

    }
}
/***************************************************************************************************
 Function name    : Com_RxIPduStart
 Syntax           : void Com_RxIPduStart(Com_IpduIdType IpduId, boolean Initialize)
 Description      : Service to start the Rx ipdu
 Parameter        : IpduId -> Id of the ipdu
                  : Initialize -> flag to request initialization of the I-PDUs which are newly started
 Return value     : None
 ***************************************************************************************************/


static INLINE FUNC(void, COM_CODE) Com_RxIPduStart(VAR(Com_IpduIdType, AUTOMATIC) IpduId,VAR(boolean, AUTOMATIC) Initialize)
{

#if defined(COM_RX_SIGNALGROUP) || (defined(COM_RxFilters) && defined(COM_F_ONEEVERYN))

    VAR(uint16_least, AUTOMATIC) Index_Sig_ui;
#if defined(COM_RxFilters) && defined(COM_F_ONEEVERYN)
    Com_RxSigConstPtrType RxSigConstPtr;    /* Local pointer to Rx Signal static configuration */
#endif
    Com_RxIpduConstPtrType RxIPduConstPtr;  /* Local pointer to Rx Ipdu static configuration */
#ifdef COM_RX_SIGNALGROUP
    Com_RxSigGrpRamPtrType RxSigGrpRamPtr;  /* Local pointer to Rx SignalGroup dynamic configuration */
#endif /* #ifdef COM_RX_SIGNALGROUP */

    RxIPduConstPtr = &Com_RxIpdu[IpduId];
	(void)Initialize;
#ifdef COM_RX_SIGNALGROUP
    RxSigGrpRamPtr = &Com_RxSignalGrpFlag[RxIPduConstPtr->FirstRxSigGrp_Index];
    for (Index_Sig_ui = (uint32)RxIPduConstPtr->No_Of_SigGrp_Ref; Index_Sig_ui != 0 ; Index_Sig_ui--)
    {
        if (Initialize != COM_FALSE)
        {
            /* RxSigGrpRamPtr ->rxSigGrpRAMFields.SigGrpNotify_Flag = COM_TRUE */
            Com_SetRamValue(RXSIGGRP,_SIGNOTIF,RxSigGrpRamPtr ->rxSigGrpRAMFields,(uint8)COM_TRUE);
        }
        RxSigGrpRamPtr++;
    }
#endif /* #ifdef COM_RX_SIGNALGROUP */
#if defined(COM_RxFilters) && defined(COM_F_ONEEVERYN)
    RxSigConstPtr = &Com_RxSig[RxIPduConstPtr->RxSigId_Index];
    for(Index_Sig_ui = RxIPduConstPtr->No_Of_Sig_Ref; Index_Sig_ui != 0;Index_Sig_ui--)
    {
        /*     if(RxSigConstPtr->rxSignalFields.FilterAlgorithm == (uint8)COM_ONE_EVERY_N) */
        if(Com_GetValue(RXSIG,_FILTRALG,RxSigConstPtr->rxSignalFields) == (uint8)COM_ONE_EVERY_N)
        {
            Com_OneEveryN[RxSigConstPtr->Filter_Index].Occurrence = 0;
        }
        RxSigConstPtr++;
    }
#endif

#else

    /*  Misra warning removal for unused parameter */
    (void)IpduId;
    (void)Initialize;



#endif/* #if defined(COM_RX_SIGNALGROUP) || (defined(COM_RxFilters) && defined(COM_F_ONEEVERYN)) */
}

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     31.07.2015 BSH4KOR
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

