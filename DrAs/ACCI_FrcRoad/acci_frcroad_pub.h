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
 
 

#ifndef _ACCI_FRCROAD_PUB_H                 /* protect multiple includes       */
#define _ACCI_FRCROAD_PUB_H                 /* obsolete when consolidation is ready   */

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */
#define ACCI_TRAILERACTIVE    1
#define ACCI_TRAILERINACTIVE  2
#define ACCI_MASSESTIMATION   3


#define ACCI_PHIDEF           0xFF

/* to be used while dividing consant ACCI_facCwVal_C by (veh_velocity)^2
   and equating it to friction */
#define CWVALREV  ( FRICCOEFF_RES_REV / FRICTION_RES_REV )
/* normalization factor while getting sqaure of vehicle speed */
#define VELSQRREV ( VEL_RES_REV * VEL_RES_REV ) 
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

void   ACCI_FrcRoad_Proc_Ini(void);
void   ACCI_FrcRoad_Proc(void);

#endif  /* _ACCI_FRCROAD_PUB_H             */
