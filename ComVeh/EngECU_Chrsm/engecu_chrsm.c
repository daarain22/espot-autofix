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
#include "engecu_chrsm_inf.h"
#include "engecu_chrsm_priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#if ((SPRTTYP_SY == SPRTTYP_CHRSM) && (SPRT_SY == 1) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0))

__PRAGMA_USE__comcil__10ms__RAM__s32__START
static SrvB_SWTmrS16 tmrChrsmAck;   /* timer for acknowledge cycle */
__PRAGMA_USE__comcil__10ms__RAM__s32__END

__PRAGMA_USE__comcil__10ms__RAM__x8__START
static uint8 cntAck;                /* counter value for number of acknowledgements already sent */
static uint8 stChrsmStm;            /* state of the state machine (states are equal to output) */
__PRAGMA_USE__comcil__10ms__RAM__x8__END

#endif /* SPRTTYP_SY & SPRT_SY & COM_STCANVERMSK_V6 */


/**
 ***************************************************************************************************
 * EngECU_Chrsm_Proc_Ini.
 *
 * Initialization process for Charisma acknowledge functionality.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Chrsm_Proc_Ini(void)
{
#if ((SPRTTYP_SY == SPRTTYP_CHRSM) && (SPRT_SY == 1) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0))

    initValueRAM(FALSE, &Com_bCHRSM01FrmRx_mp);             /* init Charisma_01 RX status */
    initValueRAM(0, &cntAck);                               /* init acknowledge counter */
    initValueRAM(COM_DRVPRGSWT_IDLE, &stChrsmStm);          /* init state machine */
    initValueRAM(COM_DRVPRGSWT_IDLE, &Com_stDrvPrgSwtAvl);  /* init acknowledge output */

#endif /* SPRTTYP_SY & SPRT_SY & COM_STCANVERMSK_V6 */
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * EngECU_Chrsm_Proc
 *
 * Main process for Charisma acknowledge functionality.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_Chrsm_Proc(void)
{
#if ((SPRTTYP_SY == SPRTTYP_CHRSM) && (SPRT_SY == 1) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0))

    bool bNewRxMsg;

    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_CHRSM01_BP) != FALSE )
    {
        /* check if new Charsima_01 CAN frame has been received */
        bNewRxMsg = FrmSch_GetNewMsg(COM_GET_RXFRMHDL(COM_RXFRM_CHRSM01_BP));
        Com_bCHRSM01FrmRx_mp = bNewRxMsg;

        /* acknowledge state machine */
        switch (stChrsmStm)
        {
            case COM_DRVPRGSWT_IDLE:
                if (bNewRxMsg != FALSE)
                {
                    /* initialize number of acknowledge cycles */
                    cntAck = 0;

                    /* start acknowledge timer */
                    SrvB_StartSWTmrS16(&tmrChrsmAck);

                    /* change to acknowlege cycle state */
                    stChrsmStm = (DrvPrgSwt_bDrvPrgAvl != FALSE) ? COM_DRVPRGSWT_AVL : COM_DRVPRGSWT_NOTAVL;
                }
                else
                {
                     /* keep current state */
                }
                break;

            case COM_DRVPRGSWT_AVL:
            case COM_DRVPRGSWT_NOTAVL:
                if (bNewRxMsg != FALSE)
                {
                    /* reset number acknowledge cycles */
                    cntAck = 0;

                    /* restart acknowledge timer */
                    SrvB_StartSWTmrS16(&tmrChrsmAck);
                }
                else
                {
                    /* acknowledge cycle is longer than scheduling raster, so we have to wait */
                    /* until the current acknowledge cycle has finisehd */
                    if (SrvB_DiffSWTmrS16(&tmrChrsmAck) >= COM_CHRSM_ACKCYCLETIME)
                    {
                        /* decrement number of acknowledge cycles */
                        cntAck ++;

                        /* restart timer for next acknowledge cycle */
                        SrvB_StartSWTmrS16(&tmrChrsmAck);
                    }
                }

                /* if all acknowledge cycles are done */
                if (cntAck >= Com_numChrsmAck_C)
                {
                    /* stop acknowledge timer */
                    SrvB_StopSWTmrS16(&tmrChrsmAck);

                    /* switch back to idle state */
                    stChrsmStm = COM_DRVPRGSWT_IDLE;
                }
                else
                {
                    /* keep current state */
                }
                break;

            default:
                /* this case should never occur - switch to defined state */
                stChrsmStm = COM_DRVPRGSWT_IDLE;
                break;
        }

        /* update output */
        Com_stDrvPrgSwtAvl = stChrsmStm;
    }

#endif /* SPRTTYP_SY & SPRT_SY & COM_STCANVERMSK_V6 */
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
