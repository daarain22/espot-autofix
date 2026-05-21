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


#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    Eep_FactoryData_t Eep_FactoryData_s;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"
    uint16 Eep_MigrationHashValue_u16;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/** ********************************************************************************************************************
 * \brief Initialization function of the Eeprom drivers internal variables
 *
 * This function resets important internal variables of the driver and should be called eep driver internal only
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_ProcIntIni(void)
{
    /** reset statemashine variable which is used in postdrive */
    Eep_stPostDrv         = EEP_POSTDRV_INI;
    /** postdrive saving is not active anymore */
    Eep_PostDrv_Active_b  = FALSE;
    /** reset variable which selects a block to write in afterrun */
    Eep_PostdrvBlkIdx_s16 = -1;
    /** if the interface to store eepram is used, all blocks should be stored, independend of the writeback moment */
    Eep_StoreAllBlocks_u8 = EEP_STORE_ALL_BLOCKS;
}

/** ********************************************************************************************************************
 * \brief Initialization function of the Eeprom driver
 *
 * This function has 2 main jobs:
 * 1. Check if a firstinitialization is necessary
 * 2. Build (load) RAM-Mirror
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_Proc_Ini(void)
{
    /** initialize some internal variables */
    Eep_ProcIntIni();

    /* Set EEP main state to EEP_INI_INTERNAL, this is used for alle internal ini functions. */
    Eep_stMain = EEP_INI_INTERNAL;

    /** STEP 1: Check if a firstinitialization is required. If a firstinitialization is necessary, this is done inside
      *         this function */
    Eep_FirstInitIni();

    /** STEP 2: Check if a migration is required */
    Eep_MigrationIni();

    /** STEP 3: Initialization of the EepRam. If Eepram has to be initialized (ProtRam invalid), this is done here */
    Eep_EepRamIni();

    /** Earlier this was a separate process, now do this direct in Eep_Proc_Ini */
    Eep_EnvRam_Proc_Ini();

    /** Set EEP main state --> Writing into the eeprom/flash is not possible till Eep_Proc_IniEnd! */
    Eep_stMain = EEP_INI_RUN;
}

/** ********************************************************************************************************************
 * \brief Function to set the Eep driver from Polling into the Normal mode.
 *
 * This function has to be called in the IniEnd Task of the MDG1-C-Environment. Marker that the Envram and Eepram
 * initialization was finished is set here.
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_Proc_IniEnd(void)
{
    /** In the IniEnd-Task initialization of ENVRAM and Eepram is marked as finished. In Mx17 this was so late because
     * application SW could also initialize the RAM/ENVRAM. If we get any interruption after Envram/Eepram build up,
     * but the application SW didn't add there initialization, we would not indicate this.... yes, this is not easy to
     * write in english and understand without knowledge of Mx17 :-) */

    /** Set marker to indicate that initialization of ENVRAM is finished */
    Eep_EnvRamInit_e = EEP_ENVRAM_INIT_FINISHED;

    /** Set marker to indicate that initialization of EEPRAM is finished */
    Eep_EepRamInit_e = EEP_EEPRAM_INIT_FINISHED;

    /** Set EEP main state --> Writing into the eeprom/flash is possible again. */
    Eep_stMain = EEP_NORMAL_RUN;
}


/** ********************************************************************************************************************
 * \brief Migration ini function.
 *
 * This function handles the migration issue.
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_MigrationIni(void)
{
    uint32 BlkLen_u32;
    uint16 BlkIdx;
    uint8 TmpOrder_u8;

    Eep_Read(EEP_ENVRAMSTATE, &Eep_EnvramState_s, &Envram_Order_u8);
    if (Envram_Order_u8 == EEP_ORDSTAT_I_SUCCEEDED)
	{
        /* block could be read successfully --> Check if a migration is necessary... */
        if (Eep_EnvramState_s.GlobLayoutHash_u32 != Eep_GlobalLayoutHs_cu32)
		{
            for (BlkIdx = 0; BlkIdx < EEP_NUM_MX17_BLOCKS ; BlkIdx++)
			{
                if ((Eep_BlkProp_cas[BlkIdx].adrMigVal_pu8 != NULL_PTR) && (EEP_GET_BLK_IDX(EEP_ENVRAM) != BlkIdx))
				{
                    /* first, try to read the block. If the block could not be read, 2 reasons are possible:
                     * 1. block is new and was not present in flash before
                     * 2. blocklength has changed and so the block could not be read anymore */
       	            /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                    uint32 addrMigVal_u32 = (uint32)EEP_GET_MIGVALUES_ADDR(BlkIdx);
       	            /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
                    uint8* xMigVal_pu8 = (uint8*)addrMigVal_u32;
                    BlkLen_u32 = EEP_GET_BLK_LENGTH(BlkIdx);

   	                /* MISRA RULE 11.4  VIOLATION: Type cast neccessary and without a problem */
                    Eep_Read(BlkIdx, (uint16)BlkLen_u32, 2, (uint8*)&Eep_MigrationHashValue_u16, &TmpOrder_u8);
                    if ( (TmpOrder_u8 != EEP_ORDSTAT_I_SUCCEEDED) && (TmpOrder_u8 != EEP_ORDSTAT_W_HIST_VALUES) )
					{
                        /* block could not be read --> initialization with migration values is necessary */
                        Eep_Write(BlkIdx,0,EEP_GET_BLK_LENGTH(BlkIdx),(void*)xMigVal_pu8,&TmpOrder_u8);
                    }
					else
					{
                        /* check if a partial migration is necessary (block could be read, but block content has changed */
                        if ( ((uint16)Eep_MigrationHashValue_u16 != EEP_GET_CONTENT_HASH(BlkIdx)) && (EEP_GET_TYPE_OF_MIGRATION(BlkIdx) > 0) )
						{
                            /* blocklength is the same, migration hash value is different and the block is configured for full migration
                             * --> initialize block with the migration values! */
                            Eep_Write(BlkIdx,0,EEP_GET_BLK_LENGTH(BlkIdx),(void*)xMigVal_pu8,&TmpOrder_u8);
                        }
                    }
                    /* Migration was successfull */
                    EEP_UPDATE_BLK_STATE(BlkIdx, EEP_STAT_MIGRATION_RUN_MSK);
                }
            }
            /* after migration, the EnvramState block has to be written to be sure that after reset (before shutdown) no
             * additional migration will be started... */
            Eep_EnvramState_s.GlobLayoutHash_u32 = Eep_GlobalLayoutHs_cu32;
            Eep_EnvramState_s.WriteBlock_u8 = 1;
        }
    }
}

/** ********************************************************************************************************************
 * Function to build up the RAM-Mirror
 *
 * This function is called during initialization phase, reads all blocks and copies the content into the RAM-Mirror.
 * The EepRam will be reloaded if the ProtRam was detected as invalid. This is done by a varibale Eep_EepRamInit_e. If
 * the ProtRam is cleared, the variable is set to EEP_EEPRAM_PROT_RAM_INVALID (this is 0). If now a initialization
 * happens, all block will be reloaded.
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_EepRamIni(void)
{
    uint16 i;
    uint16 j;
    uint16 Length_u16;
    uint8  xTmpOrdStat;
    uint8* ptrEepram_pu8;
    if (Eep_EepRamInit_e != EEP_EEPRAM_INIT_FINISHED)
	{
        /** set variable to Eep-Ram-Initialization-Start State. Eepram initialization is finished in Eep_Proc_IniEnd */
        Eep_EepRamInit_e = EEP_EEPRAM_INIT_STARTED;
        for (i=0;i<EEP_NUM_MX17_BLOCKS;i++)
		{
            /** check if bblock has to be copied to Eepram */
            if (EEP_GET_EEPRAM_ADDR(i) != NULL_PTR)
			{
                /** Update blockstatus with the information that the block was considered during initialization phase */
                EEP_UPDATE_BLK_STATE(i,EEP_STAT_INI_RUN_MSK);
                Length_u16 = EEP_GET_BLK_LENGTH(i);
                ptrEepram_pu8 = EEP_GET_EEPRAM_ADDR(i);

                /** it is not necessary to check the return value, because:
                 * - queue is empty in this state and
                 * - parameters are okay
                 * ==> there exists no reason why the order could not be accepted */
                Eep_Read(i, 0, Length_u16, ptrEepram_pu8, &xTmpOrdStat);

                if (xTmpOrdStat == EEP_ORDSTAT_I_SUCCEEDED)
				{
                    /** Set bit in block status array */
                    EEP_UPDATE_BLK_STATE(i,EEP_STAT_INI_ORGVAL_MSK);
                }

                /** History will not be supported by MDG1 Fee - at least in the first version. Because of this, the code
                 * is currently not active, but maybe later :-)
                if (xTmpOrdStat == EEP_ORDSTAT_W_HIST_VALUES){
                    EEP_UPDATE_BLK_STATE(i,EEP_STAT_INI_HISTVAL_MSK);
                }
                */

                /** in case of any error, Eep_Read copies Replacement- or Defaultvalues into the provided pointer.
                  * (Eep_Read was used to read blocks from memory */
                if (xTmpOrdStat == EEP_ORDSTAT_W_REPL_VALUES)
				{

                    /** Set bit in block status array */
                    EEP_UPDATE_BLK_STATE(i,EEP_STAT_INI_REPLVAL_MSK);
                }

                /** if something unexpected happens, the block will be initiaized with defaultvalues. This should
                 *  normally not happen... */
                if ((xTmpOrdStat == EEP_ORDSTAT_W_INVLD_VALUES) || (xTmpOrdStat == EEP_ORDSTAT_E_ABORTED))
				{
                    /** Deliver default values */
                    /** TODO: Hier kann auch eine Service-Funktion verwendet werden */
                    for (j=0;j<Length_u16;j++)
					{
                        ptrEepram_pu8[j] = 0;
                    }

                    /** Set bit in block status array */
                    EEP_UPDATE_BLK_STATE(i,EEP_STAT_INI_DEFVAL_MSK);
                }

                /** Calculate checksum over complete block, but only if a checksum is needed */
                if (EEP_GET_CHECKSUM_IN_RAM(i) != 0)
				{
                    /** calc checksum with the new data again */
   	                /* MISRA RULE 11.3  VIOLATION: Type cast neccessary and without a problem */
                    uint32 addr = (uint32)&EEP_GET_RAM_CRC(i);
                    /** the adapter configuration script has to ensure that the blockchecksum is always on a 4 byte
                     * address. If this would not work fine, you will become a trap soon... :-) */
   	                /* MISRA RULE 11.3  VIOLATION: Type cast neccessary and without a problem */
                    *((uint32*)addr)=EEP_CRC_COPY_FINISHED;
                }
            }
        }
    }
    else
    {
        /* EEPRAM is valid, because protected RAM is valid.
           Set bits in block status for all blocks who are mirrored in EEPRAM. */
        for (i = 0; i < EEP_NUM_MX17_BLOCKS; i++)
        {
            /* Check if block in RAM mirror */
            if (EEP_GET_EEPRAM_ADDR(i) != NULL_PTR)
            {
                EEP_UPDATE_BLK_STATE(i,EEP_STAT_INI_RUN_MSK);
                EEP_UPDATE_BLK_STATE(i,EEP_STAT_INI_ORGVAL_MSK);
            }
        }
    }
}

/** ********************************************************************************************************************
 * \brief Function to set the data for factory data block.
 *
 * This function during first init, so if the first init was called via debugger sme pattern are written
 * to the factory data block.
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_InitFactoryDataBlock(void){
    /* this pattern initialization is only visible if Firstinitialization is triggered at the debugger */
    Eep_FactoryData_s.Seriennummer_au8[0] = 78;
    Eep_FactoryData_s.Seriennummer_au8[1] = 105;
    Eep_FactoryData_s.Seriennummer_au8[2] = 107;
    Eep_FactoryData_s.Seriennummer_au8[3] = 105;
    Eep_FactoryData_s.Seriennummer_au8[4] = 32;
    Eep_FactoryData_s.Seriennummer_au8[5] = 117;
    Eep_FactoryData_s.Seriennummer_au8[6] = 46;
    Eep_FactoryData_s.Seriennummer_au8[7] = 32;
    Eep_FactoryData_s.Seriennummer_au8[8] = 70;
    Eep_FactoryData_s.Seriennummer_au8[9] = 97;
    Eep_FactoryData_s.Seriennummer_au8[10] = 98;
    Eep_FactoryData_s.Seriennummer_au8[11] = 105;
    Eep_FactoryData_s.FSWContainer1_au8[0] = 46;
    Eep_FactoryData_s.FSWContainer1_au8[1] = 46;
    Eep_FactoryData_s.FSWContainer1_au8[2] = 46;
}

/** ********************************************************************************************************************
 * \brief Function to executed a firstinitialization (called by Eep_Proc_Ini only)
 *
 * The firstinitialization handling is done like in the previous generations of ECUS. To start the firstinitialization,
 * the factory-data-block is read and if the FSW-Marker is detected as 0xD0D0, all blocks with firstinitialization
 * values will be generated first time. Normaly a firstinitialization will happen 1 time in the ECU life...
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void Eep_FirstInitIni(void)
{
    uint16 i;
    /** Copy some pattern in FactorDataBlock structure to see if the FactoryData block was generated by triggering
     *  firstinitialization. */
    Eep_InitFactoryDataBlock();
    /** (1) ... ReadFactory-Data block */
    Eep_Read(EEP_FACTORYDATA, &Eep_FactoryData_s, &Eep_OrderStat_u8);

    /** (2) ... Check content of FswMarker_u16. The OrderStat_u8 is not checked, because no data will be copied on
     *          if the FactoryData block is not accessable and so content of xFswMarker is different to 0xD0D0, or
     *          exactly 0x0000 :-) */
    if ((Eep_FactoryData_s.D0D0_au8[0] == 0xD0) && (Eep_FactoryData_s.D0D0_au8[1] == 0xD0))
	{
        /** only if block is valid, data will be copied to xFswMarker_u16 --> if xFswMarker_u16 = 0xD0D0 a valid
         *  FactoryData block is present! */
        for (i=0;i<EEP_NUM_MX17_BLOCKS;i++)
		{
            /** check if current block has firstinit value configured */
            if (EEP_GET_FIRSTINITVALUES_ADDR(i) != NULL_PTR)
			{
                /** if the block has firstinitialization values, they have to be written to flash */
                Eep_Init(i,0,EEP_GET_BLK_LENGTH(i),EEP_INIT_FIRSTINIT_VALUES,&Eep_OrderStat_u8);
                /** Now it is possible to update the blockstatus */
                if (Eep_OrderStat_u8 != EEP_ORDSTAT_I_SUCCEEDED)
				{
                    /** an error happens during firstinitialization */
                    EEP_UPDATE_BLK_STATE(i, (uint16)EEP_STAT_WR_ERROR_MSK);
                }
				else
				{
                    /** firstinitialization was successfull */
                    EEP_UPDATE_BLK_STATE(i,EEP_STAT_FINIT_RUN_MSK);
                }
            }
        }

        /** all block initialized with firstinitialization values --> call the FirstInit-CallBack function
         *  for all block with an callback function */
        for (i=0;i<EEP_NUM_MX17_BLOCKS;i++)
		{
            if (EEP_GET_CALLBACK(i) != NULL_PTR)
			{
                /** block has a configured firstinitialization callback function */
                if ((*EEP_GET_CALLBACK(i))() != FALSE)
				{
                    /** Call-back-error */
                    EEP_UPDATE_BLK_STATE(i, EEP_STAT_FINIT_CALLBERR_MSK);
                }
            }
        }
        /** Set Fsw-Marker (Fahrsoftware-Marker) to Firstinitialization finished (0x2F2F) and write FactoryData-Block
         *  again. */
        Eep_FactoryData_s.D0D0_au8[0] = 0x2F;
        Eep_FactoryData_s.D0D0_au8[1] = 0x2F;

        Eep_Write(EEP_FACTORYDATA, &Eep_FactoryData_s, &Eep_OrderStat_u8);

        /** after firstinitialization the ENVRAM and the EepRam are invald */
        Eep_EepRamInit_e = EEP_EEPRAM_INVALID;
        Eep_EnvRamInit_e = EEP_ENVRAM_INVALID;

        /* Set marker to indicate that deletion should be started */
        Eep_EnvRamInit_e = EEP_ENVRAM_CLEAR_REQUEST;
    }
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
