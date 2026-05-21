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
#include "gwecu_vehda_inf.h"
/* private module interface */
#include "gwecu_vehda_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * GWECU_VehDa_Proc_ini.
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

void GWECU_VehDa_Proc_Ini(void)
{

    /* Initialize the messages */
    initValueRAM( FALSE,        &VehDa_bPrs );
    initValueRAM( FALSE,        &VehDa_stStrgWhlPos );
    /* Initialise the Signal qualities to init (1) value */
    DSM_RepSignalQuality(DSQ_VehDaStrgWhlPos, COMCIL_QUAL_INIT);

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_VehDa_Proc
 * Gateway process implementation for messages pertaining VehDa information from Gateway ECU
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso DSM_GetDscPermission, SrvB_GetBit, DSM_ResetDebounce, DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void GWECU_VehDa_Proc(void)
{
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    /*===========================================================================================*/
    /* --- Functions for SYS1 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/
    /* Check if SYS1 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_SYS1_BP) != FALSE)
    {
        /* Update the ASW message VehDa_bPrs */
        GWECU_VehDa_VehDatVld_inl();

        /* Update the ASW message VehDa_stStrgWhlPos and the assosiated Sig Quality */
        GWECU_VehDa_StrgWhlPos_inl();
    }
    else
    {
        ;/* All DSQ on DSM_QUAL_DEFAULT based on initialisation */
    }

#endif
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * GWECU_VehDa_VehDatVld_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_GetBit
 ***************************************************************************************************
 */
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
static inline void GWECU_VehDa_VehDatVld_inl(void)
{
    /*Vehicle Data Valitidy information to asw */
    VehDa_bPrs = (Com_stVehDatVld != FALSE) ;
}
#endif

/**
 ***************************************************************************************************
 * GWECU_VehDa_StrgWhlPos_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_VehDaStrgWhlPos based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual, SrvB_GetBit
 ***************************************************************************************************
 */
#if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
static inline void GWECU_VehDa_StrgWhlPos_inl()
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of SYS1 frame*/
    stSigQual = ComCIL_SetSignalQual2((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                      (DSM_GetDscPermission(FId_ComSYS1DefTmp)!= FALSE),
                                      (DSM_GetDscPermission(FId_ComSYS1Def)!= FALSE) &&
                                      (Com_stVehDatVld != FALSE),
                                      &DSQ_VehDaStrgWhlPos,
                                      FALSE,
                                      NULL);


    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case DSM_SIGNAL_OK:
        {
            /* Hood status information for ASW */
            VehDa_stStrgWhlPos = (Com_stStrgWhlPos != FALSE) ;
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case DSM_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case DSM_QUAL_DEFAULT:
        default:
        {
            /* set init value */
            VehDa_stStrgWhlPos = 0;
            break;
        }
    }
}
#endif
