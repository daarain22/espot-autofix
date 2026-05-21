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

#ifndef _MRLY_VD_PUB_H
#define _MRLY_VD_PUB_H          /* Prevent this header from further inclusions.                   */

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

#define MRLY_ST_OPEN  FALSE     /* Main relay is OPENED                                           */
#define MRLY_ST_CLOSE TRUE      /* Main relay is CLOSED                                           */

#define MRLY_ST_BP      0x00    /* bit position of main relay open/close status                   */
#define MRLY_DIAG_ST_BP 0x01    /* bit position of the main relay diagnosis status                */

#define MRLY_ClOSE_NODIA  0x01  /* main relay status closed without incomplete diagnosis          */
#define MRLY_OPEN_NODIA   0x00  /* main relay status opened without incomplete diagnosis          */

#define MRLY_DIAG_ACTV FALSE    /* Main relay diagnosis is active                                 */
#define MRLY_DIAG_FIN  TRUE     /* Main relay diagnosis is finished                               */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__elecdev__LowSpeed__START
void MRly_VD_Proc_Ini(void);    /* Initialisation process for the MRly_VD                         */
__PRAGMA_USE__CODE__elecdev__LowSpeed__END

__PRAGMA_USE__CODE__elecdev__NormalSpeed__START
void MRly_VD_Proc(void);        /* Process body for MRly_VD                                       */
__PRAGMA_USE__CODE__elecdev__NormalSpeed__END


#endif
