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
#ifndef _SYC_POSTDRV_PUB_H
#define _SYC_POSTDRV_PUB_H

/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "rba_OsShell.h"

/**
 ***************************************************************************************************
 * moduledescription
 *          PostDrive control
 *
 * scope    API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* PostDrive states */
#define SYC_POSTDRV_INACTV   0
#define SYC_POSTDRV_DSM_BGN  1
#define SYC_POSTDRV_EEP_BGN  2
#define SYC_POSTDRV_WAIT     3
#define SYC_POSTDRV_NWM      4
#define SYC_POSTDRV_DSM_END  5
#define SYC_POSTDRV_EEP_END  6
#define SYC_POSTDRV_MIN_TIME 7
#define SYC_POSTDRV_DONE     8

/* Conditions for PostDrive finish */
#define SYC_POSTDRV_FIN_NOT         0  /* PostDrive not finished yet        */
#define SYC_POSTDRV_FIN_REGULAR     1  /* PostDrive was finished regularly  */
#define SYC_POSTDRV_FIN_TIMEOUT     2  /* PostDrive was finished by timeout */
#define SYC_POSTDRV_FIN_RESVTIMEOUT 3  /* PostDrive was finished by timeout to consider the */
                                       /* reserved time                                     */

/* PreDrive states*/
/* drive states group */
#define SYC_PREDRV_INI_DRV      0
#define SYC_PREDRV_DONE         1

/* shutdown states group */
/*following defines must be > SYC_PREDRV_DONE */
#define SYC_PREDRV_INI_SHDWN    2
#define SYC_PREDRV_PROLONG      3
#define SYC_PREDRV_NWM          4
#define SYC_PREDRV_EEP          5
#define SYC_PREDRV_DSM          6
#define SYC_PREDRV_MR           7
#define SYC_PREDRV_MOM          8
#define SYC_PREDRV_EXIT         9

/* Conditions for PreDrive finish */
#define SYC_PREDRV_FIN_NOT         0  /* PreDrive not finished yet        */
#define SYC_PREDRV_FIN_REGULAR     1  /* PreDrive was finished regularly  */
#define SYC_PREDRV_FIN_TIMEOUT     2  /* PreDrive was finished by timeout */
#define SYC_PREDRV_FIN_RESVTIMEOUT 3  /* PreDrive was finished by timeout to consider the  reserved time  */

#define SYC_CTIRRSWOFMAXVAL 250

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__syc__LowSpeed__START
extern void  SyC_PostDrv_Proc_Ini(void);
__PRAGMA_USE__CODE__syc__LowSpeed__END

__PRAGMA_USE__CODE__syc__HighSpeed__START
extern void  SyC_PostDrv_Proc_10ms(void);
__PRAGMA_USE__CODE__syc__HighSpeed__END

__PRAGMA_USE__CODE__syc__NormalSpeed__START
extern void  SyC_ShortenPostDrive(void);
extern void SyC_IgnoreNwmPostDrive(void);
void SyC_SetNwmPostDrvFunc(bool (*ptr)(void));
#if (SYC_ENALCYPROLG_SC == 1)
void SyC_WaitPostDrv(void);
#endif
void SyC_CheckCanWakeup(void);
void SyC_SetNwmShutdownFunc (bool (*ptr)(void));
void SyC_SetWakShutdownFunc(bool(*ptr) (void));
void SyC_CopyStates (void);
__PRAGMA_USE__CODE__syc__NormalSpeed__END

/* Pointer to Shutdown services*/

RBA_MEMLAY_USE_PROTRAM(extern bool,(*SyC_ptrNwmShutdownFunc)(void));
RBA_MEMLAY_USE_PROTRAM(extern bool,(*SyC_ptrWakShutdownFunc)(void));



/*
 ***************************************************************************************************
 * Types
 ***************************************************************************************************
 */
typedef enum
{
    SYC_BOOT                      =  0,
    SYC_PROC_INIT                 =  1,
    SYC_PROC_EXEC                 =  2,
    SYC_SHUTDOWN                  =  3,
    SYC_STATES_ST_MAIN_LAST_E     =  4
} SyC_stMn_t;

typedef enum
{
    SYC_INI                       =  0,
    SYC_INISYN                    =  1,
    SYC_INIEND                    =  2,
    SYC_PREDRIVE                  =  3,
    SYC_DRIVE                     =  4,
    SYC_POSTDRIVE                 =  5,
    SYC_POST_OS_EXIT              =  6,
    SYC_STATES_ST_SUB_LAST_E      =  7
} SyC_stSub_t;


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__syc__LowSpeed__START
void SyC_MainBoot_Proc_Ini(void);
void SyC_Main_Proc_1_Ini(void);
void SyC_Main_Proc_2_Ini(void);
void SyC_Main_Proc_1_IniEnd(void);
void SyC_Main_Proc_2_IniEnd(void);
__PRAGMA_USE__CODE__syc__LowSpeed__END

__PRAGMA_USE__CODE__syc__HighSpeed__START
void SyC_Main_Proc_10ms(void);
__PRAGMA_USE__CODE__syc__HighSpeed__END
/******************************************************************************
* Function prototypes
******************************************************************************
*/
__PRAGMA_USE__CODE__syc__LowSpeed__START
extern void SyC_PreDrv_Proc_Ini (void) ;
bool SyC_NoStrtStopCnt(uint32 Identifier_u32);
__PRAGMA_USE__CODE__syc__LowSpeed__END

__PRAGMA_USE__CODE__syc__HighSpeed__START
extern void SyC_PreDrv_Proc_10ms (void);
__PRAGMA_USE__CODE__syc__HighSpeed__END

__PRAGMA_USE__CODE__syc__NormalSpeed__START
extern void SyC_ShortenPreDrive(void);
extern void SyC_IgnoreNwmPreDrive(void);
#if (SYC_ENALCYPROLG_SC == 1)
void SyC_WaitPreDrv(void);
#endif
void SyC_SetNwmPreDrvFunc(bool (*ptr)(void));
void SyC_PreDrvWakeEventReqRst(void);
__PRAGMA_USE__CODE__syc__NormalSpeed__END

/*
 *******************************************************************************
 * Extern declarations
 *******************************************************************************
 */


/* note: variables are declard in syc_predrv_dat.h (DAMOS genertaed header file) */


#endif /* _SYC_POSTDRV_PUB_H */
