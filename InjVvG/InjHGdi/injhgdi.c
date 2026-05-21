/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#include PROJECT_H
#include "injhgdi.d"
#include "injhgdi_prot.h"
#include "ivgdips.h"
#include "Mfx.h"
#include "epm_pub.h"
#include "mcu.h"
#include "rba_IoSigFsc.h"
#include "rba_Gtm.h"
#if(CVOCFG_SC > 0)
#include "ivgdictl_cvosigacq.h"
#endif

#ifndef CVOCFG_SC
	#error >>>> 'CVOCFG_SC' not defined!
#endif

#ifndef INJHGDI_GTM_VAR
	#error >>>> 'INJHGDI_GTM_VAR' not defined, use correct configuration template!
#endif

#define VAL24BITOVERFLOW 0x1000000

/* define measurement variables */
static uint16 InjHGdi_InfoFlgs;
static uint32 InjHGdi_numStartedInj;
static uint32 InjHGdi_numFinishedInj;
static uint32 InjHGdi_numTriggeredInj;
static uint32 InjHGdi_numAbortedInj;
static uint32 InjHGdi_ChlNumStartedInj[INJHGDI_NUMCHL];

/* InjHGdi data structure */
static InjHGdi_Data_t InjHGdi_Data;
/* structure with pointers to MCS data */
static InjHGdi_MCSData_t InjHGdi_MCSData;

/* private method prototypes */
static void InjHGdi_Inj_ComposePls(InjHGdi_InjData_t* InjData_p, uint32 InjPosRef_u32, sint32 InjTiOffs_s32,
        uint32 InjTi_u32, uint32 InjTLock_u32, uint32 InjAgAbort_u32, InjHGdi_InjAbort_e abort_b);
static uint32 InjHGdi_Drv_CalcAg(uint32 InjPosRef_u32, sint32 InjTiOffs_s32);

InjHGdi_RetVal_e InjHGdi_Drv_Start(void)
{
    return(INJHGDI_VALID);
}

/********************************************************************
 *   function to compose an injection pulse sequence
 ********************************************************************/
static void InjHGdi_Inj_ComposePls(InjHGdi_InjData_t* InjData_p, uint32 InjPosRef_u32, sint32 InjTiOffs_s32,
        uint32 InjTi_u32, uint32 InjTLock_u32, uint32 InjAgAbort_u32, InjHGdi_InjAbort_e abort_b)
{
    /* injection begin angle in angle clock ticks */
    uint32 InjAgBg_u32;

    InjAgBg_u32 = InjHGdi_Drv_CalcAg(InjPosRef_u32, InjTiOffs_s32);
    InjData_p->InjHGdi_InjDta[INJHGDI_EVIDX_IDLE1] = INJHGDI_EVENT11(InjAgBg_u32);

    InjData_p->InjHGdi_InjDta[INJHGDI_EVIDX_ACTIVE0] = INJHGDI_EVENT30(InjTLock_u32);
    InjData_p->InjHGdi_InjDta[INJHGDI_EVIDX_ACTIVE1] = INJHGDI_EVENT31(PARAM_NOT_USED);

    if(abort_b == INJHGDI_ABORTINJ_YES)
    {
        /* consider the abort angle */
        InjData_p->InjHGdi_InjDta[INJHGDI_EVIDX_PENDING0] = INJHGDI_EVENT20(InjTi_u32);
        InjData_p->InjHGdi_InjDta[INJHGDI_EVIDX_PENDING1] = INJHGDI_EVENT21(InjAgAbort_u32);
    }
    else
    {
        /* do not consider the abort angle */
        InjData_p->InjHGdi_InjDta[INJHGDI_EVIDX_PENDING0] = INJHGDI_EVENT22(InjTi_u32);
        InjData_p->InjHGdi_InjDta[INJHGDI_EVIDX_PENDING1] = INJHGDI_EVENT23(PARAM_NOT_USED);
    }
}

uint8 InjHGdi_Inj_P2ACCU0Copy2CPU(uint8 chl, uint32 valCapP2A_CCU0)
{
    sint8 injId_s8;
    uint8 idxCapVal;
    uint32 valCapP2A_CCU0_u24;
    uint32 valCapP2A_CCU1_u24;
    uint16 msk_u16;

    idxCapVal = InjHGdi_Data.InjHGdi_DrvData.idxCapVal;
    valCapP2A_CCU0_u24 = CdShdg_GtmLib_Get24(valCapP2A_CCU0);

    /* check if buffer is free, if not captured data will get lost.
     So store the data and set an error flag to indicate lost captured data */
    msk_u16 =  1 << INJHGDI_INFO_LOSSCAPDATA;
    if (InjHGdi_Data.InjHGdi_InjCapCCUData[idxCapVal].injId != -1)
    {
        /* loss of captured data */
        InjHGdi_InfoFlgs |= msk_u16;
    }
    else
    {
        /* data buffer is free */
        InjHGdi_InfoFlgs &= ~msk_u16;
    }

    /* save time stamp at state change from Pending to Active */
    InjHGdi_Data.InjHGdi_InjCapCCUData[idxCapVal].valTBg = valCapP2A_CCU0_u24;
    /* save angle at state change from Pending to Active */
    valCapP2A_CCU1_u24 = CdShdg_GtmLib_Get24(InjHGdi_MCSData.InjHGdi_MCSStoreData[chl]->valCapP2A_CCU1);
    InjHGdi_Data.InjHGdi_InjCapCCUData[idxCapVal].valAgBg = valCapP2A_CCU1_u24;
    /* set this value to MAXUINT32. In function InjHGdi_Inj_GetCapVal this value is
     checked to != MAXUINT32 to proove that begin and end event data is captured */
    InjHGdi_Data.InjHGdi_InjCapCCUData[idxCapVal].valTEnd = MFX_MAXUINT32;
    injId_s8 = (sint8) InjHGdi_MCSData.InjHGdi_MCSInjData[chl]->injId;
    /* save the injection ID */
    InjHGdi_Data.InjHGdi_InjCapCCUData[idxCapVal].injId = injId_s8;
    /* increase the index for captured data */
    InjHGdi_Data.InjHGdi_DrvData.idxCapVal++;
    if (InjHGdi_Data.InjHGdi_DrvData.idxCapVal >= InjHGdi_Const.InjHGdi_DrvConst.numMaxCapInj)
    {
        InjHGdi_Data.InjHGdi_DrvData.idxCapVal = 0;
    }
    return(idxCapVal);
}

uint8 InjHGdi_Inj_A2LCCU0Copy2CPU(uint8 chl)
{
    uint8 injId_u8;
    uint32 valCapA2L_CCU0_u24;
    uint8 CapDataCtr_u8;

    injId_u8 = (uint8)InjHGdi_MCSData.InjHGdi_MCSInjData[chl]->injId;
    CapDataCtr_u8 = 0;
    while (CapDataCtr_u8 < InjHGdi_Const.InjHGdi_DrvConst.numMaxCapInj)
    {
        if(InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].injId == injId_u8)
        {
            /* found the injection in the capture data buffer */
            /* save time stamp at state change from Active to Locked */
            valCapA2L_CCU0_u24 = CdShdg_GtmLib_Get24(InjHGdi_MCSData.InjHGdi_MCSStoreData[chl]->valCapA2L_CCU0);
            InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].valTEnd = valCapA2L_CCU0_u24;
            CapDataCtr_u8 = InjHGdi_Const.InjHGdi_DrvConst.numMaxCapInj;
        }
        CapDataCtr_u8++;
    }
    return(injId_u8);
}

InjHGdi_InjCapData_t InjHGdi_Inj_GetCapVal(uint8 injId_u8, InjHGdi_HandleCapVal_e handleCapVal)
{
    uint8 CapDataCtr_u8;
    InjHGdi_InjCapData_t CapData_s;
    uint32 valTEnd_u32;
    uint32 valTBg_u32;

    CapDataCtr_u8 = 0;
    CapData_s.injId = -1;
    while (CapDataCtr_u8 < InjHGdi_Const.InjHGdi_DrvConst.numMaxCapInj)
    {
        valTEnd_u32 = InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].valTEnd;
        valTBg_u32 = InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].valTBg;
        /* search the buffer for captured values, if data of the requested Id is available
           check the Id and valTEnd, if valTEnd is not yet captured it is MAXUINT32 */
        if((InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].injId == injId_u8) &&
           (valTEnd_u32 != MFX_MAXUINT32))
        {
            CapData_s.injId = InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].injId;
            CapData_s.valAgBg = InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].valAgBg;
            /* check injection time and begin angle */
            if(valTEnd_u32 < valTBg_u32)
            {
                /* timer overflow */
                CapData_s.valTInj = valTEnd_u32 + (VAL24BITOVERFLOW - valTBg_u32);
            }
            else
            {
                /* no timer overflow */
                CapData_s.valTInj = valTEnd_u32 - valTBg_u32;
            }

            /* delete injection in the data buffer for captured values */
            if(handleCapVal == INJHGDI_DELETEVAL)
            {
                InjHGdi_Data.InjHGdi_InjCapCCUData[CapDataCtr_u8].injId = -1;
            }
            /* leave the while loop */
            CapDataCtr_u8 = InjHGdi_Const.InjHGdi_DrvConst.numMaxCapInj;
        }
        else
        {
            /* continue the search */
            CapDataCtr_u8++;
        }
    }
    return (CapData_s);
}

void InjHGdi_Inj_SetSeqTBoost(InjHGdi_InjData_t* InjData, uint32 InjTBoost_u32)
{
    InjData->InjHGdi_InjDta[INJHGDI_EVIDX_IDLE0] = INJHGDI_EVENT10(InjTBoost_u32);
}

void InjHGdi_Inj_UpdTi(uint8 injId_u8, uint32 injTi_u32)
{
    uint32 i;
    uint32 seqTi_u32;
    uint32* seqTi_p;

    seqTi_p = 0;
    for(i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numMaxInj; i++)
    {
        if(InjHGdi_Data.InjHGdi_InjData[i].injId == injId_u8)
        {
            seqTi_p = &(InjHGdi_Data.InjHGdi_InjData[i].InjHGdi_InjDta[INJHGDI_EVIDX_PENDING0]);
        }
    }
    /* injection is not found in the CPU data buffer
       try to find it in the MCS injection data buffer */
    for(i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numChl; i++)
    {
        if((InjHGdi_MCSData.InjHGdi_MCSChlData[i] != NULL) &&
           (InjHGdi_MCSData.InjHGdi_MCSInjData[i]->injId == injId_u8))
        {
            seqTi_p = &(InjHGdi_MCSData.InjHGdi_MCSInjData[i]->InjHGdi_InjDta[INJHGDI_EVIDX_PENDING0]);
        }
    }

    /* actualize the injection time if injection is found wether in CPU or MCS injection data buffer */
    if (seqTi_p != 0)
    {
        seqTi_u32 = *seqTi_p;
        seqTi_u32 = INJHGDI_UPDTI(injTi_u32, seqTi_u32);
        *seqTi_p = seqTi_u32;
    }
}

void InjHGdi_Inj_CopyDataCPU2MCS(uint8 chl, uint8 numInjIdx)
{
    uint32 i;

    InjHGdi_MCSData.InjHGdi_MCSInjData[chl]->injId =
    (sint32) InjHGdi_Data.InjHGdi_InjData[numInjIdx].injId;
    for (i=0; i<(INJHGDI_EVIDX_MAXNUM); i++)
    {
        InjHGdi_MCSData.InjHGdi_MCSInjData[chl]->InjHGdi_InjDta[i] =
        InjHGdi_Data.InjHGdi_InjData[numInjIdx].InjHGdi_InjDta[i];
    }
}

uint32 InjHGdi_Drv_CalcTBoost(void)
{
    uint32 LatestTimeStamp_u24;
    uint32 valTimeBoost_u32;

    LatestTimeStamp_u24 = InjHGdi_Data.InjHGdi_DrvData.latestTimeStamp;
    valTimeBoost_u32 = (InjHGdi_Data.InjHGdi_DrvData.tBoost + LatestTimeStamp_u24);
    /* limit to 24 bit */
    valTimeBoost_u32 = CdShdg_GtmLib_Get24(valTimeBoost_u32);
    return(valTimeBoost_u32);
}

sint8 InjHGdi_Drv_SearchFreeBuff(void)
{
    sint8 idx;
    sint8 i;

    idx = -1;
    i = 0;

    while((idx == -1) && (i < InjHGdi_Const.InjHGdi_DrvConst.numMaxInj))
    {
        if(InjHGdi_Data.InjHGdi_InjData[i].injId == -1)
        {
            /* CPU buffer is free */
            idx = i;
        }
        i++;
    }
    return(idx);
}

/********************************************************************
 *   function to calculate the angle
 *   InjAgRef_u32 - Ag(InjTiRef_s32)
 ********************************************************************/
static uint32 InjHGdi_Drv_CalcAg(uint32 InjPosRef_u32, sint32 InjTiOffs_s32)
{
    uint32 InjAg_u32; /* complementary angle of the injection */
    sint32 InjAg_s32;
    sint32 InjTi2Ag_s32;
    sint32 InjTiIncPer400ns_s32;

    if(InjTiOffs_s32 == 0)
    {
        /* begin angle based injection, no time2angle conversion required
           InjPosRef_u32 = begin angle of the injection */
        InjAg_u32 = InjPosRef_u32;
    }
    else
    {
        InjTiIncPer400ns_s32 = EpmHwE_Srv_GetTiIncPer() >> 3;
        /* InjTiOffs / quant:400ns */

        /* convert time in TimeTicks(TT) to AngleTicks(AgT)

         TimeTT2AgT[AgT] = (time[TT] * AgTooth[AgT]) / TTooth[TT]
         TimeTT2AgT[AgT] = (time[TT] * AgTooth[AgT]) / EpmHCrS_tiIncPerAvrg[TT]

         AgTooth[degCrS] = 720degCrS / (NumberOfTeethPer360degCrS * NumberOfCrankshaftTurnsPer720degCrS)
         AgTooth[degCrS] = 720degCrS / (EPMHCRS_NUMINC       * EPM_NUMCRSREVWCY_SY)

         AgTooth[AgT] = (AgTooth[degCrS] * 720degCrS[AgT]) / 720degCrS
         AgTooth[AgT] = (AgTooth[degCrS] * (EPM_PHIMAX_SY + 1)[AgT]) / 720degCrS

         TimeTT2AgT[AgT] =   time[TT] * AgTooth[AgT]
         ---------------------------------
         EpmHCrS_tiIncPerAvrg[TT]

         TimeTT2AgT[AgT] =   time[TT] * AgTooth[degCrS] * (EPM_PHIMAX_SY + 1)[AgT]
         ---------------------------------------------------
         EpmHCrS_tiIncPerAvrg[TT] * 720degCrS

         TimeTT2AgT[AgT] =   time[TT] * 720degCrS * (EPM_PHIMAX_SY + 1)[AgT]
         -------------------------------------------------------------------------
         EpmHCrS_tiIncPerAvrg[TT] * 720degCrS * EPMHCRS_NUMINC * EPM_NUMCRSREVWCY_SY


         TimeTT2AgT[AgT] =   time[TT] * (EPM_PHIMAX_SY + 1)[AgT]
         ------------------------------------------------------------------
         EpmHCrS_tiIncPerAvrg[TT] * EPMHCRS_NUMINC * EPM_NUMCRSREVWCY_SY

         */

        /* InjTi2Ag_s32 = angle(InjTiOffs_s32) */
        InjTi2Ag_s32 = Mfx_MulDiv_s32s32s32_s32(InjTiOffs_s32, (sint32)(EPMSRV_CNVINC2AG(1)), (sint32)InjTiIncPer400ns_s32);
        /* calculate the complementary angle InjAg_u32 = InjPosRef_u32 - angle(InjTiOffs_s32) */
        InjAg_s32 = Mfx_Sub_u32s32_s32(InjPosRef_u32, InjTi2Ag_s32);
        /* limit to absolute 24 bit angle timer value */
        InjAg_u32 = ((uint32)InjAg_s32 & (uint32)CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
    }
    return(InjAg_u32);
}

void InjHGdi_Chl_CalcLatestTimeStamp(uint32 valCapP2A_CCU0)
{
    uint32 valCapP2A_CCU0_u24;
    sint32 LatestTimeStamp_s32;
    sint32 ActualTimeStamp_s32;
    sint32 ActualmLatestTimeStamp_s32;

    valCapP2A_CCU0_u24 = CdShdg_GtmLib_Get24(valCapP2A_CCU0);

    /* get the last calculated latest time stamp and compare it with the actual time stamp */
    LatestTimeStamp_s32 = (sint32)InjHGdi_Data.InjHGdi_DrvData.latestTimeStamp;
    ActualTimeStamp_s32 = (sint32)valCapP2A_CCU0_u24;
    ActualmLatestTimeStamp_s32 = ActualTimeStamp_s32 - LatestTimeStamp_s32;
    ActualmLatestTimeStamp_s32 = ActualmLatestTimeStamp_s32 << 8;
    if(ActualmLatestTimeStamp_s32 > 0)
    {
        /* actual time stamp is after last calculated time stamp, so refresh the time stamp */
        InjHGdi_Data.InjHGdi_DrvData.latestTimeStamp = valCapP2A_CCU0_u24;
    }
}

void InjHGdi_Chl_ChgMode2RUN(uint8 chl)
{
    uint8 numMCS;
    uint8 numMCSChl;

    if(InjHGdi_Data.InjHGdi_ChlData[chl].mode == INJHGDI_MODE_INI)
    {
        /* if driver is in INI mode, check if the MCS channel already
           finished the initialisation sequence */
        numMCS = InjHGdi_Data.InjHGdi_ChlData[chl].numMCS;
        numMCSChl = InjHGdi_Data.InjHGdi_ChlData[chl].numMCSChl;
        /* wait until the MCS channel finished the initialization sequence */
        while(CDSHDG_GTMLIB_CHK_CHAN_ACTV(numMCS, numMCSChl) != 0);

        /* MCS initialisation sequence is finished, because MCS channel is inactive
        so set the eventctr which serves as the channel state variable to EVST_IDLE */
        InjHGdi_MCSData.InjHGdi_MCSChlData[chl]->Data.eventctr = INJHGDI_EVST_IDLE;
        /* set mode of the driver to running  */
        InjHGdi_Data.InjHGdi_ChlData[chl].mode = INJHGDI_MODE_RUN;
    }
}

sint8 InjHGdi_Drv_SearchNextInj(uint32 AgAct_u32)
{
    sint8 i;
    sint8 idx_s8;
    sint32 AgBg_s32;
    sint32 AgAct_s32;
    sint32 AgActmAgBg_s32;
    sint32 NearestAgActmAgbg_s32;

    idx_s8 = -1;
    /* avoid a MISRA warning */
    NearestAgActmAgbg_s32 = 0;
    AgAct_s32 = (sint32)(AgAct_u32 << 8);
    for (i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numMaxInj; i++)
    {
        if(InjHGdi_Data.InjHGdi_InjData[i].injId != -1)
        {
            /* valid data */
            /* MISRA RULE 12.7 VIOLATION: Meet functional requirements, as negative integer numbers are  two's complement */
            AgBg_s32 = ((sint32) CdShdg_GtmLib_Get24(InjHGdi_Data.InjHGdi_InjData[i].InjHGdi_InjDta[INJHGDI_EVIDX_IDLE1])) << 8;
            AgActmAgBg_s32 = Mfx_Sub_s32s32_s32(AgAct_s32, AgBg_s32);
            if(idx_s8 == -1)
            {
                NearestAgActmAgbg_s32 = AgActmAgBg_s32;
                idx_s8 = i;
            }
            else
            {
                if(AgActmAgBg_s32 > NearestAgActmAgbg_s32)
                {
                    NearestAgActmAgbg_s32 = AgActmAgBg_s32;
                    idx_s8 = i;
                }
            }
        }
    }
    return(idx_s8);
}

void InjHGdi_Drv_Init(void)
{
    Std_ReturnType xRet;
    uint8 i;
    uint32 numTB0;
    uint32 dummy;
    uint32 PreRunTime;
    CdShdg_GTMLib_InitMcsAtom_t InjHGdi_InitMcsAtom;
    rba_Gtm_AtomId_ten ATOMId;
    rba_Gtm_McsId_ten MCSId;
    uint8 numATOM;
    uint8 numATOMChl;
    uint32 MCSARUWr_p;
    uint8 numMCS;
    uint8 numMCSChl;
    void* tempPntrOut_pst;
    rba_Gtm_cdshdg_gtmlib_output_tst* rdwr_addrp;
    uint32 rdwr_addr_u32;
    uint8 numMaxApplChl;
    uint8 numApplChl;
    uint8 numChl;

    numTB0 = rba_Gtm_GetTbuTs0();
    InjHGdi_Data.InjHGdi_DrvData.numAvailableApplChl = Epm_numCyl;
    /* get the max. number of channels per application */
    numMaxApplChl = 0;
    while((InjHGdi_Const.InjHGdi_ChlConst[numMaxApplChl].InjTyp != INJHGDI_PFI) &&
            (numMaxApplChl < InjHGdi_Const.InjHGdi_DrvConst.numChl))
    {
        numMaxApplChl++;
    }

    numApplChl = 0;
    numChl = 0;
    for (i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numChl; i++)
    {
        if(i == numMaxApplChl)
        {
            numApplChl = 0;
        }
        /* initialize only available channels */
        if(numApplChl < InjHGdi_Data.InjHGdi_DrvData.numAvailableApplChl)
        {
            /* Calculate MCS Identifier */
            MCSId = (rba_Gtm_McsId_ten)((uint32)(InjHGdi_Const.InjHGdi_DrvConst.MCSBasisId) + numChl);
            /* initialize the MCS memory data structure */
            if(rba_Gtm_GetPtrToMcsVars(MCSId, (void*)&(tempPntrOut_pst)) == E_OK)
            {
                /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
                InjHGdi_MCSData.InjHGdi_MCSStoreData[i] = (InjHGdi_MCSStoreData_t*)&(((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_capBuf);
                /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
                InjHGdi_MCSData.InjHGdi_MCSInjData[i] = (InjHGdi_InjData_t*)&(((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_cmdBuf);
                /* MISRA RULE 11.4 VIOLATION: this is necessary for MCS ram access */
                InjHGdi_MCSData.InjHGdi_MCSChlData[i] = (CDShdg_GTMLib_ChlMCSRam_t*)&(((rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst)->cdshdg_chanData);
                rdwr_addrp = (rba_Gtm_cdshdg_gtmlib_output_tst*)tempPntrOut_pst;
                rdwr_addr_u32 = rdwr_addrp->cdshdg_RdAddr;
                InjHGdi_Data.InjHGdi_ChlData[i].ATOMARUWr_p = rdwr_addr_u32;
                rdwr_addr_u32 = rdwr_addrp->cdshdg_WrAddr;
                InjHGdi_Data.InjHGdi_ChlData[i].MCSWrSlot = rdwr_addr_u32 & 0x1F;
                InjHGdi_Data.InjHGdi_ChlData[i].MCSARUWr_p = rdwr_addr_u32 >> 5;
            }

            /**************************************************/
            /*        initialization of CPU channel data      */
            /**************************************************/
            /* Get number of the MCS module and channel from GTM */
            xRet = rba_Gtm_GetMcsIdx(MCSId, &numMCS, &numMCSChl);
            /* no need of the return value, so supress the JDP compiler warning */
            (void)xRet;
            /* Get number of the ATOM module and channel from GTM */
            /* Calculate ATOM Identifier */
            ATOMId = (rba_Gtm_AtomId_ten)((uint32)(InjHGdi_Const.InjHGdi_DrvConst.ATOMBasisId) + numChl);
            xRet = rba_Gtm_GetAtomIdx(ATOMId, &InjHGdi_Data.InjHGdi_ChlData[i].numATOM,
                    &InjHGdi_Data.InjHGdi_ChlData[i].numATOMChl);

            InjHGdi_Data.InjHGdi_ChlData[i].numMCS = numMCS;
            InjHGdi_Data.InjHGdi_ChlData[i].numMCSChl = numMCSChl;
            InjHGdi_Data.InjHGdi_ChlData[i].mode = INJHGDI_MODE_INI;
            InjHGdi_Data.InjHGdi_ChlData[i].state = INJHGDI_EVST_IDLE;
            InjHGdi_Data.InjHGdi_ChlData[i].numStartedInj = 0;
            InjHGdi_ChlNumStartedInj[i] = InjHGdi_Data.InjHGdi_ChlData[i].numStartedInj;
            InjHGdi_Data.InjHGdi_ChlData[i].numFinishedInj = 0;
            InjHGdi_Data.InjHGdi_ChlData[i].cplChl = InjVlvPs_ConCJ_GetCplCyl(i);

            /**************************************************/
            /*        initialization of MCS data              */
            /**************************************************/
            /* stop the MCS channels */
            InjHGdi_Chl_StopMCS(i);
            /* initialize MCS store data */
            InjHGdi_MCSData.InjHGdi_MCSStoreData[i]->valCapP2A_CCU0 = 0;
            InjHGdi_MCSData.InjHGdi_MCSStoreData[i]->valCapP2A_CCU1 = 0;
            InjHGdi_MCSData.InjHGdi_MCSStoreData[i]->valCapA2L_CCU0 = 0;
            InjHGdi_MCSData.InjHGdi_MCSStoreData[i]->valCapA2L_CCU1 = 0;
            InjHGdi_MCSData.InjHGdi_MCSStoreData[i]->valCapL2I_CCU0 = 0;
            InjHGdi_MCSData.InjHGdi_MCSStoreData[i]->valCapL2I_CCU1 = 0;

            /* initialize MCS injection data */
            InjHGdi_MCSData.InjHGdi_MCSInjData[i]->injId = -1;

            /* initialize the struct to initialize MCS data and the ATOM */
            InjHGdi_InitMcsAtom.numMCS = numMCS;
            InjHGdi_InitMcsAtom.numMCSChl = numMCSChl;
            InjHGdi_InitMcsAtom.chlMCSRam_p = InjHGdi_MCSData.InjHGdi_MCSChlData[i];
            InjHGdi_InitMcsAtom.seqBuf_p = &(InjHGdi_MCSData.InjHGdi_MCSInjData[i]->InjHGdi_InjDta[0]);
            InjHGdi_InitMcsAtom.storeBuf_p = &(InjHGdi_MCSData.InjHGdi_MCSStoreData[i]->valCapP2A_CCU0);
            InjHGdi_InitMcsAtom.valIniLvl = CDSHDG_GTMLIB_OUTLVL_HIGH;
            InjHGdi_InitMcsAtom.valTEvt_u32 = numTB0;
            /* initialize MCS channel data */
            cdshdg_gtmlib_InitMCSData(&InjHGdi_InitMcsAtom,
                                        InjHGdi_Data.InjHGdi_ChlData[i].MCSWrSlot,
                                        InjHGdi_Data.InjHGdi_ChlData[i].ATOMARUWr_p);


            /**************************************************/
            /*        initialization of ATOM                  */
            /**************************************************/
            numATOM = InjHGdi_Data.InjHGdi_ChlData[i].numATOM;
            numATOMChl = InjHGdi_Data.InjHGdi_ChlData[i].numATOMChl;
            MCSARUWr_p = InjHGdi_Data.InjHGdi_ChlData[i].MCSARUWr_p;
            cdshdg_gtmlib_InitAtom(numATOM, numATOMChl, MCSARUWr_p, 0);

            /* set ATOM out to incative level */
            cdshdg_gtmlib_MakeInitSequence(&InjHGdi_InitMcsAtom);
            cdshdg_gtmlib_StartMcsChl(&InjHGdi_InitMcsAtom);
            numChl ++;
            numApplChl ++;
        }
        else
        {
            InjHGdi_Data.InjHGdi_ChlData[i].numATOM = 255;
            InjHGdi_Data.InjHGdi_ChlData[i].numATOMChl = 255;
            InjHGdi_Data.InjHGdi_ChlData[i].numMCS = 255;
            InjHGdi_Data.InjHGdi_ChlData[i].numMCSChl = 255;
            InjHGdi_Data.InjHGdi_ChlData[i].mode = INJHGDI_MODE_INI;
            InjHGdi_Data.InjHGdi_ChlData[i].state = INJHGDI_EVST_IDLE;
            InjHGdi_MCSData.InjHGdi_MCSChlData[i] = NULL;
        }

    }

    for (i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numMaxInj; i++)
    {
        InjHGdi_Data.InjHGdi_InjData[i].injId = -1;
    }
    /* clear the buffer for captured injection data */
    for (i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numMaxCapInj; i++)
    {
        InjHGdi_Data.InjHGdi_InjCapCCUData[i].injId = -1;
    }

    /* reset the lock flag for InjHGdi_Drv_Trig() */
    InjHGdi_Data.InjHGdi_DrvData.InjHGdi_TrgFktLock = 0;
    /* reset the store index for captured data */
    InjHGdi_Data.InjHGdi_DrvData.idxCapVal = 0;
    /* reset the injection Id which is returned when setting up a new injection */
    InjHGdi_Data.InjHGdi_DrvData.injId = -1;
    /* reset indicator for a running CVO measurement */
    InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId = -1;
    InjHGdi_Data.InjHGdi_DrvData.tBoost = InjHGdi_Const.InjHGdi_DrvConst.tBoost;

	/* reset the counter for triggered injections */
    InjHGdi_numTriggeredInj = 0;
    /* reset the counter for started injections */
    InjHGdi_Data.InjHGdi_DrvData.numStartedInj = 0;
    InjHGdi_numStartedInj = InjHGdi_Data.InjHGdi_DrvData.numStartedInj;
    InjHGdi_Data.InjHGdi_DrvData.numStartedInjOld = 0;

    /* reset the counter for finished injections */
    InjHGdi_Data.InjHGdi_DrvData.numFinishedInj = 0;
    InjHGdi_numFinishedInj = InjHGdi_Data.InjHGdi_DrvData.numFinishedInj;

    /* reset the counter for aborted injections */
    InjHGdi_Data.InjHGdi_DrvData.numAbortedInj = 0;
    InjHGdi_numAbortedInj = InjHGdi_Data.InjHGdi_DrvData.numAbortedInj;

    /* reset the measurement for information flags */
    InjHGdi_InfoFlgs = 0;
    /* set the idle counter which is used as a criteria if the
       booster time has to be considered for new injections */
    InjHGdi_Data.InjHGdi_DrvData.IdleCtr = InjHGdi_Data.InjHGdi_DrvData.numAvailableApplChl;

    InjHGdi_Data.InjHGdi_DrvData.latestTimeStamp = numTB0;

    /* for DGDI-S a prediagnosis time is required. The actuation of the injection valve starts
       if the prediagnosis time is expired. So the actuation signal for DGDI-S has to be started
       the prediagnosis time before the desired actuation start and the injection time has to be
       lengthened by the prediagnosis time */
    dummy = rba_IoSigFsc_CmplxGetConfig(RBA_IOSIGFSC_INJ_PRETIM, &PreRunTime);
    /* no need of the return value, so supress the JDP compiler warning */
    (void)dummy;
    /* conversion to TB0 ticks */
    InjHGdi_Data.InjHGdi_DrvData.InjPreRunTime = rba_Gtm_TbuTS0Us2Ticks(PreRunTime);
}

void InjHGdi_Chl_StartMCS(uint8 chl)
{
    uint8 numMCS;
    uint8 numMCSChl;
    CdShdg_GTMLib_InitMcsAtom_t InjHGdi_InitMcsAtom;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[chl].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[chl].numMCSChl;

    InjHGdi_InitMcsAtom.numMCS = numMCS;
    InjHGdi_InitMcsAtom.numMCSChl = numMCSChl;
    InjHGdi_InitMcsAtom.chlMCSRam_p = InjHGdi_MCSData.InjHGdi_MCSChlData[chl];
    InjHGdi_InitMcsAtom.seqBuf_p = &(InjHGdi_MCSData.InjHGdi_MCSInjData[chl]->InjHGdi_InjDta[0]);
    InjHGdi_InitMcsAtom.storeBuf_p = &(InjHGdi_MCSData.InjHGdi_MCSStoreData[chl]->valCapP2A_CCU0);
    cdshdg_gtmlib_StartMcsChl(&InjHGdi_InitMcsAtom);
}

void InjHGdi_Chl_StopMCS(uint8 chl)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[chl].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[chl].numMCSChl;
    /* reinitialize pointer to the MCS store data buffer */
    InjHGdi_MCSData.InjHGdi_MCSChlData[chl]->Data.storedata_p =
        CdShdg_GtmLib_MakeMCSRamPtr((uint32 *)&(InjHGdi_MCSData.InjHGdi_MCSStoreData[chl]), numMCS);

    /*  disable MCS channel interrupt */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_EN = 0u;
    /* disable the MCS channel */
    GTM.MCS[numMCS].CH[numMCSChl].CTRL = 0u;
    /* reset IRQ flag in the MCS channel status register */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 1u;
    /* request channel reset */
#if(INJHGDI_GTM_VAR == INJHGDI_GTM_VER_LESS_1_5_x)
    GTM.MCS[numMCS].RST = (uint32)(1 << numMCSChl);
#else
    GTM.MCS[numMCS].GC.RST  = (uint32)(1 << numMCSChl);
#endif
}

sint8 InjHGdi_Inj_SetData(const InjHGdi_InjDataSet_t *DataSet)
{
    uint8 chl;
    InjHGdi_InjAbort_e abort_b;
    InjHGdi_InjType_e type;
    uint32 InjTi_u32;
    uint32 InjTiCorr_u32;
    sint32 InjTiOffs_s32;
    uint32 InjTLock_u32;
    sint32 InjTLock_s32;
    sint32 MinOffTime_s32;
    uint32 InjAgAbort_u32;
    uint32 InjPreRunTime_u32;
    uint32 InjPosRef_u32;
    InjHGdi_InjData_t *InjData_p;
    sint8 idxFreeBuf_s8;
    sint8 injId_s8;
#if(CVOCFG_SC > 0)
    uint16 msk_u16;
#endif

    injId_s8 = -1;
    idxFreeBuf_s8 = InjHGdi_Drv_SearchFreeBuff();
    if(idxFreeBuf_s8 != -1)
    {
        type = DataSet->type;
        chl = DataSet->chl;
        abort_b = DataSet->abort_b;
        InjTi_u32 = DataSet->InjTi;
        InjTLock_u32 = DataSet->InjTLock;
        InjAgAbort_u32 = DataSet->InjAgAbort;
        InjPosRef_u32 = DataSet->InjPosRef;
        InjTiOffs_s32 = DataSet->InjTiOffs;

        InjData_p = &(InjHGdi_Data.InjHGdi_InjData[idxFreeBuf_s8]);
        injId_s8 = (sint8)InjHGdi_Data.InjHGdi_DrvData.injId;
        if(injId_s8 < MFX_MAXSINT8)
        {
            injId_s8++;
        }
        else
        {
            injId_s8 = 0;
        }

        /* for GDI preruntime for DGDI-S activation has to be considered */
        if(InjHGdi_Const.InjHGdi_ChlConst[chl].InjTyp == INJHGDI_GDI)
        {
            InjPreRunTime_u32 = InjHGdi_Data.InjHGdi_DrvData.InjPreRunTime;
        }
        else
        {
            InjPreRunTime_u32 = 0;
        }
        /* the injection time has to be lengthened by the PreRunTime */
        InjTiCorr_u32 = InjTi_u32 + InjPreRunTime_u32;
#if(CVOCFG_SC > 0)
        msk_u16 =  1 << INJHGDI_INFO_LOSSCVOMEAS;
        InjHGdi_InfoFlgs &= ~msk_u16;
        if(DataSet->CVOMeas_b == INJHGDI_CVO_MEASINJ_YES)
        {
            if(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId == -1)
            {
                /* save data of the CVO injection */
                InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId = injId_s8;
                InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injChl = chl;
                InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injBnk = InjVlvPs_ConCJ_GetBnk(chl);
                InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.InjTi = InjTi_u32;
                InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.InjTiCorr = InjTiCorr_u32;
            }
            else
            {
                /* another CVO measurement is already in progress */
                InjHGdi_InfoFlgs |= msk_u16;
            }
        }
#endif
        /* start of the injection valve actuation signal has to be started
           PreRunTime before injection valve actuation by DGDI-S */
        InjTiOffs_s32 += (sint32)InjPreRunTime_u32;
        /* calculate the lock time between 2 injections on the same cylinder */
        /* shorten the "valve lock time" by the preruntime, afterwards limit the resulting
           time to the minimum time so that the powerstage can detect 2 seperate injections */
        InjTLock_s32 = (sint32)(InjTLock_u32 - InjPreRunTime_u32);
        MinOffTime_s32 = (sint32)InjHGdi_Const.InjHGdi_DrvConst.InjMinOffTime;
        if(InjTLock_s32 < MinOffTime_s32)
        {
            InjTLock_u32 = InjHGdi_Const.InjHGdi_DrvConst.InjMinOffTime;
        }
        else
        {
            InjTLock_u32 = (uint32) InjTLock_s32;
        }

        InjHGdi_Data.InjHGdi_DrvData.injId = injId_s8;
        InjData_p->chl = chl;
        if(type == INJHGDI_AG)
        {
            /* angle based injections */
            InjHGdi_Inj_ComposePls(InjData_p, InjPosRef_u32, InjTiOffs_s32, InjTiCorr_u32, InjTLock_u32, InjAgAbort_u32, abort_b);
        }
        else
        {
            /* time based injections */
        }
        /* set injection in data buffer to active */
        InjData_p->injId = injId_s8;
    }
    else
    {
        InjHGdi_InfoFlgs |= 1 << INJHGDI_INFO_BUFFEROVERFLOW;
    }
    return(injId_s8);
}

void InjHGdi_Drv_ClrData(void)
{
    uint32 i;
    uint32 seqTi_u32;

    /* set the injection time of all injections to zero */

    /* set in CPU injection data buffer all injection times to zero */
    for(i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numMaxInj; i++)
    {
        /* use macro EVENT22 which does not consider the abort angle,
           abort angle is not needed because injection is terminated immediately */
        InjHGdi_Data.InjHGdi_InjData[i].InjHGdi_InjDta[INJHGDI_EVIDX_PENDING0] = INJHGDI_EVENT22(0);
    }
    /* set in MCS injection data buffer all injection times to zero */
    for(i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numChl; i++)
    {
        if(InjHGdi_MCSData.InjHGdi_MCSChlData[i] != NULL)    
        {
            seqTi_u32 = InjHGdi_MCSData.InjHGdi_MCSInjData[i]->InjHGdi_InjDta[INJHGDI_EVIDX_PENDING0];
            seqTi_u32 = INJHGDI_UPDTI(0u, seqTi_u32);
            InjHGdi_MCSData.InjHGdi_MCSInjData[i]->InjHGdi_InjDta[INJHGDI_EVIDX_PENDING0] = seqTi_u32;
        }            
    }
}

void InjHGdi_Drv_SetTBoost(uint32 TBoost)
{
    /* modify the booster time */
    InjHGdi_Data.InjHGdi_DrvData.tBoost = rba_Gtm_TbuTS0Us2Ticks(TBoost);
}

uint32 InjHGdi_Drv_GetAbortInjCtr(void)
{
    return(InjHGdi_Data.InjHGdi_DrvData.numAbortedInj);
    /* get the number of aborted injections */
}

uint32 InjHGdi_Drv_GetStartedInjCtr(void)
{
    /* return the number of started injections */
    return (InjHGdi_Data.InjHGdi_DrvData.numStartedInj);
}

uint32 InjHGdi_Drv_GetFinishedInjCtr(void)
{
    /* return the number of started injections */
    return (InjHGdi_Data.InjHGdi_DrvData.numFinishedInj);
}

void InjHGdi_Chl_HWIR(uint8 InjChl)
{
    uint32 valCapActive2Locked;
    uint32 valCapPending2Active;
    uint8 idxCapVal;
    uint8 injId;
#if(CVOCFG_SC > 0)
    IVGdiCtl_CvoSigAcq_CvoData_t CvoData;
#endif

    valCapPending2Active = InjHGdi_MCSData.InjHGdi_MCSStoreData[InjChl]->valCapP2A_CCU0;
    valCapActive2Locked = InjHGdi_MCSData.InjHGdi_MCSStoreData[InjChl]->valCapA2L_CCU0;

    /* valCapP2A_CCU0 contains also ACB in the bits 31..24
       ACBO[4..3] contain 0b10 in case a CCU1 match occured.
       This always happens from state change pending to active (P2A)
       so it is possible to check captured value to unequal zero, also
       in the case that the captured time stamp is zero */

    /* interrupt from state change pending to active */
    if(valCapPending2Active != 0)
    {
        /* store captured CCU0 value to CPU store data buffer */
        idxCapVal = InjHGdi_Inj_P2ACCU0Copy2CPU(InjChl, valCapPending2Active);
#if(CVOCFG_SC == 0)
        /* no need of the return value, so supress the JDP compiler warning */
        (void)idxCapVal;
#endif
        /* calculate the time stamp of the last started GDI injection */
        if (InjHGdi_Const.InjHGdi_ChlConst[InjChl].InjTyp == INJHGDI_GDI)
        {
            InjHGdi_Chl_CalcLatestTimeStamp(valCapPending2Active);
        }
#if(CVOCFG_SC > 0)
        /* pending to active interrupt of an injection occured while a CVO measurement is demanded */
        if(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId >= 0)
        {
            /* this is the demanded CVO measurement injection */
            if(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId ==
               InjHGdi_Data.InjHGdi_InjCapCCUData[idxCapVal].injId)
            {
                /* this is the CVO measurement injection, so start the measurement */
                CvoData.id = InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId;
                CvoData.chl = InjChl;
                CvoData.ti = InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.InjTi;
                CvoData.tiCorr = InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.InjTiCorr;
                CvoData.tBg = CdShdg_GtmLib_Get24(valCapPending2Active);
                IVGdiCtl_CvoSigAcq_StartMeas(&CvoData);
            }
            else
            {
                /* this is not the CVO measurement injection */
                if(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injChl == InjChl)
                {
                    /* this injection is on the same cylinder as the CVO measurement injection */
                    IVGdiCtl_CvoSigAcq_SetError(IVGDICTL_ERROR_INJ_ON_MEASUREMENT_CYL);
                }
                else
                {
                    if(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injBnk == InjVlvPs_ConCJ_GetBnk(InjChl))
                    {
                        /* this injection is on the same injection bank as the CVO measurement injection */
                        IVGdiCtl_CvoSigAcq_SetError(IVGDICTL_ERROR_INJ_ON_MEASUREMENT_BNK);
                    }
                }
            }
        }
#endif
        InjHGdi_MCSData.InjHGdi_MCSStoreData[InjChl]->valCapP2A_CCU0 = 0;
        InjHGdi_MCSData.InjHGdi_MCSStoreData[InjChl]->valCapP2A_CCU1 = 0;
    }

    /* interrupt from state change active to locked */
    if(valCapActive2Locked != 0)
    {
        injId = InjHGdi_Inj_A2LCCU0Copy2CPU(InjChl);
#if(CVOCFG_SC == 0)
        /* no need of the return value, so supress the JDP compiler warning */
        (void)injId;
#endif
        /* check if abort angle occured */
        if(CDSHDG_GTMLIB_STDATA_WASCCU1(valCapActive2Locked))
        {
            /* interrupt occured from CCU1, so abort angle was reached */
            InjHGdi_Data.InjHGdi_DrvData.numAbortedInj++;
            InjHGdi_numAbortedInj = InjHGdi_Data.InjHGdi_DrvData.numAbortedInj;
#if(CVOCFG_SC > 0)
            /* injection was aborted, so don't evaluate this injection as a CVO injection */
            if(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId == injId)
            {
                IVGdiCtl_CvoSigAcq_SetError(IVGDICTL_ERROR_ABORTEDINJECTION);
            }
#endif
        }
        InjHGdi_MCSData.InjHGdi_MCSStoreData[InjChl]->valCapA2L_CCU0 = 0;
        InjHGdi_MCSData.InjHGdi_MCSStoreData[InjChl]->valCapA2L_CCU1 = 0;
    }

    /* interrupt from state change locked to idle */
    if((InjHGdi_MCSData.InjHGdi_MCSChlData[InjChl]->Data.eventctr == INJHGDI_EVST_IDLE) &&
       (InjHGdi_MCSData.InjHGdi_MCSInjData[InjChl]->injId != -1))
    {
        /* increase the counter for finished injections if CPU is in state IDLE */
        InjHGdi_Data.InjHGdi_DrvData.numFinishedInj++;
        InjHGdi_Data.InjHGdi_ChlData[InjChl].numFinishedInj++;
        InjHGdi_numFinishedInj = InjHGdi_Data.InjHGdi_DrvData.numFinishedInj;
        /* reset the ID of the finished injection in MCS injection data buffer to
           avoid update of the injection time when injection end interrupt already occured */
        InjHGdi_MCSData.InjHGdi_MCSInjData[InjChl]->injId = -1;
    }

    /* perform the trigger in any mode (ini or running)
       if mode is ini then the trigger will not become effective,
       if mode is running perhaps already demanded injections can be set up immediately */
    InjHGdi_Drv_Trig();
}

void InjHGdi_Drv_Trig(void)
{
    uint8 i;
    sint8 idxNextInj_s8;
    uint8 chlNextInj_u8;
    sint8 chlCplCylNextInj_s8;
    uint32 agAct_u32;
    boolean TriggerInj;
    uint32 valTBoost_u32;
    uint8 idxNextInj_u8;
    InjHGdi_InjData_t* InjData;
    uint8 performFkt;

    /* lock this function for reentrance because it is invoked in Syn() and ISR() */
    Cpu_SuspendInt();
    if(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_TrgFktLock == 0)
    {
        /* if InjHGdi_TrgFktLock is set, function is locked against reentrance */
        InjHGdi_Data.InjHGdi_DrvData.InjHGdi_TrgFktLock = 1;
        /* the function shall be calculated at least once */
        InjHGdi_Data.InjHGdi_DrvData.InjHGdi_RecalcFkt = 1;
        performFkt = 1;
    }
    else
    {
        /* function is invoked again while already running, so remember this additional call
           and repeat the calculation of the function when actual calculation is finished */
        InjHGdi_Data.InjHGdi_DrvData.InjHGdi_RecalcFkt ++;
        performFkt = 0;
    }
    Cpu_ResumeInt();


    if(performFkt == 1)
    {
        /* repeat the recalculation of the function until recalculation flag is not set anymore */
        while(InjHGdi_Data.InjHGdi_DrvData.InjHGdi_RecalcFkt > 0)
        {
            /* reset the recalculation flag of the function */
            InjHGdi_Data.InjHGdi_DrvData.InjHGdi_RecalcFkt = 0;
            agAct_u32 = CdShdg_GtmLib_Get24(EpmHCrS_GetAgCnt());
            idxNextInj_s8 = InjHGdi_Drv_SearchNextInj(agAct_u32);
            /* next injection to be started is available */
            if (idxNextInj_s8 != -1)
            {
                idxNextInj_u8 = (uint8) idxNextInj_s8;
                InjHGdi_Data.InjHGdi_DrvData.idxNextInj = idxNextInj_s8;
                chlNextInj_u8 = (uint8) InjHGdi_Data.InjHGdi_InjData[idxNextInj_u8].chl;
                chlCplCylNextInj_s8 = InjHGdi_Data.InjHGdi_ChlData[chlNextInj_u8].cplChl;
                /* check if the channel is in INI mode and change to mode RUN */
                InjHGdi_Chl_ChgMode2RUN(chlNextInj_u8);

                /* next channel is configured for GDI */
                if (InjHGdi_Const.InjHGdi_ChlConst[chlNextInj_u8].InjTyp == INJHGDI_GDI)
                {
                    /* driver is initialized and in the normal injection mode */
                    if (InjHGdi_Data.InjHGdi_ChlData[chlNextInj_u8].mode == INJHGDI_MODE_RUN)
                    {
                        TriggerInj = TRUE;
                        /* check for state PENDING only, if booster time != zero
                         if booster time is zero, then injections can be started at every time */
                        if (InjHGdi_Data.InjHGdi_DrvData.tBoost != 0)
                        {
                            /* check that no other GDI channel is still PENDING */
                            for (i = 0; i < InjHGdi_Const.InjHGdi_DrvConst.numChl; i++)
                            {
                                if ((InjHGdi_MCSData.InjHGdi_MCSChlData[i] != NULL)
                                    && (InjHGdi_MCSData.InjHGdi_MCSChlData[i]->Data.eventctr == INJHGDI_EVST_PENDING)
                                    && (InjHGdi_Const.InjHGdi_ChlConst[i].InjTyp == INJHGDI_GDI))
                                {
                                    TriggerInj = FALSE;
                                }
                            }
                        }

                        /* all channels are not PENDING */
                        if (TriggerInj)
                        {
                            /* check if next channel to be started is IDLE */
                            if (InjHGdi_MCSData.InjHGdi_MCSChlData[chlNextInj_u8]->Data.eventctr == INJHGDI_EVST_IDLE)
                            {
                                /* check, if the complementary cylinder on the power stage is inactive
                                 or no complementary cylinder is available or channel is not yet active */
                                if ((chlCplCylNextInj_s8 == -1)
                                        || (InjHGdi_MCSData.InjHGdi_MCSChlData[chlCplCylNextInj_s8]->Data.eventctr
                                                != INJHGDI_EVST_ACTIVE)
                                        || (InjHGdi_Data.InjHGdi_ChlData[chlCplCylNextInj_s8].mode == INJHGDI_MODE_INI))
                                {
                                    /* calculate absolute TB0 value for the booster time */
                                    /* check for overflow of TB0 (timebase) */
                                    valTBoost_u32 = InjHGdi_Drv_CalcTBoost();

                                    /* actualize the booster time in the sequence */
                                    InjData = &(InjHGdi_Data.InjHGdi_InjData[idxNextInj_u8]);
                                    InjHGdi_Inj_SetSeqTBoost(InjData, valTBoost_u32);

                                    /* copy injection data to the MCS injection data buffer */
                                    InjHGdi_Inj_CopyDataCPU2MCS(chlNextInj_u8, idxNextInj_u8);

                                    /* release CPU injection data buffer after moving data to MCS */
                                    InjHGdi_Data.InjHGdi_InjData[idxNextInj_u8].injId = -1;
                                    InjHGdi_numTriggeredInj ++;

                                    InjHGdi_Data.InjHGdi_DrvData.numStartedInj++;
                                    InjHGdi_Data.InjHGdi_ChlData[chlNextInj_u8].numStartedInj++;
                                    InjHGdi_ChlNumStartedInj[chlNextInj_u8] =
                                            InjHGdi_Data.InjHGdi_ChlData[chlNextInj_u8].numStartedInj;
                                    InjHGdi_numStartedInj = InjHGdi_Data.InjHGdi_DrvData.numStartedInj;
                                    /* set state of MCS channel to pending */
                                    InjHGdi_MCSData.InjHGdi_MCSChlData[chlNextInj_u8]->Data.eventctr = INJHGDI_EVST_PENDING;

                                    /* start the MCS channel */
                                    InjHGdi_Chl_StartMCS(chlNextInj_u8);
                                }
                                else
                                {
                                    /* complementary channel is available and mode of the channel is RUN,
                                     and channel is actually ACTIVE, so do nothing */
                                }
                            }
                            else
                            {
                                /* next channel to be started is not IDLE, so do nothing */
                            }
                        }
                        else
                        {
                            /* at least one channel is still PENDING, so do nothing */
                        }
                    }
                }
                /* next channel is configured for PFI */
                else
                {
                    /* driver is initialized and in the normal injection mode */
                    if (InjHGdi_Data.InjHGdi_ChlData[chlNextInj_u8].mode == INJHGDI_MODE_RUN)
                    {
                        /* PFI injections can be started at every time,
                         * compared to GDI, the state of other channels is here not relevant  */

                        /* check if next channel to be started is IDLE */
                        if (InjHGdi_MCSData.InjHGdi_MCSChlData[chlNextInj_u8]->Data.eventctr == INJHGDI_EVST_IDLE)
                        {
                            /* check, if the complementary cylinder on the power stage is inactive
                             or no complementary cylinder is available or channel is not yet active */
                            if ((chlCplCylNextInj_s8 == -1)
                                    || (InjHGdi_MCSData.InjHGdi_MCSChlData[chlCplCylNextInj_s8]->Data.eventctr
                                            != INJHGDI_EVST_ACTIVE)
                                    || (InjHGdi_Data.InjHGdi_ChlData[chlCplCylNextInj_s8].mode == INJHGDI_MODE_INI))
                            {
                                /* Set Booster Time with current TB0 value */
                                /* check for overflow of TB0 (timebase) */
                                valTBoost_u32 = rba_Gtm_GetTbuTs0();

                                /* actualize the booster time in the sequence */
                                InjData = &(InjHGdi_Data.InjHGdi_InjData[idxNextInj_u8]);
                                InjHGdi_Inj_SetSeqTBoost(InjData, valTBoost_u32);

                                /* copy injection data to the MCS injection data buffer */
                                InjHGdi_Inj_CopyDataCPU2MCS(chlNextInj_u8, idxNextInj_u8);

                                /* release CPU injection data buffer after moving data to MCS */
                                InjHGdi_Data.InjHGdi_InjData[idxNextInj_u8].injId = -1;
                                InjHGdi_numTriggeredInj ++;

                                InjHGdi_Data.InjHGdi_DrvData.numStartedInj++;
                                InjHGdi_Data.InjHGdi_ChlData[chlNextInj_u8].numStartedInj++;
                                InjHGdi_ChlNumStartedInj[chlNextInj_u8] =
                                        InjHGdi_Data.InjHGdi_ChlData[chlNextInj_u8].numStartedInj;
                                InjHGdi_numStartedInj = InjHGdi_Data.InjHGdi_DrvData.numStartedInj;
                                /* set state of MCS channel to pending */
                                InjHGdi_MCSData.InjHGdi_MCSChlData[chlNextInj_u8]->Data.eventctr = INJHGDI_EVST_PENDING;

                                /* start the MCS channel */
                                InjHGdi_Chl_StartMCS(chlNextInj_u8);
                            }
                            else
                            {
                                /* complementary channel is available and mode of the channel is RUN,
                                   and channel is actually ACTIVE, so do nothing */
                            }
                        }
                        else
                        {
                            /* next channel to be started is not IDLE, so do nothing */
                        }
                    }
                    else
                    {
                        /* at least one channel is still PENDING, so do nothing */
                    }
                }
            }
        }
        /* release the lock of this function */
        InjHGdi_Data.InjHGdi_DrvData.InjHGdi_TrgFktLock = 0;
    }
}

#if(CVOCFG_SC > 0)
void InjHGdi_CVOMeasFinished(sint8 injId)
{
    /* parameter not used, so supress JDP compiler warning */
    (void) injId;
    /* release CVO buffer */
    InjHGdi_Data.InjHGdi_DrvData.InjHGdi_CvoData.injId = -1;
}
#endif

void InjHGdi_Chl0_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[0].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[0].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(0);
}
#if (INJHGDI_NUMCHL>1)
void InjHGdi_Chl1_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[1].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[1].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(1);
}
#endif

#if (INJHGDI_NUMCHL>2)
void InjHGdi_Chl2_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[2].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[2].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(2);
}
#endif

#if (INJHGDI_NUMCHL>3)
void InjHGdi_Chl3_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[3].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[3].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(3);
}
#endif

#if (INJHGDI_NUMCHL>4)
void InjHGdi_Chl4_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[4].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[4].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(4);
}
#endif

#if (INJHGDI_NUMCHL>5)
void InjHGdi_Chl5_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[5].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[5].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(5);
}
#endif

#if (INJHGDI_NUMCHL>6)
void InjHGdi_Chl6_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[6].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[6].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(6);
}
#endif

#if (INJHGDI_NUMCHL>7)
void InjHGdi_Chl7_ISR(void)
{
    uint8 numMCS;
    uint8 numMCSChl;

    numMCS = InjHGdi_Data.InjHGdi_ChlData[7].numMCS;
    numMCSChl = InjHGdi_Data.InjHGdi_ChlData[7].numMCSChl;
    /* notify the interrupt to reset pending IR (GTM.GtmMcsIrq_x) */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* save data for debug purposes */
    InjHGdi_Chl_HWIR(7);
}
#endif

/*******************************************************************************
      !!!!  InjHGdi_SynS0_Proc() must be called before InjHGdi_Drv_Trig() !!!!
      InjHGdi_Data.InjHGdi_DrvData.latestTimeStamp must be set to the actual TBU0
      value before setting up the first injection

      so process order must be:
      InjHGdi_SynS0_Proc() before any InjDD process
********************************************************************************/

void InjHGdi_SynS0_Proc(void)
{
    uint32 numStartedInj_u32;
    uint32 numStartedInjOld_u32;
    uint8 IdleCtr_u8;

    IdleCtr_u8 = InjHGdi_Data.InjHGdi_DrvData.IdleCtr;
    numStartedInj_u32 = InjHGdi_Data.InjHGdi_DrvData.numStartedInj;
    numStartedInjOld_u32 = InjHGdi_Data.InjHGdi_DrvData.numStartedInjOld;
    /* check if any injection occured since the last S0 synchro process */
    if(numStartedInj_u32 == numStartedInjOld_u32)
    {
        /* no injection started since the last synchro */
        IdleCtr_u8++;
        if(IdleCtr_u8 > InjHGdi_Data.InjHGdi_DrvData.numAvailableApplChl)
        {
            /* increase the idle counter until 720degCrs */
            IdleCtr_u8 = InjHGdi_Data.InjHGdi_DrvData.numAvailableApplChl;
        }
    }
    else
    {
        IdleCtr_u8 = 0;
    }

    if (IdleCtr_u8 >= InjHGdi_Data.InjHGdi_DrvData.numAvailableApplChl)
    {
        /* no injections since at least 720 degCrs, so set latest time stamp = actual time stamp */
        InjHGdi_Data.InjHGdi_DrvData.latestTimeStamp = rba_Gtm_GetTbuTs0();
    }

    InjHGdi_Data.InjHGdi_DrvData.numStartedInjOld = numStartedInj_u32;
    InjHGdi_Data.InjHGdi_DrvData.IdleCtr = IdleCtr_u8;
}
