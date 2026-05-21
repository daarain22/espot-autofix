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
#include "aircecu_airc_inf.h"
#include "aircecu_airc_priv.h"

/*
 ***************************************************************************************************
 * Function Name        : AircECU_AirC_Proc_Ini
 * Function description : Init process. Initializes send messages.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        AirC_bWtHtrDem       Driver demand add on heater
 *                        AirC_bNoHtgPwrDem    No heating power demanded
 *                        AirC_bHtgWndScrRear  Status heated rear windscreen
 *                        AirC_bHtgWndScrFrt   Status heated front windscreen
 *                        AirC_bNIdlDem        Low idle engine speed demand
 *                        AirC_rClgDem         Coolant fan control
 *                        AirC_rVentLd         Ventilation fan load
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void AirCECU_AirC_Proc_Ini(void)
{

    /* AirC_bWtHtrDem      = 0; */
    /* AirC_bNoHtgPwrDem   = 0; */
    /* AirC_bHtgWndScrRear = 0; */
    /* AirC_bHtgWndScrFrt  = 0; */
    /* AirC_bNIdlDem       = 0; */
    /* AirC_bWtPmpReq      = 0; */
    AirC_rClgDem        = AIRC_RCLGDEM_DEFVAL;
    AirC_rVentLd        = AIRC_RVENTLD_DEFVAL;

    initValueRAM(0  ,&AirC_stStrtStop); /* Initialize Status of Klima Start Stop Info */
    initValueRAM(0  ,&AirC_stThmMng); /* Initialize Klima thermal management info */
    initValueRAM(0  ,&AirC_stShOffVlvDiag);  /* Initialize status of Klima valve diagnosis info */

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_AirCNIdlDem);
    ComCIL_InitSignalQuality(DSQ_AirCNoHtgPwrDem);
    ComCIL_InitSignalQuality(DSQ_AirCHtg);
    ComCIL_InitSignalQuality(DSQ_AirCClgDem);
    ComCIL_InitSignalQuality(DSQ_AirCVentLd);
    ComCIL_InitSignalQuality(DSQ_AirCStrtStop);
    ComCIL_InitSignalQuality(DSQ_AirCThmMng);
    ComCIL_InitSignalQuality(DSQ_AirCShOffVlvDiag);
    ComCIL_InitSignalQuality(DSQ_AirCWtPmpReq);

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : AirCECU_AirC_Proc
 * Function description : AirC ComCIL process
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void AirCECU_AirC_Proc(void)
{
    /* check if AC1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_AC1_BP) )
    {
        AirCECU_AirC_NIdlDem_inl(FId_ComAC1DefTmp, FId_ComAC1Def, COM_RXFRM_AC1_BP);
        AirCECU_AirC_Htg_inl(FId_ComAC1DefTmp, FId_ComAC1Def, COM_RXFRM_AC1_BP);
        AirCECU_AirC_NoHtgPwrDem_inl();
        AirCECU_AirC_ClgDem_inl(FId_ComAC1DefTmp, FId_ComAC1Def, COM_RXFRM_AC1_BP);
        AirCECU_AirC_VentLd_inl();
    }
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_AC01_BP) )
    {
        AirCECU_AirC_NIdlDem_inl(FId_ComAC01DefTmp, FId_ComAC01Def, COM_RXFRM_AC01_BP);
        AirCECU_AirC_Htg_inl(FId_ComAC01DefTmp, FId_ComAC01Def, COM_RXFRM_AC01_BP);
        AirCECU_AirC_ClgDem_inl(FId_ComAC01DefTmp, FId_ComAC01Def, COM_RXFRM_AC01_BP);
        AirCECU_AirC_StrtStop(FId_ComAC01DefTmp, FId_ComAC01Def, COM_RXFRM_AC01_BP);
        AirCECU_AirC_ThmMng(FId_ComAC01DefTmp, FId_ComAC01Def, COM_RXFRM_AC01_BP);
        AirCECU_AirC_ShOffVlvDiag_inl();
    }
    else
    {
        /* set tested flags for DFCs which are not checked due to enable condition not fulfilled */
        ComCIL_SetTstFlag(&DFC_AirCClgDemSig);
        ComCIL_SetTstFlag(&DFC_AirCVentLdSig);
    }

    /* check if AC5 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_AC5_BP) )
    {
        /* Get Status of Klima Start Stop  */
        AirCECU_AirC_StrtStop(FId_ComAC5DefTmp, FId_ComAC5Def, COM_RXFRM_AC5_BP);
        AirCECU_AirC_ThmMng(FId_ComAC5DefTmp, FId_ComAC5Def, COM_RXFRM_AC5_BP);
    }
    else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW2_BP) )
    {
        /* Get Status of Klima Start Stop  */
        AirCECU_AirC_StrtStop(FId_ComACStrtStopDefTmp, FId_ComACStrtStopDef, COM_RXFRM_GW2_BP);
    }
    else
    {
        /* Do nothing */
    }

    /* check if GW3 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_GW3_BP) )
    {
        /* Get Status of Water pump request */
        AirCECU_AirC_WtPmpReq_inl();
    }
    else
    {
        /* Do nothing */
    }

}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : AirCECU_AirC_NIdlDem_inl
 * Function description : Set low idle speed increase information for ASW.
 *
 * Input messages       : Name                 Description
 *                        Com_stAC             Status of airconditioner
 *
 * Output messages      : Name                 Description
 *                        AirC_bNIdlDem        Low idle engine speed demand
 *
 * Return value         : Name                 Description
 *                        none                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void AirCECU_AirC_NIdlDem_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_AirCNIdlDem,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* status of engine speed increase */
            AirC_bNIdlDem = SrvB_GetBit(Com_stAC, COM_STAC_NENGINC_BP);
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
            AirC_bNIdlDem = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : AirCECU_AirC_Htg_inl
 * Function description : Report status of auxiliary heating messages.
 *
 * Input messages       : Name                 Description
 *                        Com_stAC             Status of airconditioner
                          Com_stWtHtrStp       Waterheatersteps
 *
 * Output messages      : Name                 Description
 *                        AirC_bWtHtrDem       Driver demand add on heater
 *                        AirC_bHtgWndScrRear  Status of heated rear windscreen
 *                        AirC_bHtgWndScrFrt   Status of heated front windscreen
 *
 * Return value         : Name                 Description
 *                        none                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void AirCECU_AirC_Htg_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_AirCHtg,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {

            if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_AC1_BP) )
            {
                /* status of driver demand add on heater */
                AirC_bWtHtrDem = SrvB_GetBit(Com_stAC, COM_STAC_DDAOHT_BP);
            }
            else if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_AC01_BP) )
            {
                /* status of driver demand add on heater */
                AirC_bWtHtrDem = (Com_stWtHtrStp & 0x07) ? TRUE : FALSE;
            }

            /* status of heated rear windscreen */
            AirC_bHtgWndScrRear = SrvB_GetBit(Com_stAC, COM_STAC_HTREARWD_BP);
            /* status of heated front windscreen */
            AirC_bHtgWndScrFrt = SrvB_GetBit(Com_stAC, COM_STAC_HTFRNTWD_BP);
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
            AirC_bWtHtrDem = 0;
            AirC_bHtgWndScrRear = 0;
            AirC_bHtgWndScrFrt = 0;
            break;
        }

    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
 /*
 ***************************************************************************************************
 * Function Name        : AirCECU_AirC_NoHtgPwrDem_inl
 * Function description : Report status of auxiliary heating messages.
 *
 * Input messages       : Name                 Description
 *                        Com_stAC             Status of airconditioner
 *
 * Output messages      : Name                 Description
 *                        AirC_bNoHtgPwrDem    No heating power demanded
 *
 * Return value         : Name                 Description
 *                        none                    -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void AirCECU_AirC_NoHtgPwrDem_inl(void)
{
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_AC1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComAC1DefTmp,
                                        &FId_ComAC1Def,
                                        &DSQ_AirCNoHtgPwrDem,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* status of no heating power demanded */
            AirC_bNoHtgPwrDem = SrvB_GetBit(Com_stAC, COM_STAC_NOHEATPWR_BP);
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
            AirC_bNoHtgPwrDem = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : AirCECU_AirC_ClgDem_inl
 * Function description : Set coolant fan control information for ASW.
 *
 * Input messages       : Name                       Description
 *                        Com_rClgFan                Coolant fan control
 *
 * Output messages      : Name                       Description
 *                        AirC_rClgDem               Coolant fan control
 *
 * Return value         : Name                       Description
 *                        void                       -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void AirCECU_AirC_ClgDem_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_AirCClgDem,
                                        Com_rClgFan == FRM_ERRVAL_S16,
                                        &DFC_AirCClgDemSig);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set coolant fan control */
            AirC_rClgDem = Com_rClgFan;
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
            /* Set default value */
            AirC_rClgDem = AIRC_RCLGDEM_DEFVAL;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * Function Name        : AirCECU_AirC_VentLd_inl
 * Function description : Set ventilation fan load information for ASW.
 *
 * Input messages       : Name                       Description
 *                        Com_rFan                   Coolant fan load
 *
 * Output messages      : Name                       Description
 *                        AirC_rVentLd               Ventilation fan load
 *
 * Return value         : Name                       Description
 *                        void                       -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void AirCECU_AirC_VentLd_inl(void)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Check if there is any error (TO, DLC, CNT, CS) for AC1 frames */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_AC1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComAC1DefTmp,
                                        &FId_ComAC1Def,
                                        &DSQ_AirCVentLd,
                                        Com_rFan == FRM_ERRVAL_S16,
                                        &DFC_AirCVentLdSig);

    /* Set messages for ASW depending on signal quality */
    switch (stSigQual)
    {
        /* In case of OK */
        case COMCIL_QUAL_OK:
        {
            /* Set coolant fan load */
            AirC_rVentLd = Com_rFan;
            break;
        }
        /* In case of preliminary frozen */
        case COMCIL_QUAL_PREMFROZEN:
        {
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Set default value */
            AirC_rVentLd = AIRC_RVENTLD_DEFVAL;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

 /*
 ***************************************************************************************************
 * AirCECU_AirC_StrtStop.
 *
 * Report status of Klima Start Stop Information.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void AirCECU_AirC_StrtStop(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{                              
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC)of GW2/Klima_01 Frame or Preliminary error of 
       Start Stop Info */
    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_AirCStrtStop,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Update ASW message from COM message */
            AirC_stStrtStop = Com_stACStrtStop ;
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
            AirC_stStrtStop = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * AirCECU_AirC_ThmMng 
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_AirCThmMng based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void AirCECU_AirC_ThmMng(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;
    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of AC01/AC5 frame*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_AirCThmMng,
                                        FALSE,
                                        NULL);
    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Hood status information for ASW */
            AirC_stThmMng = Com_stThmMng;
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
            /* set init/defect value */
            AirC_stThmMng = 0;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * AirCECU_AirC_ShOffVlvDiag_inl 
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_AirCShOffVlvDiag based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */

static inline void AirCECU_AirC_ShOffVlvDiag_inl(void)
{
    uint8 stSigQual;
    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of AC01 frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_AC01_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComAC01DefTmp,
                                        &FId_ComAC01Def,
                                        &DSQ_AirCShOffVlvDiag,
                                        FALSE,
                                        NULL);
    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* AC valve diagnosis information to ASW */
            AirC_stShOffVlvDiag = Com_stShOffVlvDiag;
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
            /* set init/defect value */
            AirC_stShOffVlvDiag = 0;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * AirCECU_AirC_WtPmpReq_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_AirCWtPmpReq based on the error
 * conditions.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp, FIdDef
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void AirCECU_AirC_WtPmpReq_inl(void)
{

    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW3_BP,
                                          BusDiag_bTDiagStrt,
                                          ((DSM_GetDscPermission(FId_ComGW3DefTmp)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComAC3DefTmp)!= FALSE)),
                                          ((DSM_GetDscPermission(FId_ComGW3Def)!= FALSE) &&
                                          (DSM_GetDscPermission(FId_ComAC3Def)!= FALSE)),
                                          &DSQ_AirCWtPmpReq,
                                          FALSE,
                                          NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Water pump request status for ASW */
            AirC_bWtPmpReq = SrvB_GetBit(Com_stWtPmpReqAirC, COM_STWTPMPREQAIRC_BP);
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
            /* used default values */
            AirC_bWtPmpReq = FALSE;
            break;
        }
    }
}
