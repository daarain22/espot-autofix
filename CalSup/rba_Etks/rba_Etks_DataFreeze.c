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
</RBHead>*/

/*!
 * \rba_comp rba_Etks
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"
#include "Mcu.h"
#include "WdgIf.h"
#if (!defined(WDGIF_AR_RELEASE_MAJOR_VERSION) || (WDGIF_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(WDGIF_AR_RELEASE_MINOR_VERSION) || (WDGIF_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SCU_H
#include RBA_REG_OVC_H
#include RBA_REG_EMEM_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_PFLASH_H /* contains cal remap = overlay registers */
#endif

#include "rba_MemLay.h"

#if (RBA_ETKS_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#include "rba_Etks_Prv.h"

#ifdef RBA_ETKS_ENABLE
/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/* Etks-SaftyMailbox */
#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
volatile rba_Etks_SafetyMailbox_tst rba_Etks_SafetyMailbox_st;
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_VAR_CLEARED_32
#include "rba_Etks_MemMap.h"
uint32 (*rba_Etks_CheckSafetyFunc_pf)(void);
#define RBA_ETKS_STOP_SEC_VAR_CLEARED_32
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Etks_MemMap.h"
rba_Etks_stDataFreeze_ten rba_Etks_stDataFreeze_en;
#define RBA_ETKS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_VAR_CLEARED_8
#include "rba_Etks_MemMap.h"
uint8 rba_Etks_ctSentTST0_u8;
#define RBA_ETKS_STOP_SEC_VAR_CLEARED_8
#include "rba_Etks_MemMap.h"
/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Etks_CheckSaftyMBVersion - function checks version of safty mailbox.
 *
 * function checks version of safty mailbox. Version 0x00010000 (V0.1.0.0) supported
 *
 * \param   void
 * \return  boolean TRUE: Version is Ok, FALSE: wrong version
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
boolean rba_Etks_CheckSafetyMBVersion (void)
{
    boolean retval_b;
    retval_b = FALSE;
    /* Check version of version pattern of safty mailbox written by tool */
    /* is Etks active? */
    if(rba_Etks_Prv_stActive_u8 != 0)
    {
        if (rba_Etks_SafetyMailbox_st.Version_u32 == RBA_ETKS_SAFETYMAILBOX_VERSION)
        {
            retval_b = TRUE;
        }
    }
    return retval_b;
}

/**
 ***************************************************************************************************
 * rba_EtkS_DataFreeze_Init - function initializies safty mailbox.
 *
 *  Function initializies safty mailbox after check of mailbox version
 *
 * \param   void
 * \return  void
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_EtkS_DataFreeze_Init (void)
{
    /* is Etks active? */
    if(rba_Etks_Prv_stActive_u8 != 0)
    {
#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
        if (rba_Etks_SafetyMailbox_st.Pattern_u32 == RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_FINISHED)
        {
            /* Disable AB1_LOCK in case of datafreeze finished */
            rba_EtkS_CalWup_AB1En();
        }
#endif
        /* set datafreeze statemachine to idle */
        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_IDLE;
        rba_Etks_ctSentTST0_u8 = 0;
        /* set Version to 0x0 */
        rba_Etks_SafetyMailbox_st.Version_u32 = 0x0uL;
        /* set safty mailbox pattern to IDLE */
        rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_IDLE;

    }
}
/**
 ***************************************************************************************************
 * rba_EtkS_DataFreezeReq - function check safty state by call of callback function.
 *
 *
 * \param   void
 * \return  uint32 RBA_ETKS_SAFESTATE_OK - Safe state is approached, Data Freeze can be started
                   RBA_ETKS_SAFESTATE_NOK - Safe state is not approached, Data Freeze can not be started
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_EtkS_DataFreezeReq (void)
{
    uint32 retval_u32;
    retval_u32 = RBA_ETKS_SAFESTATE_NOK;
    /* check if there is a user function to call */
    if (rba_Etks_CheckSafetyFunc_pf != NULL_PTR)
    {
        /* call callback function */
        retval_u32 =(*rba_Etks_CheckSafetyFunc_pf)();

    }
    /* call callback function */
    return retval_u32 ;
}
#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
/**
 ***************************************************************************************************
 * rba_EtkS_CalWup_AB1Dis - function disables AB1 reaction of supported power supply module.
 *
 *  Function call WdgIf function to set TST0 bit to true in power supply module
 *  Function could be called after rba_IoSigPwr Init, rba_IoExtDev_Cy327_Init and SPI Init
 *
 * \param   void
 * \return  void
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_EtkS_CalWup_AB1Dis (void)
{
    Std_ReturnType ret_s;
    /* reset TST0 Bit to 1 */
    /* function returns currently allways E_OK */
    ret_s = WdgIf_Rb_SetReg_Tst0(TRUE);
    (void)ret_s;
}

/**
 ***************************************************************************************************
 * rba_EtkS_CalWup_AB1En - function resets AB1 reaction of supported power supply module.
 *
 *  Function call WdgIf function to reset TST0 bit to false in power supply module
 *  Function could be called after rba_IoSigPwr Init, rba_IoExtDev_Cy327_Init and SPI Init
 *
 * \param   void
 * \return  void
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_EtkS_CalWup_AB1En (void)
{
    Std_ReturnType ret_s;
    /* reset TST0 Bit to 0 */
    /* function returns currently allways E_OK */
    ret_s = WdgIf_Rb_SetReg_Tst0(FALSE);
    (void)ret_s;
}

/**
 ***************************************************************************************************
 * rba_EtkS_CalWup_GetStTST0 - function returns state of TST0
 *
 *  Function call WdgIf function to reset TST0 bit to false in power supply module
 *  Function could be called after rba_IoSigPwr Init, rba_IoExtDev_Cy327_Init and SPI Init
 *
 * \param   void
 * \return  uint32
 * \retval  0: Not set
 *          1: TST0 is set
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_EtkS_CalWup_GetStTST0 (void)
{
    Std_ReturnType ret_s;
    uint32 retval_u32;
    boolean stTST0_b;

    retval_u32 = 0uL;
    /* reset TST0 Bit to 0 */
    /* function returns currently allways E_OK */
    ret_s = WdgIf_Rb_GetReg_Tst0(&stTST0_b);
    if (ret_s == E_OK)
    {
        if (stTST0_b != FALSE)
        {
            retval_u32 = 1uL;
        }
    }
    return retval_u32;
}

/**
 ***************************************************************************************************
 * rba_EtkS_DataFreezeCalWup_Proc - rba_Etks DataFreeze process.
 *
 * Process checks state of Data Freeze Mailbox. Process is called every 10ms in calibration wakeup mode
 *
 * \param   void
 * \return  void
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_EtkS_DataFreezeCalWup_Proc (void)
{
    rba_Etks_stDataFreeze_ten stDataFreeze_en;

    /* is Etks active? */
    if(rba_Etks_Prv_stActive_u8 != 0)
    {
        stDataFreeze_en = rba_Etks_stDataFreeze_en;
        switch (stDataFreeze_en)
        {
            case RBA_ETKS_DATAFREEZE_IDLE:
            {
                /* check version of Safety mailbox set by tool */
                if ( rba_Etks_CheckSafetyMBVersion() != FALSE )
                {
                    if ( RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_REQUEST == rba_Etks_SafetyMailbox_st.Pattern_u32 )
                    {
                        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_SETTST0;
                    }
                }
                break;
            }
            case RBA_ETKS_DATAFREEZE_SETTST0:
            {
                /* state not reached in normal drive mode */
                /* Disable AB1 */
                rba_EtkS_CalWup_AB1Dis();
                rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_CHECKTST0;
                break;
            }
            case RBA_ETKS_DATAFREEZE_CHECKTST0:
            {
                /* state not reached in normal drive mode */
                /* check state of TST0 */
                if ( 1uL == rba_EtkS_CalWup_GetStTST0() )
                {
                    /* Data freeze could be done */
                    rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_SAFE_STATE_DATA;
                }
                else
                {
                    if (rba_Etks_ctSentTST0_u8 < 50)
                    {
                        /* TST0 not set, Datafreeze could not started, set Bit TST0 again */
                        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_SETTST0;
                        rba_Etks_ctSentTST0_u8++;
                    }
                    else
                    {
                        /* TST0 could not set, leave with error condition */
                        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_ERRORCONDITION;
                    }
                }
                break;
            }
            case RBA_ETKS_DATAFREEZE_ERRORCONDITION:
            {
                if ( rba_Etks_SafetyMailbox_st.Pattern_u32 == RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_REQUEST)
                {
                    /* write error code, TST0 cannot set to mailbox */
                    rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_DATAFREEZETST0_ERROR;
                }
                else if (rba_Etks_SafetyMailbox_st.Pattern_u32 == RBA_ETKS_SAFETYMAILBOX_IDLE)
                {
                    /* Datafreeze state machine is set to IDLE by tool */
                    /* Mailbox pattern and Version is set by tool */
                    rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_IDLE;
                }
                else
                {
                    /* no valid request: do nothing */
                }
                break;
            }
            case RBA_ETKS_DATAFREEZE_REQUESTED:
            case RBA_ETKS_DATAFREEZE_WAIT:
            default:
            {
                /* do nothing */
                break;
            }
        }
    }
}
/* (RBA_ETKS_CALWUP_ENABLE == STD_ON) */
#endif

/**
 ***************************************************************************************************
 * rba_EtkS_DataFreeze_Proc - rba_Etks DataFreeze process.
 *
 * Process checks state of Data Freeze Mailbox. Process is called every 10ms normal drive mode
 *
 * \param   void
 * \return  void
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_EtkS_DataFreeze_Proc (void)
{
    rba_Etks_stDataFreeze_ten stDataFreeze_en;
    uint32                    stCallback_u32;

    stDataFreeze_en = rba_Etks_stDataFreeze_en;
    /* Etks is active */
    if(rba_Etks_Prv_stActive_u8 != 0)
    {
        switch (stDataFreeze_en)
        {
            case RBA_ETKS_DATAFREEZE_IDLE:
            {
                if ( rba_Etks_CheckSafetyMBVersion() != FALSE )
                {
                    if ( RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_REQUEST == rba_Etks_SafetyMailbox_st.Pattern_u32 )
                    {
                        /* data freeze is requested */
                        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_REQUESTED;
                    }
                }
                break;
            }
            case RBA_ETKS_DATAFREEZE_REQUESTED:
            {
                /* Check for safety state before start of Data Freeze */
                stCallback_u32 = rba_EtkS_DataFreezeReq();
                if( RBA_ETKS_SAFESTATE_OK == stCallback_u32 )
                {
                    /* Data freeze could be done */
                    rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_SAFE_STATE_DATA;
                    rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_CHECKED;
                }
                else if (RBA_ETKS_SAFESTATE_BUSY == stCallback_u32)
                {
                    rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_WAIT_FOR_SAFE_STATE;
                    rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_WAIT;
                }
                else
                {
                    rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_ERRORCONDITION;
                }
                break;
            }
            case RBA_ETKS_DATAFREEZE_WAIT:
            {
                /* Check if datafreeze is canceled */
                if ( RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_CANCELED == rba_Etks_SafetyMailbox_st.Pattern_u32 )
                {
                    /* data freeze is canceled by user */
                    rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_IDLE;
                    rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_IDLE;
                }
                else
                {
                    /* Check for safety state before start of Data Freeze */
                    stCallback_u32 = rba_EtkS_DataFreezeReq();
                    if( RBA_ETKS_SAFESTATE_OK == stCallback_u32 )
                    {
                        /* Data freeze could be done */
                        rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_SAFE_STATE_DATA;
                        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_CHECKED;
                    }
                    else if (RBA_ETKS_SAFESTATE_BUSY == stCallback_u32)
                    {
                        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_WAIT;
                    }
                    else
                    {
                        rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_ERRORCONDITION;
                    }
                }
                break;
            }
            case RBA_ETKS_DATAFREEZE_ERRORCONDITION:
            {
                if (( rba_Etks_SafetyMailbox_st.Pattern_u32 == RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_REQUEST  ) ||
                    ( rba_Etks_SafetyMailbox_st.Pattern_u32 == RBA_ETKS_SAFETYMAILBOX_WAIT_FOR_SAFE_STATE ))
                {
                    /* write error code, safe state not approched */
                    rba_Etks_SafetyMailbox_st.Pattern_u32 = RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_ERROR;
                }
                else if (rba_Etks_SafetyMailbox_st.Pattern_u32 == RBA_ETKS_SAFETYMAILBOX_IDLE)
                {
                    /* Datafreeze state machine is set to IDLE by tool */
                    /* Mailbox pattern and Version is set by tool */
                    rba_Etks_stDataFreeze_en = RBA_ETKS_DATAFREEZE_IDLE;
                }
                else
                {
                    /* no valid request: do nothing */
                }
                break;
            }
#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
            case RBA_ETKS_DATAFREEZE_SETTST0:
            case RBA_ETKS_DATAFREEZE_CHECKTST0:
#endif
            case RBA_ETKS_DATAFREEZE_CHECKED:
            default:
            {
                /* do nothing */
                break;
            }
        }
    }
}

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* RBA_ETKS_ENABLE */
#endif
/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
