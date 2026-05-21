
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

#include "rba_IoExtFscDcdc.h"
#include "rba_IoExtFscDcdc_Prv.h"

#ifdef RBA_IOEXTFSCDCDC_ACTIVE

#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief    rba_IoExtFscDcdc_ProcIniEnd - write parameter which are configured as variable to the chip
 *
 * \param   void
 * \return  void
 **********************************************************************************************************************
 * The initialsation concept of the rba_IoExtFsc in general
 * 1.) rba_IoExtFscSrv_ProcIni :      setup chip by download register content and microcode
 *                                    A set of SPI sequences which are linked together is used to
 *                                    initialise the REGISTER and CODE.
 *                                    To start the the whole sequence only the first one must be started
 * 2.) rba_IoExtFscSrv_ProcIniEnd1 :  verify the elapsed time since the rba_IoExtFscSrv_Proc_Ini to be sure that the
 *                                    external clock is established
 * 3.) rba_IoExtFscDcdc_ProcIniEnd :  write the variable parameter to the chip dram/register
 * 4.) rba_IoExtFscSrv_ProcIniEnd2 :  start microcode ---> FscSrv_Proc_IniEnd
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_ProcIniEnd(
    void
)
{
    const rba_IoExtFscDcdc_UnitC_tst  * xUnit_pcst;                              /* ptr to device structur            */
    uint16_least                        idxDcdc_qu16;
    uint16                              idxSignal_u16;
    uint8                               xError_u8 = E_OK;

    if (RBA_IOEXTFSCDCDC_STATE_INIT == rba_IoExtFscDcdc_stDriver_en)
    {
        for (idxDcdc_qu16 = 0; idxDcdc_qu16 < rba_IoExtFscDcdc_Pb_pcst->nrUnits_qu16; idxDcdc_qu16++)
        {
            xUnit_pcst = rba_IoExtFscDcdc_Pb_pcst->xUnit_cpcap[idxDcdc_qu16];

            /* Interface is not applied to slave devices                                                              */
            if (NULL_PTR != xUnit_pcst)
            {
                /* -------------------------------------------------------------------------------------------------- */
                /* write initvalues to device                                                                         */
                /* -------------------------------------------------------------------------------------------------- */
                for (idxSignal_u16 = 0; idxSignal_u16 < xUnit_pcst->nrInitMethod_u16; idxSignal_u16++)
                {
                    if (!(E_OK == rba_IoExtFscSrv_ActvMethod(xUnit_pcst->xMethodIdInit_pca[idxSignal_u16].xMethodIdInit_en,
                                                             xUnit_pcst->xAdrOffs_pca[idxSignal_u16],
                                                             xUnit_pcst->xMethodIdInit_pca[idxSignal_u16].xCallbackWrapperIni_pfct
                                                            )
                       ) )
                    {
                        /* Dram could not be initilaised -> set error bit                                             */
                        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_qu16].xCErr_u16,
                            RBA_IOEXTFSCDCDC_CERR_SPIINIT_MSK);
                        xError_u8 = E_NOT_OK;
                    }
                }

                /* ACT interface is realized by setting control register bit 0                                        */
                if (RBA_IOEXTFSCDCDC_CTRLREG_ACT_1 == (RBA_IOEXTFSCDCDC_CTRLREG_ACT_MSK &
                      rba_IoExtFscDcdc_MethodInitBuf_ast[idxDcdc_qu16][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX].regVal_u16)
                    )
                {
                    /* ACT = 1                                                                                        */
                    rba_IoExtFscDcdc_Unit_ast[idxDcdc_qu16].xDiag_st.xStartTimestamp_u32 = Mcu_Rb_GetSysTicks();
                    rba_IoExtFscDcdc_Unit_ast[idxDcdc_qu16].xDiag_st.xPowerUpActv_u8 = RBA_IOEXTFSCDCDC_POWER_UP_ACTV;
                }
                else
                {
                    /* ACT = 0                                                                                        */
                    rba_IoExtFscDcdc_Unit_ast[idxDcdc_qu16].xDiag_st.xPowerUpActv_u8 = RBA_IOEXTFSCDCDC_POWER_UP_DEACTV;
                }
            }
        }

        if (E_OK == xError_u8)
        {
            rba_IoExtFscDcdc_stDriver_en = RBA_IOEXTFSCDCDC_STATE_RUN;
        }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        else
        {
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_INIEND, RBA_IOEXTFSCDCDC_E_SPI_INIT);
        }
#endif
    }
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
    else
    {
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_INIEND, RBA_IOEXTFSCDCDC_E_SEQ_STATE);
    }
#endif
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscDcdc_IniProc_Callback - Callback which is called after ini information is written
 *
 * \param   uint16   idxDcdc_u16   e.g. 0,1,2...
 *
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_IniProc_Callback(
    uint16 idxDcdc_u16,
    uint16 idxSignal_u16
)
{
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst     = rba_IoExtFscDcdc_Pb_pcst;  /* ptr to postbuild variant    */
    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst   = xPb_pcst->xUnit_cpcap[idxDcdc_u16];
    rba_IoExtFscDcdc_Diag_tst              * xDiag_pst    = &rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xDiag_st;

    /* -------------------------------------------------------------------------------------------------------------- */

    /* Get the errors of the transaction                                                                              */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(xUnit_pcst->xMethodIdInit_pca[idxSignal_u16].xMethodIdInit_en,
                                                &xDiag_pst->xError_u32)) ||
        (RBA_IOEXTFSCDCDC_METHOD_ERROR_OK != xDiag_pst->xError_u32)
       )
    {
        /* Method errors cannot be read - set common error bit                                                        */
        rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_SPIINIT_MSK);

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                               RBA_IOEXTFSCDCDC_SERVICE_ID_INIENDCBK, RBA_IOEXTFSCDCDC_E_SPI_INIT);
#endif
    }
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

