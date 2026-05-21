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
/**
 ***************************************************************************************************
 * \moduledescription
 *                      Public header for AC Coolent pressure sensor device.
 *
 * \scope               [API]
 ***************************************************************************************************
 */
#ifndef _ACCLNTP_H
    #define _ACCLNTP_H

    /*
     ***********************************************************************************************
     * STC Section: include public header of the structural component
     ***********************************************************************************************
     */

    /*
     ***********************************************************************************************
     * FCT Section: include all atomic components inside the structural component
     ***********************************************************************************************
     */

    #include "acclntp_vd_pub.h"                       /* Public header for the DD  */
    #include "de_conf.h"                              /* DE configuration header   */
#define CONNECT_4DIG (4u)
#define CONNECT_ANALOG (0u)
#define CONNECT_CAN (1u)
#define CONNECT_DIGITAL (3u)
#define CONNECT_PWM (2u)
#endif /* _ACCLNTP_H */
