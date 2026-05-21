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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "dsmaux_inf.h"

#ifndef DFES_PDTC_SY
  #error >>>> 'DFES_PDTC_SY' undefined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define DSMAUX_ST_POSTDRVPROC_IDLE 0u

#if  (DSMAUX_ST_POSTDRVPROC_IDLE == DSM_SYC_PSTDRV_BGN)
   ||(DSMAUX_ST_POSTDRVPROC_IDLE == DSM_SYC_PSTDRV_END)
   ||(DSMAUX_ST_POSTDRVPROC_IDLE == DSM_SYC_PREDRV)
    #error >>>> 'DSMAUX_ST_POSTDRVPROC_IDLE' is invalid
#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* postdrive / predrive following postdrive state machine */
uint8 DSM_stPostDrive;

/* SyC writes requests during SYC_POSTDRIVE, SYC_PREDRIVE
 * DSM writes during init(SYC_INI), reInit(SYC_DRIVE)
 * this assures consistency
 */
uint8 DSMAUX_stSycPostDrvReq;

/* write access only by cooperative central actor */
uint8 DSMAUX_stPostDrvProc;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


/**
 ***************************************************************************************************
 * This function is called if the ECU will be shut down, it finishes all states and prepares
 * all information for saving into eeprom.
 *
 *
 * This function delegate the necessary post drive actions to the central actor. The function
 * must be called as long as it returns 0. If all processing is done, the function returns 1.
 * After it has returned 1 it resets its state machine to the begin again, so that it can be
 * called later again (necessary for storing at begin and end of post drive, interrupted post
 * drive)
 *
 *
 *
 * \param      void (maybe in future the calling phase if necessary)
 * \return     0 if not finished, 1 if finished
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
/* CDG BSW rba_SyC component does not know DGS pragma concept
 * changed parameter signature to uint8_least because uint is not supported by CDG,
 * but CDG Std_Types.h are available to DGS */
uint8_least DSM_Postdrive(uint8_least stMode)
{
    uint8_least stReturn;            /* buffer for return value                                  */

    /* initialize return value */
    stReturn = 0;

    switch(stMode)
    {
        /* begin of postdrive handling */
        case DSM_SYC_PSTDRV_BGN:
        {
            DSMAUX_stSycPostDrvReq = DSM_SYC_PSTDRV_BGN;
            if (DSMAUX_stPostDrvProc == DSM_SYC_PSTDRV_BGN)
            {
                stReturn = 1;
            }
            break;
        }

        /* end of postdrive handling */
        case DSM_SYC_PSTDRV_END:
        {
            DSMAUX_stSycPostDrvReq = DSM_SYC_PSTDRV_END;
            if (DSMAUX_stPostDrvProc == DSM_SYC_PSTDRV_END)
            {
                stReturn = 1;
            }
            break;
        }

        /* predrive handling */
        case DSM_SYC_PREDRV:
        {
            DSMAUX_stSycPostDrvReq = DSM_SYC_PREDRV;
            if (DSMAUX_stPostDrvProc == DSM_SYC_PREDRV)
            {
                stReturn = 1;
            }
            break;
        }

        default:
        {
            /* return 1 to stop postdrive handling */
            stReturn = 1;
            break;
        }

    } /* end switch */
    return(stReturn);
}


/**
 ***************************************************************************************************
 * DSMAUX_PostDrv_Proc does DSM postdrive handling in context of central actor.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_PostDrv_Proc(void)
{
    switch(DSMAUX_stSycPostDrvReq)
    {
        /* begin of postdrive handling */
        case DSM_SYC_PSTDRV_BGN:
        {
            /* Signalize ASW that change of DC is detected: The flag is updated without any delay
             * even if the postdrive handling itself might be delayed due to it being blocked by
             * an active clear request */
            DSM_TripChgFinshd = FALSE;

            switch(DSM_stPostDrive)
            {
                case DSM_PSTDRV_IDLE :
                {
                    /* DSMDur postdrive handling - 40WUC counter for external ECUs updated */
                    DSMDur_Postdrive();

                    /* update dsmaux triggers and driving cycle status */
                    DSMAUX_Postdrive();

                    #if (DFES_PDTC_SY > 0)
                    /* 1st Call : Write the PDTC entries into the EEP location. This has to be done
                     immediately on entering the Postdrive and thereby making sure that PDTCs
                     are stored even in case of a cancelled Postdrive! Make this call
                     after HLC triggers are updated, as this is required to remove ERASED
                     PDTCs. The bit DFES_PDTCStore needs to be set to TRUE to request for
                     an EEP store. The storage of PDTCs will happen in the 200ms raster. Hence
                     a 200ms time gap is required for a storage request to be placed to the EEP
                     from this point. If there had been any pending clear request then this
                     storage will sometimes take more time than 200ms till the EEP write request
                     could be placed!  */
                    /* the first storage trigger is always present because of programming event detection */
                    #endif

                    /* trigger first storage always for programming event detection */
                    DFES_PDTCStore = TRUE;

                    /* next state */
                    /*DSM_stPostDrive = DSM_PSTDRV_BGN_MUL;*/

                    /* no break; continue with next state immediately */
                }

#if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB_TOT > 0))
                /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this task on purpose */
                case DSM_PSTDRV_BGN_MUL :
                {
                    /* Copy debounce ram into debounce envram */
                    DSM_DebEnvRamWrite();

                    /* next state */
                    DSM_stPostDrive = DSM_PSTDRV_BGN_CTDEL;

                    break;
                }
#else
                /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this task on purpose */
                case DSM_PSTDRV_BGN_MUL :
#endif

                /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this task on purpose */
                case DSM_PSTDRV_BGN_CTDEL :
                {
                    /* set marker for postdrive begin finished */
                    DSM_stPostDrive = DSM_PSTDRV_BGN_FINSHD;

                    /* PSTDRV_BGN handling finished */
                    DSMAUX_stPostDrvProc = DSM_SYC_PSTDRV_BGN;

                    break; // required because the following state would be DSM_PSTDRV_BLOCKED */
                }

                /* Postdrive blocked by DSM ReInit */
                case DSM_PSTDRV_BLOCKED :
                {
                    /* Do nothing, just wait until DSM Postdrive handling is restarted
                       This stage can be reached e.g. after fast T15 Off-On-Off when DSM ReInit
                       is still to complete although SYC_Postdrive is again active or when the clear
                       operation is in progress */
                    break;
                }

                default:
                {
                    /* stop PSTDRV_BGN handling */
                    DSMAUX_stPostDrvProc = DSM_SYC_PSTDRV_BGN;;
                    break;
                }
            }
            break;
        }

        /* end of postdrive handling */
        case DSM_SYC_PSTDRV_END:
        {
            switch(DSM_stPostDrive)
            {
                case DSM_PSTDRV_BGN_FINSHD :
                {
                    DFES_SetScanAllEntriesReq();

                    /* next state */
                    DSM_stPostDrive = DSM_PSTDRV_END_MUL;

                    break; // because we wait for central actor to process
                }

                case DSM_PSTDRV_END_MUL:
                {
                    /* busy waiting */
                    if(DFES_IsScanAllEntriesReqFinshd())
                    {
                        #if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB_TOT > 0))
                        /* Copy debounce ram into debounce envram */
                        DSM_DebEnvRamWrite();
                        #endif

                        /* next state */
                        DSM_stPostDrive = DSM_PSTDRV_END_DIUMPR;

                        #if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB_TOT > 0))
                        break;
                        #endif
                        /* no break; continue with next state immediately */
                    }
                    else
                    {
                        break;
                    }
                }

                /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this task on purpose */
                case DSM_PSTDRV_END_DIUMPR :
                {
                    /* busy waiting */
                    if (DIUMPR_GetScanState() > 0u)
                    {
                        /* save status after all ratios are scanned and calculated */
                        DIUMPR_SaveStatus();

                        /* next state */
                        DSM_stPostDrive = DSM_PSTDRV_END_DSMRDY;

                        /* no break; continue with next state immediately */
                    }
                    else
                    {
                        break;
                    }
                }

                /* MISRA RULE 16.3 VIOLATION: no break in last state; direct switch to this task on purpose */
                case DSM_PSTDRV_END_DSMRDY :
                {
                    /* busy waiting */
                    if (DSMRDY_GetScanState() > 0u)
                    {
                        /* set marker for postdrive end reached */
                        DSM_stPostDrive = DSM_PSTDRV_END_FINSHD;

                        /* PSTDRV_END handling finished */
                        DSMAUX_stPostDrvProc = DSM_SYC_PSTDRV_END;
                    }
                    break; // required because the following state would be DSM_PSTDRV_BLOCKED */
                }

                /* Postdrive blocked by DSM ReInit */
                case DSM_PSTDRV_BLOCKED :
                {
                    /* Do nothing. This stage is here only to place this comment...
                       In fact this stage should never be reached because when DSM Reinit
                       (started in SYC_Drive) sets DSM_PSTDRV_BLOCKED.the succeeding
                       DSM Postdrive State (called by SYC) is always DSM_SYC_PSTDRV_BGN and
                       never DSM_SYC_PSTDRV_END. Means, only stage DSM_PSTDRV_BLOCKED in
                       DSM_SYC_PSTDRV_BGN is actually required and effective. */
                    break;
                }

                default:
                {
                    /* stop PSTDRV_END handling */
                    DSMAUX_stPostDrvProc = DSM_SYC_PSTDRV_END;
                    break;
                }
            }
            break;
        }

        /* predrive handling */
        case DSM_SYC_PREDRV:
        {
            /* End of predrive handling in systemcontrol, next step will shutdown including the
               ENVRAM storage. Entering this stage the error memory will be locked. */

            /* lock error memory using diable mask */
            SrvB_SetBit(DFES_stCtlSetting, DFES_CTLSET_NVRAM_POS);

            /* initialize postdrive state with first handle of state machine.
               Required for projects which will call the init process before
               entering the predrive handling */
            if ((uint)DSM_stPostDrive == DSM_PSTDRV_IDLE)
            {
                /* init value must be equal with first handle of state machine below */
                DSM_stPostDrive = DSM_PSTDRV_END_FINSHD;
            }

            switch(DSM_stPostDrive)
            {
                case DSM_PSTDRV_END_FINSHD:
                {
                    DFES_SetScanAllEntriesReq();

                    /* next state */
                    DSM_stPostDrive = DSM_PSTDRV_PRE_PDTC;

                    break; // because we wait for central actor to process
                }

                case DSM_PSTDRV_PRE_PDTC:
                {
                    /* busy waiting */
                    if(DFES_IsScanAllEntriesReqFinshd())
                    {
                        #if (DFES_PDTC_SY > 0)
                        /* 2nd call : Write the PDTC entries into the EEP location. This has to be
                           done after the FCM is locked for further reporting. Since the write is
                           done in the shutdown its not possible to retry in case of write failure.
                           If the blocks are unchanged then EEP prevents second time update of the
                           block. hence, the update of the block has to be done before the sequence
                           so that if there are no new PDTC entries then the block will remain the
                           same thereby avoiding multiple write. !The bit DFES_PDTCStore needs
                           to be set to TRUE to request for an EEP store. This bit will be reset
                           in the 200ms raster if an EEPROM write request is placed. the
                           check in the sequencing section makes sure that the EEPEOM store
                           function is performed atleast once before the shutdown. set this bit
                           here only after all the active order has been processed!  */
                        DFES_PDTCStore = TRUE;
                        #endif

                        /* next state */
                        DSM_stPostDrive = DSM_PSTDRV_PRE_PDTCWAIT;
                    }
                    break; // because we wait for central actor to process
                }

                case DSM_PSTDRV_PRE_PDTCWAIT:
                {
#if (DFES_PDTC_SY > 0)
                    /* If PDTC is enabled, prolong shutdown till the second write request
                       is placed to the EEPROM. A write request could be delayed becasue
                       a pending write request due to clear in Postdrive. Till this
                       does not happen do not allow the sequencing to be performed! */
                    /* busy waiting */
                    if(DFES_PDTCStore == FALSE)
#endif
                    {
                        /* set marker for postdrive finished */
                        DSM_stPostDrive = DSM_PSTDRV_FINISHED;

                        /* SYC_PREDRV handling finished */
                        DSMAUX_stPostDrvProc = DSM_SYC_PREDRV;
                    }
                    break; // required because the following state would be DSM_PSTDRV_BLOCKED */
                }

                /* Postdrive blocked by DSM ReInit */
                case DSM_PSTDRV_BLOCKED :
                {
                    /* Do nothing. This stage is here only to place this comment...
                       In fact this stage should never be reached because when DSM Reinit
                       (started in SYC_Drive) sets DSM_PSTDRV_BLOCKED and is .the succeeding
                       DSM Postdrive State (called by SYC) is always DSM_SYC_PSTDRV_BGN and
                       never DSM_SYC_PREDRV. Means, only stage DSM_PSTDRV_BLOCKED in
                       DSM_SYC_PSTDRV_BGN is actually required and effective. */
                    break;
                }

                default:
                {
                    /* stop SYC_PREDRV handling */
                    DSMAUX_stPostDrvProc = DSM_SYC_PREDRV;
                    break;
                }
            }
            break;
        }

        default:
        {
            /* unknown SyC request, reset request to IDLE */
            DSMAUX_stSycPostDrvReq = DSMAUX_ST_POSTDRVPROC_IDLE;
            break;
        }
    } /* end switch */
}

