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
#define RBA_EEPADAPTDGS_START_SEC_CODE_SLOW
#include "rba_EepAdaptDGS_MemMap.h"
/**
 ***************************************************************************************************
 * Eep Main Proc
 *
 * Main process for Eep adapter.
 *
 * \param          none
 * \return         none
 ***************************************************************************************************
 */
void Eep_Main_Proc(void)
{
	/* Look for and execute order fifo entries of layer EEP */
    Eep_OrderFifoProc();
}

/**
 ***************************************************************************************************
 * Monitoring of EEP main state
 *
 * If PostDrive or PreDrive is interrupted by KL15 and no ini task is executed, check and set EEP
 * main state (and Postdrive state) to useful values.
 *
 * \param          none
 * \return         none
 ***************************************************************************************************
 */
void Eep_StateMon_100ms(void)
{
    if (Eep_stMain > EEP_NORMAL_RUN)
	{
        if (Eep_PostDrv_Active_b != FALSE)
		{
            /*
               Eep_PostDrv_Active_b will be set each 10ms by Syc again, this is necessary for the monitoring process in
               100ms raster, because this process resets this variable again. If the variable is now reseted for 2
               100ms raster, all Post-/PreDrive related variables will be reseted again. (Necessary for K15 without
               reset */

            /* if Post-/PreDrive is still active, this variable will be set to TRUE again */
            Eep_PostDrv_Active_b = FALSE;
        }
		else
		{
            Eep_stPostDrv = EEP_POSTDRV_INI;
            /* Return to normal run state */
            Eep_stMain = EEP_NORMAL_RUN;
        }
    }
}
/**
 ***************************************************************************************************
 * E e p _ 1 0 0 m s _ P r o c
 *
 * Process which is used to check in the 100ms task if a new firstinitialization is requested.
 * After the marker was written successfully, a SW-Reset is performed.
 *
 * \param   none
 * \return  none
 ***************************************************************************************************
 */
void Eep_100ms_Proc (void)
{
    static Eep_CheckRestartFirstInit_t xGlobalReInitState_e  = EEP_CHECK_REINIT;
    static uint8  xLastValCW_u8 = EEP_NO_NEW_FIRSTINIT;

    uint8 xReturnVal_u8;


    /** TODO: Trigger first init with application label */
	switch (xGlobalReInitState_e)
	{
		case EEP_CHECK_REINIT:
		{
            /** Fill FactoryData-Block with a pattern to be able to see that this block was generated internal be Eep
              * driver */
            Eep_InitFactoryDataBlock();

			/* Trigger the Initialization */
			if((xLastValCW_u8 == EEP_START_NEW_FIRSTINIT) && (Eep_EnFirstInit_CW == EEP_DO_NEW_FIRST_INIT))
			{
			    xGlobalReInitState_e = EEP_READ_FACTORY_BLOCK;
			}
			else
			{
				xLastValCW_u8 = Eep_EnFirstInit_CW;
			}
			break;
		}


		case EEP_READ_FACTORY_BLOCK:
		{
            xReturnVal_u8 = Eep_Read(EEP_FACTORYDATA, &Eep_FactoryData_s, &Eep_OrderStat_u8);
            if(xReturnVal_u8 == EEP_READ_I_ACCEPTED)
            {
                /* no error occured, check if write was successfull */
                xGlobalReInitState_e = EEP_CHECK_READ_FACTORY_BLOCK;
            }
			break;
		}

		case EEP_CHECK_READ_FACTORY_BLOCK:
		{
            if (Eep_OrderStat_u8 != EEP_ORDSTAT_I_PENDING)
            {
                /** Set Fsw-Marker (Fahrsoftware-Marker) to start Firstinitialization (0xD0D0) and write
                  * FactoryData-Block again. */
                Eep_FactoryData_s.D0D0_au8[0] = 0xD0;
                Eep_FactoryData_s.D0D0_au8[1] = 0xD0;
                xReturnVal_u8 = Eep_Write(EEP_FACTORYDATA, &Eep_FactoryData_s, &Eep_OrderStat_u8);
                if(xReturnVal_u8 == EEP_WRITE_I_ACCEPTED)
                {
                    /* no error occured, check if write was successfull */
                    xGlobalReInitState_e = EEP_CHECK_WRITE;
                }
            }
			break;
		}
		case EEP_CHECK_WRITE:
		{
			if (Eep_OrderStat_u8 != EEP_ORDSTAT_I_PENDING)
			{
				/* Reset after writing first init marker */
                /* MISRA RULE 10.1 VIOLATION: argument in reset should be changed to enum */
		        rba_Reset_Request(RBA_RESET_EEP_ENVRAM_GRP_E,
		                          RBA_RESET_SWRST_EEPACTFIRSTINIT_E,
		                          0xffff
		                         );
                xGlobalReInitState_e = EEP_CHECK_REINIT;
			}
			break;
		}


		default:
		{
			break;
		}
	}

    if (Eep_ClrWrCounter_CW > 0)
    {
        Eep_ctAbsCallWrFkt = 0;
        Eep_ctCallWrFkt    = 0;
        Eep_ctMaxCallWrFkt = 0;
    }

	/* Check EEP main state in case of a change of ECU state: PostDrive/PreDrive -> Drive */
	Eep_StateMon_100ms();

	/* Check if a marker must be written to special block of ENVRAM */
	Eep_EnvRam_100ms();

	#ifdef EEP_USE_EXT_DIAG
	//Eep_ExtBlkDiag_Proc();
	#endif
}
#define RBA_EEPADAPTDGS_STOP_SEC_CODE_SLOW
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
