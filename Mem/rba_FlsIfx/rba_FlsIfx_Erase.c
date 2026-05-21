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
 * $Name______:rba_FlsIfx_Erase$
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
#include RBA_REG_SCU_H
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
 * rba_FlsIfx_Erase() Erase function for IFX Flash.
 *
 * Erases one logical sector of the IFX flash.
 *
 * \param    none
 * \return   Status of erasing and amount of successfully erased bytes
 * \retval   FLS_RB_ST_OK_E         : Erasing successfully
 * \retval   FLS_RB_ST_ERASING_E    : Erasing in progress
 * \retval   FLS_RB_ST_ERROR_E      : Erasing error
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
#if(RBA_FLS_HSM_ACTIVE == FALSE)
Fls_Rb_stLldCurrDoneRet_tst rba_FlsIfx_Erase(void)
{
    Fls_Rb_LogSectInfoRet_tst LogicalSecInfo_st;                    /* Logical sector info structure */
    static uint8 xEraseRetries_u8;
    static uint16 xLastErasedSectorNum_u16;

    static Fls_Rb_stLldCurrDoneRet_tst stLLDRet_st;                 /* Return type */
    static uint32 xRba_FlsIfx_NumSector;                            /* Number of sectors to be selected for erase (static is necessary for the suspend case) */
    uint32 xRba_FlsIfx_BaseAdr      = RBA_FLSIFX_DF0_BASE_ADR; 		/* Sect Host base address for command sequences */
    uint16 xPollStatus_u16          = RBA_FLSIFX_POLL_BUSY;    		/* Polling status */

    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
    static uint32 xAlreadyErasedBytes_u32 = 0;                                      /* Number of bytes which are already erased in the current operation */
    uint32 xRba_FlsIfx_UcbAdr = RBA_FLSIFX_UCB_DFLASH;                              /* UCB base addr for reading firmware info */
    uint32 xAdrStart_u32      = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;    /* Start address from which erase to begin */
    /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
    #endif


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
        stLLDRet_st.stRet_en                 = FLS_RB_ST_ERASING_E; /* Status value */
        stLLDRet_st.DoneBytes_uo             = 0;                   /* Amount of erased bytes */
        LogicalSecInfo_st.dSecSize_uo        = 0;                   /* Logical sector size */
    }


    /* Check whether polling mode is already active or not */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b == FALSE)
    {
        /* In DFlash a certain amount of bytes has to be erased at once as per IFX recommendation */
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0)
        {
            if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo < RBA_FLS_MIN_ERASE_AMOUNT_DF)
            {
                /* Set error status */
                stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;

                /* Return error */
                return (stLLDRet_st);
            }
            else
            {
                /* Applicable only for DFlash users in IFX Dev3 A-Sil with new firmware *
                 * update in which each 8KB sector is recognised as an erasable entity  */
                if(rba_Reg_GetBitField(SCU, CHIPID, CHIPID_UCODE) != 0x00)
                {
                    /* Firmware version >= V0.2 --> 1 := 8k */
                    xRba_FlsIfx_NumSector = RBA_FLSIFX_NUM_SEC_ERASE_8KDEL;
                }
                else
                {
                    /* Firmware version < V0.2 --> 1 := 64k (only used for some Ax steps) */
                    xRba_FlsIfx_NumSector = RBA_FLSIFX_NUM_SEC_ERASE;
                }
            }
        }
        #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
        else
        {
            /* ********************************************************************************************************************************* *
             * ++++++++++++++++++++++++++++++++++++++++++++++  Applicable only for PFLASH users  +++++++++++++++++++++++++++++++++++++++++++++++ *
             * Parallel erasing of logical sectors is possible by collectively marking all the relevant sectors before issuing a erase command.  *
             * --> Note: Only those logical sectors which are part of a single physical sector can be marked at once and can be erased parallely *
             * Incase of a request which requires erasure logical sectors belonging to different physical sectors:                               *
             * a) sectors belonging to first physical sector alone are erased parallely and remaining bytes to be erased are computed and stored *
             * b) In the next call of Fls_MainFunction(), the rest of logical sectors of the next physical sector are marked at once and command *
             *    for parallel erasure of those logical sectors is issued                                                                        *
             * ********************************************************************************************************************************* */

            /* Reset of sector number calculation necessary only for PFLASH users */
            xRba_FlsIfx_NumSector = 0;

            /* Identify the number of sectors to be parallely marked for parallel erasing */
            while((Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo - xAlreadyErasedBytes_u32) > 0)
            {
                /* Get the sector number and sector size of all sectors individually which need to be marked for erase */
                LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8,
                                                            (Fls_AddressType)xAdrStart_u32,
                                                            FLS_RB_GET_LOG_SEC_SIZE_INFO);

                /* Shift to the next logical sector address */
                xAdrStart_u32 += LogicalSecInfo_st.dSecSize_uo;

                /* Increment the sector number counter for the current sector to be marked for erase */
                xRba_FlsIfx_NumSector++;

                /* Consider the number of bytes to be erased for the current physical sector */
                xAlreadyErasedBytes_u32 += LogicalSecInfo_st.dSecSize_uo;

                /* End of current physical sector reached. Exit the sector number calculation and come again
                 * for erasing of the sectors which need to be erased for the next physical sector */
                if((xAdrStart_u32 % RBA_FLSIFX_PHY_SEC_ALIGNMNT) == 0)
                {
                    break;
                }
            }


            /* Application hint: Disable endinit and safety endinit for PFLASH */
            /* Disable interrupts */
            SchM_Enter_Fls();

            /* Application hints: As per errata from IFX, disable endinit and safety endinit     */
            /* protection before writing command sequences to PFlash for Dev3 A silicon only     */
            /* Disabling of the interrupts through out the complete sequence of writes happening */
            /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary      */

            /* reset ENDINIT protection for normal Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_NORMAL_WDT);

            /* reset ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_SAFETY_WDT);
        }
        /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
        #endif


        /* Write Erase command sequence */
        /* Write command: clear status */
        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

        /* Erase command: send target address */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET1_ADR) = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

        /* differ between logical and physical erase if supported by HW */
        /* Erase command: send number of logical sectors to be erased */
        /* Number of sectors to be marked and erased parallely is computed and sent as command sequence at this step */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET2_ADR) = xRba_FlsIfx_NumSector;

        /* Erase command: send first command */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_HEAD2_CMD;

        /* Synchronize data access so that CPU finishes last order (only for Host activities) */
        RBA_BSWSRV_IFX_DSYNC();

        /* Erase command: send second command */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_ER_LOG_SECTOR_CMD;


        #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
        /* Application hint: Enable endinit and safety endinit for PFLASH */
        if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) ||
           (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1))
        {
            /* Application hint: As per errata from IFX, disable endinit and safety endinit       */
            /* protection before writing command sequences to PFlash for Dev3 A silicon only      */
            /* Disabling of the interrupts through out the complete sequence of writes happening  */
            /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary       */

            /* set ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_SAFETY_WDT);

            /* set ENDINIT protection for normal Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_NORMAL_WDT);

			/* Enable interrupts */
            SchM_Exit_Fls();
        }
        /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
        #endif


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


    /* Check whether erasing has finished or not */
    switch(xPollStatus_u16)
    {
        /* Erasing has finished */
        case RBA_FLSIFX_POLL_READY:
        {
            /* Set the return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;

			/* Set amount of erased bytes to the logical sector size */
            LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8,
                                                        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo,
                                                        FLS_RB_GET_LOG_SEC_SIZE_INFO);


            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0)
            {
                stLLDRet_st.DoneBytes_uo = LogicalSecInfo_st.dSecSize_uo;


                if(rba_Reg_GetBit(FLASH0, FSR, FSR_EVER) != FALSE)
                {
                    /* Store the current sector number after the first try */
                    if (xEraseRetries_u8 == 0)
                    {
                        xLastErasedSectorNum_u16 = LogicalSecInfo_st.NumSectorTmp_uo;
                    }

                    /* Increment the retries for the current sector */
                    xEraseRetries_u8++;

                    if (xLastErasedSectorNum_u16 == LogicalSecInfo_st.NumSectorTmp_uo)
                    {
                        if (xEraseRetries_u8 == 3)
                        {
                            xEraseRetries_u8 = 0;

                            /* An erase verify error has been detected */
                            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;
                        }
                        else
                        {
                            /* An erase verify error has been detected */
                            stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                        }
                    }
                    else
                    {
                        xLastErasedSectorNum_u16 = LogicalSecInfo_st.NumSectorTmp_uo;

                        xEraseRetries_u8 = 1;

                        /* An erase verify error has been detected */
                        stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                    }


                    /* Write command: clear status */
                    /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                    /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                    *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;
                }
            }
            #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
            else
            {
                /* return the number of bytes parallely erased to the HLD */
                if(xAlreadyErasedBytes_u32 > 0)
                {
                     stLLDRet_st.DoneBytes_uo = xAlreadyErasedBytes_u32;
                }
                else
                {
                    /* return the size of logical sector sequentially erased to HLD */
                    stLLDRet_st.DoneBytes_uo = LogicalSecInfo_st.dSecSize_uo;
                }

                /* Evaluate the quality of the erased sectors (IFX recommendation: only for the PFlash) */
                if(rba_Reg_GetBit(FLASH0, FSR, FSR_EVER) != FALSE)
                {
                    /*Application hint: for the buggy ifx A-silicon(old) and     */
                    /*      Pre-silicon. After erase request EVER bit is set at  */
                    /*      all times irrespective of successful erase operation */
                    if((rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0x70) ||
                       (rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0x71) ||
                       (rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0x7F))
                    {
                        /* MISRA RULE 11.3 VIOLATION: Cast necessary for direct memory access */
                        if(*(uint32*)xRba_FlsIfx_UcbAdr == 0x00000040)
                        {
                            /* Write command: clear status */
                            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

                            /* Report ok since EVER is set though erase is success for buggy sil */
                            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;
                        }
                    }
                    else if (rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0xD0)
                    {
                        /* Clear EVER bit for all Pre devices in general irrespective of firmware */
                        /* Write command: clear status */
                        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

                        /* Report ok since EVER is set though erase is success for buggy sil */
                        stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;
                    }
                    else
                    {
                        /* Write command: clear status */
                        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                        *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

                        /* An erase verify error has been detected */
                        stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                    }
                }
			    xAlreadyErasedBytes_u32 = 0;
            }
            /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
            #endif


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
            /* FLS_RB_SUSPEND_API */
            #endif
        }
        break;

        /* Erasing active */
        case RBA_FLSIFX_POLL_BUSY:
        {
            #if(FLS_RB_SUSPEND_API != FALSE)
            /* Check for an active suspend request */
            if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_REQUESTED_E)
            {
                /* Suspend an ongoing erase operation */
                rba_Reg_SetBit(FLASH0, RBA_FLSIFX_MARD_REG, RBA_FLSIFX_SPND_BIT);

                /* Wait for the suspend to be finished */
                while(rba_Reg_GetBit(FLASH0, RBA_FLSIFX_FSR_REG, RBA_FLSIFX_FSRSPND_BIT) == FALSE);

                /* Set suspended indicator */
                Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_DONE_E;
            }

            /* Check for an active resume request */
            if(Fls_Rb_stSuspend_en == FLS_RB_ST_RESUME_REQUESTED_E)
            {
                #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
                /* Differ between P/D Flash */
                if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) ||
                   (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1))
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


                /* Send absolute start address of the suspended sector */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET1_ADR) = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

                /* Send number of logical sectors of the former erase command */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET2_ADR) = xRba_FlsIfx_NumSector;

                /* Send first resume command */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_HEAD3_CMD;

                /* Synchronize data access so that CPU finishes last order (only for Host activities) */
                RBA_BSWSRV_IFX_DSYNC();

                /* Send second resume command */
                /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_RESUMEPROGERASE_CMD;


                #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
                /* Differ between P/D Flash */
                if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH0) ||
                   (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_PFLASH1))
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
            }

            /* Wait for the resume to be finished */
            while(rba_Reg_GetBit(FLASH0, RBA_FLSIFX_FSR_REG, RBA_FLSIFX_FSRSPND_BIT) != FALSE);

            /* Set resume indicator */
            Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_IDLE_E;

            /* FLS_RB_SUSPEND_API */
            #endif
        }
        break;

        /* Erasing error */
        case RBA_FLSIFX_POLL_ERROR:
        default:
        {
            #if(FLS_RB_SUSPEND_API != FALSE)
            /* Check for an active suspend request although the current order might be finished */
            /* already -> indicate end of job to the user */
            if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_REQUESTED_E)
            {
                /* Set suspended indicator */
                Fls_Rb_stSuspend_en = FLS_RB_ST_SUSPEND_NOT_NECESSARY_E;
            }
            /* FLS_RB_SUSPEND_API */
            #endif

            /* Write command: clear status */
            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR for corresponding device */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;

            /* Set return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
        }
        break;
    }

    return stLLDRet_st;
}

#else

Fls_Rb_stLldCurrDoneRet_tst rba_FlsIfx_Erase(void)
{
    Fls_Rb_LogSectInfoRet_tst LogicalSecInfo_st;                            /* Logical sector info structure*/
    static uint8 xEraseRetries_u8;
    static uint16 xLastErasedSectorNum_u16;

    static Fls_Rb_stLldCurrDoneRet_tst stLLDRet_st;                         /* Return type */
    uint32 xRba_FlsIfx_BaseAdr = RBA_FLSIFX_DF1_BASE_ADR;                   /* Sect base addr for command sequences */
    uint32 xRba_FlsIfx_UcbAdr  = RBA_FLSIFX_UCB_DFLASH;                     /* UCB base addr for reading firmware info */
    uint16 xPollStatus_u16     = RBA_FLSIFX_POLL_BUSY;                      /* Polling status */
    /* MISRA RULE 11.3 VIOLATION: SFR value needs to be backuped */
    uint32 xSAHBASE_temp       = RBA_REGHSM_BRIDGE->SAHBASE;                /* Safe the current Single-Access base register */


    /* If a Flash Operation Error occurs a general error during the firmware execution happened. */
    /* A Clear Status Command would only clear the OPER Flag but don't solve the problem. */
    /* This bit is not cleared with application reset, but with power-on reset. Therefore the driver always returns with an error. */
    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
    if((rba_Reg_GetBit(FLASH0, FSR,    FSR_OPER)    != FALSE) ||            /* This bit is not set by program/erase operations initiated by the HSM interface. */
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
        stLLDRet_st.stRet_en          = FLS_RB_ST_ERASING_E;                /* Status value */
        stLLDRet_st.DoneBytes_uo      = 0;                                  /* Amount of erased bytes */
        LogicalSecInfo_st.dSecSize_uo = 0;                                  /* Logical sector size */
    }


    /* Check whether polling mode is already active or not */
    if(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b == FALSE)
    {
        if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
        {
            /* Write Erase command sequences for HSM Flash */
            /* Write command: clear status */
            /* -> Clear HSMFSR.PROG and HSMFSR.ERASE and the error flags of HSMFSR */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

            /* Erase command: send target address */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET1_ADR) = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

            /* differ between logical and physical erase if supported by HW */
            /* Erase command: send number of logical sectors to be erased */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET2_ADR) = RBA_FLSIFX_NUM_SEC_ERASE_HSM_DF;

            /* Erase command: send first command */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_HEAD2_CMD;

            /* Erase command: send second command */
            /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
            *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET3_ADR) = RBA_FLSIFX_ER_LOG_SECTOR_CMD;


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
            /* Set DF0 as base address for writing command sequences to Host command interface */
            xRba_FlsIfx_BaseAdr = RBA_FLSIFX_DF0_BASE_ADR;


            /* Disable interrupts */
            SchM_Enter_Fls();


            /* Application hints: As per errata from IFX, disable safety endinit                 */
            /* protection before writing command sequences to PFlash for Dev3 A silicon only     */
            /* Disabling of the interrupts through out the complete sequence of writes happening */
            /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary      */

            /* reset ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_RESET, MCU_RB_SAFETY_WDT);


            /* Set DF0 as base address for writing command sequences to HOST */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHBASE = RBA_FLSIFX_DF0_BASE_ADR;


            /* Write command: clear status */
            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;

            /* Erase command: send target address */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET1_ADR / 4] = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;

            /* differ between logical and physical erase if supported by HW */
            /* Erase command: send number of logical sectors to be erased */
			/* For PFlash erase only one physical subsector */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET2_ADR / 4] = RBA_FLSIFX_NUM_SEC_ERASE;

            /* Erase command: send first command */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET3_ADR / 4] = RBA_FLSIFX_HEAD2_CMD;

            /* Erase command: send second command */
            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET3_ADR / 4] = RBA_FLSIFX_ER_LOG_SECTOR_CMD;


            /* Application hint: As per errata from IFX, disable endinit and safety endinit       */
            /* protection before writing command sequences to PFlash for Dev3 A silicon only      */
            /* Disabling of the interrupts through out the complete sequence of writes happening  */
            /* to the ENDINIT registers  and Flash command sequences to PFlash is necessary       */

            /* set ENDINIT protection for safety Watchdog */
            rba_FlsIfx_ModifyEndInit(RBA_FLSIFX_ENDINIT_SET, MCU_RB_SAFETY_WDT);


            /* Enable interrupts */
            SchM_Exit_Fls();


            /* Check for sequence or protection errors */
            /* These bits are not set by program/erase operations initiated by the HSM interface. */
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


    /* Check whether erasing has finished or not */
    switch(xPollStatus_u16)
    {
        /* Erasing has finished */
        case RBA_FLSIFX_POLL_READY:
        {
            /* Set the return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;

            /* Set amount of erased bytes to the logical sector size */
            LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8,
                                                        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo,
                                                        FLS_RB_GET_LOG_SEC_SIZE_INFO);

            stLLDRet_st.DoneBytes_uo = LogicalSecInfo_st.dSecSize_uo;


            if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSIFX_DFLASH0_HSM)
            {
                if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_EVER) != FALSE)
                {
                    /* Store the current sector number after the first try */
                    if (xEraseRetries_u8 == 0)
                    {
                        xLastErasedSectorNum_u16 = LogicalSecInfo_st.NumSectorTmp_uo;
                    }

                    /* Increment the retries for the current sector */
                    xEraseRetries_u8++;

                    if (xLastErasedSectorNum_u16 == LogicalSecInfo_st.NumSectorTmp_uo)
                    {
                        if (xEraseRetries_u8 == 3)
                        {
                            xEraseRetries_u8 = 0;

                            /* An erase verify error has been detected */
                            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;
                        }
                        else
                        {
                            /* An erase verify error has been detected */
                            stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                        }
                    }
                    else
                    {
                        xLastErasedSectorNum_u16 = LogicalSecInfo_st.NumSectorTmp_uo;

                        xEraseRetries_u8 = 1;

                        /* An erase verify error has been detected */
                        stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                    }


                    /* Write command: clear status */
                    /* -> Clear HSMFSR.PROG and HSMFSR.ERASE and the error flags of HSMFSR */
                    /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
                    *(volatile uint32*)(xRba_FlsIfx_BaseAdr + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;
                }
            }
            #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
            /* Evaluate the quality of the erased sectors (IFX recommendation: only for the PFlash) */
            else
            {
                /* This bit is not set by program/erase operations initiated by the HSM interface. */
                if(rba_Reg_GetBit(FLASH0, FSR, FSR_EVER) != FALSE)
                {
                    /* Set DF0 as base address */
                    RBA_REGHSM_BRIDGE->SAHBASE = RBA_FLSIFX_DF0_BASE_ADR;

                    /* Application hint: for the buggy ifx A-silicon(old) and    */
                    /*      Pre-silicon. After erase request EVER bit is set at  */
                    /*      all times irrespective of successful erase operation */
                    if((rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0x70) ||
                       (rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0x71) ||
                       (rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0x7F))
                    {
                        /* MISRA RULE 11.3 VIOLATION: Cast necessary for direct memory access */
                        if(*(uint32*)xRba_FlsIfx_UcbAdr == 0x00000040)
                        {
                            /* Write command: clear status */
                            /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                            /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                            RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;

                            /* Report ok since EVER is set though erase is success for buggy sil */
                            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;
                        }
                    }
                    else if (rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0xD0)
                    {
                        /* Clear EVER bit for all Pre devices in general irrespective of firmware */
                        /* Write command: clear status */
                        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                        /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                        RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;

                        /* Report ok since EVER is set though erase is success for buggy sil */
                        stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;
                    }
                    else
                    {
                        /* Write command: clear status */
                        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
                        /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
                        RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;

                        /* An erase verify error has been detected */
                        stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
                    }
                }
            }
            /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
            #endif


            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;
        }
        break;

        /* Erasing active */
        case RBA_FLSIFX_POLL_BUSY:
        {
        }
        break;

        /* Erasing error */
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
