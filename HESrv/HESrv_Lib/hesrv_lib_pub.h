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

#ifndef _HESRV_LIB_PUB_H
#define _HESRV_LIB_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 * This module provides library functions needed for high-end projects.
 *
 ***************************************************************************************************
 */

/*Functions are only needed if control unit is not VCU or HCU*/
 #if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

sint16 HESrv_CoSwtS16 (uint8  numSwtVal, sint16 msg1, sint16 msg2 );

sint16 HESrv_BnkCalcS16(const sint16 *ptrData, uint8 numSwtCalc, uint8 stBnk, uint8 numCyl);

sint16 HESrv_ECUCalcS16(const sint16 *ptrData, uint8 numSwtCalc, uint8 stMS, uint8 numCyl);

 #if HESRV_SEGPROCENA_SC > 0
void HESrv_Seg1_Proc(void);
 #endif /*end of HESRV_SEGPROCENA_SC > 0*/

 #endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/

/* _HESRV_LIB_PUB_H                                                                               */
#endif

