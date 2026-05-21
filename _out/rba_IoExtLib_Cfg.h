
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTLIB_CFG_H
#define RBA_IOEXTLIB_CFG_H

/*
**********************************************************************************************************************
* General defines
**********************************************************************************************************************
*/

/*..................................................................................................................*/
#define RBA_IOEXTLIB_CFG_MODULE_ACTIVE                     STD_ON

#define RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT                  STD_ON
#define RBA_IOEXTLIB_CFG_VERSION_INFO_API                  STD_ON


/*..................................................................................................................*/
#define RBA_IOEXTLIB_KEEPALIVE_ACTIVE                      STD_ON

#define RBA_IOEXTLIB_KEEPALIVE_GENERATE_RESET              STD_ON

#define RBA_IOEXTLIB_KEEPALIVE_DEVICES                     9


/*..................................................................................................................*/
#define RBA_IOEXTLIB_TIMER_CFG_CNT                                             1

/*..................................................................................................................*/
#define RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE
//tracing utility for debugging TetedFlags is  n o t  activated
//#define RBA_IOEXTLIB_TESTEDFLAGS_TRACING

#define RBA_IOEXTLIB_TESTEDFLAGS_DIO
#define RBA_IOEXTLIB_TESTEDFLAGS_PWM
#define RBA_IOEXTLIB_TESTEDFLAGS_HBR
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE */

#endif /*RBA_IOEXTLIB_CFG_H*/

