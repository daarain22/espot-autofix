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


#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_LABEL_ONLY
#include "rba_EepAdaptDGS_MemMap.h"

/* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
extern uint32 __ENVRAM_START[];
/* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
extern uint32 __ENVRAM_SIZE[];

#define RBA_EEPADAPTDGS_STOP_SEC_LABEL_ONLY
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

Eep_EnvramState_t Eep_EnvramState_s;

/* Marker to check validity of EnvRAM --> Has to be put to PROTRAM
 * The variable will be set to 0 by RAM-Test if the ProtRAM has to be cleared. In function
 * Eep_EnvRamIni it is checked if the variable is 0. In this case Envram has to be restored. */
volatile Eep_EnvRamInit_t Eep_EnvRamInit_e;

#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_8
#include "rba_EepAdaptDGS_MemMap.h"
uint8 Envram_Order_u8;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_8
#include "rba_EepAdaptDGS_MemMap.h"

/* Information in ENVRAM to indicate a change of the program version */
#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_64
#include "rba_EepAdaptDGS_MemMap.h"
uint64_EepAdaptDGS Eep_EnvRamInfo_u64;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_64
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"
    uint8 Eep_EnvRam_stInternal_u8 = FALSE;
    uint8 Eep_EnvRam_swtStore_u8   = 0;
    uint8 Eep_EnvRamInvld;
    uint8 Eep_EnvRamHist;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/**
 ***************************************************************************************************
 * Function for saving the envram during drive-mode, e.g. used by a tester.
 * This function locks the order queue, this means that new orders are not accepted.
 *
 * \param   void
 *
 * \return  uint32 Status about saving the eepram or envram
 ***************************************************************************************************
 */
uint32 Eep_StoreEnvram(void)
{
    uint32 xRetVal = EEP_EEP_ENV_CLEAR;
    uint8  tmpRetVal;
    static uint8 Eep_StoreEnvramOrder = EEP_ORDERSTAT_I_NOT_STARTED;

    switch (Eep_StoreEnvramOrder)
    {
        case EEP_ORDERSTAT_I_NOT_STARTED:
        {
            if (Eep_EnvRam_swtStore_u8 == 0)
			{
				/* activate write order for saving ENVRAM */
  	            /* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
				tmpRetVal = Eep_Write(EEP_ENVRAM, (uint8*)__ENVRAM_START, &Eep_StoreEnvramOrder);
			}
			else
			{
				/* Reset counter if shutdown was finished correct */
				Eep_EnvramState_s.ctAbortedShutDown_u16 = 0;

				/* in case of shutdown, the environment block has to be stored separately */
				tmpRetVal = Eep_Write(EEP_ENVRAMSTATE, &Eep_EnvramState_s, &Eep_StoreEnvramOrder);
			}

            if (tmpRetVal == EEP_WRITE_W_FIFO_FULL)
			{
                Eep_StoreEnvramOrder = EEP_ORDERSTAT_I_NOT_STARTED;
                xRetVal |= EEP_EEP_ENV_QUEUE_FULL;
                xRetVal |= EEP_EEP_ENV_FINISHED;
            }
            /* This return value could normaly not happen, because correct parameters are used! */
            if (tmpRetVal == EEP_WRITE_E_WRG_PARAM)
			{
                Eep_StoreEnvramOrder = EEP_ORDERSTAT_I_NOT_STARTED;
                xRetVal |= EEP_EEP_ENV_WRITE_ERROR;
                xRetVal |= EEP_EEP_ENV_FINISHED;
            }
			break;
        }

        case EEP_ORDSTAT_I_PENDING:
        {
            /* wait till ENVRAM was stored */
			break;
        }

        case EEP_ORDSTAT_I_SUCCEEDED:
        {
			if (Eep_EnvRam_swtStore_u8 == 1)
			{
				Eep_EnvRam_swtStore_u8 = 0;
				Eep_StoreEnvramOrder = EEP_ORDERSTAT_I_NOT_STARTED;
				xRetVal |= EEP_EEP_ENV_FINISHED;
			}
			else
			{
				Eep_EnvRam_swtStore_u8 = 1;
				Eep_StoreEnvramOrder = EEP_ORDERSTAT_I_NOT_STARTED;
				xRetVal = EEP_EEP_ENV_CLEAR;
			}
			break;
        }

        case EEP_ORDSTAT_E_ABORTED:
        default:
        {
            Eep_StoreEnvramOrder = EEP_ORDERSTAT_I_NOT_STARTED;
            xRetVal |= EEP_EEP_ENV_WRITE_ERROR;
            xRetVal |= EEP_EEP_ENV_FINISHED;
			break;
        }
    }

    return (xRetVal);
}

/**
 ***************************************************************************************************
 * Initialization of the ENVRAM.
 *
 * This function handles the initialization of ENVRAM. Following steps will be done:
 * - First the length of ENVRAM will be calculated
 * - Marker will be read (and set) to check if ENVRAM was saved in PostDrive/PreDrive
 * - Reload contents of ENVRAM from memory media if protected RAM is invalid
 * - Set messages for ENVRAM (Eep_EnvRamInvld and Eep_EnvRamHist)
 * - Backup solution 3: Execute a sector change if more than 2/3 of active sector is filled
 * - Setting EEP main state
 *
 * \param          none
 * \return         none
 ***************************************************************************************************
 */
void Eep_EnvRam_Proc_Ini(void)
{
	/* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
    uint8* Envram_ptr = (uint8*)__ENVRAM_START;
    uint16 i;
    uint8 stEnvRamInvalid_u8 = 0;

    if ((Eep_EnvRamInit_e != EEP_ENVRAM_INIT_FINISHED) && (Eep_EnvRamInit_e != EEP_ENVRAM_CLEAR_REQUEST))
	{
        /* ProtRam is invalid or initialization of Envram was not finished --> Read Envram from Flash */
  	    /* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
        Eep_Read(EEP_ENVRAM, (uint8*)__ENVRAM_START, &Envram_Order_u8);
        switch(Envram_Order_u8)
		{
            case EEP_ORDSTAT_I_SUCCEEDED:
            {
                if (Eep_EnvRamInfo_u64 != rba_MemLay_CompRefDs0_u64)
				{
                    /* data still copied to ENVRAM --> Update status information */
                    stEnvRamInvalid_u8 = 1;
                }
				else
				{
                    /* data still copied to ENVRAM --> Update status information */
				    stEnvRamInvalid_u8 = 0;
                }
				break;
            }

            default:
            {
                /* data still copied to ENVRAM --> Update status information */
                stEnvRamInvalid_u8 = 1;
				break;
            }
        }

        if (stEnvRamInvalid_u8 == 0)
		{
            /* Envram seems to be valid --> Read additional block to see if History was detected */
            /* Reading of Block ENVRAMSTATE was done in Eep_MigrationIni process. Because buffer and orderstatus are
             * global available, access is possible here...
             * Eep_Read(EEP_ENVRAMSTATE, &Eep_EnvramState_s, &Envram_Order_u8); */
            if (Envram_Order_u8 == EEP_ORDSTAT_I_SUCCEEDED)
			{
                if (Eep_EnvramState_s.EnvRamInfo_u64 == rba_MemLay_CompRefDs0_u64)
				{
                    Eep_EnvRamHist = Eep_EnvramState_s.EnvRamHistMrk_u8;
                }
				else
				{
                    Eep_EnvRamHist = 0;
                }
                /* if the Envram status block is missing or doesn't match to the Envram (rba_MemLay_CompRefDs0_u64 different),
                   this block is ignored */
            }
            Eep_EnvramState_s.WriteBlock_u8 = 1;
            Eep_EnvramState_s.EnvRamHistMrk_u8 = 1;
            if (Eep_EnvramState_s.ctAbortedShutDown_u16 < 65535)
			{
                Eep_EnvramState_s.ctAbortedShutDown_u16++;
            }
        }else{
			Eep_EnvRamHist = 0;
		}
    }

    Eep_EnvramState_s.EnvRamInfo_u64 = Eep_EnvRamInfo_u64;   /* store correct EnvramInfo */

    /* If ENVRAM should be erased */
    if (stEnvRamInvalid_u8 || (Eep_EnvRamInit_e == EEP_ENVRAM_CLEAR_REQUEST))
	{
        /* Envram is invalid or there exists an request for clearing the Envram-Section */
        /* Delete contents of ENVRAM in ram */
        /* Set ENVRAM content to 0x00 */
  	    /* MISRA RULE 11.3 VIOLATION: Type cast neccessary and without a problem */
        for (i=0;i<(uint32)__ENVRAM_SIZE;i++)
		{
            Envram_ptr[i] = 0x00;
        }

        Eep_EnvRamInfo_u64 = rba_MemLay_CompRefDs0_u64;

        Eep_EnvramState_s.EnvRamInfo_u64 = 0xD00FCAFEAFFED00Full;

        /* Set application variables. Users should initialize their contents in ENVRAM. */
        Eep_EnvRamInvld  = 1;
        Eep_EnvRamHist   = 0;

        /* Clear write counters after erasing ENVRAM */
        Eep_ctAbsCallWrFkt = 0;
        Eep_ctCallWrFkt    = 0;
        Eep_ctMaxCallWrFkt = 0;

        /* Eep_EnvRamInit_e will be set to EEP_ENVRAM_INIT_FINISHED in ini end task. */
    }
    else
    {
        Eep_EnvRamInvld  = 0;

		/* Envram-History was still calculated */
    }

    Envram_Order_u8 = EEP_ORDERSTAT_I_NOT_STARTED;
}

/**
 ***************************************************************************************************
 * Eep_EnvRam_100ms
 *
 * Function will write marker of ENVRAM. This process will be sheduled in 100 ms task.
 *
 * \param   none
 * \return  none
 ***************************************************************************************************
 */
void Eep_EnvRam_100ms(void)
{
    static bool stEraseENVRAM_b = FALSE;

    if (Eep_EnvramState_s.WriteBlock_u8)
	{
        switch (Envram_Order_u8)
		{
            case EEP_ORDERSTAT_I_NOT_STARTED:
            {
                if (Eep_Write(EEP_ENVRAMSTATE, &Eep_EnvramState_s, &Envram_Order_u8) != EEP_INIT_I_ACCEPTED)
				{
                    Envram_Order_u8 = EEP_ORDERSTAT_I_NOT_STARTED;
                }
				break;
            }

            case EEP_ORDSTAT_I_PENDING:
            {
                break;
            }

            case EEP_ORDSTAT_I_SUCCEEDED:
            case EEP_ORDSTAT_E_ABORTED:
            {
                /* Initialize the block structure in a way, that the info could be stored in shutdown to have a valid
                   Envram without history if shutdown will work fine */
                Eep_EnvramState_s.EnvRamHistMrk_u8  = 0;    /* no history, if shutdown was finished correct */
                /* counter for aborted afterruns will be reseted before writing this block in shutdown */
                /* block was now written */
                Eep_EnvramState_s.WriteBlock_u8 = 0;
				break;
            }
			default:
			{
			    break;
			}
        }
    }
	else
	{
        /* Invalidate ENVRAM in case if invalid ENVRAM was detected during init */
        if (Eep_EnvramState_s.EnvRamInfo_u64 == 0xD00FCAFEAFFED00Full)
		{
            if(Eep_TrigEraseEnvRam()!= FALSE)
			{
                Eep_EnvramState_s.EnvRamInfo_u64 = Eep_EnvRamInfo_u64;   /* store correct EnvramInfo */
            }
        }
    }
    /* Check if erasing of ENVRAM was requested */
    if ((Eep_EnvRamClr_CW > 0) && (stEraseENVRAM_b == FALSE))
    {
        Eep_EnvramState_s.EnvRamInfo_u64 = 0xD00FCAFEAFFED00Full;
        Eep_EnvRamInit_e = EEP_ENVRAM_CLEAR_REQUEST;
        stEraseENVRAM_b = TRUE;
    }
}

/**
 ***************************************************************************************************
 * Delete contents of ENVRAM by function call.
 *
 * This function will trigger a deletion of ENVRAM. Eep_EraseEnvRam cooperates with initialization
 * process Eep_EnvRam_Proc_Ini. Eep_EraseEnvRam will prepare a deletion by calling software reset.
 * After the software reset Eep_EnvRam_Proc_Ini will erase contents of ENVRAM (contents of ENVRAM
 * will be initialized with 0). Saved (previous and old) data of ENVRAM in a memory media will not
 * be used any longer. Eep_EnvRamInvld will be set to 1 and Eep_EnvRamHist will be set to 0.
 *
 * \param          none
 * \return         none
 ***************************************************************************************************
 */
void Eep_EraseEnvRam(void)
{
    /* Set marker to indicate that deletion should be started */
    Eep_EnvRamInit_e = EEP_ENVRAM_CLEAR_REQUEST;

    /* Generate Reset */
    /* MISRA RULE 10.1 VIOLATION: argument in reset should be changed to enum */
    rba_Reset_Request(RBA_RESET_EEP_FIRSTINIT_GRP_E,
                      RBA_RESET_SWRST_EEPACTFIRSTINIT_E,
                      0xffff
                     );
}

/**
 ***************************************************************************************************
 * Contents of ENVRAM in memory media will be marked as invalid, a deletion in ini task
 * is triggered
 *
 * Eep_TrigEraseEnvRam will invalidate an internal marker in memory media which causes a deletion
 * of the ENVRAM during next ini task. This function cooperates with initialization process
 * Eep_EnvRam_Proc_Ini.
 * This functionality is needed, if program or data of the ECU will be re-programmed (using CB) and
 * after that a deletion of contents of ENVRAM must be done. A deletion of ENVRAM must be triggered
 * before a re-programming is started because a deletion of the ENVRAM can only be executed in the
 * ini task and in ini task EEP perhaps can't recognize that a re-programming was executed.
 *
 * Order of events to re-program ECU and delete contents of ENVRAM afterwards:
 * - Call Eep_TrigEraseEnvRam as often as needed (in background task)
 * - Start re-programming of the ECU (probably using CB)
 * - Trigger a reset after re-programming (This reset must delete contents of protected RAM)
 * - Process Eep_EnvRam_Proc_Ini will delete contents of ENVARM (inside RAM)
 *   Eep_EnvRamInvld will be set to 1 and Eep_EnvRamHist will be set to 0
 *
 * \param   none
 *
 * \return  Possible return values
 * \retval  FALSE   Functionality was not finished, call function once again
 * \retval  TRUE    Functionality was finished (or there was an internal error)
 *                  Function should not be called again, re-programming can be started
 ***************************************************************************************************
 */
boolean Eep_TrigEraseEnvRam(void)
{
    uint32 stRetVal_u = FALSE;

    /* Check if a writing cycle is active */
    if (Eep_EnvRam_stInternal_u8 == FALSE)
    {
        if (EEP_WRITE_I_ACCEPTED == Eep_PlaceOrder(EEP_ENVRAM, NULL_PTR, &Eep_OrderStat_u8, EEP_MODE_INVALIDATE))
        {
            Eep_EnvRam_stInternal_u8 = TRUE;
        }
    }
    else
    {
        /* Wait until order is finished */
        if (Eep_OrderStat_u8 != EEP_ORDSTAT_I_PENDING)
        {
            stRetVal_u = TRUE;
            Eep_EnvRam_stInternal_u8 = FALSE;
        }
    }
    return (boolean)stRetVal_u;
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
