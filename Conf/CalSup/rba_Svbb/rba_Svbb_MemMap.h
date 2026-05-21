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
 * $Namespace_:\Comp\rba_Svbb$
 * $Class_____:H$
 * $Name______:rba_Svbb_MemMap$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
/**************************************************/
/*   RBA_SVBB_START_SEC_VAR_POWER_ON_CLEARED_xx   */
/**************************************************/
/**/
#if defined RBA_SVBB_START_SEC_VAR_POWER_ON_CLEARED_8
    #undef  RBA_SVBB_START_SEC_VAR_POWER_ON_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.porst_clrd.a1" awB
#elif defined RBA_SVBB_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #undef    RBA_SVBB_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #pragma section

/*****************************************/
/*   RBA_SVBB_START_SEC_VAR_CLEARED_xx   */
/*****************************************/

/* rba_Svbb variable : 8 bit size */
#elif defined RBA_SVBB_START_SEC_VAR_CLEARED_8
    #undef    RBA_SVBB_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_VAR_CLEARED_8
    #undef    RBA_SVBB_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

/* rba_Svbb variable : 16 bit size */
#elif defined RBA_SVBB_START_SEC_VAR_CLEARED_16
    #undef    RBA_SVBB_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_VAR_CLEARED_16
    #undef    RBA_SVBB_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"

/* rba_Svbb variable : 32 bit size */
#elif defined RBA_SVBB_START_SEC_VAR_CLEARED_32
    #undef    RBA_SVBB_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_SVBB_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

/* rba_Svbb variable : unspecified bit size */
#elif defined RBA_SVBB_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_SVBB_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_SVBB_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"

/************************************/
/*   RBA_SVBB_START_SEC_SPDESC_xx   */
/************************************/
#elif defined RBA_SVBB_START_SEC_SPDESC_32
    #undef    RBA_SVBB_START_SEC_SPDESC_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.rba_Svbb_SpDesc" a
#elif defined RBA_SVBB_STOP_SEC_SPDESC_32
    #undef    RBA_SVBB_STOP_SEC_SPDESC_32
    #pragma section

/*******************************/
/* RBA_SVBB_START_SEC_ETK_xx   */
/*******************************/

#elif defined RBA_SVBB_START_SEC_ETK_READ_8
    #undef    RBA_SVBB_START_SEC_ETK_READ_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.rba_svbbetk_read" aB
#elif defined RBA_SVBB_STOP_SEC_ETK_READ_8
    #undef    RBA_SVBB_STOP_SEC_ETK_READ_8
    #pragma section

#elif defined RBA_SVBB_START_SEC_ETK_WRITE_8
    #undef    RBA_SVBB_START_SEC_ETK_WRITE_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.rba_svbbetk_write" awB
#elif defined RBA_SVBB_STOP_SEC_ETK_WRITE_8
    #undef    RBA_SVBB_STOP_SEC_ETK_WRITE_8
    #pragma section

/***********************************/
/*   RBA_SVBB_START_SEC_CALIB_xx   */
/***********************************/

/* rba_Svbb Calibration: 8 bit size */
#elif defined RBA_SVBB_START_SEC_CALIB_8
    #undef    RBA_SVBB_START_SEC_CALIB_8
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_CALIB_8
    #undef    RBA_SVBB_STOP_SEC_CALIB_8
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"

/* rba_Svbb Calibration: 16 bit size */
#elif defined RBA_SVBB_START_SEC_CALIB_16
    #undef    RBA_SVBB_START_SEC_CALIB_16
    #define BSW_START_SEC_CALIB_16
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_CALIB_16
    #undef    RBA_SVBB_STOP_SEC_CALIB_16
    #define BSW_STOP_SEC_CALIB_16
    #include "Bsw_MemMap.h"

/* rba_Svbb Calibration: 32 bit size */
#elif defined RBA_SVBB_START_SEC_CALIB_32
    #undef    RBA_SVBB_START_SEC_CALIB_32
    #define BSW_START_SEC_CALIB_32
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_CALIB_32
    #undef    RBA_SVBB_STOP_SEC_CALIB_32
    #define BSW_STOP_SEC_CALIB_32
    #include "Bsw_MemMap.h"

/* rba_Svbb Calibration: unspecified size */
#elif defined RBA_SVBB_START_SEC_CALIB_UNSPECIFIED
    #undef    RBA_SVBB_START_SEC_CALIB_UNSPECIFIED
    #define BSW_START_SEC_CALIB_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_CALIB_UNSPECIFIED
    #undef    RBA_SVBB_STOP_SEC_CALIB_UNSPECIFIED
    #define BSW_STOP_SEC_CALIB_UNSPECIFIED
    #include "Bsw_MemMap.h"


/********************************************/
/*   RBA_SVBB_START_SEC_ADAPTIVE_CALIB_xx   */
/********************************************/

/* rba_Svbb Adaptive Calibration: 8 bit size */
#elif defined RBA_SVBB_START_SEC_ADAPTIVE_CALIB_8
    #undef    RBA_SVBB_START_SEC_ADAPTIVE_CALIB_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata_rba_svbbetk" a
#elif defined RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_8
    #undef    RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_8
    #pragma section

/* rba_Svbb Adaptive Calibration: 16 bit size */
#elif defined RBA_SVBB_START_SEC_ADAPTIVE_CALIB_16
    #undef    RBA_SVBB_START_SEC_ADAPTIVE_CALIB_16
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata_rba_svbbetk" a
#elif defined RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_16
    #undef    RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_16
    #pragma section

/* rba_Svbb Adaptive Calibration: 32 bit size */
#elif defined RBA_SVBB_START_SEC_ADAPTIVE_CALIB_32
    #undef    RBA_SVBB_START_SEC_ADAPTIVE_CALIB_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata_rba_svbbetk" a
#elif defined RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_32
    #undef    RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_32
    #pragma section

/* rba_Svbb Adaptive Calibration: unspecified size */
#elif defined RBA_SVBB_START_SEC_ADAPTIVE_CALIB_UNSPECIFIED
    #undef    RBA_SVBB_START_SEC_ADAPTIVE_CALIB_UNSPECIFIED
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".caldata_rba_svbbetk" a
#elif defined RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_UNSPECIFIED
    #undef    RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_UNSPECIFIED
    #pragma section


/**********************************/
/*   RBA_SVBB_START_SEC_CODE_xx   */
/**********************************/

/* rba_Svbb code section*/
#elif defined RBA_SVBB_START_SEC_CODE
    #undef    RBA_SVBB_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_SVBB_STOP_SEC_CODE
    #undef    RBA_SVBB_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

#else
    #error "unknown MemMap define"
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.4.0.0; 0     20.01.2015 CM72FE
*   update pragmas for *memmap.h
* 
* AR40.1.1.0_COMMON; 0     26.09.2013 AWL2SI
*   CSCRM00542724
*   [rba_Svbb] Provide a MemMap header for each COMP (AR4.0.x) with default 
*   configuration for TC27/JDP57
* 
* AR40.0.7.0_COMMON; 0     13.05.2013 AWL2SI
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_Svbb_MemMap$
**********************************************************************************************************************
</BASDKey>*/
