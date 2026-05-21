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
 * Avs_Get - Read current value of AdjVal
 * This function has to be called from ASW.
 *
 * With this function the user can read the current RAM value of the AdjVal.
 * This function has to be called from ASW to read the Adjsutment Value.
 *
 * \param        AVS_Id_t     id             - Adjustment value which should be read
 * \param        AVS_BufMSB_t*   buffer      - Pointer to result buffer
 * \retval       AVS_GET_ASW_I_SUCCEEDED_E   - The value of the AVS element is successfully read
 * \retval       AVS_GET_ASW_E_INUSE_E       - The AVS element is being read/written by another
 *                                             function
 * \retval       AVS_GET_ASW_E_FAILED_E      - The read from the eep mirror failed
 * \retval       AVS_GET_ASW_E_INVALID_ID_E  - The AVS ID passed is invalid
 * \retval       AVS_GET_ASW_E_NULLPTR_E     - Given pointer is a null pointer
 *                                           - Or the AVS element passed does not have a mirror
 *                                           - in EEP RAM
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__avs__HighSpeed__START


AVS_GetReturn_t Avs_Get (AVS_Id_t id, AVS_BufMSB_t* buffer)
{
    /*
    ***********************************************************************************************
    * Local Variables
    ***********************************************************************************************
    */


    /* Status of the Function. Will be returned to the calling funciton */
     AVS_GetReturn_t stGetValue;
    /* Number of bytes read by AVS */

    /*
    ************************************************************************************************
    * SourceCode
    ************************************************************************************************
    */

    /* Check if the pointer passed is NULL */
    if ( buffer != NULL )
    {
        /* Check whether the Adjustment Value ID passed is valid */
        if (( id > AVS_DEFAULT ) && ( id < AVS_MAX_VAL ))
        {
            /* Check if AVS element has a mirror in RAM */
            if  (( Avs_AdjValCfgTab_cs[id].AdjVal_pu8 != NULL ) || (FALSE != (AVS_NONVOLATILE_BIT0 & Avs_AdjValCfgTab_cs[id].stCfgAdjVal_b8)))
            {
                /* Call the direct Access Function */
                stGetValue = Avs_GetValueDirect(id, buffer);
            }
            else
            {
                /* The EEP block for the AVS element is not managed by AVS */
                stGetValue = AVS_GET_IMPL_ERR;

                /* Report no storage in RAM error to Det */
                (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_GET, NO_RAM_STORG_ERR);
            }
        }
        else
        {
            /* The Avs element ID passed does not exist in the project */
            stGetValue = AVS_GET_IMPL_ERR;

            /* Report invalid id error to Det */
            (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_GET, INVLD_ID_ERR);

        }
    }
    else
    {
        /* The pointer passed is Not Valid */
        stGetValue = AVS_GET_IMPL_ERR;

        /* Report null pointer error to Det */
        (void)Det_ReportError (AVS_MODULE_ID, Avs_GetDetInstanceId(id), AVS_GET, BUF_NULLPTR_ERR);
    }
    /* Return the Status */
    return( stGetValue );
}

__PRAGMA_USE__CODE__avs__HighSpeed__END

