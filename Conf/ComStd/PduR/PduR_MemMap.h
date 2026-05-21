/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\PduR$
* $Class_____:H_TPL$
* $Name______:PduR_MemMap$
* $Variant___:AR40.17.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/* Copy write information as per the latest templates */

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: Precautions shall be taken in order to prevent the contents of a header file being included twice.
   But If protection is brought, then there will compilation error, Hence suppressed */
#define MEMMAP_ERROR

/* ============================   BSW   ============================ */

/*----------------------------------------------------------------------------*/
/* Constants with attributes that show that they reside in one segment for module configuration. */
/* Mostly for the Post Build modules and for the Configuration Data */
/* But right now it is unused as we support only selectable not loadable in Post Build */

/*----------------------------------------------------------------------------*/
/* To be used for calibration */
/*----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/* To be used for global or static constants */
/* All generated constant variables */
/*----------------------------------------------------------------------------*/


#if defined PDUR_START_SEC_CONST_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef PDUR_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined PDUR_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef PDUR_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

/*----------------------------------------------------------------------------*/
/* To be used for RAM buffers of variables saved in non volatile memory. */
/*----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/* To be used for all global or static variables that are never initialized. */
/* NOT USED */
/*----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/* used for variables that are never cleared and never initialized */
/* NOT USED */
/*----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/

/* Used for global or static variables that are
    cleared to zero after every reset */
#elif defined PDUR_START_SEC_VAR_CLEARED_BOOLEAN
    /*  BOOLEAN */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef PDUR_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined PDUR_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef PDUR_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

#elif defined PDUR_START_SEC_VAR_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef PDUR_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined PDUR_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef PDUR_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined PDUR_START_SEC_VAR_CLEARED_UNSPECIFIED
    /* UNSPECIFIED */
    #define BSW_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef PDUR_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined PDUR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef PDUR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined PDUR_START_SEC_VAR_INIT_BOOLEAN
    /*  BOOLEAN */
    #define BSW_START_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
    #undef PDUR_START_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined PDUR_STOP_SEC_VAR_INIT_BOOLEAN
    #define BSW_STOP_SEC_DEFAULT_RAM0_INIT_8
    #include "Bsw_MemMap.h"
    #undef PDUR_STOP_SEC_VAR_INIT_BOOLEAN
    #undef MEMMAP_ERROR

#elif defined PDUR_START_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_START_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef PDUR_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined PDUR_STOP_SEC_VAR_INIT_UNSPECIFIED
    #define BSW_STOP_SEC_DEFAULT_RAM0_INIT_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef PDUR_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR
/*----------------------------------------------------------------------------*/
/* used for variables that are cleared to zero only after power on reset */
/* NOT USED */
/*-----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/* used for variables that are initialized with values after every reset */
/* NOT USED */
/*----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/* used for variables that are initialized with values only after power on reset */
/* NOT USED */
/*----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------*/
/* DEFAULT				normal or slow access		cyclic variable >= 10ms  */
/*----------------------------------------------------------------------------*/
#elif defined PDUR_START_SEC_CODE
    #define  BSW_START_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
    #undef PDUR_START_SEC_CODE
    #undef MEMMAP_ERROR
#elif defined PDUR_STOP_SEC_CODE
    #define  BSW_STOP_SEC_DEFAULT_CODE
	#include "Bsw_MemMap.h"
    #undef PDUR_STOP_SEC_CODE
    #undef MEMMAP_ERROR

#elif defined MEMMAP_ERROR
    #error "PduR_MemMap.h, wrong #pragma command"
#endif
