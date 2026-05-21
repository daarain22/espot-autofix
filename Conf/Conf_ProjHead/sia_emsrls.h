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

#ifndef     SIA_EMSRLS_H_ModId
#define     SIA_EMSRLS_H_ModId                /* module identifier */

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
/*{system_constant_check...}*/

/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */

/*{constant_definition...}*/

/* For release handling of new systems (M17 and further) */

		                        /* = 76543210   meaning of mask defines							*/
/* Masks, component ID */       /*   ||||||||													*/
#define Sia_Rdy			0x0001u	/*   |||||||+-- release information is ready for non cyclic		*/
												/* working components*/
#define Sia_InjRls		0x0002u	/*   ||||||+--- cut off of injection 		         			*/
#define Sia_IgnRls		0x0004u	/*   |||||+---- cut off of ignition 		          			*/
#define Sia_StaRls		0x0008u	/*   ||||+----- cut off of starter								*/
#define Sia_FlPmpRls	0x0010u	/*   |||+------ cut off of electric fuel pump					*/
#define Sia_FshPrgRls	0x0020u	/*   ||+------- cut off of flash programming					*/
#define Sia_ThrVlvRls	0x0040u	/*   |+-------- cut off of throttle valve						*/


/* Macros Local To This Module                                          */
/* ===========================                                          */

/*{macro_definition...}*/

/* Exported RAM-Definitions                                             */
/* ========================                                             */

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */

/*{global_ram_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_ram_definition...}*/

/* For release handling of new systems (M17 and further) */
extern bool Sia_Rls(uint16 CmpnId);			

/* Global Prototypes                                                    */
/* =================                                                    */

/* Declarations (Prototypes) of functions                               */

/*{global_function_prototype...}*/

/* Inline Functions                                                     */
/* ================                                                     */

/* Declarations of inline functions                                     */

/*{inline_function...}*/

#endif
