/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _DSMDUR_PROT_H
#define _DSMDUR_PROT_H


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* counter events */
#define DSMDUR_NO_EVNT           (0x00u)
#define DSMDUR_DIST_EVNT         (0x01u)
#define DSMDUR_TI_EVNT           (0x02u)
#define DSMDUR_WUC_EVNT          (0x04u)
#define DSMDUR_DIST_10M_EVNT     (0x08u)
#define DSMDUR_TI_60SEC_EVNT     (0x10u)

/* bit positions in the enable condition mask */
#define DSMDUR_COND_MIL_ON_MSK     (0x0100u)
/* Bit in condition mask which is always set to enable condition independent counting */
#define DSMDUR_COND_ALWAYS_MSK   0x2000u

/* defines for reset mask */
#define DSMDUR_RST_NO_ENA        0x01u
#define DSMDUR_RST_TRAN_TO_ENA   0x02u
#define DSMDUR_RST_NO_MODE3      0x04u

/* defines for the count event and teh enable and reset and condition for PID21h */
#define DSMDUR_PID21H_ENA_MSK    (DSMDUR_COND_MIL_ON_MSK)
#define DSMDUR_PID21H_EVNT_MSK   (DSMDUR_DIST_10M_EVNT)
#define DSMDUR_PID21H_RST_MSK    (DSMDUR_RST_NO_MODE3 | DSMDUR_RST_TRAN_TO_ENA)

/* defines for the count event for PID31h */
#define DSMDUR_PID31H_EVNT_MSK   (DSMDUR_DIST_10M_EVNT)

/* defines for the count event of PID$4D */
#define DSMDUR_PID4DH_EVNT_MSK   (DSMDUR_TI_60SEC_EVNT)

/* defines for the count event of PID$4E */
#define DSMDUR_PID4EH_EVNT_MSK   (DSMDUR_TI_60SEC_EVNT)
/* counter state definitions */
#define DSMDUR_ST_PASSIV         0u
#define DSMDUR_ST_ENABLED        1u
#define DSMDUR_ST_RESET          2u


/* definition of limit values for the counters */
#define DSMDUR_LIM_GLB           0x7FFFFFFFuL
#define DSMDUR_LIM_DFES          0xFFFFu

/* mask for external reset request */
#define DSMDUR_EXT_RST_REQU_MSK  0x00C0u


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMDur_GetGlbEvntCal(uint idx);
uint DSMDur_GetGlbEnaCal(uint idx);
uint DSMDur_GetGlbRstCal(uint idx);
uint DSMDur_GetDistInc(void);
uint DSMDur_GetTiInc(void);
uint DSMDur_GetDFESEnaCal(uint idx);
uint DSMDur_GetDFESRstCal(uint idx);
uint DSMDur_GetDFESEvntCal(uint idx);


/* LIST_START: Functions must run in context of central cooperative DSM actor! */
void DSMDur_CallDFESCnt(uint stEvnt);
void DSMDur_Init(void);
void DSMDur_ReInit(void);
void DSMDur_DSMClearTaskProc(void);
void DSMDur_Proc (void);
void DSMDur_HandleDFESCnt(uint stEvnt);
void DSMDur_RstDFESCntSel(uint idx);
void DSMDur_Postdrive(void);
/* LIST_END: Functions must run in context of central cooperative DSM actor! */


__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/* _DSMDUR_PROT_H */
#endif
