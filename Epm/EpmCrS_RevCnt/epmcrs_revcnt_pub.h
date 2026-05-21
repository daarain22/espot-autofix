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

#ifndef _EPMCRS_REVCNT_PUB_H                                  /* protect multiple includes              */
#define _EPMCRS_REVCNT_PUB_H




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


__PRAGMA_USE__CODE__epm__HighSpeed__START
extern void EpmCrS_RevCnt_Syn_Proc( void );
extern void EpmCrS_RevCnt_Proc_SyncIni(void);

extern void EpmCrS_StrtRevCnt(uint16* ctRev);
extern void EpmCrS_StopRevCnt(uint16* ctRev);
extern uint16 EpmCrS_GetDiffRevCnt(uint16* ctRev);
extern uint16 EpmCrS_SubtrRevCnt(uint16 ctRev1, uint16 ctRev2);
extern bool EpmCrS_DiffRevCnt(uint16* ctRev, uint16 ctDiffRev);

extern void EpmCrS_RevCnt_Proc_10ms(void );
__PRAGMA_USE__CODE__epm__HighSpeed__END

__PRAGMA_USE__CODE__epm__NormalSpeed__START
extern void EpmCrS_RevCnt_Proc_IniEnd(void);
__PRAGMA_USE__CODE__epm__NormalSpeed__END

#endif
