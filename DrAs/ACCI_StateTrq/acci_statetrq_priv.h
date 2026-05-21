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
 
 

#ifndef _ACCI_STATE_PRIV_H                              /* protect multiple includes              */
#define _ACCI_STATE_PRIV_H                              /* obsolete when consolidation is ready   */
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
 /***************************************************************************************************
 *  Ir-reversible Shut-Offs for AUDI-ACC
 ***************************************************************************************************
 */
#define ACCI_TRQMSGERR_BP             0
#define ACCI_TRQPLAUSERR_BP           1
#define ACCI_TRQCRPANERR_BP           3
#define ACCI_TRQDEMACTIVE_BP          5
#define ACCI_TRQSTBRK_VAL_BP          1    /* Brake is depressed                       */
#define ACCI_TRQBRKACTIVE_BP          6
#define ACCI_TRQACCPEDERR_BP         10
#define ACCI_TRQECUINTERR_BP         11
#define ACCI_TRQBPHWDEFFINAL          1    /* Final Device in Busoff or DPRAM error on device  */
#define ACCI_TRQACCBRKERR_BP         12
#define ACCI_TRQENGCODEPLBERR_BP     13
#define ACCI_TRQWRONGCODED_BP        14


#define ACCI_TRQNOIRVSHUTOFF      0x00






#define ACCI_TRQBPMSGCHKSUM        3               /* Checksumerror in message                */
#define ACCI_TRQBPMSGTO            2               /* Message is in Timeout                   */
#define ACCI_TRQBPMSGCNT           4               /* Counter stopped error in message        */
#define ACCI_TRQBPMSGDLC           5               /* received message's length is less than the configured value */
#define ACC_TRQSTMSGERRMSK       ( (1 << ACC_TRQBPMSGTO)     | \
                                 (1 << ACC_TRQBPMSGCHKSUM) | \
                                 (1 << ACC_TRQBPMSGCNT)    | \
                                 (1 << ACC_TRQBPMSGDLC) )


/***************************************************************************************************
 * Define Process Prototypes
 ***************************************************************************************************
 */



/***************************************************************************************************
 * Define Function Prototypes
 ***************************************************************************************************
 */


#endif /* #ifndef _ACCI_STATETRQ_PRIV_H */
