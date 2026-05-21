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
 
/**
 ***************************************************************************************************
 * \moduledescription
 *                      Interface header of DD for Battery DE.
 *
 * \scope               [INTERN]
 ***************************************************************************************************
 */

#ifndef __BATTU_DD_INF_H
    #define __BATTU_DD_INF_H      /* Prevent this header from further inclusions.                 */

    /*
     ***********************************************************************************************
     * Public Includes
     ***********************************************************************************************
     */
    #include "adc.h"              /* ADC header                               */
    #include "dsm.h"              /* DSM header files                         */
    #include "srvb.h"             /* Basic services                           */
    #include "srvx.h"             /* Extended services                        */
    #include "rmtc.h"             /* Remote control header                    */
    #include "devlib.h"           /* Device library                           */
    #include "de_conf.h"          /* DE configuration header                  */

    #include "battu_msg.h"            /* MCOP generated Message header                            */

    #include "battu.h"            /* Include STC header                       */

    /*
     ***********************************************************************************************
     * Protected Includes (package wide includes)
     ***********************************************************************************************
     */
    #include "battu_dd_dat.h"      /* Damos generated header file             */
#endif
