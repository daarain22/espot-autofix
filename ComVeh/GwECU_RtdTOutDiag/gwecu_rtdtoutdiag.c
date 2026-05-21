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
#include "gwecu_rtdtoutdiag_inf.h"
#include "gwecu_rtdtoutdiag_priv.h"

/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * GWECU_RtdTOutDiag_Proc_ini.
 *
 * Initialization process.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_RtdTOutDiag_Proc_Ini(void)
{
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * GWECU_RtdTOutDiag_Proc
 * Gateway process implementation for handling routed timeout bits from Gateway ECU
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetDscPermission, SrvB_GetBit, DSM_ResetDebounce, DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void GWECU_RtdTOutDiag_Proc(void)
{
    #if ((HEVTYP_SY > 0) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0))

    /* report DFC_ComElecDrvReq */
    GWECU_RtdTOutDiag_TOutRep(ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW11_BP),
                              DSM_GetDscPermission(FId_ComGW11DefTmp),
                              Com_stElecDrvReqTOut != FALSE,
                              DFC_ComElecDrvReq);

    #endif /*((HEVTYP_SY > 0) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0))*/


    #if ((STSP_SY > 0) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0))

    /* report DFC_ComSMLS01TO */
    GWECU_RtdTOutDiag_TOutRep(ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW11_BP),
                              DSM_GetDscPermission(FId_ComGW11DefTmp),
                              Com_stSMLS01FrmTO != FALSE,
                              DFC_ComSMLS01TO);

    /* report DFC_ComPRKA01TO based on if Parkhilfe is coded*/
    GWECU_RtdTOutDiag_TOutRep((ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW05_BP) &&
                              (BasSvrAppl_swtCodPark == COM_CODPARK_ENA)),
                              DSM_GetDscPermission(FId_ComGW05DefTmp),
                              (SrvB_GetBit(Com_stRtdFrmTO, COM_RTDFRMTO_PH_BP) != FALSE),
                              DFC_ComPRKA01TO);

    /* report DFC_ComQSP01TO based on if QSP is coded*/
    GWECU_RtdTOutDiag_TOutRep((ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW05_BP) &&
                              (BasSvrAppl_swtCodQsp == COM_CODQSP_ENA)),
                              DSM_GetDscPermission(FId_ComGW05DefTmp),
                              (SrvB_GetBit(Com_stQSPTOut, COM_QSP01FRMTO_BP) != FALSE),
                              DFC_ComQSP01TO);

    #endif /* ((STSTP_SY > 0) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)) */


    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    /* report DFC_ComBSG4TO */
    GWECU_RtdTOutDiag_TOutRep(ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW2_BP),
                              DSM_GetDscPermission(FId_ComGW2DefTmp),
                              (SrvB_GetBit(Com_stBSGFrmTO, COM_STBSG4TO_BP) != FALSE),
                              DFC_ComBSG4TO);

    /* report DFC_ComKSY04TO */
    GWECU_RtdTOutDiag_TOutRep(ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW2_BP),
                              DSM_GetDscPermission(FId_ComGW2DefTmp),
                              (SrvB_GetBit(Com_stKSYFrmTO, COM_KSY04FRMTO_BP) != FALSE),
                              DFC_ComKSY04TO);

    /* report DFC_ComAC2TO based on AC coding */
    GWECU_RtdTOutDiag_TOutRep((ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW2_BP) &&
                              (SrvB_GetBit(Com_stCodFrmDisbl, COM_STCODFRMDISBL_AC_BP) == FALSE)),
                              DSM_GetDscPermission(FId_ComGW2DefTmp),
                              (SrvB_GetBit(Com_stAC2TO, COM_STAC2TO_BP) != FALSE),
                              DFC_ComAC2TO);

    /* report DFC_ComAC3TO */
    GWECU_RtdTOutDiag_TOutRep(ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW3_BP),
                              DSM_GetDscPermission(FId_ComGW3DefTmp),
                              (SrvB_GetBit(Com_stAC3TOut, COM_STAC3TO_BP) != FALSE),
                              DFC_ComAC3TO);

    /* report DFC_ComSTH1TO */
    GWECU_RtdTOutDiag_TOutRep(((ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW1_BP)) &&
                              (Com_swtAuxHtg_C == COM_AUXHTGSEL_GW1) &&
                              (BasSvrAppl_swtLCodHeater == BASSVRAPPL_HEATER_ENA) &&
                              (SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_PRS_BP))),
                              DSM_GetDscPermission(FId_ComGW1DefTmp),
                              (SrvB_GetBit(Com_stAuxHtg, COM_STAUXHTG_FRMTOUT_BP) != FALSE),
                              DFC_ComSTH1TO);

    /* report DFC_ComAC5RtdTO */
    GWECU_RtdTOutDiag_TOutRep(ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW1_BP),
                              DSM_GetDscPermission(FId_ComGW1DefTmp),
                              (SrvB_GetBit(Com_stAC5TO, COM_STAC5TO_BP) != FALSE),
                              DFC_ComAC5RtdTO);

    #endif /* ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0) */


    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    /* report DFC_ComFA02TO based on if Long Coding is active for Niveau and vehicle variant is D4/C7*/
    GWECU_RtdTOutDiag_TOutRep((ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW05_BP) &&
                              (BasSvrAppl_swtLCodNiveau == BASSVRAPPL_NIVEAU_ENA) &&
                              (SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_D4) != FALSE)),
                              DSM_GetDscPermission(FId_ComGW05DefTmp),
                              (SrvB_GetBit(Com_stFATOut, COM_FA02FRMTO_BP) != FALSE),
                              DFC_ComFA02TO);

    /* Handling of BCM1_02_alt for both GW05 and/or GW11 frames */
    GWECU_RtdTOutDiag_BCM102old();
    #endif /* ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) */

    #if (((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) || (CANVER_SY == CANVER_MQB))
    /* check if GW05 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW05_BP) != FALSE)
    {
        GWECU_RtdTOutDiag_TOutRep(TRUE,
                              DSM_GetDscPermission(FId_ComGW05DefTmp),
                              (SrvB_GetBit(Com_stRtdFrmTO, COM_STRTDFRMTO_KLIMA02_BP) != FALSE),
                              DFC_ComACSensTO);
    }
    /* check if GW72 is enabled
       GW05 and GW72 frames are mutually exclusive */
    else if (ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW72_BP) != FALSE)
    {
        GWECU_RtdTOutDiag_TOutRep(TRUE,
                              DSM_GetDscPermission(FId_ComGW72DefTmp),
                              (SrvB_GetBit(Com_stRtdFrmTO, COM_STRTDFRMTO_KLIMA02_BP) != FALSE),
                              DFC_ComACSensTO);
    }
    else
    {
        /* set the Tested flag when both GW72 and GW05 frames are not enabled */
        ComCIL_SetTstFlag(&DFC_ComACSensTO);
    }
    #endif
    /* end of #if (((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) || (CANVER_SY == CANVER_MQB)) */

    #if (CANVER_SY == CANVER_MLB)

    /* report DFC_ComAC08FWKRtdTO */
    GWECU_RtdTOutDiag_TOutRep(ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GWFWK01_BP),
                              DSM_GetDscPermission(FId_ComGWFWK01DefTmp),
                              (SrvB_GetBit(Com_stGWFWK01RtdTOut, COM_STGWFWK01RTDTOUT_BP) != FALSE),
                              DFC_ComAC08FWKRtdTO);

    #endif /* (CANVER_SY == CANVER_MLB) */

}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/**
 ***************************************************************************************************
 * GWECU_RtdTOutDiag_BCM102old
 * Implementation for handling routed timeout bit BCM1_02_alt for GW05 and/or GW11 frames.
 * Made it a separate function because of complex query conditions.
 *
 * \param    void
 * \return   void
 * \retval   None
 * \seealso  ComCIL_GetFrmEna
 * \seealso  DSM_GetDscPermission
 * \seealso  GWECU_RtdTOutDiag_TOutRep
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
static void GWECU_RtdTOutDiag_BCM102old(void)
{
    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    bool bGW05FrmEna = ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW05_BP);
    bool bGW11FrmEna = ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8)COM_RXFRM_GW11_BP);
    bool bGwFrmEna = bGW05FrmEna || bGW11FrmEna;

    bool bGW05Perm = DSM_GetDscPermission(FId_ComGW05DefTmp);
    bool bGW11Perm = DSM_GetDscPermission(FId_ComGW11DefTmp);

    bool bGW05RepRls = bGW05FrmEna && bGW05Perm;
    bool bGW11RepRls = bGW11FrmEna && bGW11Perm;
    bool bRepRls = bGW05RepRls || bGW11RepRls;

    bool bToutCond = (bGW05RepRls && SrvB_GetBit(Com_stRtdFrmTO, COM_STDSPL_RTDFRMTO_BP)) ||
                     (bGW11RepRls && SrvB_GetBit(Com_stRtdFrmTO, COM_BCM102_RTDFRMTO_BP));

    GWECU_RtdTOutDiag_TOutRep(bGwFrmEna, bRepRls, bToutCond, DFC_ComBCM102TO);
    #endif
    /* end of #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) */
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/**
 ***************************************************************************************************
 * GWECU_RtdTOutDiag_TOutRep
 * DFC handling for timeout bits from routed CAN frames via the Gateway.
 *
 * \param    bGwFrmEna       Enable status of the Gateway frame where the routed frame is included
 * \param    bRepRls         Release status for reporting the routed timeout DFC
 * \param    bTOutCond       Timeout condition
 * \param    DFCName         Name of the DFC to be reported.
 * \return   void
 * \retval   None
 * \seealso  DSM_DebRepCheck
 * \seealso  DSM_ResetDebounce
 * \seealso  ComCIL_SetTstFlag
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void GWECU_RtdTOutDiag_TOutRep(bool bGwFrmEna, bool bRepRls, bool bTOutCond, DSM_DFCType DFCName)
{
    /* check if gateway frame is active */
    if (bGwFrmEna != FALSE)
    {
        /* check if reporting of DFC is released */
        if (bRepRls != FALSE)
        {
            /* report timeout status to DSM */
            (void)DSM_DebRepCheck( DFCName
                                 , (bTOutCond != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                 , 0
                                 , (uint32)DT );
        }
        else
        {
            /* reset debouncing since release condition failed */
            DSM_ResetDebounce(DFCName);
        }
    }
    else
    {
        /* set tested flag because DFC cannot be checked */
        ComCIL_SetTstFlag(&DFCName);
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
