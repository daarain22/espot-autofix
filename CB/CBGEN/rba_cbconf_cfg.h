/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/
 
/*                                                                                                                     
********************************************************************************************************************** 
*                                                                                                                      
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.                                                     
* The reproduction, distribution and utilization of this document as well as the communication of its contents to      
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.       
* All rights reserved in the event of the grant of a patent, utility model or design.                                  
*                                                                                                                      
********************************************************************************************************************** 
*/                                                                                                                     



#ifndef _RBA_CBCONF_CFG_H_
#define _RBA_CBCONF_CFG_H_


#ifndef COMMUNICATIONBUFFERSIZE
	#define COMMUNICATIONBUFFERSIZE (4096)
#elif (COMMUNICATIONBUFFERSIZE != (4096))
	#error >>>> 'COMMUNICATIONBUFFERSIZE' repeatedly defined
#endif
#ifndef RBA_CBCONF_VERSION_ID
	#define RBA_CBCONF_VERSION_ID (0x100)
#elif (RBA_CBCONF_VERSION_ID != (0x100))
	#error >>>> 'RBA_CBCONF_VERSION_ID' repeatedly defined
#endif
#ifndef MDG1CPUDEVICE_SC
	#define MDG1CPUDEVICE_SC (4)
#elif (MDG1CPUDEVICE_SC != (4))
	#error >>>> 'MDG1CPUDEVICE_SC' repeatedly defined
#endif
#ifndef MDG1CPUVENDOR_SC
	#define MDG1CPUVENDOR_SC (1)
#elif (MDG1CPUVENDOR_SC != (1))
	#error >>>> 'MDG1CPUVENDOR_SC' repeatedly defined
#endif
#ifndef CBDECRYPT_SUPPORT
	#define CBDECRYPT_SUPPORT (0)
#elif (CBDECRYPT_SUPPORT != (0))
	#error >>>> 'CBDECRYPT_SUPPORT' repeatedly defined
#endif
#ifndef RBA_FLASHCONFIG_STARTPTR
	#define RBA_FLASHCONFIG_STARTPTR (0x101)
#elif (RBA_FLASHCONFIG_STARTPTR != (0x101))
	#error >>>> 'RBA_FLASHCONFIG_STARTPTR' repeatedly defined
#endif
#ifndef DEBUG_CBFLASHTYPEFLS
	#define DEBUG_CBFLASHTYPEFLS (1)
#elif (DEBUG_CBFLASHTYPEFLS != (1))
	#error >>>> 'DEBUG_CBFLASHTYPEFLS' repeatedly defined
#endif
#ifndef CJ721_SUPPORT
	#define CJ721_SUPPORT (0)
#elif (CJ721_SUPPORT != (0))
	#error >>>> 'CJ721_SUPPORT' repeatedly defined
#endif
#ifndef CY327_SUPPORT
	#define CY327_SUPPORT (1)
#elif (CY327_SUPPORT != (1))
	#error >>>> 'CY327_SUPPORT' repeatedly defined
#endif


#define CB_VERSION "PVAR : CB / 000_3.7.0; 2"
#define CB_VERSION_LENGTH 24

#ifndef LINK_RUN   /* HSB_CB_START is not defined in link run. */

extern const uint8 rba_CBConf_CB_Version_cu8[CB_VERSION_LENGTH];

#endif

/* _RBA_CBCONF_CFG_H_ */
#endif

