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

#ifndef IGNCLPS_PUBCONF_H_
#define IGNCLPS_PUBCONF_H_


/* Configuration for CJ721/L9779 usage - otherwise please comment out the defines 	*/
/* Assign the Cj721/L9779 complex driver output signal to the diagnosis slots 		*/
/* IGNCLPS_CONF_IOEXTSIG_IGNCH0 will be the DFC for channel 0 and so on				*/
/* Please comment out unused slots e.g. IGNCH2/3 for 2 cylinder engine				*/ 
/* e.g. #define IGNCLPS_CONF_IOEXTSIG_IGNCH0     <name complex driver signal>       */
//#define IGNCLPS_CONF_IOEXTSIG_IGNCH0    DUMMYSIGNAL_IgnH_Chn00
//#define IGNCLPS_CONF_IOEXTSIG_IGNCH1    DUMMYSIGNAL_IgnH_Chn01
//#define IGNCLPS_CONF_IOEXTSIG_IGNCH2    DUMMYSIGNAL_IgnH_Chn02
//#define IGNCLPS_CONF_IOEXTSIG_IGNCH3    DUMMYSIGNAL_IgnH_Chn03


/* +++ ATTENTION +++ +++ ATTENTION +++ +++ ATTENTION +++ */

/* +++ It is necessary to check if the configured SPI baudrate is identical with the calculated SPI baudrate of the SPI driver +++
 * +++ This is only relevant for CK200 ICs with activated coil diagnosis +++
 * +++ Otherwise the results of the coil diagnosis or the coil temperature monitoring of IgnCl_Tmpr may be incorrect and the diagnosis may be not working properly +++
 * +++ For instructions how to check the baudrate configuration, please refer to the integration manual */

 #define IGNCLPS_CONF_SPI_BAUD_RATE          1000u

/* +++ ATTENTION +++ +++ ATTENTION +++ +++ ATTENTION +++ */


/* EXTENDED CONFIGURATION ELEMENTS */
//#define IGNCLPS_TPT_TEST

#endif /* IGNCLPS_PUBCONF_H_ */
