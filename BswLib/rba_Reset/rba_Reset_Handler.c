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

/**
 *********************************************************************************************************************
 * \moduledescription
 *              reset utilities
 *
 * \scope           API
 *********************************************************************************************************************
 */

/*
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
 */
#include "rba_Reset.h"
#ifdef RBA_RESET_LEGADAPTUSED
#include "reset.h"
#endif
#include "rba_Reset_Prv.h"
#include "rba_MemLay.h"


/*
 *********************************************************************************************************************
 * Variables
 *********************************************************************************************************************
 */

/* pointer to addtional reset information in FIX-RAM */
RBA_MEMLAY_USE_FIRSTAVAILABLE(rba_Reset_AddInfo_tst,*rba_Reset_AddInfo_pst);

/* points to the current reset environment structure */
RBA_MEMLAY_USE_FIRSTAVAILABLE(rba_Reset_Env_tst,*rba_Reset_Env_pst);

/* pointer to ASW configuration */
RBA_MEMLAY_USE_FIRSTAVAILABLE (const rba_Reset_Conf_tst, **rba_Reset_CurConf_ppcst);

/* MISRA RULE , 8.8 VIOLATION: assert to do a compiler break */
/* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! */
/* break compilation when enum size for rba_Reset_Id_ten for ifx is not equal 2 and for jdp not equal 4    */
/* break compilation when enum size for rba_Reset_Grp_ten for ifx is not equal 1 and for jdp not equal 4   */
/* EABI standard defines compiler switch for ifx -> use optimum, due to that 16 bit (id) and 8 bit (grpid) */
/* EABI standard defines compiler switch for jdp -> use 32 bit                                             */
/* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
extern const uint8 static_assertion_IdNotExpectedEnumSize[ (sizeof(rba_Reset_Id_ten) == 2) ? 1 : -1 ];
extern const uint8 static_assertion_GrpNotExpectedEnumSize[ (sizeof(rba_Reset_Grp_ten) == 1) ? 1 : -1 ];
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    extern const uint8 static_assertion_IdNotExpectedEnumSize[ (sizeof(rba_Reset_Id_ten) == 4) ? 1 : -1 ];
    extern const uint8 static_assertion_GrpNotExpectedEnumSize[ (sizeof(rba_Reset_Grp_ten) == 4) ? 1 : -1 ];
#endif



/* variable for spinlock handling */
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == BOOTCTRL)
RBA_BOOTCTRL_USE_FIXRAM(volatile uint32, rba_Reset_ResetLock_u32);
#else
#define RBA_RESET_START_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"
volatile uint32 rba_Reset_ResetLock_u32;
#define RBA_RESET_STOP_SEC_VAR_CLEARED_32
#include "rba_Reset_MemMap.h"
#endif


/* Start MemMap for default code */
#define RBA_RESET_START_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"

#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)
/**
 *********************************************************************************************************************
 * used functions
 *********************************************************************************************************************
 */
/**
 *********************************************************************************************************************
 * rba_Reset_Init - initialisation of the global variables for rba_Reset.
 *
 * This function get the address of the global rba_Reset variables from the infoblock
 * and initialise the global rba_Reset pointers with this values.
 * Also the SWReset configuration of the ASW will be set.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
void rba_Reset_Init(void)
{
    uint32 adInfBlk_u32;
    rba_MemLay_InfoTable_tst *InfTab_EntryPtr_pst;

    adInfBlk_u32 = 0uL;

    /* get the address of the global SWReset environment variable */
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x4u, &InfTab_EntryPtr_pst))
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        adInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;
    }
	else
	{
        rba_Reset_Request(RBA_RESET_GRP_BSW_DEFAULT_E, RBA_RESET_INFOBLK_FAULT, 0uL);
	}
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    rba_Reset_Env_pst = (rba_Reset_Env_tst *)adInfBlk_u32;

    /* get the address of the global Reset configuration */
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 7u, &InfTab_EntryPtr_pst))
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        adInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;
    }
	else
	{
        rba_Reset_Request(RBA_RESET_GRP_BSW_DEFAULT_E, RBA_RESET_INFOBLK_FAULT, 1uL);
	}
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    rba_Reset_CurConf_ppcst = (const rba_Reset_Conf_tst**)adInfBlk_u32;

    /* get the address of the global additional information variable */
    if (E_OK == rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_BOOTCTRL_SUBID, 0x6u, &InfTab_EntryPtr_pst))
    {
        /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
        adInfBlk_u32 = (uint32)InfTab_EntryPtr_pst->adrInfTabCont_pv;
    }
	else
	{
        rba_Reset_Request(RBA_RESET_GRP_BSW_DEFAULT_E, RBA_RESET_INFOBLK_FAULT, 2uL);
	}
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    rba_Reset_AddInfo_pst = (rba_Reset_AddInfo_tst *)adInfBlk_u32;

    /* set the reset configuration from ASW - only when rba_Reset comp is used in ASW -            */
	/* for CB the configuration pointer should not be set, the existing (ASW or SB) should be used */
#if(RBA_MEMLAY_MAKE_ENVIRONMENT == ASW)
    *rba_Reset_CurConf_ppcst = &rba_Reset_Conf_cst;

    /* store complement of lower 16 bit of swreset config pointer in swreset structure */
    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    rba_Reset_Env_pst->ComplConfigPtr_u16 = (uint16)~((uint32)*rba_Reset_CurConf_ppcst);
#endif


#ifdef RBA_RESET_LEGADAPTUSED
    rba_Reset_Adapter();
#endif

}


/**
 *********************************************************************************************************************
 * rba_Reset_SetWdogMarker - This function will set a marker with corresponding complement in the SB-Fix
 *                       RAM.
 *
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
void rba_Reset_SetWdogMarker(void)
{
    if(rba_Reset_AddInfo_pst != NULL_PTR)
    {
        if(rba_Reset_AddInfo_pst->Version_u16 >= 2u)
        {                                                  /* minimum reset version 2 of BootCtrl must be available */
            /* switch off ECU in BootCtrl after next reset */
            rba_Reset_AddInfo_pst->WDTShutOff_u16 = RBA_RESET_WDT_SHUTOFF;
            rba_Reset_AddInfo_pst->WDTShutOffCmpl_u16 = (uint16)~(rba_Reset_AddInfo_pst->WDTShutOff_u16);
        }
    }
}

/**
 *********************************************************************************************************************
 * rba_Reset_SoftResetDetected -
 * This function provides the information, if the last reset was a softreset
 *
 *
 * \param           none
 * \return          bool
 *                  TRUE:   last reset was a softreset
 *                  FALSE:  last reset was no softreset
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
boolean rba_Reset_SoftResetDetected(void)
{
    if(((uint32)rba_Reset_Env_pst->Type_en >= (uint32)RBA_RESET_ASWSFTRIDOFFSET) &&
       ((uint32)rba_Reset_Env_pst->Type_en < (uint32)RBA_RESET_CPU0_TRAPIDOFFSET))
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

/**
 *********************************************************************************************************************
 * rba_Reset_DestroyRstConfPtr -
 * This function destroys the reset configuration pointer and complement.
 * This function is only for CB (CustomerBlock) usage
 * The function is called when the CB jumps to CB programming. After that the complement of the configuration
 * pointer is destroyed, due to that the SB will set the SB reset configuration in case of reset.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
void rba_Reset_DestroyRstConfPtr(void)
{
        rba_Reset_Env_pst->ComplConfigPtr_u16 = 0u;
}

#endif

/**
 *********************************************************************************************************************
 * rba_Reset_GetResetReason -
 * This function returns the current reset id
 *
 *
 * \param           none
 * \return          rba_Reset_Id_ten: current reset id
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
rba_Reset_Id_ten rba_Reset_GetResetReason(void)
{
    return (rba_Reset_Env_pst->Type_en);
}

/**
 *********************************************************************************************************************
 * rba_Reset_GetResetCounter -
 * This function returns the current reset counter
 *
 *
 * \param           none
 * \return          uint8: current reset counter (number of resets since last PowerOn reset)
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
uint8 rba_Reset_GetResetCounter(void)
{
    return (rba_Reset_Env_pst->CntrReset_u8);
}


#define RBA_RESET_STOP_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
