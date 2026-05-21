/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/**
 *********************************************************************************************************************
 * \moduledescription
 *              reset utilities
 *
 * \scope           API
 *********************************************************************************************************************
 */

/*
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
 */
#include "rba_Reset.h"
#include "rba_Reset_Prv.h"
#include "rba_MemLay.h"
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
#include "SchM_rba_Reset.h"  // calibration data variables
#include "Rte_Type.h"
#include "NvM.h"
#include "rba_SyC.h"
#include "MemIf.h"
#include "WdgIf.h"
#endif


/*
 *********************************************************************************************************************
 * Variables
 *********************************************************************************************************************
 */
/* variable in PORST-RAM-area which stores the last reset causes */
RBA_MEMLAY_USE_PORSTRAM (rba_Reset_Id_ten, rba_Reset_HistBuf_a[RBA_RESET_HISTBUF_SIZE]);
RBA_MEMLAY_USE_PORSTRAM (rba_Reset_ExtHistBuf_tst, rba_Reset_ExtHistBuf_ast[RBA_RESET_EXTHISTBUF_SIZE]);


/* variable for reset history buffer handling */
RBA_MEMLAY_USE_PORSTRAM (uint32, rba_Reset_PORSTDetected_u32);

#define RBA_RESET_START_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"
rba_Reset_ApplEnv_tst rba_Reset_ApplEnv_st;
#define RBA_RESET_STOP_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"


#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
#define RBA_RESET_START_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"
/* variable which stores the last application-triggered reset */
/* should be located in PROTRAM, because after a normal software reset the normal RAM will be cleared, */
/* this would lead to cyclic resets. PROTRAM is not cleared due to that no cyclic reset will occur */
RBA_MEMLAY_USE_PROTRAM(static rba_Reset_Id_ten, rba_Reset_LastResetTrigger_en);
/* variable which stores the last SWReset group */
static rba_Reset_Grp_ten rba_Reset_LastResetGrpId_en;
/* old value for reinit of HistoryBuffer */
static uint8 rba_Reset_rstOldResetHistBuf_u8;
/* old value for reinit of ExtHistoryBuffer */
static uint8 rba_Reset_rstOldResetExtHistBuf_u8;
/* structure for INCA usage */
static rba_Reset_ApplEnv_ImplType_tst rba_Reset_ApplEnvImplType_st;

#define RBA_RESET_STOP_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"

/*
 *********************************************************************************************************************
 * used functions
 *********************************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_RESET_START_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"
/**
 *********************************************************************************************************************
 * rba_Reset_Monitor_Ini -
 *
 * This function is for copy the SWResetID, SWResetGrp, SWResetUserDefinedValue, and SWResetLocation
 * to global variables which are accessable with INCA.
 * Although the reset reason will we copied to the SWResetHistoryBuffer and the SWResetTrigger will
 * be initialised.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
void rba_Reset_Monitor_Ini(void)
{
    uint8 diff_u8;
    uint32 i;
    uint32 j;
    uint32 adInfBlk_u32;
    uint32 visible_u32;
    uint32 loopBrk_u32;
    rba_Reset_ExtHist_tst *HistBuf_pst;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr_pst;
    NvM_RequestResultType stNvMRequestResult;

    adInfBlk_u32 = 0uL;

    /* copy data from reset-structure to INCA-Reset-structure */
    rba_Reset_ApplEnv_st.TiStampCurr_u64       = rba_Reset_Env_pst->TiStampCurr_u64;
    rba_Reset_ApplEnvImplType_st.Loc_u32       = rba_Reset_Env_pst->Loc_u32;
    rba_Reset_ApplEnv_st.Loc_u32               = rba_Reset_Env_pst->Loc_u32;
    rba_Reset_ApplEnvImplType_st.UserValue_u32 = rba_Reset_Env_pst->UserDefined_u32;
    rba_Reset_ApplEnv_st.UserValue_u32         = rba_Reset_Env_pst->UserDefined_u32;
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    rba_Reset_ApplEnvImplType_st.Id_en         = (uint16)rba_Reset_Env_pst->Type_en;
    rba_Reset_ApplEnv_st.Id_en                 = rba_Reset_Env_pst->Type_en;
    rba_Reset_ApplEnvImplType_st.Grp_en        = (uint8)rba_Reset_Env_pst->Grp_en;
    rba_Reset_ApplEnv_st.Grp_en                = rba_Reset_Env_pst->Grp_en;
#else
    rba_Reset_ApplEnvImplType_st.Id_en         = (uint32)rba_Reset_Env_pst->Type_en;
    rba_Reset_ApplEnv_st.Id_en                 = rba_Reset_Env_pst->Type_en;
    rba_Reset_ApplEnvImplType_st.Grp_en        = (uint32)rba_Reset_Env_pst->Grp_en;
    rba_Reset_ApplEnv_st.Grp_en                = rba_Reset_Env_pst->Grp_en;
#endif	
    rba_Reset_ApplEnvImplType_st.CntrRst_u8    = rba_Reset_Env_pst->CntrReset_u8;
    rba_Reset_ApplEnv_st.CntrRst_u8            = rba_Reset_Env_pst->CntrReset_u8;

    if(rba_Reset_PORSTDetected_u32 != RBA_RESET_PORSTPATTERN)
    {
        /* MR12 RULE 10.5 VIOLATION: cast from unsigned type to enum does not make a problem */
        /* set init value for triggering a reset via an application tool */
        rba_Reset_LastResetTrigger_en   = (rba_Reset_Id_ten)SchM_CData_rba_Reset_rba_Reset_xTrgId_C();
        /* set init value for reset group id */
        rba_Reset_LastResetGrpId_en     = (rba_Reset_Grp_ten)SchM_CData_rba_Reset_rba_Reset_xGrpId_C();
        /* load ResetHistBuf from NvM */
        if (E_OK != NvM_ReadBlock(NvMConf_NvMBlockDescriptor_rba_Reset_HistBuf_Blk, &rba_Reset_HistBuf_a))
        {
            ;                                                                             /* order was not accepted */
        }
        else
        {                                               /* order was accepted, loop until the NvM order is finished */
            do
            {
                /* trigger watchdog */
                WdgIf_Rb_WatchDogHandle();
                /* Schedule main functions necessary for NvM operation */
                NvM_MainFunction();
                /* Schedule MemIf main function */
                MemIf_Rb_MainFunction();
                /* Get the current status of the NvM block */
                (void)NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_Reset_HistBuf_Blk, &stNvMRequestResult);
            }
            while (stNvMRequestResult == NVM_REQ_PENDING);
        }
        /* load ExtResetHistBuf from NvM */
        if (E_OK != NvM_ReadBlock(NvMConf_NvMBlockDescriptor_rba_Reset_ExtHistBuf_Blk, &rba_Reset_ExtHistBuf_ast))
        {
            ;                                                                             /* order was not accepted */
        }
        else
        {                                               /* order was accepted, loop until the NvM order is finished */
            do
            {
                /* trigger watchdog */
                WdgIf_Rb_WatchDogHandle();
                /* Schedule main functions necessary for NvM operation */
                NvM_MainFunction();
                /* Schedule MemIf main function */
                MemIf_Rb_MainFunction();
                /* Get the current status of the NvM block */
                (void)NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_Reset_ExtHistBuf_Blk, &stNvMRequestResult);
            }
            while (stNvMRequestResult == NVM_REQ_PENDING);
        }

        rba_Reset_PORSTDetected_u32 = RBA_RESET_PORSTPATTERN;
    }
    /* get address of reset history buffer from SB */
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x5, &InfTab_EntryPtr_pst))
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        adInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;
    }
    else
    {
        rba_Reset_Request(RBA_RESET_GRP_BSW_DEFAULT_E, RBA_RESET_INFOBLK_FAULT, 3uL);
    }

    /* **************************************************************************************************************/
    /* reset history buffer and extended reset history buffer - handling                                            */
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    /* get address of history buffer in BootCtrl */
    HistBuf_pst = (rba_Reset_ExtHist_tst *)adInfBlk_u32;

    /* calculate number of new entries in history buffer in BootCtrl */
    diff_u8 = (uint8)((uint8)rba_Reset_Env_pst->CntrReset_u8 - (uint8)HistBuf_pst->Index_u8);
    /* update index for next calculation */
    HistBuf_pst->Index_u8 = rba_Reset_Env_pst->CntrReset_u8;
    /* limit to maximum number of reset history buffer size */
    if(diff_u8 >= RBA_RESET_HISTBUF_SIZE)
    {
        diff_u8 = RBA_RESET_HISTBUF_SIZE;
    }

    for(i=(diff_u8); i>0uL; i--)
    {   /* do normal reset history buffer handling                                                       */
        /* check for visibility configuration of resets -> only relevant for normal reset history buffer */
        /* not for extended reset history bufffer                                                        */
        visible_u32 = 0uL;
        /* special handling for traps -> only one entry in the traptab for all traps */
        if (HistBuf_pst->IdBuffer_u16[i-1uL] >= RBA_RESET_CPU0_TRAPIDOFFSET)
        {
            if(((uint32)((RBA_RESET_GETCONFIG( (*rba_Reset_CurConf_ppcst)->ConfTable_acpcu8, 5uL, 0uL)
                 & (uint32)RBA_RESET_HISTBUFVIS_MSK)>>7uL)) == (uint32)RBA_RESET_HISTBUF_VISIBLE)
            {
                visible_u32 = 1uL;
            }
        }
        else
        {
            if(((uint32)((RBA_RESET_GETCONFIG( (*rba_Reset_CurConf_ppcst)->ConfTable_acpcu8,
                                               (uint32)(((uint32)HistBuf_pst->IdBuffer_u16[i-1uL] & (uint32)RBA_RESET_CONFTABLE_MSK)>>12uL),
                                               (uint32)((uint32)HistBuf_pst->IdBuffer_u16[i-1uL] & (uint32)RBA_RESET_CONFID_MSK) )
                              & (uint32)RBA_RESET_HISTBUFVIS_MSK) >> 7uL) ) == (uint32)RBA_RESET_HISTBUF_VISIBLE)
            {
                visible_u32 = 1uL;
            }
        }
        /* update reset history buffer */
        if(visible_u32 == 1uL)
        {
            for(j=((uint32)RBA_RESET_HISTBUF_SIZE-1uL); j>0uL; j--)
            {
                rba_Reset_HistBuf_a[j] = rba_Reset_HistBuf_a[j-1uL];
            }
            /* MR12 RULE 10.5 VIOLATION: cast from unsigned type to enum does not make a problem */
            rba_Reset_HistBuf_a[0uL] = (rba_Reset_Id_ten)HistBuf_pst->IdBuffer_u16[i-1uL];
        }
    }

    for(i=(diff_u8); i>0uL; i--)
    {   /* do extended reset history buffer handling */
        loopBrk_u32 = 0uL;
        /* update extended reset history buffer */
        for(j=0uL; j<(uint32)RBA_RESET_EXTHISTBUF_SIZE; j++)
        {
            /* MR12 RULE 10.5 VIOLATION: cast from unsigned type to enum does not make a problem */
            /* look if id is always included in extended reset history buffer */
            if(rba_Reset_ExtHistBuf_ast[j].ResetId_en == (rba_Reset_Id_ten)HistBuf_pst->IdBuffer_u16[i-1uL])
            {
                rba_Reset_ExtHistBuf_ast[j].Cntr_u16++;
                if(rba_Reset_AddInfo_pst->Version_u16 >= 3uL)
                {
                    rba_Reset_ExtHistBuf_ast[j].Addr_u32 = HistBuf_pst->Addr_u32[i-1uL];
                }
                else
                {
                    rba_Reset_ExtHistBuf_ast[j].Addr_u32 = 0uL;
                }
                loopBrk_u32 = 1uL;    /* id is found */
                break;
            }
        }
        if(loopBrk_u32 == 0uL)
        {   /* if id is not included in extended history buffer -> add it */
            for(j=0uL; j<(uint32)RBA_RESET_EXTHISTBUF_SIZE; j++)
            {
                if(rba_Reset_ExtHistBuf_ast[j].ResetId_en == RBA_RESET_POWERON_E)
                {
                    rba_Reset_ExtHistBuf_ast[j].ResetId_en = (rba_Reset_Id_ten)HistBuf_pst->IdBuffer_u16[i-1uL];
                    rba_Reset_ExtHistBuf_ast[j].Cntr_u16++;
                    if(rba_Reset_AddInfo_pst->Version_u16 >= 3uL)
                    {
                        rba_Reset_ExtHistBuf_ast[j].Addr_u32 = HistBuf_pst->Addr_u32[i-1uL];
                    }
                    else
                    {
                        rba_Reset_ExtHistBuf_ast[j].Addr_u32 = 0uL;
                    }
                    break;
                }
            }
        }
    }

    /* initialise trigger variables for reset triggered from application */
    rba_Reset_rstOldResetHistBuf_u8    = SchM_CData_rba_Reset_rba_Reset_rstHistBuf_C();
    rba_Reset_rstOldResetExtHistBuf_u8    = SchM_CData_rba_Reset_rba_Reset_rstExtHistBuf_C();
}


/**
 *********************************************************************************************************************
 * rba_Reset_Monitor_Proc -
 *
 * This function should be called periodically in ASW. If via INCA or other tool the application
 * data rba_Reset_xTrgId_C is changed the value will be taken for execute a SWReset.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
void rba_Reset_Monitor_Proc(void)
{
    static rba_Reset_StateHistBufProc_ten rba_Reset_HistBufProc_en;               /* state variable of the function */
    static uint32 rba_Reset_RstHistBuf_u32;
    uint32 i;
    Std_ReturnType ret;
    NvM_RequestResultType Result;

    /* MR12 RULE 10.5 VIOLATION: cast from unsigned type to enum does not make a problem */
    if(rba_Reset_LastResetTrigger_en != (rba_Reset_Id_ten)SchM_CData_rba_Reset_rba_Reset_xTrgId_C())
    {   /* reset should be executed. Triggered from application tool */
        if( (rba_Reset_LastResetGrpId_en == (rba_Reset_Grp_ten)SchM_CData_rba_Reset_rba_Reset_xGrpId_C())||
            (rba_Reset_LastResetGrpId_en > RBA_RESET_GRP_NUMASW_E) )
        {   /* no new group is set or applicated group number is greater than the maxmimum number of configured     */
            /* groups -> take default group for reset monitor                                                       */
            rba_Reset_LastResetGrpId_en = RBA_RESET_GRP_BSW_DEFAULT_E;
        }
        else
        {   /* set group value to applicated value                                                                  */
            rba_Reset_LastResetGrpId_en = (rba_Reset_Grp_ten)SchM_CData_rba_Reset_rba_Reset_xGrpId_C();
        }
        /* store triggered reset id - so that after reset this reset will not be triggered again */
        rba_Reset_LastResetTrigger_en   = (rba_Reset_Id_ten)SchM_CData_rba_Reset_rba_Reset_xTrgId_C();
        /* MR12 RULE 13.5 VIOLATION: SchM_CData_rba_Reset_rba_Reset_xTrgId_C() is no function due to that no problem */
        /* trigger only ASW resets or ASW softresets */
        if( (SchM_CData_rba_Reset_rba_Reset_xTrgId_C() < RBA_RESET_ASWSWRIDOFFSET)      ||
            ( (SchM_CData_rba_Reset_rba_Reset_xTrgId_C() > ((uint32)RBA_RESET_NUM_ASW-1uL)) &&
              (SchM_CData_rba_Reset_rba_Reset_xTrgId_C() < RBA_RESET_ASWSFTRIDOFFSET) ) ||
            (SchM_CData_rba_Reset_rba_Reset_xTrgId_C() > ((uint32)RBA_RESET_NUM_ASW_SOFTRST-1uL)) )
        {
            rba_Reset_Request(rba_Reset_LastResetGrpId_en, RBA_RESET_BSW_DEFAULT_E, 0uL);
        }
        else
        {
            /* MR12 RULE 10.5 VIOLATION: cast from unsigned type to enum does not make a problem */
            rba_Reset_Request(rba_Reset_LastResetGrpId_en,
                              (rba_Reset_Id_ten)SchM_CData_rba_Reset_rba_Reset_xTrgId_C(), 0uL);
        }
    }

    /* Handling of Reset_xHistBuf initialisation in EEP */
    switch(rba_Reset_HistBufProc_en)
    {
        case RBA_RESET_HISTBUF_IDLE:                                   /* look if application parameter has changed */
        {
            rba_Reset_RstHistBuf_u32 = 0uL;
            if(rba_Reset_rstOldResetHistBuf_u8 != SchM_CData_rba_Reset_rba_Reset_rstHistBuf_C())
            {
                rba_Reset_RstHistBuf_u32 = 1uL;
                rba_Reset_HistBufProc_en = RBA_RESET_HISTBUF_INIT;
            }
            if(rba_Reset_rstOldResetExtHistBuf_u8 != SchM_CData_rba_Reset_rba_Reset_rstExtHistBuf_C())
            {
                rba_Reset_RstHistBuf_u32 = 2uL;
                rba_Reset_HistBufProc_en = RBA_RESET_HISTBUF_INIT;
            }
            break;
        }

        case RBA_RESET_HISTBUF_INIT:                                            /* initialise Reset_xHistBuf in EEP */
        {
            ret = 0;

            if(rba_Reset_RstHistBuf_u32 == 1uL) /* reset history buffer */
            {
                /* store old state -> new trigger only by changing the application parameter */
                rba_Reset_rstOldResetHistBuf_u8 = SchM_CData_rba_Reset_rba_Reset_rstHistBuf_C();


                /* initialise HistoryBuffer */
                for(i=0uL; i<(uint32)RBA_RESET_HISTBUF_SIZE; i++)                                     /* clear history buffer */
                {
                    rba_Reset_HistBuf_a[i] = RBA_RESET_POWERON_E;
                }

                /* Save initialized data to the Flash */
                ret = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_Reset_HistBuf_Blk, &rba_Reset_HistBuf_a[0uL]);
            }
            else
            {
                if(rba_Reset_RstHistBuf_u32 == 2uL) /* extended reset history buffer */
                {
                    /* store old state -> new trigger only by changing the application parameter */
                    rba_Reset_rstOldResetExtHistBuf_u8 = SchM_CData_rba_Reset_rba_Reset_rstExtHistBuf_C();

                    /* initialise HistoryBuffer */
                    for(i=0uL; i<(uint32)RBA_RESET_EXTHISTBUF_SIZE; i++)                              /* clear history buffer */
                    {
                        rba_Reset_ExtHistBuf_ast[i].ResetId_en = RBA_RESET_POWERON_E;
                        rba_Reset_ExtHistBuf_ast[i].Cntr_u16 = 0u;
                        rba_Reset_ExtHistBuf_ast[i].Addr_u32 = 0uL;

                    }

                    /* Save initialized data to the Flash */
                    ret = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_Reset_ExtHistBuf_Blk,
                                         &rba_Reset_ExtHistBuf_ast[0uL]);
                }
            }


            if(ret != E_OK)
            {
                /* Order was not accepted, reset state machine */
                rba_Reset_HistBufProc_en = RBA_RESET_HISTBUF_IDLE;
            }
            else
            {
                /* Order was accepted, poll for order result next */
                rba_Reset_HistBufProc_en = RBA_RESET_HISTBUF_INITPOLL;
            }
            break;
        }

        case RBA_RESET_HISTBUF_INITPOLL:                              /* poll initialisation of Reset HistoryBuffer */
        {
            if(rba_Reset_RstHistBuf_u32 == 1uL) /* reset history buffer */
            {
                /* Poll the NvM job result */
                (void)NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_Reset_HistBuf_Blk, &Result);
                /* Check the job result of the Reset history buffer job */
                if(Result == NVM_REQ_PENDING)
                {
                    /* Job is still pending, just wait */
                    ;
                }
                else
                {
                    /* Order was not accepted or Error occured, reset state machine */
                    rba_Reset_HistBufProc_en = RBA_RESET_HISTBUF_IDLE;
                }
            }

            if(rba_Reset_RstHistBuf_u32 == 2uL) /* extended reset history buffer */
            {
                /* Poll the NvM job result */
                (void)NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_Reset_ExtHistBuf_Blk, &Result);
                /* Check the job result of the Reset history buffer job */
                if(Result == NVM_REQ_PENDING)
                {
                    /* Job is still pending, just wait */
                    ;
                }
                else
                {
                    /* Order was not accepted or Error occured, reset state machine */
                    rba_Reset_HistBufProc_en = RBA_RESET_HISTBUF_IDLE;
                }
            }

            break;
        }

        default:
        {
            break;
        }
    }
}


/**
 *********************************************************************************************************************
 * rba_Reset_Monitor_Shutdown -
 *
 * This function should be called in the shutdown. It will store the reset history buffer in the EEP
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
void rba_Reset_Monitor_Shutdown(void)
{
    NvM_Rb_StatusType stNvM_en;
    MemIf_StatusType stMemIf_en;

    /* write ResetHistoryBuffer to the flash via NvM */
    if(E_OK != NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_Reset_HistBuf_Blk, &rba_Reset_HistBuf_a))
    {
        ;                                                                             /* order was not accepted */
    }
    else
    {    /* Execute order */
        do
        {
            /* Check if there was a new wakeup event */
            rba_SyC_ShutdownServices_CheckWakeup();
            /* Serve external watchdog */
            WdgIf_Rb_WatchDogHandle();
            /* Schedule NvM main function */
            NvM_MainFunction();
            /* Get the current overall status of NvM */
            (void)NvM_Rb_GetStatus(&stNvM_en);
            /* Schedule MemIf main function */
            MemIf_Rb_MainFunction();
            /* Get the current overall status of MemIf */
            stMemIf_en = MemIf_Rb_GetStatus();
        }
        while ((stNvM_en == NVM_RB_STATUS_BUSY) || (stMemIf_en == MEMIF_BUSY));
    }

    /* write ExtendedResetHistoryBuffer to the flash via NvM */
    if(E_OK != NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_Reset_ExtHistBuf_Blk, &rba_Reset_ExtHistBuf_ast))
    {
        ;                                                                             /* order was not accepted */
    }
    else
    {    /* Execute order */
        do
        {
            /* Check if there was a new wakeup event */
            rba_SyC_ShutdownServices_CheckWakeup();
            /* Serve external watchdog */
            WdgIf_Rb_WatchDogHandle();
            /* Schedule NvM main function */
            NvM_MainFunction();
            /* Get the current overall status of NvM */
            (void)NvM_Rb_GetStatus(&stNvM_en);
            /* Schedule MemIf main function */
            MemIf_Rb_MainFunction();
            /* Get the current overall status of MemIf */
            stMemIf_en = MemIf_Rb_GetStatus();
        }
        while ((stNvM_en == NVM_RB_STATUS_BUSY) || (stMemIf_en == MEMIF_BUSY));
    }
}
#endif
#define RBA_RESET_STOP_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
