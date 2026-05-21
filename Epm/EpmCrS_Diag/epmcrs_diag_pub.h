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

#ifndef _EPMCRS_DIAG_PUB_H                                  /* protect multiple includes              */
#define _EPMCRS_DIAG_PUB_H


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */

/**  states for EpmCrS_stDiagNoSig and EpmCrS_stDiagErrSig */
enum
{
    EPMCRS_DIAG_PENDING,
    EPMCRS_DIAG_DEBHEAL,
    EPMCRS_DIAG_HEAL,
    EPMCRS_DIAG_DEBSET,
    EPMCRS_DIAG_SET

};

/**  states for EpmCrS_stDiagNoSigCan */
enum
{
    EPMCRS_DIAG_NOSIGCAN_RESET,
    EPMCRS_DIAG_NOSIGCAN_DEB

};


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__NormalSpeed__START
extern void EpmCrS_Diag_100ms_Proc(void);
extern void EpmCrS_Diag_Proc_IniEnd(void);
__PRAGMA_USE__CODE__epm__NormalSpeed__END

__PRAGMA_USE__CODE__epm__HighSpeed__START
extern void EpmCrS_Diag_Proc_SyncIni(void);
__PRAGMA_USE__CODE__epm__HighSpeed__END

__PRAGMA_USE__CODE__epm__LowSpeed__START
extern void EpmCrS_Diag_fcmclr(void);
#if(CMBTYP_SY == 1)
extern void EpmCrS_Diag_Proc_ReIni(void);
#endif
__PRAGMA_USE__CODE__epm__LowSpeed__END

#endif
