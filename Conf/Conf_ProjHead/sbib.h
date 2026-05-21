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

#ifndef _SBIB_H
#define _SBIB_H

/*--------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------
 */
/* -/- */

/*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */


/* -------------------------------------------------------------------------------------------------
 * 1. section: version number for this info block structure
 *
 *             please note that this number is NOT check internally in ECU  - BUT
 *             the external checksum-tool (K5/ESQ) *will use it*
 *             So if you like to change that number, double check with ESQ, otherwise
 *             you wound be lucky at all!!
 *             DO *NOT* USE THIS SYMBOL
 * -------------------------------------------------------------------------------------------------
 */


 /* -------------------------------------------------------------------------------------------------
 * 2. section: status flags for SUB-ID's
 *
 *             for each infoblock some statusflags can be assigned.
 *             DO *NOT* USE THIS SYMBOL
 * -------------------------------------------------------------------------------------------------
 */
/* Shift of 8 necessary to get correct bit position */


/* -------------------------------------------------------------------------------------------------
 * 3. section: Sub-ID's for Infoblocks
 *             plaese note that these ID are the superset of all projects and NOT project specific
 *             Note: Range 0x10 to 0xF0, lower nibble MUST be zero, higher nibble > 0
 *             DO *NOT* USE THIS SYMBOL
 * -------------------------------------------------------------------------------------------------
 */

#define IB_TP_SUBID         0x20              /* Info Block Tuning protection ID              */




/* -------------------------------------------------------------------------------------------------
 * 4. section: Sub-ID's for Checksum areas
 *             plaese note that these ID are the superset of all projects and NOT project specific
 *             Note: Range 0x00 to 0x0F, higher nibble MUST be zero
 *             DO *NOT* USE THIS SYMBOL
 * -------------------------------------------------------------------------------------------------
 */
#define IB_CS0_SUBID        0x00              /* Checksum #0 ID                               */
#define IB_CS1_SUBID        0x01              /* Checksum #1 ID                               */
#define IB_CS2_SUBID        0x02              /* Checksum #2 ID                               */
#define IB_CS3_SUBID        0x03              /* Checksum #3 ID                               */
#define IB_CS4_SUBID        0x04              /* Checksum #4 ID                               */
#define IB_CS5_SUBID        0x05              /* Checksum #5 ID                               */
#define IB_CS6_SUBID        0x06              /* Checksum #6 ID                               */
#define IB_CS7_SUBID        0x07              /* Checksum #7 ID                               */
#define IB_CS8_SUBID        0x08              /* Checksum #8 ID                               */
#define IB_CS9_SUBID        0x09              /* Checksum #9 ID                               */


/* -------------------------------------------------------------------------------------------------
 * 5. section: ID's for Infoblocks
 *             plaese note that these ID are the superset of all projects and NOT project specific
 * -------------------------------------------------------------------------------------------------
 */

#define IB_TP_ID   ((IB_VERSION_SUBID<<24)+IB_TP_SUBID)     /* Info Block Tuning protection       */


/* -------------------------------------------------------------------------------------------------
 * 6. section: ID's for Checksum entries
 *             plaese note that these ID are the superset of all projects and NOT project specific
 * -------------------------------------------------------------------------------------------------
 */

#define IB_TP_CS0_ID   (IB_CS0_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #0   */
#define IB_TP_CS1_ID   (IB_CS1_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #1   */
#define IB_TP_CS2_ID   (IB_CS2_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #2   */
#define IB_TP_CS3_ID   (IB_CS3_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #3   */
#define IB_TP_CS4_ID   (IB_CS4_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #4   */
#define IB_TP_CS5_ID   (IB_CS5_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #5   */
#define IB_TP_CS6_ID   (IB_CS6_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #6   */
#define IB_TP_CS7_ID   (IB_CS7_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #7   */
#define IB_TP_CS8_ID   (IB_CS8_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #8   */
#define IB_TP_CS9_ID   (IB_CS9_SUBID | IB_TP_SUBID)  /* Checksum ID for TP block #9   */

/* -------------------------------------------------------------------------------------------------
 * 7. section: Global Definitions
 * -------------------------------------------------------------------------------------------------
 */
/* Definition of flags for handling CS areas */


/*--------------------------------------------------------------------------------------------------
 * Type definitions
 *--------------------------------------------------------------------------------------------------
 */

/* Define an epilog */


/*--------------------------------------------------------------------------------------------------
 * Prototypes
 *--------------------------------------------------------------------------------------------------
 */
/* -/- */

/*--------------------------------------------------------------------------------------------------
 * Variables
 *--------------------------------------------------------------------------------------------------
 */

#endif
/* ***************************************************************************
 * END OF FILE
 * ***************************************************************************/
