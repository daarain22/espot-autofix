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

//#include "Wdg.h"
#include "NvM.h"
#include "rba_NvmAdpr.h"
//#include "rba_SyC.h"
/**
 ***************************************************************************************************
 * synchronize API for AUTOSAR NvM_ReadAll()
 *
 * \param   void
 *
 * \return  void
 ***************************************************************************************************
 */
/*void NvM_ReadAll(void)
{
	NvM_ReadAllImpl();
	NvMAdaptDGS_ProcessBlocks();
}
*/
/**
 ***************************************************************************************************
 * synchronize API for AUTOSAR NvM_ReadBlock()
 *
 * \param   NvM_BlockIdType for block id
 * \param   destination buffer for read block
 *
 * \return  Std_ReturnType
 ***************************************************************************************************
 */
/*
Std_ReturnType NvM_ReadBlock(NvM_BlockIdType BlockId, void *NvM_DstPtr)
{
	Std_ReturnType retval=E_NOT_OK;
	retval = NvM_ReadBlockImpl(BlockId, NvM_DstPtr);
	if(retval == E_OK)
	{
		NvMAdaptDGS_ProcessBlocks();
	}
	return retval;
}
*/
/**
 ***************************************************************************************************
 * synchronize API for AUTOSAR NvM_RestoreBlockDefaults()
 *
 * \param   NvM_BlockIdType for block id
 * \param   source buffer for restore block
 *
 * \return  Std_ReturnType
 ***************************************************************************************************
 */
/*
Std_ReturnType NvM_RestoreBlockDefaults(NvM_BlockIdType BlockId, void *NvM_DstPtr)
{
	Std_ReturnType retval=E_NOT_OK;
	retval = NvM_RestoreBlockDefaultsImpl(BlockId, NvM_DstPtr);
	if(retval == E_OK)
	{
		NvMAdaptDGS_ProcessBlocks();
	}
	return retval;
}
*/
/**
 ***************************************************************************************************
 * synchronize API for AUTOSAR NvM_WriteBlock()
 *
 * \param   NvM_BlockIdType for block id
 * \param   destination buffer for write block
 *
 * \return  Std_ReturnType
 ***************************************************************************************************
 */
/*
 Std_ReturnType NvM_WriteBlock(NvM_BlockIdType BlockId, void *NvM_SrcPtr)
{
	Std_ReturnType retval=E_NOT_OK;
	if(CheckWriteAllowed()!= FALSE)
	{
		retval = NvM_WriteBlockImpl(BlockId, NvM_SrcPtr);
		if((retval == E_OK))
		{
			NvMAdaptDGS_ProcessBlocks(TRUE);
		}
	}
	return retval;
}
*/
/**
 ***************************************************************************************************
 * synchronize API for AUTOSAR NvM_InvalidateNvBlock()
 *
 * \param   NvM_BlockIdType for block id
 *
 * \return  Std_ReturnType
 ***************************************************************************************************
 */
/*
Std_ReturnType NvM_InvalidateNvBlock(NvM_BlockIdType BlockId)
{
	Std_ReturnType retval=E_NOT_OK;
	if(CheckWriteAllowed()!= FALSE)
	{
		retval = NvM_InvalidateNvBlockImpl(BlockId);
		if(retval == E_OK)
		{
			NvMAdaptDGS_ProcessBlocks(TRUE);
		}
	}
	return retval;
}
*/
/**
 ***************************************************************************************************
 * synchronize API for AUTOSAR NvM_EraseNvBlock()
 *
 * \param   NvM_BlockIdType for block id
 *
 * \return  Std_ReturnType
 ***************************************************************************************************
 */
/*
Std_ReturnType NvM_EraseNvBlock(NvM_BlockIdType BlockId)
{
	Std_ReturnType retval=E_NOT_OK;
	if(CheckWriteAllowed()!= FALSE)
	{
		retval = NvM_EraseNvBlockImpl(BlockId);
		if(retval == E_OK)
		{
			NvMAdaptDGS_ProcessBlocks();
		}
	}
	return retval;
}
*/
/**
 ***************************************************************************************************
 * synchronize API for AUTOSAR NvM_WriteAll()
 *
 * \param   void
 *
 * \return  void
 ***************************************************************************************************
 */
/*
void NvM_WriteAll(void)
{
	NvM_WriteAllImpl();
	NvMAdaptDGS_ProcessBlocks();
}
*/
/**
 ***************************************************************************************************
 * implementation of NvM_Rb_FirstInitAll()
 *
 * \param   void
 *
 * \return  void
 ***************************************************************************************************
 */
boolean rba_NvmAdpr_FirstInitAll()
{
    NvM_Rb_StatusType stNvM_en;

    NvM_Rb_FirstInitAll();

    do
    {
        NvM_MainFunction();                     // Trigger NvM
        NvM_Rb_GetStatus(&stNvM_en);            // Fetch NvM status
        MemIf_Rb_MainFunction();                // Trigger other Mem-Stack main functions
    }
    while((stNvM_en == NVM_RB_STATUS_BUSY) || (MemIf_Rb_GetStatus() == MEMIF_BUSY));

    return FALSE;
}/**
 ***************************************************************************************************
 * static function to check if the write activity is allowed at the moment: in Init Phase flash can only be written during first initialisation or migration.
 *
 * \param   void
 *
 * \return  boolean
 ***************************************************************************************************
 */
/*
static boolean CheckWriteAllowed(){
	uint8 nrActvSrv;
	boolean flgAllow=FALSE;
	rba_SyC_States_States_ten stSyC;
	stSyC = rba_SyC_States_GetCurrentState();
	switch (stSyC)
	{
		case RBA_SYC_STATES_BOOT:
		case RBA_SYC_STATES_INIT:
			if (NvM_Rb_GetActiveService(&nrActvSrv) == E_OK)
			{
				if ((nrActvSrv == NVM_SERVICE_ID_RB_FIRST_INIT_ALL)||(nrActvSrv == NVM_SERVICE_ID_RB_MIGRATION))//to do: Flag update for Migration
				{
					flgAllow=TRUE;
				}
			}
		break;
		default:
			flgAllow=TRUE;
		break;
	}
	return flgAllow;
}
*/
/**
 ***************************************************************************************************
 * synchronisation handling of NvM in different system phases.
 *
 * \param   boolean
 *
 * \return  void
 ***************************************************************************************************
 */
/*
static void NvMAdaptDGS_ProcessBlocks(boolean WriteAccess)
{
	uint32 wdttype;
	uint16 timeout_org;				// original timeout value in 1ms/bit
	uint16 timeout = 10000U;		//set timeout to 10sek
	Nvm_Rb_StatusType stNvM_en;
	rba_SyC_States_States_ten stSyC;
	stSyC = rba_SyC_States_GetCurrentState();
	switch(stSyC)
	{
		case RBA_SYC_STATES_BOOT:
		case RBA_SYC_STATES_INIT:
		if(WriteAccess)
		{
			#if(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
				timeout_org = rba_WdgJdp_GetHwTimeOut();
			#endif
			#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
				wdttype	= rba_BswSrv_GetPhysCore();
				timeout_org = rba_WdgIfx_GetHwTimeOut(wdttype);
			#endif
				rba_Wdg_SetHwTimeOut(timeout);
		}
			do{
				//WdgIf_Rb_WatchDogHandle(); --> external WDG can only be served during OS running 2ms raster.???????
				NvM_MainFunction();
				MemIf_Rb_MainFunction();
				NvM_Rb_GetStatus(&stNvM_en);
			}
			while(stNvM_en!=NVM_STATUS_IDLE);
		if(WriteAccess)
		{
			rba_Wdg_SetHwTimeout(timeout_org);
		}

		break;
		case RBA_SYC_STATES_SHUTDOWN:
			do{
				rba_SyC_ShutdownServices_CheckWakeup();
				WdgIf_Rb_WatchDogHandle();
				NvM_MainFunction();
				MemIf_Rb_MainFunction();
				NvM_Rb_GetStatus(&stNvM_en);
			}
				while((stNvM_en == NVM_RB_STATUS_BUSY) || (MemIf_Rb_GetStatus() == MEMIF_BUSY));

		break;
		default:
		break;
	}
}
*/

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
