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
#include "brkecu_brk_inf.h"
#include "brkecu_brk_priv.h"


/*
 ***************************************************************************************************
 * BrkECU_Brk_Proc_Ini.
 *
 * Initialisation process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void BrkECU_Brk_Proc_Ini(void)
{
    /* ram init set all values to 0/false */
    /* Brk_bMnCom   = 0; */
    /* Brk_bRedCom  = 0; */
    /* Brk_bBstPrs  = 0; */
    /* Status of ACC deceleration demand - inactive */
    /* Brk_bACCDeclDem         =  FALSE; */

    /* Status of Emergency deceleration demand - not activated */
    /* Brk_bEmgcyDeclDem       =  FALSE;   */

    /* Status of EPB  - not activated*/
    /*Brk_bEPBActv             =  FALSE;*/

    /* Status of Break temperature - no overheat */
    /* Brk_bOvht               =  FALSE; */
    /* Status of Break pressure - no break pressure */
    /* Brk_bPres               =  FALSE; */
    /* Status of present active break system - no */
    /* Brk_bActvBrkSysPrs      =  FALSE; */
    /* Status of Driver break - no driver brake */
    /* Brk_bDrvBrk             =  FALSE; */
    /* Status of Active break system - system inactive */
    /* Brk_bActvBrkSys         =  FALSE; */
    /* Consistancy of ACC-frame - ACC message not consistent */
    /* Brk_bDeclDemFrmNoPlaus  =  FALSE; */
    /* Status of EPB close  -  EPB open */
    /* Brk_bEPBClsd            = FALSE; */
    /* Status of Driver breaks is invalid  -  not invalid */
    /* Brk_bDrvBrkInvld        = FALSE; */
    /* Brk_bHydAutoHld         = FALSE; */
    /* Brk_bOffrdMode          = FALSE; */
    /* Status of Deceleration governor error - not functioning */
    Brk_bDeclGovErr         =  TRUE;

    /* Status of permanent deceleration governor error */
    /* Brk_bECDErr             =  FALSE; */

    /* Brake Booster Low pressure Information */
    Brk_pBrkBstLP = PRES_HPA_ZERO;

    /* ASW message for EPB present information  */
    Brk_bEPBPrs =( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB1_BP))
                   || (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB01_BP)) );

    /*ESP torque intervention*/
    initValueRAM(TRQ_ZERO, &Brk_trqESPIntvTrq);

    /*ESP drive demand*/
    /*Brk_bESPDrvDem = FALSE; */

    /* Hill descent control activation */
    /* Brk_bHDCActv = FALSE; */
    /*Brk_bAWV2Actv = 0; */
    /*Brk_bADSActv  = 0; */
    /*Brk_bASPActv  = 0; */
    /*Brk_bRevDrv  = 0; */
    /* Standstill error information to ASW */
    /* Brk_bHalt = 0; */
    /* Brk_bHDCLmp = FALSE */
    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_BrkStCom);
    ComCIL_InitSignalQuality(DSQ_BrkBstPrs);
    ComCIL_InitSignalQuality(DSQ_BrkACC);
    ComCIL_InitSignalQuality(DSQ_BrkEmgcy);
    ComCIL_InitSignalQuality(DSQ_BrkSys);
    ComCIL_InitSignalQuality(DSQ_BrkEPBActv);
    ComCIL_InitSignalQuality(DSQ_BrkBstLPSt);
    ComCIL_InitSignalQuality(DSQ_BrkBstLP);
    ComCIL_InitSignalQuality(DSQ_BrkEPBClsd);
    ComCIL_InitSignalQuality(DSQ_BrkHDCActv);
    ComCIL_InitSignalQuality(DSQ_BrkHydAutoHld);
    ComCIL_InitSignalQuality(DSQ_BrkHndBrk);
    ComCIL_InitSignalQuality(DSQ_BrkHalt);
    ComCIL_InitSignalQuality(DSQ_BrkStrtStop);
    ComCIL_InitSignalQuality(DSQ_BrkASP);
    ComCIL_InitSignalQuality(DSQ_BrkADS);
    ComCIL_InitSignalQuality(DSQ_BrkAWV2);
    ComCIL_InitSignalQuality(DSQ_BrkHydHllHld);
    ComCIL_InitSignalQuality(DSQ_BrkEPBMov);
    ComCIL_InitSignalQuality(DSQ_BrkRevDrv);
    ComCIL_InitSignalQuality(DSQ_BrkHDCLmp);
    ComCIL_InitSignalQuality(DSQ_BrkESPIntvTrq);
    ComCIL_InitSignalQuality(DSQ_BrkESPDrvDem);
    ComCIL_InitSignalQuality(DSQ_BrkOffrdMode);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_Brk_Proc.
 *
 * Main task to handle repeated process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_GetFrmEna
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void BrkECU_Brk_Proc(void)
{
    uint8 stBRK8BST1Sel;

    if(COM_CANVER_SEL(COM_STCANVER_D1GP) != FALSE)
    {
        stBRK8BST1Sel = COM_RXFRM_BST1_BP;
    }
    else
    {
        stBRK8BST1Sel = COM_RXFRM_BRK8_BP;
    }


    /************************************************************
                              BRK1
    *************************************************************/
    /* Check if BRK1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_BRK1_BP) )
    {
        /* get status of main / redundant brake switch */
        BrkECU_Brk_BrkStCom_inl();

        /* get active brake booster available status */
        BrkECU_Brk_BrkBstPrs_inl();
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }


    /************************************************************
                              BRK2
    *************************************************************/
    /* check if BRK2 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK2_BP) != FALSE)
    {
        /* Retrieve the hill descent control status */
        BrkECU_Brk_HDCActv_inl(COM_RXFRM_BRK2_BP, FId_ComBRK2DefTmp, FId_ComBRK2Def);

        BrkECU_Brk_HDCLmp_inl();

    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /****************************************************************
                              BRK4
    *****************************************************************/
    /* check if BRK4 frame is enabled */
    if( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK4_BP) != FALSE )
    {
        BrkECU_Brk_BrkBstLP_inl(COM_RXFRM_BRK4_BP, FId_ComBRK4DefTmp, FId_ComBRK4Def);

        BrkECU_Brk_BrkBstLPSt_inl(COM_RXFRM_BRK4_BP, FId_ComBRK4DefTmp, FId_ComBRK4Def);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;

    }

    /****************************************************************
                              BRK5
    *****************************************************************/
    /* check if BRK5 frame is enabled */
    if( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK5_BP) != FALSE )
    {
        BrkECU_Brk_Halt(COM_RXFRM_BRK5_BP, FId_ComBRK5DefTmp, FId_ComBRK5Def);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }


    /*********************************************************************
                              BRK8 (!VW\D1GP CAN Version ) or BST1 (VW\D1GP CAN Version)
    **********************************************************************/
    /* Check if VW\D1GP CAN Version is not selected and BRK8 frame is enabled  or
       Check if VW\D1GP CAN Version is  selected and BST1 frame is enabled        */

    if (ComCIL_GetFrmEna(Com_stFrmRxEna, stBRK8BST1Sel) != FALSE)
    {
        BrkECU_Brk_BrkACC(stBRK8BST1Sel);

        BrkECU_Brk_BrkSys(stBRK8BST1Sel);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /*********************************************************************
                              ESP05
    **********************************************************************/
    /* Check if ESP05 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_ESP05_BP) != FALSE )
    {
        BrkECU_Brk_BrkACC( COM_RXFRM_ESP05_BP);

        /* Retrieve the hill descent control status */
        BrkECU_Brk_HDCActv_inl(COM_RXFRM_ESP05_BP, FId_ComESP05DefTmp, FId_ComESP05Def);

        BrkECU_Brk_BrkSys(COM_RXFRM_ESP05_BP);

        BrkECU_Brk_bAWV2Actv_inl();

        BrkECU_Brk_bADSActv_inl();

        BrkECU_Brk_StrtStop(FId_ComESP05DefTmp, FId_ComESP05Def, COM_RXFRM_ESP05_BP);

        BrkECU_Brk_HydAutoHld(COM_RXFRM_ESP05_BP, FId_ComESP05DefTmp, FId_ComESP05Def);

        BrkECU_Brk_bRevDrv_inl();

        BrkECU_Brk_BrkBstLP_inl(COM_RXFRM_ESP05_BP, FId_ComESP05DefTmp, FId_ComESP05Def);

        BrkECU_Brk_BrkBstLPSt_inl(COM_RXFRM_ESP05_BP, FId_ComESP05DefTmp, FId_ComESP05Def);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    BrkECU_Brk_BrkEmgcy();
    BrkECU_Brk_EPBActv();


    /* check if EPB1 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB1_BP) != FALSE)
    {
        BrkECU_Brk_EPBClsd(COM_RXFRM_EPB1_BP, FId_ComEPB1DefTmp, FId_ComEPB1Def);
        BrkECU_Brk_HydAutoHld(COM_RXFRM_EPB1_BP, FId_ComEPB1DefTmp, FId_ComEPB1Def);
    }
    /* check if EPB01 frame is enabled */
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB01_BP) != FALSE)
    {
        BrkECU_Brk_EPBClsd(COM_RXFRM_EPB01_BP, FId_ComEPB01DefTmp, FId_ComEPB01Def);
        BrkECU_Brk_EPBMov(COM_RXFRM_EPB01_BP);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /***************************************************************************
                                   BRK11
    ****************************************************************************/
    /* check if BRK11 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK11_BP) != FALSE)
    {
        /*Get Status of Brake Start Stop*/
        BrkECU_Brk_StrtStop(FId_ComBRK11DefTmp, FId_ComBRK11Def, COM_RXFRM_BRK11_BP);
        /*Get Status of Hill-Hold*/
        BrkECU_Brk_HydHllHld_inl();
        BrkECU_Brk_EPBMov(COM_RXFRM_BRK11_BP);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /***************************************************************************
                                   ESP_01
    ****************************************************************************/
    /* check if ESP01 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP01_BP) != FALSE)
    {
        /*Get Status of ASP active information */
        BrkECU_Brk_bASPActv_inl(COM_RXFRM_ESP01_BP, FId_ComESP01DefTmp, FId_ComESP01Def);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /***************************************************************************
                                   ESP_02
    ****************************************************************************/
    /* check if ESP02 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP02_BP) != FALSE)
    {
        /*Get Status of standing still information */
        BrkECU_Brk_Halt(COM_RXFRM_ESP02_BP, FId_ComESP02DefTmp, FId_ComESP02Def);
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /***************************************************************************
                                   DSP1
    ****************************************************************************/
    /* check if DSP1 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP1_BP) != FALSE)
    {
        /*Get Status of hand brake */
        BrkECU_Brk_stHndBrk_inl();
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /***************************************************************************
                                   ESP16
    ****************************************************************************/
    /* check if ESP16 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP16_BP) != FALSE)
    {
        /*Get ESP intervention torque */
        BrkECU_Brk_ESPIntvTrq_inl();

        /*Get ESP drive demand*/
        BrkECU_Brk_ESPDrvDem_inl();
    }
    else
    {
        /* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
        ;
    }

    /***************************************************************************
                                   ESP07FR
    ****************************************************************************/
    /* check if ESP07FR frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP07FR_BP) != FALSE)
    {
        /*Get ESP Off road Modus */
        BrkECU_Brk_ESPOffrdMode_inl();

    }
    else
    {
        /* All DSQ on COMCIL_QUAL_INIT based on initialisation */
        ;
    }

    /***************************************************************************
                                   ESP21
    ****************************************************************************/
    /* check if ESP21 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP21_BP) != FALSE)
    {
        /*Get Status of ASP active information */
        BrkECU_Brk_bASPActv_inl(COM_RXFRM_ESP21_BP, FId_ComESP21DefTmp, FId_ComESP21Def);

    }
    else
    {
        /* All DSQ on COMCIL_QUAL_INIT based on initialisation */
        ;
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

 /*
 ***************************************************************************************************
 * BrkECU_Brk_BrkStCom_inl.
 *
 * Report status of main / redundant brake switch.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void BrkECU_Brk_BrkStCom_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BRK1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComBRK1DefTmp,
                                        &FId_ComBRK1Def,
                                        &DSQ_BrkStCom,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status of brake main switch */
            Brk_bMnCom  = SrvB_GetBit(Com_stBrk, COM_STBRK_MNVAL_BP);

            /* Status of redundant brake switch */
            Brk_bRedCom = SrvB_GetBit(Com_stBrk, COM_STBRK_REDVAL_BP);

            break;   /* break for DSM_SIGNAL_OK */
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;   /* break for DSM_QUAL_PREMFROZEN */
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Status of brake main switch */
            Brk_bMnCom  = 0;

            /* Status of redundant brake switch */
            Brk_bRedCom = 0;

            break;  /* break for DSM_QUAL_DEFAULT */
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

 /*
 ***************************************************************************************************
 * BrkECU_Brk_BrkBstPrs_inl.
 *
 * Report status of active brake booster available.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void BrkECU_Brk_BrkBstPrs_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of TSC1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BRK1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComBRK1DefTmp,
                                        &FId_ComBRK1Def,
                                        &DSQ_BrkBstPrs,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Status brake force amplifier available */
            Brk_bBstPrs = SrvB_GetBit(Com_stBrk, COM_STBRK_BFA_BP);
            break;
        }

        /* signal quality is init */
        case COMCIL_QUAL_INIT:
        {
            Brk_bBstPrs = 0;
            break;
        }

        /* signal quality is preliminary frozen or defect */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

 /*
 ***************************************************************************************************
 * BrkECU_Brk_BrkACC.
 *
 * Report status of ACC brake messages.
 * When CAN version VW\D1GP is selected update DSQ_BrkACC based on BST1 frame instead of BRK8.
 * Update ASW message for Status of Brake Tempreture from BRK8 or ESP05 based on the state of FID.
 * \param   uint8
 * \arg     stRoot
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_BrkACC(uint8 stRoot)
{

    uint8 stSigQual;         /* status of DSQ */
    bool bNoTmpCANErr;       /*TempCAN error Status (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalCANErr;     /*FINAL CAN error Status (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoTmpBST1CANErr;   /*TempCAN error Status for BST1(FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalBST1CANErr; /*FINAL CAN error Status for BST1(FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoTmpBRK8CANErr;   /*TempCAN error Status for BRK8 (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalBRK8CANErr; /*FINAL CAN error Status for BRK8(FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoTmpESP05CANErr;  /*TempCAN error Status for ESP05 (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalESP05CANErr;/*FINAL CAN error Status for ESP05(FALSE:CAN error,TRUE:no CAN error)*/
    bool bActvBrkSys;

    bNoTmpBST1CANErr    = FALSE;
    bNoFinalBST1CANErr  = FALSE;
    bNoTmpBRK8CANErr    = FALSE;
    bNoFinalBRK8CANErr  = FALSE;
    bNoTmpESP05CANErr   = FALSE;
    bNoFinalESP05CANErr = FALSE;
    bActvBrkSys = FALSE;

    /*Check if Booster1 frame is enabled */
    if (stRoot == COM_RXFRM_BST1_BP)
    {
        /* Update Temporary CAN Error State */
        bNoTmpBST1CANErr   = DSM_GetDscPermission(FId_ComBST1DefTmp);
        /* Update Final CAN error State */
        bNoFinalBST1CANErr = DSM_GetDscPermission(FId_ComBST1Def);
    }

    /*Check if BRK8 Frame is enabled  */
    if (stRoot == COM_RXFRM_BRK8_BP)
    {
        /* Update Temporary CAN Error State */
        bNoTmpBRK8CANErr   = DSM_GetDscPermission(FId_ComBRK8DefTmp);
        /* Update Final CAN error State */
        bNoFinalBRK8CANErr = DSM_GetDscPermission(FId_ComBRK8Def);
    }

    /* Check if ESP05 frame is enabled*/
    if (stRoot == COM_RXFRM_ESP05_BP)
    {
        /* Update Temporary CAN Error State */
        bNoTmpESP05CANErr   = DSM_GetDscPermission(FId_ComESP05DefTmp);
        /* Update Final CAN error State */
        bNoFinalESP05CANErr = DSM_GetDscPermission(FId_ComESP05Def);
    }

    /* Check for Temporary CAN Error of BRK8 or ESP05 */
    if ((bNoTmpBRK8CANErr || bNoTmpESP05CANErr ) != FALSE)
    {
        /* Update the status of Break temperature with its Com message(BRK8 , ESP05) */
        Brk_bOvht = SrvB_GetBit(Com_stECD, COM_STECD_OVHT_BP);
    }
    /* Incase of Prliminary error or Final error for BRK8 or ESP05 Frame  */
    else
    {
        /*Freeze the message */
        ;
    }

    /*Updating temporary CAN error status from all the frames*/
    bNoTmpCANErr   = (bNoTmpBST1CANErr || bNoTmpBRK8CANErr || bNoTmpESP05CANErr);

    /*Updating Final CAN error status from all the frames*/
    bNoFinalCANErr = (bNoFinalBST1CANErr || bNoFinalBRK8CANErr || bNoFinalESP05CANErr );

    /* Set the signal quality of CAN messages */
    stSigQual = ComCIL_RepSignalQualityEx(stRoot,
                                          BusDiag_bTDiagStrt,
                                          bNoTmpCANErr,
                                          bNoFinalCANErr,
                                          &DSQ_BrkACC,
                                          FALSE,
                                          NULL );
    /* Update the message as per the signal quality */
    switch (stSigQual)
    {
        /* If signal quality is OK, then update with Com messages */
        case COMCIL_QUAL_OK:

            /* Update the status of ACC deceleration demand with its Com message */
            Brk_bACCDeclDem = SrvB_GetBit(Com_stECD, COM_STECD_ACCDECLDEM_BP);

            /* Update the status of ACC-frame Consistancy with its Com message */
            Brk_bDeclDemFrmNoPlaus = SrvB_GetBit(Com_stECD, COM_STECD_ACCCON_BP);

            /* Update the status of Deceleration governor error with its Com message */
            Brk_bDeclGovErr = SrvB_GetBit(Com_stECD, COM_STECD_DECLGOVERR_BP);

            /* Update the status of Break pressure with its Com message */
            Brk_bPres = SrvB_GetBit(Com_stECD, COM_STECD_PRES_BP);

            /* Update the status of Driver break with its Com message */
            Brk_bDrvBrk = SrvB_GetBit(Com_stECD, COM_STECD_DRVBRK_BP);

            /* Update the status of Driver break is invalid with its Com message */
            Brk_bDrvBrkInvld = SrvB_GetBit(Com_stECD, COM_STECD_QBITDRVBRK_BP);

            if (stRoot == COM_RXFRM_ESP05_BP )
            {
                /* Update the status of Deceleration governor error with its Com message */
                Brk_bECDErr = SrvB_GetBit(Com_stECD, COM_STECD_PERMDECLGOVERR_BP);
            }
            else
            {
                ;
            }

            break;

        /* If signal quality is preliminary frozen, then update with freeze values */
        case COMCIL_QUAL_PREMFROZEN:

            /* Retain the previous values - Do not change */
            break;

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:

            /* Update the status of ACC deceleration demand with error value */
            Brk_bACCDeclDem = FALSE;

            /* Update the status of Break pressure with error value */
            Brk_bPres = FALSE;

            /* Update the status of Driver break with error value */
            Brk_bDrvBrk = FALSE;

            /* Update the status of Driver break is invalid with error value */
            Brk_bDrvBrkInvld = FALSE;

            /* Update the status of Deceleration governor error with error value */
            Brk_bDeclGovErr =  TRUE;

            break;
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 **************************************************************************************************
 * BrkECU_Brk_BrkEmgcy.

 * EPB1 & BRK8 :When EPB1 frame is enabled only & EPB1 has no preliminary error,also when
 *              Com_stEPBErr =0, then Brk_bEmgcyDeclDem(status of emergency brake messages) will be
 *              updated  by Com_stEmgcyDeclDem.1(recieved from EPB1).
 *              When CAN version VW\D1GP is selected then Com_stEmgcyDeclDem.0 is received from BST1
 *              When BRK8/BST1 is enabled only& BRK8/BST1 has no preliminary error then
 *               Brk_bEmgcyDeclDem will be updated by Com_stEmgcyDeclDem.0(received from BRK8/BST1).
 *
 *              When both the frame will be enabled and none of the frame has preliminary error
 *              then Brk_bEmgcyDeclDem will be logical OR ofCom_stEmgcyDeclDem.1(recieved from EPB1
 *              )and Com_stEmgcyDeclDem.0 (received from BRK8/BST1).
 * EPB_01:      When EPB_01 is enabled and EPB01 has no preliminary error then Brk_bEmgcyDeclDem
 *              (status of emergency brake messages) will be updated by Com_stEmgcyDeclDem.1
 *
 * DSQ_BrkEmgcy will be DSM_QUAL_OK if any of the frame is not in fault state.DSQ_BrkEmgcy will be
 * DSM_QUAL_DEFAULT when both the frames are in fault state.When both the frames are in Preliminary
 * error or one frame is in Preliminary error state and other one is in final error state
 * DSQ_BrkEmgcy will be DSM_QUAL_PREMFROZEN.
 * \param   uint8
 * \arg     stRootEPB
 * \param   uint8
 * \arg     stRootBRK
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2
 **************************************************************************************************
*/
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_BrkEmgcy(void)
{
    bool bNoTmpErrBRK8;         /* no temporary CAN error BRK8 */
    bool bNoFinalErrBRK8;       /* no final CAN error BRK8 */
    bool bNoTmpErrBST1;         /* no temporary CAN error BST1 */
    bool bNoFinalErrBST1;       /* no final CAN error BST1 */
    bool bNoTmpErrEPB1;         /* no temporary CAN error EBP1 */
    bool bNoFinalErrEPB1;       /* no final CAN error EBP1 */
    bool bNoTmpErrEPB01;        /* no temporary CAN error EBP01 */
    bool bNoFinalErrEPB01;      /* no final CAN error EBP01 */
    bool bNoTmpCANErr;          /* no temporary CAN error */
    bool bNoFinalCANErr;        /* no final CAN error */
    bool bFrmRxOnce;            /* status if source frame has been received at least once */
    bool bBRK8RxOnce;           /* status if BRK8 frame has been received at least once */
    bool bBST1RxOnce;           /* status if BST1 frame has been received at least once */
    bool bBRK8Ena;              /* status if BRK8 frame is enabled */
    bool bBST1Ena;              /* status if BST1 frame is enabled */

    /* Check if VW\D1GP CAN version is selected */
    if(COM_CANVER_SEL(COM_STCANVER_D1GP) != FALSE)
    {
        bBST1Ena = ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BST1_BP);
        bBRK8Ena = FALSE;

        bBST1RxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_BST1_BP);
        bBRK8RxOnce = FALSE;
    }
    else
    {
        bBST1Ena = FALSE;
        bBRK8Ena = ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK8_BP);

        bBST1RxOnce = FALSE;
        bBRK8RxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_BRK8_BP);
    }

    bNoTmpErrBRK8    = (DSM_GetDscPermission(FId_ComBRK8DefTmp) && bBRK8Ena);
    bNoFinalErrBRK8  = (DSM_GetDscPermission(FId_ComBRK8Def) && bBRK8Ena);

    bNoTmpErrBST1    = (DSM_GetDscPermission(FId_ComBST1DefTmp) && bBST1Ena);
    bNoFinalErrBST1  = (DSM_GetDscPermission(FId_ComBST1Def) && bBST1Ena);

    bNoTmpErrEPB1    = DSM_GetDscPermission(FId_ComEPB1DefTmp);
    bNoFinalErrEPB1  = DSM_GetDscPermission(FId_ComEPB1Def);

    bNoTmpErrEPB01   = DSM_GetDscPermission(FId_ComEPB01DefTmp);
    bNoFinalErrEPB01 = DSM_GetDscPermission(FId_ComEPB01Def);

    if ( (bBRK8Ena || bBST1Ena) && ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB1_BP))
    {
        bNoTmpCANErr   = bNoTmpErrBRK8 || bNoTmpErrBST1 || bNoTmpErrEPB1;
        bNoFinalCANErr = bNoFinalErrBRK8 || bNoFinalErrBST1 || bNoFinalErrEPB1;

        bFrmRxOnce = bBRK8RxOnce ||
                     bBST1RxOnce ||
                     ComCIL_GetFrmRxOnce(COM_RXFRM_EPB1_BP);

        Brk_bEmgcyDeclDem = ( (SrvB_GetBit(Com_stEmgcyDeclDem, COM_STBRK_EMGCYDECLDEM_BP)) &&
                              ((bNoTmpErrBRK8 || bNoTmpErrBST1) != FALSE)
                            ) ||
                            ( (SrvB_GetBit(Com_stEmgcyDeclDem,COM_STBRK_EMGCYDECLDEM_ONE_BP)) &&
                              (Com_stEPBErr == 0) &&
                              (bNoTmpErrEPB1 != FALSE)
                            );
    }
    else if (bBRK8Ena || bBST1Ena)
    {
        bNoTmpCANErr   = bNoTmpErrBRK8 || bNoTmpErrBST1;
        bNoFinalCANErr = bNoFinalErrBRK8 || bNoFinalErrBST1;

        bFrmRxOnce = bBRK8RxOnce || bBST1RxOnce;

        Brk_bEmgcyDeclDem = (SrvB_GetBit(Com_stEmgcyDeclDem, COM_STBRK_EMGCYDECLDEM_BP)) &&
                            (bNoTmpCANErr != FALSE);
    }
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB1_BP))
    {
        bNoTmpCANErr   = bNoTmpErrEPB1;
        bNoFinalCANErr = bNoFinalErrEPB1;

        bFrmRxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_EPB1_BP);

        Brk_bEmgcyDeclDem = (SrvB_GetBit(Com_stEmgcyDeclDem,COM_STBRK_EMGCYDECLDEM_ONE_BP)) &&
                            (Com_stEPBErr == 0) &&
                            (bNoTmpCANErr != FALSE);
    }
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB01_BP))
    {
        bNoTmpCANErr   = bNoTmpErrEPB01;
        bNoFinalCANErr = bNoFinalErrEPB01;

        bFrmRxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_EPB01_BP);

        Brk_bEmgcyDeclDem = (SrvB_GetBit(Com_stEmgcyDeclDem, COM_STBRK_EMGCYDECLDEM_ONE_BP)) &&
                            (bNoTmpCANErr != FALSE);
    }
    else
    {
        bNoTmpCANErr   = FALSE;
        bNoFinalCANErr = FALSE;
        bFrmRxOnce = FALSE;
    }

    if ( (bFrmRxOnce == FALSE) && (BusDiag_bTDiagStrt != FALSE) )
    {
        DSM_RepSignalQuality(DSQ_BrkEmgcy, COMCIL_QUAL_INIT);
    }
    else
    {
        (void)ComCIL_SetSignalQual2(COMCIL_SWTDEF_PREMFROZEN,
                                    bNoTmpCANErr,
                                    bNoFinalCANErr,
                                    &DSQ_BrkEmgcy,
                                    FALSE,
                                    NULL);

    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * BrkECU_Brk_BrkSys.
 *
 * Report status of brake system.
 * When CAN version VW\D1GP is selected update DSQ_BrkSys based on BST1 frame instead of BRK8
 * \param   uint8
 * \arg     stRoot
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_BrkSys(uint8 stRoot)
{
    /* status of DSQ */
    uint8 stSigQual;
    bool bNoTmpCANErr;       /*TempCAN error Status (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalCANErr;     /*FINAL CAN error Status (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoTmpBST1CANErr;   /*TempCAN error Status for BST1(FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalBST1CANErr; /*FINAL CAN error Status for BST1(FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoTmpBRK8CANErr;   /*TempCAN error Status for BRK8 (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalBRK8CANErr;  /*FINAL CAN error Status for BRK8(FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoTmpESP05CANErr;  /*TempCAN error Status for ESP05 (FALSE:CAN error,TRUE:no CAN error)*/
    bool bNoFinalESP05CANErr;/*FINAL CAN error Status for ESP05(FALSE:CAN error,TRUE:no CAN error)*/
    bool bActvBrkSys = FALSE;/*Status of Active break system*/

    bNoTmpBST1CANErr   = FALSE;
    bNoFinalBST1CANErr = FALSE;
    bNoTmpBRK8CANErr   = FALSE;
    bNoFinalBRK8CANErr = FALSE;
    bNoTmpESP05CANErr   = FALSE;
    bNoFinalESP05CANErr = FALSE;

    /*check if Booster1 Frame is enabled */
    if (stRoot == COM_RXFRM_BST1_BP)
    {
        bNoTmpBST1CANErr   = DSM_GetDscPermission(FId_ComBST1DefTmp);
        bNoFinalBST1CANErr = DSM_GetDscPermission(FId_ComBST1Def);
        /* Update the status of Active break system with its Com message */
        bActvBrkSys        = SrvB_GetBit(Com_stActvBrkSys, COM_STBRK_ACTVBRKSYS_BP);
    }
    /*Check if BRK8 is enabled */
    if (stRoot == COM_RXFRM_BRK8_BP)
    {
        bNoTmpBRK8CANErr   = DSM_GetDscPermission(FId_ComBRK8DefTmp);
        bNoFinalBRK8CANErr = DSM_GetDscPermission(FId_ComBRK8Def);
        /* Update the status of Active break system with its Com message */
        bActvBrkSys        = SrvB_GetBit(Com_stActvBrkSys, COM_STBRK_ACTVBRKSYS_BP);

    }
    /* Check if ESP05 frame is enabled*/
    if (stRoot == COM_RXFRM_ESP05_BP)
    {
        /* Update Temporary CAN Error State */
        bNoTmpESP05CANErr   = DSM_GetDscPermission(FId_ComESP05DefTmp);
        /* Update Final CAN error State */
        bNoFinalESP05CANErr = DSM_GetDscPermission(FId_ComESP05Def);
        /* Update the status of Active break system with its Com message */
        bActvBrkSys         = SrvB_GetBit(Com_stECD, COM_STECD_ACCDECLDEM_BP);
    }

    /*Updating temporary CAN error status from all the frames*/
    bNoTmpCANErr   = (bNoTmpBST1CANErr ||bNoTmpBRK8CANErr || bNoTmpESP05CANErr );

    /*Updating Final CAN error status from all the frames*/
    bNoFinalCANErr = (bNoFinalBST1CANErr ||bNoFinalBRK8CANErr ||bNoFinalESP05CANErr );

    /* Set the signal quality of CAN messages */
    stSigQual = ComCIL_RepSignalQualityEx(stRoot,
                                          BusDiag_bTDiagStrt,
                                          bNoTmpCANErr,
                                          bNoFinalCANErr,
                                          &DSQ_BrkSys,
                                          FALSE,
                                          NULL );

    /* Update the message as per the signal quality */
    switch (stSigQual)
    {
        /* If signal quality is OK, then update with Com messages */
        case COMCIL_QUAL_OK:
        {
            /* Update the status of Present active break system with its Com message */
            Brk_bActvBrkSysPrs = SrvB_GetBit(Com_stActvBrkSys, COM_STBRK_ACTVBRKSYSPRS_BP);

            /* Update the status of Active break system with its Com message */
            Brk_bActvBrkSys  =  bActvBrkSys;
            break;
        }

        /* If signal quality is preliminary frozen, then update with freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Retain the previous values - Do not change */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Update the status of Active break system with error value */
            Brk_bActvBrkSys  =  FALSE;

            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 **************************************************************************************************
 * BrkECU_Brk_EPBActv.
 *
 * When CAN version VW\D1GP is selected Com_stEmgcyDeclDem.0 will be received from BST! insted of BRK8
 *
 * EPB1 & BRK8:When EPB1 frame is enabled only then Brk_bEPBActv(Statusof Electronic Parking brake)
 *             will be updated by Com_stEmgcyDeclDem.1.When BRK8/BST1 frame is enable only then
 *             Brk_bEPBActv(Status of Electronic Park braking) will be updated by
 *             Com_stEmgcyDeclDem.0.
 *             When both the frames are enabled then Brk_bEPBActv(Status of ElectronicParkingbrake)
 *             will be logical OR of Com_stEmgcyDeclDem.1 and Com_stEmgcyDeclDem.0
 * EPB_01:     When EPB_01 frame is enabled then Brk_bEPBActv(Status of Electronic Parkbraking)will
 *             be updated by below mentioned logic
 *             if Com_stEPB=1 then Brk_bEPBActv =1  or
 *             if com_stEPBDem= 02 and Com_stEPBDem.2 =0 and Com_stEPB=1 then Brk_bEPBActv =1
 * DSQ_BrkEPBActv will be DSM_QUAL_OK if any of the frame is not in fault state.DSQ_BrkEPBActv will
 * be DSM_QUAL_DEFAULT when both the frames are in fault state.When both the frame is in Preliminary
 * error or one frame is in Preliminary error state and other one is in final error state
 * DSQ_BrkEPBActv will be DSM_QUAL_PREMFROZEN
 * \param   uint8
 * \arg     stRootEPB
 * \param   uint8
 * \arg     stRootBRK
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_EPBActv(void)
{
    uint8 stEPBDem;             /*Status bit for EPB demand */
    bool  bEPBActv ;            /*status for EPB activation */
    bool bNoTmpErrBRK8;         /* no temporary CAN error BRK8 */
    bool bNoFinalErrBRK8;       /* no final CAN error BRK8 */
    bool bNoTmpErrBST1;         /* no temporary CAN error BST1 */
    bool bNoFinalErrBST1;       /* no final CAN error BST1 */
    bool bNoTmpErrEPB1;         /* no temporary CAN error EBP1 */
    bool bNoFinalErrEPB1;       /* no final CAN error EBP1 */
    bool bNoTmpErrEPB01;        /* no temporary CAN error EBP01 */
    bool bNoFinalErrEPB01;      /* no final CAN error EBP01 */
    bool bNoTmpCANErr;          /* no temporary CAN error */
    bool bNoFinalCANErr;        /* no final CAN error */
    bool bFrmRxOnce;            /* status if source frame has been received at least once */
    bool bBRK8RxOnce;           /* status if BRK8 frame has been received at least once */
    bool bBST1RxOnce;           /* status if BST1 frame has been received at least once */
    bool bBRK8Ena;              /* status if BRK8 frame is enabled */
    bool bBST1Ena;              /* status if BST1 frame is enabled */

    /* Check if VW\D1GP CAN version is selected */
    if(COM_CANVER_SEL(COM_STCANVER_D1GP) != FALSE)
    {
        bBST1Ena = ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BST1_BP);
        bBRK8Ena = FALSE;

        bBST1RxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_BST1_BP);
        bBRK8RxOnce = FALSE;
    }
    else
    {
        bBST1Ena = FALSE;
        bBRK8Ena = ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK8_BP);

        bBST1RxOnce = FALSE;
        bBRK8RxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_BRK8_BP);
    }

    bNoTmpErrBRK8    = (DSM_GetDscPermission(FId_ComBRK8DefTmp) && bBRK8Ena);
    bNoFinalErrBRK8  = (DSM_GetDscPermission(FId_ComBRK8Def) && bBRK8Ena);

    bNoTmpErrBST1    = (DSM_GetDscPermission(FId_ComBST1DefTmp) && bBST1Ena);
    bNoFinalErrBST1  = (DSM_GetDscPermission(FId_ComBST1Def) && bBST1Ena);

    bNoTmpErrEPB1    = DSM_GetDscPermission(FId_ComEPB1DefTmp);
    bNoFinalErrEPB1  = DSM_GetDscPermission(FId_ComEPB1Def);

    bNoTmpErrEPB01   = DSM_GetDscPermission(FId_ComEPB01DefTmp);
    bNoFinalErrEPB01 = DSM_GetDscPermission(FId_ComEPB01Def);

    if ( (bBRK8Ena || bBST1Ena) && ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB1_BP))
    {
        bNoTmpCANErr   = bNoTmpErrBRK8 || bNoTmpErrBST1 || bNoTmpErrEPB1;
        bNoFinalCANErr = bNoFinalErrBRK8 || bNoFinalErrBST1 || bNoFinalErrEPB1;

        bFrmRxOnce = bBRK8RxOnce ||
                     bBST1RxOnce ||
                     ComCIL_GetFrmRxOnce(COM_RXFRM_EPB1_BP);

        Brk_bEPBActv = ( (SrvB_GetBit(Com_stEmgcyDeclDem, COM_STBRK_EMGCYDECLDEM_BP)) &&
                         ((bNoTmpErrBRK8 || bNoTmpErrBST1) != FALSE)
                       ) ||
                       ( (SrvB_GetBit(Com_stEmgcyDeclDem,COM_STBRK_EMGCYDECLDEM_ONE_BP)) &&
                         (Com_stEPBErr == 0) &&
                         (bNoTmpErrEPB1 != FALSE)
                       );
    }
    else if (bBRK8Ena || bBST1Ena)
    {
        bNoTmpCANErr   = bNoTmpErrBRK8 || bNoTmpErrBST1;
        bNoFinalCANErr = bNoFinalErrBRK8 || bNoFinalErrBST1;

        bFrmRxOnce = bBRK8RxOnce || bBST1RxOnce;

        Brk_bEPBActv = (SrvB_GetBit(Com_stEmgcyDeclDem, COM_STBRK_EMGCYDECLDEM_BP)) &&
                       (bNoTmpCANErr != FALSE);
    }
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB1_BP))
    {
        bNoTmpCANErr   = bNoTmpErrEPB1;
        bNoFinalCANErr = bNoFinalErrEPB1;

        bFrmRxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_EPB1_BP);

        Brk_bEPBActv = (SrvB_GetBit(Com_stEmgcyDeclDem, COM_STBRK_EMGCYDECLDEM_ONE_BP)) &&
                       (bNoTmpCANErr != FALSE);

    }
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EPB01_BP))
    {
        bNoTmpCANErr   = bNoTmpErrEPB01;
        bNoFinalCANErr = bNoFinalErrEPB01;

        bFrmRxOnce = ComCIL_GetFrmRxOnce(COM_RXFRM_EPB01_BP);

        stEPBDem = (Com_stEPBDem & COM_STEPBDEM_ERR);

        bEPBActv = (stEPBDem == COM_EPBDEM_BRKCLSD) &&
                    (!(SrvB_GetBit(Com_stEPBDem, COM_STEPB_SWTPOS_BP)));

        /* Updating ASW message  */
        Brk_bEPBActv = ((Com_stEPB == COM_EPB_BRKCLSD)||(bEPBActv)) &&
                       (bNoTmpCANErr != FALSE);
    }
    else
    {
        bNoTmpCANErr   = FALSE;
        bNoFinalCANErr = FALSE;
        bFrmRxOnce = FALSE;
    }

    if ( (bFrmRxOnce == FALSE) && (BusDiag_bTDiagStrt != FALSE) )
    {
        DSM_RepSignalQuality(DSQ_BrkEPBActv, COMCIL_QUAL_INIT);
    }
    else
    {
        (void)ComCIL_SetSignalQual2(COMCIL_SWTDEF_PREMFROZEN,
                                    bNoTmpCANErr,
                                    bNoFinalCANErr,
                                    &DSQ_BrkEPBActv,
                                    FALSE,
                                    NULL);

    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/**
 ***************************************************************************************************
 * BrkECU_Brk_BrkBstLP_inl.
 *
 * The function checks the BRK4 frame for prelimnary, final errors, and updates the signal
 * quality for Vaccum BKV information, sent to ASW. The ASW messages take upon the values
 * recieved over CAN only if none of the TO,DLC,NOCom,Hwe errors are present and if no error pattern
 * received. Based on frame errors, the signal quality DSQ_BrkBstLP will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   None
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
static inline void BrkECU_Brk_BrkBstLP_inl (uint8 FrmBitIdx,
                                            DSM_FIdType FIdDefTmp,
                                            DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* if init value for ESP_05 is received and no CAN error */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only checks current FId status */
    if ((Com_pBrkBstLP == FRM_NEUTVAL_S16) && (DSM_GetDscPermission(FIdDefTmp) != FALSE))
    {
       /* signal quality for init value */
        stSigQual = COMCIL_QUAL_INIT;

        /* set signal quality to DSM_QUAL_1 to indicate init value */
        DSM_RepSignalQuality(DSQ_BrkBstLP, stSigQual);
    }
    else
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                            BusDiag_bTDiagStrt,
                                            &FIdDefTmp,
                                            &FIdDef,
                                            &DSQ_BrkBstLP,
                                            (bool)(Com_pBrkBstLP == FRM_ERRVAL_S16),
                                            NULL);
    }

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set the Brk Booster infomation */
            Brk_pBrkBstLP = Com_pBrkBstLP;
            break;
        }

        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* update the substitute value */
            Brk_pBrkBstLP = PRES_HPA_ZERO;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * BrkECU_Brk_BrkBstLPSt_inl.
 *
 * The function checks the BRK4 frame for prelimnary, final errors, and updates the signal
 * quality for vacuum discrimination BKV information,sent to ASW. The ASW messages take upon the
 * values recieved over CAN only if none of the TO,DLC,NOCom,Hwe errors are present and if no error
 *  pattern received. Based on frame errors, the signal quality DSQ_BrkBstLPSt will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   None
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
static inline void BrkECU_Brk_BrkBstLPSt_inl (uint8 FrmBitIdx,
                                              DSM_FIdType FIdDefTmp,
                                              DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of BRk4 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_BrkBstLPSt,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set the Status of Bake Booster information  */
            Brk_stBrkBstLP = Com_stBrkBstLP;
            break;
        }

        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* update the substitute value */
            Brk_stBrkBstLP = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * BrkECU_Brk_HDCLmp_inl.
 *
 * This function checks BRK2 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkHDCLmp.
 * If the signal quality is PREMFROZEN/DEFAULT then ASW message Brk_bHDCLmp updates with Last valid value.
 * If the signal quality is INIT then ASW message Brk_bHDCLmp updates with FALSE.
 *
 *\param
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual

 ***************************************************************************************************
 */
inline void BrkECU_Brk_HDCLmp_inl (void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of BRk2 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BRK2_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComBRK2DefTmp,
                                        &FId_ComBRK2Def,
                                        &DSQ_BrkHDCLmp,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {

            Brk_bHDCLmp = SrvB_GetBit(Com_stHDCLmp, 0);
            break;
        }

        /* signal quality is preliminary frozen or default values */
        case COMCIL_QUAL_PREMFROZEN:
        default:
        {
            break;
        }

        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        {
            /* update the substitute value */
            Brk_bHDCLmp = FALSE;
            break;
        }
    }
}


/*
 ***************************************************************************************************
 * BrkECU_Brk_EPBClsd.
 *
 * This function checks EPB1 and EPB01 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkEPBClsd.When Signal quality is OK and Com_stEPB =1 (brake closed ) then
 * ASW message Brk_bEPBClsd updates with TRUE ,otherwise ASW message Brk_bEPBClsd updates with FALSE
 * If the signal quality is PREMFROZEN then ASW message Brk_bEPBClsd updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bEPBClsd updates with FALSE.
 *
 *\param
 * \arg   FIdDefTmp -  This FId will be inhibited by the preliminary frame errors of EPB1 or EPB01
                       frame.
 * \arg   FIdDef    - This FId will be inhibited by the final frame errors of EPB1 or EPB01 frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual

 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_EPBClsd(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error(TO, DLC, CNT) or error value of EPB1 or EPB01 frame*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_BrkEPBClsd,
                                        (bool)(Com_stEPBErr != FALSE),
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* check if brake closed or not */
            if (Com_stEPB == COM_BRKCLSD)
            {
                /*Update ASW message with TRUE */
                Brk_bEPBClsd = TRUE;
            }
            else
            {
                /*Update ASW message with FALSE */
                Brk_bEPBClsd = FALSE;
            }
            break;
        }

        /* signal quality is init - set init values */
        case COMCIL_QUAL_INIT:
        {
            Brk_bEPBClsd = FALSE;
            break;
        }

        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * BrkECU_Brk_HDCActv_inl.
 *
 * This function checks BRK1 and ESP05 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkHDCActv.
 * If the signal quality is PREMFROZEN then ASW message Brk_bHDCActv updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bHDCActv updates with FALSE.
 *
 *\param
 * \arg   FIdDefTmp -  This FId will be inhibited by the preliminary frame errors of BRK2 or ESP05
                       frame.
 * \arg   FIdDef    - This FId will be inhibited by the final frame errors of BRK2 or ESP05 frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual

 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void BrkECU_Brk_HDCActv_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error(TO, DLC, CNT) or error value of BRK2 or ESP05 frame*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_BrkHDCActv,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bHDCActv = (Com_stHDCActv != 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bHDCActv = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * BrkECU_Brk_HydAutoHld.
 *
 * This function checks EPB1/ESP05 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkHydAutoHld.
 * If the signal quality is PREMFROZEN then ASW message Brk_bHydAutoHld updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bHydAutoHld updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual

 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void BrkECU_Brk_HydAutoHld(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error(TO, DLC, CNT) or error value of BRK2 or ESP05 frame*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_BrkHydAutoHld,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bHydAutoHld = (Com_stHydAutoHld != 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bHydAutoHld = 0;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * BrkECU_Brk_StrtStop
 *
 * This function checks BRK11/ESP05 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkStrtStop.
 * If the signal quality is OK then ASW message Brk_stStrtStop updates with
 * COM message Com_stBrkStrtStop.
 * If the signal quality is PREMFROZEN then ASW message Brk_stStrtStop updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_stStrtStop updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality

 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_StrtStop(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of BRK11 frame or ESP05 frame*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_BrkStrtStop,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_stStrtStop = Com_stBrkStrtStop;
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_stStrtStop = 0;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * BrkECU_Brk_bASPActv_inl.
 *
 * This function checks ESP01 / ESP21 frame for preliminary, final errors, and updates the signal
 * quality DSQ_BrkASP.
 * If the signal quality is OK then ASW message Brk_bASPActv updates with
 * COM message Com_stASPActv.
 * If the signal quality is PREMFROZEN then ASW message Brk_bASPActv updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bASPActv updates with FALSE.
 *
 * \param uint8, DSM_FIdType, DSM_FIdType
 * \arg   FIdDefTmp - This FId will be inhibited by the preliminary frame errors of ESP01 or ESP21
 *                    frame.
 * \arg   FIdDef    - This FId will be inhibited by the final frame errors of ESP01 or ESP21 frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality

 ***************************************************************************************************
 */
static inline void BrkECU_Brk_bASPActv_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of ESP01 or ESP21 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_BrkASP,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bASPActv = SrvB_GetBit(Com_stASPActv , 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bASPActv = FALSE;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * BrkECU_Brk_bAWV2Actv_inl.
 *
 * This function checks ESP05 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkAWV2.
 * If the signal quality is OK then ASW message Brk_bAWV2Actv updates with
 * COM message Com_stAWV2Actv.
 * If the signal quality is PREMFROZEN then ASW message Brk_bAWV2Actv updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bAWV2Actv updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
static inline void BrkECU_Brk_bAWV2Actv_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of ESP05 frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESP05_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComESP05DefTmp,
                                        &FId_ComESP05Def,
                                        &DSQ_BrkAWV2,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bAWV2Actv = SrvB_GetBit(Com_stAWV2Actv , 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bAWV2Actv = FALSE;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * BrkECU_Brk_bADSActv_inl.
 *
 * This function checks ESP05 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkADS.
 * If the signal quality is OK then ASW message Brk_bADSActv updates with
 * COM message Com_stAWV2Actv.
 * If the signal quality is PREMFROZEN then ASW message Brk_bADSActv updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bADSActv updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
static inline void BrkECU_Brk_bADSActv_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of ESP05 frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESP05_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComESP05DefTmp,
                                        &FId_ComESP05Def,
                                        &DSQ_BrkADS,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bADSActv = SrvB_GetBit(Com_stADSActv , 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bADSActv = FALSE;
            break;
        }
    }
}


/*
 ***************************************************************************************************
 * BrkECU_Brk_HydHllHld_inl.
 *
 * This function checks BRK11 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkHydHllHld.
 * If the signal quality is OK then ASW message Brk_bHydHllHld updates with
 * COM message Com_stHydHllHld.
 * If the signal quality is PREMFROZEN then ASW message Brk_bHydHllHld updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bHydHllHld updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality

 ***************************************************************************************************
 */
static inline void BrkECU_Brk_HydHllHld_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of BRK11 frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BRK11_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComBRK11DefTmp,
                                        &FId_ComBRK11Def,
                                        &DSQ_BrkHydHllHld,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bHydHllHld = Com_stHydHllHld;
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bHydHllHld = FALSE;
            break;
        }
    }
}


/*
 ***************************************************************************************************
 * BrkECU_Brk_EPBMov
 *
 * Get EPB actuator moving status.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_EPBMov(uint8 swtSigSrc)
{
    uint8 stSigQual;
    bool bEPBMov;


    if (swtSigSrc == COM_RXFRM_BRK11_BP)
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BRK11_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComBRK11DefTmp,
                                            &FId_ComBRK11Def,
                                            &DSQ_BrkEPBMov,
                                            SrvB_GetBit(Com_stEPBMov, 1) == FALSE,
                                            NULL);

        bEPBMov = SrvB_GetBit(Com_stEPBMov, 0);
    }
    else
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_EPB01_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComEPB01DefTmp,
                                            &FId_ComEPB01Def,
                                            &DSQ_BrkEPBMov,
                                            FALSE,
                                            NULL);

        bEPBMov = (Com_stEPB == 2) ? TRUE : FALSE;
    }

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bEPBMov = bEPBMov;
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bEPBMov = FALSE;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_Brk_Halt.
 *
 * This function checks ESP02/BRK5 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkHalt.
 * If the signal quality is OK then ASW message Brk_bHalt updates with
 * COM message Com_stHalt.
 * If the signal quality is PREMFROZEN then ASW message Brk_bHalt updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bHalt updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality

 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void BrkECU_Brk_Halt(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of ESP02/BRK5 frame*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_BrkHalt,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bHalt = SrvB_GetBit(Com_stHalt , 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* If the Signal quality is defective then set defect/error values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Error/defect value */
            Brk_bHalt = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * BrkECU_Brk_bRevDrv_inl.
 *
 * This function checks ESP05 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkRevDrv.
 * If the signal quality is OK then ASW message Brk_bRevDrv updates with
 * COM message Com_stAWV2Actv.
 * If the signal quality is PREMFROZEN then ASW message Brk_bRevDrv updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bRevDrv updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
static inline void BrkECU_Brk_bRevDrv_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of ESP05 frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESP05_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComESP05DefTmp,
                                        &FId_ComESP05Def,
                                        &DSQ_BrkRevDrv,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bRevDrv = SrvB_GetBit(Com_stRevDrv , 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bRevDrv = FALSE;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * BrkECU_Brk_stHndBrk_inl.
 *
 * This function checks DSP1 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkHndBrk.
 * If the signal quality is OK then ASW message Brk_stHndBrk updates with
 * COM message Com_stHndBrk.
 * If the signal quality is PREMFROZEN then ASW message Brk_stHndBrk updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_stHndBrk updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality

 ***************************************************************************************************
 */
static inline void BrkECU_Brk_stHndBrk_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP1 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_DSP1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComDSP1DefTmp,
                                        &FId_ComDSP1Def,
                                        &DSQ_BrkHndBrk,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_stHndBrk = (Com_stHndBrk != FALSE);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_stHndBrk = 0;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * BrkECU_Brk_ESPIntvTrq_inl.
 *
 * This function checks ESP16 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkESPIntvTrq.
 * If the signal quality is OK then ASW message Brk_trqESPIntvTrq updates with
 * COM message Com_trqESPIntvTrq.
 * If the signal quality is PREMFROZEN then ASW message Brk_trqESPIntvTrq updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_trqESPIntvTrq updates with 0.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality

 ***************************************************************************************************
 */
static inline void BrkECU_Brk_ESPIntvTrq_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* if init value for ESP_16 is received and no CAN error */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only checks current FId status */
    if ((Com_trqESPIntvTrq == FRM_NEUTVAL_S16) && (DSM_GetDscPermission(FId_ComESP16DefTmp) != FALSE))
    {
       /* signal quality for init value */
        stSigQual = COMCIL_QUAL_INIT;

        /* set signal quality to DSM_QUAL_1 to indicate init value */
        DSM_RepSignalQuality(DSQ_BrkESPIntvTrq, stSigQual);
    }
    else
    {


        /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of ESP16 frame */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESP16_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComESP16DefTmp,
                                            &FId_ComESP16Def,
                                            &DSQ_BrkESPIntvTrq,
                                            (bool)(Com_trqESPIntvTrq == FRM_ERRVAL_S16),
                                            NULL);

        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case COMCIL_QUAL_OK:
            {
                Brk_trqESPIntvTrq = Com_trqESPIntvTrq;
                break;
            }

            /* signal quality is preliminary frozen  */
            case COMCIL_QUAL_PREMFROZEN:
            {
                /* Do nothing for freeze values */
                break;
            }
            /* signal quality is defect or init - set default values */
            case COMCIL_QUAL_INIT:
            case COMCIL_QUAL_DEFAULT:
            default:
            {
                /*Update ASW message with 0 */
                Brk_trqESPIntvTrq = TRQ_ZERO;
                break;
            }
        }
    }
}

/*
 ***************************************************************************************************
 * BrkECU_Brk_ESPDrvDem_inl.
 *
 * This function checks ESP16 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkESPDrvDem.
 * If the signal quality is OK then ASW message Brk_bESPDrvDem updates with
 * COM message Com_stESPDrvDem.
 * If the signal quality is PREMFROZEN then ASW message Brk_bESPDrvDem updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bESPDrvDem updates with 0.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality

 ***************************************************************************************************
 */
static inline void BrkECU_Brk_ESPDrvDem_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of ESP16 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESP16_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComESP16DefTmp,
                                        &FId_ComESP16Def,
                                        &DSQ_BrkESPDrvDem,
                                        FALSE,
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bESPDrvDem = SrvB_GetBit(Com_stESPDrvDem, 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bESPDrvDem = FALSE;
            break;
        }
    }
}
/*
 ***************************************************************************************************
 * BrkECU_Brk_ESPOffrdMode_inl.
 *
 * This function checks ESP05 frame for prelimnary, final errors, and updates the signal
 * quality DSQ_BrkOffrdMode.
 * If the signal quality is OK then ASW message Brk_bOffrdMode updates with
 * COM message Com_stESPOffrdMode.
 * If the signal quality is PREMFROZEN then ASW message Brk_bOffrdMode updates with Last valid value.
 * If the signal quality is DEFAULT then ASW message Brk_bOffrdMode updates with FALSE.
 *
 * \param
 * \arg     void
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
static inline void BrkECU_Brk_ESPOffrdMode_inl(void)
{
    uint8 stSigQual; /* status of DSQ */

    /* Examine if there is a preliminary CAN error(TO, DLC, CNT ,CS) of ESP07FR frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_ESP07FR_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComESP07FRDefTmp,
                                        &FId_ComESP07FRDef,
                                        &DSQ_BrkOffrdMode,
                                        FALSE,
                                        NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Brk_bOffrdMode = SrvB_GetBit(Com_stESPOffrdMode , 0);
            break;
        }

        /* signal quality is preliminary frozen  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing for freeze values */
            break;
        }
        /* signal quality is defective */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /*Update ASW message with 0 */
            Brk_bOffrdMode = FALSE;
            break;
        }
    }
}
