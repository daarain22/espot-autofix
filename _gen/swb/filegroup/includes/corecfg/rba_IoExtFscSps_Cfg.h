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

#ifndef RBA_IOEXTFSCSPS_CFG_H
#define RBA_IOEXTFSCSPS_CFG_H

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * Defines
 ***********************************************************************************************************************
 */


//version info api
#define RBA_IOEXTFSCSPS_GENERAL_VIA_STD_OFF
//device error detection
#define RBA_IOEXTFSCSPS_GENERAL_DET_STD_OFF
//diagnosis api DET
#define RBA_IOEXTFSCSPS_GENERAL_DIA_STD_OFF
//dio api
#define RBA_IOEXTFSCSPS_GENERAL_DIO_STD_OFF
//pwm api
#define RBA_IOEXTFSCSPS_GENERAL_PWM_STD_OFF


//DRAM layout per stage - similar for all stages
#define RBA_IOEXTFSCSPS_DRAM_SIZE                  (1u)


#define RBA_IOEXTFSCSPS_NUMIDX_PB (0u)
/* overall defines */
#define RBA_IOEXTFSCSPS_NUMIDX_DEV (0u)
#define RBA_IOEXTFSCSPS_MAXIDX_DEV (0u)

#define RBA_IOEXTFSCSPS_NUMIDX_DIO (0u)
#define RBA_IOEXTFSCSPS_MAXIDX_DIO (0u)

#define RBA_IOEXTFSCSPS_NUMIDX_PWM (0u)
#define RBA_IOEXTFSCSPS_MAXIDX_PWM (0u)

#define RBA_IOEXTFSCSPS_NUMIDX_STG (0u)
#define RBA_IOEXTFSCSPS_MAXIDX_STG (0u)

#define RBA_IOEXTFSCSPS_NUMIDX_ADC (0u)
#define RBA_IOEXTFSCSPS_MAXIDX_ADC (0u)

#define RBA_IOEXTFSCSPS_NUMIDX_GETVAR (0u)
#define RBA_IOEXTFSCSPS_MAXIDX_GETVAR (0u)



/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
 */


/*
 ***********************************************************************************************************************
 * Global variables
 ***********************************************************************************************************************
 */

#endif // include protection
