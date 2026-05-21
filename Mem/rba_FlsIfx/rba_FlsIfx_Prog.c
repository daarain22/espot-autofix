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
 * $Name______:rba_FlsIfx_Prog$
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
#include "SchM_Fls.h"
#include "rba_FlsIfx_Prv.h"
#include "Mcu.h"
#include "Mcu_Fls.h"
#include "rba_BswSrv.h"


/*
 *********************************************************************
 * Global Variables
 *********************************************************************
 */


/**
 *********************************************************************
 *  rba_FlsIfx_Prog() Programming function for IFX Flash.
 *
 * Programs a buffer in the requested address area in the IFX flash.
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
#if(RBA_FLS_HSM_ACTIVE == FALSE)
Fls_Rb_stLldCurrDoneRet_tst rba_FlsIfx_Prog(void)
{
    static Fls_Rb_stLldCurrDoneRet_tst stLLDRet_st;             /* Return type */
    uint32 Cnt_u32;                                             /* 8 Byte loop counter */
    uint32 dValue0_u32;                                         /* First 32 bit programming value */
    uint32 dValue1_u32;                                         /* Second 32 bit programming value */
    uint32 ctPage_u32;                                          /* Page counter for programming */
    static Fls_LengthType NumBytesTemp_uo;                      /* Number of bytes to program */
    boolean IfxBurstMode_b     = FALSE;                         /* Burst mode activity */
	uint16 xPollStatus_u16     = RBA_FLSIFX_POLL_BUSY;          /* Return type */
    uint32 xRba_FlsIfx_BaseAdr = RBA_FLSIFX_DF0_BASE_ADR;       /* Sect base addr for command sequences */


    /* If a Flash Operation Error occurs a general error during the firmware execution happened. */
    /* A Clear Status Command would only clear the OPER Flag but don't solve the problem. */
    /* This bit is not cleared with application reset, but with power-on reset. Therefore the driver always returns with an error. */
    if(rba_Reg_GetBit(FLASH0, FSR, FSR_OPER) != FALSE)
    {
        stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
        return stLLDRet_st;
    }
    else
    {
        stLLDRet_st.stRet_en     = FLS_RB_ST_PROGRAMMING_E;     /* Status value */
        stLLDRet_st.DoneBytes_uo = 0;                           /* Amount of currently programmed bytes */
    }


    /* Check whether polling mode is already active or not */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b == FALSE)
    {
        /* Write clear status command to Host base address */
        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

        /* Differ between P/D Flash */
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0)
        {
            /* Check for an already active pagemode of the flash */
            if(rba_Reg_GetBit(FLASH0, FSR, FSR_DFPAGE) == FALSE)
            {
                /* Write command: enter page mode for DFlash */
                /* -> Select DFlash assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_PAGEMODE_DFLASH_CMD;
            }

            /* Check for the maximum amount of bytes to be programmed at once */
            if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= RBA_FLS_DFLASH_WR_BURST_MAX) &&
               ((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo & RBA_FLSIFX_BURSTDFPAGE_ALGNMNT) == 0))
            {
                /* Burst mode will be used */
                NumBytesTemp_uo = RBA_FLS_DFLASH_WR_BURST_MAX;

                /* Indicate burst mode */
                IfxBurstMode_b = TRUE;
            }
            else
            {
                /* Single page write mode will be used */
                NumBytesTemp_uo = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32;
            }
        }
        #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
        else
        {
            /* PFlash access is wanted by the user */
            /* Check for an already active pagemode of the flash */
            if(rba_Reg_GetBit(FLASH0, FSR, FSR_PFPAGE) == FALSE)
            {
                /* Disable interrupts */
                SchM_Enter_Fls();

                /* Application hint: As per errata from IFX, disable endinit and safety endinit       */
                /* protection before writing command sequences to PFlash for Dev3 A silicon only      */
                /* Disabling of the interrupts through out the complete sequence of writes happening  */
                /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary       */

                /* reset ENDINIT protection for normal Watchdog */
                rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_NORMAL_WDT);

                /* reset ENDINIT protection for safety Watchdog */
                rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_SAFETY_WDT);

                /* Write command: enter page mode PFlash */
                /* -> Select PFlash assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_PAGEMODE_PFLASH_CMD;

                /* set ENDINIT protection for safety Watchdog */
                rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_SAFETY_WDT);

                /* set ENDINIT protection for normal Watchdog */
                rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_NORMAL_WDT);

                /* Enable interrupts */
                SchM_Exit_Fls();
            }

            /* Check for the maximum amount of bytes to be programmed at once */
            if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= RBA_FLS_PFLASH_WR_BURST_MAX) &&
               ((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo & RBA_FLSIFX_BURSTPFPAGE_ALGNMNT) == 0))
            {
                /* Burst mode will be used */
                NumBytesTemp_uo = RBA_FLS_PFLASH_WR_BURST_MAX;

                /* Indicate burst mode */
                IfxBurstMode_b = TRUE;
            }
            else
            {
                /* Single page write mode will be used */
                NumBytesTemp_uo = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32;
            }
        }
        /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
        #endif


        /* ctPage_u32 = Page Size / 8 Byte * number of pages */
        ctPage_u32 = NumBytesTemp_uo / 8ul;

        /* Synchronize data access so that CPU finishes last order (only for Host activities) */
        RBA_BSWSRV_IFX_DSYNC();


        /* Build 2 x 32 Bit values == 4 Byte + 4 Byte == 8 byte for programming */
        for (Cnt_u32 = 0ul; Cnt_u32 < ctPage_u32; Cnt_u32++)
        {
            dValue0_u32 =  (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + (Cnt_u32*8ul)));
            dValue0_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 1u + (Cnt_u32*8ul))) << 8;
            dValue0_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 2u + (Cnt_u32*8ul))) << 16;
            dValue0_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 3u + (Cnt_u32*8ul))) << 24;
            dValue1_u32 =  (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 4u + (Cnt_u32*8ul)));
            dValue1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 5u + (Cnt_u32*8ul))) << 8;
            dValue1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 6u + (Cnt_u32*8ul))) << 16;
            dValue1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 7u + (Cnt_u32*8ul))) << 24;

            /* Write command: load page */
            /* -> Load first 32 Bit user data into the 256 Byte (2048 Bit) page assembly buffer */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_LOADPAGE_ADR0) = dValue0_u32;


            /* Write command: load page */
            /* -> Load second 32 Bit user data into the 256 Byte (2048 Bit) page assembly buffer */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_LOADPAGE_ADR1) = dValue1_u32;
        }


        #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
		/* Differ between P/D Flash */
		if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 ==	RBA_FLSIFX_PFLASH0) ||
		   (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 ==	RBA_FLSIFX_PFLASH1))
		{

		    /* Disable interrupts */
            SchM_Enter_Fls();

            /* Application hint: As per errata from IFX, disable endinit and safety endinit       */
            /* protection before writing command sequences to PFlash for Dev3 A silicon only      */
            /* Disabling of the interrupts through out the complete sequence of writes happening  */
            /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary       */

            /* reset ENDINIT protection for normal Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_NORMAL_WDT);

            /* reset ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_SAFETY_WDT);
		}
        /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
        #endif


        /* Write command: send target address */
		/* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
		*(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET1_ADR) = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

        /* Write command: send first command */
		/* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
		*(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET2_ADR) = RBA_FLSIFX_HEAD0_CMD;

        /* Write command: send second command */
		/* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
		*(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_HEAD1_CMD;

        /* Check whether write burst is possible or not */
        if(IfxBurstMode_b != FALSE)
        {
            /* Write command: send third command (Write Burst)*/
            /* -> Start programming */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_WR_PAGE_BURST_CMD;
        }
        else
        {
            /* Write command: send third command (Write Page)*/
            /* -> Start programming */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_WR_PAGE_CMD;
        }


        #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
		/* Differ between P/D Flash */
		if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 ==	RBA_FLSIFX_PFLASH0) ||
		   (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 ==	RBA_FLSIFX_PFLASH1))
		{
            /* set ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_SAFETY_WDT);

            /* set ENDINIT protection for normal Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_NORMAL_WDT);

			/* Enable interrupts */
            SchM_Exit_Fls();
		}
        /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
        #endif


		/* Synchronize data access so that CPU finishes last order (only for Host activities) */
        RBA_BSWSRV_IFX_DSYNC();

        /* Increment the number of programmed pages */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo += NumBytesTemp_uo;

        /* Check for sequence or protection errors (bank independent) */
		if((rba_Reg_GetBit(FLASH0, FSR, FSR_SQER)  != FALSE) ||
		   (rba_Reg_GetBit(FLASH0, FSR, FSR_PROER) != FALSE))
        {
            /* Sequence or protection error occured, set error state */
            xPollStatus_u16 = RBA_FLSIFX_POLL_ERROR;
        }

		/* Activate polling mode in case no errors occured */
        if(xPollStatus_u16 != RBA_FLSIFX_POLL_ERROR)
        {
            /* Activate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = TRUE;
        }
    }


    /* Poll Flash status in case no errors occured */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b != FALSE)
    {
        /* Get status of flash */
        xPollStatus_u16 = rba_FlsIfx_Poll();
    }


    /* Check whether programming has finished or not */
    switch(xPollStatus_u16)
    {
        /* Programming has finished */
        case RBA_FLSIFX_POLL_READY:
        {
            /* Set the return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;

            /* Report number of programmed bytes to the upper layer */
            stLLDRet_st.DoneBytes_uo = NumBytesTemp_uo;

            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0)
            {
                /* Compare the previous backuped data with the actual data within the word-line */
                for (Cnt_u32 = 0; Cnt_u32 < (Fls_Rb_ValidBytes_u32 / 4); Cnt_u32++)
                {
                    /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash access */
                    if (*(uint32*)(Fls_Rb_WordLineAddress_u32 + (Cnt_u32 * 4)) != Fls_Rb_RobustProgBuffer_u32[Cnt_u32])
                    {
                        Fls_Rb_WordLineError_b = TRUE;
                        break;
                    }
                }
            }

			/* Evaluate the quality of the programmed bits */
			if((rba_Reg_GetBit(FLASH0, FSR, FSR_PVER) != FALSE) || (Fls_Rb_WordLineError_b != FALSE))
            {
                /* A program verify error has been detected */
                stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
            }

            /* Write command: clear status */
            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
			/* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
			*(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;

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
        }
        break;

        /* Programming active */
        case RBA_FLSIFX_POLL_BUSY:
        {
            /* Wait until programming finishes */
            /* Do not suspend single page or burst write */
        }
        break;

        /* Programming error */
        case RBA_FLSIFX_POLL_ERROR:
        default:
        {
            /* Write command: clear status */
            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;

            /* Set return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;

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
        }
        break;
    }

    return stLLDRet_st;
}

#else

Fls_Rb_stLldCurrDoneRet_tst rba_FlsIfx_Prog(void)
{
    static Fls_Rb_stLldCurrDoneRet_tst stLLDRet_st;                 /* Return type */
    uint32 Cnt_u32;                                                 /* 8 Byte loop counter */
    uint32 dValue0_u32;                                             /* First 32 bit programming value */
    uint32 dValue1_u32;                                             /* Second 32 bit programming value */
    uint32 ctPage_u32;                                              /* Page counter for programming */
    static Fls_LengthType NumBytesTemp_uo;                          /* Number of bytes to program */
    boolean IfxBurstMode_b     = FALSE;                             /* Burst mode activity */
    uint16 xPollStatus_u16     = RBA_FLSIFX_POLL_BUSY;              /* Return type */
    uint32 xRba_FlsIfx_BaseAdr = RBA_FLSIFX_DF1_BASE_ADR;           /* Sect base addr for command sequences */
    /* MISRA RULE 11.3 VIOLATION: SFR value needs to be backuped */
    uint32 xSAHBASE_temp       = RBA_REGHSM_BRIDGE->SAHBASE;        /* Safe the current Single-Access base register */


    /* If a Flash Operation Error occurs a general error during the firmware execution happened. */
    /* A Clear Status Command would only clear the OPER Flag but don't solve the problem. */
    /* This bit is not cleared with application reset, but with power-on reset. Therefore the driver always returns with an error. */
    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
    if((rba_Reg_GetBit(FLASH0, FSR,    FSR_OPER)    != FALSE) ||    /* This bit is not set by program/erase operations initiated by the HSM interface. */
       (rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_OPER) != FALSE))
    #else
    if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_OPER) != FALSE)
    #endif
    {
        stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
        return stLLDRet_st;
    }
    else
    {
        stLLDRet_st.stRet_en     = FLS_RB_ST_PROGRAMMING_E;         /* Status value */
        stLLDRet_st.DoneBytes_uo = 0;                               /* Amount of currently programmed bytes */
    }


    /* Check whether polling mode is already active or not */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b == FALSE)
    {
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
        {
            /* Write clear status command to HSM base address */
            /* -> Clear HSMFSR.PROG and HSMFSR.ERASE and the error flags of HSMFSR */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

            if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_DFPAGE) == FALSE)
            {
                /* Write command: enter page mode for DFlash */
                /* -> Select DFlash assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_PAGEMODE_DFLASH_CMD;
            }

            /* Check for the maximum amount of bytes to be programmed at once */
            if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= RBA_FLS_DFLASH_WR_BURST_MAX) &&
               ((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo & RBA_FLSIFX_BURSTDFPAGE_ALGNMNT) == 0))
            {
                /* Burst mode will be used */
                NumBytesTemp_uo = RBA_FLS_DFLASH_WR_BURST_MAX;

                /* Indicate burst mode */
                IfxBurstMode_b = TRUE;
            }
            else
            {
                /* Single page write mode will be used */
                NumBytesTemp_uo = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32;
            }
        }
        #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
        else
        {
            /* Set DF0 as base address for writing command sequences to Host command interface */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHBASE = RBA_FLSIFX_DF0_BASE_ADR;

            /* Write command: clear status */
            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;

            /* Check for an already active pagemode of the HSMflash */
            if(rba_Reg_GetBit(FLASH0, FSR, FSR_PFPAGE) == FALSE)
            {
                /* Disable interrupts */
                SchM_Enter_Fls();

                /* Application hint: As per errata from IFX, disable endinit and safety endinit       */
                /* protection before writing command sequences to PFlash for Dev3 A silicon only      */
                /* Disabling of the interrupts through out the complete sequence of writes happening  */
                /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary       */

                /* reset ENDINIT protection for safety Watchdog */
                rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_SAFETY_WDT);

                /* Write command: enter page mode PFlash */
                /* -> Select PFlash assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_PAGEMODE_PFLASH_CMD;

                /* set ENDINIT protection for safety Watchdog */
                rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_SAFETY_WDT);

                /* Enable interrupts */
                SchM_Exit_Fls();
            }

            /* Check for the maximum amount of bytes to be programmed at once */
            if((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo >= RBA_FLS_PFLASH_WR_BURST_MAX) &&
               ((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo & RBA_FLSIFX_BURSTPFPAGE_ALGNMNT) == 0))
            {
                /* Burst mode will be used */
                NumBytesTemp_uo = RBA_FLS_PFLASH_WR_BURST_MAX;

                /* Indicate burst mode */
                IfxBurstMode_b = TRUE;
            }
            else
            {
                /* Single page write mode will be used */
                NumBytesTemp_uo = Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_SectorDescriptor_pcst->Fls_PageSize_u32;
            }
        }
        /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
        #endif


        /* ctPage_u32 = Page Size / 8 Byte * number of pages */
        ctPage_u32 = NumBytesTemp_uo / 8ul;


        /* Build 2 x 32 Bit values == 4 Byte + 4 Byte == 8 byte for programming */
        for (Cnt_u32 = 0ul; Cnt_u32 < ctPage_u32; Cnt_u32++)
        {
            dValue0_u32 =  (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + (Cnt_u32*8ul)));
            dValue0_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 1u + (Cnt_u32*8ul))) << 8;
            dValue0_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 2u + (Cnt_u32*8ul))) << 16;
            dValue0_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 3u + (Cnt_u32*8ul))) << 24;
            dValue1_u32 =  (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 4u + (Cnt_u32*8ul)));
            dValue1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 5u + (Cnt_u32*8ul))) << 8;
            dValue1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 6u + (Cnt_u32*8ul))) << 16;
            dValue1_u32 += (uint32)(*(const uint8*)(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].Buffer_un.Write_pcu8
                                + 7u + (Cnt_u32*8ul))) << 24;

            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
            {
                /* Write command: load page */
                /* -> Load first 32 Bit user data into the 256 Byte (2048 Bit) page assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_LOADPAGE_ADR0) = dValue0_u32;


                /* Write command: load page */
                /* -> Load second 32 Bit user data into the 256 Byte (2048 Bit) page assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_LOADPAGE_ADR1) = dValue1_u32;
            }
            #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
            else
            {
                /* Write command: load page */
                /* -> Load first 32 Bit user data into the 256 Byte (2048 Bit) page assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_LOADPAGE_ADR0 / 4] = dValue0_u32;

                /* Write command: load page */
                /* -> Load second 32 Bit user data into the 256 Byte (2048 Bit) page assembly buffer */
                /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_LOADPAGE_ADR1 / 4] = dValue1_u32;
            }
            /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
            #endif
        }


        if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
        {
            /* Write command: send target address */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET1_ADR) = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

            /* Write command: send first command */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET2_ADR) = RBA_FLSIFX_HEAD0_CMD;

            /* Write command: send second command */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_HEAD1_CMD;

            /* Check whether write burst is possible or not */
            if(IfxBurstMode_b != FALSE)
            {
                /* Write command: send third command (Write Burst)*/
                /* -> Start programming */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_WR_PAGE_BURST_CMD;
            }
            else
            {
                /* Write command: send third command (Write Page)*/
                /* -> Start programming */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_WR_PAGE_CMD;
            }


            /* Increment the number of programmed pages */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo += NumBytesTemp_uo;


            /* Check for sequence errors */
            if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_SQER) != FALSE)
            {
                /* Sequence or protection error occured, set error state */
                xPollStatus_u16 = RBA_FLSIFX_POLL_ERROR;
            }
        }
        #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
        else
        {
            /* Disable interrupts */
            SchM_Enter_Fls();


            /* Application hint: As per errata from IFX, disable endinit and safety endinit       */
            /* protection before writing command sequences to PFlash for Dev3 A silicon only      */
            /* Disabling of the interrupts through out the complete sequence of writes happening  */
            /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary       */

            /* reset ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_SAFETY_WDT);


            /* Write command: send target address */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET1_ADR / 4] = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

            /* Write command: send first command */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET2_ADR / 4] = RBA_FLSIFX_HEAD0_CMD;

            /* Write command: send second command */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET3_ADR / 4] = RBA_FLSIFX_HEAD1_CMD;


            /* Check whether write burst is possible or not */
            if(IfxBurstMode_b != FALSE)
            {
                /* Write command: send third command (Write Burst)*/
                /* -> Start programming */
                /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET3_ADR / 4] = RBA_FLSIFX_WR_PAGE_BURST_CMD;
            }
            else
            {
                /* Write command: send third command (Write Page)*/
                /* -> Start programming */
                /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET3_ADR / 4] = RBA_FLSIFX_WR_PAGE_CMD;
            }

            /* set ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_SAFETY_WDT);


            /* Enable interrupts */
            SchM_Exit_Fls();


            /* Increment the number of programmed pages */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytesDone_uo += NumBytesTemp_uo;


            if((rba_Reg_GetBit(FLASH0, FSR, FSR_SQER)  != FALSE) ||
               (rba_Reg_GetBit(FLASH0, FSR, FSR_PROER) != FALSE))
            {
                /* Sequence or protection error occured, set error state */
                xPollStatus_u16 = RBA_FLSIFX_POLL_ERROR;
            }
        }
        /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
        #endif

        /* Activate polling mode in case no errors occured */
        if(xPollStatus_u16 != RBA_FLSIFX_POLL_ERROR)
        {
            /* Activate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = TRUE;
        }
    }


    /* Poll Flash status in case no errors occured */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b != FALSE)
    {
        /* Get status of flash */
        xPollStatus_u16 = rba_FlsIfx_Poll();
    }


    /* Check whether programming has finished or not */
    switch(xPollStatus_u16)
    {
        /* Programming has finished */
        case RBA_FLSIFX_POLL_READY:
        {
            /* Set the return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;

            /* Report number of programmed bytes to the upper layer */
            stLLDRet_st.DoneBytes_uo = NumBytesTemp_uo;

            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
            {
                /* Compare the previous backuped data with the actual data within the word-line */
                for (Cnt_u32 = 0; Cnt_u32 < (Fls_Rb_ValidBytes_u32 / 4); Cnt_u32++)
                {
                    /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash access */
                    if (*(uint32*)(Fls_Rb_WordLineAddress_u32 + (Cnt_u32 * 4)) != Fls_Rb_RobustProgBuffer_u32[Cnt_u32])
                    {
                        Fls_Rb_WordLineError_b = TRUE;
                        break;
                    }
                }

                /* Evaluate the quality of the programmed bits in DFlash */
                if((rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_PVER) != FALSE) || (Fls_Rb_WordLineError_b != FALSE))
                {
                    /* A program verify error has been detected */
                    stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                }

                /* Write command: clear status */
                /* -> Clear HSMFSR.PROG and HSMFSR.ERASE and the error flags of HSMFSR */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;
            }
            #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
            else
            {
                /* Evaluate the quality of the programmed bits in PFlash */
                if(rba_Reg_GetBit(FLASH0, FSR, FSR_PVER) != FALSE)
                {
                    /* A program verify error has been detected */
                    stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                }

                /* Write command: clear status */
                /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                RBA_REGHSM_BRIDGE->SAHBASE = RBA_FLSIFX_DF0_BASE_ADR;
                RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;
            }
            /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
            #endif

            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;
        }
        break;

        /* Programming active */
        case RBA_FLSIFX_POLL_BUSY:
        {
            /* Wait until programming finishes */
            /* Do not suspend single page or burst write */
        }
        break;

        /* Programming error */
        case RBA_FLSIFX_POLL_ERROR:
        default:
        {
            /* Differ between P/D Flash */
            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
            {
                /* Write command: clear status */
                /* -> Clear HSMFSR.PROG and HSMFSR.ERASE and the error flags of HSMFSR */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;
            }
            #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
            else
            {
                /* Write command: clear status */
                /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                RBA_REGHSM_BRIDGE->SAHBASE = RBA_FLSIFX_DF0_BASE_ADR;
                RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;
            }
            /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
            #endif

            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;

            /* Set return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
        }
        break;
    }

    /* Write back the safed Single-Access base register */
    /* MISRA RULE 11.3 VIOLATION: SFR value needs to be restored */
    RBA_REGHSM_BRIDGE->SAHBASE = xSAHBASE_temp;

    return stLLDRet_st;
}
/* RBA_FLS_HSM_ACTIVE */
#endif

/* RBA_FLSIFX_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
