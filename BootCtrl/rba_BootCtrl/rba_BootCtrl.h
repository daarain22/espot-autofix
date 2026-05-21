/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_BOOTCTRL_H
#define RBA_BOOTCTRL_H


/* ------------------------------------------------------------------------------------------------------------------ */
/* Includes                                                                                                           */
/* ------------------------------------------------------------------------------------------------------------------ */
#ifndef LINK_RUN
#include "Std_Types.h"
#include "Mcu.h"
//#include "rba_Reg.h" /* required for machine family */
#include "rba_BootCtrl_Map.h"
#include "rba_BootCtrl_Target.h"
#include "rba_BootCtrl_Potest.h"
#endif



#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#define write_MSR(Wert) \
asm volatile(      \
        "mtmsr  %0;"   \
        : : "r"(Wert)   \
        );

#define Enable_Interrupt()        \
asm volatile(                     \
        "mfmsr   %r3;"            \
        "e_or2i  %r3, 0x8000;"    \
        "mtmsr   %r3;"            \
        );
#endif

#define BOOTCTRL_TPROT    1

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#define RBA_BOOTCTRL_HEADER_START       RBA_MEMLAY_UL(0x80000000)
#define RBA_BOOTCTRL_HEADER_END         RBA_MEMLAY_UL(0x8000001F)
#define RBA_BOOTCTRL_CODE_START         RBA_MEMLAY_BOOTCTRL_START
#define RBA_BOOTCTRL_CODE_END           RBA_MEMLAY_BOOTCTRL_END
#define RBA_BOOTCTRL_CODE2_START        RBA_MEMLAY_UL(0x80020020)
#define RBA_BOOTCTRL_CODE2_END          RBA_MEMLAY_UL(0x80027FFF)
#define RBA_BOOTCTRL_HEADER2_START      RBA_MEMLAY_UL(0x80020000)
#define RBA_BOOTCTRL_ERASE_BOOT2_START  RBA_MEMLAY_UL(0x8001C000)
#define RBA_BOOTCTRL_ERASE_BOOT2_END    RBA_MEMLAY_UL(0x8002FFFF)
#define RBA_BOOTCTRL_DMI_RAM_START      RBA_MEMLAY_RAM0_START
#define RBA_BOOTCTRL_DMI_RAM_END        RBA_MEMLAY_RAM0_END
#define RBA_BOOTCTRL_PMI_RAM_START      RBA_MEMLAY_PRAM0_START
#define RBA_BOOTCTRL_PMI_RAM_END        RBA_MEMLAY_PRAM0_END


#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#define RBA_BOOTCTRL_HEADER_START       RBA_MEMLAY_UL(0x08FC0000)
#define RBA_BOOTCTRL_HEADER_END         RBA_MEMLAY_UL(0x08FC001F)
#define RBA_BOOTCTRL_CODE_START         RBA_MEMLAY_BOOTCTRL_START
#define RBA_BOOTCTRL_CODE_END           RBA_MEMLAY_BOOTCTRL_END
#define RBA_BOOTCTRL_CODE2_START        RBA_MEMLAY_UL(0x09000020)
#define RBA_BOOTCTRL_CODE2_END          RBA_MEMLAY_UL(0x08FEFFFF)
#define RBA_BOOTCTRL_HEADER2_START      RBA_MEMLAY_UL(0x09000000)
#define RBA_BOOTCTRL_ERASE_BOOT21_START RBA_MEMLAY_UL(0x08FD8000)
#define RBA_BOOTCTRL_ERASE_BOOT21_END   RBA_MEMLAY_UL(0x08FFFFFF)
#define RBA_BOOTCTRL_ERASE_BOOT2_START  RBA_MEMLAY_UL(0x09000000)
#define RBA_BOOTCTRL_ERASE_BOOT2_END    RBA_MEMLAY_UL(0x0903FFFF)
#define RBA_BOOTCTRL_DMI_RAM_START      RBA_MEMLAY_RAM0_START
#define RBA_BOOTCTRL_DMI_RAM_END        RBA_MEMLAY_RAM0_END
#define RBA_BOOTCTRL_PMI_RAM_START      RBA_MEMLAY_PRAM0_START
#define RBA_BOOTCTRL_PMI_RAM_END        RBA_MEMLAY_PRAM0_END
#endif

#define RBA_BOOTCTRL_CONFIG_SIZE        512
/* TODO: 0x540 durch #define von Memlay ersetzen */
#define RBA_BOOTCTRL_CONFIG_START       RBA_BOOTCTRL_CODE_END - RBA_BOOTCTRL_CONFIG_SIZE - 0x540 + 1

#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
