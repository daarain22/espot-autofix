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
 * $Name______:rba_FlsIfx_Compare$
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

#if (FLS_COMPARE_API != FALSE)
/**
 *********************************************************************
 *  rba_FlsIfx_Compare() Compare flash data
 *
 * Compares a given address range of data byte wise.
 *
 * \param    numBytes_uo         : Number of bytes to be compared
 * \return   Status of programming
 * \retval   FLS_RB_ST_OK_E      : Comparison successful
 * \retval   FLS_RB_ST_ERROR_E   : Comparison failed
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten rba_FlsIfx_Compare(Fls_LengthType numBytes_uo)
{
    uint32 ctLoop_u32;
	Fls_Rb_stReturn_ten stReturn_en = FLS_RB_ST_OK_E;       /* Return value */
    uint32 xNumBytes8BitPre_u32  = 0;                       /* Amount of misaligned bytes to reach the 1st 32 bit alignment */
    uint32 xNumBytes32Bit_u32    = 0;                       /* Amount of 32 bit aligned bytes */
    uint32 xNumBytes8BitPost_u32 = 0;                       /* Amount of misaligned bytes at the end */

    /* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
    uint8* adFlash_pu8 = (uint8*)Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;   /* Temporary source address */
    uint8* adDest_pu8  = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Read_pu8;   /* Temporary read buffer pointer (target address) */

    /* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
    uint32 adrFlash_u32 = (uint32)adFlash_pu8;              /* Target address */
    /* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
    uint32 adrDest_u32  = (uint32)adDest_pu8;               /* Source address */

    #if(RBA_FLS_HSM_ACTIVE != FALSE)
    uint32 xSAHBASE_temp;                                   /* Temorary variable to safe the current Single-Access base register of the HSM */

    /* Because direct accesses to the Host are only possible via Cache -> Flush the cache before comparing */
    if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 != RBA_FLSIFX_DFLASH0_HSM)
    {
        /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set to flush the cache */
        RBA_HSMJSRV_CACHESYNC();
    }
    #endif

    /* Calculate alignment situation of start addresses */
    /* TriCore: 4 Byte Alignment for 32 bit data: flash read performance */
    /* TriCore: 2 Byte Alignment for 32 bit data: ram copy  */
    if(numBytes_uo >= 4)
    {
        /* --> 32 bit copy process at least possible for one time */

        /* Calculate number of bytes until a 32 Bit aligned flash address is reached */
        xNumBytes8BitPre_u32 = ((adrFlash_u32 + 3) & (uint32)(~0x03)) - adrFlash_u32;

        /* Start the 8 bit pre copy process (direct copy routine without rba_BswSrv for faster access) */
        for(ctLoop_u32 = 0; ctLoop_u32 < xNumBytes8BitPre_u32; ctLoop_u32++)
        {
            if(*adDest_pu8 != *adFlash_pu8)
            {
                /* Report in case of errors */
                stReturn_en = FLS_RB_ST_ERROR_E;

                return(stReturn_en);
            }
            adDest_pu8++;
            adFlash_pu8++;
        }

        /* Check if RAM address fulfills the 16 bit alignment rule after the "8BitPre" copy */
        if(((adrDest_u32 + xNumBytes8BitPre_u32) & 0x01) == 0)
        {
            /* Alignment is ensured by the previous 8 bit copy and the check above */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
            uint32* adFlash_pu32 = (uint32*)(uint32)adFlash_pu8;
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
            uint32* adDest_pu32  = (uint32*)(uint32)adDest_pu8;

            /* Calculate length of 32bit copy */
            xNumBytes32Bit_u32 = (numBytes_uo - xNumBytes8BitPre_u32) & (uint32)(~0x03);

            /* Start the 32 bit copy process (direct copy routine without rba_BswSrv for faster access) */
            for(ctLoop_u32 = 0; ctLoop_u32 < (xNumBytes32Bit_u32 / 4); ctLoop_u32++)
            {
                if(*adDest_pu32 != *adFlash_pu32)
                {
                    /* Report in case of errors */
                    stReturn_en = FLS_RB_ST_ERROR_E;

                    return(stReturn_en);
                }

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
        if(*adDest_pu8 != *adFlash_pu8)
        {
            /* Report in case of errors */
            stReturn_en = FLS_RB_ST_ERROR_E;

            return(stReturn_en);
        }

        adDest_pu8++;
        adFlash_pu8++;
    }


    #if(RBA_FLS_HSM_ACTIVE == FALSE)
    if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0)
    #else
    if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
    #endif
    {
        /* Report the number of bytes compared */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo = numBytes_uo;
    }
    /* Check for possible uncorrectable errors only in PFlash */
    /* The function shall return with an error if an uncorrectable error has occurred */
    /* This test is not performed for DFlash since the complete order is not valid if only one uncorrectable error occurs. */
    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
    else
    {
        if(rba_Reg_GetBit(FLASH0, FSR, RBA_FLSIFX_FSR_UNCORPFBERR) != FALSE)
        {
            /* PFlash error detected, set return type */
            /* All-0/All-1 within the PFlash (data + ECC) will result in an uncorrectable bit error */
            stReturn_en = FLS_RB_ST_ERROR_E;
        }
        else
        {
            /* If no error indicate the number of bytes compared */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo = numBytes_uo;
        }
    }
    /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
    #endif


    /* Clear the error flags in general as not to influence the next order */
    /* But only in case no Operation Error is occurred */
    #if(RBA_FLS_HSM_ACTIVE == FALSE)
    if(rba_Reg_GetBit(FLASH0, FSR, FSR_OPER) == FALSE)
    {
        /* Write command: clear status */
        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(RBA_FLSIFX_DF0_BASE_ADR + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;
    }
    #else
    /* Differ between P/D Flash */
    if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
    {
        if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_OPER) == FALSE)
        {
            /* Write command: clear status */
            /* -> Clear HSMFSR.PROG and HSMFSR.ERASE and the error flags of HSMFSR */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(RBA_FLSIFX_DF1_BASE_ADR + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;
        }
    }
    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
    else
    {
        if(rba_Reg_GetBit(FLASH0, FSR, FSR_OPER) == FALSE)
        {
            /* Safe the current Single-Access base register */
            /* MISRA RULE 11.3 VIOLATION: SFR value needs to be backuped */
            xSAHBASE_temp = RBA_REGHSM_BRIDGE->SAHBASE;

            /* Write command: clear status */
            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHBASE = RBA_FLSIFX_DF0_BASE_ADR;
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;

            /* Restore the current Single-Access base register */
            /* MISRA RULE 11.3 VIOLATION: SFR value needs to be restored */
            RBA_REGHSM_BRIDGE->SAHBASE = xSAHBASE_temp;
        }
    }
    /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
    #endif
    /* #if(RBA_FLS_HSM_ACTIVE == FALSE) */
    #endif


    /* Suspend Api is not supported for HSM */
    #if(RBA_FLS_HSM_ACTIVE == FALSE)
    /* Up to now the complete order is finished and not aborted */
    #if(FLS_RB_SUSPEND_API != FALSE)
    /* Check for an active suspend request although the current order might be finished */
    /* already -> indicate end of job to the user */
    if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_REQUESTED_E)
    {
        /* Set suspended indicator */
        Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_DONE_E;
    }

    /* Check for an active resume request */
    if(Fls_Rb_stSuspend_en == FLS_RB_ST_RESUME_REQUESTED_E)
    {
        Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_IDLE_E;
    }
    /* FLS_RB_SUSPEND_API */
    #endif
    /* RBA_FLS_HSM_ACTIVE == FALSE */
    #endif


    return (stReturn_en);
}
/* FLS_COMPARE_API */
#endif

/* RBA_FLSIFX_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
