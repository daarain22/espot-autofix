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
#include "gwecu_trcksys_inf.h"
#include "gwecu_trcksys_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * GWECU_TrckSys_Proc_Ini.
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

void GWECU_TrckSys_Proc_Ini(void)
{
    /* Initialise the Signal qualities to init (1) value */
    ComCIL_InitSignalQuality(DSQ_TrckSysLimReq);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * GWECU_StrtStop_Proc
 *Gateway process implementation for messages pertaining TrckSys information from Trackin System ECU
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 *  ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void GWECU_TrckSys_Proc(void)
{
   
    /*===========================================================================================*/
    /* --- Function for STS_01 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/
    /* Check if STS_01 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_STS01_BP) != FALSE)
    {
        /* Update the ASW message TrckSys_bLimReq and the assosiated Sig Quality */
        GWECU_TrckSys_LimReq_inl();            

    }
    else
    {
        /* all DSQ on COMCIL_QUAL_INIT based on initialisation */
    }
          
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END



/**
 ***************************************************************************************************
 * GWECU_TrckSys_LimReq_inl_
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_TrckSysLimReq based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 ***************************************************************************************************
 */

static inline void GWECU_TrckSys_LimReq_inl(void)
{
    uint8 stSigQual;

        /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value of STS_01 frame*/
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_STS01_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComSTS01DefTmp,
                                            &FId_ComSTS01Def,
                                            &DSQ_TrckSysLimReq,
                                            FALSE,
                                            NULL);
       

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Tracking system signals  */
            TrckSys_bLimReq = (Com_stSTSLimReq != 0);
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
            /* defect value/error value */
            TrckSys_bLimReq = 0;
            break;
        }
    }
}


