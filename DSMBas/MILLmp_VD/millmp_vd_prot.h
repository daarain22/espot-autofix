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

#ifndef MILLMP_VD_PROT_H_
#define MILLMP_VD_PROT_H_

/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
/* state of the state machine */
extern uint8 MILLmp_stSt;
/* remaining state time [general timer] */
extern uint8 MILLmp_tiRmnSt;

/* MIL state (output based on current state) */
extern uint8 MILLmp_stMILWoTstr;
__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END





/*
 ******************************************************************************
 * Prototypes
 ******************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void MILLmp_VD_Proc_IniDrv (void);
void MILLmp_VD_Proc_200ms (void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END





/*
 ******************************************************************************
 * Defines
 ******************************************************************************
 */

/* defines for calibration via MILLmp_cwReqActv_C
      MILLmp_CFGMIL_MSK      MIL active [at all]?
      MILLmp_INTMIL_MSK      suppress internal MIL requests
*/
#define MILLMP_CFGMIL_MSK      (0x01)
#define MILLMP_INTMIL_MSK      (0x02)


#endif /* MILLMP_VD_PROT_H_ */
