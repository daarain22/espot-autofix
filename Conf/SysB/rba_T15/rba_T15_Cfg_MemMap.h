/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_T15$
* $Class_____:H$
* $Name______:rba_T15_Cfg_MemMap$
* $Variant___:AR40.6.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_T15_CFG_MEMMAP_H_
#define RBA_T15_CFG_MEMMAP_H_

//note: this area is protected against multiple includes

#endif


/* MISRA RULE 19.15 VIOLATION: According to MemMap concept this file is not protected against multiple includes */

#define RBA_T15_MEMMAP_ERROR

/*
**********************************************************************************************************************
*    Initialized RAM after every Reset
**********************************************************************************************************************
*/

#ifdef RBA_T15_START_SEC_VAR_INIT_UNSPECIFIED
    #undef RBA_T15_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef RBA_T15_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_INIT_32
    #undef RBA_T15_START_SEC_VAR_INIT_32
    #define BSW_START_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_INIT_32
    #undef RBA_T15_STOP_SEC_VAR_INIT_32
    #define BSW_STOP_SEC_VAR_INIT_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_INIT_16
    #undef RBA_T15_START_SEC_VAR_INIT_16
    #define BSW_START_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_INIT_16
    #undef RBA_T15_STOP_SEC_VAR_INIT_16
    #define BSW_STOP_SEC_VAR_INIT_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_INIT_8
    #undef RBA_T15_START_SEC_VAR_INIT_8
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_INIT_8
    #undef RBA_T15_STOP_SEC_VAR_INIT_8
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_INIT_BOOLEAN
    #undef RBA_T15_START_SEC_VAR_INIT_BOOLEAN
    #define BSW_START_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_INIT_BOOLEAN
    #undef RBA_T15_STOP_SEC_VAR_INIT_BOOLEAN
    #define BSW_STOP_SEC_VAR_INIT_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif


/*
**********************************************************************************************************************
*    Cleared RAM after every Reset
**********************************************************************************************************************
*/


#ifdef RBA_T15_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_T15_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef RBA_T15_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_CLEARED_32
    #undef RBA_T15_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_CLEARED_32
    #undef RBA_T15_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_CLEARED_16
    #undef RBA_T15_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_CLEARED_16
    #undef RBA_T15_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_CLEARED_8
    #undef RBA_T15_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_CLEARED_8
    #undef RBA_T15_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_CLEARED_BOOLEAN
    #undef RBA_T15_START_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef RBA_T15_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif


/*
**********************************************************************************************************************
*   Cleared RAM after PowerOnReset
**********************************************************************************************************************
*/


#ifdef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #pragma section ".bss.porst_clrd.ax" awB
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #pragma section
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_32
    #undef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_32
    #pragma section ".bss.porst_clrd.a4" awB
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_32
    #undef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_32
    #pragma section
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_16
    #undef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_16
    #pragma section ".bss.porst_clrd.a2" awB
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_16
    #undef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_16
    #pragma section
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_8
    #undef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_8
    #pragma section ".bss.porst_clrd.a1" awB
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #undef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #pragma section
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
    #undef RBA_T15_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
    #pragma section ".bss.porst_clrd.a1" awB
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
    #undef RBA_T15_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
    #pragma section
    #undef RBA_T15_MEMMAP_ERROR
#endif



/*
**********************************************************************************************************************
*   Const
**********************************************************************************************************************
*/


#ifdef RBA_T15_START_SEC_CONST_UNSPECIFIED
    #undef RBA_T15_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CONST_UNSPECIFIED
    #undef RBA_T15_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CONST_32
    #undef RBA_T15_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CONST_32
    #undef RBA_T15_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CONST_16
    #undef RBA_T15_START_SEC_CONST_16
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CONST_16
    #undef RBA_T15_STOP_SEC_CONST_16
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CONST_8
    #undef RBA_T15_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CONST_8
    #undef RBA_T15_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CONST_BOOLEAN
    #undef RBA_T15_START_SEC_CONST_BOOLEAN
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CONST_BOOLEAN
    #undef RBA_T15_STOP_SEC_CONST_BOOLEAN
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif


/* ####################################################################################################
 *  MEASUREMENT POINTS
 * ####################################################################################################
 */
#ifdef RBA_T15_START_SEC_MEASUREMENT_8
    #undef RBA_T15_START_SEC_MEASUREMENT_8
    /* MISRA RULE 3.4 VIOLATION: The #prama are needed to specify a memory section. */
    #pragma section ".bss.mpdisplay.ax" awB
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_STOP_SEC_MEASUREMENT_8
    #undef RBA_T15_STOP_SEC_MEASUREMENT_8
    /* MISRA RULE 3.4 VIOLATION: The #prama are needed to specify a memory section. */
    #pragma section
    #undef RBA_T15_MEMMAP_ERROR
#endif


/*
**********************************************************************************************************************
*   Calibration
**********************************************************************************************************************
*/


#ifdef RBA_T15_START_SEC_CALIB_UNSPECIFIED
    #undef RBA_T15_START_SEC_CALIB_UNSPECIFIED
    #define BSW_START_SEC_CALIB_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CALIB_UNSPECIFIED
    #undef RBA_T15_STOP_SEC_CALIB_UNSPECIFIED
    #define BSW_STOP_SEC_CALIB_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CALIB_32
    #undef RBA_T15_START_SEC_CALIB_32
    #define BSW_START_SEC_CALIB_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CALIB_32
    #undef RBA_T15_STOP_SEC_CALIB_32
    #define BSW_STOP_SEC_CALIB_32
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CALIB_16
    #undef RBA_T15_START_SEC_CALIB_16
    #define BSW_START_SEC_CALIB_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CALIB_16
    #undef RBA_T15_STOP_SEC_CALIB_16
    #define BSW_STOP_SEC_CALIB_16
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CALIB_8
    #undef RBA_T15_START_SEC_CALIB_8
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CALIB_8
    #undef RBA_T15_STOP_SEC_CALIB_8
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_START_SEC_CALIB_BOOLEAN
    #undef RBA_T15_START_SEC_CALIB_BOOLEAN
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif
#ifdef RBA_T15_STOP_SEC_CALIB_BOOLEAN
    #undef RBA_T15_STOP_SEC_CALIB_BOOLEAN
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif



/*
**********************************************************************************************************************
*   Code
**********************************************************************************************************************
*/

#ifdef RBA_T15_START_SEC_CODE
    #undef RBA_T15_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif

#ifdef RBA_T15_STOP_SEC_CODE
    #undef RBA_T15_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef RBA_T15_MEMMAP_ERROR
#endif



#ifdef RBA_T15_MEMMAP_ERROR
    #error rba_T15_MemMap header was included, but no section configured
#endif



/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0; 0     09.12.2014 EGN2FE
*   Delivery E01/2015 (Release)
*   (git a894b5c004a922ab279d1af189061efb294d7cb6)
* 
* AR40.4_CSCRM00559334; 0     07.01.2014 TSS1FE
*   CSCRM00559334: Provide Measurement Points
*   
*   (git 144eb3dbfc4bfaafbb6296641a826abac56fb4b7)
* 
* AR40.4.0.0_PRE_COMMON; 0     25.10.2013 EGN2FE
*   PreRelease E10/2013
*   
*   CSCRM00578390 [SysB] Provide PAC: SysB for PreRelease E10/2013 
*   (AR40.4.0.0_PRE)
*   CSCRM00523749 [CUBAS] Provide a MemMap header for each COMP (AR4.0.x) with 
*   default configuration for TC27/JDP57
*   CSCRM00568352 [SysB] Provide automated integration test cases for ESB1 based
*    on BSW-Integrated Test Framework
*   CSCRM00564995 [SysB][rba_T15] Rework integration code
*   CSCRM00567934 [SysB][rba_T15] Consider review findings and warnings, add Det
*    calls
*   CSCRM00568344 [SysB][rba_SyC] Improve Implementation
*   
*   (git 88d4290904673e41a55a669c191a7aa0dfe68b96)
* 
* DGS_PLF.3.0.0; 0     27.02.2013 KDD2FE
*   BASD_TRANSFER_2013_02
* 
* DGS_PLF.2.0.0; 3     13.12.2012 KDD2FE
*   BASD_TRANSFER_2012_12
* 
* DGS_PLF.2.0.0; 2     29.11.2012 KDD2FE
*   BASD_TRANSFER_2012_11
* 
* DGS_PLF.2.0.0; 1     26.10.2012 KDD2FE
*   BASD_TRANSFER_2012_10
* 
* DGS_PLF.2.0.0; 0     03.09.2012 KDD2FE
*   BASD_TRANSFER_2012_08
* 
* DGS_PLF.1.0.0; 1     23.07.2012 KDD2FE
*   BASD_TRANSFER_2012_07
* 
* DGS_PLF.1.0.0; 0     27.06.2012 KDD2FE
*   BASD_TRANSFER_2012_06
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_T15_Cfg_MemMap$
**********************************************************************************************************************
</BASDKey>*/
