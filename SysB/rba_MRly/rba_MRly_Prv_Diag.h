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
 * @file rba_MRly_Prv_Diag.h
 * @brief Private Header for main relay diagnosis
 */

#ifndef RBA_MRLY_PRV_DIAG_H_
#define RBA_MRLY_PRV_DIAG_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


#include "Std_Types.h"
#include "rba_MRly_Cfg.h"
#include "SchM_rba_MRly.h"
/**
 * @brief State of main relay sticky diagnosis
 */
typedef enum
{
    rba_MRly_Diag_Stk_State_Init_e = 0, //!< StartState
    rba_MRly_Diag_Stk_State_MemoryQueueRequest_e, //!< Trigger NvM_ReadRequest
    rba_MRly_Diag_Stk_State_MemoryWaitRequest_e, //!< ReadNvM
    rba_MRly_Diag_Stk_State_MemoryDefect_e, //!< ReadNvM failed
    rba_MRly_Diag_Stk_State_ReportClearStore_e, //!< DEM Report and store cleared diagnosis information
    rba_MRly_Diag_Stk_State_StorageClearWait_e, //!< Wait until block is written
    rba_MRly_Diag_Stk_State_Idle_e, //!< Wait until control state switches
    rba_MRly_Diag_Stk_State_DiagCycle_Ok_e, //!< Diagnosis in cyclical execution: Ok
    rba_MRly_Diag_Stk_State_DiagCycle_Fault_e, //!< Diagnosis in cyclical execution: Error
    rba_MRly_Diag_Stk_State_DiagCycle_PreFault_e, //!< Diagnosis in cyclical execution: Error debouncing
    rba_MRly_Diag_Stk_State_StorageWait_e, //!< Wait until block is written
    rba_MRly_Diag_Stk_State_Finished_e, //!< PSS diagnosis finished
    rba_MRly_Diag_Stk_State_DiagShDwn_e, //!< Diagnosis preparation in ShutDown
    rba_MRly_Diag_Stk_State_ShDwn_e, //!<Diagnosis in ShutDown
    rba_MRly_Diag_Stk_State_DiagInhibition_e, //!< Diagnosis inhibited
    rba_MRly_Diag_Stk_State_NoDiagnosis_e //!< Diagnosis deactivated
} rba_MRly_Diag_Stk_State_ten;

/*
 ***************************************************************************************************
 * typedefs
 ***************************************************************************************************
 */
/* Union used to ensure that datatype of enum is uint32 always independent of compiler*/

typedef enum
{
    rba_MRly_Diag_TestUninitialized_e = 0,
    rba_MRly_Diag_NotTested_e,
    rba_MRly_Diag_Tested_e
}rba_MRly_Diag_Tested_ten;

typedef union
{
    /* The size of the union is made to 4 bytes irrespective of compiler.*/
    rba_MRly_Diag_Tested_ten Tested_en;
    uint32 Dummy_u32;
}rba_MRly_Diag_Tested_tun;

typedef enum
{
    rba_MRly_Diag_ErrorUninitialized_e = 0,
    rba_MRly_Diag_NoError_e ,
    rba_MRly_Diag_Error_e
}rba_MRly_Diag_Error_ten;

typedef union
{
    /* The size of the union is made to 4 bytes irrespective of compiler.*/
    rba_MRly_Diag_Error_ten Error_en;
    uint32 Dummy_u32;
}rba_MRly_Diag_Error_tun;

typedef struct
{
    rba_MRly_Diag_Tested_tun Tested_u;
    rba_MRly_Diag_Error_tun Error_u;
}
rba_MRly_Diag_NvMBlk_tst;

#endif /*RBA_MRLY_PRV_DIAG_H_ */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/

