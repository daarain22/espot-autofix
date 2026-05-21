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
 

 /***************************************************************************************************
 *
 * Description :
 *
 ***************************************************************************************************
 */

#ifndef _LLIM_H
#define _LLIM_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      {!Description MUST start in this line - replace text inclusive brackets!}
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Re-Export Section: include structural comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * STC Section: include public header of the structural component Y
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

#include "llim_calclim_pub.h"
#include "llim_calclimext_pub.h"

/*
 ***************************************************************************************************
 * INL Section: include all inline functions of the atomic components which shall be exported
 ***************************************************************************************************
 */
/* prototypes for llim_calclim_eeprom_prot.h */
uint8 LLim_GetValueCust (uint8* nAdjVal);
uint8 LLim_SetValueCust (uint8* nAdjVal);
uint LLim_StoreValueCust (uint8* stOrder_u8);
void LLim_EEPMaxCust_Init (uint idx);
uint8 LLim_GetValueGes (uint8* nAdjVal);
uint8 LLim_SetValueGes (uint8* nAdjVal);
uint LLim_StoreValueGes (uint8* stOrder_u8);
uint8 LLim_GetGesHGBAct (uint8* nAdjVal);
uint8 LLim_SetGesHGBAct (uint8* nAdjVal);
uint LLim_StoreGesHGBAct (uint8* stOrder_u8);
uint8 LLim_GetGesHGBDeAct (uint8* nAdjVal);
uint8 LLim_SetGesHGBDeAct (uint8* nAdjVal);
uint LLim_StoreGesHGBDeAct (uint8* stOrder_u8);

#endif /* end of LLIM_H */
