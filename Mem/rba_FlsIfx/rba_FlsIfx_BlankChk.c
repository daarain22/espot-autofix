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
 * $Name______:rba_FlsIfx_BlankChk$
 * $Variant___:AR40.4.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           LLD for IFX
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
#include "rba_FlsIfx_Prv.h"
#include "rba_Reg.h"
#include RBA_REG_FLASH_H

#if (FLS_RB_BLANK_CHECK_API != FALSE)
/*
 *********************************************************************
 * Global Variables
 *********************************************************************
 */


/**
 *********************************************************************
 *  rba_FlsIfx_BlankChk() Blank check function for IFX Flash.
 *
 * Checks for the programmed pattern in a blank sector and
 * returns with success when the sector is filled with the default
 * erase pattern of 0x00. If a value not equal to the erase
 * pattern is seen, blank check will fail.
 *
 * \param    numBytes_uo         : Number of bytes to be compared
 * \return   Status of Blank check
 * \retval   FLS_RB_ST_OK_E      : Blankcheck successful
 * \retval   FLS_RB_ST_ERROR_E   : Blankcheck failed
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten rba_FlsIfx_BlankChk(Fls_LengthType numBytes_uo)
{
    uint32* adFlash_pu32;
	uint32  ctLoop_u32;
	Fls_Rb_stReturn_ten stReturn_en = FLS_RB_ST_OK_E;                               /* Return value */

	/* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
    uint8* adFlash_pu8 = (uint8*)Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;   /* Temporary source address */
    uint32 adDest_u32  = RBA_FLSIFX_ERASED_VALUE;                                   /* Erase pattern of IFX flash */

    uint32 xNumBytes8BitPre_u32  = 0;                   /* Amount of misaligned bytes to reach the 1st 32 bit alignment */
    uint32 xNumBytes32Bit_u32    = 0;                   /* Amount of 32 bit aligned bytes */
    uint32 xNumBytes8BitPost_u32 = 0;                   /* Amount of misaligned bytes at the end */

    /* MISRA RULE 11.3 VIOLATION: Cast necessary for byte wise access */
    uint32 adrFlash_u32 = (uint32)adFlash_pu8;          /* Target address */


    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
    /* A blank check operation for the PFlash is not possible because an erased area will cause ECC errors while reading. */
    if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) ||
       (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1))
    {
        stReturn_en = FLS_RB_ST_ERROR_E;

        return(stReturn_en);
    }
    /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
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
            if((uint8)adDest_u32 != *adFlash_pu8)
            {
                /* Report in case of errors */
                stReturn_en = FLS_RB_ST_ERROR_E;

                return(stReturn_en);
            }
            adFlash_pu8++;
        }

        /* Alignment is ensured by the previous 8 bit copy and the check above */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for word aligned access */
        adFlash_pu32 = (uint32*)(uint32)adFlash_pu8;

        /* Calculate length of 32bit copy */
        xNumBytes32Bit_u32 = (numBytes_uo - xNumBytes8BitPre_u32) & (uint32)(~0x03);

        /* Start the 32 bit copy process (direct copy routine without rba_BswSrv for faster access) */
        for(ctLoop_u32 = 0; ctLoop_u32 < (xNumBytes32Bit_u32 / 4); ctLoop_u32++)
        {
            if(adDest_u32 != *adFlash_pu32)
            {
                /* Report in case of errors */
                stReturn_en = FLS_RB_ST_ERROR_E;

                return(stReturn_en);
            }
            adFlash_pu32++;
        }

        /* Cast back for the following 8 bit copy process */
        /* MISRA RULE 11.4 VIOLATION: Cast necessary for byte wise access */
        adFlash_pu8 = (uint8*)adFlash_pu32;
    }

    /* Calculate number of remaining bytes */
    xNumBytes8BitPost_u32 = (numBytes_uo - xNumBytes8BitPre_u32) - xNumBytes32Bit_u32;

    /* Start the 8 bit post copy process (direct copy routine without rba_BswSrv for faster access) */
    for(ctLoop_u32 = 0; ctLoop_u32 < xNumBytes8BitPost_u32; ctLoop_u32++)
    {
        if((uint8)adDest_u32 != *adFlash_pu8)
        {
            /* Report in case of errors */
            stReturn_en = FLS_RB_ST_ERROR_E;

            return(stReturn_en);
        }
        adFlash_pu8++;
    }


    /* Report the number of bytes checked */
    Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo = numBytes_uo;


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
    if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_OPER) == FALSE)
    {
        /* Write command: clear status */
        /* -> Clear HSMFSR.PROG and HSMFSR.ERASE and the error flags of HSMFSR */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(RBA_FLSIFX_DF1_BASE_ADR + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;
    }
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
/*	FLS_RB_BLANK_CHECK_API	*/
#endif

/* RBA_FLSIFX_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
