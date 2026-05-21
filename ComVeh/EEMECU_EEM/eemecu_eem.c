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
#include "eemecu_eem_inf.h"
#include "eemecu_eem_priv.h"



/*
 ***************************************************************************************************
 * Function Name        : EEMECU_EEM_Proc_Ini
 * Function description : Init process. Initializes send messages.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        EEM_bNIdlDemStg1     Low idle demand stage 1
 *                        EEM_bNIdlDemStg2     Low idle demand stage 2
 *                        EEM_bNIdlDemStg3     Low idle demand stage 3
 *                        EEM_bACShOff         Demand Switch off AC
 *                        EEM_bFanSwtOn        Demand Switch on fan
 *                        EEM_pwrAltDes        Desired Alternator Power
 *                        EM_stWtHtrStp        Water heater steps
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EEMECU_EEM_Proc_Ini(void)
{
    /* initialize messages */
    /* EEM_bNIdlDemStg1 = FALSE;      */    /* Low idle demand stage 1  */
    /* EEM_bNIdlDemStg2 = FALSE;      */    /* Low idle demand stage 2  */
    /* EEM_bACShOff     = FALSE;      */    /* Demand Switch off AC     */
    /* EEM_bFanSwtOn    = FALSE;      */    /* Demand Switch on fan     */
    /* EEM_bStrtPrms    = FALSE;      */    /* Start enabled or not     */
    /* EEM_pwrAltDes    = PWR_W_ZERO; */    /* Desired Alternator Power */
    /* EEM_stWtHtrStp   = 0;          */    /* Water heater steps       */


    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_EEMACShOff);
    ComCIL_InitSignalQuality(DSQ_EEMFanSwtOn);
    ComCIL_InitSignalQuality(DSQ_EEMPwrAltDes);
    ComCIL_InitSignalQuality(DSQ_EEMWtHtrStp);
    ComCIL_InitSignalQuality(DSQ_EEMStrtPrms);
    ComCIL_InitSignalQuality(DSQ_EEMIdlDem);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : EEMECU_EEM_Proc
 * Function description : Process for eemecu.
 *
 * Input messages       : Name                 Description
 *                        Com_stFrmRxEna       bit mask of enabled RX messages
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EEMECU_EEM_Proc(void)
{
    /************************************************************************************
     *                                Idle Speed Demand                                 *
     ************************************************************************************/

    /* Check if ESCU frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESCU_BP) )
    {

#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
        /***********************************************************************************/
        /* DFC error reporting if the BSG3 frame not recieved by BSG ECU */
        if (DSM_GetDscPermission(FId_ComESCUDefTmp) != FALSE)
        {
            /* MISRA RULE 86 VIOLATION: "Return value not used" is violated intentionally */
            /* Perform the BSG3 frame reception check and report the timeout status to DFC */
            DSM_DebRepCheck( DFC_ComBSG3TO
                            ,((SrvB_GetBit(Com_stBSGFrmTO, 0)) ?
                            DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                            ,0
                            ,(uint32)DT
                           );
        }
        else
        {
            /* Reset the error debouncing for the BSG3 frame */
            DSM_ResetDebounce(DFC_ComBSG3TO);
        }
        /***********************************************************************************/
#endif

        /* get status of idle demand and the appropriate DSQ */
        EEMECU_EEM_IdlDem(FId_ComESCUDefTmp, FId_ComESCUDef, COM_RXFRM_ESCU_BP);

        /* Get status of Start allowed or not ( clutch kicked/not)*/
        EEMECU_EEM_StrtPrms_inl();

    }

    /* Check if BEM1 frame is enabled */
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM1_BP))
    {
        /* get status of idle demand and the appropriate DSQ */
        EEMECU_EEM_IdlDem(FId_ComBEM1DefTmp, FId_ComBEM1Def, COM_RXFRM_BEM1_BP);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

    /* Check if BEM01 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM01_BP) )
    {
        /* get status of idle demand and the appropriate DSQ */
        EEMECU_EEM_IdlDem(FId_ComBEM01DefTmp, FId_ComBEM01Def, COM_RXFRM_BEM01_BP);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

    /***********************************************************************************
    *                                ESCU Frame                                       *
    ************************************************************************************/

    /* Check if ESCU frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESCU_BP) )
    {
        /* get status of EEM_bACShOff */
        EEMECU_EEM_ACShOff_inl();

        /* get status of EEM_bFanSwtOn */
        EEMECU_EEM_FanSwtOn_inl(COM_RXFRM_ESCU_BP, FId_ComESCUDefTmp, FId_ComESCUDef);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

    /***********************************************************************************
    *                                BEM1 Frame                                       *
    ************************************************************************************/

    /* Check if BEM1 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM1_BP))
    {
        /* get Desire Alternator power */
        EEMECU_EEM_PwrAltDes(COM_RXFRM_BEM1_BP, FId_ComBEM1DefTmp, FId_ComBEM1Def);

        /* get Water Heater Step */
        EEMECU_EEM_WtHtrStp(COM_RXFRM_BEM1_BP, FId_ComBEM1DefTmp, FId_ComBEM1Def);
    }
    else if ((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW2_BP)))
    {
        /* get Desire Alternator power */
        EEMECU_EEM_PwrAltDes(COM_RXFRM_GW2_BP, FId_ComGW2DefTmp, FId_ComGW2Def);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

    /***********************************************************************************
    *                            BEM01 Frame                                           *
    ************************************************************************************/

    /* Check if BEM01 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM01_BP) )
    {
        /* get status of EEM_bFanSwtOn */
        EEMECU_EEM_FanSwtOn_inl(COM_RXFRM_BEM01_BP, FId_ComBEM01DefTmp, FId_ComBEM01Def);

        /* get Desire Alternator power */
        EEMECU_EEM_PwrAltDes(COM_RXFRM_BEM01_BP, FId_ComBEM01DefTmp, FId_ComBEM01Def);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

    /***********************************************************************************
    *                            AC01 Frame                                       *
    ************************************************************************************/
    /* Check if AC01 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AC01_BP) )
    {
        /* get Water Heater Step */
        EEMECU_EEM_WtHtrStp(COM_RXFRM_AC01_BP, FId_ComAC01DefTmp, FId_ComAC01Def);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }
    /***********************************************************************************
    *                            BEM05 Frame                                           *
    ************************************************************************************/

    /* Check if BEM05 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM05_BP) )
    {
        /* get status of idle demand and the appropriate DSQ */
        EEMECU_EEM_IdlDem(FId_ComBEM05DefTmp, FId_ComBEM05Def, COM_RXFRM_BEM05_BP);

        /* get status of EEM_bFanSwtOn */
        EEMECU_EEM_FanSwtOn_inl(COM_RXFRM_BEM05_BP, FId_ComBEM05DefTmp, FId_ComBEM05Def);

        /* get Desire Alternator power */
        EEMECU_EEM_PwrAltDes(COM_RXFRM_BEM05_BP, FId_ComBEM05DefTmp, FId_ComBEM05Def);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : EEMECU_EEM_IdlDem
 * Function description : Get status of idle Speed demand.
 *
 * Input messages       : Name                 Description
 *                        Com_stESCU           ESCU state
 *                        Com_stNIdlIncr       Idle Speed Demand
 * Output messages      : Name                 Description
 *                        EEM_bNIdlDemStg1     Low idle demand stage 1
 *                        EEM_bNIdlDemStg2     Low idle demand stage 2
 *                        EEM_bNIdlDemStg3     Low idle demand stage 3
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void EEMECU_EEM_IdlDem(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AC1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_EEMIdlDem,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* When ESCU frame is enabled */
            if ( FrmBitIdx == COM_RXFRM_ESCU_BP)
            {
                /* get status of stage 1 idle speed increase  */
                EEM_bNIdlDemStg1 = SrvB_GetBit(Com_stESCU, COM_STESCU_LOIDLINC1_BP);

                /* get status of stage 2 idle speed increase  */
                EEM_bNIdlDemStg2 = SrvB_GetBit(Com_stESCU, COM_STESCU_LOIDLINC2_BP);

                /* not used in ESCU frame */
                EEM_bNIdlDemStg3 = FALSE;
            }
            /* When any one of the frame BEM1 or BEM01 or BEM05 is enabled */
            else if ( (FrmBitIdx == COM_RXFRM_BEM1_BP) ||(FrmBitIdx == COM_RXFRM_BEM01_BP)|| (FrmBitIdx == COM_RXFRM_BEM05_BP))
            {
                /* get status of stage 1 idle speed increase  */
                EEM_bNIdlDemStg1 = (Com_stNIdlIncr == COM_STNIDLINCR_STG1) ? TRUE : FALSE;

                /* get status of stage 2 idle speed increase  */
                EEM_bNIdlDemStg2 = (Com_stNIdlIncr == COM_STNIDLINCR_STG2) ? TRUE : FALSE;

                if ( (FrmBitIdx == COM_RXFRM_BEM05_BP) || (FrmBitIdx == COM_RXFRM_BEM01_BP) )
                {
                /* get status of stage 3 idle speed increase  */
                EEM_bNIdlDemStg3 = (Com_stNIdlIncr == COM_STNIDLINCR_STG3) ? TRUE : FALSE;
                }
				else
				{
				EEM_bNIdlDemStg3 = FALSE;
				}
             }
             else
             {
                /* Do nothing */
             }
             break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* set error value */
            EEM_bNIdlDemStg1 = FALSE;
            EEM_bNIdlDemStg2 = FALSE;
            EEM_bNIdlDemStg3 = FALSE;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : EEMECU_EEM_ACShOff_inl
 * Function description : Report status of EEM_bACShOff.
 *
 * Input messages       : Name                 Description
 *                        Com_stESCU           ESCU state
 *
 * Output messages      : Name                 Description
 *                        EEM_bACShOff         Demand Switch off AC
 *
 * Return value         : Name                 Description
 *                        none                    -
 ***************************************************************************************************
 */

static inline void EEMECU_EEM_ACShOff_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AC1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESCU_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComESCUDefTmp,
                                        &FId_ComESCUDef,
                                        &DSQ_EEMACShOff,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* get status of switch off AC control */
            EEM_bACShOff = SrvB_GetBit(Com_stESCU, COM_STESCU_ACSHOFF_BP);
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* set error value */
            EEM_bACShOff = 0;
            break;
        }
    }
}


/*
 ***************************************************************************************************
 * Function Name        : EEMECU_EEM_FanSwtOn_inl
 * Function description : Report status of EEM_bFanSwtOn.
 *
 * Input messages       : Name                 Description
 *                        Com_stESCU           ESCU state
 *
 * Output messages      : Name                 Description
 *                        EEM_bFanSwtOn        Demand Switch on fan
 *
 * Return value         : Name                 Description
 *                        none                    -
 ***************************************************************************************************
 */

static inline void EEMECU_EEM_FanSwtOn_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AC1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_EEMFanSwtOn,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {

            if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_ESCU_BP) )
            {
                /* get status of switch on fan */
                EEM_bFanSwtOn = SrvB_GetBit(Com_stESCU, COM_STESCU_FANSWTON_BP);
            }
            else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_BEM01_BP) )
            {
                /* get status of switch on fan */
                EEM_bFanSwtOn = (Com_stFanDem & 0x01);
            }
            else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_BEM05_BP) )
            {
                /* get status of switch on fan */
                EEM_bFanSwtOn = SrvB_GetBit(Com_stFanDem, 0);
            }
            else
            {
                /* Do nothing */
            }

            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* set error value */
            EEM_bFanSwtOn = 0;
            break;
        }
    }
}


/*
 ***************************************************************************************************
 * Function Name        : EEMECU_EEM_PwrAltDes
 * Function description : Get Desire Alternator power.
 *
 * Input messages       : Name                 Description
 *                        Com_pwrAltDes        Alternator power
 *
 * Output messages      : Name                 Description
 *                        EEM_pwrAltDes        Alternator power
 *
 * Return value         : Name                 Description
 *                        none                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void EEMECU_EEM_PwrAltDes(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    sint16 pwrAltDesGW;
    sint16 pwrAltDes;
    uint8 stSigQual;

    if ((FrmBitIdx == COM_RXFRM_GW2_BP) || (FrmBitIdx == COM_RXFRM_BEM05_BP))
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                            BusDiag_bTDiagStrt,
                                            &FIdDefTmp,
                                            &FIdDef,
                                            &DSQ_EEMPwrAltDes,
                                            (((bool)(Com_pwrAltDesGW == FRM_ERRVAL_S16)) || ((bool)(Com_pwrAltDes == FRM_ERRVAL_S16)) ||
                                            ((bool)(SrvB_GetBit(Com_stAltLoadBEM, COM_EMLINVLD_BP) != FALSE))),
                                            NULL);

        /* report DFC if error pattern via CAN was received */
        (void)DSM_DebRepCheck( DFC_EEMAltPwrSig
                             , ((Com_pwrAltDesGW == FRM_ERRVAL_S16) || (Com_pwrAltDes == FRM_ERRVAL_S16)) ?
                               DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                             , 0
                             , (uint32)DT );

        pwrAltDesGW = Com_pwrAltDesGW;
        pwrAltDes = Com_pwrAltDes;
        /* Set messages for ASW depending on signal quality */
        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
             case COMCIL_QUAL_OK:
            {
                 /* Update ASW message from COM message */
                if (FrmBitIdx == COM_RXFRM_GW2_BP)
                {
                    EEM_pwrAltDes = pwrAltDesGW;
                }
                else
                {
                    EEM_pwrAltDes = pwrAltDes;
                }
                break;
            }

            /* signal quality is preliminary frozen - freeze values */
            case COMCIL_QUAL_PREMFROZEN:
            {
                 /* do nothing freeze values */
                 break;
            }

            /* signal quality is defect or init - set default values */
            case COMCIL_QUAL_INIT:
            case COMCIL_QUAL_DEFAULT:
            default:
            {
                /* set error value */
                 EEM_pwrAltDes = PWR_W_ZERO;
                 break;
            }
        }
    }
    else if ((FrmBitIdx == COM_RXFRM_BEM1_BP) || (FrmBitIdx == COM_RXFRM_BEM01_BP))
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                            BusDiag_bTDiagStrt,
                                            &FIdDefTmp,
                                            &FIdDef,
                                            &DSQ_EEMPwrAltDes,
                                            (bool)(Com_pwrAltDes == FRM_ERRVAL_S16),
                                            &DFC_EEMAltPwrSig);

        pwrAltDes = Com_pwrAltDes;
        /* Set messages for ASW depending on signal quality */
        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case COMCIL_QUAL_OK:
            {
                EEM_pwrAltDes = pwrAltDes;
                break;
            }

            /* signal quality is preliminary frozen - freeze values */
            case COMCIL_QUAL_PREMFROZEN:
            {
                 /* do nothing freeze values */
                 break;
            }

            /* signal quality is defect or init - set default values */
            case COMCIL_QUAL_INIT:
            case COMCIL_QUAL_DEFAULT:
            default:
            {
                /* set error value */
                 EEM_pwrAltDes = PWR_W_ZERO;
                 break;
            }
        }
    }
    else
    {
    /* Do nothing */
    }

}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : EEMECU_EEM_WtHtrStp
 * Function description : Report status of EEM_stWtHtrStp.
 *
 * Input messages       : Name                 Description
 *                        Com_stWtHtrStp       Waterheatersteps
 *
 * Output messages      : Name                 Description
 *                        EEM_stWtHtrStp       Waterheatersteps
 *
 * Return value         : Name                 Description
 *                        none                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void EEMECU_EEM_WtHtrStp(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of AC1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_EEMWtHtrStp,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Update ASW message from COM message */
            EEM_stWtHtrStp = Com_stWtHtrStp ;
            break;
        }
        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* set error value */
            EEM_stWtHtrStp = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * EEMECU_EEM_StrtPrms_inl.
 *
 * Report status start is allowed or not Information.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

static inline void EEMECU_EEM_StrtPrms_inl()
{
    uint8 stSigQual;
    /* Examine if there is a preliminary error (TO, DLC)of ESCU Frame or Preliminary error of
       Start Stop Info */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_ESCU_BP,
                                         BusDiag_bTDiagStrt,
                                         ((DSM_GetDscPermission(FId_ComESCUDefTmp)!= FALSE) &&
                                         (DSM_GetDscPermission(FId_ComBSG3DefTmp)!= FALSE)),
                                         ((DSM_GetDscPermission(FId_ComESCUDef)!= FALSE) &&
                                         (DSM_GetDscPermission(FId_ComBSG3Def)!= FALSE)),
                                         &DSQ_EEMStrtPrms,
                                         FALSE,
                                         NULL);


    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
         case COMCIL_QUAL_INIT:
        {
            /* Update ASW message with its initial value */
            EEM_bStrtPrms = 0;
            break;
        }

        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Update ASW message from COM message */
            EEM_bStrtPrms = SrvB_GetBit(Com_stEEMStrtPrms, COM_STESCU_STRTPRMS_BP);
            break;
        }
        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* set error value */
            EEM_bStrtPrms = Com_stEEMStrtPrmsDfl_C;
            break;
        }
    }
}
