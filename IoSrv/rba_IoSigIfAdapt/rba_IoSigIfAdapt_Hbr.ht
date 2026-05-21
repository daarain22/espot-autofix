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

#ifndef RBA_IOSIGIFADAPT_HBR_H
#define RBA_IOSIGIFADAPT_HBR_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "Std_Types.h"
#include "rba_IoSigIfAdapt_Cfg_Hbr.h"
#if (RBA_IOSIGIFADAPT_CFG_HBR_ACTIVE == STD_ON)
#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigHbr_Types.h"
#include "rba_IoDiagAdapt_Hbr.h"    // Diag API shall be available via hbr.h so header include is needed here!

//---------------------------------------------------------------------------------------------------------------------
// Macros / Defines
//---------------------------------------------------------------------------------------------------------------------

#define HBR_GEI_ERR_SCB1_MSK       RBA_IOSIGHBR_SCB1_MSK
#define HBR_GEI_ERR_SCG1_MSK       RBA_IOSIGHBR_SCG1_MSK
#define HBR_GEI_ERR_SCB2_MSK       RBA_IOSIGHBR_SCB2_MSK
#define HBR_GEI_ERR_SCG2_MSK       RBA_IOSIGHBR_SCG2_MSK
#define HBR_GEI_ERR_SCOL_MSK       RBA_IOSIGHBR_SCOL_MSK
#define HBR_GEI_ERR_OL_MSK         RBA_IOSIGHBR_OL_MSK
#define HBR_GEI_ERR_OT_MSK         RBA_IOSIGHBR_OT_MSK
#define HBR_GEI_ERR_UV_MSK         RBA_IOSIGHBR_UV_MSK
#define HBR_GEI_ERR_CL_MSK         RBA_IOSIGHBR_CL_MSK
#define HBR_GEI_ERR_CR_MSK         RBA_IOSIGHBR_CR_MSK

#define HBR_GEI_ERR_MSK            RBA_IOSIGHBR_ERR_MSK

/* Communication errors */
#define HBR_GEI_ERR_COM_MSK        RBA_IOSIGHBR_COM_MSK

/* Tested flags */
#define HBR_GEI_TF_SCB1_MSK        RBA_IOSIGHBR_GEI_TF_SCB1_MSK
#define HBR_GEI_TF_SCG1_MSK        RBA_IOSIGHBR_GEI_TF_SCG1_MSK
#define HBR_GEI_TF_SCB2_MSK        RBA_IOSIGHBR_GEI_TF_SCB2_MSK
#define HBR_GEI_TF_SCG2_MSK        RBA_IOSIGHBR_GEI_TF_SCG2_MSK
#define HBR_GEI_TF_SCOL_MSK        RBA_IOSIGHBR_GEI_TF_SCOL_MSK
#define HBR_GEI_TF_OL_MSK          RBA_IOSIGHBR_GEI_TF_OL_MSK
#define HBR_GEI_TF_OT_MSK          RBA_IOSIGHBR_GEI_TF_OT_MSK

#define HBR_GEI_TF_MSK             RBA_IOSIGHBR_GEI_TF_MSK

/* SwitchOff Diag bits */
#define HBR_GEI_SWOFF_REQ_MSK      RBA_IOSIGHBR_GEI_SWOFF_REQ_MSK
#define HBR_GEI_SWOFF_ABORT_MSK    RBA_IOSIGHBR_GEI_SWOFF_ABORT_MSK

/* Testimpulse status */
#define HBR_GEI_TST_ABORT_MSK      RBA_IOSIGHBR_GEI_TST_ABORT_MSK
#define HBR_GEI_TST_REQ_MSK        RBA_IOSIGHBR_GEI_TST_REQ_MSK
#define HBR_GEI_TST_RUN_MSK        RBA_IOSIGHBR_GEI_TST_RUN_MSK
#define HBR_GEI_TST_FI_MSK         RBA_IOSIGHBR_GEI_TST_FI_MSK

#define HBR_GEI_TST_MSK            RBA_IOSIGHBR_GEI_TST_MSK

#define HBR_GEI_NEW_MSK            RBA_IOSIGHBR_GEI_NEW_MSK


/* Mask value for Hbr_StSwtOffModeDiag return */
#define HBR_SWTOFFDIAG_OL_MSK      0x01
#define HBR_SWTOFFDIAG_SCG_MSK     0x02
#define HBR_SWTOFFDIAG_SCB_MSK     0x04
#define HBR_SWTOFFDIAG_SCOL_MSK    0x08


//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern boolean Hbr_SwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern boolean Hbr_SwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern boolean Hbr_Mon_SwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern boolean Hbr_Mon_SwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern boolean Hbr_SetOutDtyCyc(rba_IoSigHbr_idSignal_tu16 idSignal_u16, sint16 ratDuty_s16);
extern boolean Hbr_SetOutDtyCycImmediate(rba_IoSigHbr_idSignal_tu16 idSignal_u16, sint16 ratDuty_s16);
extern boolean Hbr_SetOutPeriod(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint32 tiPeriod_u32);
extern boolean Hbr_SetOutPeriodImmediate(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint32 tiPeriod_u32);
extern uint8   Hbr_GetStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16);

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif

#endif
