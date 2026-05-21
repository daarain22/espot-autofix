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
 
 

#ifndef _ACCI_CALCREQ_PRIV_H                                /* protect multiple includes              */
#define _ACCI_CALCREQ_PRIV_H                                /* obsolete when consolidation is ready   */

/***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/***************************************************************************************************
 * Damos generated files
 ***************************************************************************************************
 */


/***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Bit positions for Brake Error ACCI_stBrkErr */
#define ACCI_BRK8DLYREG_BP    0x00
#define ACCI_NOBRK_BP         0x01
#define ACCI_RLSSTND_BP       0x02
#define ACCI_STND_BP          0x03
#define ACCI_ACTBRKSYSAVL_BP  0x04
#define ACCI_ESPSYSERR_BP     0x05
#define ACCI_ACC1CON_BP       0x06
#define ACCI_ESPDEACT_BP      0x07
#define ACCI_DEMBIT_MSK       0x32

/* SMLS code value*/
#define ACCI_SMLS_ZERO        0x00
#define ACCI_SMLS_ONE         0x01
#define ACCI_SMLS_TWO         0x02
#define ACCI_SMLS_THREE       0x03
#define ACCI_SMLS_FOUR        0x04
#define ACCI_SMLS_FIVE        0x05
#define ACCI_SMLS_SIX         0x06
#define ACCI_SMLS_SEVEN       0x07

/* Minimum slope during Switch off of ACC */
#define ACCI_DTRQ             1
/* ACC state is 10b, Standby */
#define ACCI_STANDBY          2

/***************************************************************************************************
 * Define Process Prototypes
 ***************************************************************************************************
 */



/***************************************************************************************************
 * Define Function Prototypes
 ***************************************************************************************************
 */


#endif /* #ifndef _ACCI_CALCREQ_PRIV_H */
