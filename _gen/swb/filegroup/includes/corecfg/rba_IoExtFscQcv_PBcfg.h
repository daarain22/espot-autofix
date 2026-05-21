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

#ifndef _RBA_IOEXTFSCQCV_PBCFG_H
#define _RBA_IOEXTFSCQCV_PBCFG_H

/**
 ***************************************************************************************************
 *
 *  Typedefs enums
 *
 *  The following typedefs will be generated according to the configuration:
 *  - rba_IoExtFscQcv_ConvMode_ten
 *  - rba_IoExtFscQcv_AcousticsMode_ten
 *
 ***************************************************************************************************
 */
typedef enum
{
    RBA_IOEXTFSCQCV_ACMODE_BIMP,
    RBA_IOEXTFSCQCV_ACMODE_CSS
}rba_IoExtFscQcv_AcousticsMode_ten;

typedef enum
{
    RBA_IOEXTFSCQCV_CONVMODE_TIME,
    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB1,
    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB2,
    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB3,
    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB4,
    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB5,
    RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB6,
    RBA_IOEXTFSCQCV_CONVMODE_VOLTAGE,
    RBA_IOEXTFSCQCV_CONVMODE_CURRENT,
    RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALHEX_DSETNORMALPHYS,
    RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALPHYS_DSETNORMALHEX,
    RBA_IOEXTFSCQCV_CONVMODE_DSETRECAPBIMPPHYS_DSETRECAPHEX,
    RBA_IOEXTFSCQCV_CONVMODE_DSETRECAPHEX_DSETRECAPBIMPPHYS,
    RBA_IOEXTFSCQCV_CONVMODE_INITSPIBUF_SPIINITHEX
} rba_IoExtFscQcv_ConvMode_ten;

typedef enum
{
    RBA_IOEXTFSCQCV_ACT,
    RBA_IOEXTFSCQCV_CERR_0,
    RBA_IOEXTFSCQCV_CURR_TOLR,
    RBA_IOEXTFSCQCV_DIAG_0,
    RBA_IOEXTFSCQCV_DSET_NORM_0,
    RBA_IOEXTFSCQCV_DSET_RECAP_0,
    RBA_IOEXTFSCQCV_FWLNGTH,
    RBA_IOEXTFSCQCV_PRETIM,
    RBA_IOEXTFSCQCV_SDLNGTH,
    RBA_IOEXTFSCQCV_TIME_TOLR
} rba_IoExtFscQcv_Signals_ten;

#define RBA_IOEXTFSCQCV_NOF_SIG 10



/**
 ***************************************************************************************************
 *
 *  Typedefs for the datasets.
 *
 *  The following typedefs will be generated according to the configuration:
 *  - rba_IoExtFscQcv_ConstData_tst
 *  - rba_IoExtFscQcv_DSetNormalHex_tst
 *  - rba_IoExtFscQcv_DSetRecapHex_tst
 *  - rba_IoExtFscQcv_DSetNormalPhys_tst
 *  - rba_IoExtFscQcv_DSetRecapPhys_tst
 *
 ***************************************************************************************************
 */
/* typedef for signal specific constant data */
typedef struct
{
    rba_IoExtFscQcv_AcousticsMode_ten acMode_en;
    uint16 adrDiagBegin_u16;
    uint16 tacScBat1_curRiseTimMaxHS_u16;
    uint16 tacScBat1_curRiseTimMaxLS_u16;
    uint16 tacScBat1_curRiseTimMinHS_u16;
    uint16 tacScGnd1_voltRisTim_u16;
    uint16 tacScGnd2_voltFallTim_u16;
    uint16 tprescl_u16;
} rba_IoExtFscQcv_ConstData_tst;

/* typedef for DGDI-S representation of the Normal dataset */
typedef struct
{
    uint16 hcurh_hcurl_u16;
    uint16 pcurh_pcurl_u16;
} rba_IoExtFscQcv_DSetNormalHex_tst;

/* typedef for physical representation of the Normal dataset */
typedef struct
{
    sint32 hcurh_s32;
    sint32 hcurl_s32;
    sint32 pcurh_s32;
    sint32 pcurl_s32;
} rba_IoExtFscQcv_DSetNormalPhys_tst;

/* typedef for physical representation of the Recap dataset */
typedef struct
{
    sint32 pslngth_s32;
    sint32 pwm1ht_s32;
    sint32 pwm2ht_s32;
    sint32 pwm3ht_s32;
} rba_IoExtFscQcv_DSetRecapBimpPhys_tst;

/* typedef for DGDI-S representation of the Recap dataset */
typedef union
{
    struct
    {
        uint16 pslngth_u16;
        uint16 pwm1ht_u16;
        uint16 pwm2ht_u16;
        uint16 pwm3ht_u16;
    } bimp;
} rba_IoExtFscQcv_DSetRecapHex_tun;

/* typedef for constant data from FscSrv */
typedef struct
{
    uint16 adrBase_u16;
    uint16 adrStatusReg_u16;
    rba_IoExtFscSrv_MethodId_ten methodIdRdDiag_en;
    rba_IoExtFscSrv_MethodId_ten methodIdRdStatus_en;
    rba_IoExtFscSrv_MethodId_ten methodIdWrDiag_en;
} rba_IoExtFscQcv_ForeignData_tst;

/* typedef for Flash initialization via Spi */
typedef union
{
    struct
    {
        uint16 hcurh_hcurl_u16;
        uint16 pcurh_pcurl_u16;
        uint16 pslngth_u16;
        uint16 pwm1ht_u16;
        uint16 pwm2ht_u16;
        uint16 pwm3ht_u16;
        uint16 fwlngth_u16;
        uint16 sdlngth_u16;
    } bimp;
} rba_IoExtFscQcv_InitSpiBuf_tun;

/* typedef for SPI buffer to read/write status register */
typedef struct
{
    uint16 data_u16;
} rba_IoExtFscQcv_RdStatusReg_tst;

/* typedef for SPI buffer to read/write diagnosis values */
typedef struct
{
    uint16 diag_result1_u16;
    uint16 diag_result2_u16;
    uint16 diag_result3_u16;
    uint16 diag_status_u16;
} rba_IoExtFscQcv_RdWrDiag_tst;

/* typedef for SPI buffer to read/write parameter */
typedef struct
{
    uint16 data_u16;
} rba_IoExtFscQcv_RdWrPara_tst;

/* typedef for RAM initialization via Spi */
typedef union
{
    struct
    {
        uint16 hcurh_hcurl_u16;
        uint16 pcurh_pcurl_u16;
        uint16 pslngth_u16;
        uint16 pwm1ht_u16;
        uint16 pwm2ht_u16;
        uint16 pwm3ht_u16;
        uint16 fwlngth_u16;
        uint16 sdlngth_u16;
        uint16 ctact_u16;
        uint16 ctintseq_u16;
        uint16 cttst_u16;
        uint16 diag_result1_u16;
        uint16 diag_result2_u16;
        uint16 diag_result3_u16;
        uint16 diag_status_u16;
    } bimp;
} rba_IoExtFscQcv_SpiInitHex_tun;

#define rba_IoExtFscQcv_DSetRecapPhys_tst rba_IoExtFscQcv_DSetRecapBimpPhys_tst


/**
 ***************************************************************************************************
 *
 *  Typedefs for the interface function pointer table
 *
 *  The following typedefs will be generated according to the configuration:
 *  - rba_IoExtFscQcv_IntFuncPtr_tst
 *
 ***************************************************************************************************
 */
typedef struct
{
    Std_ReturnType (* getconfig_pfct)(sint32 * dest_ps32);
    Std_ReturnType (* getdiag_pfct)(uint32 * dest_pu32);
    Std_ReturnType (* getdset_pfct)(void * dest_pst);
    Std_ReturnType (* getvar_pfct)(sint32 * dest_ps32);
    Std_ReturnType (* initdset_pfct)(const void * source_pst);
    Std_ReturnType (* initvar_pfct)(sint32 value_s32);
    Std_ReturnType (* setdset_pfct)(const void * source_pst);
    Std_ReturnType (* setvar_pfct)(sint32 value_s32);
} rba_IoExtFscQcv_IntFuncPtr_tst;





/**
 ***************************************************************************************************
 *
 *  Typedefs for the complete postbuild data
 *
 *  The following typedefs will be generated according to the configuration:
 *  - rba_IoExtFscQcv_Pb_tst
 *  - rba_IoExtFscQcv_ConfigType
 *
 ***************************************************************************************************
 */
typedef struct
{
    const uint16 nofSignals_cu16;
    const rba_IoExtFscQcv_IntFuncPtr_tst * const intFuncPtr_cpcast;
    const rba_IoExtFscQcv_ConstData_tst * const constData_cpcast;
    const rba_IoExtFscQcv_ForeignData_tst * const foreignData_cpcast;
    Std_ReturnType (* convertCopy_pfct)(rba_IoExtFscQcv_ConvMode_ten mode_en, const void * const source_pv, void * const dest_pv);
} rba_IoExtFscQcv_Pb_tst;

typedef enum
{
    rba_IoExtFscQcv_ConfigSet_4Cyl_en,     /* _Lcs0 */
    rba_IoExtFscQcv_ConfigSet_nrPbCfg_en
} rba_IoExtFscQcv_ConfigType;



/**
 ***************************************************************************************************
 *
 *  defines for constant values
 *
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCQCV_CFG_DEV_ERROR_DETECT     STD_ON
#define RBA_IOEXTFSCQCV_CFG_DEV_VERSION_API      STD_ON
#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG            1
#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG_NORMAL     1
#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG_BIMP       1
#define RBA_IOEXTFSCQCV_DEF_MAXNOFSIG_CSS        0
#define RBA_IOEXTFSCQCV_DIAG_UPDPEROK            10
#define RBA_IOEXTFSCQCV_DIAG_UPDPERFLT           2
#define RBA_IOEXTFSCQCV_INIT_GETVARMETHOD        {{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDPARA, RBA_IOEXTFSCQCV_CONVMODE_TIME, NULL_PTR, NULL_PTR, 0}}
#define RBA_IOEXTFSCQCV_INIT_GETDSETNMETHOD      {{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETN, NULL_PTR, NULL_PTR }}
#define RBA_IOEXTFSCQCV_INIT_GETDSETRMETHOD      {{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDDSETR, NULL_PTR, NULL_PTR }}
#define RBA_IOEXTFSCQCV_INIT_SETVARMETHOD        {{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRPARA, NULL_PTR }}
#define RBA_IOEXTFSCQCV_INIT_SETDSETNMETHOD      {{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETN, NULL_PTR }}
#define RBA_IOEXTFSCQCV_INIT_SETDSETRMETHOD      {{ RBA_IOEXTFSCQCV_SPIMETHOD_USED, RBA_IOEXTFSCSRV_METHODID_QCV0_SPIWRDSETR, NULL_PTR }}

/* generate defines for changed postbuild dataset names */
#define rba_IoExtFscQcv_Config                   rba_IoExtFscQcv_ConfigSet_4Cyl


#if((defined RBA_IOEXTFSCQCV_DEF_MAXNOFSIG) && (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 0))
/**
 ***************************************************************************************************
 *
 *  extern declaration for global variables
 *
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
extern rba_IoExtFscQcv_SpiInitHex_tun            rba_IoExtFscQcv_SpiInitHex_aun[1];
extern rba_IoExtFscQcv_DSetNormalHex_tst         rba_IoExtFscQcv_SpiRdDSetN_ast[1];
extern rba_IoExtFscQcv_DSetRecapHex_tun          rba_IoExtFscQcv_SpiRdDSetR_aun[1];
extern rba_IoExtFscQcv_RdWrDiag_tst              rba_IoExtFscQcv_SpiRdDiag_ast[1];
extern rba_IoExtFscQcv_RdWrPara_tst              rba_IoExtFscQcv_SpiRdPara_ast[1];
extern rba_IoExtFscQcv_RdStatusReg_tst           rba_IoExtFscQcv_SpiRdStatusReg_ast[1];
extern rba_IoExtFscQcv_DSetNormalHex_tst         rba_IoExtFscQcv_SpiWrDSetN_ast[1];
extern rba_IoExtFscQcv_DSetRecapHex_tun          rba_IoExtFscQcv_SpiWrDSetR_aun[1];
extern rba_IoExtFscQcv_RdWrDiag_tst              rba_IoExtFscQcv_SpiWrDiag_ast[1];
extern rba_IoExtFscQcv_RdWrPara_tst              rba_IoExtFscQcv_SpiWrPara_ast[1];

#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
extern const rba_IoExtFscQcv_ConstData_tst       rba_IoExtFscQcv_ConstData_cast[1];
extern const rba_IoExtFscQcv_InitSpiBuf_tun      rba_IoExtFscQcv_InitSpiBufHex_caun[1];
extern const rba_IoExtFscQcv_ForeignData_tst     rba_IoExtFscQcv_ForeignData_4Cyl_cast[1];
extern const rba_IoExtFscQcv_ConfigType          rba_IoExtFscQcv_ConfigSet_4Cyl;
extern const rba_IoExtFscQcv_IntFuncPtr_tst      rba_IoExtFscQcv_IntFuncPtr_Lcs0_cast[10];
extern const rba_IoExtFscQcv_Pb_tst              rba_IoExtFscQcv_Pb_cast[1];

#define  RBA_IOEXTFSCQCV_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_PBS_CLEARED_32
#include "rba_IoExtFscQcv_MemMap.h"
extern const rba_IoExtFscQcv_Pb_tst *            rba_IoExtFscQcv_Pb_pcst;
#define  RBA_IOEXTFSCQCV_STOP_SEC_PBS_CLEARED_32
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
extern Std_ReturnType rba_IoExtFscQcv_ConvertCopy_Lcs0(rba_IoExtFscQcv_ConvMode_ten mode_en, const void * const source_pv, void * const dest_pv);
extern Std_ReturnType rba_IoExtFscQcv_InitBuffer_Lcs0(void);

#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"


/**
 ***************************************************************************************************
 *
 *  imported header files due to configuration
 *
 ***************************************************************************************************
 */



/**
 ***************************************************************************************************
 *
 *  updates the inital variable value
 *
 *  This function can be used before iniEnd process to update the initial value of a variable
 *  to be transmitted to the device. The function can be called multiple times, it just copies
 *  the data into the transmit buffer.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  sint32      value_s32       new value of the variable
 *
 *  return      Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_InitVar(signal_en, value_s32)      RBA_IOEXTFSCQCV_INITVAR_##signal_en(value_s32)

#define RBA_IOEXTFSCQCV_INITVAR_RBA_IOEXTFSCQCV_ACT(value_s32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_ACT].initvar_pfct(value_s32)
#define RBA_IOEXTFSCQCV_INITVAR_RBA_IOEXTFSCQCV_FWLNGTH(value_s32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_FWLNGTH].initvar_pfct(value_s32)
#define RBA_IOEXTFSCQCV_INITVAR_RBA_IOEXTFSCQCV_SDLNGTH(value_s32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_SDLNGTH].initvar_pfct(value_s32)



/**
 ***************************************************************************************************
 *
 *  updates the variable value
 *
 *  This function can be used to change a value of a variable after iniEnd process.
 *  The update rate is limited, because a specific SPI transmission will be started.
 *  Only after this transmission is finished, a new request can be placed. The function will
 *  return E_NOT_OK, if a transmission is already running. If configured a callback function will
 *  be called after successful SPI transmission.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  sint32      value_s32       new value of the variable
 *
 *  return      Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_SetVar(signal_en, value_s32)      RBA_IOEXTFSCQCV_SETVAR_##signal_en(value_s32)

#define RBA_IOEXTFSCQCV_SETVAR_RBA_IOEXTFSCQCV_ACT(value_s32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_ACT].setvar_pfct(value_s32)
#define RBA_IOEXTFSCQCV_SETVAR_RBA_IOEXTFSCQCV_FWLNGTH(value_s32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_FWLNGTH].setvar_pfct(value_s32)
#define RBA_IOEXTFSCQCV_SETVAR_RBA_IOEXTFSCQCV_SDLNGTH(value_s32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_SDLNGTH].setvar_pfct(value_s32)



/**
 ***************************************************************************************************
 *
 *  reads the variable value
 *
 *  This function can be used to read a variable.
 *  The update rate is limited, because a specific SPI transmission will be started.
 *  Only after this transmission is finished, a new request can be placed. The function will
 *  return E_NOT_OK, if a transmission is already running. If configured a callback function will
 *  be called after successful SPI transmission.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  sint32 *    dest_ps32       destination pointer the result shall be written to
 *
 *  return      Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_GetVar(signal_en, dest_ps32)      RBA_IOEXTFSCQCV_GETVAR_##signal_en(dest_ps32)

#define RBA_IOEXTFSCQCV_GETVAR_RBA_IOEXTFSCQCV_ACT(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_ACT].getvar_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETVAR_RBA_IOEXTFSCQCV_FWLNGTH(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_FWLNGTH].getvar_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETVAR_RBA_IOEXTFSCQCV_SDLNGTH(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_SDLNGTH].getvar_pfct(dest_ps32)



/**
 ***************************************************************************************************
 *
 *  updates the initial dataset values
 *
 *  This function can be used to update one of the datasets before iniEnd process.
 *  If not updated the values from the configuration are transmitted. The function can be called
 *  multiple times, it just copies the data into the transmit buffer.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  struct *    source_pst      new value of the dataset
 *
 *  return      Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_InitDSet(signal_en, source_pst)      RBA_IOEXTFSCQCV_INITDSET_##signal_en(source_pst)

#define RBA_IOEXTFSCQCV_INITDSET_RBA_IOEXTFSCQCV_DSET_NORM_0(source_pst) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_DSET_NORM_0].initdset_pfct(source_pst)
#define RBA_IOEXTFSCQCV_INITDSET_RBA_IOEXTFSCQCV_DSET_RECAP_0(source_pst) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_DSET_RECAP_0].initdset_pfct(source_pst)



/**
 ***************************************************************************************************
 *
 *  updates the dataset values
 *
 *  This function can be used to update one of the injection dataset after iniEnd process.
 *  The update rate is limited, because a specific SPI transmission will be started. Only after
 *  this transmission is finished and the emgs has process the data (once per engine rotation),
 *  a new request can be placed. The function will return E_NOT_OK, if the transmission is not
 *  finished yet. If configured a callback function will be called after successful SPI transmission.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  struct *    source_pst      new value of the dataset
 *
 *  return      Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_SetDSet(signal_en, source_pst)      RBA_IOEXTFSCQCV_SETDSET_##signal_en(source_pst)

#define RBA_IOEXTFSCQCV_SETDSET_RBA_IOEXTFSCQCV_DSET_NORM_0(source_pst) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_DSET_NORM_0].setdset_pfct(source_pst)
#define RBA_IOEXTFSCQCV_SETDSET_RBA_IOEXTFSCQCV_DSET_RECAP_0(source_pst) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_DSET_RECAP_0].setdset_pfct(source_pst)



/**
 ***************************************************************************************************
 *
 *  Reads the dataset values
 *
 *  This function will be used to read one dataset named by the signal. The function call will
 *  start an SPI transmission. Only after this transmission is finished and the emgs has process
 *  the data (once per engine rotation), a new request can be placed. The function will return
 *  E_NOT_OK, if the transmission is not finished yet. Once the value is received from eMGS it is
 *  writen to the given pointer. If configured a callback function will be called afterwards.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  struct *    dest_pst        destination pointer the result shall be written to
 *
 *  return      Std_ReturnType  E_OK for accepted, E_NOT_OK for denied
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_GetDSet(signal_en, dest_pst)      RBA_IOEXTFSCQCV_GETDSET_##signal_en(dest_pst)

#define RBA_IOEXTFSCQCV_GETDSET_RBA_IOEXTFSCQCV_DSET_NORM_0(dest_pst) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_DSET_NORM_0].getdset_pfct(dest_pst)
#define RBA_IOEXTFSCQCV_GETDSET_RBA_IOEXTFSCQCV_DSET_RECAP_0(dest_pst) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_DSET_RECAP_0].getdset_pfct(dest_pst)



/**
 ***************************************************************************************************
 *
 *  Returns the diagnostic values
 *
 *  This function will return the diagnostic information of the selected signal. Depending on the
 *  signal the different bits of the return value will have a different meaning. When read the
 *  data will be reset internally.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  uint32 *    dest_pu32       destination pointer the result shall be written to
 *
 *  return      enum            The error information
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_GetDiag(signal_en, dest_pu32)    RBA_IOEXTFSCQCV_GETDIAG_##signal_en(dest_pu32)

#define RBA_IOEXTFSCQCV_GETDIAG_RBA_IOEXTFSCQCV_CERR_0(dest_pu32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_CERR_0].getdiag_pfct(dest_pu32)
#define RBA_IOEXTFSCQCV_GETDIAG_RBA_IOEXTFSCQCV_DIAG_0(dest_pu32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_DIAG_0].getdiag_pfct(dest_pu32)



/**
 ***************************************************************************************************
 *
 *  Returns the configuration values
 *
 *  This function will return the configuration information of the selected signal.
 *
 *  parameters
 *  enum        signal_en       name of the variable to be initialized
 *  uint32 *    dest_pu32       destination pointer the result shall be written to
 *
 *  return      uint32          The requested value
 *
 ***************************************************************************************************
 */
#define rba_IoExtFscQcv_GetConfig(signal_en, dest_ps32)  RBA_IOEXTFSCQCV_GETCONFIG_##signal_en(dest_ps32)

#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_ACTDLYLSHS_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_CURRISEMAX_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_CURRISEMIN_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_CURR_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_CURR_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_FWLNGTH_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_HCURH_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_CURR_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_HCURL_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_CURR_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PCURH_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_CURR_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PCURL_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_CURR_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PLNGTH_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PRETIM(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_PRETIM].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PRLNGTH_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PRSMPL1_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PSLNGTH_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PWM1HT_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PWM1PER_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PWM2HT_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PWM2PER_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PWM3HT_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_PWM3PER_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_SDLNGTH_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)
#define RBA_IOEXTFSCQCV_GETCONFIG_RBA_IOEXTFSCQCV_TIME_TOLR(dest_ps32) rba_IoExtFscQcv_Pb_pcst->intFuncPtr_cpcast[RBA_IOEXTFSCQCV_TIME_TOLR].getconfig_pfct(dest_ps32)



#endif // #if((defined RBA_IOEXTFSCQCV_DEF_MAXNOFSIG) && (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 0))
/* MISRA RULE 19.15 VIOLATION: there is an include guard, the tool is not bright enough... */
#endif


