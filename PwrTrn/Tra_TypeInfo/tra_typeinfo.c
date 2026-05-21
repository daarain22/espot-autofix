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
 * Description : Selection of current transmission type Tra_TypeInfo
 *
 * Component of: Tra (transmission)
 *
 **************************************************************************************************/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"

#ifndef _TRA_TYPEINFO_INF_H
#define _TRA_TYPEINFO_INF_H

#include "tra_typeinfo_dat.h"

#undef _TRA_TYPEINFO_INF_H
#endif /* _TRA_TYPEINFO_INF_H */

#include "tra_msg.h"
/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Description    : Init process of Tra_TypeInfo_Proc
 *
 *                  The function selects the current transmission type and informs the system
 *                  with the message PT_stTraType.
 *                  The values for the transmission types are realized with system constants.
 *
 *                  AT:  automatic transmission
 *                  AST: automatic shift transmission
 *                  CVT: continuous viscosity transmission
 *                  MT:  manual transmission
 *                  DCT: double clutch transmission

 *
 * Input messages :
 *
 * Output messages: PT_stTraType
 *
 * Exceptions  :
 *
 ***************************************************************************************************
 */
 /* process prototypes for TRA_TYPEINFO_MEDC17 */
 
void Tra_TypeInfo_Proc_Ini(void);
void Tra_TypeInfo_Proc(void);
 
 /* begin of code for TRA_TYPEINFO */
 
void Tra_TypeInfo_Proc_Ini(void)
{  
	/* default transmission type is MT: manual transmission */
        PT_stTraType =  TRA_MT;

}
void Tra_TypeInfo_Proc(void)
{

	if(Tra_stHWSel_C != FALSE)
	{
		/* transmission type is selected based on hardware pin configuration, tcu and dct messages */
		PT_stTraType = GbxMTAT_stTraType;
	}
	else
	{
		/* transmission type is selected based on sofware configurations */
		/* Swtich based on the transmisstion type */
		switch (Tra_stTraType_C)
	    {
	        case 1:
	        {
	            /* transmission type is MT: manual transmission */
	            PT_stTraType =  TRA_MT;
	        }
	        break;

	        case 2:
	        {
	            /* transmission type is AT: automatic transmission */
	            PT_stTraType =  TRA_AT;
	        }
	        break;

	        case 3:
	        {
	            /* transmission type is AST: automatic shift transmission */
	            PT_stTraType =  TRA_AST;
	        }
	        break;

	        case 4:
	        {
	            /* transmission type is CVT: continuous viscosity transmission */
	            PT_stTraType =  TRA_CVT;
	        }
            break;

	        case 5:
	        {
	            /* transmission type is DCT: double clutch transmission */
	            PT_stTraType =  TRA_DCT;
	        }
	        break;

	        default:
	        {
	            /* default transmission type is MT: manual transmission */
	            PT_stTraType =  TRA_MT;
	        }
	        break;
        }

	}

}

