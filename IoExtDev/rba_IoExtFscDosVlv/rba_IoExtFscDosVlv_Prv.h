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
 * \rba_comp rba_IoExtFscDosVlv
 *  @{
 */

#ifndef RBA_IOEXTFSCDOSVLV_PRV_H
#define RBA_IOEXTFSCDOSVLV_PRV_H

#ifdef RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE

#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
    #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR major version undefined or mismatched"
    #endif
    #if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MINOR_VERSION))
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
    RBA_IOEXTFSCDOSVLV_SPIMETH_FREE,
    RBA_IOEXTFSCDOSVLV_SPIMETH_BUSY
} rba_IoExtFscDosVlv_xMethodStatus_ten;

/* Enum for the init status */
typedef enum
{
    RBA_IOEXTFSCDOSVLV_STATE_POWER_ON    = 0,
    RBA_IOEXTFSCDOSVLV_STATE_INIT_DONE   = 1,
    RBA_IOEXTFSCDOSVLV_STATE_DEACTIVATED = 2,
    RBA_IOEXTFSCDOSVLV_STATE_READY       = 3
} rba_IoExtFscDosVlv_xInitStatus_ten;

/* Enum for internal error bit mask, max position 31 */
typedef enum
{
    RBA_IOEXTFSCDOSVLV_ERRFIELD_MODULE_DEACTIVATED   = 0,
    RBA_IOEXTFSCDOSVLV_ERRFIELD_INIT_FAILED          = 1,
    RBA_IOEXTFSCDOSVLV_ERRFIELD_INI_TIMING           = 2,
    RBA_IOEXTFSCDOSVLV_ERRFIELD_PROC_INI_MISSING     = 3,
    RBA_IOEXTFSCDOSVLV_ERRFIELD_SYNC_TASK_TOO_EARLY  = 4,
    RBA_IOEXTFSCDOSVLV_ERRFIELD_PBS_INIT_MISSING     = 5,
    RBA_IOEXTFSCDOSVLV_ERRFIELD_CONV_NOT_SUPPORTED   = 6,
    RBA_IOEXTFSCDOSVLV_ERRFIELD_MAX                  = 31
} rba_IoExtFscDosVlv_xErrfieldPos_ten;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscDosVlv_MemMap.h"
extern uint32 rba_IoExtFscDosVlv_stCommErrDev_au32[RBA_IOEXTFSCDOSVLV_MAX_DEVS];
extern uint32 rba_IoExtFscDosVlv_xErrorfield_u32;
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscDosVlv_MemMap.h"

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"
extern rba_IoExtFscDosVlv_xInitStatus_ten rba_IoExtFscDosVlv_xInitStatus_en;
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"

/*
 ***************************************************************************************************
 * Function prototypes / Inline functions
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

extern Std_ReturnType rba_IoExtFscDosVlv_UpdateDiagnosis ( uint8 idxSig_u8 );

extern uint16 rba_IoExtFscDosVlv_Phys2Hex ( rba_IoExtFscDosVlv_xUnit_ten unit_en, const sint32 physVal_cs32 );

extern sint32 rba_IoExtFscDosVlv_Hex2Phys ( rba_IoExtFscDosVlv_xUnit_ten unit_en, const uint16 codeval_cu16 );

extern Std_ReturnType rba_IoExtFscDosVlv_CompDSetHex ( const rba_IoExtFscDosVlv_xDatasetHex_tst*  xDSetHex1_pst,
                                                       const rba_IoExtFscDosVlv_xDatasetHex_tst*  xDSetHex2_pst );

extern void rba_IoExtFscDosVlv_DSetPhys2Hex ( uint8 idxSig_u8,
                                              const rba_IoExtFscDosVlv_xDatasetPhys_tst* xDSetPhys_pst,
                                              rba_IoExtFscDosVlv_xDatasetHex_tst*        xDSetHex_pst );

extern void rba_IoExtFscDosVlv_DSetHex2Phys ( uint8 idxSig_u8,
                                              const rba_IoExtFscDosVlv_xDatasetHex_tst*  xDSetHex_pst,
                                              rba_IoExtFscDosVlv_xDatasetPhys_tst*       xDSetPhys_pst );

LOCAL_INLINE void rba_IoExtFscDosVlv_SetInternalError ( rba_IoExtFscDosVlv_xErrfieldPos_ten xPos_en );

/*
 ***************************************************************************************************
 * Callbacks / used together with auto generated code, see ..CbkSigX() functions
 ***************************************************************************************************
 */
extern void rba_IoExtFscDosVlv_GetStatusRegCbk  ( uint8 idxSig_u8 );
extern void rba_IoExtFscDosVlv_SetSignalParaCbk ( uint8 idxSig_u8 );
extern void rba_IoExtFscDosVlv_GetSignalParaCbk ( uint8 idxSig_u8 );
extern void rba_IoExtFscDosVlv_SetSignalDSetCbk ( uint8 idxSig_u8 );
extern void rba_IoExtFscDosVlv_GetSignalDSetCbk ( uint8 idxSig_u8 );

/*!
 ***************************************************************************************************
 * \brief Check if module is ready for use (init is done completely)
 *
 * \retval E_OK         Module is ready
 * \retval E_NOT_OK     Module is not ready
 ***************************************************************************************************
 */
LOCAL_INLINE Std_ReturnType rba_IoExtFscDosVlv_IsStateReady (void)
{
    Std_ReturnType retValue_u8 = E_OK;

    if ( RBA_IOEXTFSCDOSVLV_STATE_READY != rba_IoExtFscDosVlv_xInitStatus_en )
    {
        retValue_u8 = E_NOT_OK;

        /* set error bitfield */
        rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_PROC_INI_MISSING );
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_INIT, RBA_IOEXTFSCDOSVLV_DET_ID_PROC_INI_MISSING);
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
LOCAL_INLINE Std_ReturnType rba_IoExtFscDosVlv_IsStateInitDone (void)
{
    Std_ReturnType retValue_u8 = E_OK;

    if ( RBA_IOEXTFSCDOSVLV_STATE_INIT_DONE != rba_IoExtFscDosVlv_xInitStatus_en )
    {
        retValue_u8 = E_NOT_OK;

        /* set error bitfield */
        rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_PBS_INIT_MISSING );
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_INIT, RBA_IOEXTFSCDOSVLV_DET_ID_PBS_INIT_MISSING);
#endif
    }

    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Check if post build config set was selected since startup or ProcIniEnd was called
 *
 * \retval E_OK         Post build config set was selected
 * \retval E_NOT_OK     Post build config set was not selected
 ***************************************************************************************************
 */
LOCAL_INLINE Std_ReturnType rba_IoExtFscDosVlv_IsStateInitDoneOrReady (void)
{
    Std_ReturnType retValue_u8 = E_OK;

    if ( (RBA_IOEXTFSCDOSVLV_STATE_INIT_DONE != rba_IoExtFscDosVlv_xInitStatus_en)
      && (RBA_IOEXTFSCDOSVLV_STATE_READY     != rba_IoExtFscDosVlv_xInitStatus_en) )
    {
        retValue_u8 = E_NOT_OK;

        /* set error bitfield */
        rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_PBS_INIT_MISSING );
        rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_PROC_INI_MISSING );
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_INIT, RBA_IOEXTFSCDOSVLV_DET_ID_PBS_INIT_MISSING);
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_INIT, RBA_IOEXTFSCDOSVLV_DET_ID_PROC_INI_MISSING);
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
LOCAL_INLINE void rba_IoExtFscDosVlv_SetInternalError (rba_IoExtFscDosVlv_xErrfieldPos_ten xPos_en)
{
    SchM_Enter_rba_IoExtFscDosVlv_InternalError();
    rba_IoExtFscDosVlv_xErrorfield_u32 |= (1uL << ((uint8) xPos_en));
    SchM_Exit_rba_IoExtFscDosVlv_InternalError();
}

/*!
 ***************************************************************************************************
 * \brief Set the given bit position / common error with spin lock
 *
 * \param           idxDev_u32          device index
 * \param           commonError_en      error to be set
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscDosVlv_SetCommonError( uint32 idxDev_u32, rba_IoExtFscDosVlv_commonErrors_ten commonError_en )
{
    SchM_Enter_rba_IoExtFscDosVlv_CommonError();
    rba_IoExtFscDosVlv_stCommErrDev_au32[idxDev_u32] |= (1uL << ((uint8) commonError_en));
    SchM_Exit_rba_IoExtFscDosVlv_CommonError();
}

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */
#endif /* RBA_IOEXTFSCDOSVLV_PRV_H */

/*! @} */
