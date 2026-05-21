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


/**
 ***************************************************************************************************
 *  Avs_GetStatus - checks whether AVS channel is supported for a particular ID
 *
 *   The function checks whether AVS channel is supported for a particular AVS element
 *   by calling a module getstatus function.
 *
 * \param          AVS_Id_t   idAvs               - Adjustment value which has to be checked for AVS
 *                                                - channel availability
 * \retval         uint   AVS_GETS_I_SUPP_E       - AVS channel is supported
 * \retval         uint   AVS_GETS_E_NOTSUPP_E    - AVS channel is not supported
 * \retval         uint   AVS_GETS_E_NOCALLBACK_E - AVS channel is not supported from configuration
 * \retval         uint   AVS_GETS_E_OUTOFRANGE_E - AVS element ID is out of range
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__avs__LowSpeed__START
uint Avs_GetStatus(AVS_Id_t idAvs)
{
   /*
    ************************************************************************************************
    * Local - Variables
    ************************************************************************************************
    */



    uint    stGetStatus_ui; /* Status of the getStatus function. Will be returned to the calling  function */


   /* Check whether the given index for the AdjVal is supported                              */
        if ( (idAvs > AVS_DEFAULT) && (idAvs < AVS_MAX_VAL) )
        {
            /* AdjVal is supported                                                           */
            if (NULL != Avs_AdjValCfgTab_cs[idAvs].ModGetStatFunc_pfn)
            {
                /* Call the Module_GetStatus function                                        */
                stGetStatus_ui=Avs_AdjValCfgTab_cs[idAvs].ModGetStatFunc_pfn();


            }

            /*  if ModGetStatFunc_pfn is not defined i.e it is NULL                          */
            else
            {
                 stGetStatus_ui = AVS_GETS_E_NOCALLBACK_E;
            }

        }

        /* Adjval with given index not supported */
        else
        {
            stGetStatus_ui =  AVS_GETS_E_OUTOFRANGE_E;
        }
     return(stGetStatus_ui);
}

__PRAGMA_USE__CODE__avs__LowSpeed__END
