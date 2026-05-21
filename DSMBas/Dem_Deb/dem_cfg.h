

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


#ifndef DEM_CFG_H
#define DEM_CFG_H


/* ---------------------------------------- */
/* DEM_CFG_DEBUGDATA                        */
/* ---------------------------------------- */
#define DEM_CFG_DEBUGDATA_OFF     0
#define DEM_CFG_DEBUGDATA_8BIT    (0+1)
#define DEM_CFG_DEBUGDATA_32BIT   (0+4)
#define DEM_CFG_DEBUGDATA         DEM_CFG_DEBUGDATA_OFF


#if (DEM_CFG_DEBUGDATA != DEM_CFG_DEBUGDATA_OFF)
/* MISRA RULE 19.10 VIOLATION: Macro parameter may not be enclosed in (). */
#define DEM_DEBUGDATA_PARAM(A,B)    ,A,B
#else
#define DEM_DEBUGDATA_PARAM(A,B)
#endif


#endif

