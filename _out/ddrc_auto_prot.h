/*********************************************************************************************
 *   This is an automatically generated file! D o  n o t   e d i t ! 
 *   
 *   The file is created by the DSM scripts based on the information given by the
 *   MSR modul definition files.
 *  
 *********************************************************************************************/
/* definition of defines and typedefs for debouncing multiple driving cycle */
#ifndef _DDRC_AUTO_PROT_H
#define _DDRC_AUTO_PROT_H

/* Total number of DFCs requested for multiple debouncing */
#define DDRC_CT_MULCYCL_DEB_TOT 0

/* Number of large DFCs requested for multiple debouncing */
#define DDRC_CT_MULCYCL_DEB 0

/* Number of small DFCs requested for multiple debouncing */
#define DDRC_CT_MULCYCL_DEBSM 0


/* Number of DFCs with AR debounce method ArTime */
#define DDRC_CT_ARTIME_DEB 0

/* Number of DFCs with AR debounce method ArCounter */
#define DDRC_CT_ARCOUNTER_DEB 8

/* Number of DFCs with AR debounce method ArCtrBaseClass */
#define DDRC_CT_ARCTRBASECLASS_DEB 0

/* Number of DFCs with AR debounce method ArMonInternal */
#define DDRC_CT_ARMONINTERNAL_DEB 3


extern Std_ReturnType (*const DDRC_GetFdcArMonIntEvtFunc[]) (sint8* faultDetCtr);

/* extern declarations of FdcCallbacks of ArMonInternal debouncings */

#endif

