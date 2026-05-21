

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

/********************************************************************************************************************/
/*                                                                                                                  */
/* TOOL-GENERATED SOURCECODE, DO NOT CHANGE                                                                         */
/* changed from configuration to fixed values for DGS-DDRC needs                                                    */
/*                                                                                                                  */
/********************************************************************************************************************/


#ifndef DEM_CFG_MAIN_H
#define DEM_CFG_MAIN_H


/* ---------------------------------------- */
/* DEM_CFG_BUILDTARGET                      */
/* ---------------------------------------- */
#define DEM_CFG_BUILDTARGET_ECU             1
#define DEM_CFG_BUILDTARGET_DEMTESTSUITE    2
#define DEM_CFG_BUILDTARGET_DIAGNOSISBUILD  3

#ifdef DEM_TESTSUITE
   #define DEM_CFG_BUILDTARGET  DEM_CFG_BUILDTARGET_DEMTESTSUITE
#else
	#ifdef DEV_DIAG
   		#define DEM_CFG_BUILDTARGET  DEM_CFG_BUILDTARGET_DIAGNOSISBUILD
	#else
   		#define DEM_CFG_BUILDTARGET  DEM_CFG_BUILDTARGET_ECU
	#endif
#endif

/* ---------------------------------------- */
/* DEM_CFG_BUILDTARGET                      */
/* ---------------------------------------- */
#define DEM_CFG_VERSION_INFO_API_OFF          STD_OFF
#define DEM_CFG_VERSION_INFO_API_ON           STD_ON
#define DEM_CFG_VERSION_INFO_API              DEM_CFG_VERSION_INFO_API_OFF


/* ---------------------------------------- */
/* DEM_CFG_DEVERRORDETECT                   */
/* ---------------------------------------- */
#define DEM_CFG_DEVERRORDETECT_OFF          STD_OFF
#define DEM_CFG_DEVERRORDETECT_ON           STD_ON
#define DEM_CFG_DEVERRORDETECT              DEM_CFG_DEVERRORDETECT_OFF


#endif
