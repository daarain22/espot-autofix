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
 ***********************************************************************************************************************
 * \moduledescription
 *              Dynamic memory emulation driver
 *
 * \scope           API
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_Dme.h"

#include "Mcu.h"
#include "rba_BswSrv.h" /* required by rba_Dme_Prv.h */
#include "rba_MemLay.h" /* required by rba_Dme_Prv.h */
#include "rba_Reg.h"    /* required by rba_Dme_Prv.h */

#include "rba_Dme_Prv.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 ***********************************************************************************************************************
 * rba_Dme_Background_Proc - called from idle task.
 *
 * Finishes DME processes which may take a longer time than possible to be processed in direct call.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_Background_Proc(void)
{
    uint32 tiBgStart_u32 = Mcu_Rb_GetSysTicks();
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_ps is not modified after initial init */
    uint32 stReset_u32 = Ram_cpst->stReset_u8;

    /* handle reset request */
    if(stReset_u32 != 0u)
    {
        /* Reset actions, which are not required in Init-Task:  */
        /* *UserData_pst is not retained over Reset              */
        rba_Dme_UserData_tst* UserData_pst = &rba_Dme_UserData_ast[0];
        uint32 ctLoop_u32 = RBA_DME_NUM_USER;

        #if (MCU_RB_NR_OF_AVL_CORES > 1)
        SchM_Enter_rba_Dme_SetRequest();  /* lock only required on MultiCore systems for background inhibit */
        #endif
        /* Search for busy users in the first call */
        do
        {
            if(UserData_pst->stRequest_u8 >= RBA_DME_ST_BUSY)
            {
                if(UserData_pst->stInhibitBackground_u8 != 0u)
                {
                    /* suspend local reset action until background processing is allowed again */
                    stReset_u32 = 0;
                }
                else
                {
                    /* busy user found: abort request */
                    UserData_pst->stRequest_u8 = RBA_DME_ST_REJECTED;
                }
            }
            UserData_pst++;
            ctLoop_u32--;
        }while(ctLoop_u32 > 0u);
        #if (MCU_RB_NR_OF_AVL_CORES > 1)
        SchM_Exit_rba_Dme_SetRequest(); /* lock only required on MultiCore systems */
        #endif

        if(stReset_u32 != 0u) /* processing of background reset is not inhibited */
        {
            /* reset calibration data */
            rba_Dme_ResetDo();
        }
    }
    else
    {
        uint32 ctUser_u32;
        uint32 ctLoop_u32;
        rba_Dme_UserData_tst *UserData_pst;
        rba_Dme_MemoryBlock_tst MemBlock_st;

        /* check if a background cancel request is active for a user */
        if(Ram_cpst->stUserActionCancel_u16 != 0u)
        {
            ctUser_u32 = Ram_cpst->stUserActionCancel_u16 & 0xFFu;
            UserData_pst  = &rba_Dme_UserData_ast[ctUser_u32];

            SchM_Enter_rba_Dme_SetRequest();
            if(UserData_pst->stRequest_u8 >= RBA_DME_ST_BUSY)
            {
                if(UserData_pst->stInhibitBackground_u8 == 0u)
                {
                    /* user request is processed in background: abort request */
                    UserData_pst->stRequest_u8 = RBA_DME_ST_REJECTED;
                    Ram_cpst->stUserActionCancel_u16 = 0;
                }
            }
            else
            {
                /* user is not busy: free buffer for next cancel action */
                Ram_cpst->stUserActionCancel_u16 = 0;
            }

            SchM_Exit_rba_Dme_SetRequest();
        }

        ctUser_u32 = Ram_cpst->ctBackgroundUser_u8;
        ctLoop_u32 = RBA_DME_NUM_USER;

        /* User scheduling: first come first serve. */
        /* No round robin possible because of memory allocation (no overlapping allowed) */

        /* Search next user which is busy */
        do
        {
            UserData_pst  = &rba_Dme_UserData_ast[ctUser_u32];

            if(UserData_pst->stRequest_u8 >= RBA_DME_ST_BUSY)
            {
                /* busy user found */
                break;
            }
            ctUser_u32++;
            if(ctUser_u32 >= RBA_DME_NUM_USER)
            {
                /* search again from start */
                ctUser_u32 = 0;
            }
            ctLoop_u32--;
        }while(ctLoop_u32 > 0u);
        Ram_cpst->ctBackgroundUser_u8 = (uint8)ctUser_u32;

        /* Force read order between UserData_pst->stRequest_u8 and UserData_pst->stInhibitBackground_u8 */
        /* This saves a lock */
        RBA_BSWSRV_SET_SEQUENCE_POINT();

        /* To prevent race condition with direct processing in Dme_Write() */
        if((UserData_pst->stInhibitBackground_u8 == 0u) && (UserData_pst->stRequest_u8 >= RBA_DME_ST_BUSY))
        {
            do
            {
                /* Status of DME driver? */
                switch(UserData_pst->stRequest_u8)
                {
                    case RBA_DME_ST_BUSY_WRITE_COMPARE:
                    {
                        /* get block info */
                        MemBlock_st = rba_Dme_GetCurrentBlock(UserData_pst);

                        /* compare data */
                        rba_Dme_WriteCompare(MemBlock_st, UserData_pst);
                        /* next state:  RBA_DME_ST_BUSY_WRITE_COMPARE,  */
                        /*              RBA_DME_ST_BUSY_WRITE_COPY,     */
                        /*              RBA_DME_ST_BUSY_WRITE_DO        */
                        break;
                    }
                    case RBA_DME_ST_BUSY_WRITE_COPY:
                    {
                        /* copy Flash to RAM */
                        rba_Dme_WriteCopy(UserData_pst);
                        /* next state:  RBA_DME_ST_OUT_OF_RAM           */
                        /*              RBA_DME_ST_BUSY_WRITE_COMPARE,  */
                        /*              RBA_DME_ST_BUSY_WRITE_COPY,     */
                        /*              RBA_DME_ST_BUSY_WRITE_COPY_OVL, */
                        /*              RBA_DME_ST_BUSY_WRITE_DO        */
                        break;
                    }
                    #ifdef RBA_DME_OVL
                    case RBA_DME_ST_BUSY_WRITE_COPY_OVL:
                    {
                        /* copy Flash to Overlay RAM */
                        UserData_pst->stRequest_u8 = (uint8)rba_Dme_WriteCopyOvl(UserData_pst);
                        /* next state:  RBA_DME_ST_OUT_OF_RAM           */
                        /*              RBA_DME_ST_BUSY_WRITE_COMPARE,  */
                        /*              RBA_DME_ST_BUSY_WRITE_COPY_OVL, */
                        break;
                    }
                    #endif
                    case RBA_DME_ST_BUSY_WRITE_DO:
                    {
                        /* copy changed data to RAM */

                        /* get block info */
                        MemBlock_st = rba_Dme_GetCurrentBlock(UserData_pst);

                        /* copy data */
                        rba_Dme_WriteDo(UserData_pst, MemBlock_st);
                        /* next state:  RBA_DME_ST_BUSY_WRITE_DO        */
                        /*              RBA_DME_ST_FINISHED             */
                        break;
                    }
                    case RBA_DME_ST_BUSY_CHECKSUM_CRC32:
                    {
                        rba_Dme_BgChecksumCrc32(UserData_pst);
                        break;
                    }
                    case RBA_DME_ST_BUSY_CHECKSUM_ADD12:
                    {
                        rba_Dme_BgChecksumAdd12(UserData_pst);
                        break;
                    }
                    default:
                    {
                        /* invalid request: should never happen */
                        #ifdef RBA_DME_DEBUG
                        RBA_BSWSRV_DEBUG_HALT();
                        #endif
                        UserData_pst->stRequest_u8 = RBA_DME_ST_REJECTED;
                        break;
                    }
                }
                /* Loop if still busy and there is enough time to process another action (<100us) before rescheduling is required (<250us)*/
            } while((UserData_pst->stRequest_u8 >= RBA_DME_ST_BUSY) &&
                    ((Mcu_Rb_GetSysTicks() - tiBgStart_u32) <= MCU_RB_US_TO_TICKS(150u)));
        }
    }

    return;
}

/**
 *********************************************************************
 * rba_Dme_CancelBackgroundAction - cancels current background action
 *
 * Use this function to cancel any background action of the current user.
 *
 * \param       uint32 ctUser_u32         calling user. Value fits into uint8.
 * \return      return state              Value fits into uint8.
 * \retval      RBA_DME_ST_FINISHED       background action was successfully canceled or no request was active.
 * \retval      RBA_DME_ST_BUSY           process is not yet canceled, further check by calling
                                          rba_Dme_CancelBackgroundAction() is necessary
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint32 rba_Dme_CancelBackgroundAction(uint32 ctUser_u32)
{
    uint32 stRequest_u32;     /* return status of DME driver */

    stRequest_u32 = rba_Dme_GetState(ctUser_u32);

    if(stRequest_u32 == RBA_DME_ST_BUSY)
    {
        /* Set one of the upper 8 bit to activate cancel request. Lower 8 bits are reserved for user id (which can be 0) */
        /* No need for lock, because function has to called again if it returns "BUSY". */
        rba_Dme_pst->stUserActionCancel_u16 = (uint16)(0x8000u + ctUser_u32);
    }
    else
    {
        stRequest_u32 = RBA_DME_ST_FINISHED;
    }

    return stRequest_u32;
}

#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
