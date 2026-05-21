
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
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtLib.h"

#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE

#include "rba_Reset.h"
#if (!defined(RBA_RESET_AR_RELEASE_MAJOR_VERSION) || (RBA_RESET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_RESET_AR_RELEASE_MINOR_VERSION) || (RBA_RESET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "NvM.h"
#if (!defined(NVM_AR_RELEASE_MAJOR_VERSION) || (NVM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NVM_AR_RELEASE_MINOR_VERSION) || (NVM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Dem.h"
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtLib_Cfg_SchM.h"
#include "rba_IoExtLib_Prv.h"


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/

#define  RBA_IOEXTLIB_START_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H
VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveDrvErrPerm_u32;
VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveIniErrPerm_u32;
#define  RBA_IOEXTLIB_STOP_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_SEC_VAR_8BIT
#include RBA_IOEXTLIB_MEMMAP_H
VAR(uint8, RBA_IOEXTLIB_VAR) rba_IoExtLib_NvmWriteCounter_u8;
#define  RBA_IOEXTLIB_STOP_SEC_VAR_8BIT
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
VAR(rba_IoExtLib_KeepAliveState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_State_en;
VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmReadStateIni_en;
VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmReadStateDrv_en;
VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmWriteStateIni_en;
VAR(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAlive_NvmWriteStateDrv_en;
VAR(rba_IoExtLib_KeepAliveStatus_tst, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAliveDrvStatus_st;
VAR(rba_IoExtLib_KeepAliveStatus_tst, RBA_IOEXTLIB_VAR) rba_IoExtLibKeepAliveIniStatus_st;
#define  RBA_IOEXTLIB_STOP_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

/* protected memory section, save over software reset */
#define  RBA_IOEXTLIB_START_POWER_ON_INIT_32BIT
#include RBA_IOEXTLIB_MEMMAP_H
VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveDrvErrCyc_u32 = 0;
VAR(uint32, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveIniErrCyc_u32 = 0;
#define  RBA_IOEXTLIB_STOP_POWER_ON_INIT_32BIT
#include RBA_IOEXTLIB_MEMMAP_H


/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/

#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_KeepAlive_Proc
 * Called periodically, detect a reset at a external device.
 * If a reset is detected, do a system reset.
 *
 *
 * \return  void
 *
 ***************************************************************************************************
 */
FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_KeepAlive_Proc( void )
{

#if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON

    if( (rba_IoExtLib_KeepAliveIni_Pb_pcst == NULL_PTR) || (rba_IoExtLib_KeepAliveDrv_Pb_pcst == NULL_PTR) )
    {
 #if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
         (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                               RBA_IOEXTLIB_INSTANCE_ID,
                               RBA_IOEXTLIB_SERVICE_ID_KEEPALIVE_PROC,
                               RBA_IOEXTLIB_E_PBNULLPTR);
 #endif
    }
    else
    {

        switch (rba_IoExtLibKeepAlive_State_en)
        {

            case RBA_IOEXTLIB_KEEPALIVE_READVALUE_E:
            {
                rba_IoExtLib_KeepAliveNvmState_ten readStateIni_en = rba_IoExtLib_Prv_KeepAlive_ReadNvmValue(
                        &rba_IoExtLibKeepAlive_NvmReadStateIni_en,
                        NvMConf_NvMBlockDescriptor_rba_IoExtLib_IniBlk,
                        &rba_IoExtLib_KeepAliveIniErrPerm_u32);

                rba_IoExtLib_KeepAliveNvmState_ten readStateDrv_en = rba_IoExtLib_Prv_KeepAlive_ReadNvmValue(
                        &rba_IoExtLibKeepAlive_NvmReadStateDrv_en,
                        NvMConf_NvMBlockDescriptor_rba_IoExtLib_DrvBlk,
                        &rba_IoExtLib_KeepAliveDrvErrPerm_u32);


                if( (readStateIni_en == RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E )  &&
                        ( readStateDrv_en == RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E )
                )
                {
                    rba_IoExtLibKeepAlive_State_en = RBA_IOEXTLIB_KEEPALIVE_INIT_E;
                }
                break;
            }


            /*
             ***************************************************************************************************
             * KeepAlive Init
             ***************************************************************************************************
             */

            case RBA_IOEXTLIB_KEEPALIVE_INIT_E:
            {

                /* check if a device reports an error */
                if( rba_IoExtLib_Prv_KeepAlive_CheckDevices(RBA_IOEXTLIB_KEEPALIVE_INI_E) != FALSE)
                {
                    /* Error detected write ini*/
                    rba_IoExtLibKeepAlive_State_en = RBA_IOEXTLIB_KEEPALIVE_WRITEINI_E;

                    /* set states for write process */
                    rba_IoExtLibKeepAlive_NvmWriteStateIni_en = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;
                    rba_IoExtLib_NvmWriteCounter_u8 = 0;

                    /* no break to directly process the next NvM write state */
                }
                else
                {
                    /* Next state KeepAlive drive */
                    rba_IoExtLibKeepAlive_State_en = RBA_IOEXTLIB_KEEPALIVE_DRIVE_E;
                    break;
                }

            }
            /* MR12 RULE 16.3 VIOLATION: Okay here missing break to directly process the next NvM write state */
            case RBA_IOEXTLIB_KEEPALIVE_WRITEINI_E:
                        {
                            rba_IoExtLib_KeepAliveNvmState_ten NvmWriteState_en;

                            NvmWriteState_en = rba_IoExtLib_Prv_KeepAlive_WriteNvmValue(
                                    &rba_IoExtLibKeepAlive_NvmWriteStateIni_en,
                                    NvMConf_NvMBlockDescriptor_rba_IoExtLib_IniBlk,
                                    &rba_IoExtLib_KeepAliveIniErrPerm_u32);

                            if ( ( (NvmWriteState_en == RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E) &&
                            (rba_IoExtLibKeepAliveIniStatus_st.flgNewDemFailure_b != FALSE) ) ||
                            (rba_IoExtLib_NvmWriteCounter_u8 > 4) )
                            {
                                /* set to reset state if reset is configured */
  #if RBA_IOEXTLIB_KEEPALIVE_GENERATE_RESET == STD_ON
                                /* perform reset */
                                rba_IoExtLib_KeepAlive_Prv_PerformReset(RBA_IOEXTLIB_KEEPALIVE_INI_E);
  #else
                                /* next state KeepAlive drive */
                                rba_IoExtLibKeepAlive_State_en = RBA_IOEXTLIB_KEEPALIVE_DRIVE_E;
  #endif

                            }
                            else
                            {
                                rba_IoExtLib_NvmWriteCounter_u8++;
                            }
                            break;
                        }


            /*
             ***************************************************************************************************
             * KeepAlive Drive
             ***************************************************************************************************
             */

            case RBA_IOEXTLIB_KEEPALIVE_DRIVE_E:
            {

                if( rba_IoExtLib_Prv_KeepAlive_CheckDevices(RBA_IOEXTLIB_KEEPALIVE_DRV_E) != FALSE)
                {
                    /* Error detected write drive value with NVM */
                    rba_IoExtLibKeepAlive_State_en = RBA_IOEXTLIB_KEEPALIVE_WRITEDRV_E;

                    /* set state for NvM write */
                    rba_IoExtLibKeepAlive_NvmWriteStateDrv_en = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;
                    rba_IoExtLib_NvmWriteCounter_u8 = 0;

                    /* no break to directly process the next NvM write state */

                }
                else
                {
                    /* nothing to do, next state is again RBA_IOEXTLIB_KEEPALIVE_DRIVE_E */
                    break;
                }

            }
            /* MR12 RULE 16.3 VIOLATION: Okay here missing break to directly process the next NvM write state */
            case RBA_IOEXTLIB_KEEPALIVE_WRITEDRV_E:
            {
                rba_IoExtLib_KeepAliveNvmState_ten NvmWriteState_en;
                NvmWriteState_en = rba_IoExtLib_Prv_KeepAlive_WriteNvmValue(
                        &rba_IoExtLibKeepAlive_NvmWriteStateDrv_en,
                        NvMConf_NvMBlockDescriptor_rba_IoExtLib_DrvBlk,
                        &rba_IoExtLib_KeepAliveDrvErrPerm_u32);

                if ( (NvmWriteState_en == RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E) &&
                ( (rba_IoExtLibKeepAliveDrvStatus_st.flgNewDemFailure_b != FALSE) ||
                (rba_IoExtLib_NvmWriteCounter_u8 > 4) ) )
                {
#if RBA_IOEXTLIB_KEEPALIVE_GENERATE_RESET == STD_ON
                    /* perform reset */
                    rba_IoExtLib_KeepAlive_Prv_PerformReset(RBA_IOEXTLIB_KEEPALIVE_DRV_E);
#else
                    /* next state KeepAlive drive */
                    rba_IoExtLibKeepAlive_State_en = RBA_IOEXTLIB_KEEPALIVE_DRIVE_E;
#endif
                }
                else
                {
                    rba_IoExtLib_NvmWriteCounter_u8++;
                }
                break;
            }

            default:
            {
                rba_IoExtLibKeepAlive_State_en = RBA_IOEXTLIB_KEEPALIVE_DRIVE_E;
                break;
            }
        }
    }
#endif  /* RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON */
}


/* KeepAlive functions only needed if KeepAlive is active */
#if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_KeepAlive_Prv_PerformReset
 * Perform KeepAlive reset
 *
 *
 * \return  void
 *
 ***************************************************************************************************
 */
#if RBA_IOEXTLIB_KEEPALIVE_GENERATE_RESET == STD_ON
FUNC(void, RBA_IOEXTLIB_APPL_CONST)  rba_IoExtLib_KeepAlive_Prv_PerformReset(
        rba_IoExtLib_KeepAliveVariant_ten KeepAliveVariant_en
)
{
    rba_Reset_Id_ten resetId_en;
    uint32 keepAlive_ErrPerm_u32;

    if(KeepAliveVariant_en == RBA_IOEXTLIB_KEEPALIVE_INI_E)
    {
        resetId_en = RBA_RESET_RBA_IOEXTLIB_KEEPALIVE_INI_ERROR_E;
        keepAlive_ErrPerm_u32 = rba_IoExtLib_KeepAliveIniErrPerm_u32;
    }
    else
    {
        resetId_en = RBA_RESET_RBA_IOEXTLIB_KEEPALIVE_DRV_ERROR_E;
        keepAlive_ErrPerm_u32 = rba_IoExtLib_KeepAliveDrvErrPerm_u32;
    }

    /* Generate Reset */
    rba_Reset_Request(RBA_RESET_RBA_IOEXTLIB_KEEPALIVE_E,
                      resetId_en,
                      keepAlive_ErrPerm_u32
                      );

}
#endif

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_KeepAlive_ReadNvmValue
 * Prv function to read values from NVM
 *
 *
 * \return  Std_ReturnType
 *
 ***************************************************************************************************
 */
FUNC(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Prv_KeepAlive_ReadNvmValue(
        P2VAR(rba_IoExtLib_KeepAliveNvmState_ten, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmState_en,
        NvM_BlockIdType BlockId,
        P2VAR(uint32, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmReadValue
)
{
    switch (*NvmState_en)
    {
        /* read the KeepAlive init value with NVM */
        case RBA_IOEXTLIB_KEEPALIVE_NVM_START_E:
        {
            /* Get the error value saved before Reset */
            if( NvM_ReadBlock(BlockId, NvmReadValue) != E_NOT_OK)
            {
                *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_PENDING_E;
            }
            else
            {
                *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;
            }
            break;
        }

        /* NVM request is pending */
        case RBA_IOEXTLIB_KEEPALIVE_NVM_PENDING_E:
        {
            /* check with the error status if the read is successfully */
            NvM_RequestResultType NvmRequestResult_u8 = NVM_REQ_PENDING;
            if(NvM_GetErrorStatus(BlockId, &NvmRequestResult_u8) == E_OK)
            {
                if(NvmRequestResult_u8 == NVM_REQ_PENDING)
                {
                    *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_PENDING_E;
                }
                else if(NvmRequestResult_u8 == NVM_REQ_OK)
                {
                    /* NVM request is ok, values loaded successful */
                    *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E;

                }
                else
                {
                    /* NVM values cannot be read, use init value 0x0 */
                    rba_IoExtLib_KeepAliveIniErrPerm_u32 = 0;
                    *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E;
                }

            }
            else
            {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                                      RBA_IOEXTLIB_INSTANCE_ID,
                                      RBA_IOEXTLIB_SERVICE_ID_KEEPALIVE_PROC,
                                      RBA_IOEXTLIB_E_KEEPALIVE_NVMERRSTATUS);
#endif
            }
            break;
        }

        case RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E:
        {
            /* nothing to do */
            break;
        }

        default:
        {
            /* nothing to do */
            break;
        }


    }


    return *NvmState_en;

}


/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_Prv_KeepAlive_CheckDevices
 * Prv function to check if a KeepAlive error is present at a device
 *
 *
 * \return  boolean
 *
 ***************************************************************************************************
 */
FUNC(boolean, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Prv_KeepAlive_CheckDevices(
        rba_IoExtLib_KeepAliveVariant_ten KeepAliveVariant_en
)
{
    uint32 newErrDev_u32 = 0;
    uint8 DeviceCnt_u8;
    Std_ReturnType retValue_u8;
    const rba_IoExtLib_KeepAliveFunc_tst *keepAliveFunction_pcst;
    uint32 *keepAliveErrDrvCyc_pu32;
    uint32 *keepAliveErrPerm_pu32;
    Dem_EventIdType demEventParam_u16;

    rba_IoExtLib_KeepAliveStatus_tst *keepAliveState_pst;

    boolean returnValue_b;
    boolean deviceErrorOccured_b;


    if(KeepAliveVariant_en == RBA_IOEXTLIB_KEEPALIVE_INI_E)
    {
        keepAliveFunction_pcst = rba_IoExtLib_KeepAliveIni_Pb_pcst;
        keepAliveErrDrvCyc_pu32 = &rba_IoExtLib_KeepAliveIniErrCyc_u32;
        keepAliveErrPerm_pu32 = &rba_IoExtLib_KeepAliveIniErrPerm_u32;
        keepAliveState_pst = &rba_IoExtLibKeepAliveIniStatus_st;
        demEventParam_u16 = DemConf_DemEventParameter_RBA_IOEXTLIB_KEEPALIVE_INI;

    }
    else
    {
        keepAliveFunction_pcst = rba_IoExtLib_KeepAliveDrv_Pb_pcst;
        keepAliveErrDrvCyc_pu32 = &rba_IoExtLib_KeepAliveDrvErrCyc_u32;
        keepAliveErrPerm_pu32 = &rba_IoExtLib_KeepAliveDrvErrPerm_u32;
        keepAliveState_pst = &rba_IoExtLibKeepAliveDrvStatus_st;
        demEventParam_u16 = DemConf_DemEventParameter_RBA_IOEXTLIB_KEEPALIVE_DRV;

    }



    /* call KeepAlive function at the external devices */
    for (DeviceCnt_u8 = 0; RBA_IOEXTLIB_KEEPALIVE_DEVICES > DeviceCnt_u8; DeviceCnt_u8++)
    {
        retValue_u8 = keepAliveFunction_pcst[DeviceCnt_u8].KeepAliveFunction_pf(&deviceErrorOccured_b);
        if(retValue_u8 == E_NOT_OK)
        {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                                  RBA_IOEXTLIB_INSTANCE_ID,
                                  RBA_IOEXTLIB_SERVICE_ID_KEEPALIVE_PROC,
                                  RBA_IOEXTLIB_E_KEEPALIVE_RETURN);
#endif
        }

        if((retValue_u8 == E_OK) && (deviceErrorOccured_b != FALSE))
        {
            /* device reported an error */
            newErrDev_u32 |= ( 1UL << DeviceCnt_u8 );
        }
    }


    if (newErrDev_u32 != 0u )
    {
        returnValue_b = FALSE;

        /* save values for Dem callback */
        keepAliveState_pst->nrbDevFailure_u32 = newErrDev_u32;
        keepAliveState_pst->flgNewDemFailure_b = FALSE;

        /* report error to DEM */
        Dem_ReportErrorStatus( demEventParam_u16, ((uint8) DEM_EVENT_STATUS_FAILED));

        newErrDev_u32 |= *keepAliveErrDrvCyc_pu32;

        /* check if a new error is available */
        if( *keepAliveErrDrvCyc_pu32 != newErrDev_u32)
        {   /* New error detected */

            /* update permanent errorlist with new error */
            *keepAliveErrPerm_pu32 |= newErrDev_u32;

            /* update drivecycle errorlist with new error */
            *keepAliveErrDrvCyc_pu32 |= newErrDev_u32;

            /* return KeepAlive error is found */
            returnValue_b = TRUE;

        }
    }
    else
    {
        /* report no error to DEM */
        Dem_ReportErrorStatus( demEventParam_u16, ((uint8) DEM_EVENT_STATUS_PASSED));

        /* return no KeepAlive error found */
        returnValue_b = FALSE;
    }

    return returnValue_b;

}


/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_Prv_KeepAlive_WriteNvmValue
 * Prv function to write values to NVM
 *
 *
 * \return  Std_ReturnType
 *
 ***************************************************************************************************
 */
FUNC(rba_IoExtLib_KeepAliveNvmState_ten, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Prv_KeepAlive_WriteNvmValue(
        P2VAR(rba_IoExtLib_KeepAliveNvmState_ten, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmState_en,
        NvM_BlockIdType BlockId,
        P2VAR(uint32, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) NvmWriteValue
)
{
    switch (*NvmState_en)
    {
        case RBA_IOEXTLIB_KEEPALIVE_NVM_START_E:
        {
            /* Write value with NvM, check return value if write request is queued */
            if( NvM_WriteBlock(BlockId, NvmWriteValue) == E_OK)
            {
                *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_PENDING_E;
            }
            else
            {
                /* quene is full, try again */
                *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_START_E;
            }
            break;
        }

        case RBA_IOEXTLIB_KEEPALIVE_NVM_PENDING_E:
        {
            /* check with the error status if the write is successful */
            NvM_RequestResultType NvmRequestResult_u8 = NVM_REQ_PENDING;
            if(NvM_GetErrorStatus(BlockId, &NvmRequestResult_u8) == E_NOT_OK)
            {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
              (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                                    RBA_IOEXTLIB_INSTANCE_ID,
                                    RBA_IOEXTLIB_SERVICE_ID_KEEPALIVE_PROC,
                                    RBA_IOEXTLIB_E_KEEPALIVE_NVMERRSTATUS);
#endif
            }

            if (NvmRequestResult_u8 != NVM_REQ_PENDING)
            {
                /* write done, set done state */
                *NvmState_en = RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E;
            }
            break;
        }

        case RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E:
        {
            /* nothing to do */
            break;
        }

        default:
        {
            /* nothing to do */
            break;
        }

    }

    return *NvmState_en;

}

#endif  /* #if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON */


/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_KeepAlive_ReadDem_Ini
 * Callback function for Dem functionality.
 * Used to transfer data to Dem module.
 *
 *
 * \return  Std_ReturnType
 *
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_KeepAlive_ReadDem_Ini(
     P2VAR(uint8, AUTOMATIC, RBA_IOEXTLIB_CALLOUT_CODE) Buffer
)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint8 i;
    uint32 nrbDevFailure_u32 = rba_IoExtLibKeepAliveIniStatus_st.nrbDevFailure_u32;

    if(Buffer != NULL_PTR)
    {
        Buffer[0] = (uint8) (nrbDevFailure_u32 & (uint32) 0xFF);

        /* loop to split the 32Bit into 4 Bytes */
        for (i = 1; 4 > i; i++)
        {
            nrbDevFailure_u32 >>= 8u;
            Buffer[i] = (uint8) (nrbDevFailure_u32 & (uint32) 0xFF);
        }
        rba_IoExtLibKeepAliveIniStatus_st.flgNewDemFailure_b = TRUE;
        retVal = E_OK;
    }

    return retVal;
}

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_KeepAlive_ReadDem_Drv
 * Callback function for Dem functionality.
 * Used to transfer data to Dem module.
 *
 *
 * \return  Std_ReturnType
 *
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_KeepAlive_ReadDem_Drv(
     P2VAR(uint8, AUTOMATIC, RBA_IOEXTLIB_CALLOUT_CODE) Buffer
)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint8 i;
    uint32 nrbDevFailure_u32 = rba_IoExtLibKeepAliveDrvStatus_st.nrbDevFailure_u32;

    if(Buffer != NULL_PTR)
    {
        Buffer[0] = (uint8) (nrbDevFailure_u32  & (uint32) 0xFF);

        /* loop to split the 32Bit into 4 Bytes */
        for (i = 1; 4 > i; i++)
        {
            nrbDevFailure_u32 >>= 8u;
            Buffer[i] = (uint8) (nrbDevFailure_u32  & (uint32) 0xFF);
        }
        rba_IoExtLibKeepAliveDrvStatus_st.flgNewDemFailure_b = TRUE;
        retVal = E_OK;
    }

    return retVal;
}

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#endif


