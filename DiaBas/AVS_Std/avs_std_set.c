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


__PRAGMA_USE__CODE__avs__HighSpeed__START

AVS_SetReturn_t Avs_Set (AVS_Id_t idAvs, AVS_BufMSB_t* buffer)
{
    /*
    ***********************************************************************************************
    * Local Variables
    ***********************************************************************************************
    */

    /* Status of the Function. Will be returned to the calling function */
    AVS_SetReturn_t stSetValue_ASW;

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */


    /* Check if the pointer passed is valid */
    if ( buffer != NULL )
    {
        /* Check if the given Adjustement Value ID is Supported */
        if (( idAvs > AVS_DEFAULT ) && ( idAvs < AVS_MAX_VAL ))
        {
            /* Check if the AVS element has a mirror in RAM */
            if  (( Avs_AdjValCfgTab_cs[idAvs].AdjVal_pu8 != NULL ) || (FALSE != (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[idAvs].stCfgAdjVal_b8)))
            {
                /* Call the direct access function */
                stSetValue_ASW = Avs_SetValueDirect(idAvs, buffer);
            }
            else
            {
                /* The EEP block for the AVS element is not managed by AVS */
                stSetValue_ASW = AVS_SET_IMPL_ERR;

                /* Report no storage in RAM error to Det */
                (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(idAvs), AVS_SET, NO_RAM_STORG_ERR);
            }
        }
        else
        {
            /* The Avs element ID passed does not exist in the project */
            stSetValue_ASW = AVS_SET_IMPL_ERR;

            /* Report invalid id error to Det */
            (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(idAvs), AVS_SET, INVLD_ID_ERR);
        }
    }
    else
    {
        /*The pointer passed is Not Valid */
        stSetValue_ASW = AVS_SET_IMPL_ERR;

        /* Report null pointer error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(idAvs), AVS_SET, BUF_NULLPTR_ERR);
    }

    /* Return the Status */
    return( stSetValue_ASW );
}

__PRAGMA_USE__CODE__avs__HighSpeed__END

