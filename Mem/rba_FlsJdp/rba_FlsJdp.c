/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2015 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:rba_FlsJdp$
 * $Variant___:AR40.5.1.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           LLD for JDP McKinley Flash
 *
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"

#ifdef RBA_FLSJDP_FLASH
#include "rba_FlsJdp.h"
#include "rba_Reg.h"
#include RBA_REG_FLASH_H
#include "rba_FlsJdp_Prv.h"

/*
 *********************************************************************
 * Global Variables
 *********************************************************************
 */
/* Workaround for ST Dev3+ - Eiger
 * The LOWLOCK / LOWSEL assignment for the 16k sectors are different compared to JDP
 * numSector_u16 = 0 = 0x00FC_0000 = LOWLOCK[3] = LOWSEL[3]
 * numSector_u16 = 1 = 0x00FC_4000 = LOWLOCK[1] = LOWSEL[1]
 * numSector_u16 = 2 = 0x00FC_8000 = LOWLOCK[4] = LOWSEL[4]
 * numSector_u16 = 3 = 0x00FC_C000 = LOWLOCK[2] = LOWSEL[2] */
#if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
/* The Bit position is reduced by one because the first sector is not used in LOWLOCK and LOWSEL! */
static const uint8 LowLockSelect_u8[4] = {2, 0, 3, 1};
#endif


/**
 *********************************************************************
 * rba_FlsJdp_SelectionSequence(): Function to select/de-select the
 *                                 requested flash sector(s) of JDP devices
 *
 * This function is required to be called before and after performing
 * an erase operation. All the user requested sector(s) will be selected at
 * once and HIGH voltage erase operation is performed on all those sectors
 *
 * \param    numSector_u16: Sector to be selected
 * \param    actionType_u8: select / de-select action to perform
 * \return   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_FlsJdp_SelectionSequence(uint16 numSector_u16, uint8 actionType_u8)
{
    uint8 Cnt_u8;

	/* *********************************************************************** *
     * Perform selection of the sector(s) before a high voltage erase is done  *
     * *********************************************************************** */
    if(actionType_u8 == RBA_FLSJDP_PERFORM_SECT_SELECT)
    {
        /* Area in the 256K address space */
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH1)
        {
            FLASH.SEL[2] |= (uint32)(1 << numSector_u16);
        }
        /* Area in the high address space */
        /* The access to the DFlash from Host is prohibited for the HSM */
        #if(RBA_FLS_HSM_ACTIVE == FALSE)
        else if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0)
        {
            FLASH.SEL[1] |= (uint32)(1 << numSector_u16);
        }
        #endif
        /* Area in the low address space */
        else
        {
            /* *************************:::HSM RELEVANT SECTORS:::****************************
             * Selection of FSR.SEL registers for sectors specific to HSM device;
             * Bosch internal the HSM DFlash is also accessed from the HOST.
             *
             * ******************************************************************************* */
            /* Area in the mid address space */
            /* The access to DFlash or PFlash of the HSM is prohibited for the HOST */
            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM)
            {
                FLASH.SEL[0] |= (uint32)(1 << numSector_u16);
            }
            /* The handling for the SEL0 register for HSM code & data sectors is done seperately due to the unorganized gap *
             * between the register mappings compared to the successive memory map due to different Read while write areas  */
            /* Area in the low address space for HSM */
            else if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM)
            {
                if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo >= RBA_FLSJDP_HSMCODE_SEC0_START) &&
                   (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo <= RBA_FLSJDP_HSMCODE_SEC0_END))
                {
                    FLASH.SEL[0] |= (uint32)(1 << RBA_FLSJDP_SET_HSMCODE_SEC0);
                }
                else if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo >= RBA_FLSJDP_HSMCODE_SEC1_START) &&
                        (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo <= RBA_FLSJDP_HSMCODE_SEC1_END))
                {
                    FLASH.SEL[0] |= (uint32)(1 << RBA_FLSJDP_SET_HSMCODE_SEC1);
                }
                else
                {
                    FLASH.SEL[0] |= (uint32)(1 << RBA_FLSJDP_SET_HSMCODE_SECx);
                }
            }
            /* Area in the low address space PF */
            else
            /* RBA_FLS_HSM_ACTIVE != FALSE */
            #endif
            {
                /* Check if the sector number is for 16KB address range. This is to consider the gap in the register mapping */
                /* for LSL and MSL register between 16KB and 32KB address range Only necessary for JDP Device 3 & Device 4   */
                #if((MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2) && (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2_C2))
                if(numSector_u16 < RBA_FLSJDP_NUM_LOWADDR16K_SPACE)
                #endif
                {
                    /* Workaround for ST Dev3+ - Eiger
                     * -> Remapping of the Bit definition */
                    #if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
                    numSector_u16 = LowLockSelect_u8[numSector_u16];
                    #endif

                    /* Add the Bit offset 17 to start at the first used 16k sector in LOWSEL! */
                    FLASH.SEL[0] |= (uint32)(1 << (numSector_u16 + 17));
                }
                #if((MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2) && (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2_C2))
                else
                {
                    /* Add the Bit offset 18 to start at the first used 32k sector in LOWSEL! */
                    FLASH.SEL[0] |= (uint32)(1 << (numSector_u16 + 18));
                }
                #endif
            }
        }
    }
    else
    /* *************************************************************************** *
     * Perform de-selection of the sector(s) after an high voltage erase is done   *
     * *************************************************************************** */
    {
        /* Resetting of the FSR SELECT registers necessary after end of erase sequence
         * in order to avoid the status being held due to previous flash accesses!
         **/
        for (Cnt_u8 = 0; Cnt_u8 < 3; Cnt_u8++)
        {
            FLASH.SEL[Cnt_u8]  &= ~(RBA_FLSJDP_REG_RESET_VALUE);
        }
    }
}


/**
 *********************************************************************
 *  rba_FlsJdp_Lock_Sequence(): Function to unlock/lock the requested
 *                              flash sector(s) of JDP devices
 *
 * \param    numSector_u16 : Sector(s) to be unlocked/ locked.
 * \param    actionType_u8 : Unlokc / Lock action to perform.
 * \retval none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_FlsJdp_Lock_Sequence(uint16 numSector_u16, uint8 actionType_u8)
{
	uint8 Cnt_u8;

    /* *********************************************************************** *
     * Perform unlocking of the sector(s) before a high voltage access is done *
     * *********************************************************************** */
    if(actionType_u8 == RBA_FLSJDP_PERFORM_SECT_UNLOCK)
    {
        /* If the area falls in the 256K address space(14x256KB PF1 User) */
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH1)
        {
            FLASH.LOCK[2] &= (uint32)(~(1 << numSector_u16));
        }
        /* If the area falls in the high address space (4x64KB DF User) */
        /* The access to the DFlash from Host is prohibited for the HSM */
        #if(RBA_FLS_HSM_ACTIVE == FALSE)
        else if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0)
        {
            FLASH.LOCK[1] &= (uint32)(~(1 << numSector_u16));
        }
        #endif
        else
        {
            /* *************************:::HSM RELEVANT SECTORS:::************************* *
             * Lock/unlock of FSR.SEL registers for sectors specific to HSM device          *
             * **************************************************************************** */
            /* If the area falls in the mid address space(2x16KB HSMDF User) */
            /* The access to DFlash or PFlash of the HSM is prohibited for the HOST */
            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM)
            {
                FLASH.LOCK0A &= (uint32)(~(1 << numSector_u16));
            }
            /* The handling for the LOCK0 register for HSM code & data sectors is done seperately due to the unorganized gap *
             * between the register mappings compared to the successive memory map due to different Read while write areas   */
            /* Area in the low address space for HSM */
            else if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM)
            {
                if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo >= RBA_FLSJDP_HSMCODE_SEC0_START) &&
                   (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo <= RBA_FLSJDP_HSMCODE_SEC0_END))
                {
                    FLASH.LOCK0A &= (uint32)(~(1 << RBA_FLSJDP_SET_HSMCODE_SEC0));
                }
                else if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo >= RBA_FLSJDP_HSMCODE_SEC1_START) &&
                        (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo <= RBA_FLSJDP_HSMCODE_SEC1_END))
                {
                    FLASH.LOCK0A &= (uint32)(~(1 << RBA_FLSJDP_SET_HSMCODE_SEC1));
                }
                else
                {
                    FLASH.LOCK0A &= (uint32)(~(1 << RBA_FLSJDP_SET_HSMCODE_SECx));
                }
            }
            else if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST)
            {
                FLASH.LOCK0A &= (uint32)(~(1 << RBA_FLSJDP_SET_UTEST));
            }
            /* If the area falls in the low address space(PF0 User) */
            else
            /* RBA_FLS_HSM_ACTIVE != FALSE */
            #endif
            {
                /* Check if the sector number is for 16KB address range. This is to consider the gap in the register mapping */
                /* for LSL and MSL register between 16KB and 32KB address range Only necessary for JDP Device 3 and Device 4 */
                #if((MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2) && (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2_C2))
                if(numSector_u16 < RBA_FLSJDP_NUM_LOWADDR16K_SPACE)
                #endif
                {
                    /* Workaround for ST Dev3+ - Eiger
                     * -> Remapping of the Bit definition */
                    #if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
                    numSector_u16 = LowLockSelect_u8[numSector_u16];
                    #endif

                    /* Add the Bit offset 17 to start at the first used 16k sector in LOWLOCK! */
                    FLASH.LOCK[0] &= (uint32)(~(1 << (numSector_u16 + 17)));
                }
                #if((MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2) && (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV2_C2))
                else
                {
                    /* Add the Bit offset 18 to start at the first used 32k sector in LOWLOCK! */
                    FLASH.LOCK[0] &= (uint32)(~(1 << (numSector_u16 + 18)));
                }
                #endif
            }
        }
    }
    else
    /* *********************************************************************** *
     * Perform locking of the sector(s) after an high voltage access is done   *
     * *********************************************************************** */
    {
        /* Resetting of the FSR LOCK registers necessary after end of erase sequence
         * in order to avoid the status being held due to previous flash accesses!
         **/
        for (Cnt_u8 = 0; Cnt_u8 < 3; Cnt_u8++)
        {
            FLASH.LOCK[Cnt_u8] |= RBA_FLSJDP_REG_RESET_VALUE;
        }

        /* While running in HSM the alternate Lock Register must also be resetted */
        #if(RBA_FLS_HSM_ACTIVE != FALSE)
        FLASH.LOCK0A |= RBA_FLSJDP_REG_RESET_VALUE;
        #endif
    }
}


void rba_FlsJdp_RegisterReset(void)
{
    uint8 Cnt_u8;


    /* Clear Suspend bits */
    /* PSUS / ESUS can be cleared only when DONE and EHV are high */
    rba_Reg_ClrBit(FLASH, MCR, MCR_PSUS);
    rba_Reg_ClrBit(FLASH, MCR, MCR_ESUS);

    /* Disable high voltage operation */
    rba_Reg_ClrBit(FLASH, MCR, MCR_EHV);

    /* PGM can be cleared only when PSUS and EHV are low and DONE is high */
    rba_Reg_ClrBit(FLASH, MCR, MCR_PGM);

    /* ERS can be cleared only when ESUS and EHV are low and DONE is high */
    rba_Reg_ClrBit(FLASH, MCR, MCR_ERS);


    #if(RBA_FLS_HSM_ACTIVE != FALSE)
    /* Clear Suspend bits */
    /* PSUSa / ESUSa can be cleared only when DONEa and EHVa are high */
    rba_Reg_ClrBit(FLASH, MCRA, MCRA_PSUSA);
    rba_Reg_ClrBit(FLASH, MCRA, MCRA_ESUSA);

    /* Disable high voltage operation */
    rba_Reg_ClrBit(FLASH, MCRA, MCRA_EHVA);

    /* PGMa can be cleared only when PSUSa and EHVa are low and DONEa is high */
    rba_Reg_ClrBit(FLASH, MCRA, MCRA_PGMA);

    /* ERSa can be cleared only when ESUSa and EHVa are low and DONEa is high */
    rba_Reg_ClrBit(FLASH, MCRA, MCRA_ERSA);
    #endif


    /* Disable Program/Erase Complete Interrupt */
    rba_Reg_ClrBit(FLASH, MCR, MCR_PECIE);


    /* Clear Status bits */
    /* Clear the ECC Event Error bit (EER) by writing it to 1 */
    rba_Reg_SetBit(FLASH, MCR, MCR_EER);

    /* Clear the Read-While-Write Event Error bit (RWE) by writing it to 1 */
    rba_Reg_SetBit(FLASH, MCR, MCR_RWE);

    /* Clear the Single Bit Correction bit (SBC) by writing it to 1 */
    rba_Reg_SetBit(FLASH, MCR, MCR_SBC);


    /* Resetting of the FSR SELECT and LOCK registers necessary during init sequence
     * in order to avoid the status being held after debugger flash programming sequence */
    for (Cnt_u8 = 0; Cnt_u8 < 3; Cnt_u8++)
    {
        FLASH.SEL[Cnt_u8]  &= ~(RBA_FLSJDP_REG_RESET_VALUE);
        FLASH.LOCK[Cnt_u8] |=  (RBA_FLSJDP_REG_RESET_VALUE);
    }

    /* While running in HSM the alternate Lock Register must also be resetted */
    #if(RBA_FLS_HSM_ACTIVE != FALSE)
    FLASH.LOCK0A |= RBA_FLSJDP_REG_RESET_VALUE;
    #endif
}
/* RBA_FLSJDP_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
