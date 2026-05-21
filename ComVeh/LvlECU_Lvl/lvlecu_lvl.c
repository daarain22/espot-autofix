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
#include "lvlecu_lvl_inf.h"
#include "lvlecu_lvl_priv.h"

/**
 ***************************************************************************************************
 * LvlECU_Lvl_Proc_Ini.
 *
 * Initialisation of LvlECU messages which are sent in 20msec scheduler.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso 
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START
void LvlECU_Lvl_Proc_Ini(void)
{
    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_LvlSt);
#if (LVL_SY >0)

    #if (CANVER_SY == CANVER_MLB)
    SrvB_SetBit(Lvl_st, 1); /* Initialize the variable Lvl_st.1 = 1 */
    #endif 

#else 
    Lvl_st = 0; /* default value */
#endif
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * LvlECU_Lvl_Proc
 *
 * This is a 20msec process, which updates the ASW messages with the messages
 *                        received from NIVEAU ECU based on the signal qualities and 
 *                        activation/deactivation of frames *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

#if (LVL_SY > 0)
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
void LvlECU_Lvl_Proc(void)
{
    /* check if LVL1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_LVL1_BP))
    {
        LvlECU_Lvl_LvlSt(FId_ComLVL1DefTmp, FId_ComLVL1Def, COM_RXFRM_LVL1_BP);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

    /* check if LVL02 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_LVL02_BP))
    {
        LvlECU_Lvl_LvlSt(FId_ComLVL02DefTmp, FId_ComLVL02Def, COM_RXFRM_LVL02_BP);
        /* Set the signal Lvl_st.1 to 1 for MLB */
        SrvB_SetBit(Lvl_st, 1);
    }   
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 * LvlECU_Lvl_LvlSt
 *
 * This function reports the state of vehicle velocity limitation
 *          Lvl_st.0 = 0 : Vehicle Velocity limitation not active 
 *          Lvl_st.0 = 1 : Vehicle Velocity limitation active 
 *          Lvl_st.1 = 0 : Vehicle velocity limitation not available in Vehicle.
 *          Lvl_st.1 = 1 : Vehicle velocity limitation available in Vehicle.
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

#if (LVL_SY > 0)
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
void LvlECU_Lvl_LvlSt(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    /* status of DSQ */
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of LVL1/LVL02 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_LvlSt,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch (stSigQual)
    {
        /* In case of OK */
        case COMCIL_QUAL_OK:
        {
            /* Set vehicle velocity limitation request */
            Lvl_st = Com_stLvl ;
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
            Lvl_st = 0;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
#endif

