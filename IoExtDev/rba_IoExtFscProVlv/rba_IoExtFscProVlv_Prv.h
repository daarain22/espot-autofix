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

#ifndef RBA_IOEXTFSCPROVLV_PRV_H
#define RBA_IOEXTFSCPROVLV_PRV_H

#ifdef RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE

#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
    #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR major version undefined or mismatched"
    #endif
    #if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION))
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
    RBA_IOEXTFSCPROVLV_SPIMETH_FREE,
    RBA_IOEXTFSCPROVLV_SPIMETH_BUSY
} rba_IoExtFscProVlv_xMethodStatus_ten;

/* Enum for the init status */
typedef enum
{
    RBA_IOEXTFSCPROVLV_STATE_POWER_ON    = 0,
    RBA_IOEXTFSCPROVLV_STATE_INIT_DONE   = 1,
    RBA_IOEXTFSCPROVLV_STATE_DEACTIVATED = 2,
    RBA_IOEXTFSCPROVLV_STATE_READY       = 3
} rba_IoExtFscProVlv_xInitStatus_ten;

/* Enum for internal error bit mask, max position 31 */
typedef enum
{
    RBA_IOEXTFSCPROVLV_ERRFIELD_MODULE_DEACTIVATED  = 0,
    RBA_IOEXTFSCPROVLV_ERRFIELD_INIT_FAILED         = 1,
    RBA_IOEXTFSCPROVLV_ERRFIELD_INI_TIMING          = 2,
    RBA_IOEXTFSCPROVLV_ERRFIELD_PROC_INI_MISSING    = 3,
    RBA_IOEXTFSCPROVLV_ERRFIELD_SYNC_TASK_TOO_EARLY = 4,
    RBA_IOEXTFSCPROVLV_ERRFIELD_PBS_INIT_MISSING    = 5,
    RBA_IOEXTFSCPROVLV_ERRFIELD_MAX                 = 31
} rba_IoExtFscProVlv_xErrfieldPos_ten;

/* Struct for handling of internal measurement buffers */
typedef struct
{
    rba_IoExtFscProVlv_MeasmtInt_tst    Data_st;
    boolean                             stNewData_b;
} rba_IoExtFscProVlv_MeasmtHndlr_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
extern rba_IoExtFscProVlv_MeasmtHndlr_tst rba_IoExtFscProVlv_MeasmtHndlr_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"
extern uint16 rba_IoExtFscProVlv_xStatusReg_au16[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern uint16 rba_IoExtFscProVlv_xParaVar_au16[RBA_IOEXTFSCPROVLV_NUM_PARA_CVAR];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscProVlv_MemMap.h"
extern uint32 rba_IoExtFscProVlv_stDiagTst_u32[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern uint32 rba_IoExtFscProVlv_stCommErrSig_au32[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern uint32 rba_IoExtFscProVlv_xErrorfield_u32;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
extern rba_IoExtFscProVlv_xInitStatus_ten rba_IoExtFscProVlv_xInitStatus_en;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"


#define RBA_IOEXTFSCPROVLV_START_SEC_CONST_16
#include "rba_IoExtFscProVlv_MemMap.h"
extern const uint16 rba_IoExtFscProVlv_xParaConst_cau16[RBA_IOEXTFSCPROVLV_NUM_PARA_CONST];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_CONST_16
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_CONST_32
#include "rba_IoExtFscProVlv_MemMap.h"
extern const rba_IoExtFscProVlv_ParaCbk_tpfct rba_IoExtFscProVlv_ParaCbk_capfct[RBA_IOEXTFSCPROVLV_NUM_PARA_CBK];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_CONST_32
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
extern const rba_IoExtFscProVlv_CnvnRule_tst rba_IoExtFscProVlv_CnvnRule_cast[RBA_IOEXTFSCPROVLV_NUM_CNVN_RULE];
extern const rba_IoExtFscProVlv_ParaInfo_tst rba_IoExtFscProVlv_ParaInfo_cast[RBA_IOEXTFSCPROVLV_NUM_PARA_INFO];
extern const rba_IoExtFscProVlv_ConfigAry_tst rba_IoExtFscProVlv_ConfigAry_cast[RBA_IOEXTFSCPROVLV_NUM_CONFIGSET];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"


#define RBA_IOEXTFSCPROVLV_START_SEC_PBS_CLEARED_8
#include "rba_IoExtFscProVlv_MemMap.h"
extern uint8 rba_IoExtFscProVlv_numSig_u8;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_PBS_CLEARED_8
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
extern const rba_IoExtFscProVlv_SignalInfo_tst * rba_IoExtFscProVlv_SignalInfo_pcast;
extern const uint8 * rba_IoExtFscProVlv_idxSignalAlias_pcau8;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"

/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

/* Cyclically called function to fetch measurement data */
extern void rba_IoExtFscProVlv_GetMeasmt   (uint8 idxSig_u8);

/* Conversion functions */
extern uint16 rba_IoExtFscProVlv_Phys2Int  (sint32 xPhysVal_s32, const rba_IoExtFscProVlv_CnvnRule_tst * CnvnRule_pcst);
extern sint32 rba_IoExtFscProVlv_Int2Phys  (uint16 xIntVal_u16,  const rba_IoExtFscProVlv_CnvnRule_tst * CnvnRule_pcst);
extern void rba_IoExtFscProVlv_DSetInt2Phys(uint8 idxSig_u8,
                                            const rba_IoExtFscProVlv_DSetInt_tst* xDSetInt_pcst,
                                            rba_IoExtFscProVlv_DSetPhys_tst* xDSetPhys_pst);
extern void rba_IoExtFscProVlv_DSetPhys2Int(uint8 idxSig_u8,
                                            const rba_IoExtFscProVlv_DSetPhys_tst* xDSetPhys_pcst,
                                            rba_IoExtFscProVlv_DSetInt_tst* xDSetInt_pst);
extern void rba_IoExtFscProVlv_MeasmtGetPhys(uint8 idxSig_u8, rba_IoExtFscProVlv_EdgeMeasurement_tst * xMeasmtPhys_pst);

/* Generic SPI-callback functions (called by the generated signal specific functions) */
extern void rba_IoExtFscProVlv_SetParaCbk     (uint8 idxSig_u8);
extern void rba_IoExtFscProVlv_GetParaCbk     (uint8 idxSig_u8);
extern void rba_IoExtFscProVlv_SetDSetCbk     (uint8 idxSig_u8);
extern void rba_IoExtFscProVlv_GetDSetCbk     (uint8 idxSig_u8);
extern void rba_IoExtFscProVlv_GetMeasmtCbk   (uint8 idxSig_u8);
extern void rba_IoExtFscProVlv_GetStatusRegCbk(uint8 idxSig_u8);

/*
 ***************************************************************************************************
 * Inline functions
 ***************************************************************************************************
 */

/*!
 **********************************************************************************************************************
 * \brief Set the given bit position / internal error with spin lock
 *
 * \param [in]  xPos_en     Error to be set
 *
 * \return      void
 **********************************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscProVlv_SetInternalError(rba_IoExtFscProVlv_xErrfieldPos_ten xPos_en)
{
    uint32 * xErrorfield_pu32 = &rba_IoExtFscProVlv_xErrorfield_u32;
    uint32 xBitMask_u32 = 1u << xPos_en;
    SchM_Enter_rba_IoExtFscProVlv_InternalError();
    *xErrorfield_pu32 |= xBitMask_u32;
    SchM_Exit_rba_IoExtFscProVlv_InternalError();
}

/*!
 **********************************************************************************************************************
 * \brief Set the given bit position / common error with spin lock
 *
 * \param [in]  idxSig_u32  Signal index
 * \param  [in] xPos_en     Error to be set
 *
 * \return      void
 **********************************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscProVlv_SetCommonError(uint8 idxSig_u8, rba_IoExtFscProVlv_CommonErrors_ten xPos_en)
{
    uint32 * stCommErrSig_pu32 = &(rba_IoExtFscProVlv_stCommErrSig_au32[idxSig_u8]);
    uint32 xBitMask_u32 = 1u << xPos_en;
    SchM_Enter_rba_IoExtFscProVlv_CommonError();
    *stCommErrSig_pu32 |= xBitMask_u32;
    SchM_Exit_rba_IoExtFscProVlv_CommonError();
}

/*!
 **********************************************************************************************************************
 * \brief Get internally used signal index from signal alias index
 *
 * \param [in]  idxSig_u8   Signal index
 *
 * \return      uint8       Internally used signal index
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 rba_IoExtFscProVlv_GetSigIdx(uint8 idxSigAlias_u8)
{
    uint8 idxSig_u8 = 0xFF; /* By default return invalid index */

    /* If the signal alias is valid, get the signal index from the generated array of the active config set */
    if (idxSigAlias_u8 < RBA_IOEXTFSCPROVLV_NUM_SIGALIAS)
    {
        idxSig_u8 = rba_IoExtFscProVlv_idxSignalAlias_pcau8[idxSigAlias_u8];
    }
    return idxSig_u8;
}

/*!
 **********************************************************************************************************************
 * \brief Get pointer to parameter information structure for given signal and parameter
 *
 * \param [in]  idxSig_u8   Signal index
 * \param [in]  idxPara_u8  Parameter index
 *
 * \return      const rba_IoExtFscProVlv_ParaInfo_tst *     Pointer to parameter information structure
 **********************************************************************************************************************
 */
LOCAL_INLINE const rba_IoExtFscProVlv_ParaInfo_tst * rba_IoExtFscProVlv_GetParaInfo(uint8 idxSig_u8, uint8 idxPara_u8)
{
    uint8 idxParaInfo_u8 = 0;   /* Index in parameter information array */

    /* Check if this parameter uses a direct index */
    if (idxPara_u8 < RBA_IOEXTFSCPROVLV_NUM_PARA_IDX_DIRECT)
    {
        /* Direct index: array index = parameter index */
        idxParaInfo_u8 = idxPara_u8;
    }
    else
    {
        /* Indirect index: Get array index from config set specific array of given signal */
        if ((rba_IoExtFscProVlv_SignalInfo_pcast != NULL_PTR)
            &&
            (idxPara_u8 < RBA_IOEXTFSCPROVLV_NUM_PARA_IDX))
        {
            idxParaInfo_u8 = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].
                xIdxIndir_pcau8[idxPara_u8 - RBA_IOEXTFSCPROVLV_NUM_PARA_IDX_DIRECT];
        }
    }

    return &(rba_IoExtFscProVlv_ParaInfo_cast[idxParaInfo_u8]);
}

/*!
 **********************************************************************************************************************
 * \brief Get pointer to conversion rule of given signal and parameter
 *
 * \param [in]  idxSig_u8   Signal index
 * \param [in]  idxPara_u8  Parameter index
 *
 * \return      const rba_IoExtFscProVlv_CnvnRule_tst *     Pointer to conversion rule
 **********************************************************************************************************************
 */
LOCAL_INLINE const rba_IoExtFscProVlv_CnvnRule_tst * rba_IoExtFscProVlv_GetCnvnRule(uint8 idxSig_u8, uint8 idxPara_u8)
{
    return &(rba_IoExtFscProVlv_CnvnRule_cast[rba_IoExtFscProVlv_GetParaInfo(idxSig_u8, idxPara_u8)->xCnvnIdx_u8]);
}

/*!
 **********************************************************************************************************************
 * \brief Check if module is ready for use (init is done completely)
 *
 * \retval E_OK         Module is ready
 * \retval E_NOT_OK     Module is not ready
 **********************************************************************************************************************
 */
LOCAL_INLINE Std_ReturnType rba_IoExtFscProVlv_IsStateReady(void)
{
    Std_ReturnType retValue_u8 = E_OK;

    if(rba_IoExtFscProVlv_xInitStatus_en != RBA_IOEXTFSCPROVLV_STATE_READY)
    {
        retValue_u8 = E_NOT_OK;

        /* set error bitfield */
        rba_IoExtFscProVlv_SetInternalError(RBA_IOEXTFSCPROVLV_ERRFIELD_PROC_INI_MISSING);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                               RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                               RBA_IOEXTFSCPROVLV_SERVICE_ID_INIT,
                               RBA_IOEXTFSCPROVLV_DET_ID_PROC_INI_MISSING);
#endif
    }

    return retValue_u8;
}

/*!
 **********************************************************************************************************************
 * \brief Check if post build config set was selected since startup
 *
 * \retval E_OK         Post build config set was selected
 * \retval E_NOT_OK     Post build config set was not selected
 **********************************************************************************************************************
 */
LOCAL_INLINE Std_ReturnType rba_IoExtFscProVlv_IsStateInitDone(void)
{
    Std_ReturnType retValue_u8 = E_OK;

    if(rba_IoExtFscProVlv_xInitStatus_en != RBA_IOEXTFSCPROVLV_STATE_INIT_DONE)
    {
        retValue_u8 = E_NOT_OK;

        /* set error bitfield */
        rba_IoExtFscProVlv_SetInternalError(RBA_IOEXTFSCPROVLV_ERRFIELD_PBS_INIT_MISSING);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                               RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                               RBA_IOEXTFSCPROVLV_SERVICE_ID_INIT,
                               RBA_IOEXTFSCPROVLV_DET_ID_PBS_INIT_MISSING);
#endif
    }

    return retValue_u8;
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
#endif /* RBA_IOEXTFSCPROVLV_PRV_H */
