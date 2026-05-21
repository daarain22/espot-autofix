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
* $Namespace_:\Comp\rba_BCL$
* $Class_____:H$
* $Name______:rba_BCL_Core_MemMap$
* $Variant___:AR40._IFX.6.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

/*
 * MemMap configuration example for IFX
 */

/* There is intentionally no header guard used in this file! */

/************************************************************
 * Type definitions
 */

/************************************************************
 * C preprocessor definitions
 */

/* 
 * CORE Module Memory Layout
 */


#if defined rba_BCL_Core_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Core_START_SEC_CODE
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended. */

#elif defined rba_BCL_Core_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Core_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Core_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Core_START_SEC_CONST_32

#elif defined  rba_BCL_Core_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Core_STOP_SEC_CONST_32


/* 
 * BLKC Module Memory Layout
 */
 
 
#elif defined rba_BCL_Blkc_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Blkc_START_SEC_CODE
    
#elif defined rba_BCL_Blkc_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Blkc_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Blkc_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Blkc_START_SEC_CONST_32

#elif defined  rba_BCL_Blkc_STOP_SEC_CONST_32
   #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Blkc_STOP_SEC_CONST_32

/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Blkc_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Blkc_START_SEC_CONST_8

#elif defined  rba_BCL_Blkc_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Blkc_STOP_SEC_CONST_8


/* 
 * DEM Module Memory Layout
 */
 
 
#elif defined rba_BCL_Dem_START_SEC_CODE
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Dem_START_SEC_CODE
    
#elif defined rba_BCL_Dem_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Dem_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Dem_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Dem_START_SEC_CONST_32

#elif defined  rba_BCL_Dem_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Dem_STOP_SEC_CONST_32

/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Dem_START_SEC_CONST_8		
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Dem_START_SEC_CONST_8

#elif defined  rba_BCL_Dem_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Dem_STOP_SEC_CONST_8
		
	
	
/* 
 * DRBG Module Memory Layout
 */	
 
 
#elif defined rba_BCL_Drbg_START_SEC_CODE	
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Drbg_START_SEC_CODE
    
#elif defined rba_BCL_Drbg_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Drbg_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Drbg_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Drbg_START_SEC_CONST_32

#elif defined  rba_BCL_Drbg_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Drbg_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Drbg_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Drbg_START_SEC_CONST_8

#elif defined  rba_BCL_Drbg_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Drbg_STOP_SEC_CONST_8
	
	
/* 
 * HASH Module Memory Layout
 */	
 
 
#elif defined rba_BCL_Hash_START_SEC_CODE		
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Hash_START_SEC_CODE
    
#elif defined rba_BCL_Hash_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Hash_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Hash_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Hash_START_SEC_CONST_32

#elif defined  rba_BCL_Hash_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Hash_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Hash_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Hash_START_SEC_CONST_8

#elif defined  rba_BCL_Hash_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Hash_STOP_SEC_CONST_8
	
	
/* 
 * KEM Module Memory Layout
 */	
 
 
#elif defined rba_BCL_Kem_START_SEC_CODE		
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Kem_START_SEC_CODE
    
#elif defined rba_BCL_Kem_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Kem_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Kem_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_START_SEC_CONST_32

#elif defined  rba_BCL_Kem_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Kem_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_START_SEC_CONST_8

#elif defined  rba_BCL_Kem_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_STOP_SEC_CONST_8
    
    /* Global/static variables with 8 bit alignment */ 
#elif defined  rba_BCL_Kem_START_SEC_VAR_CLEARED_8
    #define BSW_START_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_START_SEC_VAR_CLEARED_8	
	
#elif defined  rba_BCL_Kem_STOP_SEC_VAR_CLEARED_8            
    #define BSW_STOP_SEC_VAR_CLEARED_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_STOP_SEC_VAR_CLEARED_8
	
	/* Global/static variables with 32 bit alignment */ 
#elif defined  rba_BCL_Kem_START_SEC_VAR_CLEARED_32                 
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_START_SEC_VAR_CLEARED_32	
	
#elif defined  rba_BCL_Kem_STOP_SEC_VAR_CLEARED_32                 
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Kem_STOP_SEC_VAR_CLEARED_32
    


/* 
 * MAC Module Memory Layout
 */	
 
 
#elif defined rba_BCL_Mac_START_SEC_CODE			
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Mac_START_SEC_CODE
    
#elif defined rba_BCL_Mac_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Mac_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Mac_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Mac_START_SEC_CONST_32

#elif defined  rba_BCL_Mac_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Mac_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Mac_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Mac_START_SEC_CONST_8

#elif defined  rba_BCL_Mac_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Mac_STOP_SEC_CONST_8	
	
	
	
/* 
 * MISC Module Memory Layout
 */	
 
 
#elif defined rba_BCL_Misc_START_SEC_CODE			
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Misc_START_SEC_CODE
    
#elif defined rba_BCL_Misc_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Misc_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Misc_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Misc_START_SEC_CONST_32

#elif defined  rba_BCL_Misc_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Misc_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Misc_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Misc_START_SEC_CONST_8

#elif defined  rba_BCL_Misc_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Misc_STOP_SEC_CONST_8	
		
/* Global/static variables with 32 bit alignment */ 
#elif defined  rba_BCL_Misc_START_SEC_VAR_CLEARED_32                 
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Misc_START_SEC_VAR_CLEARED_32

#elif defined  rba_BCL_Misc_STOP_SEC_VAR_CLEARED_32
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Misc_STOP_SEC_VAR_CLEARED_32   


/* 
 * NAE Module Memory Layout
 */	
 
 
#elif defined rba_BCL_Nae_START_SEC_CODE			
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Nae_START_SEC_CODE
    
#elif defined rba_BCL_Nae_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Nae_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Nae_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Nae_START_SEC_CONST_32

#elif defined  rba_BCL_Nae_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Nae_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Nae_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Nae_START_SEC_CONST_8

#elif defined  rba_BCL_Nae_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Nae_STOP_SEC_CONST_8	
			
	
/* 
 * PKC Module Memory Layout
 */	
 
 
#elif defined rba_BCL_PkC_START_SEC_CODE			
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_PkC_START_SEC_CODE
    
#elif defined rba_BCL_PkC_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_PkC_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_PkC_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_PkC_START_SEC_CONST_32

#elif defined  rba_BCL_PkC_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_PkC_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_PkC_START_SEC_CONST_8
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_PkC_START_SEC_CONST_8

#elif defined  rba_BCL_PkC_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_PkC_STOP_SEC_CONST_8	
			
		
		
/* 
 * SIG Module Memory Layout
 */	
 
 
#elif defined rba_BCL_Sig_START_SEC_CODE			
    #define  BSW_START_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Sig_START_SEC_CODE
    
#elif defined rba_BCL_Sig_STOP_SEC_CODE
    #define  BSW_STOP_SEC_CODE
    #include "Bsw_MemMap.h"
    #undef rba_BCL_Sig_STOP_SEC_CODE

/* Constants with 32 bit alignment */ 
#elif defined  rba_BCL_Sig_START_SEC_CONST_32
    #define BSW_START_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Sig_START_SEC_CONST_32

#elif defined  rba_BCL_Sig_STOP_SEC_CONST_32
    #define BSW_STOP_SEC_CONST_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Sig_STOP_SEC_CONST_32
	
/* Constants with 8 bit alignment */ 
#elif defined  rba_BCL_Sig_START_SEC_CONST_8	
    #define BSW_START_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Sig_START_SEC_CONST_8

#elif defined  rba_BCL_Sig_STOP_SEC_CONST_8
    #define BSW_STOP_SEC_CONST_8
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Sig_STOP_SEC_CONST_8	
	
/* Global/static variables with 32 bit alignment */ 
#elif defined  rba_BCL_Sig_START_SEC_VAR_CLEARED_32                 
    #define BSW_START_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Sig_START_SEC_VAR_CLEARED_32	
	
#elif defined  rba_BCL_Sig_STOP_SEC_VAR_CLEARED_32                 
    #define BSW_STOP_SEC_VAR_CLEARED_32
    #include "Bsw_MemMap.h"
    #undef  rba_BCL_Sig_STOP_SEC_VAR_CLEARED_32		
			
	
#else
    #error "No valid memmap constant defined before including rba_BCL_Core_MemMap.h"

#endif 



/************************************************************
 * Public declarations
 */

/************************************************************
 * Inline functions
 */


/* There is intentionally no header guard used in this file! */

/*
 * End of auto-generated export source ----------------------------------------
 */

 /*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40._IFX.6.0.0; 2     09.12.2014 BRH4ABT
*   Adaptation since there was a change in BSW_MemMap.h.
* 
* AR40._IFX.6.0.0; 1     02.12.2014 BRH4ABT
*   Remove of unnecessary comments.
* 
* AR40._IFX.6.0.0; 0     01.12.2014 BRH4ABT
*   Inital version
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_BCL_Core_MemMap$
**********************************************************************************************************************
</BASDKey>*/