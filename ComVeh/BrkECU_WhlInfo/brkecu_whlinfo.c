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
#include "brkecu_whlinfo_inf.h"
#include "brkecu_whlinfo_priv.h"


/*
 ***************************************************************************************************
 * BrkECU_WhlInfo_Proc_Ini.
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

void BrkECU_WhlInfo_Proc_Ini(void)
{
    /* init messages */
    initValueRAM(0, &Brk_numWhlIncFrtRht);
    initValueRAM(0, &Brk_numWhlIncFrtLeft);
    initValueRAM(0, &Brk_numWhlIncRrRht);
    initValueRAM(0, &Brk_numWhlIncRrLeft);

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_BrkWhlIncFrtRht);
    ComCIL_InitSignalQuality(DSQ_BrkWhlIncFrtLeft);
    ComCIL_InitSignalQuality(DSQ_BrkWhlIncRrRht);
    ComCIL_InitSignalQuality(DSQ_BrkWhlIncRrLeft);
    ComCIL_InitSignalQuality(DSQ_BrkWhlDirFrtRht);
    ComCIL_InitSignalQuality(DSQ_BrkWhlDirFrtLeft);
    ComCIL_InitSignalQuality(DSQ_BrkWhlDirRrRht);
    ComCIL_InitSignalQuality(DSQ_BrkWhlDirRrLeft);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_WhlInfo_Proc.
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

void BrkECU_WhlInfo_Proc(void)
{
    bool stWhlIncErr;
    bool stWhlSensErr;

    /* check if BRK10 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_BRK10_BP) )
    {
        /* calculate wheel increments */
        Brk_numWhlIncFrtLeft = BrkECU_WhlInfo_WhlInc(COM_RXFRM_BRK10_BP,
                                                     FId_ComBRK10DefTmp,
                                                     FId_ComBRK10Def,
                                                     Com_numWhlIncFrtLeft,
                                                     0,
                                                     DSQ_BrkWhlIncFrtLeft);
        Brk_numWhlIncFrtRht  = BrkECU_WhlInfo_WhlInc(COM_RXFRM_BRK10_BP,
                                                     FId_ComBRK10DefTmp,
                                                     FId_ComBRK10Def,
                                                     Com_numWhlIncFrtRht,
                                                     1,
                                                     DSQ_BrkWhlIncFrtRht);
        Brk_numWhlIncRrLeft  = BrkECU_WhlInfo_WhlInc(COM_RXFRM_BRK10_BP,
                                                     FId_ComBRK10DefTmp,
                                                     FId_ComBRK10Def,
                                                     Com_numWhlIncRrLeft,
                                                     2,
                                                     DSQ_BrkWhlIncRrLeft);
        Brk_numWhlIncRrRht   = BrkECU_WhlInfo_WhlInc(COM_RXFRM_BRK10_BP,
                                                     FId_ComBRK10DefTmp,
                                                     FId_ComBRK10Def,
                                                     Com_numWhlIncRrRht,
                                                     3,
                                                     DSQ_BrkWhlIncRrRht);

        /* check wheel increment error only if there is no BRK10 CAN error */
        if (DSM_GetDscPermission(FId_ComBRK10DefTmp))
        {
            /* get wheel increment error status */
            /* MISRA RULE 33 VIOLATION: No side effects since functions only get status */
            stWhlIncErr = (bool)(BrkECU_WhlInfo_WhlIncErr(Com_numWhlIncFrtLeft, 0) ||
                                 BrkECU_WhlInfo_WhlIncErr(Com_numWhlIncFrtRht, 1) ||
                                 BrkECU_WhlInfo_WhlIncErr(Com_numWhlIncRrLeft, 2) ||
                                 BrkECU_WhlInfo_WhlIncErr(Com_numWhlIncRrRht, 3));

            /* report wheel increment error */
            (void)DSM_DebRepCheck( DFC_BrkWhlIncErr,
                                   (stWhlIncErr != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK,
                                   0,
                                   (uint32)DT );
        }
        else
        {
            DSM_ResetDebounce(DFC_BrkWhlIncErr);
        }


        /* calculate wheel directions */
        Brk_bWhlDirFrtLeft = BrkECU_WhlInfo_WhlDir(COM_RXFRM_BRK10_BP,
                                                   FId_ComBRK10DefTmp,
                                                   FId_ComBRK10Def,
                                                   0,
                                                   DSQ_BrkWhlDirFrtLeft);
        Brk_bWhlDirFrtRht  = BrkECU_WhlInfo_WhlDir(COM_RXFRM_BRK10_BP,
                                                   FId_ComBRK10DefTmp,
                                                   FId_ComBRK10Def,
                                                   1,
                                                   DSQ_BrkWhlDirFrtRht);
        Brk_bWhlDirRrLeft  = BrkECU_WhlInfo_WhlDir(COM_RXFRM_BRK10_BP,
                                                   FId_ComBRK10DefTmp,
                                                   FId_ComBRK10Def,
                                                   2,
                                                   DSQ_BrkWhlDirRrLeft);
        Brk_bWhlDirRrRht   = BrkECU_WhlInfo_WhlDir(COM_RXFRM_BRK10_BP,
                                                   FId_ComBRK10DefTmp,
                                                   FId_ComBRK10Def,
                                                   3,
                                                   DSQ_BrkWhlDirRrRht);
    }
    else
    {
        /* set the tested flag for DFC_BrkWhlIncErr */
        ComCIL_SetTstFlag(&DFC_BrkWhlIncErr);

    }
    /* check if ESP03 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP03_BP) )
    {
        /* calculate wheel directions */
        Brk_bWhlDirFrtLeft = BrkECU_WhlInfo_WhlDir(COM_RXFRM_ESP03_BP,
                                                   FId_ComESP03DefTmp,
                                                   FId_ComESP03Def,
                                                   0,
                                                   DSQ_BrkWhlDirFrtLeft);
        Brk_bWhlDirFrtRht  = BrkECU_WhlInfo_WhlDir(COM_RXFRM_ESP03_BP,
                                                   FId_ComESP03DefTmp,
                                                   FId_ComESP03Def,
                                                   1,
                                                   DSQ_BrkWhlDirFrtRht);
        Brk_bWhlDirRrLeft  = BrkECU_WhlInfo_WhlDir(COM_RXFRM_ESP03_BP,
                                                   FId_ComESP03DefTmp,
                                                   FId_ComESP03Def,
                                                   2,
                                                   DSQ_BrkWhlDirRrLeft);
        Brk_bWhlDirRrRht   = BrkECU_WhlInfo_WhlDir(COM_RXFRM_ESP03_BP,
                                                   FId_ComESP03DefTmp,
                                                   FId_ComESP03Def,
                                                   3,
                                                   DSQ_BrkWhlDirRrRht);
    }
    else
    {
        /* nothing to do */
    }

    /* check if ESPK10 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_ESPK10_BP) )
    {
        /* calculate wheel increments */
        Brk_numWhlIncFrtLeft = BrkECU_WhlInfo_WhlInc(COM_RXFRM_ESPK10_BP,
                                                     FId_ComESPK10DefTmp,
                                                     FId_ComESPK10Def,
                                                     Com_numWhlIncFrtLeft,
                                                     0,
                                                     DSQ_BrkWhlIncFrtLeft);
        Brk_numWhlIncFrtRht  = BrkECU_WhlInfo_WhlInc(COM_RXFRM_ESPK10_BP,
                                                     FId_ComESPK10DefTmp,
                                                     FId_ComESPK10Def,
                                                     Com_numWhlIncFrtRht,
                                                     1,
                                                     DSQ_BrkWhlIncFrtRht);
        Brk_numWhlIncRrLeft  = BrkECU_WhlInfo_WhlInc(COM_RXFRM_ESPK10_BP,
                                                     FId_ComESPK10DefTmp,
                                                     FId_ComESPK10Def,
                                                     Com_numWhlIncRrLeft,
                                                     2,
                                                     DSQ_BrkWhlIncRrLeft);
        Brk_numWhlIncRrRht   = BrkECU_WhlInfo_WhlInc(COM_RXFRM_ESPK10_BP,
                                                     FId_ComESPK10DefTmp,
                                                     FId_ComESPK10Def,
                                                     Com_numWhlIncRrRht,
                                                     3,
                                                     DSQ_BrkWhlIncRrRht);

    }

    /* check if BRK11 or ESP07FR frame is enabled */
    /* MISRA RULE 33 VIOLATION: No side effects since functions only get enable status */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_BRK11_BP) ||
         ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_ESP07FR_BP) )
    {
        /* check wheel sensor error only if there is no CAN error */
        /* MISRA RULE 33 VIOLATION: No side effects since functions only check current FId status */
        if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_BRK11_BP) && DSM_GetDscPermission(FId_ComBRK11DefTmp)) ||
             (ComCIL_GetFrmEna(Com_stFrmRxEna, COM_RXFRM_ESP07FR_BP) && DSM_GetDscPermission(FId_ComESP07FRDefTmp)) )
        {
            /* MISRA RULE 33 VIOLATION: No side effects since functions only get status */
            stWhlSensErr = (bool)( BrkECU_WhlInfo_WhlSensErr(Com_stWhlSensFrtLeft, 0) ||
                                   BrkECU_WhlInfo_WhlSensErr(Com_stWhlSensFrtRht, 1) ||
                                   BrkECU_WhlInfo_WhlSensErr(Com_stWhlSensRrLeft, 2) ||
                                   BrkECU_WhlInfo_WhlSensErr(Com_stWhlSensRrRht, 3) );

            /* report wheel sensor error */
            (void)DSM_DebRepCheck( DFC_BrkWhlSensErr,
                                   (stWhlSensErr != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK,
                                   0,
                                   (uint32)DT );
        }
        else
        {
            DSM_ResetDebounce(DFC_BrkWhlSensErr);
        }
    }
    else
    {
        /*Set the tested flag for DFC_BrkWhlSensErr */
        ComCIL_SetTstFlag(&DFC_BrkWhlSensErr);
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_WhlInfo_WhlInc
 *
 * Calculate wheel increments and update corresponding signal qualities.
 *
 * \param   numWhlInc    number of wheel increments received from CAN
 * \param   index        index of quality bit for the given wheel increment received from CAN
 * \param   dsqWhlInc    DSQ which is associated to the ASW message
 * \return  returns the calculated wheel increment for ASW
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static sint16 BrkECU_WhlInfo_WhlInc(uint8 FrmBitIdx,
                                    DSM_FIdType FIdDefTmp,
                                    DSM_FIdType FIdDef,
                                    sint16 numWhlInc,
                                    uint index,
                                    DSM_DSQType dsqWhlInc)
{
    sint16 numWhlIncOut = 0;
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &dsqWhlInc,
                                        (bool)((numWhlInc == MAXSINT16) || SrvB_GetBit(Com_stWhlIncInvld, index)),
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with actual value */
        case COMCIL_QUAL_OK:
        {
            /* if not init value use received value, 0 otherwise */
            numWhlIncOut = (numWhlInc == MINSINT16) ? 0 : numWhlInc;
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
            numWhlIncOut  = 0;
            break;
        }
    }

    return (numWhlIncOut);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_WhlInfo_WhlDir
 *
 * Calculate wheel direction and update corresponding signal qualities.
 *
 * \param   index        index of wheel direction and corresponding quality bit to be handled
 * \param   dsqWhlDir    DSQ which is associated to the ASW message
 * \arg   FIdDefTmp -  This FId will be inhibited by the preliminary frame errors of BRK10/ESP_03 frame.
 * \arg   FIdDef    - This FId will be inhibited by the final frame errors of BRK10/ESP_03 frame.
 * \return  returns the calculated wheel direction for ASW
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static bool BrkECU_WhlInfo_WhlDir(uint8 FrmBitIdx,
                                  DSM_FIdType FIdDefTmp,
                                  DSM_FIdType FIdDef,
                                  uint index,
                                  DSM_DSQType dsqWhlDir)
{
    uint8 stSigQual;
    bool bWhlDir = FALSE;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &dsqWhlDir,
                                        SrvB_GetBit(Com_stWhlDirInvld, index),
                                        NULL);

    switch(stSigQual)
    {
        /* signal quality is OK - update with actual value */
        case COMCIL_QUAL_OK:
        {
            bWhlDir = SrvB_GetBit(Com_stWhlDir, index);
            break;
        }

        /* signal quality is preliminary frozen or defect */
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
            bWhlDir = FALSE;
            break;
        }
    }

    return (bWhlDir);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


 /*
 ***************************************************************************************************
 * BrkECU_WhlInfo_WhlIncErr
 *
 * Get error status for wheel increments.
 *
 * \param   numWhlInc    number of wheel increments received from CAN
 * \param   index        index of quality bit for the given wheel increment received from CAN
 * \seealso DSM_DebRepCheck
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static bool BrkECU_WhlInfo_WhlIncErr(sint16 numWhlInc, uint index)
{
    bool stWhlIncErr;

    stWhlIncErr = (bool)( (SrvB_GetBit(Com_swtWhlIncErrMsk_C, index)) &&
                          (SrvB_GetBit(Com_stWhlIncInvld, index)) &&
                          ((numWhlInc == FRM_ERRVAL_S16) || (numWhlInc > COM_NUMWHLINCMAX)) &&
                          (numWhlInc != FRM_NEUTVAL_S16) );

    return (stWhlIncErr);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_WhlInfo_WhlSensErr
 *
 * Get error status for wheel sensor.
 *
 * \param   stWhlSens    status message of wheel sensor
 * \param   index        index of quality bit for the given wheel increment received from CAN
 * \seealso DSM_DebRepCheck
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static bool BrkECU_WhlInfo_WhlSensErr(uint8 stWhlSens, uint index)
{
    bool stWhlSensErr;

    stWhlSensErr = (bool)( (SrvB_GetBit(Com_swtWhlSensErrMsk_C, index)) &&
                           (stWhlSens > 0 ) );

    return (stWhlSensErr);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
