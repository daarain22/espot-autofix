/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

#ifndef RBA_IOEXTFSCINJS_PRV_H
#define RBA_IOEXTFSCINJS_PRV_H

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE

#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
    #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR major version undefined or mismatched"
    #endif
    #if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR minor version undefined or mismatched"
    #endif
#endif

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/* Enum for the status of an SPI-method */
typedef enum
{
    RBA_IOEXTFSCINJS_SPIGETREQ_FREE,
    RBA_IOEXTFSCINJS_SPIGETREQ_BUSY
} rba_IoExtFscInjS_xMethodStatus_ten;

/* Enum for the init status */
typedef enum
{
    RBA_IOEXTFSCINJS_STATE_POWER_ON    = 0,
    RBA_IOEXTFSCINJS_STATE_INIT_DONE   = 1,
    RBA_IOEXTFSCINJS_STATE_DEACTIVATED = 2,
    RBA_IOEXTFSCINJS_STATE_READY       = 3
} rba_IoExtFscInjS_xInitStatus_ten;

/* Enum for internal error bit mask, max position 31 */
typedef enum
{
    RBA_IOEXTFSCINJS_ERRFIELD_MODULE_DEACTIVATED   = 0,
    RBA_IOEXTFSCINJS_ERRFIELD_INIT_FAILED          = 1,
    RBA_IOEXTFSCINJS_ERRFIELD_INI_TIMING           = 2,
    RBA_IOEXTFSCINJS_ERRFIELD_PROC_INI_MISSING     = 3,
    RBA_IOEXTFSCINJS_ERRFIELD_SYNC_TASK_TOO_EARLY  = 4,
    RBA_IOEXTFSCINJS_ERRFIELD_PBS_INIT_MISSING     = 5,
    RBA_IOEXTFSCINJS_ERRFIELD_MAX                  = 31
} rba_IoExtFscInjS_xErrfieldPos_ten;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"
extern uint32 rba_IoExtFscInjS_stCommErrDev_au32[RBA_IOEXTFSCINJS_MAX_DEVS];
extern uint32 rba_IoExtFscInjS_xErrorfield_u32;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
extern rba_IoExtFscInjS_xInitStatus_ten rba_IoExtFscInjS_xInitStatus_en;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Diagnosis
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"
extern uint32 rba_IoExtFscInjS_stDiagAct_u32;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Function prototypes / Inline functions
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"
extern Std_ReturnType rba_IoExtFscInjS_UpdateDiagnosis(uint8 idxBank_u8);
#define RBA_IOEXTFSCINJS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
extern uint16 rba_IoExtFscInjS_Phys2Hex(     rba_IoExtFscInjS_xUnit_ten unit_en, sint32 physVal_s32);

extern sint32 rba_IoExtFscInjS_Hex2Phys(     rba_IoExtFscInjS_xUnit_ten unit_en, uint16 codeval_u16);

extern Std_ReturnType rba_IoExtFscInjS_CompDSetHex( const rba_IoExtFscInjS_xDatasetHex_tst*  dsethex1_pstr,
                                                    const rba_IoExtFscInjS_xDatasetHex_tst*  dsethex2_pstr);

extern void rba_IoExtFscInjS_DSetPhys2Hex(   const rba_IoExtFscInjS_xDatasetPhys_tst* dsetphys_pstr,
                                             rba_IoExtFscInjS_xDatasetHex_tst*        dsethex_pstr);

extern void rba_IoExtFscInjS_DSetHex2Phys(   const rba_IoExtFscInjS_xDatasetHex_tst*  dsethex_pstr,
                                             rba_IoExtFscInjS_xDatasetPhys_tst*       dsetphys_pstr);

LOCAL_INLINE void rba_IoExtFscInjS_SetInternalError (rba_IoExtFscInjS_xErrfieldPos_ten xPos_en);

/*!
 ***************************************************************************************************
 * \brief Check if module is ready for use (init is done completely)
 *
 * \retval E_OK         Module is ready
 * \retval E_NOT_OK     Module is not ready
 ***************************************************************************************************
 */
LOCAL_INLINE Std_ReturnType rba_IoExtFscInjS_IsStateReady (void)
{
    Std_ReturnType retValue_u8 = E_OK;

    if ( RBA_IOEXTFSCINJS_STATE_READY != rba_IoExtFscInjS_xInitStatus_en )
    {
        retValue_u8 = E_NOT_OK;

        /* set error bitfield */
        rba_IoExtFscInjS_SetInternalError ( RBA_IOEXTFSCINJS_ERRFIELD_PROC_INI_MISSING );
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                               RBA_IOEXTFSCINJS_SERVICE_ID_INIT, RBA_IOEXTFSCINJS_DET_ID_PROC_INI_MISSING);
#endif
    }

    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Check if post build config set was selected since startup
 *
 * \retval E_OK         Post build config set was selected
 * \retval E_NOT_OK     Post build config set was not selected
 ***************************************************************************************************
 */
LOCAL_INLINE Std_ReturnType rba_IoExtFscInjS_IsStateInitDone (void)
{
    Std_ReturnType retValue_u8 = E_OK;

    if ( RBA_IOEXTFSCINJS_STATE_INIT_DONE != rba_IoExtFscInjS_xInitStatus_en )
    {
        retValue_u8 = E_NOT_OK;

        /* set error bitfield */
        rba_IoExtFscInjS_SetInternalError ( RBA_IOEXTFSCINJS_ERRFIELD_PBS_INIT_MISSING );
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                               RBA_IOEXTFSCINJS_SERVICE_ID_INIT, RBA_IOEXTFSCINJS_DET_ID_PBS_INIT_MISSING);
#endif
    }

    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Set the given bit position / internal error with spin lock
 *
 * \param           xPos_en      error to be set
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscInjS_SetInternalError (rba_IoExtFscInjS_xErrfieldPos_ten xPos_en)
{
    SchM_Enter_rba_IoExtFscInjS_InternalError();
    rba_IoExtFscInjS_xErrorfield_u32 |= (1uL << ((uint8) xPos_en));
    SchM_Exit_rba_IoExtFscInjS_InternalError();
}

/*!
 ***************************************************************************************************
 * \brief Set the given bit position / common error with spin lock
 *
 * \param           idxDev_u32          device index
 * \param           commonError_en      error to be set
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscInjS_SetCommonError( uint32 idxDev_u32, rba_IoExtFscInjS_commonErrors_ten commonError_en )
{
    SchM_Enter_rba_IoExtFscInjS_CommonError();
    rba_IoExtFscInjS_stCommErrDev_au32[idxDev_u32] |= (1uL << ((uint8) commonError_en));
    SchM_Exit_rba_IoExtFscInjS_CommonError();
}

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */
#endif /* RBA_IOEXTFSCINJS_PRV_H */

/*! @} */
