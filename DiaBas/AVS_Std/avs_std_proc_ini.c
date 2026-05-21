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
#include "avs_inf.h"
#include "avs_priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Avs_Proc_Ini - Initializes the EEPRAM after replace values have been set
 *
 * This function reads out the current status of the blocks AvsPostDrive and AvsNoPostDrive
 * in EEPRAM using the function Eep_ReadBlockStatus.
 *
 * If replace values have been used for initialization, the function Avs_Proc_Ini loops through
 * the configured adjustment values and checks, if the adjustment value is located in one of the
 * blocks mentioned above and if for the actual adjustment value a callback function has been
 * configured and calls it.
 *
 * \param   void
 * \return  void
 * \retval  none
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__avs__LowSpeed__START

void Avs_Proc_Ini(void)
{
    /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */

#ifdef AVS_INI_PROC_REQUIRED
#if AVS_INI_PROC_REQUIRED == TRUE
#ifdef EEP_AVSPOSTDRIVE
    uint16 stBlockPd_u16;           /* Status of EEP-Block AVS_POSTDRIVE                          */
#endif




    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */


#ifdef EEP_AVSPOSTDRIVE
    {
        AVS_Id_t   idAvs;

        /* Read out the status of block AvsPostDrive                                                  */
        stBlockPd_u16   = Eep_ReadBlockStatus(EEP_AVSPOSTDRIVE);


        /* Check, if return values have been used for initialisation of EEP_AVSPOSTDRIVE              */
        if (0 < (stBlockPd_u16 & EEP_STAT_INI_REPLVAL_MSK))
        {
            for (idAvs = AVS_DEFAULT + (AVS_Id_t)1; idAvs < AVS_MAX_VAL; idAvs++)
            {
                /* check, if AdjVal is located in block AvsPostDrive                                  */
                /* and if a callback function has been configured for the adjustment value            */
                if (FALSE !=(AVS_SAVEINPOSTDRIVE_BIT1 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
                {
                    if(NULL != Avs_AdjValCfgTab_cs[idAvs].ModIniFuncNew_pfn)
                    {
                        Avs_AdjValCfgTab_cs[idAvs].ModIniFuncNew_pfn();
                    }
                }
            }
        }
    }
#endif

#ifdef EEP_AVSNOPOSTDRIVE
    {
        AVS_Id_t   idAvs;
        static uint8  Eep_OrdStat = 0;

        /* MISRA RULE 86 VIOLATION:Return value not required*/
        Eep_Read(EEP_AVSNOPOSTDRIVE, (void*) &EEP_DA_AVSNOPOSTDRIVE, (uint8*) &Eep_OrdStat);

        /* Check, if return values have been used for initialisation of EEP_AVSNOPOSTDRIVE            */
        if (Eep_OrdStat != EEP_ORDSTAT_I_SUCCEEDED)
        {
            for (idAvs = AVS_DEFAULT + (AVS_Id_t)1; idAvs < AVS_MAX_VAL; idAvs++)
            {
                /* check, if AdjVal is located in block AvsNoPostDrive                                */
                /* and if a callback function has been configured for the adjustment value            */
                if (
                    (FALSE == (AVS_SAVEINPOSTDRIVE_BIT1 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
                 && (FALSE != (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8))
                    )
                {
                    if(NULL != Avs_AdjValCfgTab_cs[idAvs].ModIniFuncNew_pfn)
                    {
                        Avs_AdjValCfgTab_cs[idAvs].ModIniFuncNew_pfn();
                    }
                }
            }
        }
    }
#endif
#endif
#endif
}

__PRAGMA_USE__CODE__avs__LowSpeed__END
