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

#ifndef _EPMRRS_PUB_H                                   /* protect multiple includes              */
#define _EPMRRS_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 * public header for EpmRRS (engine position management reverse rotation stop)
 *
 ***************************************************************************************************
 */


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


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__epm__NormalSpeed__START
extern void EpmRRS_AgDetect_Proc_IniEnd (void);
extern void EpmRRS_AgDetect_10ms_Proc (void);
__PRAGMA_USE__CODE__epm__NormalSpeed__END

__PRAGMA_USE__CODE__epm__LowSpeed__START
extern void EpmRRS_AgDetect_fcmclr (void);
__PRAGMA_USE__CODE__epm__LowSpeed__END

__PRAGMA_USE__CODE__epm__HighSpeed__START

extern void EpmRRS_AgDetect_2ms_Proc (void);

extern uint16 EpmRRS_GetEngPosTooth (void);
__PRAGMA_USE__CODE__epm__HighSpeed__END


/* _EPMRRS_PUB_H                                                                                  */
#endif
