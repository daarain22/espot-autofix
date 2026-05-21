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

#include "rba_IoExtFscQcv.h"

#if((defined RBA_IOEXTFSCQCV_DEF_MAXNOFSIG) && (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 0))
/*
 ***************************************************************************************************
 *  SPI buffer definition.
 *
 *  The following SPI buffers will be setup and initialized:
 *
 *  - rba_IoExtFscQcv_SpiInit_x_ast
 *  - rba_IoExtFscQcv_SpiRdDSetN_ast, rba_IoExtFscQcv_SpiRdDSetRB_ast, rba_IoExtFscQcv_SpiRdDSetRC_ast
 *  - rba_IoExtFscQcv_SpiRdDiag_ast
 *  - rba_IoExtFscQcv_SpiRdPara_ast, rba_IoExtFscQcv_SpiWrPara_ast
 *  - rba_IoExtFscQcv_SpiRdStatusReg_ast
 *  - rba_IoExtFscQcv_SpiWrDSetN_ast, rba_IoExtFscQcv_SpiWrDSetRB_ast, rba_IoExtFscQcv_SpiWrDSetRC_ast
 *  - rba_IoExtFscQcv_SpiWrDiag_ast
 *  - rba_IoExtFscQcv_SpiInit_x_cast
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
/* SPI initialisation buffer for DGDI-S data RAM, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_SpiInitHex_tun            rba_IoExtFscQcv_SpiInitHex_aun[1];
/* SPI buffer for reading the Normal DataSet, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_DSetNormalHex_tst         rba_IoExtFscQcv_SpiRdDSetN_ast[1];
/* SPI buffer for reading the Recap Hex DataSet, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_DSetRecapHex_tun          rba_IoExtFscQcv_SpiRdDSetR_aun[1];
/* SPI buffer for reading the diagnosis data, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_RdWrDiag_tst              rba_IoExtFscQcv_SpiRdDiag_ast[1];
/* SPI buffer for reading a parameter, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_RdWrPara_tst              rba_IoExtFscQcv_SpiRdPara_ast[1];
/* SPI buffer for reading the DGDI-S status register, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_RdStatusReg_tst           rba_IoExtFscQcv_SpiRdStatusReg_ast[1];
/* SPI buffer for writing the Normal DataSet, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_DSetNormalHex_tst         rba_IoExtFscQcv_SpiWrDSetN_ast[1];
/* SPI buffer for writing the Recap Hex DataSet, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_DSetRecapHex_tun          rba_IoExtFscQcv_SpiWrDSetR_aun[1];
/* SPI buffer for writing the diagnosis data, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_RdWrDiag_tst              rba_IoExtFscQcv_SpiWrDiag_ast[1];
/* SPI buffer for writing a parameter, LCS-reused and indexed signal specificly */
rba_IoExtFscQcv_RdWrPara_tst              rba_IoExtFscQcv_SpiWrPara_ast[1];

#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"


/*
 ***************************************************************************************************
 *  constant value definition.
 *  - rba_IoExtFscQcv_ConstData_x_cast
 *  - rba_IoExtFscQcv_Pb_cast
 *  - rba_IoExtFscQcv_ConfigSet_x
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
/* signal specific const variable for constant data, indexed by LCS number */
const rba_IoExtFscQcv_ConstData_tst       rba_IoExtFscQcv_ConstData_cast[1] = 
{
    {
        RBA_IOEXTFSCQCV_ACMODE_BIMP,                        // acMode
        11,                                                 // adrDiagBegin
        84,                                                 // tacScBat1_curRiseTimMaxHS
        84,                                                 // tacScBat1_curRiseTimMaxLS
        84,                                                 // tacScBat1_curRiseTimMinHS
        90,                                                 // tacScGnd1_voltRisTim
        0,                                                  // tacScGnd2_voltFallTim
        1                                                   // tprescl
    }
};
/* Const SPI initialisation buffer data, indexed by LCS number */
const rba_IoExtFscQcv_InitSpiBuf_tun      rba_IoExtFscQcv_InitSpiBufHex_caun[1] = 
{
    {
        .bimp = {
                    30057,                                  // hcurh_hcurl
                    54460,                                  // pcurh_pcurl
                    2997,                                   // pslngth
                    117,                                    // pwm1ht
                    116,                                    // pwm2ht
                    598,                                    // pwm3ht
                    4198,                                   // fwlngth
                    3597                                    // sdlngth
                }, 
    }
};
/* variable for constant data from FscSrv, CS specific and indexed by signal */
const rba_IoExtFscQcv_ForeignData_tst     rba_IoExtFscQcv_ForeignData_4Cyl_cast[1] = 
{
    {
        RBA_IOEXTFSCSRV_DRAMBASE_QCV_DEV0CH2_4Cyl,          // adrBase
        RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ0_CH2,        // adrStatusReg
        RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDIAG,            // methodIdRdDiag
        RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDSTATUSREG,       // methodIdRdStatus
        RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDIAG             // methodIdWrDiag
    }
};

/* root for postbuild dataset */
const rba_IoExtFscQcv_Pb_tst rba_IoExtFscQcv_Pb_cast[1] = 
{
    /* PBSet _4Cyl optimized into _Lcs0 */
    {
        1,
        rba_IoExtFscQcv_IntFuncPtr_Lcs0_cast,
        &rba_IoExtFscQcv_ConstData_cast[0],
        rba_IoExtFscQcv_ForeignData_4Cyl_cast,
        &rba_IoExtFscQcv_ConvertCopy_Lcs0
    }
};
const rba_IoExtFscQcv_ConfigType rba_IoExtFscQcv_ConfigSet_4Cyl = rba_IoExtFscQcv_ConfigSet_4Cyl_en;

#define  RBA_IOEXTFSCQCV_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"


/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_SetStartRegCallBack_x
 *
 * This function is called from the SRV when the SPI communication is finished.
 * It will process possible errors and write the converted vaule to the user adress.
 *
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
static struct
{
    uint16 idx_u16;
    sint32 value_s32;
} rba_IoExtFscQcv_SetStartMethodStatus_st = {0, 0};
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
static void rba_IoExtFscQcv_SetStartRegCallBack_Lcs0(void);
static void rba_IoExtFscQcv_SetStartRegCallBack_Lcs0(void)
{
    uint32 xError_u32;
    switch (rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16)
    {
        case 0u:
            /* check errors of previous communication */
            if ((rba_IoExtFscSrv_WRStartRegError(0, 2, &xError_u32) != E_OK) || 
                (xError_u32 != 0u))
            {
                rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPITX);
            }
            rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16 = 0;
            break;
        default:
            /* store the error and reset the state machine */
            rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_STARTREG);
            rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16 = 0;
            break;
    }
}


#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"


/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_SetStartRegFunc_x
 *
 * This function writes the content of the start register according to the parameter.
 *
 * \param           value_s32       Value for ACT
 * \return          Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
static Std_ReturnType rba_IoExtFscQcv_SetStartRegFunc_Lcs0(sint32 value_s32);
static Std_ReturnType rba_IoExtFscQcv_SetStartRegFunc_Lcs0(sint32 value_s32)
{
    uint16 xValue_u16 = 0;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) > 0uL) &&
        (rba_IoExtFscQcv_SetStartMethodStatus_st.idx_u16 == 0))
    {
        /* determine the register value */
        /* store the value_s32 */
        rba_IoExtFscQcv_SetStartMethodStatus_st.value_s32 = value_s32;

        if (((uint32) value_s32 & 0x00000001u) != 0u)
        {
            xValue_u16 |= 0x0010u;
        }

        /* return the result of the SRV service */
        returnVal_u8 = rba_IoExtFscSrv_WRStartReg(0, 2, xValue_u16, 0x0010u, &rba_IoExtFscQcv_SetStartRegCallBack_Lcs0);
    }

    if (returnVal_u8 == E_NOT_OK)
    {
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
    }

    return returnVal_u8;
}


#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"


/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetStartRegFunc_x
 *
 * This function reads the content of the start register from SRV and retruns it QCV-
 * specificly.
 *
 * \param           sint32 *        destination pointer
 * \return          Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
static Std_ReturnType rba_IoExtFscQcv_GetStartRegFunc_Lcs0(sint32 * dest_ps32);
static Std_ReturnType rba_IoExtFscQcv_GetStartRegFunc_Lcs0(sint32 * dest_ps32)
{
    /* create local variable */
    uint32 destMask_u32 = 0;
    uint16 startReg_u16;

    /* check sequencer 0 of DEV0CH2*/
    if ((rba_IoExtFscSrv_RDStartReg(0, 2, &startReg_u16) == E_OK) && 
        ((startReg_u16 & 0x0010u) > 0u))
    {
        destMask_u32 |= 0x00000001uL;
    }

    *dest_ps32 = (sint32) destMask_u32;
    return E_OK;
}


#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"


/*
 ***************************************************************************************************
 *  rba_IoExtFscQcv_ConvertCopy_x
 *
 *  Converts the different data from phys to hex and vice versa
 *  and writes it to the destination pointer
 *
 *  \param          mode_en         conversion mode
 *  \param          source_pv       source pointer the data shall be taken from
 *  \param          dest_pv         destinatioon pointer the data shall be written to
 *  \return         Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
Std_ReturnType rba_IoExtFscQcv_ConvertCopy_Lcs0(rba_IoExtFscQcv_ConvMode_ten mode_en, const void * const source_pv, void * const dest_pv)
{
    switch (mode_en)
    {
        case RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALHEX_DSETNORMALPHYS:
            /* convert element hcurh */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetNormalPhys_tst * const) dest_pv) -> hcurh_s32 = 
               (rba_IoExtFscSrv_Dac8Val2MilliAmpere((uint8)(((const rba_IoExtFscQcv_DSetNormalHex_tst * const) source_pv) -> hcurh_hcurl_u16 >> 8u) + 0, 15, 19250));
            /* convert to element hcurl */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetNormalPhys_tst * const) dest_pv) -> hcurl_s32 = 
               (rba_IoExtFscSrv_Dac8Val2MilliAmpere((uint8)(((const rba_IoExtFscQcv_DSetNormalHex_tst * const) source_pv) -> hcurh_hcurl_u16 & 0x00FFu) + 0, 15, 19250));
            /* convert element pcurh */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetNormalPhys_tst * const) dest_pv) -> pcurh_s32 = 
               (rba_IoExtFscSrv_Dac8Val2MilliAmpere((uint8)(((const rba_IoExtFscQcv_DSetNormalHex_tst * const) source_pv) -> pcurh_pcurl_u16 >> 8u) + 0, 15, 19250));
            /* convert to element pcurl */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetNormalPhys_tst * const) dest_pv) -> pcurl_s32 = 
               (rba_IoExtFscSrv_Dac8Val2MilliAmpere((uint8)(((const rba_IoExtFscQcv_DSetNormalHex_tst * const) source_pv) -> pcurh_pcurl_u16 & 0x00FFu) + 0, 15, 19250));
            break;
        case RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALPHYS_DSETNORMALHEX:
            /* convert element hcurh_hcurl */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetNormalHex_tst * const) dest_pv) -> hcurh_hcurl_u16 = 
                /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary, the shifting is fine unit16 = ((uint8 << 8) | uint8) */
                ((uint16)((uint16)rba_IoExtFscSrv_MilliAmpere2Dac8Val(((const rba_IoExtFscQcv_DSetNormalPhys_tst * const) source_pv) -> hcurh_s32, 15, 19250) << 8u) |
                /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
                ((uint16)rba_IoExtFscSrv_MilliAmpere2Dac8Val(((const rba_IoExtFscQcv_DSetNormalPhys_tst * const) source_pv) -> hcurl_s32, 15, 19250)));
            /* convert element pcurh_pcurl */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetNormalHex_tst * const) dest_pv) -> pcurh_pcurl_u16 = 
                /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary, the shifting is fine unit16 = ((uint8 << 8) | uint8) */
                ((uint16)((uint16)rba_IoExtFscSrv_MilliAmpere2Dac8Val(((const rba_IoExtFscQcv_DSetNormalPhys_tst * const) source_pv) -> pcurh_s32, 15, 19250) << 8u) |
                /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
                ((uint16)rba_IoExtFscSrv_MilliAmpere2Dac8Val(((const rba_IoExtFscQcv_DSetNormalPhys_tst * const) source_pv) -> pcurl_s32, 15, 19250)));
            break;
        case RBA_IOEXTFSCQCV_CONVMODE_DSETRECAPBIMPPHYS_DSETRECAPHEX:
            /* convert element pslngth */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pslngth_u16 = 
               (rba_IoExtFscSrv_NanoSeconds2TimerVal(((const rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) source_pv) -> pslngth_s32, 1));
            /* prevent parameter from undergoing runtime correction*/
            if (((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pslngth_u16 < 3)
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pslngth_u16 = 0;
            }
            else
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pslngth_u16 -= 3;
            }
            /* convert element pwm1ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm1ht_u16 = 
               (rba_IoExtFscSrv_NanoSeconds2TimerVal(((const rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) source_pv) -> pwm1ht_s32, 1));
            /* prevent parameter overflow */
            if (((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm1ht_u16 > 745)
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm1ht_u16 = 745;
            }
            /* prevent parameter from undergoing runtime correction*/
            if (((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm1ht_u16 < 3)
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm1ht_u16 = 0;
            }
            else
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm1ht_u16 -= 3;
            }
            /* convert element pwm2ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm2ht_u16 = 
               (rba_IoExtFscSrv_NanoSeconds2TimerVal(((const rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) source_pv) -> pwm2ht_s32, 1));
            /* prevent parameter overflow */
            if (((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm2ht_u16 > 744)
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm2ht_u16 = 744;
            }
            /* prevent parameter from undergoing runtime correction*/
            if (((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm2ht_u16 < 4)
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm2ht_u16 = 0;
            }
            else
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm2ht_u16 -= 4;
            }
            /* convert element pwm3ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm3ht_u16 = 
               (rba_IoExtFscSrv_NanoSeconds2TimerVal(((const rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) source_pv) -> pwm3ht_s32, 1));
            /* prevent parameter overflow */
            if (((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm3ht_u16 > 746)
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm3ht_u16 = 746;
            }
            /* prevent parameter from undergoing runtime correction*/
            if (((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm3ht_u16 < 2)
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm3ht_u16 = 0;
            }
            else
            {
                ((rba_IoExtFscQcv_DSetRecapHex_tun * const) dest_pv) -> bimp.pwm3ht_u16 -= 2;
            }
            break;
        case RBA_IOEXTFSCQCV_CONVMODE_DSETRECAPHEX_DSETRECAPBIMPPHYS:
            /* convert element pslngth */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) dest_pv) -> pslngth_s32 = 
               (rba_IoExtFscSrv_TimerVal2NanoSeconds(((const rba_IoExtFscQcv_DSetRecapHex_tun * const) source_pv) -> bimp.pslngth_u16 + 3, 1));
            /* convert element pwm1ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) dest_pv) -> pwm1ht_s32 = 
               (rba_IoExtFscSrv_TimerVal2NanoSeconds(((const rba_IoExtFscQcv_DSetRecapHex_tun * const) source_pv) -> bimp.pwm1ht_u16 + 3, 1));
            /* convert element pwm2ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) dest_pv) -> pwm2ht_s32 = 
               (rba_IoExtFscSrv_TimerVal2NanoSeconds(((const rba_IoExtFscQcv_DSetRecapHex_tun * const) source_pv) -> bimp.pwm2ht_u16 + 4, 1));
            /* convert element pwm3ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_DSetRecapBimpPhys_tst * const) dest_pv) -> pwm3ht_s32 = 
               (rba_IoExtFscSrv_TimerVal2NanoSeconds(((const rba_IoExtFscQcv_DSetRecapHex_tun * const) source_pv) -> bimp.pwm3ht_u16 + 2, 1));
            break;
        case RBA_IOEXTFSCQCV_CONVMODE_INITSPIBUF_SPIINITHEX:
            /* convert element fwlngth */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.fwlngth_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.fwlngth_u16));
            /* convert element hcurh_hcurl */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.hcurh_hcurl_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.hcurh_hcurl_u16));
            /* convert element pcurh_pcurl */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.pcurh_pcurl_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.pcurh_pcurl_u16));
            /* convert element pslngth */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.pslngth_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.pslngth_u16));
            /* convert element pwm1ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.pwm1ht_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.pwm1ht_u16));
            /* convert element pwm2ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.pwm2ht_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.pwm2ht_u16));
            /* convert element pwm3ht */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.pwm3ht_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.pwm3ht_u16));
            /* convert element sdlngth */
            /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
            ((rba_IoExtFscQcv_SpiInitHex_tun * const) dest_pv) -> bimp.sdlngth_u16 = 
               ((((const rba_IoExtFscQcv_InitSpiBuf_tun * const) source_pv) -> bimp.sdlngth_u16));
            break;
        default:
            return E_NOT_OK;
            break;
    }
    return E_OK;
}

#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

/*
 ***************************************************************************************************
 *  generate interface function snippets
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
/* interface functions for signal ACT */
static Std_ReturnType rba_IoExtFscQcv_GetVar_ACT_Lcs0 (sint32 * dest_ps32);
static Std_ReturnType rba_IoExtFscQcv_GetVar_ACT_Lcs0 (sint32 * dest_ps32)
{
    return ((rba_IoExtFscQcv_GetStartRegFunc_Lcs0(dest_ps32)));
}
static Std_ReturnType rba_IoExtFscQcv_SetVar_ACT_Lcs0 (sint32 value_s32);
static Std_ReturnType rba_IoExtFscQcv_SetVar_ACT_Lcs0 (sint32 value_s32)
{
    return ((rba_IoExtFscQcv_SetStartRegFunc_Lcs0(value_s32)));
}

/* interface functions for signal CERR_0 */
static Std_ReturnType rba_IoExtFscQcv_GetDiag_CERR0_Lcs0 (uint32 * dest_pu32);
static Std_ReturnType rba_IoExtFscQcv_GetDiag_CERR0_Lcs0 (uint32 * dest_pu32)
{
    return (rba_IoExtFscQcv_GetCErrFunc(0, dest_pu32));
}

/* interface functions for signal CURR_TOLR */
static Std_ReturnType rba_IoExtFscQcv_GetConfig_CURR_TOLR_Lcs0 (sint32 * dest_ps32);
static Std_ReturnType rba_IoExtFscQcv_GetConfig_CURR_TOLR_Lcs0 (sint32 * dest_ps32)
{
    * dest_ps32 = 33;
    return (E_OK);
}

/* interface functions for signal DIAG_0 */
static Std_ReturnType rba_IoExtFscQcv_GetDiag_DIAG0_Lcs0 (uint32 * dest_pu32);
static Std_ReturnType rba_IoExtFscQcv_GetDiag_DIAG0_Lcs0 (uint32 * dest_pu32)
{
    return (rba_IoExtFscQcv_GetDiagFunc(0, dest_pu32));
}

/* interface functions for signal DSET_NORM_0 */
static Std_ReturnType rba_IoExtFscQcv_GetDSet_Normal0_Lcs0 (void * dest_pst);
static Std_ReturnType rba_IoExtFscQcv_GetDSet_Normal0_Lcs0 (void * dest_pst)
{
    /* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */
    return (rba_IoExtFscQcv_GetDSetNFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETN, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 0), (rba_IoExtFscQcv_DSetNormalPhys_tst *) dest_pst, NULL_PTR));
}
static Std_ReturnType rba_IoExtFscQcv_InitDSet_Normal0_Lcs0 (const void * source_pst);
static Std_ReturnType rba_IoExtFscQcv_InitDSet_Normal0_Lcs0 (const void * source_pst)
{
    Std_ReturnType returnVal_u8 = E_OK;
    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) > 0uL) &&
        ((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) == 0uL))
    {
        /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
        returnVal_u8 = rba_IoExtFscQcv_ConvertCopy_Lcs0(RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALPHYS_DSETNORMALHEX, (const rba_IoExtFscQcv_DSetNormalPhys_tst *) source_pst, &rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.hcurh_hcurl_u16);
    }
    else
    {
        returnVal_u8 = E_NOT_OK;
    }
    return (returnVal_u8);
}
static Std_ReturnType rba_IoExtFscQcv_SetDSet_Normal0_Lcs0 (const void * source_pst);
static Std_ReturnType rba_IoExtFscQcv_SetDSet_Normal0_Lcs0 (const void * source_pst)
{
    /* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */
    return (rba_IoExtFscQcv_SetDSetNFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETN, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 0), (const rba_IoExtFscQcv_DSetNormalPhys_tst *) source_pst, NULL_PTR));
}

/* interface functions for signal DSET_RECAP_0 */
static Std_ReturnType rba_IoExtFscQcv_GetDSet_Recap0_Lcs0 (void * dest_pst);
static Std_ReturnType rba_IoExtFscQcv_GetDSet_Recap0_Lcs0 (void * dest_pst)
{
    /* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */
    return (rba_IoExtFscQcv_GetDSetRBFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETR, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 2), (rba_IoExtFscQcv_DSetRecapBimpPhys_tst *) dest_pst, NULL_PTR));
}
static Std_ReturnType rba_IoExtFscQcv_InitDSet_Recap0_Lcs0 (const void * source_pst);
static Std_ReturnType rba_IoExtFscQcv_InitDSet_Recap0_Lcs0 (const void * source_pst)
{
    Std_ReturnType returnVal_u8 = E_OK;
    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) > 0uL) &&
        ((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) == 0uL))
    {
        /* MR12 RULE 11.5 VIOLATION: the void to something cast is necessary */
        returnVal_u8 = rba_IoExtFscQcv_ConvertCopy_Lcs0(RBA_IOEXTFSCQCV_CONVMODE_DSETRECAPBIMPPHYS_DSETRECAPHEX, (const rba_IoExtFscQcv_DSetRecapBimpPhys_tst *) source_pst, &rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.pslngth_u16);
    }
    else
    {
        returnVal_u8 = E_NOT_OK;
    }
    return (returnVal_u8);
}
static Std_ReturnType rba_IoExtFscQcv_SetDSet_Recap0_Lcs0 (const void * source_pst);
static Std_ReturnType rba_IoExtFscQcv_SetDSet_Recap0_Lcs0 (const void * source_pst)
{
    /* MR12 RULE 11.5 VIOLATION: the something to void cast is necessary */
    return (rba_IoExtFscQcv_SetDSetRBFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETR, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 2), (const rba_IoExtFscQcv_DSetRecapBimpPhys_tst *) source_pst, NULL_PTR));
}

/* interface functions for signal FWLNGTH */
static Std_ReturnType rba_IoExtFscQcv_GetVar_FWLNGTH_Lcs0 (sint32 * dest_ps32);
static Std_ReturnType rba_IoExtFscQcv_GetVar_FWLNGTH_Lcs0 (sint32 * dest_ps32)
{
    return (rba_IoExtFscQcv_GetVarFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDPARA, RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB2, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 6), dest_ps32, NULL_PTR));
}
static Std_ReturnType rba_IoExtFscQcv_InitVar_FWLNGTH_Lcs0 (sint32 value_s32);
static Std_ReturnType rba_IoExtFscQcv_InitVar_FWLNGTH_Lcs0 (sint32 value_s32)
{
    Std_ReturnType returnVal_u8 = E_OK;
    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) > 0uL) &&
        ((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) == 0uL))
    {
        rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.fwlngth_u16 = rba_IoExtFscSrv_NanoSeconds2TimerVal(value_s32, 1);
        if (rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.fwlngth_u16 < 2)
        {
            rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.fwlngth_u16 = 0;
        }
        else
        {
            rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.fwlngth_u16 -= 2;
        }
    }
    else
    {
        returnVal_u8 = E_NOT_OK;
    }
    return (returnVal_u8);
}
static Std_ReturnType rba_IoExtFscQcv_SetVar_FWLNGTH_Lcs0 (sint32 value_s32);
static Std_ReturnType rba_IoExtFscQcv_SetVar_FWLNGTH_Lcs0 (sint32 value_s32)
{
    return (rba_IoExtFscQcv_SetVarFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRPARA, RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB2, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 6), value_s32, NULL_PTR));
}

/* interface functions for signal PRETIM */
static Std_ReturnType rba_IoExtFscQcv_GetConfig_PRETIM_Lcs0 (sint32 * dest_ps32);
static Std_ReturnType rba_IoExtFscQcv_GetConfig_PRETIM_Lcs0 (sint32 * dest_ps32)
{
    * dest_ps32 = 8;
    return (E_OK);
}

/* interface functions for signal SDLNGTH */
static Std_ReturnType rba_IoExtFscQcv_GetVar_SDLNGTH_Lcs0 (sint32 * dest_ps32);
static Std_ReturnType rba_IoExtFscQcv_GetVar_SDLNGTH_Lcs0 (sint32 * dest_ps32)
{
    return (rba_IoExtFscQcv_GetVarFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDPARA, RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB3, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 7), dest_ps32, NULL_PTR));
}
static Std_ReturnType rba_IoExtFscQcv_InitVar_SDLNGTH_Lcs0 (sint32 value_s32);
static Std_ReturnType rba_IoExtFscQcv_InitVar_SDLNGTH_Lcs0 (sint32 value_s32)
{
    Std_ReturnType returnVal_u8 = E_OK;
    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) > 0uL) &&
        ((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) == 0uL))
    {
        rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.sdlngth_u16 = rba_IoExtFscSrv_NanoSeconds2TimerVal(value_s32, 1);
        if (rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.sdlngth_u16 < 3)
        {
            rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.sdlngth_u16 = 0;
        }
        else
        {
            rba_IoExtFscQcv_SpiInitHex_aun[0].bimp.sdlngth_u16 -= 3;
        }
    }
    else
    {
        returnVal_u8 = E_NOT_OK;
    }
    return (returnVal_u8);
}
static Std_ReturnType rba_IoExtFscQcv_SetVar_SDLNGTH_Lcs0 (sint32 value_s32);
static Std_ReturnType rba_IoExtFscQcv_SetVar_SDLNGTH_Lcs0 (sint32 value_s32)
{
    return (rba_IoExtFscQcv_SetVarFunc(0, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRPARA, RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB3, (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16 + 7), value_s32, NULL_PTR));
}

/* interface functions for signal TIME_TOLR */
static Std_ReturnType rba_IoExtFscQcv_GetConfig_TIME_TOLR_Lcs0 (sint32 * dest_ps32);
static Std_ReturnType rba_IoExtFscQcv_GetConfig_TIME_TOLR_Lcs0 (sint32 * dest_ps32)
{
    * dest_ps32 = 167;
    return (E_OK);
}

/* default function to return E_NOT_OK */
static Std_ReturnType rba_IoExtFscQcv_ENotOk (void);
static Std_ReturnType rba_IoExtFscQcv_ENotOk (void)
{
    return (E_NOT_OK);
}

#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

/*
 ***************************************************************************************************
 *  interface function pointer table
 *
 *  This const struct contains all the interface function pointers
 *  rba_IoExtFscQcv_IntFuncPtr_x_cast
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
const rba_IoExtFscQcv_IntFuncPtr_tst rba_IoExtFscQcv_IntFuncPtr_Lcs0_cast[10] =
{
    /* signal ACT */
    {
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_GetVar_ACT_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_SetVar_ACT_Lcs0,
    },
    /* signal CERR_0 */
    {
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_GetDiag_CERR0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
    },
    /* signal CURR_TOLR */
    {
        &rba_IoExtFscQcv_GetConfig_CURR_TOLR_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
    },
    /* signal DIAG_0 */
    {
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_GetDiag_DIAG0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
    },
    /* signal DSET_NORM_0 */
    {
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_GetDSet_Normal0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_InitDSet_Normal0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_SetDSet_Normal0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
    },
    /* signal DSET_RECAP_0 */
    {
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_GetDSet_Recap0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_InitDSet_Recap0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_SetDSet_Recap0_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
    },
    /* signal FWLNGTH */
    {
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_GetVar_FWLNGTH_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_InitVar_FWLNGTH_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_SetVar_FWLNGTH_Lcs0,
    },
    /* signal PRETIM */
    {
        &rba_IoExtFscQcv_GetConfig_PRETIM_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
    },
    /* signal SDLNGTH */
    {
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_GetVar_SDLNGTH_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_InitVar_SDLNGTH_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        &rba_IoExtFscQcv_SetVar_SDLNGTH_Lcs0,
    },
    /* signal TIME_TOLR */
    {
        &rba_IoExtFscQcv_GetConfig_TIME_TOLR_Lcs0,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(uint32 * dest_pu32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(void * dest_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 * dest_ps32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(const void * source_pst)) &rba_IoExtFscQcv_ENotOk,
        /* MR12 RULE 11.1 VIOLATION: this is correct, need to cast pointer type to use one single rba_IoExtFscQcv_ENotOk function */
        (Std_ReturnType (*)(sint32 value_s32)) &rba_IoExtFscQcv_ENotOk,
    },
};

#define  RBA_IOEXTFSCQCV_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

#endif

