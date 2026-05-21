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
 * $Name______:rba_FlsJdp_Read$
 * $Variant___:AR40.3.0.0$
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


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"

#ifdef RBA_FLSJDP_FLASH
#include "rba_Reg.h"
#include RBA_REG_FLASH_H
#include "rba_FlsJdp_Prv.h"

/**
 *********************************************************************
 *  rba_FlsJdp_Read() Reading function for JDP Flash.
 *
 * Reads back data from a certain address area into the FLS
 * data buffer. The read function is not allowed to change the
 * order address.
 *
 * \param    numBytes_uo         : Number of bytes to be read
 * \return   Status of read order
 * \retval   FLS_RB_ST_OK_E      : Reading successful
 * \retval   FLS_RB_ST_ERROR_E   : Error occurred
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten rba_FlsJdp_Read(Fls_LengthType numBytes_uo)
{
    uint32  ctLoop_u32;
    uint32* adFlash_pu32;
    uint32* adDest_pu32;
    /* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
	uint8* adFlash_pu8 = (uint8*)Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;   /* Temporary source address */
    uint8* adDest_pu8  = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Read_pu8;   /* Temporary read buffer pointer (target address) */

    Fls_Rb_stReturn_ten stReturn_en = FLS_RB_ST_OK_E;   /* Return value */

    uint32 xNumBytes8BitPre_u32  = 0;                   /* Amount of misaligned bytes to reach the 1st 32 bit alignment */
    uint32 xNumBytes32Bit_u32    = 0;                   /* Amount of 32 bit aligned bytes */
    uint32 xNumBytes8BitPost_u32 = 0;                   /* Amount of misaligned bytes at the end */

    /* MISRA RULE 11.3 VIOLATION: Cast necessary for word aligned access */
    uint32 adrFlash_u32 = (uint32)adFlash_pu8;          /* Target address */

    /* Calculate alignment situation of start addresses */
    if(numBytes_uo >= 4)
    {
        /* --> 32 bit copy process at least possible for one time */

        /* Calculate number of bytes until a 32 Bit aligned flash address is reached */
        xNumBytes8BitPre_u32 = ((adrFlash_u32 + 3) & (uint32)(~0x03)) - adrFlash_u32;

        /* Start the 8 bit pre copy process (direct copy routine without rba_BswSrv for faster access) */
        for(ctLoop_u32 = 0; ctLoop_u32 < xNumBytes8BitPre_u32; ctLoop_u32++)
        {
            *adDest_pu8 = *adFlash_pu8;
            adDest_pu8++;
            adFlash_pu8++;
        }

        /* Check if RAM address fulfills the 32 bit alignment rule after the "8BitPre" copy */
        if(((uint32)(*adDest_pu8) & 0x03) == 0)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for word aligned access */
            adFlash_pu32 = (uint32*)(uint32)adFlash_pu8;
			/* MISRA RULE 11.3 VIOLATION: Cast necessary for word aligned access */
            adDest_pu32  = (uint32*)(uint32)adDest_pu8;

            /* Calculate length of 32bit copy */
            xNumBytes32Bit_u32 = (numBytes_uo - xNumBytes8BitPre_u32) & (uint32)(~0x03);

            /* Start the 32 bit copy process (direct copy routine without rba_BswSrv for faster access) */
            for(ctLoop_u32 = 0; ctLoop_u32 < (xNumBytes32Bit_u32 / 4); ctLoop_u32++)
            {
                *adDest_pu32 = *adFlash_pu32;
                adDest_pu32++;
                adFlash_pu32++;
            }

            /* Cast back for the following 8 bit copy process */
			/* MISRA RULE 11.4 VIOLATION: Cast necessary for byte wise access */
            adFlash_pu8 = (uint8*)adFlash_pu32;
			/* MISRA RULE 11.4 VIOLATION: Cast necessary for byte wise access */
            adDest_pu8  = (uint8*)adDest_pu32;
        }
    }

    /* Calculate number of remaining bytes */
    xNumBytes8BitPost_u32 = (numBytes_uo - xNumBytes8BitPre_u32) - xNumBytes32Bit_u32;

    /* Start the 8 bit post copy process (direct copy routine without rba_BswSrv for faster access) */
    for(ctLoop_u32 = 0; ctLoop_u32 < xNumBytes8BitPost_u32; ctLoop_u32++)
    {
        *adDest_pu8 = *adFlash_pu8;
        adDest_pu8++;
        adFlash_pu8++;
    }


    /* Check for Read-While-Write Event errors */
    if(rba_Reg_GetBit(FLASH, MCR, MCR_RWE) != FALSE)
    {
        /* Report Error in case of errors */
        stReturn_en = FLS_RB_ST_ERROR_E;

        /* Clear the rwe error status bit by writing it to 1 */
        rba_Reg_SetBit(FLASH, MCR, MCR_RWE);
    }
    #if(RBA_FLS_HSM_ACTIVE == FALSE)
    /* Check for possible uncorrectable errors in PFlash only */
    /* This test is not performed for DFlash since the complete order is not valid if only one uncorrectable error occurs. */
    else if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 != RBA_FLSJDP_DFLASH0) &&
            (rba_Reg_GetBit(FLASH, MCR, MCR_EER) != FALSE))
    #else
    else if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 != RBA_FLSJDP_DFLASH0_HSM) &&
            (rba_Reg_GetBit(FLASH, MCR, MCR_EER) != FALSE))
    #endif
    {
        /* Report Error in case of errors */
        stReturn_en = FLS_RB_ST_ERROR_E;

        /* Clear the ecc error status bit by writing it to 1 */
        rba_Reg_SetBit(FLASH, MCR, MCR_EER);
    }
    else
    {
        /* If no error indicate the number of bytes read */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo = numBytes_uo;
    }


    /* Up to now the complete order is finished and not aborted */
    #if(FLS_RB_SUSPEND_API != FALSE)
    /* Check for an active suspend request although the current order might be finished */
    /* already -> indicate end of job to the user */
    if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_REQUESTED_E)
    {
        /* Set suspended indicator */
        Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_NOT_NECESSARY_E;
    }

    /* Check for an active resume request */
    if(Fls_Rb_stSuspend_en == FLS_RB_ST_RESUME_REQUESTED_E)
    {
        Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_IDLE_E;
    }
    /* FLS_RB_SUSPEND_API */
    #endif

    return (stReturn_en);
}
/* RBA_FLSJDP_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
