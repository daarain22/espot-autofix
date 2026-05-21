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
#include "eemecu_strtstop_inf.h"
#include "eemecu_strtstop_priv.h"


/**
 ***************************************************************************************************
 * EEMECU_StrtStop_Proc_Ini.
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

void EEMECU_StrtStop_Proc_Ini(void)
{
    /* initialize messages */
    initValueRAM(0, &EEM_stStrtStopBSG);
    initValueRAM(0, &EEM_stStrtStop);

    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_EEMStrtStopBSG);
    ComCIL_InitSignalQuality(DSQ_EEMStrtStop);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/**
 ***************************************************************************************************
 * EEMECU_StrtStop_Proc
 *
 * Provides EEM start/stop information.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EEMECU_StrtStop_Proc(void)
{

       /* --- BEM1 signal handling ----------------------------------------------------------------- */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM1_BP) )
    {
                /* get Status of Energy Management Start Stop BEM */
        EEMECU_StrtStop_StrtStopBEM_inl(COM_RXFRM_BEM1_BP);
    }

    /* --- GW2 signal handling ----------------------------------------------------------------- */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_GW2_BP) )
    {
        /* get Status of Energy Management Start Stop BSG */
        EEMECU_StrtStop_StrtStopBSG_inl();
        /* get Status of Energy Management Start Stop BEM */
        EEMECU_StrtStop_StrtStopBEM_inl(COM_RXFRM_GW2_BP);
    }

    /* --- BEM01 signal handling --------------------------------------------------------------- */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM01_BP) )
    {
        /* get Status of Energy Management Start Stop BEM */
        EEMECU_StrtStop_StrtStopBEM_inl(COM_RXFRM_BEM01_BP);
    }
	/* --- BEM05 signal handling --------------------------------------------------------------- */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_BEM05_BP) )
    {
        /* get Status of Energy Management Start Stop BEM */
        EEMECU_StrtStop_StrtStopBEM_inl(COM_RXFRM_BEM05_BP);
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


 /*
 ***************************************************************************************************
 * EEMECU_StrtStop_StrtStopBSG_inl.
 *
 * Report status of Energy Management Start Stop Information.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

static inline void EEMECU_StrtStop_StrtStopBSG_inl()
{
    uint8 stSigQual;

    if (Com_swtBDMPrs_C != 0)
    {
        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_SetSignalQual2((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                       DSM_GetDscPermission(FId_ComGW2DefTmp) &&
                                       DSM_GetDscPermission(FId_ComBSG4DefTmp),
                                       DSM_GetDscPermission(FId_ComGW2Def) &&
                                       DSM_GetDscPermission(FId_ComBSG4Def),
                                       &DSQ_EEMStrtStopBSG,
                                       FALSE,
                                       NULL);

        /* Set messages for ASW depending on signal quality */
        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case DSM_SIGNAL_OK:
            {
                /* Update ASW message from COM message */
                EEM_stStrtStopBSG = Com_stBSGStrtStop ;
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
                /* set error value */
                EEM_stStrtStopBSG = 0;
                break;
            }
        }        
    }
    else
    {
        PARAM_UNUSED(stSigQual);

        /* set error value */
        EEM_stStrtStopBSG = 0;        
    }
}


 /*
 ***************************************************************************************************
 * EEMECU_StrtStop_StrtStopBEM_inl.
 *
 * Report status of Energy Management Start Stop Information.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */

static inline void EEMECU_StrtStop_StrtStopBEM_inl(uint8 FrmBitIdx)
{
    uint8 stSigQual;
    uint8 stEEMStrtStop;

    if (FrmBitIdx == COM_RXFRM_BEM1_BP)
    {
      /* set signal quality according to CAN/signal errors */
            stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BEM1_BP,
                                                BusDiag_bTDiagStrt,
                                                &FId_ComBEM1DefTmp,
                                                &FId_ComBEM1Def,
                                                &DSQ_EEMStrtStop,
                                                FALSE,
                                                NULL);

            stEEMStrtStop = Com_stEEMStrtStop; 
    }
        
    /* Start/Stop info from GW2 */
    else if (FrmBitIdx == COM_RXFRM_GW2_BP)
    {
        if (Com_swtBDMPrs_C == 0)
        {
            /* set signal quality according to CAN/signal errors */
            stSigQual = ComCIL_RepSignalQualityEx(COM_RXFRM_GW2_BP,
                                                  BusDiag_bTDiagStrt,
                                                  ((DSM_GetDscPermission(FId_ComGW2DefTmp)!= FALSE) &&
                                                  (DSM_GetDscPermission(FId_ComBSG4DefTmp)!= FALSE)),
                                                  ((DSM_GetDscPermission(FId_ComGW2Def)!= FALSE) &&
                                                  (DSM_GetDscPermission(FId_ComBSG4Def)!= FALSE)),
                                                  &DSQ_EEMStrtStop,
                                                  FALSE,
                                                  NULL);

            stEEMStrtStop = Com_stBSGStrtStop;             
        }
        else
        {
            /* set signal quality according to CAN/signal errors */
            stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_GW2_BP,
                                                BusDiag_bTDiagStrt,
                                                &FId_ComGW2DefTmp,
                                                &FId_ComGW2Def,
                                                &DSQ_EEMStrtStop,
                                                FALSE,
                                                NULL);

            stEEMStrtStop = Com_stBEMStrtStop;            
        }
    }
    /* Start/Stop info from BEM01 */
    else if (FrmBitIdx == COM_RXFRM_BEM01_BP)
    {

        /* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BEM01_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComBEM01DefTmp,
                                            &FId_ComBEM01Def,
                                            &DSQ_EEMStrtStop,
                                            FALSE,
                                            NULL);

        stEEMStrtStop = Com_stEEMStrtStop;
    }
	else
	{
		/* set signal quality according to CAN/signal errors */
        stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_BEM05_BP,
                                            BusDiag_bTDiagStrt,
                                            &FId_ComBEM05DefTmp,
                                            &FId_ComBEM05Def,
                                            &DSQ_EEMStrtStop,
                                            FALSE,
                                            NULL);

        stEEMStrtStop = Com_stEEMStrtStop;	   
	}

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Update ASW message from COM message */
            EEM_stStrtStop = stEEMStrtStop;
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
            /* set error value */
            EEM_stStrtStop = 0;
            break;
        }
    }
}
