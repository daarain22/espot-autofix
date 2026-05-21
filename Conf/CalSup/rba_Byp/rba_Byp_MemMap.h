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
 * $Namespace_:\Comp\rba_Byp$
 * $Class_____:H$
 * $Name______:rba_Byp_MemMap$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
/**************************************************/
/*   RBA_BYP_START_SEC_VAR_POWER_ON_CLEARED_8   */
/**************************************************/
/**/
#if defined RBA_BYP_START_SEC_VAR_POWER_ON_CLEARED_8
    #undef  RBA_BYP_START_SEC_VAR_POWER_ON_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.porst_clrd.a1" awB
#elif defined RBA_BYP_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #undef    RBA_BYP_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #pragma section

/*****************************************/
/*   RBA_BYP_START_SEC_VAR_CLEARED_xx   */
/*****************************************/

/* rba_Byp variable : 8 bit size*/
#elif defined RBA_BYP_START_SEC_VAR_CLEARED_8
    #undef    RBA_BYP_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_VAR_CLEARED_8
    #undef    RBA_BYP_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

/* rba_Byp variable : 16 bit size*/
#elif defined RBA_BYP_START_SEC_VAR_CLEARED_16
    #undef    RBA_BYP_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_VAR_CLEARED_16
    #undef    RBA_BYP_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"

/* rba_Byp variable : 32 bit size*/
#elif defined RBA_BYP_START_SEC_VAR_CLEARED_32
    #undef    RBA_BYP_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_BYP_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"


/* rba_Byp variable : unspecified bit size*/
#elif defined RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef    RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"


/**********************************/
/*   RBA_BYP_START_SEC_CONST_xx   */
/**********************************/
#elif defined RBA_BYP_START_SEC_CONST_8
    #undef    RBA_BYP_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_CONST_8
    #undef    RBA_BYP_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"


#elif defined RBA_BYP_START_SEC_CONST_32
    #undef    RBA_BYP_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_CONST_32
    #undef    RBA_BYP_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"



/**********************************/
/*   RBA_BYP_START_SEC_CALIB_xx   */
/**********************************/

/* rba_Byp Calibration: 8 bit size */
#elif defined RBA_BYP_START_SEC_CALIB_8
    #undef    RBA_BYP_START_SEC_CALIB_8
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_CALIB_8
    #undef    RBA_BYP_STOP_SEC_CALIB_8
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"

/* rba_Byp Calibration: 16 bit size */
#elif defined RBA_BYP_START_SEC_CALIB_16
    #undef    RBA_BYP_START_SEC_CALIB_16
    #define BSW_START_SEC_CALIB_16
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_CALIB_16
    #undef    RBA_BYP_STOP_SEC_CALIB_16
    #define BSW_STOP_SEC_CALIB_16
    #include "Bsw_MemMap.h"

/* rba_Byp Calibration: 32 bit size */
#elif defined RBA_BYP_START_SEC_CALIB_32
    #undef    RBA_BYP_START_SEC_CALIB_32
    #define BSW_START_SEC_CALIB_32
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_CALIB_32
    #undef    RBA_BYP_STOP_SEC_CALIB_32
    #define BSW_STOP_SEC_CALIB_32
    #include "Bsw_MemMap.h"

/* rba_Byp Calibration: UNSPECIFIED bit size */
#elif defined RBA_BYP_START_SEC_CALIB_UNSPECIFIED
    #undef    RBA_BYP_START_SEC_CALIB_UNSPECIFIED
    #define BSW_START_SEC_CALIB_UNSPECIFIED
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_CALIB_UNSPECIFIED
    #undef    RBA_BYP_STOP_SEC_CALIB_UNSPECIFIED
    #define BSW_STOP_SEC_CALIB_UNSPECIFIED
    #include "Bsw_MemMap.h"


/**********************************/
/*   RBA_BYP_START_SEC_CODE_xx   */
/**********************************/
/* rba_Byp code section*/

#elif defined RBA_BYP_START_SEC_CODE
    #undef    RBA_BYP_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_BYP_STOP_SEC_CODE
    #undef    RBA_BYP_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"


/**********************************/
/*   RBA_BYP_START_SEC_PTAVECT_32   */
/**********************************/
#elif defined RBA_BYP_START_SEC_PTAVECT_32
    #undef    RBA_BYP_START_SEC_PTAVECT_32
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".sdata.ptavect_rba_BypEhooks" as

#elif defined RBA_BYP_STOP_SEC_PTAVECT_32
    #undef    RBA_BYP_STOP_SEC_PTAVECT_32
    #pragma section


#else
    #error "unknown MemMap define"
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.5.0.0; 0     20.01.2015 CM72FE
*   update pragmas for *memmap.h
* 
* AR40.1.1.0; 0     22.10.2013 CM72FE
*   AR40.1.1.0
* 
* AR40.1.1.0_COMMON; 0     26.09.2013 AWL2SI
*   CSCRM00542721
*   [rba_Byp] Provide a MemMap header for each COMP (AR4.0.x) with default 
*   configuration for TC27/JDP57
* 
* AR40.0.5.0; 0     28.11.2012 CM72FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_Byp_MemMap$
**********************************************************************************************************************
</BASDKey>*/

