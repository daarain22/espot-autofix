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

/*This functionality of this file is not required for JDP_DEV1*/
#include "rba_MemLay.h"
#include "rba_BswSrv.h"
#if (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV1)


#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
#include "rba_Mpu.h"
#include "rba_Mpu_rba_MemLay.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_Reg.h"
#include RBA_REG_DMI_H
#include RBA_REG_PMI_H
#endif



#define RBA_MEMLAY_START_SEC_CODE
#include "rba_MemLay_MemMap.h"



/* Function for cache activation. */
void rba_MemLay_CacheInit(void)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    uint32 temp1_u32;
    /* Data Cache */
    /* MR12 RULE 9.1, 1.2 VIOLATION: res value is set in marco */
    temp1_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_DMI_CON0_MXCR_OFFSET);
    if((temp1_u32 & 0x02uL) == 2uL)
    {
        Mcu_Rb_ResetEndInit();
        RBA_BSWSRV_IFX_MTCR(RBA_REG_DMI_CON0_MXCR_OFFSET, 0);
        RBA_BSWSRV_IFX_DSYNC();
        Mcu_Rb_SetEndInit();
    }

    /* Instruction Cache */
    /* MR12 RULE 9.1, 1.2 VIOLATION: res value is set in marco */
    temp1_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_PMI_CON0_MXCR_OFFSET);
    if((temp1_u32 & 0x02uL) == 2uL)
    {
        Mcu_Rb_ResetEndInit();
        RBA_BSWSRV_IFX_MTCR(RBA_REG_PMI_CON0_MXCR_OFFSET, 0);
        RBA_BSWSRV_IFX_ISYNC();
        Mcu_Rb_SetEndInit();
    }
#endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* Set the register of the MPU */
    rba_Mpu_SetCoreMpuCfg();
    /*Enable the MPU*/
    rba_Mpu_EnableCoreMpu();

    RBA_BSWSRV_JDP_MSYNC();
    RBA_BSWSRV_JDP_ISYNC();

    /*register L1CSR1 for I cache*/
    /* only invalidate I cache, cache size is not 0  */
    /* MR12 RULE 9.1, 1.2 VIOLATION: res value is set in marco */
    if((RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CFG1_MXSPR_OFFSET) & 0x7FFu) != 0u)
    {
        rba_Mpu_EnableInstructionCache();
    }
    /*register L1CSR0 for D cache*/
    /* only invalidate data cache, cache size is not 0  */
    /* MR12 RULE 9.1, 1.2 VIOLATION: res value is set in marco */
    if((RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CFG0_MXSPR_OFFSET) & 0x7FFu) != 0u)
    {

		rba_Mpu_EnableDataCache();
    }


#endif
}


/* Function to set IMem and DMem Registers for Ram Mirror usage.
 * only necessary for JDP, because feature is IFX with fix address always available.
 */
void rba_MemLay_IMemDMemInit(void)
{

    #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

    uint32 temp1_u32;

    /* Mirror PRAM (IMEM) at address 0x08800000 because call distance is to big with original address */
    /* MR12 RULE 9.1, 1.2 VIOLATION: res value is set in marco */
    temp1_u32=RBA_BSWSRV_JDP_MFDCR(497);
    temp1_u32=temp1_u32 & 0xF7Fu;
    temp1_u32=temp1_u32 | 0x08FBC080u;
    RBA_BSWSRV_JDP_MTDCR(497u,temp1_u32);

    /* set R14 for local RAM access on each Core (RAM_ALL-feature) */
	/* MISRA RULE 3.1 VIOLATION: assembler code valid syntax @ */
    switch(rba_BswSrv_GetPhysCore())
    {
        case 2u: /* physical core 2 == logical core 0 */
        {
            asm volatile ("e_lis   %r14, __RAM0_ALL_START@h");
            asm volatile ("e_or2i  %r14, __RAM0_ALL_START@l");
            break;
        }
        case 0u: /* physical core 0 == logical core 1 */
        {
            asm volatile ("e_lis   %r14, __RAM1_ALL_START@h");
            asm volatile ("e_or2i  %r14, __RAM1_ALL_START@l");
            break;
        }
        #ifdef RBA_MEMLAY_RAM2_START
        case 1u: /* physical core 1 == logical core 2 */
        {
            asm volatile ("e_lis   %r14, __RAM2_ALL_START@h");
            asm volatile ("e_or2i  %r14, __RAM2_ALL_START@l");
            break;
        }
        #endif
        default:
        {
            /* unknown Core */
            RBA_BSWSRV_DEBUG_HALT();
            break;
        }
    }
    #endif
}
#endif

#define RBA_MEMLAY_STOP_SEC_CODE
#include "rba_MemLay_MemMap.h"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
