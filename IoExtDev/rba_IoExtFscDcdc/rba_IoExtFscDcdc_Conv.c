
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

/*---------------------------------------------------------------------------------------------------------------------
 * Content
 *
 * rba_IoExtFscDcdc_SetVarConv             - convert phy to reg and write value to method buffer
 * rba_IoExtFscDcdc_GetVarConv             - read value from method buffer and convert reg to phy
 *
 *---------------------------------------------------------------------------------------------------------------------
 */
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
 * \brief     rba_IoExtFscDcdc_SetVarConv
 *
 *            Up to now there is a fix amount of variable parameters.
 *            Only for this parameter a conversion is possible
 *
 *            convert a value to the parameter specific register-format.
 *            and write it to the provided location
 *
 * \param     uint16    idxDcdc_u16,   e.g. 0,1,2,3,.....
 * \param     uint16    signal_u16,    e.g. RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX,...
 * \param     sint32    xPhyVal_s32,   e.g. 4512
 * \param     uint16 *  regVal_cpu16   pointer to buffer
 *
 * \return    Std_ReturnType
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_SetVarConv(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xPhyVal_s32,
    CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) regVal_cpu16
)
{
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst       = rba_IoExtFscDcdc_Pb_pcst;   /* Ptr to postbuild variant */
    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst     = xPb_pcst->xUnit_cpcap[idxDcdc_u16];

    Std_ReturnType                         xExec_b      = E_OK;
    uint16                                 locRegVal_u16 = 0;

    /* -------------------------------------------------------------------------------------------------------------- */

    switch (signal_u16)
    {
        /* ( ACT ) ---------------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX:
        {
            if (0u == ((((uint32)xPhyVal_s32) >> idxDcdc_u16) & 1uL))
            {
                /* ACT = 0 interface is realized by setting control register bit 0                                    */
                rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xAct_u8 = RBA_IOEXTFSCDCDC_CTRLREG_ACT_0;
                *regVal_cpu16 = RBA_IOEXTFSCDCDC_CTRLREG_ACT_0;
                rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xDiag_st.xPowerUpActv_u8 = RBA_IOEXTFSCDCDC_POWER_UP_DEACTV;
            }
            else
            {
                /* Temporary store last state to change diagnosis state only in case of a change                      */
                locRegVal_u16 = rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xAct_u8;
                /* ACT = 1 interface is realized by setting control register bit 0                                    */
                rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xAct_u8 = RBA_IOEXTFSCDCDC_CTRLREG_ACT_1;
                *regVal_cpu16 = RBA_IOEXTFSCDCDC_CTRLREG_ACT_1;
                /* Change diagnosis state only in case of a change                                                    */
                if (RBA_IOEXTFSCDCDC_CTRLREG_ACT_1 != locRegVal_u16)
                {
                    rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xDiag_st.xStartTimestamp_u32 = Mcu_Rb_GetSysTicks();
                    rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xDiag_st.xPowerUpActv_u8 = RBA_IOEXTFSCDCDC_POWER_UP_ACTV;
                }
            }
        }
        break;

        /* ( CHRGCURRMAX ) -------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX:
        {
            rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xChrgCurrMax_u8 =
              rba_IoExtFscSrv_MilliAmpere2Dac8Val(xPhyVal_s32, xUnit_pcst->xShunt_u16, xUnit_pcst->xGain_u16);
            *regVal_cpu16 = ((uint16)((uint16)(((uint16)rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xChrgCurrMax_u8) << 8u) &
                             0xFF00u)) | (uint16) rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xChrgCurrMin_u8;
        }
        break;

        /* ( CHRGCURRMIN ) -------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX:
        {
            rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xChrgCurrMin_u8 =
              rba_IoExtFscSrv_MilliAmpere2Dac8Val(xPhyVal_s32, xUnit_pcst->xShunt_u16, xUnit_pcst->xGain_u16);
            *regVal_cpu16 = ((uint16)((uint16) rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xChrgCurrMin_u8) &
                             ((uint16) 0x00FFu)) | ((uint16) (((uint16)rba_IoExtFscDcdc_InternalBuf_ast[idxDcdc_u16].xChrgCurrMax_u8) << 8u));
        }
        break;

        /* ( SETPNTVOLT ) --------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX:
        {
            *regVal_cpu16 = rba_IoExtFscSrv_MilliVoltBoost2Dac8Val(xPhyVal_s32);
        }
        break;

       /* ( PWMCHRGTMDEACT ) -----------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX:
        {
            locRegVal_u16 = rba_IoExtFscSrv_NanoSeconds2TimerVal(xPhyVal_s32,
                                                                 1           // fix prescaler
                                                                );
            if (locRegVal_u16 <= xUnit_pcst->xPwmTmDeActCorr_u16)
            {
              *regVal_cpu16 = 0;
            }
            else
            {
              *regVal_cpu16 = locRegVal_u16 - xUnit_pcst->xPwmTmDeActCorr_u16;
            }
        }
        break;

        /* ( PWMCHRGTMACT ) -----------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX:
        {
            locRegVal_u16 = rba_IoExtFscSrv_NanoSeconds2TimerVal(xPhyVal_s32,
                                                                 1           // fix prescaler
                                                                );
            if (locRegVal_u16 <= xUnit_pcst->xPwmTmActCorr_u16)
            {
              *regVal_cpu16 = 0;
            }
            else
            {
              *regVal_cpu16 = locRegVal_u16 - xUnit_pcst->xPwmTmActCorr_u16;
            }
        }
        break;

        /* -----------------------------------------------------------------------------------------------------------*/
        default:
        {
            rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_CONVERSION_MSK);
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARCONV, RBA_IOEXTFSCDCDC_E_PARAM_SIGNAL);
#endif

            xExec_b = E_NOT_OK;
        }
        break;
    }

    return (xExec_b);
}

/**
 **********************************************************************************************************************
 * \brief     rba_IoExtFscDcdc_GetVarConv
 *
 * \param     uint16    idxDcdc_u16,    e.g. 0,1,2,3,.....
 * \param     uint16    signal_u16,     e.g. RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX,...
 * \param     uint16    regVal_u16      e.g. 5
 * \param     sint32  * xPhyVal_cps32   pointer to buffer
 *
 * \return    uint16
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_GetVarConv(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    uint16 regVal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xPhyVal_cps32
)
{
    const rba_IoExtFscDcdc_Pb_tst          * xPb_pcst       = rba_IoExtFscDcdc_Pb_pcst;   /* Ptr to postbuild variant */
    const rba_IoExtFscDcdc_UnitC_tst       * xUnit_pcst     = xPb_pcst->xUnit_cpcap[idxDcdc_u16];
    const rba_IoExtFscDcdc_Signal_tst      * xSignal_pcst;

    uint16                                   locIdxDcdc_u16;
    sint32                                   locPhyVal_s32 = 0;
    Std_ReturnType                           xExec_b        = E_OK;

    /* -------------------------------------------------------------------------------------------------------------- */


    switch (signal_u16)
    {
        /* ( ACT ) ---------------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX:
        {
            for (locIdxDcdc_u16 = 0; locIdxDcdc_u16 < xPb_pcst->nrUnits_qu16; locIdxDcdc_u16++)
            {
                if (locIdxDcdc_u16 == idxDcdc_u16)
                {
                    /* ACT = 0 interface is realized by setting control register bit 0                                */
                    if (RBA_IOEXTFSCDCDC_CTRLREG_ACT_0 == (regVal_u16 & RBA_IOEXTFSCDCDC_CTRLREG_ACT_MSK))
                    {
                        /* MR12 RULE 10.8 VIOLATION: Loss of bit due to cast okay as no system exists with more than 30 dcdc converters */
                        locPhyVal_s32 = (sint32)(((uint32)locPhyVal_s32) & (~(1uL << locIdxDcdc_u16)));
                    }
                    else
                    {
                        /* MR12 RULE 10.8 VIOLATION: Loss of bit due to cast okay as no system exists with more than 30 dcdc converters */
                        locPhyVal_s32 = (sint32)(((uint32)locPhyVal_s32) | (1uL << locIdxDcdc_u16));
                    }
                }
                else
                {
                    /* ACT = 0 interface is realized by setting control register bit 0                                */
                    if (RBA_IOEXTFSCDCDC_CTRLREG_ACT_0 == (rba_IoExtFscDcdc_InternalBuf_ast[locIdxDcdc_u16].xAct_u8 &
                          RBA_IOEXTFSCDCDC_CTRLREG_ACT_MSK))
                    {
                        /* MR12 RULE 10.8 VIOLATION: Loss of bit due to cast okay as no system exists with more than 30 dcdc converters */
                        locPhyVal_s32 = (sint32)(((uint32)locPhyVal_s32) & (~(1uL << locIdxDcdc_u16)));
                    }
                    else
                    {
                        /* MR12 RULE 10.8 VIOLATION: Loss of bit due to cast okay as no system exists with more than 30 dcdc converters */
                        locPhyVal_s32 = (sint32)(((uint32)locPhyVal_s32) | (1uL << locIdxDcdc_u16));
                    }
                }

            }
            *xPhyVal_cps32 = locPhyVal_s32;
        }
        break;

        /* ( CHRGCURRMAX ) -------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX:
        {
            regVal_u16 = (regVal_u16 >> 8u) & 0x00FFu;
            *xPhyVal_cps32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere((uint8)regVal_u16,
                                                                xUnit_pcst->xShunt_u16,
                                                                xUnit_pcst->xGain_u16
                                                               );
        }
        break;

        /* ( CHRGCURRMIN ) -------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX:
        {
            regVal_u16 = regVal_u16 & 0x00FFu;
            *xPhyVal_cps32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere((uint8)regVal_u16,
                                                                xUnit_pcst->xShunt_u16,
                                                                xUnit_pcst->xGain_u16
                                                               );
        }
        break;

        /* ( SETPNTVOLT ) --------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX:
        {
            /* Get pointer to maximum allowed SETPNTVOLT for this unit                                                */
            xSignal_pcst = &xUnit_pcst->xSignal_pca[RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX];

            /* If SETPNTVOLT in DRAM is greater than SETPNTVOLTMAX we limit the returned value to SETPNTMAX to        */
            /* reflect the microcode behaviour. NOTE: This is done instead of load and store in microcode because     */
            /* microcode implementation may overwrite a set request.                                                  */
            if (regVal_u16 > xSignal_pcst->regVal_u16)
            {
                regVal_u16 = xSignal_pcst->regVal_u16;
            }

            *xPhyVal_cps32 = rba_IoExtFscSrv_Dac8Val2MilliVoltBoost((uint8) regVal_u16);

        }
        break;

        /* ( SETPNTVOLTMAX ) or ( DIAGBSTVOLT ) ----------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX:
        {
            *xPhyVal_cps32 = rba_IoExtFscSrv_Dac8Val2MilliVoltBoost((uint8) regVal_u16);
        }
        break;

        /* ( PWMCHRGTMDEACT ) ----------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX:
        {
            *xPhyVal_cps32 = rba_IoExtFscSrv_TimerVal2NanoSeconds(regVal_u16 + xUnit_pcst->xPwmTmDeActCorr_u16,
                                                                 1           // fix prescaler
                                                                );
        }
        break;

        /* ( PWMCHRGTMACT ) ------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX:
        {
            *xPhyVal_cps32 = rba_IoExtFscSrv_TimerVal2NanoSeconds(regVal_u16 + xUnit_pcst->xPwmTmActCorr_u16,
                                                                 1           // fix prescaler
                                                                );
        }
        break;

        /* ( BSTCURMAX1 ) or ( BSTCURMAX2 ) --------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX:
        {
            *xPhyVal_cps32 = rba_IoExtFscSrv_Dac4Val2MilliAmpereBoost((uint8)regVal_u16 ,
                                                                     xUnit_pcst->xShunt_u16
                                                                    );
        }
        break;

        /* ( PWRUPTIMEMAX ) ------------------------------------------------------------------------------------------*/
        case ((uint16)RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX):
        {
            *xPhyVal_cps32 = (sint32)regVal_u16 * 1000000;   /* Convert microseconds to nanoseconds                   */
        }
        break;

        /* ( DRVENCTRL ) or ( PWMACT ) or ( BMFTYPE ) ----------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_TOLR_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_TOLR_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_TOLR_IDX:
        {
            *xPhyVal_cps32 = (sint32)regVal_u16;
        }
        break;

        /* ( SLEWRLSON ) or ( SLEWRLSOFF ) ----------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX:
        case RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX:
        {
            if ((regVal_u16 & 0x0003u) == 0x0000u)
            {
                *xPhyVal_cps32 = 1500000;                    /* 1500000 V/ns                                           */
            }
            else if ((regVal_u16 & 0x0003u) == 0x0001u)
            {
                *xPhyVal_cps32 = 300000;                     /*  300000 V/ns                                           */
            }
            else if ((regVal_u16 & 0x0003u) == 0x0002u)
            {
                *xPhyVal_cps32 = 50000;                      /*   50000 V/ns                                           */
            }
            else if ((regVal_u16 & 0x0003u) == 0x0003u)
            {
                *xPhyVal_cps32 = 25000;                      /*   25000 V/ns                                           */
            }
            else
            {
                /* Nothing to do - should never be reached */
            }
        }
        break;

        /* ( BMFTIM ) ------------------------------------------------------------------------------------------------*/
        case RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX:
        {
            *xPhyVal_cps32 = Mfx_Div_s32u32_s32(Mfx_Mul_s32u16_s32((sint32)regVal_u16 + 1, 1000),
                 RBA_IOEXTFSCSRV_SEQUENCER_CLOCK);
        }
        break;

        /* -----------------------------------------------------------------------------------------------------------*/
        default:
        {
            rba_IoExtFscDcdc_SetErrMsk(&rba_IoExtFscDcdc_Unit_ast[idxDcdc_u16].xCErr_u16, RBA_IOEXTFSCDCDC_CERR_CONVERSION_MSK);
#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCDCDC_MODULE_ID, RBA_IOEXTFSCDCDC_INSTANCE_ID,
                                   RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARCONV, RBA_IOEXTFSCDCDC_E_PARAM_SIGNAL);
#endif

            xExec_b = E_NOT_OK;
        }
        break;
    }
    return (xExec_b);

}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

