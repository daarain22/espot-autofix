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
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
*/

#include "rba_IoExtFscHlfBr.h"
#include "rba_IoExtFscHlfBr_Prv.h"

#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

/*
 *********************************************************************************************************************
 * Variables
 *********************************************************************************************************************
*/

#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Variable containing the internal driver state                                                                      */
rba_IoExtFscHlfBr_stDriver_ten   rba_IoExtFscHlfBr_Prv_stDriver_en = RBA_IOEXTFSCHLFBR_PRV_STDRIVER_UNINIT;

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Variable which points to the selected post-build configuration set                                                 */
const rba_IoExtFscHlfBr_PbConfig_tst *   rba_IoExtFscHlfBr_Prv_PbConfig_pcst;

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_Init - function to select post build configuration set
 *
 *  \param [in] rba_IoExtFscHlfBr_ConfigType   pointer to configuration object used for selection of config set
 *
 *  \return  void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_Init(const rba_IoExtFscHlfBr_ConfigType * const idxPb_cpcu32)
{
    /* Check if input parameter points to a valid memory location                                                     */
    if ( NULL_PTR == idxPb_cpcu32 )
    {
        /* Report invalid parameter error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_INIT,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* Check if input parameter exceeds the valid post-build configuration identifier range                           */
    else if ( RBA_IOEXTFSCHLFBR_CFG_NUM_PBCFG <= *idxPb_cpcu32 )
    {
        /* Report invalid init value error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_INIT,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_INIT);
    }
    /* Driver shall be in state uninitialized, otherwise the driver is reinitialized                                  */
    else if ( RBA_IOEXTFSCHLFBR_PRV_STDRIVER_UNINIT  != rba_IoExtFscHlfBr_Prv_stDriver_en )
    {
        /* Report reinitialization error                                                                              */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_INIT,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_REINIT);
    }
    /* Parameter and state check successful                                                                           */
    else
    {
        /* Initialize internal pointer to post-build configuration data                                               */
        rba_IoExtFscHlfBr_Prv_PbConfig_pcst = &rba_IoExtFscHlfBr_Pb_cast[*idxPb_cpcu32];

        /* Initialization was successful. So switch driver state to next state                                        */
        rba_IoExtFscHlfBr_Prv_stDriver_en = RBA_IOEXTFSCHLFBR_PRV_STDRIVER_INIT;
    }
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_ProcIniEnd - function which has to be called on start up to initialize ASIC values
 *
 *  \param   void
 *
 *  \return  void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_ProcIniEnd(void)
{
    Std_ReturnType xRetVal_uo = E_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_INIT != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_PROCINIEND,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Driver state check successful                                                                                  */
    else
    {
        /* Setup index and pointer variables                                                                          */
        const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;

        /* Loop over all configured signals of current configuration set                                              */
        uint16_least idxSigPb_qu16;
        for (idxSigPb_qu16 = 0; idxSigPb_qu16 < xPb_pcst->nrHlfBrSignal_cu16; idxSigPb_qu16++)
        {
            const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
                &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
            const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;
            /* Loop over all half bridges of current signal                                                           */
            uint8_least cntHlfBr_qu8;
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
                /* Initialization of internal buffer with initialization values from selected configuration set       */
                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyDH_u16 =
                    xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].ratDutyInitDH_cu16;
                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyIn_u16 =
                    xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].ratDutyInitIn_cu16;
                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].tiPeriod_u32 =
                    xSig_pcst->tiPeriodInit_cu32;

                if (RBA_IOEXTFSCSRV_METHODID_INVALID != xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idCtrlMethod_en)
                {
                    if (E_OK != rba_IoMcuPwm_EnableNotification(xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrDH_cu16,
                                                                PWM_BOTH_EDGES))
                    {
                        /* Report pwm error                                                                           */
                        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_PROCINIEND,
                                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PWM_REQ);
                        xRetVal_uo = E_NOT_OK;
                    }
                }
            }
        }

        if (xRetVal_uo == E_OK)
        {
            /* Initialization successful - set driver state to run state                                              */
            rba_IoExtFscHlfBr_Prv_stDriver_en = RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN;
        }
    }
}

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscHlfBr_MoInitCheck - check if given pointer is currently active post build set
 *
 *          setup pointer to selected post build variant
 *
 * \param        idxPB_cpcu32      Pointer referring to a post-build config set.
 *
 * \return       E_OK      Post-build config set identified by the input pointer is identical to the active config set.
 *               E_NOT_OK  Post-build config set identified by the input pointer is not identical to the active config set
 *                         or is a NULL_PTR.
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_MoInitCheck(const rba_IoExtFscHlfBr_ConfigType * const idxPb_cpcu32)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    if (NULL_PTR == idxPb_cpcu32)
    {
        /* Parameter is NULL_PTR                                                                                      */
        xRetVal_uo = E_NOT_OK;
    }
    else if (RBA_IOEXTFSCHLFBR_CFG_NUM_PBCFG <= *idxPb_cpcu32)
    {
        /* Index of post build set addressed by pointer is higher than number of configured ones                      */
        xRetVal_uo = E_NOT_OK;
    }
    else if (&rba_IoExtFscHlfBr_Pb_cast[*idxPb_cpcu32] != rba_IoExtFscHlfBr_Prv_PbConfig_pcst)
    {
        /* Input pointer and pointer of active post build set do not match                                            */
        xRetVal_uo = E_NOT_OK;
    }
    else
    {
        /* Input pointer and pointer of active post build set match                                                   */
        xRetVal_uo = E_OK;
    }

    return xRetVal_uo;
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
