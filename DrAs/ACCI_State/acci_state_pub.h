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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/
 

#ifndef _ACCI_STATE_PUB_H
#define _ACCI_STATE_PUB_H

/**** exported constants in component ACCI_STATE_IMPL ****/
#define ACCI_ACTIVE (1u)
#define ACCI_DRIVERBREAKS (1u)
#define ACCI_ENGFAULT (5u)
#define ACCI_INACTIVE (0u)
#define ACCI_LOCKED (3u)
#define ACCI_NOBREAK (0u)
#define ACCI_OVERRIDE (2u)
#define ACCI_PRELOCKED (4u)
#define ACCI_STACC_DEMBIT_BP (5u)
#define ACCI_STACC_NEUT_BP (2u)
#define ACCI_STMSK (3u)

/*
***************************************************************************************
* Prototypes
***************************************************************************************
*/

/* process prototypes for ACCI_STATE_IMPL */
void ACCI_State_Proc(void);
void ACCI_State_Proc_Ini(void);

/* _ACCI_STATE_PUB_H */
#endif
