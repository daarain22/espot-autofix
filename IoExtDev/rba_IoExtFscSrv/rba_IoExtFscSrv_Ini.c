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
 * rba_IoExtFscSrv_ProcIni1   - first part of ini to tranmsit the register and code initialisation
 *                              communication to the device
 * rba_IoExtFscSrv_ProcIni2   - second part of the iniEnd which start all sequencer on all devices and
 *                              enable the interrupt line of the processor to get error interrupt from the device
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
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"
uint32  rba_IoExtFscSrv_SyncStartTime_u32 = 0;
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSrv_ProcIni1 - first part of the FscSrv initialization
 *        1. setup SPI buffer
 *        2. read silicon type
 *        3. Check them against the configuration
 *        4. Initialize register content
 *        4. download microcode
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_Init.c
 *
 * \note  The fragmentation into more than one for-loop is necessary to be able to do the spi tramsmission in parallel.
 *        This can be probably done if the ini process is moved to a task where the spi use the scheduled mode
 *
 * \note  If the ini process is scheduled after the spi has activated his queuing mode
 *        then the devices on separate spi busses are handled in parallel
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_ProcIni1(void)
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pcst;                      /* ptr to current device structure */
    Spi_DataType                        * dataRx_puo;

    uint16_least                          i,j;
    Std_ReturnType                        staExec_en = E_NOT_OK ;

    /* -------------------------------------------------------------------------------------------------- */

    /* Make sure we are called after rba_IoExtFscSrv_Init */
    if ( RBA_IOEXTFSCSRV_STATE_INIT_DONE == rba_IoExtFscSrv_stDriver_en )
    {
        /* we are called at the right time - so set execution state to ok */
        staExec_en = E_OK ;

        for ( i = 0 ; i < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; i++ )
        {
            /* setup pointer to current device structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[i];

            /* ------------------------------------------------------------------------------------------ */
            /* 1. Setup all SPI stuff  (link buffer to several spi jobs,                                  */
            /*                          initialise TX ram buffer with the ROM data)                       */
            /* ------------------------------------------------------------------------------------------ */
            if ( E_OK == staExec_en )
            {
                staExec_en = (Dev_pcst->SetupSpi_pfct)();
            }
            /* ------------------------------------------------------------------------------------------ */
            /* 2. Send SPI-sequence read ident register  (use Ver sequence)                               */
            /* ------------------------------------------------------------------------------------------ */
            if ( E_OK == staExec_en )
            {
                staExec_en = Spi_RbTransmit(Dev_pcst->SeqVer_st.Id_cu8);
            }
        }

        for ( i = 0 ; i < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; i++ )
        {
            /* setup pointer to current device structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[i];

            /* ------------------------------------------------------------------------------------------ */
            /* 2b. Check SPI-sequence read ident register  (use Ver sequence)                             */
            /* ------------------------------------------------------------------------------------------ */
            /* wait until transmission is complete */
            while ( SPI_SEQ_PENDING == Spi_GetSequenceResult(Dev_pcst->SeqVer_st.Id_cu8) )
            {
                ;
            }
            /* check against transmission errors */
            if ( SPI_SEQ_OK != Spi_GetSequenceResult(Dev_pcst->SeqVer_st.Id_cu8) )
            {
                staExec_en = E_NOT_OK;
            }
            else
            {
                /* evaluate received data */

                /* get pointer to second Ver_01 which hold the chip version information */
                dataRx_puo = Dev_pcst->SeqVer_st.Ch_pcst->nextCh_pcst->dataRx_puo;

                /* store second word of which hold the chip version information */
                rba_IoExtFscSrv_Pb_pcst->Dev_pa[i].regIdent_u16 = dataRx_puo[1];
            }

            /* ------------------------------------------------------------------------------------------ */
            /* 3a. Check if the chip IDENT value hold expected value out of the configuration             */
            /*     if a different ident will be found then the ini will be abort                          */
            /* ------------------------------------------------------------------------------------------ */
            if(    (rba_IoExtFscSrv_Pb_pcst->Dev_pca[i].regIdent_u16 & 0xFF00u)
                != (rba_IoExtFscSrv_Pb_pcst->Dev_pa[i].regIdent_u16 & 0xFF00u)
              )
            {
                staExec_en = E_NOT_OK;
            }

            /* ------------------------------------------------------------------------------------------ */
            /* 3b. Check if the chip REVISION is inside the range of supported revisions                  */
            /*     if a older revision will be found then the ini will be abort                           */
            /* ------------------------------------------------------------------------------------------ */
            // check if there is minimum 3325 C-Silicon or 625 D-Silicon
            if(   (rba_IoExtFscSrv_Pb_pcst->Dev_pca[i].regIdent_u16 & 0x00FFu)
                > (rba_IoExtFscSrv_Pb_pcst->Dev_pa[i].regIdent_u16 & 0x00FFu)
              )
            {

#ifdef RBA_IOEXTFSCSRV_CFG_SILICON3325_AC
                // During transition period of 12 month we accept also the 3325 A-silicon in parallel.
                // The hexfile and register initialisation is different and must be hidden to the user.
                // Therefore 2 hex files and 2 register init values generated to decide the correct one during ini phase
                // This requires a lot of FLASH resources but it is needed for compatible reason.
                // The check here is done in general but for the 625 we check again the D-silicon.
                if(   (rba_IoExtFscSrv_Pb_pcst->Dev_pca[i].regIdentOld_u16 & 0x00FFu)
                    > (rba_IoExtFscSrv_Pb_pcst->Dev_pa[i].regIdent_u16 & 0x00FFu)
                  )
#endif
                {
                    staExec_en = E_NOT_OK;
                }
            }
        }

        for ( i = 0 ; i < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; i++ )
        {
            /* setup pointer to current device structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[i];

            /* ------------------------------------------------------------------------------------------ */
            /* 4. Send SPI-sequence to initialise registers  (use Reg sequence)                           */
            /* ------------------------------------------------------------------------------------------ */
            if ( E_OK == staExec_en )
            {
#ifdef RBA_IOEXTFSCSRV_CFG_SILICON3325_AC
                // During transition period of 12 month we accept also the 3325 A-silicon in parallel.
                // The hexfile and register initialisation is different and must be hidden to the user.
                // Therefore 2 hex files and 2 register init values generated to decide the correct one during ini phase
                // This requires a lot of FLASH resources but it is needed for compatible reason.
                // The check here is done in general but for the 625 we use always values for the D-silicon.
                if(   (rba_IoExtFscSrv_Pb_pcst->Dev_pca[i].regIdent_u16 & 0x00FFu)
                    > (rba_IoExtFscSrv_Pb_pcst->Dev_pa[i].regIdent_u16 & 0x00FFu)
                  )
                {   // 3325 A-Silicon or 625 D-Silicon
                    staExec_en = Spi_RbTransmit(Dev_pcst->SeqRegOld_st.Id_cu8);
                }
                else
#endif
                {   // 3325 single or C Silicon or 625 D-Silicon
                    staExec_en = Spi_RbTransmit(Dev_pcst->SeqReg_st.Id_cu8);
                }
            }

            /* ------------------------------------------------------------------------------------------ */
            /* 5. Send SPI-sequences to download microcode (use Co1/Co2/.. sequences)                     */
            /* ------------------------------------------------------------------------------------------ */
            for ( j = 0 ; j < Dev_pcst->nrCha_u16 ; j++ )
            {
                if (NULL_PTR != Dev_pcst->Cha_pca[j].SeqCod_st.Ch_pcst )
                {
                    if ( E_OK == staExec_en )
                    {
#ifdef RBA_IOEXTFSCSRV_CFG_SILICON3325_AC
                        // During transition period of 12 month we accept also the 3325 A-silicon in parallel.
                        // The hexfile and register initialisation is different and must be hidden to the user.
                        // Therefore 2 hex files and 2 register init values generated to decide the correct one during ini phase
                        // This requires a lot of FLASH resources but it is needed for compatible reason.
                        // The check here is done in general but for the 625 we use always values for the D-silicon.
                        if(   (rba_IoExtFscSrv_Pb_pcst->Dev_pca[i].regIdent_u16 & 0x00FFu)
                            > (rba_IoExtFscSrv_Pb_pcst->Dev_pa[i].regIdent_u16 & 0x00FFu)
                          )
                        {   // 3325 A-silicon or 625 D-Silicon
                            staExec_en = Spi_RbTransmit(Dev_pcst->Cha_pca[j].SeqCodOld_st.Id_cu8);
                        }
                        else
#endif
                        {   // 3325 single or C Silicon or 625 D-Silicon
                            staExec_en = Spi_RbTransmit(Dev_pcst->Cha_pca[j].SeqCod_st.Id_cu8);
                        }
                    }
                }
            }
        }

        if ( E_OK == staExec_en )
        {
            /* set ini1 finished indication */
            rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_INI1_DONE;
        }
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - rba_IoExtFscSrv_Init not running before (state wrong)                                            */
        /* - spi buffer not initialised                                                                       */
        /* - one sequence not transmitted                                                                     */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_PROCINI1,
                                        RBA_IOEXTFSCSRV_ERROR_INI1_POS);
    }
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSrv_ProcIni2 - second part of the FscSrv initialization
 *        1. check further transfer against communication errors
 *        2. enable external clock
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_Init.c
 *
 * \note  The fragmentation into more than one for-loop is necessary to be able to do the spi tramsmission in parallel.
 *        This can be probably done if the ini process is moved to a task where the spi use the scheduled mode
 *
 * \note  If the ini process is scheduled after the spi has activated his queuing mode
 *        then the devices on separate spi busses are handled in parallel
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_ProcIni2(void)
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pcst;                      /* ptr to current device structure */

    uint16_least                          i,j;
    Std_ReturnType                        staExec_en = E_NOT_OK ;

    /* -------------------------------------------------------------------------------------------------- */

    /* Make sure we are called after rba_IoExtFscSrv_Init */
    if ( RBA_IOEXTFSCSRV_STATE_INI1_DONE == rba_IoExtFscSrv_stDriver_en )
    {
        /* we are called at the right time - so set execution state to ok */
        staExec_en = E_OK ;

        for ( i = 0 ; i < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; i++ )
        {
            /* setup pointer to current device structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[i];

            /* ------------------------------------------------------------------------------------------ */
            /* 1a. Check SPI-Sequence to initialise registers  (use Reg sequence)                         */
            /* ------------------------------------------------------------------------------------------ */
            /* wait until transmission is complete */
            while ( SPI_SEQ_PENDING == Spi_GetSequenceResult(Dev_pcst->SeqReg_st.Id_cu8) )
            {
                ;
            }
            /* check against transmission errors */
            if ( SPI_SEQ_OK != Spi_GetSequenceResult(Dev_pcst->SeqReg_st.Id_cu8) )
            {
                staExec_en = E_NOT_OK;
            }
            /* ------------------------------------------------------------------------------------------ */
            /* 1b. Check SPI-sequences to download microcode (use Co1/Co2/.. sequences)                   */
            /* ------------------------------------------------------------------------------------------ */
            for ( j = 0 ; j < Dev_pcst->nrCha_u16 ; j++ )
            {
                if (NULL_PTR != Dev_pcst->Cha_pca[j].SeqCod_st.Ch_pcst )
                {
                    /* wait until transmission is complete */
                    while ( SPI_SEQ_PENDING == Spi_GetSequenceResult(Dev_pcst->Cha_pca[j].SeqCod_st.Id_cu8) )
                    {
                        ;
                    }
                    /* check against transmission errors */
                    if ( SPI_SEQ_OK != Spi_GetSequenceResult(Dev_pcst->Cha_pca[j].SeqCod_st.Id_cu8) )
                    {
                        staExec_en = E_NOT_OK;
                    }
                }
            }
        }

        for ( i = 0 ; i < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; i++ )
        {
            /* setup pointer to current device structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[i];
            /* ------------------------------------------------------------------------------------------ */
            /* 2. Send SPI-sequences to enable ext clock  (use Clk sequence)                              */
            /* ------------------------------------------------------------------------------------------ */
            if ( E_OK == staExec_en )
            {
                staExec_en = Spi_RbTransmit(Dev_pcst->SeqClk_st.Id_cu8);
            }
        }

        for ( i = 0 ; i < rba_IoExtFscSrv_Pb_pcst->nrDev_u16 ; i++ )
        {
            /* setup pointer to current device structure */
            Dev_pcst = &rba_IoExtFscSrv_Pb_pcst->Dev_pca[i];
            /* ------------------------------------------------------------------------------------------ */
            /* 6b. Check SPI-sequences to enable ext clock  (use Clk sequence)                            */
            /* ------------------------------------------------------------------------------------------ */
            /* wait until transmission is complete */
            while ( SPI_SEQ_PENDING == Spi_GetSequenceResult(Dev_pcst->SeqClk_st.Id_cu8) )
            {
                ;
            }
            /* check against transmission errors */
            if ( SPI_SEQ_OK != Spi_GetSequenceResult(Dev_pcst->SeqClk_st.Id_cu8) )
            {
                staExec_en = E_NOT_OK;
            }
        }

        if ( E_OK == staExec_en )
        {
            /* ------------------------------------------------------------------------------------------ */
            /* Set time stamp to supervise the time which is required to synchronize to external clock    */
            /* The later called rba_IoExtFscSrv_ProcIniEnd1 wait until the time is expired                */
            /* No spi action to the device must be done during this time                                  */
            /* ------------------------------------------------------------------------------------------ */
            rba_IoExtFscSrv_SyncStartTime_u32 = MCU_RB_TIM0TICKS_TO_US( Mcu_Rb_GetSysTicks() );

            /* set ini finished indication */
            rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_INI2_DONE;
        }
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - rba_IoExtFscSrv_Ini1 not running before (state wrong)                                            */
        /* - spi buffer not initialised                                                                       */
        /* - one sequence not transmitted                                                                     */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_PROCINI2,
                                        RBA_IOEXTFSCSRV_ERROR_INI2_POS);
    }
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
