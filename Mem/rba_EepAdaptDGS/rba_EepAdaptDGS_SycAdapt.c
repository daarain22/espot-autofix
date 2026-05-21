/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#include "Eep.h"
#include "rba_EepAdaptDGS_Prv.h"
#include "Fee.h"
#include "reset.h"

#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/** ********************************************************************************************************************
 * \brief Function to prepare Eep-Driver to be able to work in ShutDown, too. (Called by SyC only)
 *
 * This function has to be called at the beginning of ShutDown to clear the Eep Order Queue. In difference to the old
 * Mx17 code, the orders in the queue will be executed --> no data could be lost.
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_ShutDownIni(void)
{
    /** reset some global variables of the eeprom driver which were set during Eepram-Saving */
    Eep_ProcIntIni();

    /** in difference to the Mx17 Eeprom driver, the queue will not be cleared, the orders will be finished! */
    while(Eep_OrderFifo_a[Eep_GlobVars_s.Eep_OrdFifoWorkPos_u8].stUsage_u8 == EEP_ENTRY_PLACED)
	{
        Fee_MainFunction();
        Fls_MainFunction();
        Eep_Main_Proc();
    }

    /** Set Eep state to ShutDown --> driver will be switched to Polling Mode again! */
    Eep_stMain = EEP_SHUTDWN_RUN;

    /** Reset of global variables not necessary, because orderqueue is now empty!
    Eep_GlobVars_s.Eep_stWrOrder_e        = EEP_WR_INIT;
    Eep_GlobVars_s.Eep_stRdOrder_e        = EEP_RD_INIT;
    Eep_GlobVars_s.Eep_stInvOrder_e       = EEP_INV_INIT;
    Eep_GlobVars_s.Eep_OrdFifoPlacePos_u8 = 0;
    Eep_GlobVars_s.Eep_OrdFifoWorkPos_u8  = 0;
    */
}

/** ********************************************************************************************************************
 * \brief Function to store ENVRAM, should be called in ShutDown. (Called by SyC only)
 *
 * This function has to be called during shutdown for storing ENVRAM.
 *
 * \param   none
 * \return  FALSE:  ENVRAM stored with error or successfull
 * \return  !FALSE: ENVRAM storing pending.
 ******************************************************************************************************************** */
boolean Eep_Shutdown_Proc(void)
{
    uint32 xRetVal;
	bool stReturn_b = !FALSE;
	Std_ReturnType tmpRet_u8 = E_OK;

    /* Storing ENVRAM */
    xRetVal = Eep_StoreEnvram();

    if (xRetVal == 0)
	{
		stReturn_b = !FALSE;
	}
	else
	{
        tmpRet_u8 = rba_EepAdaptDGS_WriteSupplyMem();
        if(tmpRet_u8 == E_OK)
        {
            //TODO: successful power supply memory access
        }
        else
        {
            //TODO: no successful power supply memory access
        }
		stReturn_b = FALSE;
	}
	return (stReturn_b);
}

/**
 ***************************************************************************************************
 * Interface between modules EEP and SYC.
 *
 * \param          none
 * \return         Returns the status of the EEP PostDrive process
 * \retval         TRUE  All blocks are stored. The PostDrive system state can be changed.
 * \retval         FALSE Not all blocks are stored. Eep_Postdrive_Bgn must be called again. The
 *                       PostDrive system state can't be changed.
 * \seealso        Eep_Postdrive_End
 ***************************************************************************************************
 */
boolean Eep_Postdrive_Bgn(void)
{
    boolean tmpRetVal_b = FALSE;
    Eep_stMain = EEP_BEGPD_RUN;
    Eep_PostDrv_Active_b = TRUE;    /* this variable will be set each 10ms by Syc again, this is necessary for the
                                       monitoring process in 100ms raster, because this process resets this variable
                                       again. If the variable is now reseted for 2 100ms raster, all Post-/PreDrive
                                       related variables will be reseted again. (Necessary for K15 without reset */

    tmpRetVal_b = Eep_PostDrive(EEP_POSTDRIVE_BGN);
    if (tmpRetVal_b != FALSE)
	{
        /* if storing of blocks was finished, reset main-state */
        Eep_stMain = EEP_NORMAL_RUN;
    }
    return(tmpRetVal_b);
}


/**
 ***************************************************************************************************
 * Interface between modules EEP and SYC.
 *
 * \param          none
 * \return         Returns the status of the EEP PostDrive process
 * \retval         TRUE  All blocks are stored. The PostDrive system state can be changed.
 * \retval         FALSE Not all blocks are stored. Eep_Postdrive_End must be called again. The
 *                       PostDrive system state can't be changed.
 * \seealso        Eep_Postdrive_Bgn
 ***************************************************************************************************
 */
boolean Eep_Postdrive_End(void)
{
    boolean tmpRetVal_b = FALSE;
    Eep_stMain = EEP_ENDPD_RUN;
    Eep_PostDrv_Active_b = TRUE;    /* this variable will be set each 10ms by Syc again, this is necessary for the
                                       monitoring process in 100ms raster, because this process resets this variable
                                       again. If the variable is now reseted for 2 100ms raster, all Post-/PreDrive
                                       related variables will be reseted again. (Necessary for K15 without reset */

    tmpRetVal_b = Eep_PostDrive(EEP_POSTDRIVE_END);
    if (tmpRetVal_b != FALSE)
	{
        /* if storing of blocks was finished, reset main-state */
        Eep_stMain = EEP_NORMAL_RUN;
    }
    return(tmpRetVal_b);
}

/**
 ***************************************************************************************************
 * Save blocks and ENVRAM in PreDrive.
 *
 * Save all EEPRAM blocks which should be saved in PreDrive to memory media.
 *
 * \param   none
 * \return  Returns status of working
 *
 * \retval  FALSE    Saving blocks is not finished, call function again
 * \retval  TRUE     Saving blocks is finished
 ***************************************************************************************************
 */
boolean Eep_PreDrive_End(void)
{
    boolean tmpRetVal_b = FALSE;
    Eep_stMain = EEP_PREDRV_RUN;
    Eep_PostDrv_Active_b = TRUE;    /* this variable will be set each 10ms by Syc again, this is necessary for the
                                       monitoring process in 100ms raster, because this process resets this variable
                                       again. If the variable is now reseted for 2 100ms raster, all Post-/PreDrive
                                       related variables will be reseted again. (Necessary for K15 without reset */

    tmpRetVal_b = Eep_PostDrive(EEP_PREDRIVE);
    if (tmpRetVal_b != FALSE)
	{   /* if storing of blocks was finished, reset main-state */
        Eep_stMain = EEP_NORMAL_RUN;
    }
    return(tmpRetVal_b);
}

/**
 ***************************************************************************************************
 * Function for saving block for predrive and postdrive.
 *
 * Depending on the parameter postdrive begin, postdrive end
 * and predrive saving will be done.
 *
 * \param   none
 * \return  Returns status of working
 *
 * \retval  FALSE    Saving blocks is not finished, call function again
 * \retval  TRUE     Saving blocks is finished
 ***************************************************************************************************
 */
boolean Eep_PostDrive(Eep_stSycPostDrv_t SysState_ui)
{
    static uint8    stOrder_u8;            /* order status variable for communication between ASW */
    uint32          xBlkFound = 0;
    boolean         xRetVal_b = FALSE;     /* Return value of the function */
    uint8           xRetValWrite;
    uint32          RamCs_u32;
    uint16          xBlkLen_u16;
    uint8*          ptrRam_pu8;
    switch (Eep_stPostDrv)
    {
        case EEP_POSTDRV_INI:
        {
            Eep_PostdrvBlkIdx_s16 = -1;
            /* Eep_stPostDrv = EEP_POSTDRV_SEARCHBLKIDX; this is not necessary if there is no break */

        } /* break; no break to save time */
        /* MISRA RULE 15.2 VIOLATION: faster without a break */
        case EEP_POSTDRV_SEARCHBLKIDX:
        {
            while ((Eep_PostdrvBlkIdx_s16 < EEP_NUM_MX17_BLOCKS) && (xBlkFound == 0))
			{
                Eep_PostdrvBlkIdx_s16++;
                if (EEP_GET_EEPRAM_ADDR(Eep_PostdrvBlkIdx_s16) != NULL_PTR)
				{
                    /* saving is only possible if the block is in EEPRAM */
                    if (SysState_ui == EEP_POSTDRIVE_BGN)
					{
                        /* software is currently in state begin postdrive */
                        xBlkFound = (uint32)(EEP_GET_SAVING_BEGPD(Eep_PostdrvBlkIdx_s16));
                    }
                    if (SysState_ui == EEP_POSTDRIVE_END)
					{
                        /* software is currently in state end postdrive */
                        xBlkFound = (uint32)(EEP_GET_SAVING_ENDPD(Eep_PostdrvBlkIdx_s16));
                    }
                    if (SysState_ui == EEP_PREDRIVE)
					{
                        /* software is currently in state end predrive */
                        xBlkFound = (uint32)(EEP_GET_SAVING_PREDRIVE(Eep_PostdrvBlkIdx_s16));
                    }
                    if (SysState_ui == EEP_STORE_ALL_BLOCK)
					{
                        /* software tries to store eepram and there all blocks */
                        xBlkFound = 1;
                    }
                    if (SysState_ui == EEP_STORE_WB_BLOCKS)
					{
                        /* software tries to store eepram and there all blocks with a any kind of write back moment */

                        /* software is currently in state begin postdrive */
                        xBlkFound |= (uint32)(EEP_GET_SAVING_BEGPD(Eep_PostdrvBlkIdx_s16));

                        /* software is currently in state begin postdrive */
                        xBlkFound |= (uint32)(EEP_GET_SAVING_ENDPD(Eep_PostdrvBlkIdx_s16));

                        /* software is currently in state begin postdrive */
                        xBlkFound |= (uint32)(EEP_GET_SAVING_PREDRIVE(Eep_PostdrvBlkIdx_s16));
                    }

                }
            }
            if (Eep_PostdrvBlkIdx_s16 >= EEP_NUM_MX17_BLOCKS)
			{
                /* no block was found to be stored in this system state */
                Eep_stPostDrv = EEP_POSTDRV_INI;
            }
			else
			{
                /* Set bit in block status array */
                EEP_UPDATE_BLK_STATE(Eep_PostdrvBlkIdx_s16, EEP_STAT_SWOFF_RUN_MSK);

                Eep_stPostDrv = EEP_POSTDRV_SAVEBLK;

                /* A possibly existing check sum of a block in EEPRAM must be checked  */
                /* before the block will be saved.                                     */

                /* MISRA RULE 33 VIOLATION: The following if clause doesn't have  side
                   effects, because the calculation of the checksum makes only sense if the
                   check sum exists. If no checksum exists, it must not be calculated. */
                if(EEP_GET_CHECKSUM_IN_RAM(Eep_PostdrvBlkIdx_s16) > 0ul)
				{
                    /* block has a checksum in RAM-Mirror --> Verify if the blockchecksum is
                     * correct. */
                    /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                    uint32 addr = (uint32)&EEP_GET_RAM_CRC(Eep_PostdrvBlkIdx_s16);
                    /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                    RamCs_u32 = *((uint32*)addr);

                    if (RamCs_u32 != EEP_CRC_COPY_FINISHED)
					{
                        /* checksum in EEPRAM is invalid, do not save this block */
                        Eep_stPostDrv = EEP_POSTDRV_SEARCHBLKIDX;
                    }
                }
            }
			break;
        }

        case EEP_POSTDRV_SAVEBLK:
        {
            Eep_stPostDrv = EEP_POSTDRV_SAVEBLK_PENDING;
            xBlkLen_u16 = EEP_GET_BLK_LENGTH(Eep_PostdrvBlkIdx_s16);
            ptrRam_pu8  = (uint8*)EEP_GET_EEPRAM_ADDR(Eep_PostdrvBlkIdx_s16);
            xRetValWrite = Eep_Write((uint16)Eep_PostdrvBlkIdx_s16,0,xBlkLen_u16,ptrRam_pu8,&stOrder_u8);

            if (xRetValWrite == EEP_WRITE_W_FIFO_FULL)
			{
                /* if fifo is full, try again later */
                Eep_stPostDrv = EEP_POSTDRV_SAVEBLK;
            }

            if (xRetValWrite == EEP_WRITE_E_WRG_PARAM )
			{
                /* something was very wrong, try next block */
                Eep_stPostDrv = EEP_POSTDRV_SEARCHBLKIDX;
                EEP_UPDATE_BLK_STATE(Eep_PostdrvBlkIdx_s16, (uint16)EEP_STAT_WR_ERROR_MSK);
            }
			break;
        }

        case EEP_POSTDRV_SAVEBLK_PENDING:
        {
            if (stOrder_u8 != EEP_ORDSTAT_I_PENDING)
			{
                if (stOrder_u8 == EEP_ORDSTAT_I_SUCCEEDED)
				{
                    /* block was saved successfully */
                    EEP_UPDATE_BLK_STATE(Eep_PostdrvBlkIdx_s16, EEP_STAT_SWOFF_OK_MSK);
                }
                Eep_stPostDrv = EEP_POSTDRV_SEARCHBLKIDX;
            }
			break;
        }

        default:
        {
            Eep_stPostDrv = EEP_POSTDRV_INI;
			break;
        }
    }

    if (Eep_stPostDrv == EEP_POSTDRV_INI)
	{
        xRetVal_b = TRUE;
    }
    return xRetVal_b;
}
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
