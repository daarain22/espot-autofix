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
 * $Domain____:$
 * $Namespace_:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 **********************************************************************************************************************
</BASDKey>*/

/* <component>_MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
/**/
/* rba_Distab power on cleared variable : 8 bit size */
#if defined RBA_DISTAB_START_SEC_VAR_POWER_ON_CLEARED_8
    #undef  RBA_DISTAB_START_SEC_VAR_POWER_ON_CLEARED_8
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.porst_clrd.a1" awB
#elif defined RBA_DISTAB_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #undef    RBA_DISTAB_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #pragma section

/* rba_Distab variable : 8 bit size*/
#elif defined RBA_DISTAB_START_SEC_VAR_CLEARED_8
    #undef    RBA_DISTAB_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_VAR_CLEARED_8
    #undef    RBA_DISTAB_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"

/* rba_Distab variable : 16 bit size*/
#elif defined RBA_DISTAB_START_SEC_VAR_CLEARED_16
    #undef    RBA_DISTAB_START_SEC_VAR_CLEARED_16
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_VAR_CLEARED_16
    #undef    RBA_DISTAB_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"

/* rba_Distab variable : 32 bit size*/
#elif defined RBA_DISTAB_START_SEC_VAR_CLEARED_32
    #undef    RBA_DISTAB_START_SEC_VAR_CLEARED_32
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_VAR_CLEARED_32
    #undef    RBA_DISTAB_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

/* rba_Distab Calibration: 8 bit size */
#elif defined RBA_DISTAB_START_SEC_CALIB_8
    #undef    RBA_DISTAB_START_SEC_CALIB_8
    #define BSW_START_SEC_CALIB_8
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_CALIB_8
    #undef    RBA_DISTAB_STOP_SEC_CALIB_8
    #define BSW_STOP_SEC_CALIB_8
    #include "Bsw_MemMap.h"

/* rba_Distab Calibration: 16 bit size */
#elif defined RBA_DISTAB_START_SEC_CALIB_16
    #undef    RBA_DISTAB_START_SEC_CALIB_16
    #define BSW_START_SEC_CALIB_16
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_CALIB_16
    #undef    RBA_DISTAB_STOP_SEC_CALIB_16
    #define BSW_STOP_SEC_CALIB_16
    #include "Bsw_MemMap.h"

/* Distab ED-Ram sections */
#elif defined RBA_DISTAB_START_SEC_DATA_READ
    #undef    RBA_DISTAB_START_SEC_DATA_READ
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.rba_distab_read" a
#elif defined RBA_DISTAB_STOP_SEC_DATA_READ
    #undef    RBA_DISTAB_STOP_SEC_DATA_READ
    #pragma section

#elif defined RBA_DISTAB_START_SEC_DATA_READSVBB
    #undef    RBA_DISTAB_START_SEC_DATA_READSVBB
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".data.rba_distab_readSvbb" a
#elif defined RBA_DISTAB_STOP_SEC_DATA_READSVBB
    #undef    RBA_DISTAB_STOP_SEC_DATA_READSVBB
    #pragma section

#elif defined RBA_DISTAB_START_SEC_DATA_WRITE
    #undef    RBA_DISTAB_START_SEC_DATA_WRITE
    /* MISRA RULE 3.4 VIOLATION: MemMap header concept - pragma is required */
    #pragma section ".bss.rba_distab_write" awB
#elif defined RBA_DISTAB_STOP_SEC_DATA_WRITE
    #undef    RBA_DISTAB_STOP_SEC_DATA_WRITE
    #pragma section

/* Distab Trace Distab Section*/
#elif defined RBA_DISTAB_START_SEC_TBM_WRITE
    #undef    RBA_DISTAB_START_SEC_TBM_WRITE
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_TBM_WRITE
    #undef    RBA_DISTAB_STOP_SEC_TBM_WRITE
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"

/* rba_Distab constants */
#elif defined RBA_DISTAB_START_SEC_CONST_32
    #undef    RBA_DISTAB_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_CONST_32
    #undef    RBA_DISTAB_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"

/* rba_Distab code section*/
#elif defined RBA_DISTAB_START_SEC_CODE
    #undef    RBA_DISTAB_START_SEC_CODE
    #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
#elif defined RBA_DISTAB_STOP_SEC_CODE
    #undef    RBA_DISTAB_STOP_SEC_CODE
    #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"

#else
    #error "unknown MemMap define"
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:$
**********************************************************************************************************************
</BASDKey>*/
