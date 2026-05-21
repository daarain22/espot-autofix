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

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

#ifndef RBA_IOEXTCJ135_CFG_H
#define RBA_IOEXTCJ135_CFG_H

#include "rba_MemLay.h"
/* no version check since this is not provided by rba_MemLay.h */

#define RBA_IOEXTCJ135_MEMMAP_H              "rba_IoExtCj135_MemMap.h"

/**
 **********************************************************************************************************************
 * Other Includes
 **********************************************************************************************************************
 */

#include "Std_Types.h"

#if (   (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION))                                         \
     || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)        \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION))                                         \
     || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)        \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Spi.h"

#if (   (!defined(SPI_AR_RELEASE_MAJOR_VERSION))                                               \
     || (SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)              \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(SPI_AR_RELEASE_MINOR_VERSION))                                               \
     || (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)              \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Gtm.h"

#if (   (!defined(RBA_GTM_AR_RELEASE_MAJOR_VERSION))                                            \
     || (RBA_GTM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)           \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(RBA_GTM_AR_RELEASE_MINOR_VERSION))                                            \
     || (RBA_GTM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)           \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mcu.h"

#if (   (!defined(MCU_AR_RELEASE_MAJOR_VERSION))                                               \
     || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)              \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(MCU_AR_RELEASE_MINOR_VERSION))                                               \
     || (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)              \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuPwm.h"

#if (   (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION))                                       \
     || (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)      \
    )
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION))                                       \
     || (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)      \
    )
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoDiagPs.h"

#if (   (!defined(RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))                                      \
     || (RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION)     \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))                                      \
     || (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION)     \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif

/**
 **********************************************************************************************************************
 * include post build configuration header
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135_PBcfg.h"
/* no version check since this is a generated module */

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG

# include "rba_IoMcuIcu.h"

# if (   (!defined(RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION)                                                 \
      || (RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION))              \
     )
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (   (!defined(RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION)                                                 \
      || (RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION))              \
     )
#  error "AUTOSAR minor version undefined or mismatched"
# endif

#endif

/*
 **************************************************************************************************************************
 * MCAL GTM Version detection
 **************************************************************************************************************************
 */

/* build the minimum required GTM software version */
#define RBA_IOEXTCJ135_GTM_SW_MAJOR_VERSION_MIN (3)
#define RBA_IOEXTCJ135_GTM_SW_MINOR_VERSION_MIN (2)
#define RBA_IOEXTCJ135_GTM_SW_PATCH_VERSION_MIN (0)
#define RBA_IOEXTCJ135_GTM_SW_VERSION_MIN (  (RBA_IOEXTCJ135_GTM_SW_MAJOR_VERSION_MIN * 100000)   \
                                           + (RBA_IOEXTCJ135_GTM_SW_MINOR_VERSION_MIN * 1000)     \
                                           + (RBA_IOEXTCJ135_GTM_SW_PATCH_VERSION_MIN)            \
                                          )

/*************************************************************************************************************************/

/*************************************************************************************************************************/

/* check if RBA_GTM_SW_VERSION is not defined (this is defined in GTM V2 and above only) */
#if (!defined(RBA_GTM_SW_VERSION))

/* in case RBA_GTM_SW_VERSION is not defined check if one of the sub versions is not defined
   (should be defined for all versions) */
# if (   (!defined(RBA_GTM_SW_MAJOR_VERSION)) \
      || (!defined(RBA_GTM_SW_MINOR_VERSION)) \
      || (!defined(RBA_GTM_SW_PATCH_VERSION)) \
     )
/* at least one of the sub version information is missing -> Exit with Error */
#  error "RBA_GTM_SW_xxx_VERSION not defined"
# else
/* all sub versions are defined -> build the GTM_SW_VERSION */
#  define RBA_IOEXTCJ135_GTM_SW_VERSION (  (RBA_GTM_SW_MAJOR_VERSION * 100000) \
                                         + (RBA_GTM_SW_MINOR_VERSION * 1000)   \
                                         + (RBA_GTM_SW_PATCH_VERSION)          \
                                        )
# endif
#else
/* RBA_GTM_SW_VERSION is defined -> build the RBA_IOEXTCJ135_GTM_SW_VERSION local define */
# define RBA_IOEXTCJ135_GTM_SW_VERSION  RBA_GTM_SW_VERSION
#endif

/* check the GTM_SW_VERSION */
#if (RBA_IOEXTCJ135_GTM_SW_VERSION < RBA_IOEXTCJ135_GTM_SW_VERSION_MIN)
# error "This driver is not compatible to the used MCAL (GTM) version < 3.2.0 please update!"
#endif

/*************************************************************************************************************************/

/**
 **********************************************************************************************************************
 * general defines
 **********************************************************************************************************************
 */


/*-------------------------------------------------------------------------------------------------------------------*/
/* GENERAL DEFINES                                                                                                   */
/*-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTCJ135_CFG_DEV_ERROR_DETECT     STD_ON
#define RBA_IOEXTCJ135_CFG_VERSION_INFO_API     STD_ON

#define RBA_IOEXTCJ135_CONFDSP_LEN              4
#define RBA_IOEXTCJ135_DIAG_LEN                 8
#define RBA_IOEXTCJ135_INI_LEN                  11
#define RBA_IOEXTCJ135_IPOFF_LEN                4
#define RBA_IOEXTCJ135_MODE_LEN                 4
#define RBA_IOEXTCJ135_RDRAM1_LEN               17
#define RBA_IOEXTCJ135_RDRAM2_LEN               17
#define RBA_IOEXTCJ135_RDRAM3_LEN               17
#define RBA_IOEXTCJ135_RDRAM4_LEN               17
#define RBA_IOEXTCJ135_REFPAT_LEN               4
#define RBA_IOEXTCJ135_SOFTRST_LEN              3
#define RBA_IOEXTCJ135_STEERPAT_LEN             4
#define RBA_IOEXTCJ135_TRIM_LEN                 4
#define RBA_IOEXTCJ135_UNSET_LEN                4
#define RBA_IOEXTCJ135_UNB0_LEN                 3
#define RBA_IOEXTCJ135_UNB1_LEN                 3
#define RBA_IOEXTCJ135_UNB2_LEN                 4
#define RBA_IOEXTCJ135_UP0LN_LEN                3
#define RBA_IOEXTCJ135_UP0RCH_LEN               4
#define RBA_IOEXTCJ135_UPB0_LEN                 3
#define RBA_IOEXTCJ135_UPB1_LEN                 3
#define RBA_IOEXTCJ135_UPB2_LEN                 4
#define RBA_IOEXTCJ135_SEQ_RDRAM_LEN            68

/*-------------------------------------------------------------------------------------------------------------------*/
/* Total number of Sequences                                                                                         */
/*-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTCJ135_MAX_NUM_SEQ              14

/*-------------------------------------------------------------------------------------------------------------------*/
/* Number of Register Channels                                                                                       */
/*-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTCJ135_NUM_REG_CHS              15

/**
 **********************************************************************************************************************
 * Number of Banks for Multi Core Data storage
 **********************************************************************************************************************
 */
#define RBA_IOEXTCJ135_NUMBUF                   3

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of SPI Sequences                                                                                      */
/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint32                    SeqIdBitPos_cu32; /* sequence id bit position                                    */
    const Spi_SequenceType          SeqId_cu16;       /* sequence id                                                 */
} rba_IoExtCj135_SpiSeq_ctst;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of SPI Data Structure with TX-RAM (TX-Data located to ram)                                            */
/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint32                                             SeqIdBitPos_cu32; /* sequence id bit position     */
    CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA)  Tx_cpu16;         /* const pointer to TX buffer   */
    CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA)  Rx_cpu16;         /* pointer to RX buffer of Ch   */
} rba_IoExtCj135_RegCh_ctst;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of SPI Data Structure with TX-ROM (TX-Data "const" data type located to Flash)                        */
/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint32                                               SeqIdBitPos_cu32; /* sequence id bit position   */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST) Tx_cpcu16;        /* const pointer to TX buffer */
    CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA)    Rx_cpu16;         /* pointer to RX buffer of Ch */
} rba_IoExtCj135_RomCh_ctst;

typedef struct
{
    const uint32                                               SeqIdBitPos_cu32; /* sequence id bit position   */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_CONST) Tx_cpu16;         /* const pointer to TX buffer */
} rba_IoExtCj135_RamCh_ctst;

/* Structure containing the mapping of the RAM of RBA_IOEXTCJ135 at operation mode SWITCHON */
typedef struct
{
    uint16          Mode_u16;                  /* RAM address 0x00 (00) */
    uint16          Uipe01_u16;                /* RAM address 0x01 (01) */
    uint16          Ug001_u16;                 /* RAM address 0x02 (02) */
    uint16          Ug0a01_u16;                /* RAM address 0x03 (03) */
    uint16          Ug0i01_u16;                /* RAM address 0x04 (04) */
    uint16          Ug0e01_u16;                /* RAM address 0x05 (05) */
    uint16          Up001_u16;                 /* RAM address 0x06 (06) */
    uint16          Uria01_u16;                /* RAM address 0x07 (07) */
    uint16          Uoffgnd101_u16;            /* RAM address 0x08 (08) */
    uint16          Uref101_u16;               /* RAM address 0x09 (09) */
    uint16          Uoffgnd201_u16;            /* RAM address 0x0A (10) */
    uint16          Uref2101_u16;              /* RAM address 0x0B (11) */
    uint16          Uref2201_u16;              /* RAM address 0x0C (12) */
    uint16          Uoffgnd301_u16;            /* RAM address 0x0D (13) */
    uint16          Uref301_u16;               /* RAM address 0x0E (14) */
    uint16          Uoffvcc101_u16;            /* RAM address 0x0F (15) */
    uint16          Uoffvcc201_u16;            /* RAM address 0x10 (16) */
    uint16          Uoffvcc301_u16;            /* RAM address 0x11 (17) */
    uint16          Uoffmes01_u16;             /* RAM address 0x12 (18) */
    uint16          Ugk01_u16;                 /* RAM address 0x13 (19) */
    uint16          Uipcal01_u16;              /* RAM address 0x14 (20) */
    uint16          Ugk02_u16;                 /* RAM address 0x15 (21) */
    uint16          Uipcal02_u16;              /* RAM address 0x16 (22) */
    uint16          Ugk03_u16;                 /* RAM address 0x17 (23) */
    uint16          Uipcal03_u16;              /* RAM address 0x18 (24) */
    uint16          Ugk04_u16;                 /* RAM address 0x19 (25) */
    uint16          Uipcal04_u16;              /* RAM address 0x1A (26) */
    uint16          Ugk05_u16;                 /* RAM address 0x1B (27) */
    uint16          Uipcal05_u16;              /* RAM address 0x1C (28) */
    uint16          Ugk06_u16;                 /* RAM address 0x1D (29) */
    uint16          Uipcal06_u16;              /* RAM address 0x1E (30) */
    uint16          Ugk07_u16;                 /* RAM address 0x1F (31) */
    uint16          Uipcal07_u16;              /* RAM address 0x20 (32) */
    uint16          Ugk08_u16;                 /* RAM address 0x21 (33) */
    uint16          Ugkav01_u16;               /* RAM address 0x22 (34) */
    uint16          Uipcal08_u16;              /* RAM address 0x23 (35) */
    uint16          Uipcalav01_u16;            /* RAM address 0x24 (36) */
    uint16          State01_u16;               /* RAM address 0x25 (37) */
    uint16          State02_u16;               /* RAM address 0x26 (38) */
    uint16          State03_u16;               /* RAM address 0x27 (39) */
    uint16          RamAdr40_u16;              /* RAM address 0x28 (40) */
    uint16          RamAdr41_u16;              /* RAM address 0x29 (41) */
    uint16          RamAdr42_u16;              /* RAM address 0x2A (42) */
    uint16          RamAdr43_u16;              /* RAM address 0x2B (43) */
    uint16          RamAdr44_u16;              /* RAM address 0x2C (44) */
    uint16          RamAdr45_u16;              /* RAM address 0x2D (45) */
    uint16          RamAdr46_u16;              /* RAM address 0x2E (46) */
    uint16          RamAdr47_u16;              /* RAM address 0x2F (47) */
    uint16          RamAdr48_u16;              /* RAM address 0x30 (48) */
    uint16          RamAdr49_u16;              /* RAM address 0x31 (49) */
    uint16          RamAdr50_u16;              /* RAM address 0x32 (50) */
    uint16          RamAdr51_u16;              /* RAM address 0x33 (51) */
    uint16          RamAdr52_u16;              /* RAM address 0x34 (52) */
    uint16          RamAdr53_u16;              /* RAM address 0x35 (53) */
    uint16          RamAdr54_u16;              /* RAM address 0x36 (54) */
    uint16          RamAdr55_u16;              /* RAM address 0x37 (55) */
    uint16          RamAdr56_u16;              /* RAM address 0x38 (56) */
    uint16          RamAdr57_u16;              /* RAM address 0x39 (57) */
    uint16          RamAdr58_u16;              /* RAM address 0x3A (58) */
    uint16          RamAdr59_u16;              /* RAM address 0x3B (59) */
    uint16          RamAdr60_u16;              /* RAM address 0x3C (60) */
    uint16          RamAdr61_u16;              /* RAM address 0x3D (61) */
    uint16          RamAdr62_u16;              /* RAM address 0x3E (62) */
    uint16          RamAdr63_u16;              /* RAM address 0x3F (63) */
} rba_IoExtCj135_RamMapSwtOn_tst;

/* Structure containing the mapping of the RAM of RBA_IOEXTCJ135 at operation mode SWITCHON, */
/* for devices RBA_IOEXTCJ135 at ASIC step CA (or with other naming convention C1, Metalfix) */
/* The difference to the formerly RAM map is at address 6 to 9.                              */
typedef struct
{
    uint16          Mode_u16;                  /* RAM address 0x00 (00) */
    uint16          Uipe01_u16;                /* RAM address 0x01 (01) */
    uint16          Ug001_u16;                 /* RAM address 0x02 (02) */
    uint16          Ug0a01_u16;                /* RAM address 0x03 (03) */
    uint16          Ug0i01_u16;                /* RAM address 0x04 (04) */
    uint16          Ug0e01_u16;                /* RAM address 0x05 (05) */
    uint16          Uoffgnd101_u16;            /* RAM address 0x06 (06) */
    uint16          Uref101_u16;               /* RAM address 0x07 (07) */
    uint16          Up001_u16;                 /* RAM address 0x08 (08) */
    uint16          Uria01Uoffvcci201_u16;     /* RAM address 0x09 (09) */
    uint16          Uoffgnd201_u16;            /* RAM address 0x0A (10) */
    uint16          Uref2101_u16;              /* RAM address 0x0B (11) */
    uint16          Uref2201_u16;              /* RAM address 0x0C (12) */
    uint16          Uoffgnd301_u16;            /* RAM address 0x0D (13) */
    uint16          Uref301_u16;               /* RAM address 0x0E (14) */
    uint16          Uoffvcc101_u16;            /* RAM address 0x0F (15) */
    uint16          Uoffvcc201_u16;            /* RAM address 0x10 (16) */
    uint16          Uoffvcc301_u16;            /* RAM address 0x11 (17) */
    uint16          Uoffmes01_u16;             /* RAM address 0x12 (18) */
    uint16          Ugk01_u16;                 /* RAM address 0x13 (19) */
    uint16          Uipcal01_u16;              /* RAM address 0x14 (20) */
    uint16          Ugk02_u16;                 /* RAM address 0x15 (21) */
    uint16          Uipcal02_u16;              /* RAM address 0x16 (22) */
    uint16          Ugk03_u16;                 /* RAM address 0x17 (23) */
    uint16          Uipcal03_u16;              /* RAM address 0x18 (24) */
    uint16          Ugk04_u16;                 /* RAM address 0x19 (25) */
    uint16          Uipcal04_u16;              /* RAM address 0x1A (26) */
    uint16          Ugk05_u16;                 /* RAM address 0x1B (27) */
    uint16          Uipcal05_u16;              /* RAM address 0x1C (28) */
    uint16          Ugk06_u16;                 /* RAM address 0x1D (29) */
    uint16          Uipcal06_u16;              /* RAM address 0x1E (30) */
    uint16          Ugk07_u16;                 /* RAM address 0x1F (31) */
    uint16          Uipcal07_u16;              /* RAM address 0x20 (32) */
    uint16          Ugk08_u16;                 /* RAM address 0x21 (33) */
    uint16          Ugkav01_u16;               /* RAM address 0x22 (34) */
    uint16          Uipcal08_u16;              /* RAM address 0x23 (35) */
    uint16          Uipcalav01_u16;            /* RAM address 0x24 (36) */
    uint16          State01_u16;               /* RAM address 0x25 (37) */
    uint16          State02_u16;               /* RAM address 0x26 (38) */
    uint16          State03_u16;               /* RAM address 0x27 (39) */
    uint16          RamAdr40_u16;              /* RAM address 0x28 (40) */
    uint16          RamAdr41_u16;              /* RAM address 0x29 (41) */
    uint16          RamAdr42_u16;              /* RAM address 0x2A (42) */
    uint16          RamAdr43_u16;              /* RAM address 0x2B (43) */
    uint16          RamAdr44_u16;              /* RAM address 0x2C (44) */
    uint16          RamAdr45_u16;              /* RAM address 0x2D (45) */
    uint16          RamAdr46_u16;              /* RAM address 0x2E (46) */
    uint16          RamAdr47_u16;              /* RAM address 0x2F (47) */
    uint16          RamAdr48_u16;              /* RAM address 0x30 (48) */
    uint16          RamAdr49_u16;              /* RAM address 0x31 (49) */
    uint16          RamAdr50_u16;              /* RAM address 0x32 (50) */
    uint16          RamAdr51_u16;              /* RAM address 0x33 (51) */
    uint16          RamAdr52_u16;              /* RAM address 0x34 (52) */
    uint16          RamAdr53_u16;              /* RAM address 0x35 (53) */
    uint16          RamAdr54_u16;              /* RAM address 0x36 (54) */
    uint16          RamAdr55_u16;              /* RAM address 0x37 (55) */
    uint16          RamAdr56_u16;              /* RAM address 0x38 (56) */
    uint16          RamAdr57_u16;              /* RAM address 0x39 (57) */
    uint16          RamAdr58_u16;              /* RAM address 0x3A (58) */
    uint16          RamAdr59_u16;              /* RAM address 0x3B (59) */
    uint16          RamAdr60_u16;              /* RAM address 0x3C (60) */
    uint16          RamAdr61_u16;              /* RAM address 0x3D (61) */
    uint16          RamAdr62_u16;              /* RAM address 0x3E (62) */
    uint16          RamAdr63_u16;              /* RAM address 0x3F (63) */
} rba_IoExtCj135_RamMapSwtOnCAStep_tst;

/* Structure containing the mapping of the RAM of RBA_IOEXTCJ135 at operation mode WARMUP */
typedef struct
{
    uint16          Mode_u16;                  /* RAM address 0x00 (00) */
    uint16          Up0001_u16;                /* RAM address 0x01 (01) */
    uint16          Un0WL01_u16;               /* RAM address 0x02 (02) */
    uint16          Ug001_u16;                 /* RAM address 0x03 (03) */
    uint16          Ug0i01_u16;                /* RAM address 0x04 (04) */
    uint16          Up0002_u16;                /* RAM address 0x05 (05) */
    uint16          Un0WL02_u16;               /* RAM address 0x06 (06) */
    uint16          Ug0e01_u16;                /* RAM address 0x07 (07) */
    uint16          Up0003_u16;                /* RAM address 0x08 (08) */
    uint16          Un0WL03_u16;               /* RAM address 0x09 (09) */
    uint16          Ug0a01_u16;                /* RAM address 0x0A (10) */
    uint16          Up0004_u16;                /* RAM address 0x0B (11) */
    uint16          Un0WL04_u16;               /* RAM address 0x0C (12) */
    uint16          Ug0iei01_u16;              /* RAM address 0x0D (13) */
    uint16          Up0005_u16;                /* RAM address 0x0E (14) */
    uint16          Un0WL05_u16;               /* RAM address 0x0F (15) */
    uint16          Ug0iai01_u16;              /* RAM address 0x10 (16) */
    uint16          Up0006_u16;                /* RAM address 0x11 (17) */
    uint16          Un0WL06_u16;               /* RAM address 0x12 (18) */
    uint16          Uria01_u16;                /* RAM address 0x13 (19) */
    uint16          Ucal01_u16;                /* RAM address 0x14 (20) */
    uint16          Uoff01_u16;                /* RAM address 0x15 (21) */
    uint16          Uref01_u16;                /* RAM address 0x16 (22) */
    uint16          Up0007_u16;                /* RAM address 0x17 (23) */
    uint16          Un0WL07_u16;               /* RAM address 0x18 (24) */
    uint16          UrieWL01_u16;              /* RAM address 0x19 (25) */
    uint16          Up0008_u16;                /* RAM address 0x1A (26) */
    uint16          Un0WL08_u16;               /* RAM address 0x1B (27) */
    uint16          Uoffvcci201_u16;           /* RAM address 0x1C (28) */
    uint16          Up0009_u16;                /* RAM address 0x1D (29) */
    uint16          Un0WL09_u16;               /* RAM address 0x1E (30) */
    uint16          Up0010_u16;                /* RAM address 0x1F (31) */
    uint16          Un0WL10_u16;               /* RAM address 0x20 (32) */
    uint16          Up0011_u16;                /* RAM address 0x21 (33) */
    uint16          Un0WL11_u16;               /* RAM address 0x22 (34) */
    uint16          Up0012_u16;                /* RAM address 0x23 (35) */
    uint16          Un0WL12_u16;               /* RAM address 0x24 (36) */
    uint16          Up0013_u16;                /* RAM address 0x25 (37) */
    uint16          Un0WL13_u16;               /* RAM address 0x26 (38) */
    uint16          Up0014_u16;                /* RAM address 0x27 (39) */
    uint16          Un0WL14_u16;               /* RAM address 0x28 (40) */
    uint16          Up0015_u16;                /* RAM address 0x29 (41) */
    uint16          Un0WL15_u16;               /* RAM address 0x2A (42) */
    uint16          State01_u16;               /* RAM address 0x2B (43) */
    uint16          State02_u16;               /* RAM address 0x2C (44) */
    uint16          State03_u16;               /* RAM address 0x2D (45) */
    uint16          RamAdr46_u16;              /* RAM address 0x2E (46) */
    uint16          RamAdr47_u16;              /* RAM address 0x2F (47) */
    uint16          RamAdr48_u16;              /* RAM address 0x30 (48) */
    uint16          RamAdr49_u16;              /* RAM address 0x31 (49) */
    uint16          RamAdr50_u16;              /* RAM address 0x32 (50) */
    uint16          RamAdr51_u16;              /* RAM address 0x33 (51) */
    uint16          RamAdr52_u16;              /* RAM address 0x34 (52) */
    uint16          RamAdr53_u16;              /* RAM address 0x35 (53) */
    uint16          RamAdr54_u16;              /* RAM address 0x36 (54) */
    uint16          RamAdr55_u16;              /* RAM address 0x37 (55) */
    uint16          RamAdr56_u16;              /* RAM address 0x38 (56) */
    uint16          RamAdr57_u16;              /* RAM address 0x39 (57) */
    uint16          RamAdr58_u16;              /* RAM address 0x3A (58) */
    uint16          RamAdr59_u16;              /* RAM address 0x3B (59) */
    uint16          RamAdr60_u16;              /* RAM address 0x3C (60) */
    uint16          RamAdr61_u16;              /* RAM address 0x3D (61) */
    uint16          RamAdr62_u16;              /* RAM address 0x3E (62) */
    uint16          RamAdr63_u16;              /* RAM address 0x3F (63) */
} rba_IoExtCj135_RamMapWrmUp_tst;

/* Structure containing the mapping of the RAM of RBA_IOEXTCJ135 at operation mode NORMAL1 */
typedef struct
{
    uint16          Mode_u16;                  /* RAM address 0x00 (00) */
    uint16          Up0Lp01_u16;               /* RAM address 0x01 (01) */
    uint16          Ip01_u16;                  /* RAM address 0x02 (02) */
    uint16          Up0Lp02_u16;               /* RAM address 0x03 (03) */
    uint16          Ip02_u16;                  /* RAM address 0x04 (04) */
    uint16          Up0Rn01_u16;               /* RAM address 0x05 (05) */
    uint16          Un0Ln01_u16;               /* RAM address 0x06 (06) */
    uint16          UrieLn01_u16;              /* RAM address 0x07 (07) */
    uint16          Ip03_u16;                  /* RAM address 0x08 (08) */
    uint16          Ugi01_u16;                 /* RAM address 0x09 (09) */
    uint16          Uga01_u16;                 /* RAM address 0x0A (10) */
    uint16          Up0Lp03_u16;               /* RAM address 0x0B (11) */
    uint16          Ip04_u16;                  /* RAM address 0x0C (12) */
    uint16          Up0Rn02_u16;               /* RAM address 0x0D (13) */
    uint16          Ug001_u16;                 /* RAM address 0x0E (14) */
    uint16          Ip05_u16;                  /* RAM address 0x0F (15) */
    uint16          Up0Rn03_u16;               /* RAM address 0x10 (16) */
    uint16          Un0Ln02_u16;               /* RAM address 0x11 (17) */
    uint16          Uria01UrieLn02_u16;        /* RAM address 0x12 (18) */
    uint16          Ip06_u16;                  /* RAM address 0x13 (19) */
    uint16          Ugi02_u16;                 /* RAM address 0x14 (20) */
    uint16          Uga02_u16;                 /* RAM address 0x15 (21) */
    uint16          Up0Lp04_u16;               /* RAM address 0x16 (22) */
    uint16          Ip07_u16;                  /* RAM address 0x17 (23) */
    uint16          Uape01_u16;                /* RAM address 0x18 (24) */
    uint16          Uipe01Uoffipe1201_u16;     /* RAM address 0x19 (25) */
    uint16          Up0Lp05_u16;               /* RAM address 0x1A (26) */
    uint16          Ip08_u16;                  /* RAM address 0x1B (27) */
    uint16          UpLp01_u16;                /* RAM address 0x1C (28) */
    uint16          Up0Rn04_u16;               /* RAM address 0x1D (29) */
    uint16          Un0Ln03_u16;               /* RAM address 0x1E (30) */
    uint16          UrieLn03Uoffvcci1201_u16;  /* RAM address 0x1F (31) */
    uint16          Ip09_u16;                  /* RAM address 0x20 (32) */
    uint16          Ugi03_u16;                 /* RAM address 0x21 (33) */
    uint16          Uga03_u16;                 /* RAM address 0x22 (34) */
    uint16          Up0Lp06_u16;               /* RAM address 0x23 (35) */
    uint16          Ip10_u16;                  /* RAM address 0x24 (36) */
    uint16          Up0Lp07_u16;               /* RAM address 0x25 (37) */
    uint16          Ip11_u16;                  /* RAM address 0x26 (38) */
    uint16          Up0Rn05_u16;               /* RAM address 0x27 (39) */
    uint16          Un0Ln04_u16;               /* RAM address 0x28 (40) */
    uint16          UrieLn04_u16;              /* RAM address 0x29 (41) */
    uint16          Ip12_u16;                  /* RAM address 0x2A (42) */
    uint16          Ugi04_u16;                 /* RAM address 0x2B (43) */
    uint16          Uga04_u16;                 /* RAM address 0x2C (44) */
    uint16          Up0Lp08_u16;               /* RAM address 0x2D (45) */
    uint16          Ip13_u16;                  /* RAM address 0x2E (46) */
    uint16          Up0Lp09_u16;               /* RAM address 0x2F (47) */
    uint16          Ip14_u16;                  /* RAM address 0x30 (48) */
    uint16          Up0Rn06_u16;               /* RAM address 0x31 (49) */
    uint16          Un0Ln05_u16;               /* RAM address 0x32 (50) */
    uint16          UrieLn05_u16;              /* RAM address 0x33 (51) */
    uint16          Ip15_u16;                  /* RAM address 0x34 (52) */
    uint16          Ugi05_u16;                 /* RAM address 0x35 (53) */
    uint16          Ucal01_u16;                /* RAM address 0x36 (54) */
    uint16          Uoff01_u16;                /* RAM address 0x37 (55) */
    uint16          Uref01_u16;                /* RAM address 0x38 (56) */
    uint16          Uga05_u16;                 /* RAM address 0x39 (57) */
    uint16          State01_u16;               /* RAM address 0x3A (58) */
    uint16          State02_u16;               /* RAM address 0x3B (59) */
    uint16          State03_u16;               /* RAM address 0x3C (60) */
    uint16          RamAdr61_u16;              /* RAM address 0x3D (61) */
    uint16          RamAdr62_u16;              /* RAM address 0x3E (62) */
    uint16          RamAdr63_u16;              /* RAM address 0x3F (63) */
} rba_IoExtCj135_RamMapNorm1_tst;

/* Structure containing the mapping of the RAM of RBA_IOEXTCJ135 at operation mode NORMAL2 */
typedef struct
{
    uint16          Mode_u16;                  /* RAM address 0x00 (00) */
    uint16          Up0Lp01_u16;               /* RAM address 0x01 (01) */
    uint16          Ip01_u16;                  /* RAM address 0x02 (02) */
    uint16          Up0Lp02_u16;               /* RAM address 0x03 (03) */
    uint16          Ip02_u16;                  /* RAM address 0x04 (04) */
    uint16          Up0Rn01_u16;               /* RAM address 0x05 (05) */
    uint16          Un0Ln01_u16;               /* RAM address 0x06 (06) */
    uint16          UrieLn01_u16;              /* RAM address 0x07 (07) */
    uint16          Ip03_u16;                  /* RAM address 0x08 (08) */
    uint16          UpLp01_u16;                /* RAM address 0x09 (09) */
    uint16          Up0Rn02_u16;               /* RAM address 0x0A (10) */
    uint16          Ug001_u16;                 /* RAM address 0x0B (11) */
    uint16          Ip04_u16;                  /* RAM address 0x0C (12) */
    uint16          Ucal01_u16;                /* RAM address 0x0D (13) */
    uint16          Uoff01_u16;                /* RAM address 0x0E (14) */
    uint16          Uref01_u16;                /* RAM address 0x0F (15) */
    uint16          Uga01_u16;                 /* RAM address 0x10 (16) */
    uint16          Up0Lp03_u16;               /* RAM address 0x11 (17) */
    uint16          Ip05_u16;                  /* RAM address 0x12 (18) */
    uint16          Ugui01_u16;                /* RAM address 0x13 (19) */
    uint16          Ugua01_u16;                /* RAM address 0x14 (20) */
    uint16          Up0Lp04_u16;               /* RAM address 0x15 (21) */
    uint16          Ip06_u16;                  /* RAM address 0x16 (22) */
    uint16          Ugui02_u16;                /* RAM address 0x17 (23) */
    uint16          Ugua02_u16;                /* RAM address 0x18 (24) */
    uint16          Up0Lp05_u16;               /* RAM address 0x19 (25) */
    uint16          Ip07_u16;                  /* RAM address 0x1A (26) */
    uint16          Ugui03_u16;                /* RAM address 0x1B (27) */
    uint16          Ugua03_u16;                /* RAM address 0x1C (28) */
    uint16          Up0Lp06_u16;               /* RAM address 0x1D (29) */
    uint16          Ip08_u16;                  /* RAM address 0x1E (30) */
    uint16          Ugui04_u16;                /* RAM address 0x1F (31) */
    uint16          Ugua04_u16;                /* RAM address 0x20 (32) */
    uint16          Up0Lp07_u16;               /* RAM address 0x21 (33) */
    uint16          Ip09_u16;                  /* RAM address 0x22 (34) */
    uint16          Ugui05_u16;                /* RAM address 0x23 (35) */
    uint16          Ugua05_u16;                /* RAM address 0x24 (36) */
    uint16          Up0Lp08_u16;               /* RAM address 0x25 (37) */
    uint16          Ip10_u16;                  /* RAM address 0x26 (38) */
    uint16          Ugui06_u16;                /* RAM address 0x27 (39) */
    uint16          Ugua06_u16;                /* RAM address 0x28 (40) */
    uint16          Up0Lp09_u16;               /* RAM address 0x29 (41) */
    uint16          Ip11_u16;                  /* RAM address 0x2A (42) */
    uint16          Ugui07_u16;                /* RAM address 0x2B (43) */
    uint16          Ugua07_u16;                /* RAM address 0x2C (44) */
    uint16          Up0Lp10_u16;               /* RAM address 0x2D (45) */
    uint16          Ip12_u16;                  /* RAM address 0x2E (46) */
    uint16          Ugui08_u16;                /* RAM address 0x2F (47) */
    uint16          Ugua08_u16;                /* RAM address 0x30 (48) */
    uint16          Up0Lp11_u16;               /* RAM address 0x31 (49) */
    uint16          Ip13_u16;                  /* RAM address 0x32 (50) */
    uint16          Ugui09_u16;                /* RAM address 0x33 (51) */
    uint16          Ugua09_u16;                /* RAM address 0x34 (52) */
    uint16          Up0Lp12_u16;               /* RAM address 0x35 (53) */
    uint16          Ip14_u16;                  /* RAM address 0x36 (54) */
    uint16          Ugui10_u16;                /* RAM address 0x37 (55) */
    uint16          Ugua10_u16;                /* RAM address 0x38 (56) */
    uint16          Up0Lp13_u16;               /* RAM address 0x39 (57) */
    uint16          Ip15_u16;                  /* RAM address 0x3A (58) */
    uint16          Ugui11_u16;                /* RAM address 0x3B (59) */
    uint16          Ugua11_u16;                /* RAM address 0x3C (60) */
    uint16          State01_u16;               /* RAM address 0x3D (61) */
    uint16          State02_u16;               /* RAM address 0x3E (62) */
    uint16          State03_u16;               /* RAM address 0x3F (63) */
} rba_IoExtCj135_RamMapNorm2_tst;

/* Structure containing the mapping of the RAM of RBA_IOEXTCJ135 at operation mode NORMAL3 */
typedef struct
{
    uint16          Mode_u16;                  /* RAM address 0x00 (00) */
    uint16          Ip01_u16;                  /* RAM address 0x01 (01) */
    uint16          Ui2101_u16;                /* RAM address 0x02 (02) */
    uint16          Up0Lp01_u16;               /* RAM address 0x03 (03) */
    uint16          Ip02_u16;                  /* RAM address 0x04 (04) */
    uint16          Ua201_u16;                 /* RAM address 0x05 (05) */
    uint16          UpLp01_u16;                /* RAM address 0x06 (06) */
    uint16          Un0Ln01_u16;               /* RAM address 0x07 (07) */
    uint16          UrieLn01_u16;              /* RAM address 0x08 (08) */
    uint16          Ip03_u16;                  /* RAM address 0x09 (09) */
    uint16          Up0Lp02_u16;               /* RAM address 0x0A (10) */
    uint16          Ip04_u16;                  /* RAM address 0x0B (11) */
    uint16          Ui2102_u16;                /* RAM address 0x0C (12) */
    uint16          UpLp02_u16;                /* RAM address 0x0D (13) */
    uint16          Ug001_u16;                 /* RAM address 0x0E (14) */
    uint16          Ip05_u16;                  /* RAM address 0x0F (15) */
    uint16          Ua202_u16;                 /* RAM address 0x10 (16) */
    uint16          Un0Ln02_u16;               /* RAM address 0x11 (17) */
    uint16          Uria01UrieLn02_u16;        /* RAM address 0x12 (18) */
    uint16          Ip06_u16;                  /* RAM address 0x13 (19) */
    uint16          Ip07_u16;                  /* RAM address 0x14 (20) */
    uint16          Ui2103_u16;                /* RAM address 0x15 (21) */
    uint16          Up0Lp03_u16;               /* RAM address 0x16 (22) */
    uint16          Ip08_u16;                  /* RAM address 0x17 (23) */
    uint16          Ua203_u16;                 /* RAM address 0x18 (24) */
    uint16          UpLp03_u16;                /* RAM address 0x19 (25) */
    uint16          Un0Ln03_u16;               /* RAM address 0x1A (26) */
    uint16          UrieLn03Uoffvcci1201_u16;  /* RAM address 0x1B (27) */
    uint16          Ip09_u16;                  /* RAM address 0x1C (28) */
    uint16          Ip10_u16;                  /* RAM address 0x1D (29) */
    uint16          Ui2104_u16;                /* RAM address 0x1E (30) */
    uint16          Up0Lp04_u16;               /* RAM address 0x1F (31) */
    uint16          Ip11_u16;                  /* RAM address 0x20 (32) */
    uint16          Ua204_u16;                 /* RAM address 0x21 (33) */
    uint16          UpLp04_u16;                /* RAM address 0x22 (34) */
    uint16          Un0Ln04_u16;               /* RAM address 0x23 (35) */
    uint16          UrieLn04_u16;              /* RAM address 0x24 (36) */
    uint16          Ip12_u16;                  /* RAM address 0x25 (37) */
    uint16          Ugi01Uga01_u16;            /* RAM address 0x26 (38) */
    uint16          Ucal01_u16;                /* RAM address 0x27 (39) */
    uint16          Uoff01_u16;                /* RAM address 0x28 (40) */
    uint16          Uref01_u16;                /* RAM address 0x29 (41) */
    uint16          Uga02Ugi02_u16;            /* RAM address 0x2A (42) */
    uint16          Ip13_u16;                  /* RAM address 0x2B (43) */
    uint16          Ugui01Ugua01_u16;          /* RAM address 0x2C (44) */
    uint16          Ugua01Ugui01_u16;          /* RAM address 0x2D (45) */
    uint16          Up0Lp05_u16;               /* RAM address 0x2E (46) */
    uint16          Ip14_u16;                  /* RAM address 0x2F (47) */
    uint16          Ua205_u16;                 /* RAM address 0x30 (48) */
    uint16          Ua3101_u16;                /* RAM address 0x31 (49) */
    uint16          Ua3201_u16;                /* RAM address 0x32 (50) */
    uint16          Ua3301_u16;                /* RAM address 0x33 (51) */
    uint16          UpLp05_u16;                /* RAM address 0x34 (52) */
    uint16          Un0Ln05_u16;               /* RAM address 0x35 (53) */
    uint16          UrieLn05_u16;              /* RAM address 0x36 (54) */
    uint16          Ip15_u16;                  /* RAM address 0x37 (55) */
    uint16          Ui2105_u16;                /* RAM address 0x38 (56) */
    uint16          Ui2201_u16;                /* RAM address 0x39 (57) */
    uint16          Ui2301_u16;                /* RAM address 0x3A (58) */
    uint16          Ui2401_u16;                /* RAM address 0x3B (59) */
    uint16          Ui401Uoffipe1201_u16;      /* RAM address 0x3C (60) */
    uint16          State01_u16;               /* RAM address 0x3D (61) */
    uint16          State02_u16;               /* RAM address 0x3E (62) */
    uint16          State03_u16;               /* RAM address 0x3F (63) */
} rba_IoExtCj135_RamMapNorm3_tst;

typedef union
{
    uint16  rx_au16[RBA_IOEXTCJ135_SEQ_RDRAM_LEN];

    struct
    {
        uint16                               dummy;
        rba_IoExtCj135_RamMapSwtOn_tst       rx_data;
    } SwtOn;

    struct
    {
        uint16                               dummy;
        rba_IoExtCj135_RamMapSwtOnCAStep_tst rx_data;
    } SwtOnCAStep;

    struct
    {
        uint16                               dummy;
        rba_IoExtCj135_RamMapWrmUp_tst       rx_data;
    } WrmUp;

    struct
    {
        uint16                               dummy;
        rba_IoExtCj135_RamMapNorm1_tst       rx_data;
    } Norm1;

    struct
    {
        uint16                               dummy;
        rba_IoExtCj135_RamMapNorm2_tst       rx_data;
    } Norm2;

    struct
    {
        uint16                               dummy;
        rba_IoExtCj135_RamMapNorm3_tst       rx_data;
    } Norm3;
} rba_IoExtCj135_RamBnk_MeasVal_tun;

/**
 **********************************************************************************************************************
 * Declaration of processes built dynamically by the configuration script of CJ135
 **********************************************************************************************************************
 */

/*-------------------------------------------------------------------------------------------------------------------*/
/* Define of SPI Reg Channels                                                                                        */
/* This is used in rba_IoExtCj135.h in enumerator rba_IoExtCj135_RegVal_ten                                          */
/*-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTCJ135_REG_CHS                /* Defines for Register access                      */\
        RBA_IOEXTCJ135_CH_CONFDSP_E,          /* 0  ConfDsp SPI Channel                           */\
        RBA_IOEXTCJ135_CH_IPOFF_E,            /* 1  IpOff SPI Channel                             */\
        RBA_IOEXTCJ135_CH_MODE_E,             /* 2  Mode SPI Channel                              */\
        RBA_IOEXTCJ135_CH_REFPAT_E,           /* 3  RefPat SPI Channel                            */\
        RBA_IOEXTCJ135_CH_STEERPAT_E,         /* 4  SteerPat SPI Channel                          */\
        RBA_IOEXTCJ135_CH_TRIM_E,             /* 5  Trim SPI Channel                              */\
        RBA_IOEXTCJ135_CH_UNSET_E,            /* 6  UnSet SPI Channel                             */\
        RBA_IOEXTCJ135_CH_UNB0_E,             /* 7  Unb0 SPI Channel                              */\
        RBA_IOEXTCJ135_CH_UNB1_E,             /* 8  Unb1 SPI Channel                              */\
        RBA_IOEXTCJ135_CH_UNB2_E,             /* 9  Unb2 SPI Channel                              */\
        RBA_IOEXTCJ135_CH_UP0LN_E,            /* 10 Up0Ln SPI Channel                             */\
        RBA_IOEXTCJ135_CH_UP0RCH_E,           /* 11 Up0Rch SPI Channel                            */\
        RBA_IOEXTCJ135_CH_UPB0_E,             /* 12 Upb0 SPI Channel                              */\
        RBA_IOEXTCJ135_CH_UPB1_E,             /* 13 Upb1 SPI Channel                              */\
        RBA_IOEXTCJ135_CH_UPB2_E,             /* 14 Upb2 SPI Channel                              */\
        RBA_IOEXTCJ135_REG_ACTMODE_E          /* 15 ACTMODE Register                              */

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of the SPI Sequence list for Reg Channels                                                             */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_SEQ_CONFDSP_E,             /* ConfDsp SPI Sequence                             */
    RBA_IOEXTCJ135_SEQ_IPOFF_E,               /* IpOff SPI Sequence                               */
    RBA_IOEXTCJ135_SEQ_MODE_E,                /* Mode SPI Sequence                                */
    RBA_IOEXTCJ135_SEQ_REFPAT_E,              /* RefPat SPI Sequence                              */
    RBA_IOEXTCJ135_SEQ_STEERPAT_E,            /* SteerPat SPI Sequence                            */
    RBA_IOEXTCJ135_SEQ_TRIM_E,                /* Trim SPI Sequence                                */
    RBA_IOEXTCJ135_SEQ_UNSET_E,               /* UnSet SPI Sequence                               */
    RBA_IOEXTCJ135_SEQ_UNBX_E,                /* Unbx SPI Sequence                                */
    RBA_IOEXTCJ135_SEQ_UP0_E,                 /* Up0 SPI Sequence                                 */
    RBA_IOEXTCJ135_SEQ_UPBX_E,                /* Upbx SPI Sequence                                */
    RBA_IOEXTCJ135_NUM_REG_SEQS_E
} rba_IoExtCj135_SpiReg_Seq_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of SPI Ram Channels                                                                                   */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_CH_RDRAM1_E,               /* RdRam1 SPI Channel                               */
    RBA_IOEXTCJ135_CH_RDRAM2_E,               /* RdRam2 SPI Channel                               */
    RBA_IOEXTCJ135_CH_RDRAM3_E,               /* RdRam3 SPI Channel                               */
    RBA_IOEXTCJ135_CH_RDRAM4_E,               /* RdRam4 SPI Channel                               */
    RBA_IOEXTCJ135_NUM_RAM_CHS_E
} rba_IoExtCj135_SpiRam_Channels_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of the SPI Sequence list for Ram Channels                                                             */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_SEQ_RDRAM_E,               /* RdRam SPI Sequence                               */
    RBA_IOEXTCJ135_NUM_RAM_SEQS_E
} rba_IoExtCj135_SpiRam_Seq_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of SPI Ini Channels                                                                                   */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_CH_INI_E,                  /* Ini SPI Channel                                  */
    RBA_IOEXTCJ135_NUM_INI_CHS_E
} rba_IoExtCj135_SpiIni_Channels_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of the SPI Sequence list for Ini Channels                                                             */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_SEQ_INI_E,                 /* Ini SPI Sequence                                 */
    RBA_IOEXTCJ135_NUM_INI_SEQS_E
} rba_IoExtCj135_SpiIni_Seq_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of SPI Diag Channels                                                                                  */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_CH_DIAG_E,                 /* Diag SPI Channel                                 */
    RBA_IOEXTCJ135_NUM_DIAG_CHS_E
} rba_IoExtCj135_SpiDiag_Channels_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of the SPI Sequence list for Diag Channels                                                            */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_SEQ_DIAG_E,                /* Diag SPI Sequence                                */
    RBA_IOEXTCJ135_NUM_DIAG_SEQS_E
} rba_IoExtCj135_SpiDiag_Seq_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of SPI Softrst Channels                                                                               */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_CH_SOFTRST_E,              /* Softrst SPI Channel                              */
    RBA_IOEXTCJ135_NUM_SOFTRST_CHS_E
} rba_IoExtCj135_SpiSoftrst_Channels_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Declaration of the SPI Sequence list for Softrst Channels                                                         */
/*-------------------------------------------------------------------------------------------------------------------*/

typedef enum
{
    RBA_IOEXTCJ135_SEQ_SOFTRST_E,             /* Softrst SPI Sequence                             */
    RBA_IOEXTCJ135_NUM_SOFTRST_SEQS_E
} rba_IoExtCj135_SpiSoftrst_Seq_ten;

/*-------------------------------------------------------------------------------------------------------------------*/
/* Defines for the SPI Sequences bit position                                                                        */
/*-------------------------------------------------------------------------------------------------------------------*/

/* ConfDsp SPI Sequence                                                                                              */
#define RBA_IOEXTCJ135_SEQ_BIT_CONFDSP       ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_CONFDSP_E)))
/* IpOff SPI Sequence                                                                                                */
#define RBA_IOEXTCJ135_SEQ_BIT_IPOFF         ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_IPOFF_E)))
/* Mode SPI Sequence                                                                                                 */
#define RBA_IOEXTCJ135_SEQ_BIT_MODE          ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_MODE_E)))
/* RefPat SPI Sequence                                                                                               */
#define RBA_IOEXTCJ135_SEQ_BIT_REFPAT        ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_REFPAT_E)))
/* SteerPat SPI Sequence                                                                                             */
#define RBA_IOEXTCJ135_SEQ_BIT_STEERPAT      ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_STEERPAT_E)))
/* Trim SPI Sequence                                                                                                 */
#define RBA_IOEXTCJ135_SEQ_BIT_TRIM          ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_TRIM_E)))
/* UnSet SPI Sequence                                                                                                */
#define RBA_IOEXTCJ135_SEQ_BIT_UNSET         ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_UNSET_E)))
/* Unbx SPI Sequence                                                                                                 */
#define RBA_IOEXTCJ135_SEQ_BIT_UNBX          ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_UNBX_E)))
/* Up0 SPI Sequence                                                                                                  */
#define RBA_IOEXTCJ135_SEQ_BIT_UP0           ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_UP0_E)))
/* Upbx SPI Sequence                                                                                                 */
#define RBA_IOEXTCJ135_SEQ_BIT_UPBX          ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_SEQ_UPBX_E)))

/* Diag SPI Sequence                                                                                                 */
#define RBA_IOEXTCJ135_SEQ_BIT_DIAG          ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_NUM_REG_SEQS_E)))
/* Ini SPI Sequence                                                                                                  */
#define RBA_IOEXTCJ135_SEQ_BIT_INI           ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_NUM_REG_SEQS_E  \
                                                                   + (uint32)  RBA_IOEXTCJ135_NUM_DIAG_SEQS_E)))
/* RdRam SPI Sequence                                                                                                */
#define RBA_IOEXTCJ135_SEQ_BIT_RDRAM         ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_NUM_REG_SEQS_E  \
                                                                   + (uint32)  RBA_IOEXTCJ135_NUM_DIAG_SEQS_E  \
                                                                   + (uint32)  RBA_IOEXTCJ135_NUM_INI_SEQS_E)))
/* Softrst SPI Sequence                                                                                              */
#define RBA_IOEXTCJ135_SEQ_BIT_SOFTRST       ((uint32)((uint32)1 << ((uint32)  RBA_IOEXTCJ135_NUM_REG_SEQS_E  \
                                                                   + (uint32)  RBA_IOEXTCJ135_NUM_DIAG_SEQS_E  \
                                                                   + (uint32)  RBA_IOEXTCJ135_NUM_INI_SEQS_E  \
                                                                   + (uint32)  RBA_IOEXTCJ135_NUM_RAM_SEQS_E)))


/*-------------------------------------------------------------------------------------------------------------------*/
/* Defines for DSP_MIRROR structure                                                                                  */
/*-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOEXTCJ135_DSP_MIRROR      \
        uint16 confdsp_u16;            \
        uint16 ipoff_u16;              \
        uint16 mode_u16;               \
        uint16 refpat_u16;             \
        uint16 steerpat_u16;           \
        uint16 trim_u16;               \
        uint16 unset_u16;              \
        uint16 unb0_u16;               \
        uint16 unb1_u16;               \
        uint16 unb2_u16;               \
        uint16 up0ln_u16;              \
        uint16 up0rch_u16;             \
        uint16 upb0_u16;               \
        uint16 upb1_u16;               \
        uint16 upb2_u16;               

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence ConfDsp                              [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_ConfDsp_Tx_au16[RBA_IOEXTCJ135_CONFDSP_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_ConfDsp_Rx_au16[RBA_IOEXTCJ135_CONFDSP_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence IpOff                                [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_IpOff_Tx_au16[RBA_IOEXTCJ135_IPOFF_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_IpOff_Rx_au16[RBA_IOEXTCJ135_IPOFF_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Mode                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Mode_Tx_au16[RBA_IOEXTCJ135_MODE_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Mode_Rx_au16[RBA_IOEXTCJ135_MODE_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence RefPat                               [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_RefPat_Tx_au16[RBA_IOEXTCJ135_REFPAT_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_RefPat_Rx_au16[RBA_IOEXTCJ135_REFPAT_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence SteerPat                             [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_SteerPat_Tx_au16[RBA_IOEXTCJ135_STEERPAT_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_SteerPat_Rx_au16[RBA_IOEXTCJ135_STEERPAT_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Trim                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Trim_Tx_au16[RBA_IOEXTCJ135_TRIM_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Trim_Rx_au16[RBA_IOEXTCJ135_TRIM_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence UnSet                                [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_UnSet_Tx_au16[RBA_IOEXTCJ135_UNSET_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_UnSet_Rx_au16[RBA_IOEXTCJ135_UNSET_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Unb0                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Unb0_Tx_au16[RBA_IOEXTCJ135_UNB0_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Unb0_Rx_au16[RBA_IOEXTCJ135_UNB0_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Unb1                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Unb1_Tx_au16[RBA_IOEXTCJ135_UNB1_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Unb1_Rx_au16[RBA_IOEXTCJ135_UNB1_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Unb2                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Unb2_Tx_au16[RBA_IOEXTCJ135_UNB2_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Unb2_Rx_au16[RBA_IOEXTCJ135_UNB2_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Up0Ln                                [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Up0Ln_Tx_au16[RBA_IOEXTCJ135_UP0LN_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Up0Ln_Rx_au16[RBA_IOEXTCJ135_UP0LN_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Up0Rch                               [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Up0Rch_Tx_au16[RBA_IOEXTCJ135_UP0RCH_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Up0Rch_Rx_au16[RBA_IOEXTCJ135_UP0RCH_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Upb0                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Upb0_Tx_au16[RBA_IOEXTCJ135_UPB0_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Upb0_Rx_au16[RBA_IOEXTCJ135_UPB0_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Upb1                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Upb1_Tx_au16[RBA_IOEXTCJ135_UPB1_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Upb1_Rx_au16[RBA_IOEXTCJ135_UPB1_LEN]
                             );

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Upb2                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_INIT_BUFFER( extern uint16,
                                    rba_IoExtCj135_Dev0_Upb2_Tx_au16[RBA_IOEXTCJ135_UPB2_LEN]
                                  );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Upb2_Rx_au16[RBA_IOEXTCJ135_UPB2_LEN]
                             );



/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence RdRam1                               [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST( extern const uint16,
                              rba_IoExtCj135_Dev0_RdRam1_Tx_cau16[RBA_IOEXTCJ135_RDRAM1_LEN]
                            );


#define rba_IoExtCj135_Dev0_RdRam1_Rx_au16 rba_IoExtCj135_RamBnk_cas[0][actBuf_u8].rx_au16[0]

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence RdRam2                               [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST( extern const uint16,
                              rba_IoExtCj135_Dev0_RdRam2_Tx_cau16[RBA_IOEXTCJ135_RDRAM2_LEN]
                            );


#define rba_IoExtCj135_Dev0_RdRam2_Rx_au16 rba_IoExtCj135_RamBnk_cas[0][actBuf_u8].rx_au16[RBA_IOEXTCJ135_RDRAM1_LEN]

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence RdRam3                               [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST( extern const uint16,
                              rba_IoExtCj135_Dev0_RdRam3_Tx_cau16[RBA_IOEXTCJ135_RDRAM3_LEN]
                            );


#define rba_IoExtCj135_Dev0_RdRam3_Rx_au16 rba_IoExtCj135_RamBnk_cas[0][actBuf_u8].rx_au16[RBA_IOEXTCJ135_RDRAM1_LEN \
                                                                                         + RBA_IOEXTCJ135_RDRAM2_LEN]

/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence RdRam4                               [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST( extern const uint16,
                              rba_IoExtCj135_Dev0_RdRam4_Tx_cau16[RBA_IOEXTCJ135_RDRAM4_LEN]
                            );


#define rba_IoExtCj135_Dev0_RdRam4_Rx_au16 rba_IoExtCj135_RamBnk_cas[0][actBuf_u8].rx_au16[RBA_IOEXTCJ135_RDRAM1_LEN \
                                                                                         + RBA_IOEXTCJ135_RDRAM2_LEN \
                                                                                         + RBA_IOEXTCJ135_RDRAM3_LEN]

/*-------------------------------------------------------------------------------------------------------------------*/
/* **** Declaration for the SPI Sequence buffer length for Ram Access             [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*/
/* Variables for measurement values of CJ135                                                                         */
/* The 68 words of measurement values read are stored here.                                                          */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern rba_IoExtCj135_RamBnk_MeasVal_tun,
                               rba_IoExtCj135_RamBnk_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUMBUF]);



/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Ini                                  [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST( extern const uint16,
                              rba_IoExtCj135_Dev0_Ini_Tx_cau16[RBA_IOEXTCJ135_INI_LEN]
                            );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Ini_Rx_au16[RBA_IOEXTCJ135_INI_LEN]
                             );



/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Diag                                 [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST( extern const uint16,
                              rba_IoExtCj135_Dev0_Diag_Tx_cau16[RBA_IOEXTCJ135_DIAG_LEN]
                            );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Diag_Rx_au16[RBA_IOEXTCJ135_DIAG_LEN]
                             );



/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Sequence Softrst                              [Device 0]                         */
/*-------------------------------------------------------------------------------------------------------------------*/

RBA_MEMLAY_USE_RAM_DMA_CONST( extern const uint16,
                              rba_IoExtCj135_Dev0_Softrst_Tx_cau16[RBA_IOEXTCJ135_SOFTRST_LEN]
                            );

RBA_MEMLAY_USE_RAM_DMA_BUFFER( extern uint16,
                               rba_IoExtCj135_Dev0_Softrst_Rx_au16[RBA_IOEXTCJ135_SOFTRST_LEN]
                             );



#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Init function                                                                    */
/*-------------------------------------------------------------------------------------------------------------------*/

extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Spi_Ini(uint32 idxDev_u32);

extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Dev0_Spi_Ini(void);


/*-------------------------------------------------------------------------------------------------------------------*/
/* External declaration for the SPI Ram Bank switch function                                                         */
/*-------------------------------------------------------------------------------------------------------------------*/

extern FUNC(void, RBA_IOEXTCJ135_CODE)           rba_IoExtCj135_Set_RamBank(uint32 idxDev_u32, uint8 actBuf_u8);

extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Dev0_Set_RamBank(uint8 actBuf_u8);

extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_ISR(void);

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern CONST(rba_Gtm_SyncPwm_OutId_ten, RBA_IOEXTCJ135_CONST)  rba_IoExtCj135_HtrSig_caen [RBA_IOEXTCJ135_MAX_NUM_DEV];






extern CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_DiagSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_DIAG_SEQS_E];
extern CONST(rba_IoExtCj135_RomCh_ctst, RBA_IOEXTCJ135_CONST)  rba_IoExtCj135_DiagCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_DIAG_CHS_E];
extern CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_IniSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_INI_SEQS_E];
extern CONST(rba_IoExtCj135_RomCh_ctst, RBA_IOEXTCJ135_CONST)  rba_IoExtCj135_IniCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_INI_CHS_E];
extern CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_RamSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_RAM_SEQS_E];
extern CONST(rba_IoExtCj135_RamCh_ctst, RBA_IOEXTCJ135_CONST)  rba_IoExtCj135_RamCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_RAM_CHS_E];
extern CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_RegSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_REG_SEQS_E];
extern CONST(rba_IoExtCj135_RegCh_ctst, RBA_IOEXTCJ135_CONST)  rba_IoExtCj135_RegCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_REG_CHS];
extern CONST(rba_IoExtCj135_SpiSeq_ctst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_SoftrstSeq_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_SOFTRST_SEQS_E];
extern CONST(rba_IoExtCj135_RomCh_ctst, RBA_IOEXTCJ135_CONST)  rba_IoExtCj135_SoftrstCh_cas[RBA_IOEXTCJ135_MAX_NUM_DEV][RBA_IOEXTCJ135_NUM_SOFTRST_CHS_E];

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


/* RBA_IOEXTCJ135_CFG_H */
#endif

/*! @} */
