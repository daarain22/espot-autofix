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

#ifndef RBA_IOSIGIFADAPT_CFG_ICUMOK_H
#define RBA_IOSIGIFADAPT_CFG_ICUMOK_H

/*****************************************************************************************************************/
/* Defines/Macros                                                                                                */
/*****************************************************************************************************************/

#define RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE                    (12u)
#define RBA_IOSIGIFADAPT_ICUMOK_DBG_SIZE                    (4u)

#define RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE   STD_ON

#define RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK                 (0)

/*****************************************************************************************************************/
/* Type definitions                                                                                              */
/*****************************************************************************************************************/

typedef uint16 rba_IoSigIfAdapt_dioSignalId_tu16;
typedef uint16 rba_IoSigIfAdapt_icuSignalId_tu16;

/**
 *  Typedef for MOK signal ids.
 */
typedef enum
{
    RBA_IOSIGIFADAPT_ICUMOK_SIGNAL_MAX
} rba_IoSigIfAdapt_IcuMok_Signals_ten;

/**
 *  Typedef for MOK types. Compatible to Pwmin_Mok_Type_e
 */
typedef enum
{
    RBA_IOSIGIFADAPT_ICUMOK_ZERO,       /**< No MOK selected                                                     */
    RBA_IOSIGIFADAPT_ICUMOK_OPST,       /**< OPS+T three pulse without pause                                     */
    RBA_IOSIGIFADAPT_ICUMOK_OENS,       /**< Classic three pulse + pause MOK                                     */
    RBA_IOSIGIFADAPT_ICUMOK_OENSDGNS,   /**< Classic three pulse + pause MOK plus Hella diagnosis info           */
    RBA_IOSIGIFADAPT_ICUMOK_NOSYNC,     /**< Straight signal detection, returns recent three pulse / periods     */
    RBA_IOSIGIFADAPT_ICUMOK_QLT,        /**< three pulse + pause with inverted logic (QLT)                       */
    RBA_IOSIGIFADAPT_ICUMOK_TYPE_MAX
}rba_IoSigIfAdapt_IcuMok_Type_ten;

/**
 * Typedef for state machine states of callback function
 */
typedef enum
{
    RBA_IOSIGIFADAPT_ICUMOK_CBK_DISBL,  /**< Service is disabled                                                 */
    RBA_IOSIGIFADAPT_ICUMOK_CBK_INI,    /**< Waiting for first signal edge                                       */
    RBA_IOSIGIFADAPT_ICUMOK_CBK_RUN,    /**< Normal operation mode                                               */
    RBA_IOSIGIFADAPT_ICUMOK_CBK_TOUT    /**< Noisy signal condition detected, reception disturbed                */
}rba_IoSigIfAdapt_IcuMok_CbkStm_ten;

/* Typedef for buffer used for extended MOK hand over                                                            */
typedef struct
{
    uint32                              tiEdgeStmp_au32[RBA_IOSIGIFADAPT_ICUMOK_BUF_SIZE]; /* Storage for time   */
                                                        /* stamps of signal edges                                */
    uint32                              tiSysStmp_u32;  /* System time at last buffer update                     */
    uint32                              cntrUpdt_u32;   /* Buffer update counter                                 */
    rba_IoSigIfAdapt_IcuMok_Type_ten    swtMokType_en;  /* MOK type: OPS+T, OENS, etc                            */
    rba_IoSigIfAdapt_IcuMok_CbkStm_ten  stMokCbk_en;    /* State machine variable                                */
    uint8                               cntrDbg_au8[RBA_IOSIGIFADAPT_ICUMOK_DBG_SIZE]; /* Program flow counter   */
    uint8                               cntrSeqTmp_u8;  /* Temporary storage for sequence counter                */
} rba_IoSigIfAdapt_IcuMok_Buff_tst;

/* Configuration data structure for MOK                                                                          */
typedef const struct
{
    rba_IoSigIfAdapt_IcuMok_Buff_tst*   xBuffXt_pst;    /* Pointer to extendended Data Buffer                    */
    rba_IoSigIfAdapt_icuSignalId_tu16   numIcuSig_u16;  /* Signal id of icu signal                               */
} rba_IoSigIfAdapt_IcuMok_Cfg_tcst;

typedef rba_IoSigIfAdapt_IcuMok_Cfg_tcst*  rba_IoSigIfAdapt_IcuMok_Sig_t;
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE == STD_ON)
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK > 0)

/*****************************************************************************************************************/
/* Extern declarations                                                                                           */
/*****************************************************************************************************************/

#define  RBA_IOSIGIFADAPT_START_SEC_CONST_32
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TerrMin_cu32;
extern CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TerrMax_cu32;
extern CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TinitMin_cu32;
extern CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TinitMax_cu32;

#define  RBA_IOSIGIFADAPT_STOP_SEC_CONST_32
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern VAR(rba_IoSigIfAdapt_IcuMok_Cfg_tcst, RBA_IOSIGIFADAPT_CONFIG_DATA_UNSPECIFIED) rba_IoSigIfAdapt_IcuMok_CfgData_cast[];

#define  RBA_IOSIGIFADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_START_SEC_CALLOUT_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#define  RBA_IOSIGIFADAPT_STOP_SEC_CALLOUT_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */
#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE */

#endif /* RBA_IOSIGIFADAPT_CFG_ICUMOK_H */
