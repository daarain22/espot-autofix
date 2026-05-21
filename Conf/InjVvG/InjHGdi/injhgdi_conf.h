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

#ifndef _INJHGDI_CONF_H
#define _INJHGDI_CONF_H

#define INJHGDI_GTM_VER_LESS_1_5_x     0
#define INJHGDI_GTM_VER_1_5_x          1
/* The data structure has changed for GTM IP 1.5.x --> can be configured here */
#define INJHGDI_GTM_VAR   CDSHDG_GTM_VER_1_5_x

/* according to CDG-SMT/ESA2-Lentz for DGDI-S a minimum off time of 20us between 2 injections on the
   same cylinder has to be considered, that DGDI-S can detect sperate injection pulses.
   If you don't use a power stage which requires a minimum off time, configure this with zero
   This time will be considered beside the minimum valve off time */
/* required minimum off time (t[us]) */
#define INJHGDI_MINOFFTIME 100

/* booster time (t[us]) */
#define INJHGDI_TBOOST_GDI 200
/* maximum number of simultaeneous injections */
#define INJHGDI_NUMMAXINJ 5
/* maximum number of stored injection data */
#define INJHGDI_NUMMAXCAPINJ 10

/* number of injection channels */
#define INJHGDI_NUMCHL 4

/* configuration of channel 0  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH0_INJTYP INJHGDI_GDI

/* configuration of channel 1  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH1_INJTYP INJHGDI_GDI

/* configuration of channel 2  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH2_INJTYP INJHGDI_GDI

#if(INJHGDI_NUMCHL > 3)
/* configuration of channel 3  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH3_INJTYP INJHGDI_GDI
#endif

#if(INJHGDI_NUMCHL > 4)
/* configuration of channel 4  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH4_INJTYP INJHGDI_GDI
#endif

#if(INJHGDI_NUMCHL > 5)
/* configuration of channel 5  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH5_INJTYP INJHGDI_GDI
#endif

#if(INJHGDI_NUMCHL > 6)
/* configuration of channel 6  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH6_INJTYP INJHGDI_PFI
#endif

#if(INJHGDI_NUMCHL > 7)
/* configuration of channel 7  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH7_INJTYP INJHGDI_PFI
#endif

#if(INJHGDI_NUMCHL > 8)
/* configuration of channel 8  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH8_INJTYP INJHGDI_PFI
#endif

#if(INJHGDI_NUMCHL > 9)
/* configuration of channel 9  */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH9_INJTYP INJHGDI_PFI
#endif

#if(INJHGDI_NUMCHL > 10)
/* configuration of channel 10 */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH10_INJTYP INJHGDI_PFI
#endif

#if(INJHGDI_NUMCHL > 11)
/* configuration of channel 11 */
/*******************************/
/* Select type of injection: INJHGDI_GDI or INJHGDI_PFI*/
#define INJHGDI_CH11_INJTYP INJHGDI_PFI
#endif
#endif
