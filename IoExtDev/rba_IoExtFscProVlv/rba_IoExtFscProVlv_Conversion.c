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

/* Own interface */
#include "rba_IoExtFscProVlv.h"
#if (!defined(RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Include rba_IoExtFscProVlv.h before */
#ifdef RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE

/* Fix point arithmetic */
#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) || \
             (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) || \
             (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Extended fix point arithmetic */
#include "efx.h"
#if (!defined(EFX_AR_RELEASE_MAJOR_VERSION) || \
             (EFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(EFX_AR_RELEASE_MINOR_VERSION) || \
             (EFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Private header files */
#include "rba_IoExtFscProVlv_Cfg_SchM.h"
#include "rba_IoExtFscProVlv_Prv.h"

/*
 **********************************************************************************************************************
 * Static Function Prototypes
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"
static uint16 rba_IoExtFscProVlv_NanoSeconds2EocVal(sint32 tiNanoSec_s32,
                                                    sint16 xEocOffset_s16,
                                                    uint8  xPrescaler_u8);
static sint32 rba_IoExtFscProVlv_EocVal2NanoSeconds(uint16 xEocVal_u16,
                                                    sint16 xEocOffset_s16,
                                                    uint8  xPrescaler_u8);
#define  RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"


/* Numerator and denominator (canceled down for 6MHz) for conversion ns->EOC */
#define RBA_IOEXTFSCPROVLV_CONVEOC_MUL  (RBA_IOEXTFSCSRV_SEQUENCER_CLOCK / 2u)
#define RBA_IOEXTFSCPROVLV_CONVEOC_DIV  (1000u / 2u)

/* Numerator and denominator for conversion EOC->ns */
#define RBA_IOEXTFSCPROVLV_CONVNS_MUL   RBA_IOEXTFSCPROVLV_CONVEOC_DIV
#define RBA_IOEXTFSCPROVLV_CONVNS_DIV   RBA_IOEXTFSCPROVLV_CONVEOC_MUL

/*!
 **********************************************************************************************************************
 * \brief Conversion from nanoseconds to End-Of-Count value, considering microcode runtime offset and prescaler
 *
 * EOC = ((Time[ns] * SeqClock[MHz]) / 1000 - Offset[ticks]) / Prescaler
 *
 *  Number of system ticks is rounded to the closer integer value.
 *  Number of timer ticks (->prescaler) is rounded up to the next integer value.
 *
 * \param [in]  tiNanoSec_s32   Time in nanoseconds
 * \param [in]  xEocOffset_s16  Microcode runtime offset in ticks
 * \param [in]  xPrescaler_u8   Counter prescaler
 *
 * \return      uint16          End-Of-Count value
 **********************************************************************************************************************
 */
static uint16 rba_IoExtFscProVlv_NanoSeconds2EocVal(sint32 tiNanoSec_s32,
                                                    sint16 xEocOffset_s16,
                                                    uint8  xPrescaler_u8)
{
    sint32 xCalc_s32;   /* Auxiliary variable for calculation */

    /* Limit input value to avoid under- and overflow */
    tiNanoSec_s32 = Mfx_Limit_s32(
        tiNanoSec_s32,
        0,
        (sint32)((MFX_MAXSINT32 / (sint32)RBA_IOEXTFSCPROVLV_CONVEOC_MUL)) -
                 (sint32)(RBA_IOEXTFSCPROVLV_CONVEOC_DIV / 2u));

    /* Calculate number of ticks and round to the closer integer value */
    xCalc_s32 = tiNanoSec_s32 * (sint32)RBA_IOEXTFSCPROVLV_CONVEOC_MUL;
    xCalc_s32 += (sint32)(RBA_IOEXTFSCPROVLV_CONVEOC_DIV / 2u);
    xCalc_s32 /= (sint32)RBA_IOEXTFSCPROVLV_CONVEOC_DIV;

    /* Consider runtime offset */
    xCalc_s32 -= (sint32)xEocOffset_s16;

    if(xPrescaler_u8 > 1)
    {
        /* Divide by prescaler and round up */
        xCalc_s32 += (sint32)xPrescaler_u8 - 1;
        xCalc_s32 /= (sint32)xPrescaler_u8;
    }

    /* Limit calculated value to uint16 and return it */
    return(Efx_TypeLimiter_s32_u16(xCalc_s32));
}

/*!
 **********************************************************************************************************************
 * \brief Conversion from End-Of-Count value to nanoseconds, considering microcode runtime offset and prescaler
 *
 * Time[ns] = ((EOC * Prescaler) + Offset[ticks]) * 1000 / SeqClock[MHz]
 *
 *  The result in nanoseconds is rounded to the closer integer value.
 *
 * \param [in]  xEocVal_u16     End-Of-Count value
 * \param [in]  xEocOffset_s16  Microcode runtime offset in ticks
 * \param [in]  xPrescaler_u8   Counter prescaler
 *
 * \return      sint32          Time in nanoseconds
 **********************************************************************************************************************
 */
static sint32 rba_IoExtFscProVlv_EocVal2NanoSeconds(uint16 xEocVal_u16,
                                                    sint16 xEocOffset_s16,
                                                    uint8  xPrescaler_u8)
{
    uint32 xCalc_u32;   /* Auxiliary variable for calculation */
    uint32 xQuot_u32;   /* Quotient */
    uint32 xRmn_u32;    /* Remainder */

    /* Convert timer ticks to system ticks */
    xCalc_u32 = xEocVal_u16 * xPrescaler_u8;

    /* Consider runtime offset and limit to 0 */
    if((sint32)xCalc_u32 > -xEocOffset_s16)
    {
        /* MISRA doesn't like                                        */
        /* xCalc_u32 = (uint32)((sint32)xCalc_u32 + xEocOffset_s16); */
        /* An intermediate sint32 variable avoids the MISRA warning. */
        sint32 xCalc_s32 = (sint32)xCalc_u32 + xEocOffset_s16;
        xCalc_u32 = (uint32)xCalc_s32;

        /* First do the division to avoid an overflow */
        xQuot_u32 = xCalc_u32 / (uint32)RBA_IOEXTFSCPROVLV_CONVNS_DIV;

        /* To compensate the rounding error of the above integer division, */
        /* calculate the contribution of the remainder to the result: */

        /* Get remainder, and do the multiplication first (overflow is excluded) */
        xRmn_u32  = xCalc_u32 - (xQuot_u32 * (uint32)RBA_IOEXTFSCPROVLV_CONVNS_DIV);
        xRmn_u32 *= (uint32)RBA_IOEXTFSCPROVLV_CONVNS_MUL;
        /* Do the division and round to the closer integer value */
        xRmn_u32 += (uint32)(RBA_IOEXTFSCPROVLV_CONVNS_DIV / 2u);
        xRmn_u32 /= (uint32)RBA_IOEXTFSCPROVLV_CONVNS_DIV;

        /* Make sure that the following multiplication and addition won't overflow uint32 */
        if(xQuot_u32 < ((MFX_MAXUINT32 / (uint32)RBA_IOEXTFSCPROVLV_CONVNS_MUL) -
                       (uint32)RBA_IOEXTFSCPROVLV_CONVNS_DIV))
        {
            /* Now do the multiplication and add the contribution of the remainder */
            xCalc_u32 = xQuot_u32 * (uint32)RBA_IOEXTFSCPROVLV_CONVNS_MUL;
            xCalc_u32 += xRmn_u32;

            /* Limit result to sint32 */
            if(xCalc_u32 > (uint32)MFX_MAXSINT32)
            {
                xCalc_u32 = MFX_MAXSINT32;
            }
        }
        else
        {
            /* Limit result to sint32 */
            xCalc_u32 = MFX_MAXSINT32;
        }
    }
    else
    {
        xCalc_u32 = 0;
    }

    return((sint32)xCalc_u32);
}

/*!
 *********************************************************************************************************************
 * \brief Convert a physical value into an internal value
 *
 * \param [in] xPhysVal_s32     Physical value
 * \param [in] CnvnRule_pcst    Pointer to conversion rule
 *
 * \return  Internal value
 *********************************************************************************************************************
 */
uint16 rba_IoExtFscProVlv_Phys2Int(sint32 xPhysVal_s32,
                                   const rba_IoExtFscProVlv_CnvnRule_tst * CnvnRule_pcst)
{
    uint16 xIntVal_u16;     /* Internal value */

    /* Check physical unit */
    switch(CnvnRule_pcst->xCnvn_en)
    {
        case RBA_IOEXTFSCPROVLV_CNVN_NS2EOC:
        {
            /* Convert nanoseconds to EOC-value */
            /* Get runtime offset and prescaler */
            sint16 xEocOffset_s16 = CnvnRule_pcst->xCnvnPara1_s16;
            uint8  xPrescaler_u8  = Efx_TypeLimiter_s32_u8(CnvnRule_pcst->xCnvnPara2_s16);
            xIntVal_u16 = rba_IoExtFscProVlv_NanoSeconds2EocVal(xPhysVal_s32, xEocOffset_s16, xPrescaler_u8);
        }
        break;
        case RBA_IOEXTFSCPROVLV_CNVN_MA2DAC:
        {
            /* Convert milliampere to DAC-value */
            /* Get values for gain and shunt */
            uint16 xGain_u16   = Efx_TypeLimiter_s32_u16(CnvnRule_pcst->xCnvnPara1_s16);
            uint16 xRshunt_u16 = Efx_TypeLimiter_s32_u16(CnvnRule_pcst->xCnvnPara2_s16);
            xIntVal_u16 = rba_IoExtFscSrv_MilliAmpere2Dac8Val(xPhysVal_s32, xRshunt_u16, xGain_u16);
        }
        break;
        case RBA_IOEXTFSCPROVLV_CNVN_NONE:
        default:
        {
            /* No conversion -> return value 1:1, limited to uint16 */
            xIntVal_u16 = Efx_TypeLimiter_s32_u16(xPhysVal_s32);
        }
        break;
    }
    return(xIntVal_u16);
}

/*!
 *********************************************************************************************************************
 * \brief Convert an internal value into a physical value
 *
 * \param [in] xIntVal_u16      Internal value
 * \param [in] CnvnRule_pcst    Pointer to conversion rule
 *
 * \return  physical value
 *********************************************************************************************************************
 */
sint32 rba_IoExtFscProVlv_Int2Phys(uint16 xIntVal_u16,
                                   const rba_IoExtFscProVlv_CnvnRule_tst * CnvnRule_pcst)
{
    sint32 xPhysVal_s32;    /* Physical value */

    /* Check physical unit */
    switch(CnvnRule_pcst->xCnvn_en)
    {
        case RBA_IOEXTFSCPROVLV_CNVN_NS2EOC:
        {
            /* Convert EOC-value to nanoseconds */
            /* Get runtime offset and prescaler */
            sint16 xEocOffset_s16 = CnvnRule_pcst->xCnvnPara1_s16;
            uint8  xPrescaler_u8  = Efx_TypeLimiter_s32_u8(CnvnRule_pcst->xCnvnPara2_s16);
            xPhysVal_s32 = rba_IoExtFscProVlv_EocVal2NanoSeconds(xIntVal_u16, xEocOffset_s16, xPrescaler_u8);
        }
        break;
        case RBA_IOEXTFSCPROVLV_CNVN_MA2DAC:
        {
            /* Convert DAC-value to milliampere */
            /* Get values for gain and shunt */
            uint16 xGain_u16   = Efx_TypeLimiter_s32_u16(CnvnRule_pcst->xCnvnPara1_s16);
            uint16 xRshunt_u16 = Efx_TypeLimiter_s32_u16(CnvnRule_pcst->xCnvnPara2_s16);
            uint8  xDacVal_u8  = Efx_TypeLimiter_u32_u8(xIntVal_u16);
            xPhysVal_s32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere(xDacVal_u8, xRshunt_u16, xGain_u16);
        }
        break;
        case RBA_IOEXTFSCPROVLV_CNVN_NONE:
        default:
        {
            /* No conversion -> return value 1:1 */
            xPhysVal_s32 = (sint32)xIntVal_u16;
        }
        break;
    }
    return(xPhysVal_s32);
}

/*!
 *********************************************************************************************************************
 * \brief Get physical values of the measurement data for the given signal.
 *
 * \param [in]  idxSig_u8       Signal index
 * \param [out] xMeasmtPhys_pst Destination pointer to physical values
 *
 * \return      void
 *********************************************************************************************************************
 */
void rba_IoExtFscProVlv_MeasmtGetPhys(uint8 idxSig_u8, rba_IoExtFscProVlv_EdgeMeasurement_tst * xMeasmtPhys_pst)
{

    rba_IoExtFscProVlv_MeasmtHndlr_tst    * MeasmtHndlr_pst;    /* Pointer to data of measurement handler */
    const rba_IoExtFscProVlv_CnvnRule_tst * CnvnRuleCur_pcst;   /* Pointer to conversion rule for currents */

    uint16  dataCurMaxFall_u16; /* Upper current level of falling current */
    uint16  dataCurMaxRise_u16; /* Upper current level of rising current */
    uint16  dataCurMin_u16;     /* Lower current level for falling and rising current */
    uint16  dataTiFwEoc_u16;    /* End-Of-Count value of additional freewheeling time */
    uint16  dataTiFall_u16;     /* Measured duration of falling current */
    uint16  dataTiRise_u16;     /* Measured duration of rising current */
    boolean stNewData_b;        /* Flag for new measurement data */

    /* Get measurement data of given signal atomically from internal buffer */
    MeasmtHndlr_pst = &(rba_IoExtFscProVlv_MeasmtHndlr_ast[idxSig_u8]);
    SchM_Enter_rba_IoExtFscProVlv_IntMeasmtBuf();
    /* Only read new data */
    stNewData_b = MeasmtHndlr_pst->stNewData_b;
    if(stNewData_b)
    {
        dataCurMaxFall_u16 = MeasmtHndlr_pst->Data_st.dataCurMaxFallRise_u16;
        dataCurMin_u16     = MeasmtHndlr_pst->Data_st.dataTiFwEocCurMin_u16;
        dataTiFall_u16     = MeasmtHndlr_pst->Data_st.dataTiFall_u16;
        dataTiRise_u16     = MeasmtHndlr_pst->Data_st.dataTiRise_u16;

        /* Reset new-data flag */
        MeasmtHndlr_pst->stNewData_b = FALSE;
    }
    SchM_Exit_rba_IoExtFscProVlv_IntMeasmtBuf();

    /* Only process new data */
    if(stNewData_b)
    {
        /* Rip data from split DRAM cells */
        dataCurMaxRise_u16 = dataCurMaxFall_u16 >> 8u;
        dataCurMaxFall_u16 &= 0x00FFu;
        dataTiFwEoc_u16    = dataCurMin_u16 >> 8u;
        dataCurMin_u16     &= 0x00FFu;

        /* Get conversion rule for currents */
        CnvnRuleCur_pcst = rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_IMAXFALL);

        /* Convert internal values of falling edge to physical values and store them at destination */
        xMeasmtPhys_pst[0].edgeType_en          = RBA_IOEXTFSCPROVLV_EDGE_FALLING;
        xMeasmtPhys_pst[0].iHi_s32              = rba_IoExtFscProVlv_Int2Phys(dataCurMaxFall_u16, CnvnRuleCur_pcst);
        xMeasmtPhys_pst[0].iLo_s32              = rba_IoExtFscProVlv_Int2Phys(dataCurMin_u16,     CnvnRuleCur_pcst);
        xMeasmtPhys_pst[0].tiFreeWheelingLo_u32 = (uint32)rba_IoExtFscProVlv_Int2Phys(dataTiFwEoc_u16,
                                                  rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8,
                                                                                 RBA_IOEXTFSCPROVLV_PARA_IDX_TIFW));
        xMeasmtPhys_pst[0].tiDelta_u32          = (uint32)rba_IoExtFscProVlv_Int2Phys(dataTiFall_u16,
                                                  rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8,
                                                                                 RBA_IOEXTFSCPROVLV_PARA_IDX_TIFALL));

        /* Convert internal values of rising edge to physical values and store them at destination */
        xMeasmtPhys_pst[1].edgeType_en          = RBA_IOEXTFSCPROVLV_EDGE_RISING;
        xMeasmtPhys_pst[1].iHi_s32              = rba_IoExtFscProVlv_Int2Phys(dataCurMaxRise_u16, CnvnRuleCur_pcst);
        xMeasmtPhys_pst[1].iLo_s32              = xMeasmtPhys_pst[0].iLo_s32;
        xMeasmtPhys_pst[1].tiFreeWheelingLo_u32 = xMeasmtPhys_pst[0].tiFreeWheelingLo_u32;
        xMeasmtPhys_pst[1].tiDelta_u32          = (uint32)rba_IoExtFscProVlv_Int2Phys(dataTiRise_u16,
                                                  rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8,
                                                                                 RBA_IOEXTFSCPROVLV_PARA_IDX_TIRISE));
    }
    else
    {
        /* There are no new data */
        xMeasmtPhys_pst[0].edgeType_en = RBA_IOEXTFSCPROVLV_EDGE_NO_DATA;
        xMeasmtPhys_pst[1].edgeType_en = RBA_IOEXTFSCPROVLV_EDGE_NO_DATA;
    }
}

/*!
 *********************************************************************************************************************
 * \brief Convert physical values of a data set into internal values
 *
 * \param [in]  idxSig_u8       Signal index
 * \param [in]  xDSetInt_pcst   Source pointer to internal values
 * \param [out] xDSetPhys_pst   Destination pointer to physical values
 *
 * \return      void
 *********************************************************************************************************************
 */
void rba_IoExtFscProVlv_DSetInt2Phys(uint8 idxSig_u8,
                                     const rba_IoExtFscProVlv_DSetInt_tst* xDSetInt_pcst,
                                     rba_IoExtFscProVlv_DSetPhys_tst* xDSetPhys_pst)
{
    /* Get 8-bit data from split DRAM cells */
    uint16 dataCurHi_u16 = (xDSetInt_pcst->dataCurHi_u16 & 0x00FFu);
    uint16 dataCurLo_u16 = (xDSetInt_pcst->dataTiFwCurLo_u16 & 0x00FFu);
    uint16 dataTiFw_u16  = (xDSetInt_pcst->dataTiFwCurLo_u16 & 0xFF00u) >> 8u;

    /* Get conversion rule for currents */
    const rba_IoExtFscProVlv_CnvnRule_tst* CnvnRuleCur_pcst =
        rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_CURH);


    /* Convert internal values to physical values and store them at destination */
    xDSetPhys_pst->iHigh_s32   = rba_IoExtFscProVlv_Int2Phys(dataCurHi_u16, CnvnRuleCur_pcst);
    xDSetPhys_pst->iLow_s32    = rba_IoExtFscProVlv_Int2Phys(dataCurLo_u16, CnvnRuleCur_pcst);
    xDSetPhys_pst->tiFw_s32    = rba_IoExtFscProVlv_Int2Phys(dataTiFw_u16,
                                 rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_FWLNGTH));
    xDSetPhys_pst->tiLhOff_s32 = rba_IoExtFscProVlv_Int2Phys(xDSetInt_pcst->dataLhOff_u16,
                                 rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_LHOFF));
    xDSetPhys_pst->tiLhOn_s32  = rba_IoExtFscProVlv_Int2Phys(xDSetInt_pcst->dataLhOn_u16,
                                 rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_LHON));
}


/*!
 *********************************************************************************************************************
 * \brief Convert internal values of a data set into physical values
 *
 * \param [in]  idxSig_u8       Signal index
 * \param [in]  xDSetPhys_pcst  Source pointer to physical values
 * \param [out] xDSetInt_pst    Destination pointer for internal values
 *
 * \return      void
 *********************************************************************************************************************
 */
void rba_IoExtFscProVlv_DSetPhys2Int(uint8 idxSig_u8,
                                     const rba_IoExtFscProVlv_DSetPhys_tst* xDSetPhys_pcst,
                                     rba_IoExtFscProVlv_DSetInt_tst* xDSetInt_pst)
{
    uint16 dataTiFwCurLo_u16;   /* Data for the split DRAM cell containing add. freewheeling time and lower current */

    /* Get conversion rule for currents */
    const rba_IoExtFscProVlv_CnvnRule_tst* CnvnRuleCur_pcst =
        rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_CURH);

    /* Convert additional freewheeling time, limit the result to uint8 and store it in high byte */
    dataTiFwCurLo_u16 = rba_IoExtFscProVlv_Phys2Int(xDSetPhys_pcst->tiFw_s32,
                        rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_FWLNGTH));
    dataTiFwCurLo_u16 = Mfx_Limit_u16(dataTiFwCurLo_u16, 0u, 0x00FFu);
    dataTiFwCurLo_u16 <<= 8u;

    /* Convert lower current level and store it in low byte */
    dataTiFwCurLo_u16 |= rba_IoExtFscProVlv_Phys2Int(xDSetPhys_pcst->iLow_s32, CnvnRuleCur_pcst);

    /* Convert physical data into internal data and store them at destination */
    xDSetInt_pst->dataCurHi_u16     = rba_IoExtFscProVlv_Phys2Int(xDSetPhys_pcst->iHigh_s32, CnvnRuleCur_pcst);
    xDSetInt_pst->dataTiFwCurLo_u16 = dataTiFwCurLo_u16;
    xDSetInt_pst->dataLhOff_u16     = rba_IoExtFscProVlv_Phys2Int(xDSetPhys_pcst->tiLhOff_s32,
                                      rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_LHOFF));
    xDSetInt_pst->dataLhOn_u16      = rba_IoExtFscProVlv_Phys2Int(xDSetPhys_pcst->tiLhOn_s32,
                                      rba_IoExtFscProVlv_GetCnvnRule(idxSig_u8, RBA_IOEXTFSCPROVLV_PARA_IDX_LHON));
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
