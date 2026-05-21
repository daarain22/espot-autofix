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

#ifndef RBA_IOEXTFSCHLFBR_PRV_H
#define RBA_IOEXTFSCHLFBR_PRV_H

/*
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
*/

#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

#if(RBA_IOEXTFSCHLFBR_CFG_DEV_ERROR_DETECT == STD_ON)

#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#endif /* RBA_IOEXTFSCHLFBR_CFG_DEV_ERROR_DETECT */

#include "rba_IoExtFscHlfBr_Cfg_SchM.h"
/*
 *********************************************************************************************************************
 * Defines/Macros
 *********************************************************************************************************************
*/

#if(RBA_IOEXTFSCHLFBR_CFG_DEV_ERROR_DETECT == STD_ON)

#define RBA_IOEXTFSCHLFBR_REPORTERROR(serviceId,errorId) (void) Det_ReportError(RBA_IOEXTFSCHLFBR_MODULE_ID,  \
                                                                                RBA_IOEXTFSCHLFBR_INSTANCE_ID,\
                                                                                serviceId,                    \
                                                                                errorId)

#else

#define RBA_IOEXTFSCHLFBR_REPORTERROR(serviceId,errorId)

#endif /* RBA_IOEXTFSCHLFBR_CFG_DEV_ERROR_DETECT */

#define RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0            0x0000u
#define RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100          0x8000u

/* Tested flag and error defines have to be in sync with microcode definition of these flags                          */
/* Stage specific faults                                                                                              */
#define RBA_IOEXTFSCHLFBR_SRB_STGSCBFAULT_MSK       (1uL << 0u)
#define RBA_IOEXTFSCHLFBR_SRB_STGSCGFAULT_MSK       (1uL << 1u)
#define RBA_IOEXTFSCHLFBR_SRB_STGSCLFAULT_MSK       (1uL << 2u)
#define RBA_IOEXTFSCHLFBR_SRB_STGOLFAULT_MSK        (1uL << 3u)


/* Stage specific tested information                                                                                  */
#define RBA_IOEXTFSCHLFBR_SRB_STGSCBTST_MSK         (1uL << 8u)
#define RBA_IOEXTFSCHLFBR_SRB_STGSCGTST_MSK         (1uL << 9u)
#define RBA_IOEXTFSCHLFBR_SRB_STGSCLTST_MSK         (1uL << 10u)
/* Placeholder for OL TST bit                                                                                         */
#define RBA_IOEXTFSCHLFBR_SRB_STGIDLETST_MSK        (1uL << 12u)
#define RBA_IOEXTFSCHLFBR_SRB_STGADTST_MSK          (1uL << 13u)




#if(RBA_IOEXTFSCHLFBR_CFG_DIAG_API == STD_ON)

/* Error mask defines if diagnosis API is used                                                                        */
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_SCB_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_ERR_SCB_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_SCG_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_ERR_SCG_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_SCLA_MSK         (1uL << RBA_IODIAGHLFBR_DIAGINFO_ERR_SCLA_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_OL_MSK           (1uL << RBA_IODIAGHLFBR_DIAGINFO_ERR_OL_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_COM_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_ERR_COM_BP)

/* Tested flag mask defines if diagnosis API is used                                                                  */
#define RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK           (1uL << RBA_IODIAGHLFBR_DIAGINFO_TF_SCB_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK           (1uL << RBA_IODIAGHLFBR_DIAGINFO_TF_SCG_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_TF_SCLA_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_TF_SCLA_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_TF_OL_MSK            (1uL << RBA_IODIAGHLFBR_DIAGINFO_TF_OL_BP)

/* Misc mask defines if diagnosis API is used                                                                         */
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_CL_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_INFO_CL_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_CR_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_INFO_CR_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_TW_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_INFO_TW_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_SWOFF_ABORT_MSK      (1uL << RBA_IODIAGHLFBR_DIAGINFO_SWOFF_ABORT_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_SWOFF_REQ_MSK        (1uL << RBA_IODIAGHLFBR_DIAGINFO_SWOFF_REQ_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_ABORT_MSK        (1uL << RBA_IODIAGHLFBR_DIAGINFO_TST_ABORT_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_REQ_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_TST_REQ_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_RUN_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_TST_RUN_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_FIN_MSK          (1uL << RBA_IODIAGHLFBR_DIAGINFO_TST_FIN_BP)
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_NEW_MSK         (1uL << RBA_IODIAGHLFBR_DIAGINFO_NEW_BP)

#else

/* Error mask defines if diagnosis API is used                                                                        */
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_SCB_MSK          (0x00000001u)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_SCG_MSK          (0x00000002u)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_SCLA_MSK         (0x00000004u)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_OL_MSK           (0x00000008u)
#define RBA_IOEXTFSCHLFBR_DIAG_ERR_COM_MSK          (0x00000040u)

/* Tested flag mask defines if diagnosis API is used                                                                  */
#define RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK           (0x00010000u)
#define RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK           (0x00020000u)
#define RBA_IOEXTFSCHLFBR_DIAG_TF_SCLA_MSK          (0x00040000u)
#define RBA_IOEXTFSCHLFBR_DIAG_TF_OL_MSK            (0x00080000u)

/* Misc mask defines if diagnosis API is used                                                                         */
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_CL_MSK          (0x00000100u)
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_CR_MSK          (0x00000200u)
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_TW_MSK          (0x00000400u)
#define RBA_IOEXTFSCHLFBR_DIAG_SWOFF_ABORT_MSK      (0x02000000u)
#define RBA_IOEXTFSCHLFBR_DIAG_SWOFF_REQ_MSK        (0x04000000u)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_ABORT_MSK        (0x08000000u)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_REQ_MSK          (0x10000000u)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_RUN_MSK          (0x20000000u)
#define RBA_IOEXTFSCHLFBR_DIAG_TST_FIN_MSK          (0x40000000u)
#define RBA_IOEXTFSCHLFBR_DIAG_INFO_NEW_MSK         (0x80000000u)

#endif /* RBA_IOEXTFSCHLFBR_CFG_DIAG_API */

/* Bitmasks for internal handling of test pulses                                                                      */
#define RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_ABORT_MSK    (0x08u)
#define RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_REQ_MSK      (0x10u)
#define RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK      (0x20u)
#define RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_FIN_MSK      (0x40u)

/* Test pulse state information of HlfBr signal (only internally used)                                                */
#define RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_REQ_MSK   (0x01u)
#define RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK   (0x02u)

#define RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK          (0x80u)

#define RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_REQ_MSK    (0x02u)
#define RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_ABORT_MSK  (0x04u)

#define RBA_IOEXTFSCHLFBR_PRV_DIAG_RESETONREAD_MSK  (RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK       | \
                                                     RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_ABORT_MSK | \
                                                     RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_FIN_MSK   | \
                                                     RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_ABORT_MSK)

#define RBA_IOEXTFSCHLFBR_PRV_DIAG_SHIFT            (24u)

/* Predefined bitmask to set tested flags according to tested information                                             */
#define RBA_IOEXTFSCHLFBR_DIAG_STGIDLETST_MSK       (RBA_IOEXTFSCHLFBR_DIAG_TF_OL_MSK  | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK)

#define RBA_IOEXTFSCHLFBR_DIAG_STGFWTST_MSK         (RBA_IOEXTFSCHLFBR_DIAG_TF_OL_MSK)

#define RBA_IOEXTFSCHLFBR_DIAG_STGADTST_MSK         (RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCLA_MSK)

#define RBA_IOEXTFSCHLFBR_DIAG_CENIDLETST_MSK       (RBA_IOEXTFSCHLFBR_DIAG_TF_OL_MSK  | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK)

#define RBA_IOEXTFSCHLFBR_DIAG_CENFWTST_MSK         (RBA_IOEXTFSCHLFBR_DIAG_TF_OL_MSK)

#define RBA_IOEXTFSCHLFBR_DIAG_CENADTST_MSK         (RBA_IOEXTFSCHLFBR_DIAG_TF_SCB_MSK | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCG_MSK | \
                                                     RBA_IOEXTFSCHLFBR_DIAG_TF_SCLA_MSK)

/*
 *********************************************************************************************************************
 * Type definitions
 *********************************************************************************************************************
*/

typedef enum
{
    RBA_IOEXTFSCHLFBR_PRV_STDRIVER_UNINIT = 0,   /* Driver uninitialized                                              */
    RBA_IOEXTFSCHLFBR_PRV_STDRIVER_INIT,         /* Post build initialization successfully done                       */
    RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN           /* Total init phase successfully done                                */
} rba_IoExtFscHlfBr_stDriver_ten;

/*
 *********************************************************************************************************************
 * Variables
 *********************************************************************************************************************
*/

#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Variable containing the internal driver state                                                                      */
extern rba_IoExtFscHlfBr_stDriver_ten   rba_IoExtFscHlfBr_Prv_stDriver_en;

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Variable which points to the selected post-build configuration set                                                 */
extern const rba_IoExtFscHlfBr_PbConfig_tst *   rba_IoExtFscHlfBr_Prv_PbConfig_pcst;

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

extern uint8 rba_IoExtFscHlfBr_Prv_xTstHlfBrServed_u8;

extern uint8 rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[RBA_IOEXTFSCHLFBR_MAX_SIGHLFBR];

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_CLEARED_16
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

extern uint16 rba_IoExtFscHlfBr_Prv_xTstStartLoop_u16;

extern uint16 rba_IoExtFscHlfBr_Prv_xNumTstReq_u16;

extern uint16 rba_IoExtFscHlfBr_Prv_xTstSigServed_u16;

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_CLEARED_16
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/*
 *********************************************************************************************************************
 * Extern declarations
 *********************************************************************************************************************
*/

#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Callback function for cyclic process to process received data                                                      */
extern void rba_IoExtFscHlfBr_ProcCbk(const uint16 idSubSignal_cu16);

extern void rba_IoExtFscHlfBr_PwmCbk(const uint16 idSubSignal_cu16);

extern void rba_IoExtFscHlfBr_ActuationCbk(const uint16 idSubSignal_cu16);

extern Std_ReturnType rba_IoExtFscHlfBr_TstPls(void);

extern void rba_IoExtFscHlfBr_AbortSwtOffModeDiag(const uint16 idxSigPb_cu16);

extern void rba_IoExtFscHlfBr_TstPlsActive(void);

extern void rba_IoExtFscHlfBr_TstPlsIdle(void);

extern void rba_IoExtFscHlfBr_TstPlsEnd(void);

extern void rba_IoExtFscHlfBr_TstPlsRestore(void);

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */

#endif /* RBA_IOEXTFSCHLFBR_PRV_H */
