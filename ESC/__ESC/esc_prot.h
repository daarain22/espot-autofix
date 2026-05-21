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

#ifndef _ESC_PROT_H
#define _ESC_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  private interface of ESC
 *
 * \scope INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#ifdef RBA_MEMLAY_DATA_RAM_ALL
/* use CPU instanced memory instead of an array element for each core */
/* IFX supports lokal RAM adressing in hardware. For JDP it is emulated with small adressing */
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#    if (__GNUC__ >= 4)

extern sint32 ESC_tiSampStack[ESC_DT_NESTING_DEPTH] 	__attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));
extern sint8  ESC_ctStackPtr   __attribute__ ((asection(".zbss.ram_all.a1","f=awBz")));
extern uint8  ESC_stErr        __attribute__ ((asection(".zbss.ram_all.a1","f=awBz")));	


#    else

extern sint32 ESC_tiSampStack[ESC_DT_NESTING_DEPTH] __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));
extern sint8  ESC_ctStackPtr  __attribute__ ((asection(".zbss.ram_all.a1","f=awz")));
extern uint8  ESC_stErr       __attribute__ ((asection(".zbss.ram_all.a1","f=awz")));


#    endif

#  else

extern sint32 ESC_tiSampStack[ESC_DT_NESTING_DEPTH] __attribute__ ((asection(".sbss.ram_all.a4","f=awBs")));
extern sint8  ESC_ctStackPtr  __attribute__ ((asection(".sbss.ram_all.a1","f=awBs")));
extern uint8  ESC_stErr       __attribute__ ((asection(".sbss.ram_all.a1","f=awBs")));


#  endif


#endif


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
extern void ESC_PushSampTime( sint32 tiSampNew );

/* _ESC_PROT_H */
#endif
