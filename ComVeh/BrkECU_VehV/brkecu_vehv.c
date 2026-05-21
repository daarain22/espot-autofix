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
#include "brkecu_vehv_inf.h"
#include "brkecu_vehv_priv.h"

 /*
 ***************************************************************************************************
 * Local Defines
 ***************************************************************************************************
 */


 /*
 ***************************************************************************************************
 * Local Type definitions
 ***************************************************************************************************
 */

 /*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */



/**
 ***************************************************************************************************
 * BrkECU_VehV_Proc_Ini.
 *
 * Initialization of  interface messages.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso  None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void BrkECU_VehV_Proc_Ini(void)
{
    /* init messages */
    initValueRAM(VEL_ZERO, &VehV_vWhlFrtL);
    initValueRAM(VEL_ZERO, &VehV_vWhlFrtR);
    initValueRAM(VEL_ZERO, &VehV_vWhlRrL);
    initValueRAM(VEL_ZERO, &VehV_vWhlRrR);

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_VehVWhlFrtL);
    ComCIL_InitSignalQuality(DSQ_VehVWhlFrtR);
    ComCIL_InitSignalQuality(DSQ_VehVWhlRrL);
    ComCIL_InitSignalQuality(DSQ_VehVWhlRrR);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * BrkECU_VehV_Proc
 *
 * This is a 20msec process, which updates the ASW messages with the messages received from BrkECU
 * based on the signal qualities and activation/deactivation of frames.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_GetFrmEna
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void BrkECU_VehV_Proc(void)
{

    /* check if BRK3 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK3_BP)))
    {
        /* calculate wheel speed information */
        VehV_vWhlFrtL = BrkECU_VehV_WhlSpd(COM_RXFRM_BRK3_BP,
                                           FId_ComBRK3DefTmp,
                                           FId_ComBRK3Def,
                                           Com_vWhlFrtL,
                                           DSQ_VehVWhlFrtL);
        VehV_vWhlFrtR = BrkECU_VehV_WhlSpd(COM_RXFRM_BRK3_BP,
                                           FId_ComBRK3DefTmp,
                                           FId_ComBRK3Def,
                                           Com_vWhlFrtR,
                                           DSQ_VehVWhlFrtR);
        VehV_vWhlRrL  = BrkECU_VehV_WhlSpd(COM_RXFRM_BRK3_BP,
                                           FId_ComBRK3DefTmp,
                                           FId_ComBRK3Def,
                                           Com_vWhlRrL,
                                           DSQ_VehVWhlRrL);
        VehV_vWhlRrR  = BrkECU_VehV_WhlSpd(COM_RXFRM_BRK3_BP,
                                           FId_ComBRK3DefTmp,
                                           FId_ComBRK3Def,
                                           Com_vWhlRrR,
                                           DSQ_VehVWhlRrR);

        /* report wheel speed signal error DFC based on the error pattern */
        BrkECU_VehV_Err_inl(FId_ComBRK3DefTmp);
    }
    /* check if ESP03 frame is enabled */
    else if ((ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESP03_BP)))
    {
        /* calculate wheel speed information */
        VehV_vWhlFrtL = BrkECU_VehV_WhlSpd(COM_RXFRM_ESP03_BP,
                                           FId_ComESP03DefTmp,
                                           FId_ComESP03Def,
                                           Com_vWhlFrtL,
                                           DSQ_VehVWhlFrtL);
        VehV_vWhlFrtR = BrkECU_VehV_WhlSpd(COM_RXFRM_ESP03_BP,
                                           FId_ComESP03DefTmp,
                                           FId_ComESP03Def,
                                           Com_vWhlFrtR,
                                           DSQ_VehVWhlFrtR);
        VehV_vWhlRrL  = BrkECU_VehV_WhlSpd(COM_RXFRM_ESP03_BP,
                                           FId_ComESP03DefTmp,
                                           FId_ComESP03Def,
                                           Com_vWhlRrL,
                                           DSQ_VehVWhlRrL);
        VehV_vWhlRrR  = BrkECU_VehV_WhlSpd(COM_RXFRM_ESP03_BP,
                                           FId_ComESP03DefTmp,
                                           FId_ComESP03Def,
                                           Com_vWhlRrR,
                                           DSQ_VehVWhlRrR);

        /* report wheel speed signal error DFC based on the error pattern */
        BrkECU_VehV_Err_inl(FId_ComESP03DefTmp);
    }
    else
    {
        /* set tested flags for DFCs which are not checked due to enable condition not fulfilled */
        ComCIL_SetTstFlag(&DFC_VehVWhlSig);
        ComCIL_SetTstFlag(&DFC_VehVWhlLoVltg);
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_VehV_WhlSpd
 *
 * Calculate wheel speed information and update corresponding signal qualities.
 *
 * \param   FrmBitIdx    frame enable bit position
 * \param   FIdDefTmp    FId to freeze value
 * \param   FIdDef       FId to set default value
 * \param   vWhl         wheel speed
 * \param   dsqWhlInc    DSQ which is associated to the ASW message
 * \return  returns the calculated wheel speed for ASW
 * \seealso ComCIL_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

sint16 BrkECU_VehV_WhlSpd(uint8 FrmBitIdx,
                          DSM_FIdType FIdDefTmp,
                          DSM_FIdType FIdDef,
                          sint16 vWhl,
                          DSM_DSQType dsqWhlSpd)
{
    sint16 vWhlOut = VEL_ZERO;
    uint8 stSigQual;

    /* set signal quality according to CAN/signal errors */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &dsqWhlSpd,
                                        (bool)(vWhl == FRM_ERRVAL_S16),
                                        NULL);

    switch (stSigQual)
    {
        /* signal quality is OK - update with actual value */
        case COMCIL_QUAL_OK:
        {
            vWhlOut = vWhl;
            break;
        }

        /* signal quality is preliminary frozen - freeze value */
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
            vWhlOut = VEL_ZERO;
            break;
        }
    }

    return (vWhlOut);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * BrkECU_VehV_Err_inl

 * This function is common for both BRK3 and ESP03
 * BRK3:If one of the wheel speeds crosses the signal range (raw value > 0x7F7F) or if a sensor
 *      error isrecognized (raw value = 0x7FE6) then the DFC_VehVWhlSig is reported.If a low voltage
 *      error is recognized (raw value = 0x7FD5) then the DFC_VehVWhlLoVltg is reported.
 *
 * ESP03:If a sensor error is recognized (raw value =0xFFF)then the DFC_VehVWhlSig is reported.If a
         low voltage error is recognized (raw value = 0xFFD) then the DFC_VehVWhlLoVltg is reported.
 * \param
 * \arg   FIdDefTmp -  This FId will be inhibited by the preliminary frame errors of BRK3( or ESP03)
                       frame.
 * \arg   FIdDef    - This FId will be inhibited by the final frame errors of BRK3 (or ESP03) frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void BrkECU_VehV_Err_inl(DSM_FIdType FIdDefTmp)
{
    if ( DSM_GetDscPermission(FIdDefTmp) != FALSE )
    {
        /* Report the Signal error pattern to DSM */
        (void)DSM_DebRepCheck( DFC_VehVWhlSig
                             , ( SrvB_TstBitInMask(Com_stVWhl, COM_VEHVWHLSIG_MSK)) ?
                               DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                             , 0
                             , (uint32)DT);
        /* Report the Low voltage error pattern to DSM */
        (void)DSM_DebRepCheck( DFC_VehVWhlLoVltg
                             , ( SrvB_GetBit( Com_stVWhl, COM_STVEHV_LOWVLTG )) ?
                               DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                             , 0
                             , (uint32)DT);
    }
    else
    {
        /* Reset the debouncing of Signal error DFC */
        DSM_ResetDebounce( DFC_VehVWhlSig );
        /* Reset the debouncing of Low voltage error DFC */
        DSM_ResetDebounce( DFC_VehVWhlLoVltg );
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
