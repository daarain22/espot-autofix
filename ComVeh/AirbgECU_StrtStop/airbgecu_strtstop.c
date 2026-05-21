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
#include "airbgecu_strtstop_inf.h"
#include "airbgecu_strtstop_priv.h"

/*
 **************************************************************************************************
 * Variables                                    -
 **************************************************************************************************
 */
/**
 **************************************************************************************************
 * AirbgECU_StrtStop_Proc_Ini.
 *
 * Initialization process for AirbgECU_StrtStop function. 
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso  DSM_RepSignalQuality
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START
void AirbgECU_StrtStop_Proc_Ini(void)
{
    /* initialize Driver seat belt lock status message */
    initValueRAM(0,  &Airbg_stSeatBeltLckDrv);

    /* Initialise the Signal qualities */
    ComCIL_InitSignalQuality(DSQ_AirbgSeatBeltLckDrv);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * AirbgECU_StrtStop_Proc
 *
 * This is a 20msec process, which updates the ASW messages with the messages received from 
 * AirbgECU based on the signal qualities and activation-deactivation of frames.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_GetFrmEna
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
void AirbgECU_StrtStop_Proc(void)
{
    /* Check if Airbg_1 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AIRBG1_BP)) != FALSE )
    {
        /* Update the ASW msgs with Airbg_1 frame COM msgs based on the signal quality 
        DSQ_AirbgSeatBeltLckDrv */
        AirbgECU_StrtStop_SeatBeltLckDrv(FId_ComAIRBG1DefTmp, FId_ComAIRBG1Def, COM_RXFRM_AIRBG1_BP);
    }
    else
    {
        /* Do Nothing */
    }
    /* Check if Airbg_02 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_AIRBG02_BP)) != FALSE )
    {
        /* Update the ASW msgs with Airbg_02 frame COM msgs based on the signal quality 
        DSQ_AirbgSeatBeltLckDrv */
        AirbgECU_StrtStop_SeatBeltLckDrv(FId_ComAIRBG02DefTmp, FId_ComAIRBG02Def, COM_RXFRM_AIRBG02_BP);
    }
    else
    {
        /* Do Nothing */
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * AirbgECU_StrtStop_SeatBeltLckDrv
 *
 * This function is used to update the ASW messages with COM messages of Airbg_1(V4)/Airbg_02(V6)
 * frame based on the signal quality DSQ_st.DSQ_AirbgSeatBeltLckDrv.
 *
 * Signal quality for Airbg_stSeatBeltLckDrv --> Driver seat belt lock status message
 * The signal quality DSQ_st.DSQ_AirbgSeatBeltLckDrv is set under the following 
 * conditions to DSM_QUAL_DEFAULT:
 * · The frame Airbg_1 is not activated for reception (Com_stFrmRxEna[4].0 = 0)-->V4 or
 * . The frame Airbg_02 is not activated for reception (Com_stFrmRxEna[10].4 = 0) -->V6 or
 * · A final CAN frame error for the Frame Airbg_1(V4)/Airbg_02(V6) is present (DINH_stFId.FId_ComAIRBG1Def.5= 0)
 *
 * When the Signal quality is preliminary frozen then freeze the values for the message
 * Airbg_stSeatBeltLckDrv 
 * 
 * Airbg_1-->V4:
 * When the Signal quality is DSM_QUAL_OK :Airbg_stSeatBeltLckDrv is updated by COM message.
 * Airbg_02-->V6:
 * When the Signal quality is DSM_QUAL_OK :Airbg_stSeatBeltLckDrv is updated by COM message.
 *
 * \param   FId_ComAIRBG1DefTmp/FId_ComAIRBG02DefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of Airbg_1(V4)/Airbg_02(V6) frame.
 * \param   FId_ComAIRBG1Def/FId_ComAIRBG02Def
 * \arg     This FId will be inhibited by the final frame errors of Airbg_1(V4)/Airbg_02(V6) frame.
 * \arg     frame active status, Airbg_1(V4)/Airbg_02(V6).
 * \param   DSM_FIdType
 * \arg     FIdDefTmp
 * \param   DSM_FIdType
 * \arg     FIdDef
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
static void AirbgECU_StrtStop_SeatBeltLckDrv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;
    /* Check if there is any error (TO, DLC, CNT, CS) for Airbg_1(V4)/Airbg_02(V6) frames */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_AirbgSeatBeltLckDrv,
                                        FALSE,
                                        NULL);
    /* Set ASW messages depending on the signal quality DSQ_AirbgSeatBeltLckDrv */
    switch(stSigQual)
    {
        /* If the Signal quality is OK then update the ASW messages with COM messages */
        case COMCIL_QUAL_OK:
        {
               /* Update Driver seat belt lock status */
               Airbg_stSeatBeltLckDrv = Com_stSeatBeltLckDrv;
               break;
        }
        /* If the Signal quality is preliminary frozen then freeze the values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* ASW messages are freezed */
            break;
        }
        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
              Airbg_stSeatBeltLckDrv = 0; 
              break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
