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

/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "rba_BswSrv.h"
#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) && !defined(RBA_BSWSRV_CFG_HSM_CORE)
#include "Mcu.h"
#include "rba_MemLay.h"
#include "rba_BswSrv_Prv.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */


/*
 *********************************************************************
 * Variables
 *********************************************************************
 */


/*
 *********************************************************************
 * Functions
 *********************************************************************
 */

#define RBA_BSWSRV_START_SEC_CODE
#include "rba_BswSrv_MemMap.h"

/**
 ***********************************************************************************************************************
 * TerminateAllCoreLocks - release all active spinlocks of current core
 *
 * To be called by OS if current application is terminated
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_BswSrv_TerminateAllCoreLocks(void)
{
    uint32 PhysCore_u32 = rba_BswSrv_GetPhysCore(); /* 0..3 */
    #ifdef RBA_MEMLAY_DATA_RAM_ALL
    rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
    #else
    rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[PhysCore_u32];
    #endif

    /* locks are only implemented, if there is more than one core */
    #if (RBA_BSWSRV_NUM_USED_CORE > 1)
    {
        rba_BswSrv_Lock_to* ActiveNonestLock_pst;
        
        /* terminate "nonest" lock of current core, if available */
        ActiveNonestLock_pst = CoreData_pst->ActiveNonestLock_vpst;
        if(ActiveNonestLock_pst != NULL_PTR)
        {
            #if defined(RBA_BSWSRV_PRV_C_LOCK)
            {
                volatile uint8* LockCurrentCore_pvu8 = ((volatile uint8*)ActiveNonestLock_pst) + PhysCore_u32;
                *LockCurrentCore_pvu8 = 0;
            }
            #else
            {
                ActiveNonestLock_pst->Prv_CoreLock_vu32 = 0;
            }
            #endif
            CoreData_pst->ActiveNonestLock_vpst = NULL_PTR;
        }

        /* terminate "common" lock of current core */
        #if defined(RBA_BSWSRV_PRV_C_LOCK)
        {
            volatile uint8* LockCurrentCore_pvu8 = ((volatile uint8*)&rba_BswSrv_LockCommon_st) + PhysCore_u32;
            *LockCurrentCore_pvu8 = 0;
        }
        #else
        if((rba_BswSrv_LockCommon_st.Prv_CoreLock_vu32 & 0xFFu) == (PhysCore_u32 + 1u))
        {
            rba_BswSrv_LockCommon_st.Prv_CoreLock_vu32 = 0;
        }
        #endif

        /* terminate "low prio" lock of current core */
        #if defined(RBA_BSWSRV_PRV_C_LOCK)
        {
            volatile uint8* LockCurrentCore_pvu8 = ((volatile uint8*)&rba_BswSrv_LockLowPrio_st) + PhysCore_u32;
            *LockCurrentCore_pvu8 = 0;
        }
        #else
        if((rba_BswSrv_LockLowPrio_st.Prv_CoreLock_vu32 & 0xFFu) == (PhysCore_u32 + 1u))
        {
            rba_BswSrv_LockLowPrio_st.Prv_CoreLock_vu32 = 0;
        }
        #endif
    }
    #endif
    
    /* reset interrupt depth counter of current core. OS is responsible for enabling interrupts again */
    CoreData_pst->ctIntSuspLvl_u8 = 0;
    CoreData_pst->ctLowPrioIntSuspLvl_u8 = 0;
}

#define RBA_BSWSRV_STOP_SEC_CODE
#include "rba_BswSrv_MemMap.h"

/* end #if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) && !defined(RBA_BSWSRV_CFG_HSM_CORE) */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
