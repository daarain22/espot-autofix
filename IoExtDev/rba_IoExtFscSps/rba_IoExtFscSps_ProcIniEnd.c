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
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps_Prv.h"

#ifdef RBA_IOEXTFSCSPS_ACTIVE

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSps_ProcIniEnd -
 *
 * \ingroup grp_Proc_Init
 *
 * \note  after rba_IoExtFscSrv_ProcIniEnd1 before rba_IoExtFscSrv_ProcIniEnd2
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
void rba_IoExtFscSps_ProcIniEnd(void)
{
    uint16                             i,j,k;  // loop counter;
    Std_ReturnType                     staExec_en   = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if(RBA_IOEXTFSCSPS_STATE_INIT == rba_IoExtFscSps_State_en)
    {
        staExec_en = E_OK;

        /*------------------------------------------------------------------------------------------- */
        /* init several control register and dram values                                              */
        /*------------------------------------------------------------------------------------------- */
        for( i = 0 ; i <= rba_IoExtFscSps_PbPtr_pcst->maxidxDev_u16 ; i++ )
        {
            /* check if the device is valid on this config set */
            if ( NULL_PTR !=  rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast )
            {
                /* source pointer */
                const rba_IoExtFscSps_DevFix_tst * Dev_pcst = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[i];
                /* destination    */
                rba_IoExtFscSps_DevVar_tst * Dev_pst  = &rba_IoExtFscSps_Dev_ast[i];

                /*------------------------------------------------------------------------------------------- */
                /* initialise the DRAM ( diag area - use also the wrctrl method with different dst address )  */
                /*------------------------------------------------------------------------------------------- */
                for( j = 0 ; j < Dev_pcst->numStages_u8 ; j++ )
                {
                    const rba_IoExtFscSps_StgFix_tst * Stg_pcst = &Dev_pcst->Stg_cpcast[j];

                    /* loop over all init values for the DRAM */
                    for( k = 0 ; k < RBA_IOEXTFSCSPS_DRAM_SIZE ; k++ )
                    {
                        /* setup init value for the DRAM        */
                        Dev_pst->buffCtrlReg_u16 = Stg_pcst->dram_cau16[k];

                        /* write to DRAM */
                        if ( E_OK == staExec_en )
                        {
                            staExec_en = rba_IoExtFscSrv_ActvMethod( Dev_pcst->idxMethWRCtrlReg_cen,    // method id
                                                                     Stg_pcst->adrrBaseDram_cu16 + k,   // DRAM destination address
                                                                     NULL_PTR                           // no callback
                                                                   );
                        }
                    }
                }

                /*------------------------------------------------------------------------------------------- */
                /* initialise the DRAM  ( curr area - use also the wrctrl method with different dst address ) */
                /*------------------------------------------------------------------------------------------- */
                for( j = 0 ; j < Dev_pcst->numAdcs_u8 ; j++ )
                {
                    const rba_IoExtFscSps_AdcFix_tst * Adc_pcst = &Dev_pcst->Adc_cpcast[j];

                    /* setup init value for the DRAM     */
                    //     0 = sense data
                    //   | |             | CHECKPATTERN  |            PAYLOAD            |
                    //   +-V-+---+---+---+---+---+---+---+---+---+---+---+---+---+---+---+
                    //   | 0 |   |   |   | 0 | 1 | 0 | 1 |   |   |   |   |   |   |   |   |
                    //   #---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---#
                    //   |   |<--stage-->|               |   |   |   error   |   tested  |
                    //   |   |   index   |               |                               |
                    Dev_pst->buffCtrlReg_u16 = (uint16)( RBA_IOEXTFSCSPS_STATUS_TYP_CURRENT | ( (uint32)j << 12u ) | RBA_IOEXTFSCSPS_STATUS_CHECK_VAL );

                    /* write to DRAM */
                    if ( E_OK == staExec_en )
                    {
                        staExec_en = rba_IoExtFscSrv_ActvMethod( Dev_pcst->idxMethWRCtrlReg_cen, // method id
                                                                 Adc_pcst->adrrAdcDram_cu16,     // DRAM destination address
                                                                 NULL_PTR                        // no callback
                                                               );
                    }
                }

                /*------------------------------------------------------------------------------------------- */
                /* initialise the CTRL register                                                               */
                /*------------------------------------------------------------------------------------------- */
                // load init postbuild dependent init value of the control register
                Dev_pst->buffCtrlReg_u16 = Dev_pcst->initbuffCtrlReg_u16;

                /* write the control register before the microcode is activated by FscSrv */
                if ( E_OK == staExec_en )
                {
                    staExec_en = rba_IoExtFscSrv_ActvMethod( Dev_pcst->idxMethWRCtrlReg_cen, // method id
                                                             Dev_pcst->adrrCtrlReg_cu16,     // device address
                                                             NULL_PTR                        // no callback
                                                           );
                }
            }
        }

        /*------------------------------------------------------------------------------------------- */
        /* init the dram  ( dio specific )                                                            */
        /*------------------------------------------------------------------------------------------- */
        for (i = 0; i < rba_IoExtFscSps_PbPtr_pcst->maxidxDio_u16; i++)
        {
            const rba_IoExtFscSps_DioFix_tst * Dio_pcst = &rba_IoExtFscSps_PbPtr_pcst->Dio_cpcast[i];

            /* init the TESTPULSE REQUEST areas */
            if ( E_OK == staExec_en )
            {
                staExec_en = rba_IoExtFscSrv_ActvMethod( Dio_pcst->idxMethWRTstReq_cen,  // method id
                                                         Dio_pcst->adrrTstReq_cu16,      // DRAM address
                                                         NULL_PTR                        // no callback
                                                       );
            }
        }
    }

    if ( E_OK == staExec_en )
    {
        rba_IoExtFscSps_State_en = RBA_IOEXTFSCSPS_STATE_INIEND;
    }
    else
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - called not after init (state wrong)                                                              */
        /* - used FscSrv interfaces return E_NOT_OK                                                           */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PROCINIEND,
                                        RBA_IOEXTFSCSPS_ERROR_INIEND_POS);
    }
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

//#ifdef RBA_IOEXTFSCSPS_ACTIVE
#endif
