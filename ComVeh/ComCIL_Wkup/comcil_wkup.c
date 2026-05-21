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
#include "comcil_wkup_inf.h"
#include "comcil_wkup_priv.h"


/**
 ***************************************************************************************************
 * static values
 ***************************************************************************************************
 */

#if(COMCIL_WKUP_SY  == COMCIL_WKUP_AVL)
__PRAGMA_USE__comcil__20ms__RAM__s32__START
static sint32 Com_tmrCANWkupFrmTO;  /* debounce timer for remaining distance increment */
static sint32 Com_tmrCANWkupVldTO;  /* debounce timer for validity of CAN wakeup */
static SrvB_SWTmrS16 tmrTimeout;    /* Ttimeout timer */
__PRAGMA_USE__comcil__20ms__RAM__s32__END
#endif

/**
 ***************************************************************************************************
 * ComCIL_Wkup_Proc_Ini
 *
 * If a CAN wakeup takes place and the application parameter allows, a timeout is started to
 * check the CAN frame content. The funtionality is supported in PQ35/46 only
 *
 * \param   None
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso -
 * Message: Com_swtCANWkupEna
 * ApplPara: Com_swtCANWkupEna_C
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void ComCIL_Wkup_Proc_Ini(void)
{
#if(COMCIL_WKUP_SY  == COMCIL_WKUP_AVL)

    /* get CAN wakeup enable status */
    Com_swtCANWkupEna = (bool)( (Com_swtCANWkupEna_C != FALSE) &&
                                ( (SrvB_GetBit(Com_stCANVer, COM_STCANVER_PQ35_PQ46) != FALSE) ||
                                  (SrvB_GetBit(Com_stCANVer, COM_STCANVER_Q7) != FALSE)
                                )
                              );

    /* check if the CAN wakeup functionality is enabled */
    if (Com_swtCANWkupEna != FALSE)
    {
        /* enable wakeup via CAN (is disabled in SyC during init) */
        Pwr_Set(CAN_WAK, TRUE);

        /* set CAN transceiver to normal mode */
        Pwr_Set(CAN_STBY, TRUE);

        /* start timer for invald wakeup detection */
        SrvB_StartSWTmrS16(&tmrTimeout);

    }
#endif
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * ComCIL_Wkup_Proc
 *
 * A state maschine is used to control wake and sleep of the EDC17 based on incoming CAN frame and
 * internal requests. It is active only in predrive (SyC_stSub = SYC_PREDRIVE).
 * Following states are used
 * - CANWKUP_STATE_OFF
 * - CANWKUP_STATE_START
 * - CANWKUP_STATE_ACTIVE
 * - CANWKUP_STATE_SLEEP
 *
 * \param   None
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso -
 * Message: Com_swtCANWkupEna
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ComCIL_Wkup_Proc(void)
{
#if(COMCIL_WKUP_SY  == COMCIL_WKUP_AVL)

    bool stFrmRx;
    bool stVldWkup;


    /* check if the CAN wakeup functionality is enabled */
    if ( (Com_swtCANWkupEna != FALSE) && (SyC_stSub == SYC_PREDRIVE) )
    {
        /* --- check for valid CAN wakeup & get RX status of wakeup frames ---------------------- */

        /* PQ35/46 CAN wakeup */
        if (SrvB_GetBit(Com_stCANVer, COM_STCANVER_PQ35_PQ46) != FALSE)
        {
            Com_stCANWkupVld = (Com_stCANWkupReq != FALSE) &&
                               ( (Com_stCANWkupReas == 2) ||
                                 (Com_stCANWkupReas == 3)
                               );

            stFrmRx = ComCIL_IsFrmReceived(COM_RXFRM_ESCU_BP);

        }
        /* Q7 CAN wakeup */
        else if (SrvB_GetBit(Com_stCANVer, COM_STCANVER_Q7) != FALSE)
        {
            Com_stCANWkupVld = ((Com_stDoorActOpn != FALSE) &&
                                (DSM_GetDscPermission(FId_ComWkupDoor) != FALSE)) ||
                               ((Com_stFlPmpReq != FALSE) &&
                                (DSM_GetDscPermission(FId_ComWkupFlPmp) != FALSE));

            stFrmRx = ComCIL_IsFrmReceived(COM_RXFRM_GW1_BP);
        }
        else
        {
            Com_stCANWkupVld = FALSE;
            stFrmRx = FALSE;
        }


        /* --- check for timeout for valid CAN wakeup ------------------------------------------- */

        stVldWkup = (bool)SrvX_TrnOffDly(Com_stCANWkupVld,
                                         &Com_tmrCANWkupVldTO,
                                         Com_tiCANWkupTO_C,
                                         DT/10000);

        stFrmRx = (bool)SrvX_TrnOffDly(stFrmRx,
                                       &Com_tmrCANWkupFrmTO,
                                       Com_tiCANWkupFrmTO_C,
                                       DT/10000);

        if (stVldWkup != FALSE)
        {
            Com_stCANWkupInvld = FALSE;
        }
        else
        {
            Com_stCANWkupInvld = TRUE;
        }

        /* as long as a valid CAN frame is received, prolong PreDrive */
        if ((stFrmRx != FALSE) && (stVldWkup != FALSE))
        {
            SyC_WaitPreDrv();
            Com_stCANWkupXPreDrv_mp = TRUE;
        }
        else
        {
            Com_stCANWkupXPreDrv_mp = FALSE;
        }
    }
    else
    {
        Com_stCANWkupVld = FALSE;
        SrvB_StopSWTmrS16(&tmrTimeout);
    }
#endif
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
