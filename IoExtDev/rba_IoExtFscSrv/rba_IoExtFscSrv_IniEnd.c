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

/*--------------------------------------------------------------------------------------------------------------------
 * Content
 *
 * rba_IoExtFscSrv_ProcIniEnd1   - first part of iniEnd to assure a minimum time after the ini process before next
 *                                 communication to the device
 * rba_IoExtFscSrv_ProcIniEnd2   - second part of the iniEnd which start all sequencer on all devices and
 *                                 enable the interrupt line of the processor to get error interrupt from the device
 *
 *--------------------------------------------------------------------------------------------------------------------
 */

 /*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSrv_ProcIniEnd1 - first part of the FscSrv iniend initialization
 *
 *            assure the required time for clock synchronisation. The time start at the end of the ini process which start the
 *            clock synchronisation and the next communication to the device which is done by the iniEnd processes
 *            of the other fsc modules to initialise their dram area.
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_Init.c
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_ProcIniEnd1(void)
{
    uint32                             tiSyncTime_u32 = 0;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are called after rba_IoExtFscSrv_ProcIni */
    if ( RBA_IOEXTFSCSRV_STATE_INI2_DONE == rba_IoExtFscSrv_stDriver_en )
    {
        /* ---------------------------------------------------------------------------------------------- */
        /* wait until required synchronisation time is passed                                             */
        /* this time is required from the device to synchronize to a external clock                       */
        /* no spi action to the device must be done during this time                                      */
        /* ---------------------------------------------------------------------------------------------- */
        while (tiSyncTime_u32 < RBA_IOEXTFSCSRV_SYNCTIME_EXTCLOCK_MAX)
        {
            tiSyncTime_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() ) - rba_IoExtFscSrv_SyncStartTime_u32;
        }

        /* set iniend1 finished indication */
        rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_INIEND1_DONE;
    }
    else /* if ( RBA_IOEXTFSCSRV_STATE_INI2_DONE == rba_IoExtFscSrv_stDriver_en ) */
    {
        /* ---------------------------------------------------------------------------------------------- */
        /* set error indication because we are not called at the right time                               */
        /* - rba_IoExtFscSrv_ProcIni not running before (state wrong)                                                            */
        /* ---------------------------------------------------------------------------------------------- */
        rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_PROCINI1,
                                        RBA_IOEXTFSCSRV_ERROR_INIEND1_POS);
    }
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief   rba_IoExtFscSrv_ProcIniEnd2 - second part of the FscSrv iniend initialization
 *          - start microcode execution on all devices
 *          - lock registers
 *          - setup interrupt service request nodes
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_Init.c
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_ProcIniEnd2(void)
{
    const rba_IoExtFscSrv_DeviceC_tst  * Dev_pcst;                         /* ptr to device structur       */
    uint16_least                         i;
    Std_ReturnType                       staExec_en = E_NOT_OK ;

    /* ------------------------------------------------------------------------------------------------------------ */

    /* Make sure we are called after rba_IoExtFscSrv_ProcIniEnd1 */
    if ( RBA_IOEXTFSCSRV_STATE_INIEND1_DONE == rba_IoExtFscSrv_stDriver_en )
    {
        /* we are called at the right time - so set execution state to ok */
        staExec_en = E_OK;

        for ( i = 0 ; i < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; i++ )
        {
            /* setup pointer to current device structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[i];

            /* -------------------------------------------------------------------------------------- */
            /* 1. Send SPI-sequences to activate microcode of several channels                        */
            /* -------------------------------------------------------------------------------------- */
            if ( E_OK == staExec_en )
            {
                staExec_en = Spi_RbTransmit(Dev_pcst->SeqExe_st.Id_cu8);
            }

            /* -------------------------------------------------------------------------------------- */
            /* 2. Clear and activate interrupt service request node                                   */
            /* -------------------------------------------------------------------------------------- */
            if ( E_OK == staExec_en )
            {
                staExec_en = (Dev_pcst->SetupIsr_pfct)();
            }
        }

        /* check if all subroutines executed successfully before */
        if ( E_OK == staExec_en )
        {
            /* set IniEnd2 finished indication - ready for scheduling */
            rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_READY;
        }
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - rba_IoExtFscSrv_ProcIniEnd1 not running before (state wrong)                                     */
        /* - one sequence is not transmitted                                                                  */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_PROCINIEND2,
                                        RBA_IOEXTFSCSRV_ERROR_INIEND2_POS);
    }

}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
