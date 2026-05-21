/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:rba_MemLay_Cfg_Relocation.h$
 *
 * $Author____:SMT6KOR$
 *
 * $Function__:AR40.4.0.0$
 *
 ***********************************************************************************************************************
 * $Domain____:SDOM$
 * $User______:JWI2SI$
 * $Date______:02.11.2015$
 * $Class_____:SWHDR$
 * $Name______:rba_MemLay_Cfg_Relocation$
 * $Variant___:1.23.0_COMMON_PF$
 * $Revision__:0$
 * $Type______:H$
 * $State_____:AVAILABLE$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*
  Rules for relocation:
    - Redirection by tool is limited to sections which end with symbol name.
    - Only sections with the correct symbol appended must be relocated. In addition the section may also contain alignment specifier separated by "."
    - Size_Limits can be either:
         a linker symbol ending with "_SIZE" which specifies the currently free memory
            (automatic calculation from _END/_START if label is not available)
         or a a fix value which specifies the over all limit of the #define.
      It is possible to specify more than one limit at a time (space separated)
    - Automatic limits:
        the sum of output sections of <mem>_sbss
    - Specified entries are to be generated, even if Size_Limit is 0.
    - If present, only entries enclosed by the following symbols must be modified:
        __RELOCATION_<relocation_define>_START __RELOCATION_<relocation_define>_END
      Entries outside must not be modified. Symbols can also be used for tracking the usage of relocation defines
    - The generated #define must contain the sections sorted by the alignment specifier to avoid alignment gaps.

  Open topics:
    - Alignment gaps
    - limitations of addressing modes (16k / 64k)
*/

/* Memory relocation 1.0: relocation_define <- sections ; Size_Limits
PRAM_ALL__text <- .text .text_vle ; __PRAM_FREE_SIZE __ASW0_FREE_SIZE
ASW2__text    <- .text .text_vle ; __ASW2_FREE_SIZE
ASW1__text    <- .text .text_vle ; __ASW1_FREE_SIZE
ASW0__text    <- .text .text_vle ; __ASW0_FREE_SIZE

ASW2__rodata  <- .rodata ; __ASW2_FREE_SIZE
ASW1__rodata  <- .rodata ; __ASW1_FREE_SIZE
ASW0__rodata  <- .rodata ; __ASW0_FREE_SIZE

RAM2__zbss    <- .zbss ; __RAM2_FREE_SIZE
RAM1__zbss    <- .zbss ; __RAM1_FREE_SIZE
RAM0__zbss    <- .zbss ; __RAM0_FREE_SIZE

SYSRAM__sbss  <- .sbss ; __SYSRAM_FREE_SIZE
RAM2__sbss    <- .sbss ; __RAM2_FREE_SIZE
RAM1__sbss    <- .sbss ; __RAM1_FREE_SIZE
RAM0__sbss    <- .sbss ; __RAM0_FREE_SIZE

SYSRAM__sbss_ReIni <- .bss.ReIni ; __SYSRAM_FREE_SIZE
RAM2__sbss_ReIni   <- .bss.ReIni ; __RAM2_FREE_SIZE
RAM1__sbss_ReIni   <- .bss.ReIni ; __RAM1_FREE_SIZE
RAM0__sbss.ReIni   <- .bss.ReIni ; __RAM0_FREE_SIZE

SYSRAM__bss   <- .bss ; __SYSRAM_FREE_SIZE
RAM2__bss     <- .bss ; __RAM2_FREE_SIZE
RAM1__bss     <- .bss ; __RAM1_FREE_SIZE
RAM0__bss     <- .bss ; __RAM0_FREE_SIZE

RAM2__zdata   <- .zdata ; __RAM2_FREE_SIZE
RAM1__zdata   <- .zdata ; __RAM1_FREE_SIZE
RAM0__zdata   <- .zdata ; __RAM0_FREE_SIZE

SYSRAM__sdata <- .sdata ; __SYSRAM_FREE_SIZE
RAM2__sdata   <- .sdata ; __RAM2_FREE_SIZE
RAM1__sdata   <- .sdata ; __RAM1_FREE_SIZE
RAM0__sdata   <- .sdata ; __RAM0_FREE_SIZE

SYSRAM__data  <- .data ; __SYSRAM_FREE_SIZE
RAM2__data    <- .data ; __RAM2_FREE_SIZE
RAM1__data    <- .data ; __RAM1_FREE_SIZE
RAM0__data    <- .data ; __RAM0_FREE_SIZE
*/


/* ********** code ********** */
#define RELOCATION_PRAM_ALL__text

#define RELOCATION_ASW2__text

#if ((MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV2_B) || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2_C2) || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3_C2) || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4_C2))
#define RELOCATION_ASW1__text    \
    *TestCd_*(.CODE_SECTION .CODE_SECTION..TestCd_* .CODE_SECTION.TestCd_*)
#else
#define RELOCATION_ASW1__text
#endif

#define RELOCATION_ASW0__text    \
__RELOCATION_ASW0__text_START = . ; \
__RELOCATION_ASW0__text_END = . - 1;

/* ********** constants ********** */
#define RELOCATION_ASW2__rodata

#define RELOCATION_ASW1__rodata \
    RBA_MEMLAY_ALL_SUBSECTIONS(.rodata.asw1) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_rba_Amu*, .rodata) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_rba_EcuSecu_SecuFlsh.o*, .rodata) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_rba_EcuSecu_SecuFlsh.o*, .rodata.asw1)

#define RELOCATION_ASW0__rodata

/* ********** abs18 addressed variables ********** */
#define RELOCATION_RAM2__zbss

#define RELOCATION_RAM1__zbss

#define RELOCATION_RAM0__zbss

/* ********** small addressed variables ********** */
#define RELOCATION_SYSRAM__sbss_ReIni

#define RELOCATION_RAM2__sbss_ReIni

#define RELOCATION_RAM1__sbss_ReIni

#define RELOCATION_RAM0__sbss_ReIni


#define RELOCATION_SYSRAM__sbss

#define RELOCATION_RAM2__sbss

#define RELOCATION_RAM1__sbss

#define RELOCATION_RAM0__sbss

/* ********** FAR addressed variables ********** */
#define RELOCATION_SYSRAM__bss_ReIni

#define RELOCATION_RAM2__bss_ReIni

#define RELOCATION_RAM1__bss_ReIni

#define RELOCATION_RAM0__bss_ReIni


#if (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2_C2)
#define RELOCATION_SYSRAM__bss                \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*rba_IoExtLib_TestedFlagsTracing.o*, .bss) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_rba_BswSrv_accesstime.o*, .bss) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_Fee.o*, .bss) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*Spi.o*, .bss)
#elif(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#define RELOCATION_SYSRAM__bss                \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_*, .bss) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*rba_IoExtLib_TestedFlagsTracing.o*, .bss) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_rba_BswSrv_accesstime.o*, .bss) \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*Spi.o*, .bss)
#else
#define RELOCATION_SYSRAM__bss
#endif

#define RELOCATION_RAM2__bss

#define RELOCATION_RAM1__bss

#if(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#define RELOCATION_RAM0__bss \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*TestCd_Adc*, .bss)
#else
#define RELOCATION_RAM0__bss
#endif


/* ********** initialized abs18 addressed variables ********** */
#define RELOCATION_RAM2__zdata

#define RELOCATION_RAM1__zdata

#define RELOCATION_RAM0__zdata


/* ********** initialized small addressed variables ********** */
#define RELOCATION_SYSRAM__sdata                              \
__RELOCATION_SYSRAM__sdata_START = . ;                        \
__RELOCATION_SYSRAM__sdata_END = . - 1;                       \

#define RELOCATION_RAM2__sdata                                \
__RELOCATION_RAM2__sdata_START = . ;                          \
__RELOCATION_RAM2__sdata_END = . - 1;                         \

#define RELOCATION_RAM1__sdata                                \
__RELOCATION_RAM1__sdata_START = . ;                          \
__RELOCATION_RAM1__sdata_END = . - 1;                         \

#define RELOCATION_RAM0__sdata                                \
__RELOCATION_RAM0__sdata_START = . ;                          \
__RELOCATION_RAM0__sdata_END = . - 1;                         \


/* ********** initialized FAR addressed variables ********** */
#define RELOCATION_SYSRAM__data                               \
__RELOCATION_SYSRAM__data_START = . ;                         \
__RELOCATION_SYSRAM__data_END = . - 1;                        \

#define RELOCATION_RAM2__data                                 \
__RELOCATION_RAM2__data_START = . ;                           \
__RELOCATION_RAM2__data_END = . - 1;                          \

#define RELOCATION_RAM1__data                                 \
__RELOCATION_RAM1__data_START = . ;                           \
    RBA_MEMLAY_ALL_SUBSECTIONS(.data.var1)                    \
    RBA_MEMLAY_ALL_SUBSECTIONS_OF_FILE(*Port_PBCfg.o*, .data) \
    RBA_MEMLAY_ALL_SUBSECTIONS(.data.rtrt)                    \
__RELOCATION_RAM1__data_END = . - 1;                          \

#define RELOCATION_RAM0__data                                 \
__RELOCATION_RAM0__data_START = . ;                           \
    RBA_MEMLAY_ALL_SUBSECTIONS(.data.var0)                    \
__RELOCATION_RAM0__data_END = . - 1;                          \


