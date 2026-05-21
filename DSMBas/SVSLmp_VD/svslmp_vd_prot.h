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

#ifndef SVSLMP_VD_PROT_H_
#define SVSLMP_VD_PROT_H_

/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__START
/* state of the state machine */
extern uint8 SVSLmp_stSt;
/* remaining state time [general timer] */
extern uint8 SVSLmp_tiRmnSt;

/* SVS state (output based on current state) */
extern  uint8 SVSLmp_stSVSWoTstr;
/* for display in dashboard */
extern  uint8 SVSLmp_stSt_Disp;
extern  uint8 SVSLmp_stSVSWoTstr_Disp;

__PRAGMA_USE__dsm__50ms_1s__RAM__x8__END

__PRAGMA_USE__dsm__50ms_1s__RAM__x16__START
extern  uint16 SVSLmp_stExtrReqOn;
extern  uint16 SVSLmp_stExtrReqBln;
__PRAGMA_USE__dsm__50ms_1s__RAM__x16__END
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void SVSLmp_VD_Proc_IniDrv (void);
void SVSLmp_VD_Proc_200ms (void);
void SVSLmp_SetBlnGlwLmp(void);
static void SVSLmp_VD_multCalc (uint8 fsm_state, uint8* lamp_status, uint16 relevMsk);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif /* SVSLMP_VD_PROT_H_ */

