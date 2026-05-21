/* FC_VariationPoint_START */   /* Needed for Code Stripper tool which make CUBAS code compatible to COMASSO */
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
* $Namespace_:\Comp\EcuM$
* $Class_____:H$
* $Name______:EcuM_Cfg_MemMap$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.6.1.0; 0     02.04.2015 JNA5COB
*   CSCRM00773746: EcuM Default shutdown cause
* 
* AR40.6.0.0; 0     22.12.2014 JNA5COB
*   CSCRM00726610:Improve ecuM Error Handling
* 
* AR40.5.0.0; 0     20.07.2014 RRJ2COB
*    CSCRM00668133 and CSCRM00636986 : BCT stop on Error And Input validation
* 
* AR40.4.0.0; 4     15.10.2013 JNA5COB
*   CSCRM00568408:Bug-fix Err3625
* 
* AR40.4.0.0; 3     03.09.2013 GNE1COB
*     CSCRM00558308: Review point updated
* 
* AR40.4.0.0; 2     29.08.2013 GNE1COB
*     CSCRM00558308 : Shutdown synchronization
* 
* AR40.4.0.0; 1     21.08.2013 JNA5COB
*   CSCRM00523739:Review points updated
* 
* AR40.4.0.0; 0     08.08.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
 </BASDKey>*/
/* FC_VariationPoint_END */   /* Needed for Code Stripper tool which make CUBAS code compatible to COMASSO */
/*********************************************************************************************************************
* CONTAINS THE ECUM-MEMMAP SEC CODE DECLARATIONS
*********************************************************************************************************************/

/* MemMap.h for AUTOSAR Memory Mapping R4.0 Rev 3 */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#define MEMMAP_ERROR






#if defined ECUM_START_SEC_VAR_CLEARED_8
    /*  8 bit */
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_CLEARED_8
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_VAR_CLEARED_16
    /* 16 bit */
    #define BSW_START_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_CLEARED_16
    #define BSW_STOP_SEC_VAR_CLEARED_16
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_VAR_CLEARED_32
    /* 32 bit */
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR


#elif defined ECUM_START_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_VAR_CLEARED_UNSPECIFIED
    /* Unspecified size */
    #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_VAR_POWER_ON_CLEARED_8
    /*  8 bit */
    /* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section ".bss.porst_clrd.a1" awB
    #undef ECUM_START_SEC_VAR_POWER_ON_CLEARED_8
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_8
 /* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section
    #undef ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_8
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    /* Unspecified size */
 /* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section ".bss.porst_clrd.ax" awB
    #undef ECUM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
 /* MISRA RULE 3.4 VIOLATION: using #pragma directive  - intended Memmory section needs  #pragma directive */
    #pragma section
    #undef ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR


#elif defined ECUM_START_SEC_VAR_SAVED_ZONE0_BOOLEAN
     #define BSW_START_SEC_SAVED_ZONE_8
     #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_VAR_SAVED_ZONE0_BOOLEAN
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_SAVED_ZONE0_BOOLEAN
    #define BSW_STOP_SEC_SAVED_ZONE_8
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_VAR_SAVED_ZONE0_BOOLEAN
    #undef MEMMAP_ERROR


#elif defined ECUM_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
    #define BSW_START_SEC_SAVED_ZONE_UNSPECIFIED
     #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
     #define BSW_STOP_SEC_SAVED_ZONE_UNSPECIFIED
     #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_CONST_8
    /*  8 bit */
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CONST_8
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_CONST_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CONST_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_CONST_16
    /* 16 bit */
    #define BSW_START_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CONST_16
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CONST_16
    #define BSW_STOP_SEC_CONST_16
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CONST_16
    #undef MEMMAP_ERROR


#elif defined ECUM_START_SEC_CONST_32
    /* 32 bit */
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CONST_32
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR


#elif defined ECUM_START_SEC_CONFIG_DATA_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CONFIG_DATA_8
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CONFIG_DATA_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CONFIG_DATA_8
    #undef MEMMAP_ERROR

/*
**********************************************************************************************************************
*   Config_Data_postbuild
**********************************************************************************************************************
*/

#elif defined ECUM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #define BSW_START_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #define BSW_STOP_SEC_CONST_UNSPECIFIED
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
    #undef MEMMAP_ERROR



#elif defined ECUM_START_SEC_CALLOUT_CODE
     #define BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef ECUM_START_SEC_CALLOUT_CODE
    #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CALLOUT_CODE
     #define BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef ECUM_STOP_SEC_CALLOUT_CODE
    #undef MEMMAP_ERROR

#elif defined ECUM_START_SEC_VAR_INIT_8
      #define BSW_START_SEC_VAR_INIT_8
      #include "Bsw_MemMap.h"
      #undef ECUM_START_SEC_VAR_INIT_8
      #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_VAR_INIT_8
      #define BSW_STOP_SEC_VAR_INIT_8
      #include "Bsw_MemMap.h"
      #undef ECUM_STOP_SEC_VAR_INIT_8
      #undef MEMMAP_ERROR

/*For all the sections defined in RTE have included via EcuM_MemMap.h file and redeclarations have been removed with the following mapping*/
#elif defined ECUM_START_SEC_CODE
   #define EcuM_START_SEC_CODE
   #include "EcuM_MemMap.h"
   #undef ECUM_START_SEC_CODE
   #undef MEMMAP_ERROR
#elif defined ECUM_STOP_SEC_CODE
   #define EcuM_STOP_SEC_CODE
   #include "EcuM_MemMap.h"
   #undef ECUM_STOP_SEC_CODE
   #undef MEMMAP_ERROR
#endif

#ifdef MEMMAP_ERROR
  #error "EcuM_Cfg_MemMap.h, wrong #pragma command"
#endif







/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.6.1.0; 0     02.04.2015 JNA5COB
*   CSCRM00773746: EcuM Default shutdown cause
* 
* AR40.6.0.0; 0     22.12.2014 JNA5COB
*   CSCRM00726610:Improve ecuM Error Handling
* 
* AR40.5.0.0; 0     20.07.2014 RRJ2COB
*    CSCRM00668133 and CSCRM00636986 : BCT stop on Error And Input validation
* 
* AR40.4.0.0; 4     15.10.2013 JNA5COB
*   CSCRM00568408:Bug-fix Err3625
* 
* AR40.4.0.0; 3     03.09.2013 GNE1COB
*     CSCRM00558308: Review point updated
* 
* AR40.4.0.0; 2     29.08.2013 GNE1COB
*     CSCRM00558308 : Shutdown synchronization
* 
* AR40.4.0.0; 1     21.08.2013 JNA5COB
*   CSCRM00523739:Review points updated
* 
* AR40.4.0.0; 0     08.08.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:EcuM_Cfg_MemMap$
**********************************************************************************************************************
</BASDKey>*/



