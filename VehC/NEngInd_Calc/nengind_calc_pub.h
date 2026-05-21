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
#ifndef _NENGIND_CALC_PUB_H                                  /* protect multiple includes              */
#define _NENGIND_CALC_PUB_H                                  /* obsolete when consolidation is ready   */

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

#if(NENGIND_ENA_SY==1)

/* Declarations (Prototypes) of functions (statemaching), only used in this module     */

#if (SWSVW_ENGNDISPOPTM_SY == FALSE)

static void exit_A_ZustandkeinePraediktion (void);

static void exit_A_Zustand_1 (void);

static void Uebergang_Zustand_11oder13 (void);

static void exit_A_Zustand_3 (void);

static void action_A_Zustand21 (void);

static void exit_A_Zustand_4 (void);

static void entry_E_Zustand41 (void);

static void entry_E_Zustand42 (void);

static void entry_E_Zustand43 (void);

static void entry_E_Zustand44 (void);

#endif /* #if (SWSVW_ENGNDISPOPTM_SY == FALSE) */

#endif  /* #if(NENGIND_ENA_SY==1)*/


/* prototype of the main process; used in every variant                                */

void NEngInd_Calc_Proc(void);

#endif
