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

#ifndef INJVLVGDI_CONF_H
#define INJVLVGDI_CONF_H

#include <gpta.h>        				/* core, gpta public header              */
#include <IVGdiCtl_GlbDef.d>
#include <cdrv_shared.h>        		/* cdrv common header, definition of CDRV_INLINE       */

	/* *************************************************************** */
	/*            Check of system constants used in this module        */
	/* *************************************************************** */

	#ifndef SY_ZYLZA
		#error >>>> 'SY_ZYLZA' not defined!
	#endif

    /** calculation window length [°KW] relative to the TDC / SW limitation to 540°KW */
    #define INJDDGDI_CALCWND_LENGTH    450

	/** Maximum number of injections per work cycle (without add injection (Nachspritzer)). */
	#define INJDDGDI_MAX_NUM_INJ	MAX_NUM_MAININJ_SY

	/** Maximum number of all injections per work cycle with add injection (Nachspritzer). */
	#define INJDDGDI_MAX_NUM_ALL_INJ	(INJDDGDI_MAX_NUM_INJ + MAX_NUM_ADDINJ_SY)

	/** max. number of injetions for BDE +SRE */
	#define INJDDGDI_MAX_NUM_INJ_GDIPFI INJDDGDI_MAX_NUM_INJ

    /** time[us]: if begin angle of an injection is up to <time> [us] after the next 
        synchro position it is started immediately / limited to 2000us */
    #define INJDDGDI_TIME_PRESTART 1000       

	/** Number of cylinders, the driver works only with even cylinder numbers. */
	#define INJDDGDI_NUM_CYL SY_ZYLZA

    /** switch for activation / deactivation of "old" monitoring function */
    /* 1: "old" monitoring function available / 0: "old" monitoring function not available */
    
	#define INJDDGDI_ACTIVATEMONFUNC 0

	/* ****************************************************************************************** *
	**  Minimum Valve Turn Off Time.
	** This time is defined from the end of the turn off edge of an injection pulse to the turn   
	** on edge of the next injection pulse on the same injection channel.                         
	** The minimum valve turn-off time is set to the default value 200 µs, fitting for the typical
	** BOSCH application with HDEV 1.1 or 5.x and driver IC CJ840.
	** ****************************************************************************************** 
	*/ 	                                                                                            
	#define INJVLVGDI_TIME_VLV_OFF_MN   ( GPTA_GT0_US_TO_TICKS( 200u ) )

    /** start of the first injection also possible, if it lies INJVLVGDI_OFS_FRSTINJ °KW in the past */
	#define INJVLVGDI_OFS_FRSTINJ 10
	
	/* ****************************************************************************************** *
	**	Configuration of the allocation Cylinder/ Bank 
	**	These defines are used to configurate each cylinder to a bank 
	**	Value -1 means, this cylinder is drived alone on a bank. THe ressource is not shared
	** ****************************************************************************************** 
	*/ 
    /* number of simultaneos cylinders on one injection bank / default is always 2 */
	#define INJDDGDI_MAX_NUM_CYL_ON_BNK		2

    /** Bank allocation of cylinder k. 
       -1 means, cylinder k is configured alone on its bank, 
       otherwise, the complementary cylinder has to be configured.
     */
#if (SY_ZYLZA == 3 )	/* 3 cylinder engine */
    /* number of used injection banks */
	#define INJDDGDI_NUM_BNK		3
/********************************************************
   configuration of cylinder 0 
********************************************************/   
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL0_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL0_BNK         0	
/********************************************************
   configuration of cylinder 1 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL1_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL1_BNK         1
/********************************************************
   configuration of cylinder 2 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL2_CPLCYL      -1
	/* injection bank */	
	#define IVGDICTL_SWCYL2_BNK         2

     
#elif (SY_ZYLZA == 4 )	/* 4 cylinder engine */
    /* number of used injection banks */
	#define INJDDGDI_NUM_BNK		2
/********************************************************
   configuration of cylinder 0 
********************************************************/   
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL0_CPLCYL      2
	/* injection bank */
	#define IVGDICTL_SWCYL0_BNK         0	
/********************************************************
   configuration of cylinder 1 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL1_CPLCYL      3
	/* injection bank */
	#define IVGDICTL_SWCYL1_BNK         1
/********************************************************
   configuration of cylinder 2 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL2_CPLCYL      0
	/* injection bank */	
	#define IVGDICTL_SWCYL2_BNK         0
/********************************************************
   configuration of cylinder 3 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL3_CPLCYL      1
	/* injection bank */	
	#define IVGDICTL_SWCYL3_BNK         1	


#elif (SY_ZYLZA == 6 )	/* 6 cylinder engine */
    /* number of used injection banks */
	#define INJDDGDI_NUM_BNK		6
/********************************************************
   configuration of cylinder 0 
********************************************************/   
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL0_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL0_BNK         0	
/********************************************************
   configuration of cylinder 1 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL1_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL1_BNK         1
/********************************************************
   configuration of cylinder 2 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL2_CPLCYL      -1
	/* injection bank */	
	#define IVGDICTL_SWCYL2_BNK         2
/********************************************************
   configuration of cylinder 3 
********************************************************/   
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL0_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL0_BNK         3	
/********************************************************
   configuration of cylinder 4 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL1_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL1_BNK         4
/********************************************************
   configuration of cylinder 5 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL2_CPLCYL      -1
	/* injection bank */	
	#define IVGDICTL_SWCYL2_BNK         5	

	
#elif (SY_ZYLZA == 8 )		/* 8 cylinder engine */
    /* number of used injection banks */
	#define INJDDGDI_NUM_BNK		8
/********************************************************
   configuration of cylinder 0 
********************************************************/   
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL0_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL0_BNK         0	
/********************************************************
   configuration of cylinder 1 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL1_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL1_BNK         1
/********************************************************
   configuration of cylinder 2 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL2_CPLCYL      -1
	/* injection bank */	
	#define IVGDICTL_SWCYL2_BNK         2
/********************************************************
   configuration of cylinder 3 
********************************************************/   
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL0_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL0_BNK         3	
/********************************************************
   configuration of cylinder 4 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL1_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL1_BNK         4
/********************************************************
   configuration of cylinder 5 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL2_CPLCYL      -1
	/* injection bank */	
	#define IVGDICTL_SWCYL2_BNK         5	
/********************************************************
   configuration of cylinder 6 
********************************************************/   
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL0_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL0_BNK         6	
/********************************************************
   configuration of cylinder 7 
********************************************************/ 	
	/** complementary cylinder on the same injection bank */
	#define IVGDICTL_SWCYL1_CPLCYL      -1
	/* injection bank */
	#define IVGDICTL_SWCYL1_BNK         7
#else
	#error >>>>	 Bank allocation must be configured !  
#endif 

	/*================================================================================================*/
	/* CSERS Diagnosis Error Simulation: Offset on injection angle                                    */
	/*================================================================================================*/
	/*                                                                                                */
	/* This offset is needed for the CSERS Diagnosis Error Simulation                                 */
	/* All values between -360°KW ... 360°KW are allowed.                                             */
	/*                                                                                                */
	/*    #########################                                                                   */
	/*    # ! ! C A U T I O N ! ! #                                                                   */
	/*    #########################                                                                   */
	/* Offset sign differs from Requirements Documentation:                                           */
	/* positive value = early injection angle                                                         */
	/* negative value = late injection angle                                                          */
	/*                                                                                                */
	/*================================================================================================*/
	#define IVGDICTL_PHI_OFFSET_CSERS     -60	/* 60°CRS to late direction */

#endif

