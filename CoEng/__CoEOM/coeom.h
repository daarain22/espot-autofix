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

#ifndef _COEOM_H                                          /* protect multiple includes            */
#define _COEOM_H


/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
/*{system_constant_check...}*/
#include "coeom_srv_dat.h"                          // caused by inline functions at coeom_lib_inl.h

/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */
#include "coeom_conf_dat.h"

/*
 ***************************************************************************************************
 * INL Section: include all inline functions of the atomic components
 ***************************************************************************************************
 */




#define  COEOM_OPMODE_MSK     0x0000FFFFuL
#define  COEOM_STAGE_MSK      0x7FF00000uL

#define CoEOM_CmpSt( stOpMode, stOpModeMsk )						\
    	(bool)( (( stOpMode & stOpModeMsk & COEOM_OPMODE_MSK) != 0UL) &&		\
                   (( stOpMode & stOpModeMsk & COEOM_STAGE_MSK)  != 0UL) )


extern bool CoEOM_CmpOpMode( uint32 stOpMode, uint16 stOpModeMsk );

#endif
