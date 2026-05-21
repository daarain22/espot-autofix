/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
/*!
 * \rba_comp Mcu
 *  @{
 */
#include "Mcu.h"
#include "rba_Reg.h"

#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"
/*!
 ***************************************************************************************************
 * \brief   Returns the content of the ChipId register(s)
 *
 * \param[out]  Mcu_Rb_ChipId_tst   The returned structure is machine depended. The following register(s) are returned \n
 *                                  IFX: SCU_CHIPID \n
 *                                  JDP: SIUL2_MIDR1, SIUL2_MIDR2
 * \rba_example
 * \code
 * #include "Mcu.h"
 * void main(void)
 * {
 *      Mcu_Rb_ChipId_tst ChipId_st;
 *      Mcu_Rb_GetChipId(&ChipId_st);
 * }
 * \endcode
 ***************************************************************************************************
 */

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_SIUL2_H

void Mcu_Rb_GetChipId(Mcu_Rb_ChipId_tst* ChipId_st)
{
    uint32            regMIDR1_u32;
    uint32            regMIDR2_u32;

    // Read register to local variable to omit unneeded register reads of an register which does not change
    regMIDR1_u32 = SIUL2_PD.MIDR1;
    regMIDR2_u32 = SIUL2_PD.MIDR2;

    // Read SIUL2_PD_MIDR1
    ChipId_st->MIDR1.PartNum         = (uint16)((regMIDR1_u32 & rba_Reg_Mask(SIUL2, MIDR1, MIDR1_PARTNUM))         >> RBA_REG_SIUL2_MIDR1_PARTNUM_POS);
    ChipId_st->MIDR1.ED              =  (uint8)((regMIDR1_u32 & rba_Reg_Mask(SIUL2, MIDR1, MIDR1_ED))              >> RBA_REG_SIUL2_MIDR1_ED_POS);
    ChipId_st->MIDR1.PKG             =  (uint8)((regMIDR1_u32 & rba_Reg_Mask(SIUL2, MIDR1, MIDR1_PKG))             >> RBA_REG_SIUL2_MIDR1_PKG_POS);
    ChipId_st->MIDR1.MAJOR_MASK      =  (uint8)((regMIDR1_u32 & rba_Reg_Mask(SIUL2, MIDR1, MIDR1_MAJOR_MASK))      >> RBA_REG_SIUL2_MIDR1_MAJOR_MASK_POS);
    ChipId_st->MIDR1.MINOR_MASK      =  (uint8)((regMIDR1_u32 & rba_Reg_Mask(SIUL2, MIDR1, MIDR1_MINOR_MASK))      >> RBA_REG_SIUL2_MIDR1_MINOR_MASK_POS);

    // Read SIUL2_PD_MIDR2
    ChipId_st->MIDR2.SF              =  (uint8)((regMIDR2_u32 & rba_Reg_Mask(SIUL2, MIDR2, MIDR2_SF))              >> RBA_REG_SIUL2_MIDR2_SF_POS);
    ChipId_st->MIDR2.FLASH_SIZE_1    =  (uint8)((regMIDR2_u32 & rba_Reg_Mask(SIUL2, MIDR2, MIDR2_FLASH_SIZE_1))    >> RBA_REG_SIUL2_MIDR2_FLASH_SIZE_1_POS);
    ChipId_st->MIDR2.FLASH_SIZE_2    =  (uint8)((regMIDR2_u32 & rba_Reg_Mask(SIUL2, MIDR2, MIDR2_FLASH_SIZE_2))    >> RBA_REG_SIUL2_MIDR2_FLASH_SIZE_2_POS);
    ChipId_st->MIDR2.FAMILYNUM       =  (uint8)((regMIDR2_u32 & rba_Reg_Mask(SIUL2, MIDR2, MIDR2_FAMILYNUM))       >> RBA_REG_SIUL2_MIDR2_FAMILYNUM_POS);
}

#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_SCU_H

void Mcu_Rb_GetChipId(Mcu_Rb_ChipId_tst* ChipId_st)
{
    uint32            regCHIPID_u32;

    // Read register to local variable to omit unneeded register reads of an register which does not change
    regCHIPID_u32 = SCU.CHIPID;

    ChipId_st->SEC   = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_SEC))    >> RBA_REG_SCU_CHIPID_SEC_POS);
    ChipId_st->SP    = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_SP))     >> RBA_REG_SCU_CHIPID_SP_POS);
    ChipId_st->FSIZE = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_FSIZE))  >> RBA_REG_SCU_CHIPID_FSIZE_POS);
    ChipId_st->UCODE = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_UCODE))  >> RBA_REG_SCU_CHIPID_UCODE_POS);
    ChipId_st->EEA   = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_EEA))    >> RBA_REG_SCU_CHIPID_EEA_POS);
    ChipId_st->CHID  = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_CHID))   >> RBA_REG_SCU_CHIPID_CHID_POS);
    ChipId_st->CHTEC = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_CHTEC))  >> RBA_REG_SCU_CHIPID_CHTEC_POS);
    ChipId_st->CHREV = (uint8)((regCHIPID_u32 & rba_Reg_Mask(SCU, CHIPID, CHIPID_CHREV))  >> RBA_REG_SCU_CHIPID_CHREV_POS);
}
#else

#error "Machine family not supported"

#endif

#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
