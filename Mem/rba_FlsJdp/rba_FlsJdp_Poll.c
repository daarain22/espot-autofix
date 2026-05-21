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
 * $Name______:rba_FlsJdp_Poll$
 * $Variant___:AR40.5.1.0$
 * $Revision__:0$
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

#include "Fls.h"

#ifdef RBA_FLSJDP_FLASH
#include "rba_FlsJdp.h"
#include "rba_Reg.h"
#include RBA_REG_FLASH_H
#include "rba_FlsJdp_Prv.h"

/**
 *********************************************************************
 * rba_FlsJdp_Poll() Polling function for JDP Flash
 *
 * Polls the status of erasing or programming.
 *
 * \param  none
 * \return Status of JDP flash devices
 * \retval RBA_FLSJDP_POLL_READY: Erasing or programming finished
 * \retval RBA_FLSJDP_POLL_BUSY : Erasing or programming is in progress
 * \retval RBA_FLSJDP_POLL_ERROR: Erasing or programming aborted with error
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint16 rba_FlsJdp_Poll(uint16 numSector_u16)
{
    uint16 stRet_u16 = RBA_FLSJDP_POLL_BUSY;           /* Return type */

    /* Check for Program/Erase Completion */
    #if(RBA_FLS_HSM_ACTIVE != FALSE)
    if(((((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
          (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM) ||
          (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST)) &&
         (rba_Reg_GetBit(FLASH, MCRA, MCRA_DONEA) != FALSE)) ||
        (((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0) ||
          (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH1)) &&
         (rba_Reg_GetBit(FLASH, MCR, MCR_DONE) != FALSE))) &&
       (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b != FALSE))
    #else
    if((rba_Reg_GetBit(FLASH, MCR, MCR_DONE) != FALSE) &&
       (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b != FALSE))
    #endif
    {
        /* Check for Successful Programming */
        stRet_u16 = RBA_FLSJDP_POLL_READY;

        /* Check for the quality of bits during  recent programming or erasing */
        #if(RBA_FLS_HSM_ACTIVE != FALSE)
        if((((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
             (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM) ||
             (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST)) &&
            (rba_Reg_GetBit(FLASH, MCRA, MCRA_PEGA) == FALSE)) ||
           (((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0) ||
             (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH1)) &&
            (rba_Reg_GetBit(FLASH, MCR, MCR_PEG) == FALSE)))
        #else
        if(rba_Reg_GetBit(FLASH, MCR, MCR_PEG) == FALSE)
        #endif
        {
            stRet_u16 = RBA_FLSJDP_POLL_ERROR;
        }

        /* Check for rwe errors */
        if(rba_Reg_GetBit(FLASH, MCR, MCR_RWE) != FALSE)
        {
            stRet_u16 = RBA_FLSJDP_POLL_ERROR;

			/* Clear the rwe error status bit by writing it to 1 */
			rba_Reg_SetBit(FLASH, MCR, MCR_RWE);
        }


        /* Achieve synchronization between S/w and H/w access by now */
        RBA_BSWSRV_JDP_MSYNC();


        /* Clear high voltage operation bit which stops programming or erasing operation in flash */
        #if(RBA_FLS_HSM_ACTIVE != FALSE)
        /* Only the HSM sectors and the UTest will be accessed via the Alternate Program and Erase Interface */
        if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
           (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM) ||
           (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST))
        {
            rba_Reg_ClrBit(FLASH, MCRA, MCRA_EHVA);
        }
        else
        #endif
        {
            rba_Reg_ClrBit(FLASH, MCR, MCR_EHV);
        }


        /* Differ between program/erase request */
        /* If programming is requested */
        if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].OrderType_en == FLS_RB_WRITE_ORDER_E)
        {
            /* Clear the request for Programming */
            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            /* Only the HSM sectors and the UTest will be accessed via the Alternate Program and Erase Interface */
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST))
            {
                rba_Reg_ClrBit(FLASH, MCRA, MCRA_PGMA);
            }
            else
            #endif
            {
                rba_Reg_ClrBit(FLASH, MCR, MCR_PGM);
            }
        }
        else
        {
            /* If Erasing is requested clear the request for Erasing */
            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            /* Only the HSM sectors and the UTest will be accessed via the Alternate Program and Erase Interface */
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM))
            {
                rba_Reg_ClrBit(FLASH, MCRA, MCRA_ERSA);
            }
            else
            #endif
            {
                rba_Reg_ClrBit(FLASH, MCR, MCR_ERS);
            }

            /* Deselect the sectors after erase request is success */
            rba_FlsJdp_SelectionSequence(numSector_u16, RBA_FLSJDP_PERFORM_SECT_DESELECT);
        }

        /* Lock the Sector */
        rba_FlsJdp_Lock_Sequence(numSector_u16, RBA_FLSJDP_PERFORM_SECT_LOCK);
    }
    return (stRet_u16);
}
/* RBA_FLSJDP_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
