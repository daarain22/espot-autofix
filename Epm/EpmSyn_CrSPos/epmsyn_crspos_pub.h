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

#ifndef _EPMSYN_CRSPOS_PUB_H                                   /* protect multiple includes              */
#define _EPMSYN_CRSPOS_PUB_H


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

/* States of crankshaft synchronization EpmSyn_stCrSPos */
#define EPMSYN_NO_SYNC     0
#define EPMSYN_CRS_SYNC    1
#define EPMSYN_CAS_SYNC    2
#define EPMSYN_FULL_SYNC   3


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__epm__nsync__RAM__x16__START
extern sint16 EpmSyn_phiOffs;                // offset of angle base
extern sint16 EpmSyn_phiOffsCor;             // corrected offset of angle base
__PRAGMA_USE__epm__nsync__RAM__x16__END

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
extern void EpmSyn_CrSPos_Proc( void );
extern void EpmSyn_CrSPos_Proc_SyncIni( void );
extern void EpmSyn_CrSPos_10ms_Proc( void );
__PRAGMA_USE__CODE__epm__HighSpeed__END

#endif
