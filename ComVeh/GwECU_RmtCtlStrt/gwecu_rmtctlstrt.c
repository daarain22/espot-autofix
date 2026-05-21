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
#include "gwecu_rmtctlstrt_inf.h"
#include "gwecu_rmtctlstrt_priv.h"

/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * GWECU_RmtCtlStrt_Proc_ini.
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

void GWECU_RmtCtlStrt_Proc_Ini(void)
{
    /* Initialisation for the ASW messages */
    /* RCS_bStrtReq    = FALSE;    */
    initValueRAM(0 , &RCS_stKeyCod1);
    initValueRAM(0 , &RCS_stKeyCod2);
    initValueRAM(0 , &RCS_stKeyCodMsk);

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_RCSStrtReq);
    ComCIL_InitSignalQuality(DSQ_RCSKeyCod);

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * GWECU_RmtCtlStrt_Proc
 * Gateway process implementation for handling routed timeout bits from Gateway ECU
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetDscPermission, SrvB_GetBit, DSM_ResetDebounce, DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_RmtCtlStrt_Proc(void)
{
    /* Check if GW1 frame is received */
    if(ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW1_BP) != FALSE)
    {
        GWECU_RmtCtlStrt_StrtReq_inl();
    }

    /* Check if RCS1 frame is received */
    if(ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_RCS1_BP) != FALSE)
    {
        GWECU_RmtCtlStrt_KeyCod_inl();
    }

}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_RmtCtlStrt_StrtReq_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_RCSStrtReq based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_RmtCtlStrt_StrtReq_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of GW1 frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_GW1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComGW1DefTmp,
                                        &FId_ComGW1Def,
                                        &DSQ_RCSStrtReq,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Remote start information for ASW */
            RCS_bStrtReq = (Com_stRCSStrtReq !=0 );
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
            /* set default/error value */
            RCS_bStrtReq = 0;
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * GWECU_RmtCtlStrt_KeyCod_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_RCSKeyCod based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual2, DSM_GetDscPermission, SrvB_GetBit
 ***************************************************************************************************
 */

static inline void GWECU_RmtCtlStrt_KeyCod_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of RCS1 frame*/
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_RCS1_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComRCS1DefTmp,
                                        &FId_ComRCS1Def,
                                        &DSQ_RCSKeyCod,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Remote start information for ASW */
            RCS_stKeyCod1 = Com_stRCSKeyCod1;
            RCS_stKeyCod2 = Com_stRCSKeyCod2;
            RCS_stKeyCodMsk = Com_stRCSKeyCodMsk;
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
            /* set default/error value */
            RCS_stKeyCod1 = 0;
            RCS_stKeyCod2 = 0;
            RCS_stKeyCodMsk = 0;
            break;
        }
    }
}

