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
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/**
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/**
 **********************************************************************************************************************
 * local static variables
 **********************************************************************************************************************
 */

# define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_8
# include RBA_IOEXTCJ135_MEMMAP_H

static VAR(boolean, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_stCallRunInitFail_ab[RBA_IOEXTCJ135_MAX_NUM_DEV];

# define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_8
# include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * This function carries out the keep alive check at the end of initialization
 * it checks if there was an error during initialization and then triggers a reset if there was an error
 *
 * \param[in]    idxDev_u32     index of device [0..3]
 *              *isAliveErr_pb  boolean true or false for reset
 *
 * \return       Std_ReturnType E_OK if device exists else E_NOT_OK if the device does not exist
 *
 **********************************************************************************************************************
 */

FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    Std_ReturnType xRetVal_u8             = E_OK;
    boolean isAliveErr_b                  = FALSE;

    if(idxDev_u32 < ((uint32)Pb_pcst->numDev_cu8))
    {
        /* check for post build init failure */
        /* and check for Initialization error */
        if(rba_IoExtCj135_MskMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u32][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                          ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                         )
          )
        {
            /* set error */
            isAliveErr_b = TRUE;
        }
        else
        {
            /* reset the DET send marker for init fail condition */
            rba_IoExtCj135_stCallRunInitFail_ab[idxDev_u32] = FALSE;
        }
    }
    else
    {
        /* in case of post build init failure the alive error needs to be set here */
        if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_PBINITFAIL_E)
        {
            /* set error */
            isAliveErr_b = TRUE;
        }
        else /* illegal signal has been selected from caller function */
        {
            /* set return value to E_NOT_OK, unknown device has been selected */
            xRetVal_u8 = E_NOT_OK;

            RBA_IOEXTCJ135_DET_REPORTERROR(  RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_INI
                                            ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                            ,idxDev_u32
                                          )
        }
    }

    /* check pointer to result value */
    if( NULL_PTR == isAliveErr_pb )
    {
        /* set return value to E_NOT_OK invalid pointer value */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_INI
                                       ,RBA_IOEXTCJ135_E_PARAM_NULL
                                       ,idxDev_u32
                                      )
    }
    else
    {
        /* copy requested error state */
        (*isAliveErr_pb) = isAliveErr_b;
    }

    return (xRetVal_u8);
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * This function carries out the keep alive check during run-time
 * it checks if there is an error during run-time so that keep alive can generate a reset if there is an error
 *
 * \param[in]    idxDev_u32     index of device [0..3]
 *              *isAliveErr_pb  boolean true or false for reset
 *
 * \return       Std_ReturnType E_OK if device exists else E_NOT_OK if the device does not exist
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_KeepAliveErrorRun(uint32 idxDev_u32, boolean* isAliveErr_pb)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    Std_ReturnType xRetVal_u8             = E_OK;
    boolean isAliveErr_b                  = FALSE;

    if(idxDev_u32 < ((uint32)Pb_pcst->numDev_cu8))
    {
        /* check if the device was successfully initialized during normal Ini function */
        if(rba_IoExtCj135_MskNoMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u32][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                           ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                          )
          )
        {
            /* check for the CJ135 free register value. The free register is written during init function only
               Therefore the content of this register is supposed not to be zero.
               If a (undesired) CJ135 ASIC reset occurred the register is cleared.
               Then a Keep Alive reset is triggered to reset the system variables also */

            if(rba_IoExtCj135_Reg_KeepAlive_au16[idxDev_u32] == 0)
            {
                /* set error */
                isAliveErr_b = TRUE;
            }
        }
        else
        {
            /* protect against endless DET messages */
            if(FALSE == rba_IoExtCj135_stCallRunInitFail_ab[idxDev_u32])
            {
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_RUN
                                               ,RBA_IOEXTCJ135_E_INIT_FAILED
                                               ,idxDev_u32
                                              )
                /* set marker DET message has been send for this device */
                rba_IoExtCj135_stCallRunInitFail_ab[idxDev_u32] = TRUE;
            }
        }
    }
    else
    {
        /* in case of post build init failure the alive error needs to be set here */
        if(rba_IoExtCj135_SysState_en == RBA_IOEXTCJ135_SYS_PBINITFAIL_E)
        {
            /* protect against endless DET messages */
            if(FALSE == rba_IoExtCj135_stCallRunInitFail_ab[idxDev_u32])
            {
                /* set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_RUN
                                               ,RBA_IOEXTCJ135_E_INIT_FAILED
                                               ,0
                                              )
                /* set marker DET message has been send for this device */
                rba_IoExtCj135_stCallRunInitFail_ab[idxDev_u32] = TRUE;
            }
        }
        else
        {
            /* set return value to E_NOT_OK, unknown device has been selected */
            xRetVal_u8 = E_NOT_OK;
            /* set DET error and limit device index */
            RBA_IOEXTCJ135_DET_REPORTERROR(  RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_RUN
                                            ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                            ,idxDev_u32
                                          )
        }
    }

    /* check pointer to result value */
    if( NULL_PTR == isAliveErr_pb )
    {
        /* set return value to E_NOT_OK invalid pointer value */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_CALLBACK_KEEPALIVE_RUN
                                       ,RBA_IOEXTCJ135_E_PARAM_NULL
                                       ,idxDev_u32
                                      )
    }
    else
    {
        /* copy requested error state */
        (*isAliveErr_pb) = isAliveErr_b;
    }

    return (xRetVal_u8);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
