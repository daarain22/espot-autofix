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

#ifndef RBA_REG_H
#define RBA_REG_H

#include "Std_Types.h"
#include "Mcu_Cfg_Machine.h"
/**
 ***************************************************************************************************
 * \moduledescription
 *                Register access macros for peripheral modules
 *
 * \scope            [API]
 ***************************************************************************************************
*/

/*
 * internal macro definitions
 */

/* build register structure identifier */
#define rba_Reg_REGS(mod,reg) (mod.reg)

/* build name of bit(field) position #define */
#define rba_Reg_POS(mod,bit) (RBA_REG_##mod##_##bit##_POS)

/* build name of bit(field) length #define */
#define rba_Reg_LEN(mod,bit) (RBA_REG_##mod##_##bit##_LEN)

/* build a mask with ones at the bit position(s) of a specified bit(field) */
#define rba_Reg_MSK(mod,bit) ((uint32)(((uint32)(1uLL << (rba_Reg_LEN(mod,bit))) - 1uLL) << (rba_Reg_POS(mod,bit))))

/**
 ***************************************************************************************************
 * rba_Reg_SetBit(mod,reg,bit).
 *
 * Set a bit in a peripheral module register to "1".
 * This macro uses the optimum addressing mode for each peripheral module,
 * e.g. single bit instructions (st.t) if possible.
 *
 * \param mod - peripheral module to work on (e.g. ADC0, CAN...)
 * \param reg - register on this peripheral
 * \param bit - bit to be set
 ***************************************************************************************************
 */

#define rba_Reg_SetBit(mod,reg,bit) rba_Reg_SET_BIT_STD(mod,reg,bit)

/**
 ***************************************************************************************************
 * rba_Reg_ClrBit(mod,reg,bit).
 *
 * Set a bit in a peripheral module register to "0".
 * This macro uses the optimum addressing mode for each peripheral module,
 * e.g. single bit instructions (st.t) if possible.
 *
 * \param mod - peripheral module to work on (e.g. ADC0, CAN...)
 * \param reg - register on this peripheral
 * \param bit - bit to be cleared
 ***************************************************************************************************
 */

#define rba_Reg_ClrBit(mod,reg,bit) rba_Reg_CLR_BIT_STD(mod,reg,bit)

/**
 ***************************************************************************************************
 * rba_Reg_PutBit(mod,reg,bit,val).
 *
 * Set the value of a bit in a peripheral register
 * This macro uses the optimum addressing mode for each peripheral module,
 * e.g. single bit instructions (st.t) if possible.
 *
 * \param mod - peripheral module to work on (e.g. ADC0, CAN...)
 * \param reg - register on this peripheral
 * \param bit - bit to be set
 * \param val - value
 ***************************************************************************************************
 */

#define rba_Reg_PutBit(mod,reg,bit,val) rba_Reg_PUT_BIT_STD(mod,reg,bit,val)

/**
 ***************************************************************************************************
 * rba_reg_GetBit(mod,reg,bit).
 *
 * Read the value of a bit in a peripheral register
 *
 * \param mod - peripheral module to work on (e.g. ADC0, CAN...)
 * \param reg - register on this peripheral
 * \param bit - bit to be read
 * \return value of the bit (0/1)
 ***************************************************************************************************
 */

#define rba_Reg_GetBit(mod,reg,bit)                                   \
            ( (boolean)((rba_Reg_REGS(mod,reg) & rba_Reg_MSK(mod,bit)) != 0uL ) )

/**
 ***************************************************************************************************
 * rba_Reg_SetBitField(mod,reg,bitfield,val).
 *
 * Set a bitfield (or a single bit) in a peripheral module register to a specified value
 *
 * \param mod      - peripheral module to work on (e.g. ADC0, CAN...)
 * \param reg      - register on this peripheral
 * \param bitfield - bit or bitfield to be modified
 * \param val      - desired value for bit(field)
 ***************************************************************************************************
 */

#define rba_Reg_SetBitField(mod, reg, bitfield, val)                                        \
        ( rba_Reg_REGS(mod,reg) =   ( rba_Reg_REGS(mod,reg) & ~rba_Reg_MSK(mod,bitfield) )                     \
                          | ( (((uint32)(val)) << rba_Reg_POS(mod,bitfield)) & rba_Reg_MSK(mod,bitfield) ) )

/**
 ***************************************************************************************************
 * rba_Reg_GetBitField(mod,reg,bit).
 *
 * Read the value of a bit in a peripheral register
 *
 * \param mod      - peripheral module to work on (e.g. ADC0, CAN...)
 * \param reg      - register on this peripheral
 * \param bitfield - bitfield to be read
 * \return value of the bitfiled
 ***************************************************************************************************
 */

#define rba_Reg_GetBitField(mod, reg, bitfield)                                 \
            ((rba_Reg_REGS(mod,reg) & rba_Reg_MSK(mod,bitfield)) >> rba_Reg_POS(mod,bitfield))

/**
 ***************************************************************************************************
 * rba_Reg_Mask(bit).
 *
 * Return a bitmask for the specified bit/bitfield which can be used for logical operations
 *
 * \param bit - bit(field) for which a bitmask should be created
 * \return bitmask, contains "1" at the bit position(s) occupied by the specified bit(field)
 ***************************************************************************************************
 */

#define rba_Reg_Mask(mod,reg,bit) rba_Reg_MSK(mod,bit)

/**
 ***************************************************************************************************
 * rba_Reg_Shift(bit).
 *
 * Return the number of bits a value must be shifted to "fit" into the specified bit(field).
 * A possible use case is to extract a bitfield by ANDing a mask created with Reg_Mask() to the
 * register value and right-shifting the result by Reg_Shift().
 *
 * \param bit - bit(field) for which the shift value is to be determined
 * \return shift count
 ***************************************************************************************************
 */

#define rba_Reg_Shift(mod,reg,bit) rba_Reg_POS(mod,bit)

/*
 ***************************************************************************************************
 * Set a bit in a peripheral register to "1", use standard addressing
 ***************************************************************************************************
 */

#define rba_Reg_SET_BIT_STD(mod, reg, bit)                                     \
            ( rba_Reg_REGS(mod,reg) |= rba_Reg_MSK(mod,bit) )

/*
 ***************************************************************************************************
 * Set a bit in a peripheral register to "0", use standard addressing
 ***************************************************************************************************
 */

#define rba_Reg_CLR_BIT_STD(mod, reg, bit)                                     \
            ( rba_Reg_REGS(mod,reg) &= ~rba_Reg_MSK(mod,bit) )

/*
 ***************************************************************************************************
 * Set a bit in a peripheral register to a given value, use standard addressing
 ***************************************************************************************************
 */

#define rba_Reg_PUT_BIT_STD(mod, reg, bit, val)                                \
            ( rba_Reg_REGS(mod,reg) = ((uint32)(val) != 0uL) ?                              \
                              (rba_Reg_REGS(mod,reg) | rba_Reg_MSK(mod,bit)) :              \
                              (rba_Reg_REGS(mod,reg) & ~rba_Reg_MSK(mod,bit)))

/*
 ***************************************************************************************************
 * For each bit manipulation function, the optimum method is defined specifically for each
 * peripheral module. For those modules located in the first 16kByte of Segment 15,
 * absolute addressing is possible. For the other modules, standard addressing modes
 * have to be applied.
 ***************************************************************************************************
 */

/*
 * hardware specific addressing for MCU_RB_IFX_UC1_DEV3
 */
#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
#define RBA_REG_ADMA_H          "rba_Reg_adma_ifx_dev3.h"
#define RBA_REG_AGBT_H          "rba_Reg_agbt_ifx_dev3.h"
#define RBA_REG_AMU_H           "rba_Reg_amu_ifx_dev3.h"
#define RBA_REG_ASCLIN_H        "rba_Reg_asclin_ifx_dev3.h"
#define RBA_REG_BMU_H           "rba_Reg_bmu_ifx_dev3.h"
#define RBA_REG_CAN_H           "rba_Reg_can_ifx_dev3.h"
#define RBA_REG_CBS_H           "rba_Reg_cbs_ifx_dev3.h"
#define RBA_REG_CCU6_H          "rba_Reg_ccu6_ifx_dev3.h"
#define RBA_REG_CIF_H           "rba_Reg_cif_ifx_dev3.h"
#define RBA_REG_CORE_H          "rba_Reg_core_ifx_dev3.h"
#define RBA_REG_CPU_H           "rba_Reg_cpu_ifx_dev3.h"
#define RBA_REG_CSFR_H          "rba_Reg_csfr_ifx_dev3.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_ifx_dev3.h"
#define RBA_REG_DMI_H           "rba_Reg_dmi_ifx_dev3.h"
#define RBA_REG_DSADC_H         "rba_Reg_dsadc_ifx_dev3.h"
#define RBA_REG_EBCU_H          "rba_Reg_ebcu_ifx_dev3.h"
#define RBA_REG_EMEM_H          "rba_Reg_emem_ifx_dev3.h"
#define RBA_REG_ERAY_H          "rba_Reg_eray_ifx_dev3.h"
#define RBA_REG_ETH_H           "rba_Reg_eth_ifx_dev3.h"
#define RBA_REG_FCE_H           "rba_Reg_fce_ifx_dev3.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_ifx_dev3.h"
#define RBA_REG_FPU_H           "rba_Reg_fpu_ifx_dev3.h"
#define RBA_REG_GENERAL_H       "rba_Reg_general_ifx_dev3.h"
#define RBA_REG_GPR_H           "rba_Reg_gpr_ifx_dev3.h"
#define RBA_REG_GPT12_H         "rba_Reg_gpt12_ifx_dev3.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_ifx_dev3.h"
#define RBA_REG_HSCT_H          "rba_Reg_hsct_ifx_dev3.h"
#define RBA_REG_HSSL_H          "rba_Reg_hssl_ifx_dev3.h"
#define RBA_REG_INT_H           "rba_Reg_int_ifx_dev3.h"
#define RBA_REG_IOM_H           "rba_Reg_iom_ifx_dev3.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_ifx_dev3.h"
#define RBA_REG_LMU_H           "rba_Reg_lmu_ifx_dev3.h"
#define RBA_REG_MCDS_H          "rba_Reg_mcds_ifx_dev3.h"
#define RBA_REG_MCHK_H          "rba_Reg_mchk_ifx_dev3.h"
#define RBA_REG_MMU_H           "rba_Reg_mmu_ifx_dev3.h"
#define RBA_REG_MPR_H           "rba_Reg_mpr_ifx_dev3.h"
#define RBA_REG_MSC_H           "rba_Reg_msc_ifx_dev3.h"
#define RBA_REG_MTU_H           "rba_Reg_mtu_ifx_dev3.h"
#define RBA_REG_OVC_H           "rba_Reg_ovc_ifx_dev3.h"
#define RBA_REG_PMI_H           "rba_Reg_pmi_ifx_dev3.h"
#define RBA_REG_PMU_H           "rba_Reg_pmu_ifx_dev3.h"
#define RBA_REG_PORT_H          "rba_Reg_port_ifx_dev3.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_ifx_dev3.h"
#define RBA_REG_QSPI_H          "rba_Reg_qspi_ifx_dev3.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_ifx_dev3.h"
#define RBA_REG_SBCU_H          "rba_Reg_sbcu_ifx_dev3.h"
#define RBA_REG_SCU_H           "rba_Reg_scu_ifx_dev3.h"
#define RBA_REG_SDMA_H          "rba_Reg_sdma_ifx_dev3.h"
#define RBA_REG_SENT_H          "rba_Reg_sent_ifx_dev3.h"
#define RBA_REG_SMU_H           "rba_Reg_smu_ifx_dev3.h"
#define RBA_REG_SPROT_H         "rba_Reg_sprot_ifx_dev3.h"
#define RBA_REG_SRC_H           "rba_Reg_src_ifx_dev3.h"
#define RBA_REG_STM_H           "rba_Reg_stm_ifx_dev3.h"
#define RBA_REG_VADC_H          "rba_Reg_vadc_ifx_dev3.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_ifx_dev3.h"

/*
 * hardware specific addressing for MCU_RB_IFX_UC1_DEV3_B
  */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_B)
#define RBA_REG_ADMA_H          "rba_Reg_adma_ifx_dev3b.h"
#define RBA_REG_AGBT_H          "rba_Reg_agbt_ifx_dev3b.h"
#define RBA_REG_ASCLIN_H        "rba_Reg_asclin_ifx_dev3b.h"
#define RBA_REG_AMU_H           "rba_Reg_amu_ifx_dev3b.h"
#define RBA_REG_CAN_H           "rba_Reg_can_ifx_dev3b.h"
#define RBA_REG_CBS_H           "rba_Reg_cbs_ifx_dev3b.h"
#define RBA_REG_CCU6_H          "rba_Reg_ccu6_ifx_dev3b.h"
#define RBA_REG_CORE_H          "rba_Reg_core_ifx_dev3b.h"
#define RBA_REG_CPU_H           "rba_Reg_cpu_ifx_dev3b.h"
#define RBA_REG_CSFR_H          "rba_Reg_csfr_ifx_dev3b.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_ifx_dev3b.h"
#define RBA_REG_DMI_H           "rba_Reg_dmi_ifx_dev3b.h"
#define RBA_REG_DSADC_H         "rba_Reg_dsadc_ifx_dev3b.h"
#define RBA_REG_EBCU_H          "rba_Reg_ebcu_ifx_dev3b.h"
#define RBA_REG_EMEM_H          "rba_Reg_emem_ifx_dev3b.h"
#define RBA_REG_ERAY_H          "rba_Reg_eray_ifx_dev3b.h"
#define RBA_REG_ETH_H           "rba_Reg_eth_ifx_dev3b.h"
#define RBA_REG_FCE_H           "rba_Reg_fce_ifx_dev3b.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_ifx_dev3b.h"
#define RBA_REG_FPU_H           "rba_Reg_fpu_ifx_dev3b.h"
#define RBA_REG_GPR_H           "rba_Reg_gpr_ifx_dev3b.h"
#define RBA_REG_GPT12_H         "rba_Reg_gpt12_ifx_dev3b.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_ifx_dev3b.h"
#define RBA_REG_HSCT_H          "rba_Reg_hsct_ifx_dev3b.h"
#define RBA_REG_HSSL_H          "rba_Reg_hssl_ifx_dev3b.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_ifx_dev3b.h"
#define RBA_REG_INT_H           "rba_Reg_int_ifx_dev3b.h"
#define RBA_REG_IOM_H           "rba_Reg_iom_ifx_dev3b.h"
#define RBA_REG_LMU_H           "rba_Reg_lmu_ifx_dev3b.h"
#define RBA_REG_MCDS_H          "rba_Reg_mcds_ifx_dev3b.h"
#define RBA_REG_MMU_H           "rba_Reg_mmu_ifx_dev3b.h"
#define RBA_REG_MPR_H           "rba_Reg_mpr_ifx_dev3b.h"
#define RBA_REG_MSC_H           "rba_Reg_msc_ifx_dev3b.h"
#define RBA_REG_MTU_H           "rba_Reg_mtu_ifx_dev3b.h"
#define RBA_REG_OVC_H           "rba_Reg_ovc_ifx_dev3b.h"
#define RBA_REG_PMI_H           "rba_Reg_pmi_ifx_dev3b.h"
#define RBA_REG_PMU_H           "rba_Reg_pmu_ifx_dev3b.h"
#define RBA_REG_PORT_H          "rba_Reg_port_ifx_dev3b.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_ifx_dev3b.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_ifx_dev3b.h"
#define RBA_REG_QSPI_H          "rba_Reg_qspi_ifx_dev3b.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_ifx_dev3b.h"
#define RBA_REG_SBCU_H          "rba_Reg_sbcu_ifx_dev3b.h"
#define RBA_REG_SCU_H           "rba_Reg_scu_ifx_dev3b.h"
#define RBA_REG_SENT_H          "rba_Reg_sent_ifx_dev3b.h"
#define RBA_REG_SMU_H           "rba_Reg_smu_ifx_dev3b.h"
#define RBA_REG_SPROT_H         "rba_Reg_sprot_ifx_dev3b.h"
#define RBA_REG_SRC_H           "rba_Reg_src_ifx_dev3b.h"
#define RBA_REG_STM_H           "rba_Reg_stm_ifx_dev3b.h"
#define RBA_REG_VADC_H          "rba_Reg_vadc_ifx_dev3b.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_ifx_dev3b.h"

/*
 * hardware specific addressing for MCU_RB_IFX_UC1_DEV2_B
  */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV2_B)
#define RBA_REG_AMU_H           "rba_Reg_amu_ifx_dev3b.h"
#define RBA_REG_ASCLIN_H        "rba_Reg_asclin_ifx_dev2b.h"
#define RBA_REG_CAN_H           "rba_Reg_can_ifx_dev2b.h"
#define RBA_REG_CBS_H           "rba_Reg_cbs_ifx_dev2b.h"
#define RBA_REG_CCU6_H          "rba_Reg_ccu6_ifx_dev2b.h"
#define RBA_REG_CIF_H           "rba_Reg_cif_ifx_dev2b.h"
#define RBA_REG_CIFBBB_H        "rba_Reg_cifbbb_ifx_dev2b.h"
#define RBA_REG_CIFDP_H         "rba_Reg_cifdp_ifx_dev2b.h"
#define RBA_REG_CIFEP_H         "rba_Reg_cifep_ifx_dev2b.h"
#define RBA_REG_CIFISP_H        "rba_Reg_cifisp_ifx_dev2b.h"
#define RBA_REG_CIFISPIS_H      "rba_Reg_cifispis_ifx_dev2b.h"
#define RBA_REG_CIFJPE_H        "rba_Reg_cifjpe_ifx_dev2b.h"
#define RBA_REG_CIFLDS_H        "rba_Reg_ciflds_ifx_dev2b.h"
#define RBA_REG_CIFMI_H         "rba_Reg_cifmi_ifx_dev2b.h"
#define RBA_REG_CIFMIEP_H       "rba_Reg_cifmiep_ifx_dev2b.h"
#define RBA_REG_CIFWD_H         "rba_Reg_cifwd_ifx_dev2b.h"
#define RBA_REG_CORE_H          "rba_Reg_core_ifx_dev2b.h"
#define RBA_REG_CPU_H           "rba_Reg_cpu_ifx_dev2b.h"
#define RBA_REG_CSFR_H          "rba_Reg_csfr_ifx_dev2b.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_ifx_dev2b.h"
#define RBA_REG_DMI_H           "rba_Reg_dmi_ifx_dev2b.h"
#define RBA_REG_DSADC_H         "rba_Reg_dsadc_ifx_dev2b.h"
#define RBA_REG_EMEM_H          "rba_Reg_emem_ifx_dev2b.h"
#define RBA_REG_ERAY_H          "rba_Reg_eray_ifx_dev2b.h"
#define RBA_REG_ETH_H           "rba_Reg_eth_ifx_dev2b.h"
#define RBA_REG_FCE_H           "rba_Reg_fce_ifx_dev2b.h"
#define RBA_REG_FFT_H           "rba_Reg_fft_ifx_dev2b.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_ifx_dev2b.h"
#define RBA_REG_FPU_H           "rba_Reg_fpu_ifx_dev2b.h"
#define RBA_REG_GPR_H           "rba_Reg_gpr_ifx_dev2b.h"
#define RBA_REG_GPT12_H         "rba_Reg_gpt12_ifx_dev2b.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_ifx_dev2b.h"
#define RBA_REG_HSCT_H          "rba_Reg_hsct_ifx_dev2b.h"
#define RBA_REG_HSSL_H          "rba_Reg_hssl_ifx_dev2b.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_ifx_dev2b.h"
#define RBA_REG_INT_H           "rba_Reg_int_ifx_dev2b.h"
#define RBA_REG_IOM_H           "rba_Reg_iom_ifx_dev2b.h"
#define RBA_REG_LMU_H           "rba_Reg_lmu_ifx_dev2b.h"
#define RBA_REG_MMU_H           "rba_Reg_mmu_ifx_dev2b.h"
#define RBA_REG_MPR_H           "rba_Reg_mpr_ifx_dev2b.h"
#define RBA_REG_MSC_H           "rba_Reg_msc_ifx_dev2b.h"
#define RBA_REG_MTU_H           "rba_Reg_mtu_ifx_dev2b.h"
#define RBA_REG_OVC_H           "rba_Reg_ovc_ifx_dev2b.h"
#define RBA_REG_PMI_H           "rba_Reg_pmi_ifx_dev2b.h"
#define RBA_REG_PMU_H           "rba_Reg_pmu_ifx_dev2b.h"
#define RBA_REG_PORT_H          "rba_Reg_port_ifx_dev2b.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_ifx_dev2b.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_ifx_dev2b.h"
#define RBA_REG_QSPI_H          "rba_Reg_qspi_ifx_dev2b.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_ifx_dev2b.h"
#define RBA_REG_SBCU_H          "rba_Reg_sbcu_ifx_dev2b.h"
#define RBA_REG_SCU_H           "rba_Reg_scu_ifx_dev2b.h"
#define RBA_REG_SENT_H          "rba_Reg_sent_ifx_dev2b.h"
#define RBA_REG_SMU_H           "rba_Reg_smu_ifx_dev2b.h"
#define RBA_REG_SPROT_H         "rba_Reg_sprot_ifx_dev2b.h"
#define RBA_REG_SRC_H           "rba_Reg_src_ifx_dev2b.h"
#define RBA_REG_STM_H           "rba_Reg_stm_ifx_dev2b.h"
#define RBA_REG_VADC_H          "rba_Reg_vadc_ifx_dev2b.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_ifx_dev2b.h"


/*
 * hardware specific addressing for MCU_RB_IFX_UC1_DEV3_C
  */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)
#define RBA_REG_ADMA_H          "rba_Reg_adma_ifx_dev3c.h"
#define RBA_REG_AGBT_H          "rba_Reg_agbt_ifx_dev3c.h"
#define RBA_REG_ASCLIN_H        "rba_Reg_asclin_ifx_dev3c.h"
#define RBA_REG_AMU_H           "rba_Reg_amu_ifx_dev3b.h"
#define RBA_REG_CAN_H           "rba_Reg_can_ifx_dev3c.h"
#define RBA_REG_CBS_H           "rba_Reg_cbs_ifx_dev3c.h"
#define RBA_REG_CCU6_H          "rba_Reg_ccu6_ifx_dev3c.h"
#define RBA_REG_CORE_H          "rba_Reg_core_ifx_dev3c.h"
#define RBA_REG_CPU_H           "rba_Reg_cpu_ifx_dev3c.h"
#define RBA_REG_CSFR_H          "rba_Reg_csfr_ifx_dev3c.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_ifx_dev3c.h"
#define RBA_REG_DMI_H           "rba_Reg_dmi_ifx_dev3c.h"
#define RBA_REG_DSADC_H         "rba_Reg_dsadc_ifx_dev3c.h"
#define RBA_REG_EBCU_H          "rba_Reg_ebcu_ifx_dev3c.h"
#define RBA_REG_EMEM_H          "rba_Reg_emem_ifx_dev3c.h"
#define RBA_REG_ERAY_H          "rba_Reg_eray_ifx_dev3c.h"
#define RBA_REG_ETH_H           "rba_Reg_eth_ifx_dev3c.h"
#define RBA_REG_FCE_H           "rba_Reg_fce_ifx_dev3c.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_ifx_dev3c.h"
#define RBA_REG_FPU_H           "rba_Reg_fpu_ifx_dev3c.h"
#define RBA_REG_GPR_H           "rba_Reg_gpr_ifx_dev3c.h"
#define RBA_REG_GPT12_H         "rba_Reg_gpt12_ifx_dev3c.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_ifx_dev3c.h"
#define RBA_REG_HSCT_H          "rba_Reg_hsct_ifx_dev3c.h"
#define RBA_REG_HSSL_H          "rba_Reg_hssl_ifx_dev3c.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_ifx_dev3c.h"
#define RBA_REG_INT_H           "rba_Reg_int_ifx_dev3c.h"
#define RBA_REG_IOM_H           "rba_Reg_iom_ifx_dev3c.h"
#define RBA_REG_LMU_H           "rba_Reg_lmu_ifx_dev3c.h"
#define RBA_REG_MCDS_H          "rba_Reg_mcds_ifx_dev3c.h"
#define RBA_REG_MMU_H           "rba_Reg_mmu_ifx_dev3c.h"
#define RBA_REG_MPR_H           "rba_Reg_mpr_ifx_dev3c.h"
#define RBA_REG_MSC_H           "rba_Reg_msc_ifx_dev3c.h"
#define RBA_REG_MTU_H           "rba_Reg_mtu_ifx_dev3c.h"
#define RBA_REG_OVC_H           "rba_Reg_ovc_ifx_dev3c.h"
#define RBA_REG_PMI_H           "rba_Reg_pmi_ifx_dev3c.h"
#define RBA_REG_PMU_H           "rba_Reg_pmu_ifx_dev3c.h"
#define RBA_REG_PORT_H          "rba_Reg_port_ifx_dev3c.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_ifx_dev3c.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_ifx_dev3c.h"
#define RBA_REG_QSPI_H          "rba_Reg_qspi_ifx_dev3c.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_ifx_dev3c.h"
#define RBA_REG_SBCU_H          "rba_Reg_sbcu_ifx_dev3c.h"
#define RBA_REG_SCU_H           "rba_Reg_scu_ifx_dev3c.h"
#define RBA_REG_SENT_H          "rba_Reg_sent_ifx_dev3c.h"
#define RBA_REG_SMU_H           "rba_Reg_smu_ifx_dev3c.h"
#define RBA_REG_SPROT_H         "rba_Reg_sprot_ifx_dev3c.h"
#define RBA_REG_SRC_H           "rba_Reg_src_ifx_dev3c.h"
#define RBA_REG_STM_H           "rba_Reg_stm_ifx_dev3c.h"
#define RBA_REG_VADC_H          "rba_Reg_vadc_ifx_dev3c.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_ifx_dev3c.h"

/*
 * hardware specific addressing for MCU_RB_IFX_UC1_DEV3_D
  */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_D)
#define RBA_REG_ADMA_H          "rba_Reg_adma_ifx_dev3d.h"
#define RBA_REG_AGBT_H          "rba_Reg_agbt_ifx_dev3d.h"
#define RBA_REG_ASCLIN_H        "rba_Reg_asclin_ifx_dev3d.h"
#define RBA_REG_AMU_H           "rba_Reg_amu_ifx_dev3b.h"
#define RBA_REG_CAN_H           "rba_Reg_can_ifx_dev3d.h"
#define RBA_REG_CBS_H           "rba_Reg_cbs_ifx_dev3d.h"
#define RBA_REG_CCU6_H          "rba_Reg_ccu6_ifx_dev3d.h"
#define RBA_REG_CORE_H          "rba_Reg_core_ifx_dev3d.h"
#define RBA_REG_CPU_H           "rba_Reg_cpu_ifx_dev3d.h"
#define RBA_REG_CSFR_H          "rba_Reg_csfr_ifx_dev3d.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_ifx_dev3d.h"
#define RBA_REG_DMI_H           "rba_Reg_dmi_ifx_dev3d.h"
#define RBA_REG_DSADC_H         "rba_Reg_dsadc_ifx_dev3d.h"
#define RBA_REG_EBCU_H          "rba_Reg_ebcu_ifx_dev3d.h"
#define RBA_REG_EMEM_H          "rba_Reg_emem_ifx_dev3d.h"
#define RBA_REG_ERAY_H          "rba_Reg_eray_ifx_dev3d.h"
#define RBA_REG_ETH_H           "rba_Reg_eth_ifx_dev3d.h"
#define RBA_REG_FCE_H           "rba_Reg_fce_ifx_dev3d.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_ifx_dev3d.h"
#define RBA_REG_FPU_H           "rba_Reg_fpu_ifx_dev3d.h"
#define RBA_REG_GPR_H           "rba_Reg_gpr_ifx_dev3d.h"
#define RBA_REG_GPT12_H         "rba_Reg_gpt12_ifx_dev3d.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_ifx_dev3d.h"
#define RBA_REG_HSCT_H          "rba_Reg_hsct_ifx_dev3d.h"
#define RBA_REG_HSSL_H          "rba_Reg_hssl_ifx_dev3d.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_ifx_dev3d.h"
#define RBA_REG_INT_H           "rba_Reg_int_ifx_dev3d.h"
#define RBA_REG_IOM_H           "rba_Reg_iom_ifx_dev3d.h"
#define RBA_REG_LMU_H           "rba_Reg_lmu_ifx_dev3d.h"
#define RBA_REG_MCDS_H          "rba_Reg_mcds_ifx_dev3d.h"
#define RBA_REG_MMU_H           "rba_Reg_mmu_ifx_dev3d.h"
#define RBA_REG_MPR_H           "rba_Reg_mpr_ifx_dev3d.h"
#define RBA_REG_MSC_H           "rba_Reg_msc_ifx_dev3d.h"
#define RBA_REG_MTU_H           "rba_Reg_mtu_ifx_dev3d.h"
#define RBA_REG_OVC_H           "rba_Reg_ovc_ifx_dev3d.h"
#define RBA_REG_PMI_H           "rba_Reg_pmi_ifx_dev3d.h"
#define RBA_REG_PMU_H           "rba_Reg_pmu_ifx_dev3d.h"
#define RBA_REG_PORT_H          "rba_Reg_port_ifx_dev3d.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_ifx_dev3d.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_ifx_dev3d.h"
#define RBA_REG_QSPI_H          "rba_Reg_qspi_ifx_dev3d.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_ifx_dev3d.h"
#define RBA_REG_SBCU_H          "rba_Reg_sbcu_ifx_dev3d.h"
#define RBA_REG_SCU_H           "rba_Reg_scu_ifx_dev3d.h"
#define RBA_REG_SENT_H          "rba_Reg_sent_ifx_dev3d.h"
#define RBA_REG_SMU_H           "rba_Reg_smu_ifx_dev3d.h"
#define RBA_REG_SPROT_H         "rba_Reg_sprot_ifx_dev3d.h"
#define RBA_REG_SRC_H           "rba_Reg_src_ifx_dev3d.h"
#define RBA_REG_STM_H           "rba_Reg_stm_ifx_dev3d.h"
#define RBA_REG_VADC_H          "rba_Reg_vadc_ifx_dev3d.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_ifx_dev3d.h"

/*
 * hardware specific addressing for MCU_RB_IFX_UC1_DEV4
  */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4)
#define RBA_REG_ASCLIN_H        "rba_Reg_asclin_ifx_dev4.h"
#define RBA_REG_CANR_H          "rba_Reg_canr_ifx_dev4.h"
#define RBA_REG_CAN_H           "rba_Reg_can_ifx_dev4.h"
#define RBA_REG_CBS_H           "rba_Reg_cbs_ifx_dev4.h"
#define RBA_REG_CCU6_H          "rba_Reg_ccu6_ifx_dev4.h"
#define RBA_REG_CIF_H           "rba_Reg_cif_ifx_dev4.h"
#define RBA_REG_CIFBBB_H        "rba_Reg_cifbbb_ifx_dev4.h"
#define RBA_REG_CIFDP_H         "rba_Reg_cifdp_ifx_dev4.h"
#define RBA_REG_CIFEP_H         "rba_Reg_cifep_ifx_dev4.h"
#define RBA_REG_CIFISP_H        "rba_Reg_cifisp_ifx_dev4.h"
#define RBA_REG_CIFISPIS_H      "rba_Reg_cifispis_ifx_dev4.h"
#define RBA_REG_CIFJPE_H        "rba_Reg_cifjpe_ifx_dev4.h"
#define RBA_REG_CIFLDS_H        "rba_Reg_ciflds_ifx_dev4.h"
#define RBA_REG_CIFMI_H         "rba_Reg_cifmi_ifx_dev4.h"
#define RBA_REG_CIFMIEP_H       "rba_Reg_cifmiep_ifx_dev4.h"
#define RBA_REG_CIFWD_H         "rba_Reg_cifwd_ifx_dev4.h"
#define RBA_REG_CORE_H          "rba_Reg_core_ifx_dev4.h"
#define RBA_REG_CPU_H           "rba_Reg_cpu_ifx_dev4.h"
#define RBA_REG_CSFR_H          "rba_Reg_csfr_ifx_dev4.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_ifx_dev4.h"
#define RBA_REG_DMI_H           "rba_Reg_dmi_ifx_dev4.h"
#define RBA_REG_DSADC_H         "rba_Reg_dsadc_ifx_dev4.h"
#define RBA_REG_EBU_H           "rba_Reg_ebu_ifx_dev4.h"
#define RBA_REG_EMEM_H          "rba_Reg_emem_ifx_dev4.h"
#define RBA_REG_ERAY_H          "rba_Reg_eray_ifx_dev4.h"
#define RBA_REG_ETH_H           "rba_Reg_eth_ifx_dev4.h"
#define RBA_REG_FCE_H           "rba_Reg_fce_ifx_dev4.h"
#define RBA_REG_FFT_H           "rba_Reg_fft_ifx_dev4.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_ifx_dev4.h"
#define RBA_REG_FPU_H           "rba_Reg_fpu_ifx_dev4.h"
#define RBA_REG_GPR_H           "rba_Reg_gpr_ifx_dev4.h"
#define RBA_REG_GPT12_H         "rba_Reg_gpt12_ifx_dev4.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_ifx_dev4.h"
#define RBA_REG_HSCT_H          "rba_Reg_hsct_ifx_dev4.h"
#define RBA_REG_HSSL_H          "rba_Reg_hssl_ifx_dev4.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_ifx_dev4.h"
#define RBA_REG_INT_H           "rba_Reg_int_ifx_dev4.h"
#define RBA_REG_IOM_H           "rba_Reg_iom_ifx_dev4.h"
#define RBA_REG_LMU_H           "rba_Reg_lmu_ifx_dev4.h"
#define RBA_REG_MCDS_H          "rba_Reg_mcds_ifx_dev4.h"
#define RBA_REG_MMU_H           "rba_Reg_mmu_ifx_dev4.h"
#define RBA_REG_MPR_H           "rba_Reg_mpr_ifx_dev4.h"
#define RBA_REG_MSC_H           "rba_Reg_msc_ifx_dev4.h"
#define RBA_REG_MTU_H           "rba_Reg_mtu_ifx_dev4.h"
#define RBA_REG_OVC_H           "rba_Reg_ovc_ifx_dev4.h"
#define RBA_REG_PMI_H           "rba_Reg_pmi_ifx_dev4.h"
#define RBA_REG_PMU_H           "rba_Reg_pmu_ifx_dev4.h"
#define RBA_REG_PORT_H          "rba_Reg_port_ifx_dev4.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_ifx_dev4.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_ifx_dev4.h"
#define RBA_REG_QSPI_H          "rba_Reg_qspi_ifx_dev4.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_ifx_dev4.h"
#define RBA_REG_SBCU_H          "rba_Reg_sbcu_ifx_dev4.h"
#define RBA_REG_SCU_H           "rba_Reg_scu_ifx_dev4.h"
#define RBA_REG_SENT_H          "rba_Reg_sent_ifx_dev4.h"
#define RBA_REG_SMU_H           "rba_Reg_smu_ifx_dev4.h"
#define RBA_REG_SPROT_H         "rba_Reg_sprot_ifx_dev4.h"
#define RBA_REG_SRC_H           "rba_Reg_src_ifx_dev4.h"
#define RBA_REG_STM_H           "rba_Reg_stm_ifx_dev4.h"
#define RBA_REG_VADC_H          "rba_Reg_vadc_ifx_dev4.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_ifx_dev4.h"

/*
 * hardware specific addressing for MCU_RB_IFX_UC1_DEV4_B
  */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B)
#define RBA_REG_AMU_H           "rba_Reg_amu_ifx_dev3b.h"
#define RBA_REG_ADMA_H          "rba_Reg_adma_ifx_dev3b.h"
#define RBA_REG_ASCLIN_H        "rba_Reg_asclin_ifx_dev4b.h"
#define RBA_REG_CANR_H          "rba_Reg_canr_ifx_dev4b.h"
#define RBA_REG_CAN_H           "rba_Reg_can_ifx_dev4b.h"
#define RBA_REG_CBS_H           "rba_Reg_cbs_ifx_dev4b.h"
#define RBA_REG_CCU6_H          "rba_Reg_ccu6_ifx_dev4b.h"
#define RBA_REG_CIF_H           "rba_Reg_cif_ifx_dev4b.h"
#define RBA_REG_CIFBBB_H        "rba_Reg_cifbbb_ifx_dev4b.h"
#define RBA_REG_CIFDP_H         "rba_Reg_cifdp_ifx_dev4b.h"
#define RBA_REG_CIFEP_H         "rba_Reg_cifep_ifx_dev4b.h"
#define RBA_REG_CIFISP_H        "rba_Reg_cifisp_ifx_dev4b.h"
#define RBA_REG_CIFISPIS_H      "rba_Reg_cifispis_ifx_dev4b.h"
#define RBA_REG_CIFJPE_H        "rba_Reg_cifjpe_ifx_dev4b.h"
#define RBA_REG_CIFLDS_H        "rba_Reg_ciflds_ifx_dev4b.h"
#define RBA_REG_CIFMI_H         "rba_Reg_cifmi_ifx_dev4b.h"
#define RBA_REG_CIFMIEP_H       "rba_Reg_cifmiep_ifx_dev4b.h"
#define RBA_REG_CIFWD_H         "rba_Reg_cifwd_ifx_dev4b.h"
#define RBA_REG_CORE_H          "rba_Reg_core_ifx_dev4b.h"
#define RBA_REG_CPU_H           "rba_Reg_cpu_ifx_dev4b.h"
#define RBA_REG_CSFR_H          "rba_Reg_csfr_ifx_dev4b.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_ifx_dev4b.h"
#define RBA_REG_DMI_H           "rba_Reg_dmi_ifx_dev4b.h"
#define RBA_REG_DSADC_H         "rba_Reg_dsadc_ifx_dev4b.h"
#define RBA_REG_EBU_H           "rba_Reg_ebu_ifx_dev4b.h"
#define RBA_REG_EMEM_H          "rba_Reg_emem_ifx_dev4b.h"
#define RBA_REG_ERAY_H          "rba_Reg_eray_ifx_dev4b.h"
#define RBA_REG_ETH_H           "rba_Reg_eth_ifx_dev4b.h"
#define RBA_REG_FCE_H           "rba_Reg_fce_ifx_dev4b.h"
#define RBA_REG_FFT_H           "rba_Reg_fft_ifx_dev4b.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_ifx_dev4b.h"
#define RBA_REG_FPU_H           "rba_Reg_fpu_ifx_dev4b.h"
#define RBA_REG_GPR_H           "rba_Reg_gpr_ifx_dev4b.h"
#define RBA_REG_GPT12_H         "rba_Reg_gpt12_ifx_dev4b.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_ifx_dev4b.h"
#define RBA_REG_HSCT_H          "rba_Reg_hsct_ifx_dev4b.h"
#define RBA_REG_HSSL_H          "rba_Reg_hssl_ifx_dev4b.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_ifx_dev4b.h"
#define RBA_REG_INT_H           "rba_Reg_int_ifx_dev4b.h"
#define RBA_REG_IOM_H           "rba_Reg_iom_ifx_dev4b.h"
#define RBA_REG_LMU_H           "rba_Reg_lmu_ifx_dev4b.h"
#define RBA_REG_MCDS_H          "rba_Reg_mcds_ifx_dev4b.h"
#define RBA_REG_MMU_H           "rba_Reg_mmu_ifx_dev4b.h"
#define RBA_REG_MPR_H           "rba_Reg_mpr_ifx_dev4b.h"
#define RBA_REG_MSC_H           "rba_Reg_msc_ifx_dev4b.h"
#define RBA_REG_MTU_H           "rba_Reg_mtu_ifx_dev4b.h"
#define RBA_REG_OVC_H           "rba_Reg_ovc_ifx_dev4b.h"
#define RBA_REG_PMI_H           "rba_Reg_pmi_ifx_dev4b.h"
#define RBA_REG_PMU_H           "rba_Reg_pmu_ifx_dev4b.h"
#define RBA_REG_PORT_H          "rba_Reg_port_ifx_dev4b.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_ifx_dev4b.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_ifx_dev4b.h"
#define RBA_REG_QSPI_H          "rba_Reg_qspi_ifx_dev4b.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_ifx_dev4b.h"
#define RBA_REG_SBCU_H          "rba_Reg_sbcu_ifx_dev4b.h"
#define RBA_REG_SCU_H           "rba_Reg_scu_ifx_dev4b.h"
#define RBA_REG_SENT_H          "rba_Reg_sent_ifx_dev4b.h"
#define RBA_REG_SMU_H           "rba_Reg_smu_ifx_dev4b.h"
#define RBA_REG_SPROT_H         "rba_Reg_sprot_ifx_dev4b.h"
#define RBA_REG_SRC_H           "rba_Reg_src_ifx_dev4b.h"
#define RBA_REG_STM_H           "rba_Reg_stm_ifx_dev4b.h"
#define RBA_REG_VADC_H          "rba_Reg_vadc_ifx_dev4b.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_ifx_dev4b.h"

/*
 * hardware specific addressing for MCU_RB_JDP_UC1_DEV3
 */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)
#define RBA_REG_AMU_H           "rba_Reg_amu_jdp_dev3.h"
#define RBA_REG_C3_H            "rba_Reg_c3_jdp_dev3.h"
#define RBA_REG_CMU_H           "rba_Reg_cmu_jdp_dev3.h"
#define RBA_REG_CRC_H           "rba_Reg_crc_jdp_dev3.h"
#define RBA_REG_DCR_H           "rba_Reg_dcr_jdp_dev3.h"
#define RBA_REG_DIGRF_H         "rba_Reg_digrf_jdp_dev3.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_jdp_dev3.h"
#define RBA_REG_DMAMUX_H        "rba_Reg_dmamux_jdp_dev3.h"
#define RBA_REG_DSPI_H          "rba_Reg_dspi_jdp_dev3.h"
#define RBA_REG_DTS_H           "rba_Reg_dts_jdp_dev3.h"
#define RBA_REG_FCCU_H          "rba_Reg_fccu_jdp_dev3.h"
#define RBA_REG_FEC_H           "rba_Reg_fec_jdp_dev3.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_jdp_dev3.h"
#define RBA_REG_FR_H            "rba_Reg_fr_jdp_dev3.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_jdp_dev3.h"
#define RBA_REG_HSBI_H          "rba_Reg_hsbi_jdp_dev3.h"
#define RBA_REG_HSM2HOST_H      "rba_Reg_hsm2host_jdp_dev3.h"
#define RBA_REG_HSM_H           "rba_Reg_hsm_jdp_dev3.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_jdp_dev3.h"
#define RBA_REG_IMA_H           "rba_Reg_ima_jdp_dev3.h"
#define RBA_REG_INTC_H          "rba_Reg_intc_jdp_dev3.h"
#define RBA_REG_JDC_H           "rba_Reg_jdc_jdp_dev3.h"
#define RBA_REG_JTAGM_H         "rba_Reg_jtagm_jdp_dev3.h"
#define RBA_REG_LINFLEXD0_H     "rba_Reg_linflexd0_jdp_dev3.h"
#define RBA_REG_LINFLEXD_H      "rba_Reg_linflexd_jdp_dev3.h"
#define RBA_REG_MC_CGM_H        "rba_Reg_mc_cgm_jdp_dev3.h"
#define RBA_REG_MC_ME_H         "rba_Reg_mc_me_jdp_dev3.h"
#define RBA_REG_MC_PCU_H        "rba_Reg_mc_pcu_jdp_dev3.h"
#define RBA_REG_MC_RGM_H        "rba_Reg_mc_rgm_jdp_dev3.h"
#define RBA_REG_MCAN_H          "rba_Reg_mcan_jdp_dev3.h"
#define RBA_REG_MEMU_H          "rba_Reg_memu_jdp_dev3.h"
#define RBA_REG_PASS_H          "rba_Reg_pass_jdp_dev3.h"
#define RBA_REG_PBRIDGE_H       "rba_Reg_pbridge_jdp_dev3.h"
#define RBA_REG_PFLASH_H        "rba_Reg_pflash_jdp_dev3.h"
#define RBA_REG_PMCDIG_H        "rba_Reg_pmcdig_jdp_dev3.h"
#define RBA_REG_PIT0_H          "rba_Reg_pit0_jdp_dev3.h"
#define RBA_REG_PIT1_H          "rba_Reg_pit1_jdp_dev3.h"
#define RBA_REG_PIT_HSM_H       "rba_Reg_pit_hsm_jdp_dev3.h"
#define RBA_REG_PLLDIG_H        "rba_Reg_plldig_jdp_dev3.h"
#define RBA_REG_PRAM_H          "rba_Reg_pram_jdp_dev3.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_jdp_dev3.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_jdp_dev3.h"
#define RBA_REG_SARADC_H        "rba_Reg_saradc_jdp_dev3.h"
#define RBA_REG_SDADC_H         "rba_Reg_sdadc_jdp_dev3.h"
#define RBA_REG_SEMA42_H        "rba_Reg_sema42_jdp_dev3.h"
#define RBA_REG_SIPI_H          "rba_Reg_sipi_jdp_dev3.h"
#define RBA_REG_SIUL2_H         "rba_Reg_siul2_jdp_dev3.h"
#define RBA_REG_SMPU_H          "rba_Reg_smpu_jdp_dev3.h"
#define RBA_REG_SPR_H           "rba_Reg_spr_jdp_dev3.h"
#define RBA_REG_SRX_H           "rba_Reg_srx_jdp_dev3.h"
#define RBA_REG_SSCM_H          "rba_Reg_sscm_jdp_dev3.h"
#define RBA_REG_STCU2_H         "rba_Reg_stcu2_jdp_dev3.h"
#define RBA_REG_STM_H           "rba_Reg_stm_jdp_dev3.h"
#define RBA_REG_SWT_H           "rba_Reg_swt_jdp_dev3.h"
#define RBA_REG_TTCAN_H         "rba_Reg_ttcan_jdp_dev3.h"
#define RBA_REG_WKPU_H          "rba_Reg_wkpu_jdp_dev3.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_jdp_dev3.h"
#define RBA_REG_XOSC_H          "rba_Reg_xosc_jdp_dev3.h"

/*
 * hardware specific addressing for MCU_RB_JDP_UC1_DEV3_C2
 */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3_C2)
#define RBA_REG_AMU_H           "rba_Reg_amu_jdp_dev3_c2.h"
#define RBA_REG_CMU_H           "rba_Reg_cmu_jdp_dev3_c2.h"
#define RBA_REG_CRC_H           "rba_Reg_crc_jdp_dev3_c2.h"
#define RBA_REG_DCR_H           "rba_Reg_dcr_jdp_dev3_c2.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_jdp_dev3_c2.h"
#define RBA_REG_DMAMUX_H        "rba_Reg_dmamux_jdp_dev3_c2.h"
#define RBA_REG_DSPI_H          "rba_Reg_dspi_jdp_dev3_c2.h"
#define RBA_REG_DTS_H           "rba_Reg_dts_jdp_dev3_c2.h"
#define RBA_REG_FCCU_H          "rba_Reg_fccu_jdp_dev3_c2.h"
#define RBA_REG_FEC_H           "rba_Reg_fec_jdp_dev3_c2.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_jdp_dev3_c2.h"
#define RBA_REG_FR_H            "rba_Reg_fr_jdp_dev3_c2.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_jdp_dev3_c2.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_jdp_dev3_c2.h"
#define RBA_REG_IMA_H           "rba_Reg_ima_jdp_dev3_c2.h"
#define RBA_REG_INTC_H          "rba_Reg_intc_jdp_dev3_c2.h"
#define RBA_REG_IRCOSC_H        "rba_Reg_ircosc_jdp_dev3_c2.h"
#define RBA_REG_JDC_H           "rba_Reg_jdc_jdp_dev3_c2.h"
#define RBA_REG_JTAGM_H         "rba_Reg_jtagm_jdp_dev3_c2.h"
#define RBA_REG_LFAST_H         "rba_Reg_lfast_jdp_dev3_c2.h"
#define RBA_REG_LINFLEXD0_H     "rba_Reg_linflexd0_jdp_dev3_c2.h"
#define RBA_REG_LINFLEXD_H      "rba_Reg_linflexd_jdp_dev3_c2.h"
#define RBA_REG_MC_CGM_H        "rba_Reg_mc_cgm_jdp_dev3_c2.h"
#define RBA_REG_MC_ME_H         "rba_Reg_mc_me_jdp_dev3_c2.h"
#define RBA_REG_MC_PCU_H        "rba_Reg_mc_pcu_jdp_dev3_c2.h"
#define RBA_REG_MC_RGM_H        "rba_Reg_mc_rgm_jdp_dev3_c2.h"
#define RBA_REG_MCAN_H          "rba_Reg_mcan_jdp_dev3_c2.h"
#define RBA_REG_MEMU_H          "rba_Reg_memu_jdp_dev3_c2.h"
#define RBA_REG_PASS_H          "rba_Reg_pass_jdp_dev3_c2.h"
#define RBA_REG_PBRIDGE_H       "rba_Reg_pbridge_jdp_dev3_c2.h"
#define RBA_REG_PCM_H           "rba_Reg_pcm_jdp_dev3_c2.h"
#define RBA_REG_PFLASH_H        "rba_Reg_pflash_jdp_dev3_c2.h"
#define RBA_REG_PMCDIG_H        "rba_Reg_pmcdig_jdp_dev3_c2.h"
#define RBA_REG_PIT0_H          "rba_Reg_pit0_jdp_dev3_c2.h"
#define RBA_REG_PIT1_H          "rba_Reg_pit1_jdp_dev3_c2.h"
#define RBA_REG_PLLDIG_H        "rba_Reg_plldig_jdp_dev3_c2.h"
#define RBA_REG_PRAM_H          "rba_Reg_pram_jdp_dev3_c2.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_jdp_dev3_c2.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_jdp_dev3_c2.h"
#define RBA_REG_REG_PROT_H      "rba_Reg_reg_prot_jdp_dev3_c2.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_jdp_dev3_c2.h"
#define RBA_REG_SARADC_H        "rba_Reg_saradc_jdp_dev3_c2.h"
#define RBA_REG_SDADC_H         "rba_Reg_sdadc_jdp_dev3_c2.h"
#define RBA_REG_SEMA42_H        "rba_Reg_sema42_jdp_dev3_c2.h"
#define RBA_REG_SIPI_H          "rba_Reg_sipi_jdp_dev3_c2.h"
#define RBA_REG_SIUL2_H         "rba_Reg_siul2_jdp_dev3_c2.h"
#define RBA_REG_SMPU_H          "rba_Reg_smpu_jdp_dev3_c2.h"
#define RBA_REG_SPR_H           "rba_Reg_spr_jdp_dev3_c2.h"
#define RBA_REG_SRX_H           "rba_Reg_srx_jdp_dev3_c2.h"
#define RBA_REG_SSCM_H          "rba_Reg_sscm_jdp_dev3_c2.h"
#define RBA_REG_STCU2_H         "rba_Reg_stcu2_jdp_dev3_c2.h"
#define RBA_REG_STM_H           "rba_Reg_stm_jdp_dev3_c2.h"
#define RBA_REG_SWT_H           "rba_Reg_swt_jdp_dev3_c2.h"
#define RBA_REG_TDM_H           "rba_Reg_tdm_jdp_dev3_c2.h"
#define RBA_REG_TTCAN_H         "rba_Reg_ttcan_jdp_dev3_c2.h"
#define RBA_REG_WKPU_H          "rba_Reg_wkpu_jdp_dev3_c2.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_jdp_dev3_c2.h"
#define RBA_REG_XBIC_H          "rba_Reg_xbic_jdp_dev3_c2.h"
#define RBA_REG_XOSC_H          "rba_Reg_xosc_jdp_dev3_c2.h"

/*
 * hardware specific addressing for MCU_RB_JDP_UC1_DEV2
 */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2)
#define RBA_REG_CMU_H           "rba_Reg_cmu_jdp_dev2.h"
#define RBA_REG_CRC_H           "rba_Reg_crc_jdp_dev2.h"
#define RBA_REG_DCR_H           "rba_Reg_dcr_jdp_dev2.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_jdp_dev2.h"
#define RBA_REG_DMAMUX_H        "rba_Reg_dmamux_jdp_dev2.h"
#define RBA_REG_DSPI_H          "rba_Reg_dspi_jdp_dev2.h"
#define RBA_REG_DTS_H           "rba_Reg_dts_jdp_dev2.h"
#define RBA_REG_FCCU_H          "rba_Reg_fccu_jdp_dev2.h"
#define RBA_REG_FEC_H           "rba_Reg_fec_jdp_dev2.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_jdp_dev2.h"
#define RBA_REG_FR_H            "rba_Reg_fr_jdp_dev2.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_jdp_dev2.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_jdp_dev2.h"
#define RBA_REG_IMA_H           "rba_Reg_ima_jdp_dev2.h"
#define RBA_REG_INTC_H          "rba_Reg_intc_jdp_dev2.h"
#define RBA_REG_JDC_H           "rba_Reg_jdc_jdp_dev2.h"
#define RBA_REG_JTAGM_H         "rba_Reg_jtagm_jdp_dev2.h"
#define RBA_REG_LFAST_H         "rba_Reg_lfast_jdp_dev2.h"
#define RBA_REG_LINFLEXD0_H     "rba_Reg_linflexd0_jdp_dev2.h"
#define RBA_REG_LINFLEXD_H      "rba_Reg_linflexd_jdp_dev2.h"
#define RBA_REG_MC_CGM_H        "rba_Reg_mc_cgm_jdp_dev2.h"
#define RBA_REG_MC_ME_H         "rba_Reg_mc_me_jdp_dev2.h"
#define RBA_REG_MC_PCU_H        "rba_Reg_mc_pcu_jdp_dev2.h"
#define RBA_REG_MC_RGM_H        "rba_Reg_mc_rgm_jdp_dev2.h"
#define RBA_REG_MCAN_H          "rba_Reg_mcan_jdp_dev2.h"
#define RBA_REG_MEMU_H          "rba_Reg_memu_jdp_dev2.h"
#define RBA_REG_PASS_H          "rba_Reg_pass_jdp_dev2.h"
#define RBA_REG_PBRIDGE_H       "rba_Reg_pbridge_jdp_dev2.h"
#define RBA_REG_PFLASH_H        "rba_Reg_pflash_jdp_dev2.h"
#define RBA_REG_PMCDIG_H        "rba_Reg_pmcdig_jdp_dev2.h"
#define RBA_REG_PIT0_H          "rba_Reg_pit0_jdp_dev2.h"
#define RBA_REG_PIT1_H          "rba_Reg_pit1_jdp_dev2.h"
#define RBA_REG_PLLDIG_H        "rba_Reg_plldig_jdp_dev2.h"
#define RBA_REG_PRAM_H          "rba_Reg_pram_jdp_dev2.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_jdp_dev2.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_jdp_dev2.h"
#define RBA_REG_SARADC_H        "rba_Reg_saradc_jdp_dev2.h"
#define RBA_REG_SDADC_H         "rba_Reg_sdadc_jdp_dev2.h"
#define RBA_REG_SEMA42_H        "rba_Reg_sema42_jdp_dev2.h"
#define RBA_REG_SIPI_H          "rba_Reg_sipi_jdp_dev2.h"
#define RBA_REG_SIUL2_H         "rba_Reg_siul2_jdp_dev2.h"
#define RBA_REG_SMPU_H          "rba_Reg_smpu_jdp_dev2.h"
#define RBA_REG_SPR_H           "rba_Reg_spr_jdp_dev2.h"
#define RBA_REG_SRX_H           "rba_Reg_srx_jdp_dev2.h"
#define RBA_REG_SSCM_H          "rba_Reg_sscm_jdp_dev2.h"
#define RBA_REG_STCU2_H         "rba_Reg_stcu2_jdp_dev2.h"
#define RBA_REG_STM_H           "rba_Reg_stm_jdp_dev2.h"
#define RBA_REG_SWT_H           "rba_Reg_swt_jdp_dev2.h"
#define RBA_REG_TTCAN_H         "rba_Reg_ttcan_jdp_dev2.h"
#define RBA_REG_WKPU_H          "rba_Reg_wkpu_jdp_dev2.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_jdp_dev2.h"
#define RBA_REG_XBIC_H          "rba_Reg_xbic_jdp_dev2.h"
#define RBA_REG_XOSC_H          "rba_Reg_xosc_jdp_dev2.h"

/*
 * hardware specific addressing for MCU_RB_JDP_UC1_DEV2_C2
 */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2_C2)
#define RBA_REG_CCCU_H          "rba_Reg_cccu_jdp_dev2_c2.h"
#define RBA_REG_CMU_H           "rba_Reg_cmu_jdp_dev2_c2.h"
#define RBA_REG_CRC_H           "rba_Reg_crc_jdp_dev2_c2.h"
#define RBA_REG_DCR_H           "rba_Reg_dcr_jdp_dev2_c2.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_jdp_dev2_c2.h"
#define RBA_REG_DMAMUX_H        "rba_Reg_dmamux_jdp_dev2_c2.h"
#define RBA_REG_DSPI_H          "rba_Reg_dspi_jdp_dev2_c2.h"
#define RBA_REG_DTS_H           "rba_Reg_dts_jdp_dev2_c2.h"
#define RBA_REG_FCCU_H          "rba_Reg_fccu_jdp_dev2_c2.h"
#define RBA_REG_FEC_H           "rba_Reg_fec_jdp_dev2_c2.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_jdp_dev2_c2.h"
#define RBA_REG_FR_H            "rba_Reg_fr_jdp_dev2_c2.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_jdp_dev2_c2.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_jdp_dev2_c2.h"
#define RBA_REG_IMA_H           "rba_Reg_ima_jdp_dev2_c2.h"
#define RBA_REG_INTC_H          "rba_Reg_intc_jdp_dev2_c2.h"
#define RBA_REG_IRCOSC_H        "rba_Reg_ircosc_jdp_dev2_c2.h"
#define RBA_REG_JDC_H           "rba_Reg_jdc_jdp_dev2_c2.h"
#define RBA_REG_JTAGM_H         "rba_Reg_jtagm_jdp_dev2_c2.h"
#define RBA_REG_LFAST_H         "rba_Reg_lfast_jdp_dev2_c2.h"
#define RBA_REG_LINFLEXD0_H     "rba_Reg_linflexd0_jdp_dev2_c2.h"
#define RBA_REG_LINFLEXD_H      "rba_Reg_linflexd_jdp_dev2_c2.h"
#define RBA_REG_MCAN_H          "rba_Reg_mcan_jdp_dev2_c2.h"
#define RBA_REG_MC_CGM_H        "rba_Reg_mc_cgm_jdp_dev2_c2.h"
#define RBA_REG_MC_ME_H         "rba_Reg_mc_me_jdp_dev2_c2.h"
#define RBA_REG_MC_PCU_H        "rba_Reg_mc_pcu_jdp_dev2_c2.h"
#define RBA_REG_MC_RGM_H        "rba_Reg_mc_rgm_jdp_dev2_c2.h"
#define RBA_REG_MEMU_H          "rba_Reg_memu_jdp_dev2_c2.h"
#define RBA_REG_PASS_H          "rba_Reg_pass_jdp_dev2_c2.h"
#define RBA_REG_PBRIDGE_H       "rba_Reg_pbridge_jdp_dev2_c2.h"
#define RBA_REG_PCM_H           "rba_Reg_pcm_jdp_dev2_c2.h"
#define RBA_REG_PFLASH_H        "rba_Reg_pflash_jdp_dev2_c2.h"
#define RBA_REG_PIT0_H          "rba_Reg_pit0_jdp_dev2_c2.h"
#define RBA_REG_PIT1_H          "rba_Reg_pit1_jdp_dev2_c2.h"
#define RBA_REG_PLLDIG_H        "rba_Reg_plldig_jdp_dev2_c2.h"
#define RBA_REG_PMCDIG_H        "rba_Reg_pmcdig_jdp_dev2_c2.h"
#define RBA_REG_PRAM_H          "rba_Reg_pram_jdp_dev2_c2.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_jdp_dev2_c2.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_jdp_dev2_c2.h"
#define RBA_REG_REG_PROT_H      "rba_Reg_reg_prot_jdp_dev2_c2.h"
#define RBA_REG_SARADC_H        "rba_Reg_saradc_jdp_dev2_c2.h"
#define RBA_REG_SDADC_H         "rba_Reg_sdadc_jdp_dev2_c2.h"
#define RBA_REG_SEMA42_H        "rba_Reg_sema42_jdp_dev2_c2.h"
#define RBA_REG_SIPI_H          "rba_Reg_sipi_jdp_dev2_c2.h"
#define RBA_REG_SIUL2_H         "rba_Reg_siul2_jdp_dev2_c2.h"
#define RBA_REG_SMPU_H          "rba_Reg_smpu_jdp_dev2_c2.h"
#define RBA_REG_SPR_H           "rba_Reg_spr_jdp_dev2_c2.h"
#define RBA_REG_SRX_H           "rba_Reg_srx_jdp_dev2_c2.h"
#define RBA_REG_SSCM_H          "rba_Reg_sscm_jdp_dev2_c2.h"
#define RBA_REG_STCU2_H         "rba_Reg_stcu2_jdp_dev2_c2.h"
#define RBA_REG_STM_H           "rba_Reg_stm_jdp_dev2_c2.h"
#define RBA_REG_SWT_H           "rba_Reg_swt_jdp_dev2_c2.h"
#define RBA_REG_TDM_H           "rba_Reg_tdm_jdp_dev2_c2.h"
#define RBA_REG_TTCAN_H         "rba_Reg_ttcan_jdp_dev2_c2.h"
#define RBA_REG_WKPU_H          "rba_Reg_wkpu_jdp_dev2_c2.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_jdp_dev2_c2.h"
#define RBA_REG_XBIC_H          "rba_Reg_xbic_jdp_dev2_c2.h"
#define RBA_REG_XOSC_H          "rba_Reg_xosc_jdp_dev2_c2.h"

/*
 * hardware specific addressing for MCU_RB_JDP_UC1_DEV4
 */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4)
#define RBA_REG_AMU_H           "rba_Reg_amu_jdp_dev4.h"
#define RBA_REG_C3_H            "rba_Reg_c3_jdp_dev4.h"
#define RBA_REG_CMU_H           "rba_Reg_cmu_jdp_dev4.h"
#define RBA_REG_CRC_H           "rba_Reg_crc_jdp_dev4.h"
#define RBA_REG_DCR_H           "rba_Reg_dcr_jdp_dev4.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_jdp_dev4.h"
#define RBA_REG_DMAMUX_H        "rba_Reg_dmamux_jdp_dev4.h"
#define RBA_REG_DSPI_H          "rba_Reg_dspi_jdp_dev4.h"
#define RBA_REG_DTS_H           "rba_Reg_dts_jdp_dev4.h"
#define RBA_REG_EBI_H           "rba_Reg_ebi_jdp_dev4.h"
#define RBA_REG_FCCU_H          "rba_Reg_fccu_jdp_dev4.h"
#define RBA_REG_FEC_H           "rba_Reg_fec_jdp_dev4.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_jdp_dev3.h"
#define RBA_REG_FR_H            "rba_Reg_fr_jdp_dev4.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_jdp_dev4.h"
#define RBA_REG_HSBI_H          "rba_Reg_hsbi_jdp_dev4.h"
#define RBA_REG_HSM2HOST_H      "rba_Reg_hsm2host_jdp_dev4.h"
#define RBA_REG_HSM_H           "rba_Reg_hsm_jdp_dev4.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_jdp_dev4.h"
#define RBA_REG_IMA_H           "rba_Reg_ima_jdp_dev4.h"
#define RBA_REG_INTC_H          "rba_Reg_intc_jdp_dev4.h"
#define RBA_REG_JDC_H           "rba_Reg_jdc_jdp_dev4.h"
#define RBA_REG_JTAGM_H         "rba_Reg_jtagm_jdp_dev4.h"
#define RBA_REG_LFAST_H         "rba_Reg_lfast_jdp_dev4.h"
#define RBA_REG_LINFLEXD0_H     "rba_Reg_linflexd0_jdp_dev4.h"
#define RBA_REG_LINFLEXD_H      "rba_Reg_linflexd_jdp_dev4.h"
#define RBA_REG_MC_CGM_H        "rba_Reg_mc_cgm_jdp_dev4.h"
#define RBA_REG_MC_ME_H         "rba_Reg_mc_me_jdp_dev4.h"
#define RBA_REG_MC_PCU_H        "rba_Reg_mc_pcu_jdp_dev4.h"
#define RBA_REG_MC_RGM_H        "rba_Reg_mc_rgm_jdp_dev4.h"
#define RBA_REG_MCAN_H          "rba_Reg_mcan_jdp_dev4.h"
#define RBA_REG_MEMU_H          "rba_Reg_memu_jdp_dev4.h"
#define RBA_REG_PASS_H          "rba_Reg_pass_jdp_dev4.h"
#define RBA_REG_PBRIDGE_H       "rba_Reg_pbridge_jdp_dev4.h"
#define RBA_REG_PCM_H           "rba_Reg_pcm_jdp_dev4.h"
#define RBA_REG_PFLASH_H        "rba_Reg_pflash_jdp_dev4.h"
#define RBA_REG_PIT0_H          "rba_Reg_pit0_jdp_dev4.h"
#define RBA_REG_PIT1_H          "rba_Reg_pit1_jdp_dev4.h"
#define RBA_REG_PIT_HSM_H       "rba_Reg_pit_hsm_jdp_dev4.h"
#define RBA_REG_PLLDIG_H        "rba_Reg_plldig_jdp_dev4.h"
#define RBA_REG_PMCDIG_H        "rba_Reg_pmcdig_jdp_dev4.h"
#define RBA_REG_PRAM_H          "rba_Reg_pram_jdp_dev4.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_jdp_dev4.h"
#define RBA_REG_RCOSC_H         "rba_Reg_rcosc_jdp_dev4.h"
#define RBA_REG_REG_PROT_H      "rba_Reg_reg_prot_jdp_dev4.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_jdp_dev4.h"
#define RBA_REG_SARADC_H        "rba_Reg_saradc_jdp_dev4.h"
#define RBA_REG_SDADC_H         "rba_Reg_sdadc_jdp_dev4.h"
#define RBA_REG_SEMA42_H        "rba_Reg_sema42_jdp_dev4.h"
#define RBA_REG_SIPI_H          "rba_Reg_sipi_jdp_dev4.h"
#define RBA_REG_SIUL2_H         "rba_Reg_siul2_jdp_dev4.h"
#define RBA_REG_SMPU_H          "rba_Reg_smpu_jdp_dev4.h"
#define RBA_REG_SPR_H           "rba_Reg_spr_jdp_dev4.h"
#define RBA_REG_SRX_H           "rba_Reg_srx_jdp_dev4.h"
#define RBA_REG_SSCM_H          "rba_Reg_sscm_jdp_dev4.h"
#define RBA_REG_STCU2_H         "rba_Reg_stcu2_jdp_dev4.h"
#define RBA_REG_STM_H           "rba_Reg_stm_jdp_dev4.h"
#define RBA_REG_SWT_H           "rba_Reg_swt_jdp_dev4.h"
#define RBA_REG_TDM_H           "rba_Reg_tdm_jdp_dev4.h"
#define RBA_REG_TTCAN_H         "rba_Reg_ttcan_jdp_dev4.h"
#define RBA_REG_WKPU_H          "rba_Reg_wkpu_jdp_dev4.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_jdp_dev4.h"
#define RBA_REG_XBIC_H          "rba_Reg_xbic_jdp_dev4.h"
#define RBA_REG_XOSC_H          "rba_Reg_xosc_jdp_dev4.h"

/*
 * hardware specific addressing for MCU_RB_JDP_UC1_DEV4_C2
 */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4_C2)
#define RBA_REG_AMU_H           "rba_Reg_amu_jdp_dev4_c2.h"
#define RBA_REG_C3_H            "rba_Reg_c3_jdp_dev4_c2.h"
#define RBA_REG_CMU_H           "rba_Reg_cmu_jdp_dev4_c2.h"
#define RBA_REG_DCR_H           "rba_Reg_dcr_jdp_dev4_c2.h"
#define RBA_REG_CRC_H           "rba_Reg_crc_jdp_dev4_c2.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_jdp_dev4_c2.h"
#define RBA_REG_DMAMUX_H        "rba_Reg_dmamux_jdp_dev4_c2.h"
#define RBA_REG_DSPI_H          "rba_Reg_dspi_jdp_dev4_c2.h"
#define RBA_REG_DTS_H           "rba_Reg_dts_jdp_dev4_c2.h"
#define RBA_REG_DWPU_H          "rba_Reg_dwpu_jdp_dev4_c2.h"
#define RBA_REG_EBI_H           "rba_Reg_ebi_jdp_dev4_c2.h"
#define RBA_REG_FCCU_H          "rba_Reg_fccu_jdp_dev4_c2.h"
#define RBA_REG_FEC_H           "rba_Reg_fec_jdp_dev4_c2.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_jdp_dev4_c2.h"
#define RBA_REG_FR_H            "rba_Reg_fr_jdp_dev4_c2.h"
#define RBA_REG_GTM_H           "rba_Reg_gtm_jdp_dev4_c2.h"
#define RBA_REG_HSBI_H          "rba_Reg_hsbi_jdp_dev4_c2.h"
#define RBA_REG_HSM2HOST_H      "rba_Reg_hsm2host_jdp_dev4_c2.h"
#define RBA_REG_HSM_H           "rba_Reg_hsm_jdp_dev4_c2.h"
#define RBA_REG_I2C_H           "rba_Reg_i2c_jdp_dev4_c2.h"
#define RBA_REG_IMA_H           "rba_Reg_ima_jdp_dev4_c2.h"
#define RBA_REG_INTC_H          "rba_Reg_intc_jdp_dev4_c2.h"
#define RBA_REG_IRCOSC_H        "rba_Reg_ircosc_jdp_dev4_c2.h"
#define RBA_REG_JDC_H           "rba_Reg_jdc_jdp_dev4_c2.h"
#define RBA_REG_JTAGM_H         "rba_Reg_jtagm_jdp_dev4_c2.h"
#define RBA_REG_LFAST_H         "rba_Reg_lfast_jdp_dev4_c2.h"
#define RBA_REG_LINFLEXD0_H     "rba_Reg_linflexd0_jdp_dev4_c2.h"
#define RBA_REG_LINFLEXD_H      "rba_Reg_linflexd_jdp_dev4_c2.h"
#define RBA_REG_MC_CGM_H        "rba_Reg_mc_cgm_jdp_dev4_c2.h"
#define RBA_REG_MC_ME_H         "rba_Reg_mc_me_jdp_dev4_c2.h"
#define RBA_REG_MC_PCU_H        "rba_Reg_mc_pcu_jdp_dev4_c2.h"
#define RBA_REG_MC_RGM_H        "rba_Reg_mc_rgm_jdp_dev4_c2.h"
#define RBA_REG_MCAN_H          "rba_Reg_mcan_jdp_dev4_c2.h"
#define RBA_REG_MEMU_H          "rba_Reg_memu_jdp_dev4_c2.h"
#define RBA_REG_PASS_H          "rba_Reg_pass_jdp_dev4_c2.h"
#define RBA_REG_PBRIDGE_H       "rba_Reg_pbridge_jdp_dev4_c2.h"
#define RBA_REG_PCM_H           "rba_Reg_pcm_jdp_dev4_c2.h"
#define RBA_REG_PFLASH_H        "rba_Reg_pflash_jdp_dev4_c2.h"
#define RBA_REG_PIT0_H          "rba_Reg_pit0_jdp_dev4_c2.h"
#define RBA_REG_PIT1_H          "rba_Reg_pit1_jdp_dev4_c2.h"
#define RBA_REG_PIT_HSM_H       "rba_Reg_pit_hsm_jdp_dev4_c2.h"
#define RBA_REG_PLLDIG_H        "rba_Reg_plldig_jdp_dev4_c2.h"
#define RBA_REG_PMCDIG_H        "rba_Reg_pmcdig_jdp_dev4_c2.h"
#define RBA_REG_PRAM_H          "rba_Reg_pram_jdp_dev4_c2.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_jdp_dev4_c2.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_jdp_dev4_c2.h"
#define RBA_REG_RCOSC_H         "rba_Reg_rcosc_jdp_dev4_c2.h"
#define RBA_REG_REG_PROT_H      "rba_Reg_reg_prot_jdp_dev4_c2.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_jdp_dev4_c2.h"
#define RBA_REG_SARADC_H        "rba_Reg_saradc_jdp_dev4_c2.h"
#define RBA_REG_SDADC_H         "rba_Reg_sdadc_jdp_dev4_c2.h"
#define RBA_REG_SEMA42_H        "rba_Reg_sema42_jdp_dev4_c2.h"
#define RBA_REG_SIPI_H          "rba_Reg_sipi_jdp_dev4_c2.h"
#define RBA_REG_SIUL2_H         "rba_Reg_siul2_jdp_dev4_c2.h"
#define RBA_REG_SMPU_H          "rba_Reg_smpu_jdp_dev4_c2.h"
#define RBA_REG_SPR_H           "rba_Reg_spr_jdp_dev4_c2.h"
#define RBA_REG_SRX_H           "rba_Reg_srx_jdp_dev4_c2.h"
#define RBA_REG_SSCM_H          "rba_Reg_sscm_jdp_dev4_c2.h"
#define RBA_REG_STCU2_H         "rba_Reg_stcu2_jdp_dev4_c2.h"
#define RBA_REG_STM_H           "rba_Reg_stm_jdp_dev4_c2.h"
#define RBA_REG_SWT_H           "rba_Reg_swt_jdp_dev4_c2.h"
#define RBA_REG_TDM_H           "rba_Reg_tdm_jdp_dev4_c2.h"
#define RBA_REG_TTCAN_H         "rba_Reg_ttcan_jdp_dev4_c2.h"
#define RBA_REG_WKPU_H          "rba_Reg_wkpu_jdp_dev4_c2.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_jdp_dev4_c2.h"
#define RBA_REG_XBIC_H          "rba_Reg_xbic_jdp_dev4_c2.h"
#define RBA_REG_XOSC_H          "rba_Reg_xosc_jdp_dev4_c2.h"

/*
 * hardware specific addressing for MCU_RB_ST_DEV3PLUS_C1
 */
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
#define RBA_REG_AMU_H           "rba_Reg_amu_st_dev3plus_c1.h"
#define RBA_REG_BODY_CTU_H      "rba_Reg_body_ctu_st_dev3plus_c1.h"
#define RBA_REG_CCCU_H          "rba_Reg_cccu_st_dev3plus_c1.h"
#define RBA_REG_CMU_H           "rba_Reg_cmu_st_dev3plus_c1.h"
#define RBA_REG_CRC_H           "rba_Reg_crc_st_dev3plus_c1.h"
#define RBA_REG_DCR_H           "rba_Reg_dcr_st_dev3plus_c1.h"
#define RBA_REG_DMAMUX_H        "rba_Reg_dmamux_st_dev3plus_c1.h"
#define RBA_REG_DMA_H           "rba_Reg_dma_st_dev3plus_c1.h"
#define RBA_REG_DSPI_H          "rba_Reg_dspi_st_dev3plus_c1.h"
#define RBA_REG_DTS_H           "rba_Reg_dts_st_dev3plus_c1.h"
#define RBA_REG_EMIOS_H         "rba_Reg_emios_st_dev3plus_c1.h"
#define RBA_REG_FCCU_H          "rba_Reg_fccu_st_dev3plus_c1.h"
#define RBA_REG_FEC_H           "rba_Reg_fec_st_dev3plus_c1.h"
#define RBA_REG_FLASH_H         "rba_Reg_flash_st_dev3plus_c1.h"
#define RBA_REG_FR_H            "rba_Reg_fr_st_dev3plus_c1.h"

#ifndef RBA_REG_GTM_IPXACT
#define RBA_REG_GTM_H           "rba_Reg_gtm_st_dev3plus_c1.h"
#else
#define RBA_REG_GTM_H           "rba_Reg_gtm_st_dev3plus_c1_ipxact.h"
#endif

#define RBA_REG_I2C_H           "rba_Reg_i2c_st_dev3plus_c1.h"
#define RBA_REG_IMA_H           "rba_Reg_ima_st_dev3plus_c1.h"
#define RBA_REG_INTC_H          "rba_Reg_intc_st_dev3plus_c1.h"
#define RBA_REG_IRCOSC_H        "rba_Reg_ircosc_st_dev3plus_c1.h"
#define RBA_REG_JDC_H           "rba_Reg_jdc_st_dev3plus_c1.h"
#define RBA_REG_JTAGM_H         "rba_Reg_jtagm_st_dev3plus_c1.h"
#define RBA_REG_LFAST_H         "rba_Reg_lfast_st_dev3plus_c1.h"
#define RBA_REG_LINFLEXD0_H     "rba_Reg_linflexd0_st_dev3plus_c1.h"
#define RBA_REG_LINFLEXD_H      "rba_Reg_linflexd_st_dev3plus_c1.h"
#define RBA_REG_LPRCOSC_H       "rba_Reg_lprcosc_st_dev3plus_c1.h"
#define RBA_REG_MCAN_H          "rba_Reg_mcan_st_dev3plus_c1.h"
#define RBA_REG_MC_CGM_H        "rba_Reg_mc_cgm_st_dev3plus_c1.h"
#define RBA_REG_MC_ME_H         "rba_Reg_mc_me_st_dev3plus_c1.h"
#define RBA_REG_MC_PCU_H        "rba_Reg_mc_pcu_st_dev3plus_c1.h"
#define RBA_REG_MC_RGM_H        "rba_Reg_mc_rgm_st_dev3plus_c1.h"
#define RBA_REG_MEMU_H          "rba_Reg_memu_st_dev3plus_c1.h"
#define RBA_REG_PASS_H          "rba_Reg_pass_st_dev3plus_c1.h"
#define RBA_REG_PBRIDGE_H       "rba_Reg_pbridge_st_dev3plus_c1.h"
#define RBA_REG_PCM_H           "rba_Reg_pcm_st_dev3plus_c1.h"
#define RBA_REG_PFLASH_H        "rba_Reg_pflash_st_dev3plus_c1.h"
#define RBA_REG_PIT0_H          "rba_Reg_pit0_st_dev3plus_c1.h"
#define RBA_REG_PIT1_H          "rba_Reg_pit1_st_dev3plus_c1.h"
#define RBA_REG_PLLDIG_H        "rba_Reg_plldig_st_dev3plus_c1.h"
#define RBA_REG_PMCDIG_H        "rba_Reg_pmcdig_st_dev3plus_c1.h"
#define RBA_REG_PRAM_H          "rba_Reg_pram_st_dev3plus_c1.h"
#define RBA_REG_PSI5_H          "rba_Reg_psi5_st_dev3plus_c1.h"
#define RBA_REG_PSI5S_H         "rba_Reg_psi5s_st_dev3plus_c1.h"
#define RBA_REG_REGS_H          "rba_Reg_regs_st_dev3plus_c1.h"
#define RBA_REG_RTC_API_H       "rba_Reg_rtc_api_st_dev3plus_c1.h"
#define RBA_REG_SARADC_H        "rba_Reg_saradc_st_dev3plus_c1.h"
#define RBA_REG_SDADC_H         "rba_Reg_sdadc_st_dev3plus_c1.h"
#define RBA_REG_SEMA42_H        "rba_Reg_sema42_st_dev3plus_c1.h"
#define RBA_REG_SIPI_H          "rba_Reg_sipi_st_dev3plus_c1.h"
#define RBA_REG_SIUL2_H         "rba_Reg_siul2_st_dev3plus_c1.h"
#define RBA_REG_SMPU_H          "rba_Reg_smpu_st_dev3plus_c1.h"
#define RBA_REG_SPR_H           "rba_Reg_spr_st_dev3plus_c1.h"
#define RBA_REG_SRX_H           "rba_Reg_srx_st_dev3plus_c1.h"
#define RBA_REG_SSCM_H          "rba_Reg_sscm_st_dev3plus_c1.h"
#define RBA_REG_STCU2_H         "rba_Reg_stcu2_st_dev3plus_c1.h"
#define RBA_REG_STDBY_CTU_H     "rba_Reg_stdby_ctu_st_dev3plus_c1.h"
#define RBA_REG_STM_H           "rba_Reg_stm_st_dev3plus_c1.h"
#define RBA_REG_SWT_H           "rba_Reg_swt_st_dev3plus_c1.h"
#define RBA_REG_TDM_H           "rba_Reg_tdm_st_dev3plus_c1.h"
#define RBA_REG_TTCAN_H         "rba_Reg_ttcan_st_dev3plus_c1.h"
#define RBA_REG_WKPU_H          "rba_Reg_wkpu_st_dev3plus_c1.h"
#define RBA_REG_XBAR_H          "rba_Reg_xbar_st_dev3plus_c1.h"
#define RBA_REG_XBIC_H          "rba_Reg_xbic_st_dev3plus_c1.h"
#define RBA_REG_XOSC_H          "rba_Reg_xosc_st_dev3plus_c1.h"

#else
#error "UNSUPPORTED MACHINE_TYPE!"
#endif

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
