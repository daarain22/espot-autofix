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
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:rba_FlsIfx_Poll$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           LLD for Infineon TriCore Flash
 *
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "rba_FlsIfx.h"

#ifdef RBA_FLSIFX_FLASH
#include "rba_Reg.h"
#include RBA_REG_FLASH_H
#include "rba_FlsIfx_Prv.h"


/*
 *********************************************************************
 * Global Variables
 *********************************************************************
 */


/**
 *********************************************************************
 * rba_FlsIfx_Poll() Polling function for IFX Flash
 *
 * Polls the status of erasing or programming.
 *
 * \param  none
 * \return Status of IFX flash devices
 * \retval RBA_FLSIFX_POLL_READY: Erasing or programming finished
 * \retval RBA_FLSIFX_POLL_BUSY : Erasing or programming is in progress
 * \retval RBA_FLSIFX_POLL_ERROR: Erasing or programming aborted with error
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint16 rba_FlsIfx_Poll(void)
{
    uint16 stRet_u16 = RBA_FLSIFX_POLL_BUSY;                /* Return type */

    #if(RBA_FLS_HSM_ACTIVE == FALSE)
	/* Check for the programming or erasing sequence to be requested, still in action or finished */
	/* The FSR register is not only implemented for PMU0 but controls flash functionality instead */
	if((rba_Reg_GetBit(FLASH0, FSR, FSR_PROG) != FALSE) || (rba_Reg_GetBit(FLASH0, FSR, FSR_ERASE) != FALSE))
    {
	    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
     	/* Check if PFlash(0) is affected and if erasing/programming is ready */
        #if((MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4) || (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B))
		if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) &&
		   ((rba_Reg_GetBit(FLASH0, FSR, FSR_P0BUSY) == FALSE) && (rba_Reg_GetBit(FLASH0, FSR, FSR_P1BUSY) == FALSE)))
        #else
		if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) &&
	       (rba_Reg_GetBit(FLASH0, FSR, FSR_P0BUSY) == FALSE))
        #endif
		{
			/* Set status to ready */
			stRet_u16 = RBA_FLSIFX_POLL_READY;
		}

		/* Check if PFlash1 is affected and if erasing/programming is ready */
        #if((MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4) || (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B))
		if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1) &&
		   ((rba_Reg_GetBit(FLASH0, FSR, FSR_P2BUSY) == FALSE) && (rba_Reg_GetBit(FLASH0, FSR, FSR_P3BUSY) == FALSE)))
        #else
		if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1) &&
		   (rba_Reg_GetBit(FLASH0, FSR, FSR_P1BUSY) == FALSE))
        #endif
		{
			/* Set status to ready */
			stRet_u16 = RBA_FLSIFX_POLL_READY;
		}
	    /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
	    #endif

		/* Check if DFlash0 is affected and if erasing/programming is ready */
		if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0) &&
		   (rba_Reg_GetBit(FLASH0, FSR, FSR_D0BUSY) == FALSE))
		{
			/* Set status to ready */
			stRet_u16 = RBA_FLSIFX_POLL_READY;
		}
    }
	#else
	if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
	{
	    /* Check for the programming or erasing sequence to be requested, still in action or finished */
		/* The FSR register is not only implemented for PMU0 but controls flash functionality instead */
		if((rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_PROG) != FALSE) || (rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_ERASE) != FALSE))
		{
			if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_D1BUSY) == FALSE)
			{
				/* Set status to ready */
				stRet_u16 = RBA_FLSIFX_POLL_READY;
			}
		}
	}
    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
	else
	{
	    /* Check for the programming or erasing sequence to be requested, still in action or finished */
	    /* The FSR register is not only implemented for PMU0 but controls flash functionality instead */
	    if((rba_Reg_GetBit(FLASH0, FSR, FSR_PROG) != FALSE) || (rba_Reg_GetBit(FLASH0, FSR, FSR_ERASE) != FALSE))
	    {
		    /* Check if PFlash(0) is affected and if erasing/programming is ready */
            #if((MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4) || (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B))
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) &&
               ((rba_Reg_GetBit(FLASH0, FSR, FSR_P0BUSY) == FALSE) && (rba_Reg_GetBit(FLASH0, FSR, FSR_P1BUSY) == FALSE)))
            #else
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) &&
               (rba_Reg_GetBit(FLASH0, FSR, FSR_P0BUSY) == FALSE))
            #endif
            {
                /* Set status to ready */
                stRet_u16 = RBA_FLSIFX_POLL_READY;
            }

            /* Check if PFlash1 is affected and if erasing/programming is ready */
            #if((MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4) || (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B))
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1) &&
               ((rba_Reg_GetBit(FLASH0, FSR, FSR_P2BUSY) == FALSE) && (rba_Reg_GetBit(FLASH0, FSR, FSR_P3BUSY) == FALSE)))
            #else
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1) &&
               (rba_Reg_GetBit(FLASH0, FSR, FSR_P1BUSY) == FALSE))
            #endif
            {
                /* Set status to ready */
                stRet_u16 = RBA_FLSIFX_POLL_READY;
            }
	    }
	}
    /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
    #endif

	/* RBA_FLS_HSM_ACTIVE */
	#endif

    return stRet_u16;
}
/* RBA_FLSIFX_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
