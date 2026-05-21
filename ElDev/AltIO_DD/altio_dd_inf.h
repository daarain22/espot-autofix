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
 *                      Interface header of DD for Alternator DE.
 *
 * \scope               [INTERN]
 ***************************************************************************************************
 */
#ifndef _ALTIO_DD_INF_H

#define  _ALTIO_DD_INF_H

/*
****************************************************************************************************
* Public Includes
****************************************************************************************************
*/
    #include "srvb.h"                              /* Basic service library header                */
    #include "dsm.h"                               /* DSM header                                  */
    #include "pwm.h"                               /* For using the PWM IN function               */
    #include "dio.h"                               /* For using the Digital Output function       */
    #include "ats.h"                               /* Actuator test interface header              */
    #include "devlib.h"                            /* For using device library                    */
    #include "altio.h"                             /* Include the STC header                      */
/*
****************************************************************************************************
* Protected Includes (package wide includes)
****************************************************************************************************
*/
    #include "altio_dd_dat.h"                      /* DAMOS generated header                      */

/*
****************************************************************************************************
* Extern declaration of all messages used
****************************************************************************************************
*/
    #include "altio_msg.h"                         /* Extern declarations for all messages        */

#endif
