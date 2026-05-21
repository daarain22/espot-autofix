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
 * $Name______:rba_FlsJdp_Prog$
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
#include "Mcu.h"

/**
 *********************************************************************
 *  rba_FlsJdp_Prog() Programming function for JDP Flash.
 *
 * Programs a buffer in the requested address area in the JDP flash.
 * A maximum of 8 pages (256 bytes) for PFlash and 4 pages (32 bytes)
 * for DFlash is programmed with one function call using the regular
 * "Write Page" mode or "Write Burst" mode if possible.
 *
 * \param    none
 * \return   Status of programming
 * \retval   FLS_RB_ST_OK_E             : Programming successful
 * \retval   FLS_RB_ST_PROGRAMMING_E    : LLD is still programming
 * \retval   FLS_RB_ST_ERROR_E          : Error occurred
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stLldCurrDoneRet_tst rba_FlsJdp_Prog(void)
{
    static Fls_Rb_stLldCurrDoneRet_tst stLLDRet_st;             /* Return type */
    static Fls_Rb_LogSectInfoRet_tst LogicalSecInfo_st;         /* Logical sector info structure */
    uint16 xPollStatus_u16    = RBA_FLSJDP_POLL_BUSY;           /* Order poll return type */
    static Fls_LengthType NumBytesTemp_uo;                      /* Number of bytes to program */
    uint32 adProg_u32;                                          /* Temp variable for user program addr */
    uint32 xBuf1_u32;                                           /* Buffer variable to store first 4 byte in interlock write */
    uint32 xBuf2_u32;                                           /* Buffer variable to store next 4 byte in interlock write */
    uint32 ctPage_u32         = 0;                              /* Counter variable to calculate number of pages */
    uint8 Cnt_u8              = 0;                              /* 8 Byte loop counter */
    uint8 CntNextAdrOffset_u8 = 0;                              /* Address offset for next interlock address */

    LogicalSecInfo_st.NumSectorTmp_uo = 0xFF;
    stLLDRet_st.stRet_en = FLS_RB_ST_PROGRAMMING_E;             /* Status value */
    stLLDRet_st.DoneBytes_uo = 0;                               /* Amount of currently programmed bytes */

    /* Store the start address into local variable */
    adProg_u32 = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

    /* Check whether polling mode is already active or not */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b == FALSE)
    {
        /* Check for the user programming address to be 64 bit aligned *
         * Since ECC is handled on 64-bit boundary, hence the min amt  *
         * of data to be programed must be atleast 64 bits or multiple */
        if((adProg_u32 & 0x07) != 0)
        {
            /* Report error incase of illegal user passed address */
            xPollStatus_u16 = RBA_FLSJDP_POLL_ERROR;
        }
        else
        {
            /* Reset all relevant Flash register */
            rba_FlsJdp_RegisterReset();


            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            /* Only the HSM sectors and the UTest will be accessed via the Alternate Program and Erase Interface */
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST))
            {
                /* Check for the maximum amount of bytes to be programmed at once */
                /* Switch to page mode if more than 32 Byte shall be programmed on a page boundary (256 bit = 32 Byte) */
                if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= RBA_FLS_DFLASH_WR_PAGEMODE_MAX) &&
                   ((adProg_u32 & RBA_FLSJDP_PAGE_ALGNMNT) == 0))
                {
                    /* The Alternate Program Interface only allows page programming. */
                    /* -> It supports programming of data sizes from one double word (64 bits) */
                    /*    to four double words within a single page (256 bits). */

                    /* Page mode will be used */
                    NumBytesTemp_uo = RBA_FLS_DFLASH_WR_PAGEMODE_MAX;
                }
                else
                {
                    /* Double word write will be used */
                    NumBytesTemp_uo = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32;
                }
            }
            /* The 256KB sized blocks are not accessible through the Alternate Program and Erase Interface. *
             * Due to this restriction the access to the complete PFlash is done via the normal interface.  */
            else
            #endif
            {
                /* Check for the maximum amount of bytes to be programmed at once */
                /* Switch to quad page program if more than 128 Byte shall be programmed on a quad-page boundary (1024 bit = 128 Byte) */
                if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= RBA_FLS_DFLASH_WR_BURST_MAX) &&
                   ((adProg_u32 & RBA_FLSJDP_QPAGE_ALGNMNT) == 0))
                {
                    /* Burst mode will be used */
                    NumBytesTemp_uo = RBA_FLS_DFLASH_WR_BURST_MAX;
                }
                /* Check for the maximum amount of bytes to be programmed at once */
                /* Switch to page mode if more than 32 Byte shall be programmed on a page boundary (256 bit = 32 Byte) */
                else if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= RBA_FLS_DFLASH_WR_PAGEMODE_MAX) &&
                        ((adProg_u32 & RBA_FLSJDP_PAGE_ALGNMNT) == 0))
                {
                    /* Page mode will be used */
                    NumBytesTemp_uo = RBA_FLS_DFLASH_WR_PAGEMODE_MAX;
                }
                else
                {
                    /* Double word write will be used */
                    NumBytesTemp_uo = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32;
                }
            }


            /* Get the Sector Number */
            LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8,
                                                        adProg_u32,
                                                        FLS_RB_GET_LOG_SEC_NUM_INFO);

            /* Unlock the Sector to be Programmed */
            rba_FlsJdp_Lock_Sequence(LogicalSecInfo_st.NumSectorTmp_uo, RBA_FLSJDP_PERFORM_SECT_UNLOCK);


            /* Enable Program Request */
            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            /* Only the HSM sectors and the UTest will be accessed via the Alternate Program and Erase Interface */
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST))
            {
                rba_Reg_SetBit(FLASH, MCRA, MCRA_PGMA);
            }
            else
            #endif
            {
                rba_Reg_SetBit(FLASH, MCR, MCR_PGM);
            }


            /* Calculate the number of pages */
            ctPage_u32 = NumBytesTemp_uo / 8ul;

            /* Perform an Interlock write and also write the data to be programmed */
            for(Cnt_u8 = 0; Cnt_u8 < ctPage_u32; Cnt_u8++)
            {
                /* -> Load first 32 Bit user data into the buffer */
                xBuf1_u32 = (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + 3u+ (Cnt_u8*8ul)));

                xBuf1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + 2u + (Cnt_u8*8ul))) << 8;

                xBuf1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + 1u + (Cnt_u8*8ul))) << 16;

                xBuf1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + (Cnt_u8*8ul))) << 24;

                /* -> Load next 32 Bit user data into the buffer */
                xBuf2_u32 = (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + 7u + (Cnt_u8*8ul)));

                xBuf2_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + 6u + (Cnt_u8*8ul))) << 8;

                xBuf2_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + 5u + (Cnt_u8*8ul))) << 16;

                xBuf2_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                                    + 4u + (Cnt_u8*8ul))) << 24;

                /* Suspend operation is not possible anymore after this step, since the usage *
                 * of flash access is reserved by the user who has requested the write order  */
                /* Perform the first 4 byte interlock write at the user address */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(uint32*)(adProg_u32 + ((uint8)(CntNextAdrOffset_u8)*4ul))   = ((uint32)xBuf1_u32);

                /* Perform the next 4 byte interlock write at the user address */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(uint32*)(adProg_u32 + ((uint8)(CntNextAdrOffset_u8+1)*4ul)) = ((uint32)xBuf2_u32);

                /* Counter for calculating next address offset */
                CntNextAdrOffset_u8 = (uint8)(CntNextAdrOffset_u8 + 2);
            }


            /* Achieve synchronization between S/w and H/w access by now */
            RBA_BSWSRV_JDP_MSYNC();


            /* Start programming */
            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            /* Only the HSM sectors and the UTest will be accessed via the Alternate Program and Erase Interface */
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST))
            {
                rba_Reg_SetBit(FLASH, MCRA, MCRA_EHVA);
            }
            else
            #endif
            {
                rba_Reg_SetBit(FLASH, MCR, MCR_EHV);
            }


            /* Achieve synchronization between S/w and H/w access by now */
            RBA_BSWSRV_JDP_MSYNC();

            /* Increment the number of programmed pages */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo += NumBytesTemp_uo;

            /* Activate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = TRUE;
        }
    }


    /* Activate polling mode in case no errors occured */
    if(xPollStatus_u16 != RBA_FLSJDP_POLL_ERROR)
    {
        /* Get status of flash */
        xPollStatus_u16 = rba_FlsJdp_Poll(LogicalSecInfo_st.NumSectorTmp_uo);
    }


    /* Check whether programming has finished */
    switch(xPollStatus_u16)
    {
        /* Programming has finished */
        case RBA_FLSJDP_POLL_READY:
        {
            /* Report number of programmed bytes to the upper layer */
            stLLDRet_st.DoneBytes_uo = NumBytesTemp_uo;

            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;

            /* Set the return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;
        }
        break;

        /* Programming active */
        case RBA_FLSJDP_POLL_BUSY:
        {
            /* Wait while write in progress */
        }
        break;

        /* Programming error */
        case RBA_FLSJDP_POLL_ERROR:
        default:
        {
            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;

            /* Set return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
        }
        break;
    }

    /* Return status and programed bits */
    return stLLDRet_st;
}
/* RBA_FLSJDP_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
