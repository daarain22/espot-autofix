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

#ifndef _SRVF_PDT1_H
#define _SRVF_PDT1_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/** Initialization method                                                                         */
#define SrvF_PDT1Init(Xi, Yi, State) ((State)->X = (Xi), (State)->Y = (Yi))

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

#ifndef __ASW_NAMES__
/** define structure type according to CORE naming convention for internal use */

/** Parameter structure for PDT1 element                                                          */
typedef struct
{
    real32 T1;          /**< Time delay T1                                                        */
                        /**< Proportional factor Kp = 1                                           */
    real32 Kd;          /**< Differential factor Kd = Td/T1                                       */
} SrvF_PDT1Param_t;


#else
/** define structure type according to ASW naming convention */

/** Parameter structure for PDT1 element                                                          */
typedef struct
{
    real32 T1_C;        /**< Time delay T1                                                        */
                        /**< Proportional factor Kp = 1                                           */
    real32 Kd_C;        /**< Differential factor Kd = Td/T1                                       */
} SrvF_PDT1Param_t;

/*__ASW_NAMES__*/
#endif

/** State structure for PDT1 element                                                              */
typedef struct
{
    real32 X;           /**< Old input value                                                      */
    real32 Y;           /**< Old output value                                                     */
} SrvF_PDT1State_t;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__srv__HighSpeed__START

extern real32 SrvF_PDT1(real32 X, const SrvF_PDT1Param_t *Param, SrvF_PDT1State_t *State,
                       real32 Dt);

__PRAGMA_USE__CODE__srv__HighSpeed__END

/* _SRVF_PDT1_H */
#endif
