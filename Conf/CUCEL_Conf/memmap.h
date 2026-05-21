/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Development\Dev_MVC_B$
 * $Class_____:H$
 * $Name______:MemMap$
 * $Variant___:14.09.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef MEMMAP_H
#define MEMMAP_H
/* Mem Vendor ID */
#define MEM_VENDOR_ID         ((uint16) 6)

/* MEM SW Major Version */
#define MEM_SW_MAJOR_VERSION  (1U)
/* MEM SW Minor Version */
#define MEM_SW_MINOR_VERSION  (0)
/* MEM SW Patch Version */
#define MEM_SW_PATCH_VERSION  (0)

/* MEM AR Major Version */
#define MEM_AR_MAJOR_VERSION  (1U)
/* MEM AR Minor Version */
#define MEM_AR_MINOR_VERSION  (0)
/* MEM AR Patch Version */
#define MEM_AR_PATCH_VERSION  (13U)


#endif
/*
  Identifier clash , upto 40 characters allowed
  MISRA Rule 92 violation : #undef should not be used.
  MemMap works with undefine and redefine principle.
*/
/*lint -idlen(40) -esym(961,92) */


/* -------------------------------------------------------------------------- */
/*                     Default section mapping                                */
/* -------------------------------------------------------------------------- */
/* general start of #elif chain whith #if                                     */
#if defined (START_WITH_IF)

#elif defined RTE_START_SEC_APPL_CODE
	#define BSW_START_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_APPL_CODE
	
#elif defined RTE_STOP_SEC_APPL_CODE
	#define BSW_STOP_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_APPL_CODE
	
#elif defined RTE_START_SEC_CODE
	#define BSW_START_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_CODE
	
#elif defined RTE_STOP_SEC_CODE
	#define BSW_STOP_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_CODE
	
#elif defined RTE_START_SEC_VAR_8BIT
	//TODO:#define BSW_START_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_VAR_8BIT
	
#elif defined RTE_STOP_SEC_VAR_8BIT
	//TODO:#define BSW_STOP_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_VAR_8BIT
	
#elif defined RTE_START_SEC_TASKBODY
	//TODO:#define BSW_START_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_TASKBODY
	
#elif defined RTE_STOP_SEC_TASKBODY
	//TODO:#define BSW_STOP_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_TASKBODY
	
#elif defined RTE_START_SEC_VAR_UNSPECIFIED
	//TODO:#define BSW_START_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_VAR_UNSPECIFIED
	
#elif defined RTE_STOP_SEC_VAR_UNSPECIFIED
	//TODO:#define BSW_STOP_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_VAR_UNSPECIFIED
	
#elif defined RTE_START_SEC_CONST_UNSPECIFIED
	//TODO:#define BSW_START_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_CONST_UNSPECIFIED
	
#elif defined RTE_STOP_SEC_CONST_UNSPECIFIED
	//TODO:#define BSW_STOP_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_CONST_UNSPECIFIED
	
#elif defined RTE_START_SEC_VAR_16BIT
	//TODO:#define BSW_START_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_VAR_16BIT
	
#elif defined RTE_STOP_SEC_VAR_16BIT
	//TODO:#define BSW_STOP_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_VAR_16BIT

#elif defined RTE_START_SEC_VAR_BOOLEAN
	//TODO:#define BSW_START_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_VAR_BOOLEAN
	
#elif defined RTE_STOP_SEC_VAR_BOOLEAN
	//TODO:#define BSW_STOP_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_VAR_BOOLEAN
	
#elif defined RTE_START_SEC_LIBCODE
	//TODO:#define BSW_START_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_START_SEC_LIBCODE
	
#elif defined RTE_STOP_SEC_LIBCODE
	//TODO:#define BSW_STOP_SEC_DEFAULT_CODE
	//#include "Bsw_MemMap.h"
	#undef RTE_STOP_SEC_LIBCODE
	
/* -------------------------------------------------------------------------- */
/*  Default section mapping for schedulable entities generated in SchM_xxx.h  */
/* -------------------------------------------------------------------------- */	

#elif defined BSWM_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSWM_START_SEC_CODE
	
#elif defined BSWM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef BSWM_STOP_SEC_CODE


#elif defined CAN_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef CAN_START_SEC_CODE
	
#elif defined CAN_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef CAN_STOP_SEC_CODE


#elif defined COM_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef COM_START_SEC_CODE
	
#elif defined COM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef COM_STOP_SEC_CODE


#elif defined ECUM_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CODE
	
#elif defined ECUM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CODE


#elif defined ECUM_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CODE
	
#elif defined ECUM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CODE


#elif defined NVM_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef NVM_START_SEC_CODE
	
#elif defined NVM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef NVM_STOP_SEC_CODE


#elif defined RBA_MRLY_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_MRLY_START_SEC_CODE
	
#elif defined RBA_MRLY_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_MRLY_STOP_SEC_CODE


#elif defined RBA_SYC_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_SYC_START_SEC_CODE
	
#elif defined RBA_SYC_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_SYC_STOP_SEC_CODE


#elif defined RBA_T15_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_T15_START_SEC_CODE
	
#elif defined RBA_T15_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_T15_STOP_SEC_CODE
	
#elif defined RBA_WDGDEADLINE_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_START_SEC_CODE
	
#elif defined RBA_WDGDEADLINE_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_WDGDEADLINE_STOP_SEC_CODE

#elif defined WDGM_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef WDGM_START_SEC_CODE
	
#elif defined WDGM_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
	#undef WDGM_STOP_SEC_CODE
	
	
#elif defined Swc_WdgM_User_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef Swc_WdgM_User_START_SEC_CODE
	
#elif defined Swc_WdgM_User_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
	#undef Swc_WdgM_User_STOP_SEC_CODE

#elif defined RBA_TESTCD_STUBS_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_TESTCD_STUBS_START_SEC_CODE
	
#elif defined RBA_TESTCD_STUBS_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
	#undef RBA_TESTCD_STUBS_STOP_SEC_CODE
	
#elif defined RBA_BSWPFADP_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_BSWPFADP_START_SEC_CODE
	
#elif defined RBA_BSWPFADP_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
    #include "Bsw_MemMap.h"
	#undef RBA_BSWPFADP_STOP_SEC_CODE

/* -------------------------------------------------------------------------- */
/* cm72fe: adaptive Calibration Data mapping for Bypass                       */
/* -------------------------------------------------------------------------- */
/* locate adaptive calibration labels to ED-RAM with Byp < 1.21.0 */
#elif defined (RTE_START_SEC_rba_Byp_AdaptiveCalib)
    #pragma section ".caldata_rba_byptab" a
    #undef RTE_START_SEC_rba_Byp_AdaptiveCalib

#elif defined (RTE_STOP_SEC_rba_Byp_AdaptiveCalib)
    #pragma section
    #undef RTE_STOP_SEC_rba_Byp_AdaptiveCalib

/* locate adaptive calibration labels to ED-RAM with Byp 1.21.0 and later */
#elif defined (RTE_START_SEC_RBA_BYP_ADAPTIVECALIB)
    #pragma section ".caldata_rba_byptab" a
    #undef RTE_START_SEC_RBA_BYP_ADAPTIVECALIB

#elif defined (RTE_STOP_SEC_RBA_BYP_ADAPTIVECALIB)
    #pragma section
    #undef RTE_STOP_SEC_RBA_BYP_ADAPTIVECALIB


/* -------------------------------------------------------------------------- */
/* sde4kor: Begin Calibration Data mapping                                    */
/* -------------------------------------------------------------------------- */

#elif defined(RTE_START_SEC_CALIB_UNSPECIFIED)
    #undef  RTE_START_SEC_CALIB_UNSPECIFIED
	#if (__GNUC__ >= 4)
		#pragma section ".caldata0" a
	#else
		#pragma section .caldata0 a
	#endif
#elif defined(RTE_STOP_SEC_CALIB_UNSPECIFIED)
    #undef    RTE_STOP_SEC_CALIB_UNSPECIFIED
    #pragma section


#elif defined(RTE_START_SEC_CALIB)
    #undef  RTE_START_SEC_CALIB
	#if (__GNUC__ >= 4)
		#pragma section ".caldata0" a
	#else
		#pragma section .caldata0 a
	#endif
#elif defined(RTE_STOP_SEC_CALIB)
    #undef    RTE_STOP_SEC_CALIB
    #pragma section
#endif
/* -------------------------------------------------------------------------- */
/* sde4kor: End Calibration Data mapping                                                       */
/* -------------------------------------------------------------------------- */

#include "Os_MemMap.h"

/*** End of file **************************************************************/

