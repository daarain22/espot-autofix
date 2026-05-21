/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoExtCy327_Prv.h"

/*
*********************************************************************************************************************
* Code
*********************************************************************************************************************
*/

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/**
 ***************************************************************************************************
 * rba_IoExtCy327_KeepAliveErrorIni    Read if there is error during initialization of device.
 *
 * \param           *isAliveErr_pb     - pointer to boolean, to update the status of error.
 *                   idxDev_u32        - Chip index.
 *
 * \return          Std_ReturnType     - E_OK or E_NOT_OK.
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb)
{
    Std_ReturnType retval_uo = E_NOT_OK;
    boolean isAliveErr_b = FALSE;

    /*Check whether the configuration dataset has been updated*/
    if(NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst)
    {
        /* Check for valid Chip Number */
        if( idxDev_u32 < RBA_IOEXTCY327_NUM_CHIPS )
        {
            /* Check for NULL parameter */
            if ( NULL_PTR != isAliveErr_pb )
            {
                /* Check if there was a problem during initialzation */
                if(rba_IoExtCy327_stIniErr_ab[idxDev_u32] == TRUE)
                {
                    isAliveErr_b = TRUE;
                }

                *isAliveErr_pb = isAliveErr_b;
                retval_uo = E_OK;
            }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                 RBA_IOEXTCY327_INSTANCE_ID,
                                 RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR_INI,
                                 RBA_IOEXTCY327_E_PARAM_NULL );
            }
#endif

        }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                    RBA_IOEXTCY327_INSTANCE_ID,
                                    RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR_INI,
                                    RBA_IOEXTCY327_E_PARAM_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR_INI,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
    }
#endif

    return retval_uo;
}

/**
 ***************************************************************************************************
 * rba_IoExtCy327_KeepAliveError       Read if there is a com error during the drive phase.
 *
 * \param           *isAliveErr_pb     - pointer to boolean, to update the status of error.
 *                   idxDev_u32        - Chip index.
 *
 * \return          Std_ReturnType     - E_OK or E_NOT_OK.
 *
 * rba_nonreentrant
 *
 * This api is only called by IoExtLib and hence this does not require core locking.
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_KeepAliveError(uint32 idxDev_u32, boolean* isAliveErr_pb)
{

    Std_ReturnType retval_uo = E_NOT_OK;
    boolean isAliveErr_b = FALSE;

    /*check whether the configuration dataset has been updated*/
    if(NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst)
    {
        /* Check for valid Chip Number */
        if( idxDev_u32 < RBA_IOEXTCY327_NUM_CHIPS )
        {
            /* Check for NULL parameter */
            if ( NULL_PTR != isAliveErr_pb )
            {
                /* If there is error in device, report error and clear the error info */
                if(rba_IoExtCy327_KeepAliveDrvErr_ab[idxDev_u32] == TRUE )
                {
                    isAliveErr_b = TRUE;
                    rba_IoExtCy327_KeepAliveDrvErr_ab[idxDev_u32] = FALSE;
                }

                *isAliveErr_pb = isAliveErr_b;
                retval_uo = E_OK;
            }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                 RBA_IOEXTCY327_INSTANCE_ID,
                                 RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR,
                                 RBA_IOEXTCY327_E_PARAM_NULL );
            }
#endif

        }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                    RBA_IOEXTCY327_INSTANCE_ID,
                                    RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR,
                                    RBA_IOEXTCY327_E_PARAM_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_KEEPALIVE_ERR,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
    }
#endif

    return retval_uo;
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif/*** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/


