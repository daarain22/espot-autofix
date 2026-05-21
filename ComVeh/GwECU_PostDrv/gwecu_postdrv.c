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

/* global types */
#include "common.h"
/* module interface */
#include "gwecu_postdrv_inf.h"
/* private module interface */
#include "gwecu_postdrv_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */
#if (NMINM_SY != 0)                  /* Required if INM is enabled */
__PRAGMA_USE__comcil__20ms__RAM__s32__START
static SrvB_SWTmrS16 tmrCANShOff;   /* Timer to provide delay in drive train CAN shutoff */
__PRAGMA_USE__comcil__20ms__RAM__s32__END

__PRAGMA_USE__comcil__20ms__RAM__x32__START
static sint32  tmrGW1SleepAckTOut;  /* To provide Turn on delay */
__PRAGMA_USE__comcil__20ms__RAM__x32__END

__PRAGMA_USE__comcil__20ms__RAM__x8__START
static bool    stSleepAckTOut;      /* To provide infinite High to low transition time */
static bool    stSleepAck;          /* Used to get a 1 cycle delay in disabling Can frames */
static bool    stCANShOff;          /* Used as flag to exit the loop */
static bool    stTXShOff;           /* Transmit frames activated/deactivated information */
__PRAGMA_USE__comcil__20ms__RAM__x8__END
#endif


/**
 ***************************************************************************************************
 * GWECU_PostDrv_Proc_Ini.
 *
 * Initialisation process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_PostDrv_Proc_Ini(void)
{
    #if (NMINM_SY != 0)                                 /* Required if INM is enabled */
    /* initializing the static varibles */
    initValueRAM(TIME_US_ZERO,   &tmrGW1SleepAckTOut); /* timer initialisation */
    initValueRAM(FALSE,          &stSleepAckTOut    ); /* initialise sleep acknowledgement status timeout status */
    initValueRAM(FALSE,          &stSleepAck        ); /* initialise sleep acknowledgement status */
    initValueRAM(FALSE,          &stCANShOff        ); /* CAN shut off status */
    initValueRAM(FALSE,          &stTXShOff         ); /* TX Frames shut off status */

    initValueRAM(FALSE, &Com_stSleepAckXPostDrv_mp);   /* init PostDrive prolong status */
    initValueRAM(FALSE, &Com_stSleepAckXPreDrv_mp);    /* init PreDrive prolong status */

    /* keep CAN node A stopped after SWRESET_POSTDRIVE_E */
    if ( (Com_swtINMEna_C != FALSE) && (Reset_dActEnvSWReset_ps->dResetType_u16 == SWRESET_POSTDRIVE_E))
    {
        /* disable transmission of frames on CAN_A */
        ComCIL_EnaDisTxFrm((uint8)CAN_A, FALSE);

        /* update the TX shut off status */
        stTXShOff = TRUE;


        /* CAN node A (drive train CAN) is stopped */
        (void) Can_StopNode((uint8)CAN_A);

        /* update the CAN shut off status */
        stCANShOff = TRUE;
    }
    Com_stCANShOff_mp = stCANShOff;
    Com_stTXShOff_mp  = stTXShOff;
    #endif

    initValueRAM(0, &Com_stSleepInd);                  /* is required for both NMH and INM */
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * GWECU_PostDrv_Proc
 * Gateway process implementation for messages pertaining display information from Gateway ECU
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetDscPermission
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void GWECU_PostDrv_Proc(void)
{

    #if (NMINM_SY != 0)
    /* check if INM and GW1 frame is enabled */
    if ((Com_swtINMEna_C != FALSE) && (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE))
    {
        GWECU_PostDrv_PostDrvDel_inl();

        /* display INM enable state */
        Com_swtINMEna = Com_swtINMEna_C;
    }
    else
    {
        /* do nothing */
    }
    #endif

    /* get sleep-indication */
    Com_stSleepInd = GWECU_PostDrv_SleepInd_inl();

}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/**
 ***************************************************************************************************
 * GWECU_PostDrv_PostDrvDel_inl
 * If Com_stSleepAckXPostDrv_mp = 1, the afterrun has to be delayed by calling the function
 * SyC_WaitPostDrv (defined in syc_postdrv_pub.h) cyclically, which sets SyC_stPostDrvDel = TRUE.
 * After the gateway has sent the sleep acknowledge bit (Com_stSleepAck = 1), all transmit
 * frames have to be disabled in the next task cycle (20ms) by calling the function
 * void ComCIL_EnaDisTxFrm(uint8 node_u8, bool ena_b). After the CAN shut off time Com_tiCANShOff_C
 * has elapsed, CAN node A (drive train CAN) has to be stopped by calling the function
 * bool Can_StopNode(uint8 node_u8).
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

#if (NMINM_SY != 0)
static inline void GWECU_PostDrv_PostDrvDel_inl(void)
{
    /* ECU is in PostDrive or PreDrive */
    if ((SyC_stSub == SYC_POSTDRIVE) || (SyC_stSub == SYC_PREDRIVE))
    {
        /* Check if the CAN shut off timer has reached the calibrated time */
        if (stCANShOff == FALSE)
        {
            /* Check if the Low to high debouncing is still running */
            if (stSleepAckTOut == FALSE)
            {
                /* Call the turn on delay in case of GW1 frame error */
                stSleepAckTOut = SrvX_TrnOnDly( (!DSM_GetDscPermission(FId_ComGW1DefTmp))
                                                , &tmrGW1SleepAckTOut
                                                , Com_tiGW1SleepAckTOut_C
                                                , DT);
            }
            /* check if either a sleep ack. was recieved (in last task cycle) or the GW1 TOut is True */
            if (stSleepAck || stSleepAckTOut)
            {
                /* Check if the drive train CAN shut off timer is not running */
                if (SrvB_TestSWTmrS16(&tmrCANShOff) != FALSE)
                {
                    /* Disable the sending of frames, which are sent over CAN_A */
                    ComCIL_EnaDisTxFrm((uint8)CAN_A, FALSE);
                    /* update the CAN shut off status */
                    stTXShOff = TRUE;
                    /* Start the timer */
                    SrvB_StartSWTmrS16(&tmrCANShOff);
                }
            }
            /* If the timer is running */
            if (SrvB_TestSWTmrS16(&tmrCANShOff) == FALSE)
            {
                /* delay time (CAN shut off) is expired */
                if (SrvB_DiffSWTmrS16(&tmrCANShOff ) >= Com_tiCANShOff_C)
                {
                    /* Set the exit condition for the loop */
                    stCANShOff = TRUE;
                    /* CAN node A (drive train CAN) is stopped */
                    Can_StopNode((uint8)CAN_A);
                    /* stop delay time */
                    SrvB_StopSWTmrS16(&tmrCANShOff);
                }
            }

            /* update the static variable */
            stSleepAck = Com_stSleepAck;
        }

        /* PostDrive prolong */
        if ((SyC_stSub == SYC_POSTDRIVE) && (stCANShOff == FALSE))
        {
            /* prolong PostDrive until CAN is shut off */
            SyC_WaitPostDrv();
            Com_stSleepAckXPostDrv_mp = TRUE;
        }
        else
        {
            Com_stSleepAckXPostDrv_mp = FALSE;
        }

        /* PreDrive prolong */
        if ((SyC_stSub == SYC_PREDRIVE) && (stCANShOff == FALSE))
        {
            /* prolong PreDrive until CAN is shut off */
            SyC_WaitPreDrv();
            Com_stSleepAckXPreDrv_mp = TRUE;
        }
        else
        {
            Com_stSleepAckXPreDrv_mp = FALSE;
        }
    }
    /* ECU is in Drive state */
    else if (SyC_stSub == SYC_DRIVE)
    {
        /* if CAN is still shut off in Drive state and old state was PreDrive enable the CAN node */
        /* and enable the TX frames */
        /* NOTE: This is necessary because CAN is shut off in PostDrive, but in GS systems there */
        /*       is the SWRESET_POSTDRIVE_E reset, i.e. a reset during transition from PostDrive */
        /*       to PreDrive. To avoid transmission of CAN frames after this reset, during init */
        /*       in PreDrive the CAN frames are again shut off after a SWRESET_POSTDRIVE_E reset. */
        /*       But if T15 is switched on in PreDrive, there is no reset and hence the CAN */
        /*       frames would still be disabled although T15 is on! */
        if (stCANShOff != FALSE)
        {
            /* start CAN node A (drive train CAN) */
            (void)Can_StartNode((uint8)CAN_A);

            /* update the CAN shut off status */
            stCANShOff = FALSE;
        }
        else
        {
            /* nothing to do here - CAN node is already enabled */
        }
        if (stTXShOff != FALSE)
        {

            /* enable transmission of frames on CAN_A */
            ComCIL_EnaDisTxFrm((uint8)CAN_A, TRUE);

            /* update the CAN shut off status */
            stTXShOff = FALSE;

            /*check if delay timer is running*/
            if (SrvB_TestSWTmrS16(&tmrCANShOff) == FALSE)
            {
                /*Stop delay time*/
                SrvB_StopSWTmrS16(&tmrCANShOff);
            }
            else
            {
                /* nothing to do here */
            }

        }
        else
        {
            /* nothing to do here - CAN frames are already enabled */
        }


        /* reset PostDrive/PreDrive prolong status */
        Com_stSleepAckXPostDrv_mp = FALSE;
        Com_stSleepAckXPreDrv_mp = FALSE;
    }

    /* update CAN shut off measurement point */
    Com_stCANShOff_mp = stCANShOff;
    Com_stTXShOff_mp  = stTXShOff;
}
#endif


/*
 ***************************************************************************************************
 * Function Name        : GWECU_PostDrv_SleepInd_inl
 * Function description : Calculates status of CAN sleep indication.
 *
 * Input messages       : Name                    Description
 *                        CoEng_st                engine status
 *                        NMHigh_stState          NMHigh status
 *
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        stSleepInd              status of sleep indication
 ***************************************************************************************************
 */
static inline bool GWECU_PostDrv_SleepInd_inl(void)
{
    bool    stSleepInd = FALSE;

    /* if INM is enabled */
    #if (NMINM_SY != 0)
    if (Com_swtINMEna != FALSE)
    {
        stSleepInd = (bool)( (CoEng_st == COENG_STOPPING) ||
                             (CoEng_st == COENG_FINISH) ||
                             ( (SyC_stSub == SYC_PREDRIVE) &&
                               (Com_stCANWkupInvld != FALSE) &&
                               (Com_swtCANWkupEna != FALSE)
                             )
                           );
    }
    #endif

    /* NMHIGH is enabled */
    #if (NMHIGH_SY != 0)
    if (NMHigh_swtEna != FALSE)
    {
        stSleepInd = (bool)( (NMHigh_stState == NMHIGH_STATE_READYTOSLEEP) ||
                             (NMHigh_stState == NMHIGH_STATE_PREPARETOSLEEP) ||
                             (NMHigh_stState == NMHIGH_STATE_SLEEP)
                           );
    }
    #endif

    return (stSleepInd);
}
