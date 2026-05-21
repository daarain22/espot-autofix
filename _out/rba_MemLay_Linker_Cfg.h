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
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_MEMLAY_LCFG_H
#define RBA_MEMLAY_LCFG_H

#include "Mcu_Cfg_Machine.h"

/* add uL suffix if file is used in C context */
#ifdef LINK_RUN
#  define RBA_MEMLAY_UL(x) x
#else
#  define RBA_MEMLAY_UL(x) x##uL
#endif
#if ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV1))
#        define RBA_MEMLAY_REAL_RAM0_END     RBA_MEMLAY_RAM0_END
#        define RBA_MEMLAY_REAL_RAM1_END     RBA_MEMLAY_RAM1_END
#        define RBA_MEMLAY_REAL_SYSRAM_END   (RBA_MEMLAY_ECUSECU_FIXRAM_START - 1)
#elif ((MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV1))
#    define RBA_MEMLAY_REAL_RAM0_END     (RBA_MEMLAY_ECUSECU_FIXRAM_START -1)
#else
#    define RBA_MEMLAY_REAL_RAM0_END     (RBA_MEMLAY_CB_FIXRAM_START -1)
#    define RBA_MEMLAY_REAL_RAM1_END     (RBA_MEMLAY_ECUSECU_FIXRAM_START - 1)
#    define RBA_MEMLAY_REAL_SYSRAM_END   RBA_MEMLAY_SYSRAM_END
#endif



#define RBA_MEMLAY_ENVRAM_CONF_SIZE 0x2800
#define RBA_MEMLAY_BOOTCTRL_ABSOLUT_START RBA_MEMLAY_UL(0x80000000)
#define RBA_MEMLAY_EPILOG_SIZE RBA_MEMLAY_UL(0x520) 

#define RBA_MEMLAY_EDRAM_START        RBA_MEMLAY_UL(0xBF000000)
#define RBA_MEMLAY_EDRAM_END          RBA_MEMLAY_UL(0xBF1FFFFF)

#define RBA_MEMLAY_EDRAM_DYN_START    RBA_MEMLAY_UL(0xBF000000)
#define RBA_MEMLAY_EDRAM_DYN_END      RBA_MEMLAY_UL(0xBF1EFFFF)

#define RBA_MEMLAY_EDRAM_EHOOKS_SIZE  RBA_MEMLAY_UL(0x0)

#define RBA_MEMLAY_EDRAM_FIXRAM_SIZE  RBA_MEMLAY_UL(0x10000)

#define RBA_MEMLAY_NUM_OVERLAY_TOTAL        32u
#define RBA_MEMLAY_NUM_OVERLAY_CAL          32u
#define RBA_MEMLAY_NUM_OVERLAY_ETKS_START   0u
#define RBA_MEMLAY_NUM_OVERLAY_ETKS         31u

#define RBA_MEMLAY_OFFSET_NONCACHED 0x20000000
#ifdef LINK_RUN
OUTPUT_FORMAT("elf32-tricore", "elf32-tricore", "elf32-tricore")
OUTPUT_ARCH(tricore)
#endif

#define RBA_MEMLAY_DATA_RAM_ALL             RBA_MEMLAY_UL(0xD0000000)
#define RBA_MEMLAY_CODE_RAM_ALL             RBA_MEMLAY_UL(0xC0000000)
#define RBA_MEMLAY_CODE_RAM_ALL_SIZE        RBA_MEMLAY_UL(0x8000)
#define RBA_MEMLAY_FIRMWARE_END             RBA_MEMLAY_UL(0x70001FFF)
#define RBA_MEMLAY_EXTERN_TEMPRAM_END       RBA_MEMLAY_UL(0x70007FFF)
#define RBA_MEMLAY_EXTERN_TEMPRAM1_START    RBA_MEMLAY_UL(0x60000000)
#define RBA_MEMLAY_EXTERN_TEMPRAM1_END      RBA_MEMLAY_UL(0x60033FFF)
#define RBA_MEMLAY_EXTERN_TEMPRAM2_START    RBA_MEMLAY_UL(0x50000000)
#define RBA_MEMLAY_EXTERN_TEMPRAM2_END      RBA_MEMLAY_UL(0x50033FFF)
#define RBA_MEMLAY_EXTERN_TEMPSYSRAM_START  RBA_MEMLAY_UL(0xB0000000)
#define RBA_MEMLAY_EXTERN_TEMPSYSRAM_END    RBA_MEMLAY_UL(0xB0005FFF)
#define RBA_MEMLAY_ECUSECU_FIXRAM_START     RBA_MEMLAY_UL(0x6003B000)
#define RBA_MEMLAY_ECUSECU_FIXRAM_END       RBA_MEMLAY_UL(0x6003BFFF)
#define RBA_MEMLAY_CB_FIXRAM_START          RBA_MEMLAY_UL(0x7001DC00)
#define RBA_MEMLAY_CB_FIXRAM_END            RBA_MEMLAY_UL(0x7001DDFF)
#define RBA_MEMLAY_BOOTCTRL_FIXRAM_START    RBA_MEMLAY_UL(0x7001DE00)
#define RBA_MEMLAY_BOOTCTRL_FIXRAM_END      RBA_MEMLAY_UL(0x7001DFFF)
#define RBA_MEMLAY_EXTERN_TEMPRAM_START     RBA_MEMLAY_UL(0x70000000)
#define RBA_MEMLAY_ADR_DATA_FRZ_MAILBOX    RBA_MEMLAY_BOOTCTRL_FIXRAM_START 

/* Memlay layout configuration of CB */
#define RBA_MEMLAY_CB_START         RBA_MEMLAY_UL(0x8001C000)
#define RBA_MEMLAY_CB_END           RBA_MEMLAY_UL(0x80037FFF)

/* Memlay layout configuration of ASW1 */
#define RBA_MEMLAY_ASW1_START       RBA_MEMLAY_UL(0x80200000)
#define RBA_MEMLAY_ASW1_END         RBA_MEMLAY_UL(0x802FFFFF)

/* Memlay layout configuration of ASW0 */
#define RBA_MEMLAY_ASW0_START       RBA_MEMLAY_UL(0x80080000)
#define RBA_MEMLAY_ASW0_END         RBA_MEMLAY_UL(0x801FFFFF)

/* Memlay layout configuration of ASW2 */
#define RBA_MEMLAY_ASW2_START       RBA_MEMLAY_UL(0x80038000)
#define RBA_MEMLAY_ASW2_END         RBA_MEMLAY_UL(0x8005FFFF)

/* Memlay layout configuration of DS0 */
#define RBA_MEMLAY_DS0_START        RBA_MEMLAY_UL(0x80340000)
#define RBA_MEMLAY_DS0_END          RBA_MEMLAY_UL(0x803FFFFF)

/* Memlay layout configuration of VDS */
#define RBA_MEMLAY_VDS_START        RBA_MEMLAY_UL(0x80300000)
#define RBA_MEMLAY_VDS_END          RBA_MEMLAY_UL(0x8033FFFF)

/* Memlay layout configuration of ECUSECUSRV0 */
#define RBA_MEMLAY_ECUSECUSRV0_START RBA_MEMLAY_UL(0x80010000)
#define RBA_MEMLAY_ECUSECUSRV0_END  RBA_MEMLAY_UL(0x80017FFF)

/* Memlay layout configuration of BOOTCTRL */
#define RBA_MEMLAY_BOOTCTRL_START   RBA_MEMLAY_UL(0x80000020)
#define RBA_MEMLAY_BOOTCTRL_END     RBA_MEMLAY_UL(0x8000BFFF)

/* User defined memory blocks */
/* Memlay layout configuration of HSM0 */
#define RBA_MEMLAY_HSM0_START       RBA_MEMLAY_UL(0x80018100)
#define RBA_MEMLAY_HSM0_END         RBA_MEMLAY_UL(0x8001BFFF)

/* Memlay layout configuration of HSM1 */
#define RBA_MEMLAY_HSM1_START       RBA_MEMLAY_UL(0x80060100)
#define RBA_MEMLAY_HSM1_END         RBA_MEMLAY_UL(0x8007FFFF)

/* Memlay layout configuration of HSM0_VECT */
#define RBA_MEMLAY_HSM0_VECT_START  RBA_MEMLAY_UL(0x80018000)
#define RBA_MEMLAY_HSM0_VECT_END    RBA_MEMLAY_UL(0x800180FF)

/* Memlay layout configuration of HSM1_VECT */
#define RBA_MEMLAY_HSM1_VECT_START  RBA_MEMLAY_UL(0x80060000)
#define RBA_MEMLAY_HSM1_VECT_END    RBA_MEMLAY_UL(0x800600FF)

/* Memlay layout configuration of OLDA */
#define RBA_MEMLAY_OLDA_START       RBA_MEMLAY_UL(0xAFE70000)
#define RBA_MEMLAY_OLDA_END         RBA_MEMLAY_UL(0xAFE77FFF)

/* Memlay layout configuration of SYSRAM */
#define RBA_MEMLAY_SYSRAM_START     RBA_MEMLAY_UL(0xB0000000)
#define RBA_MEMLAY_SYSRAM_END       RBA_MEMLAY_UL(0xB0007FFF)

/* Memlay layout configuration of PRAM0 */
#define RBA_MEMLAY_PRAM0_START      RBA_MEMLAY_UL(0x70100000)
#define RBA_MEMLAY_PRAM0_END        RBA_MEMLAY_UL(0x70107FFF)

/* Memlay layout configuration of PRAM1 */
#define RBA_MEMLAY_PRAM1_START      RBA_MEMLAY_UL(0x60100000)
#define RBA_MEMLAY_PRAM1_END        RBA_MEMLAY_UL(0x60107FFF)

/* Memlay layout configuration of PRAM2 */
#define RBA_MEMLAY_PRAM2_START      RBA_MEMLAY_UL(0x50100000)
#define RBA_MEMLAY_PRAM2_END        RBA_MEMLAY_UL(0x50107FFF)

/* Memlay layout configuration of RAM0 */
#define RBA_MEMLAY_RAM0_START       RBA_MEMLAY_UL(0x70000000)
#define RBA_MEMLAY_RAM0_END         RBA_MEMLAY_UL(0x7001DFFF)

/* Memlay layout configuration of RAM1 */
#define RBA_MEMLAY_RAM1_START       RBA_MEMLAY_UL(0x60000000)
#define RBA_MEMLAY_RAM1_END         RBA_MEMLAY_UL(0x6003BFFF)

/* Memlay layout configuration of RAM2 */
#define RBA_MEMLAY_RAM2_START       RBA_MEMLAY_UL(0x50000000)
#define RBA_MEMLAY_RAM2_END         RBA_MEMLAY_UL(0x5003BFFF)

/* Memlay layout configuration of EDRAM_FIXVAR */
#define RBA_MEMLAY_EDRAM_FIXVAR_START RBA_MEMLAY_UL(0xBF1F8000)
#define RBA_MEMLAY_EDRAM_FIXVAR_END RBA_MEMLAY_UL(0xBF1FFFFF)

/* Memlay layout configuration of EDRAM_FIXCAL */
#define RBA_MEMLAY_EDRAM_FIXCAL_START RBA_MEMLAY_UL(0xBF1F0000)
#define RBA_MEMLAY_EDRAM_FIXCAL_END RBA_MEMLAY_UL(0xBF1F7FFF)

#define RBA_MEMLAY_STACK_CPU0   2048
#define RBA_MEMLAY_STACK_CPU1   2048
#define RBA_MEMLAY_STACK_CPU2   2048

#endif

