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


#ifndef _DEVLIB_H                                        /* protect multiple includes             */
#define _DEVLIB_H

/*
 ***************************************************************************************************
 * Re-Export Section: include structural comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */

#include "adc.h"          /* ADC module header                                                    */
#include "dsm.h"          /* diagnostic systems manager header file                               */
#include "pwm.h"          /* PWM input output module header                                       */
#include "dio.h"          /* digital input output module header file                              */
#include "srvb.h"         /* extended service library header                                      */
#include "srvx.h"         /* extended service library header                                      */
#include "srvf.h"         /* extended service library header                                      */
#include "pmd.h"          /* Pmd module header                                                    */

/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */
#include "common.h"                            /* Common header for the project                   */

#if ((DEDIA_VRNTCONF_SY == 0) || (DEDIA_VRNTCONF_SY == 1))
#include "devlib_pwrstgstate_pub.h"            /* power stage state calculation module            */
#include "devlib_src_pub.h"                    /* SRC module                                      */
#include "devlib_transstage_pub.h"             /* TransStage module                               */
#include "devlib_digouterrhndlr_pub.h"         /* digital outputs error handling module           */
#include "devlib_pwmouterrhndlr_pub.h"         /* pwm outputs error handling module               */
#include "devlib_psdiag_pub.h"                 /* common for error handling of pwm and Digital
                                                  powerstages                                     */
#include "rmtc.h"


#if (DEVLIB_HBRGENA_SY == 1)
#include "devlib_hbrg_pub.h"                   /* H-Bridge diagnosis functionality                */
#endif /*DEVLIB_HBRGENA_SY*/

#if (DEVLIB_ACTRPRTCMPNENA_SY == 1)
#include "devlib_actrprt_pub.h"                /* actuator protection module                      */
#endif /*DEVLIB_ACTRPRTCMPNENA_SY*/

#if (DEVLIB_DIACTLLINECMPNENA_SY == 1)
#include "devlib_diactlline_pub.h"             /* Diagnostic Error detection module               */
#endif /*DEVLIB_DIACTLLINECMPNENA_SY*/

#if (DEVLIB_4WINDIACMPNENA_SY == 1)
#include "devlib_4windia_pub.h"                /* Public header for 4 window diagnosis            */
#endif /*DEVLIB_4WINDIACMPNENA_SY*/

#if (DEVLIB_PHYSRNGCHK_SY == 1)
#include "devlib_physrngchk_pub.h"             /* Physical range check functionality              */
#endif /*DEVLIB_PHYSRNGCHK_SY*/


#endif /*END DEDIA_VRNTCONF_SY*/

#endif
