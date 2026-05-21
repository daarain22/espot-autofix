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
 * $Name______:rba_FlsJdp_Erase$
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
 * rba_FlsJdp_Erase() Erase function for JDP Flash.
 *
 * Erases one logical sector of the JDP flash.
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
Fls_Rb_stLldCurrDoneRet_tst rba_FlsJdp_Erase(void)
{
    static Fls_Rb_stLldCurrDoneRet_tst stLLDRet_st;             /* Return type */
    static Fls_Rb_LogSectInfoRet_tst LogicalSecInfo_st;         /* Logical sector info structure */
    uint16 xPollStatus_u16     = RBA_FLSJDP_POLL_BUSY;          /* Order poll return type */
    uint32 xNumTempBytes_u32   = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo;
                                                                /* No. of bytes requested to be erased by user */
    uint32 xAdrStart_u32       = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo;
                                                                /* Start address from which erase is to start */

    stLLDRet_st.stRet_en       = FLS_RB_ST_ERASING_E;           /* Init return status */
    stLLDRet_st.DoneBytes_uo   = 0;                             /* Init the return finished bytes */
    LogicalSecInfo_st.dSecSize_uo     = 0x00;
    LogicalSecInfo_st.NumSectorTmp_uo = 0xFF;


    /* The UTest area is one time programmable, therefore it's not possible to erase it */
    #if(RBA_FLS_HSM_ACTIVE != FALSE)
    if(Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_UTEST)
    {
        stLLDRet_st.stRet_en = FLS_RB_ST_ERROR_E;
        return stLLDRet_st;
    }
    #endif


    /* Check whether polling mode is already active or not */
    if (Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b == FALSE)
    {
        /* Reset all relevant Flash register */
        rba_FlsJdp_RegisterReset();


        #if(RBA_FLS_HSM_ACTIVE != FALSE)
        /* Only the HSM sectors will be accessed via the Alternate Program and Erase Interface */
        if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
           (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM))
        {
            /* The alternate interface supports erasing a single block at a time with each erase operation. Thus the *
             * Select Registers are not valid for the alternate interface and the interlock write address is used.   */
            /* Get the sector number and sector size of all sectors individually which need to be marked for erase */
            LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8, xAdrStart_u32, FLS_RB_GET_LOG_SEC_INFO);

            /* Unlock the Sector */
            rba_FlsJdp_Lock_Sequence(LogicalSecInfo_st.NumSectorTmp_uo, RBA_FLSJDP_PERFORM_SECT_UNLOCK);
        }
        /* The 256KB sized blocks are not accessible through the Alternate Program and Erase Interface. *
         * Due to this restriction the access to the complete PFlash is done via the normal interface.  */
        else
        #endif
        {
            /* ********************************************************************************************************************* *
             * +++++++++++++++++++++++++++++++++++++  Parallel marking of sectors for erasure ++++++++++++++++++++++++++++++++++++++ *
             * On request of multiple sectors for erase operation, the sector numbers of all the relevant sectors will be computed.  *
             * All these corresponding sectors will be marked at once and the erase command will be issued. Although erase at the    *
             * hardware level happens serially, the total time taken to finish the erase operation is faster in this case.           *
             * ********************************************************************************************************************* */
            while(xNumTempBytes_u32 > 0)
            {
	            /* Get the sector number and sector size of all sectors individually which need to be marked for erase */
	            LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8, xAdrStart_u32, FLS_RB_GET_LOG_SEC_INFO);

	            /* Unlock the Sector */
	            rba_FlsJdp_Lock_Sequence(LogicalSecInfo_st.NumSectorTmp_uo, RBA_FLSJDP_PERFORM_SECT_UNLOCK);

	            /* Select the Sector to be erased */
	            rba_FlsJdp_SelectionSequence(LogicalSecInfo_st.NumSectorTmp_uo, RBA_FLSJDP_PERFORM_SECT_SELECT);

	            xAdrStart_u32 += LogicalSecInfo_st.dSecSize_uo;

	            /* Lessen the number of bytes considered already */
	            xNumTempBytes_u32 -= LogicalSecInfo_st.dSecSize_uo;
            }
        }


        /* Provide an Erase Request */
        #if(RBA_FLS_HSM_ACTIVE != FALSE)
        /* Only the HSM sectors will be accessed via the Alternate Program and Erase Interface */
        if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
           (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM))
        {
            rba_Reg_SetBit(FLASH, MCRA, MCRA_ERSA);
        }
        else
        #endif
        {
            rba_Reg_SetBit(FLASH, MCR, MCR_ERS);
        }


        /* Suspend operation is not possible anymore after this step, since the usage *
         * of flash access is reserved by the user who has requested the erase order  */
        /* Perform an Inlerlock Write */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(uint32*)Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo = RBA_FLSJDP_INTERLOCK_PATTERN;


        /* Achieve synchronization between S/w and H/w access by now */
        RBA_BSWSRV_JDP_MSYNC();


        /* Start Erasing */
        #if(RBA_FLS_HSM_ACTIVE != FALSE)
        /* Only the HSM sectors will be accessed via the Alternate Program and Erase Interface */
        if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
           (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM))
        {
            rba_Reg_SetBit(FLASH, MCRA, MCRA_EHVA);
        }
        else
        #endif
        {
            rba_Reg_SetBit(FLASH, MCR, MCR_EHV);
        }


        /* Poll Flash status in case no errors occured */
        Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = TRUE;
    }


    /* Call the polling function only if no errors seen */
    if(xPollStatus_u16 != RBA_FLSJDP_POLL_ERROR)
    {
        /* Get status of flash */
        xPollStatus_u16 = rba_FlsJdp_Poll(LogicalSecInfo_st.NumSectorTmp_uo);
    }


    /* Check whether programming has finished */
    switch (xPollStatus_u16)
    {
        /* Erasing has finished */
        case RBA_FLSJDP_POLL_READY:
        {
            /* Report number of Erased bytes to the upper layer */
            #if(RBA_FLS_HSM_ACTIVE != FALSE)
            /* The alternate interface supports erasing a single block at a time with each erase operation */
            if((Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_DFLASH0_HSM) ||
               (Fls_ConfigTypes_cast[Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8].Fls_Rb_DeviceType_u8 == RBA_FLSJDP_PFLASH0_HSM))
            {
                /* Set amount of erased bytes to the logical sector size */
                LogicalSecInfo_st = Fls_Rb_GetLogSectorInfo(Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].idxDevice_u8,
                                                            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].adStart_uo,
                                                            FLS_RB_GET_LOG_SEC_SIZE_INFO);

                stLLDRet_st.DoneBytes_uo = LogicalSecInfo_st.dSecSize_uo;
            }
            else
            #endif
            {
                stLLDRet_st.DoneBytes_uo = Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].numBytes_uo;
            }


            /* Deactivate polling mode */
            Fls_Rb_Order_st[Fls_Rb_Order_Idx_u8].stPolling_b = FALSE;

            /* Set the return value */
            stLLDRet_st.stRet_en = FLS_RB_ST_OK_E;

        }
        break;

        /* Erasing active */
        case RBA_FLSJDP_POLL_BUSY:
        {
            /* Wait while erase in progress */
        }
        break;

        /* Erasing error */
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

    /* Return status */
    return stLLDRet_st;
}
/* RBA_FLSJDP_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
