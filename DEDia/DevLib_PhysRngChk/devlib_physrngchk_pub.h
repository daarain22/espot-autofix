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

#ifndef _DEVLIB_PHYSRNGCHK_PUB_H                        /* protect multiple includes              */
#define _DEVLIB_PHYSRNGCHK_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 * This module provides the function for "Physical range check for the Sensors".
 * This function will be called in the VD of the Sensor DEs.
 *
 ***************************************************************************************************
 */ 
/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */

/* Structure for the Physical range in 16 bits (integer) */
 typedef struct
 { sint16 Min_C;        /* Minimum threshold for the Physical value */
   sint16 Max_C;        /* Maximum threshold for the Physical value */
 }DevLib_PhysRng_t;

 /* Structure for the Physical range in 32 bits (float) */
 typedef struct
 { real32 Min_r32_C;        /* Minimum threshold for the Physical value */
   real32 Max_r32_C;        /* Maximum threshold for the Physical value */
 }DevLib_PhysRng_r32_t;
 
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
/* Prototype for function Physical Range Check supporting 16-bit sensed physical value */
__PRAGMA_USE__CODE__devlib__HighSpeed__START
void DevLib_PhysRngChk(
     const sint16                PhysVal          /* Sensed physical value supported by sint16 */
   , const DevLib_PhysRng_t     *PhysValRng       /* Pointer to the physical value range supported by sint16 */
   , const DSM_DFCType           DFC_PhysRngHi    /* DFC to report the Physical range high fault*/
   , const DSM_DFCType           DFC_PhysRngLo    /* DFC to report the Physical range low fault */
   , const DSM_FIdType           FId_PhysRngChk   /* FId to inhibit the physical out of range check*/
   , const bool                  stPhysRngChkDis  /* Physical range check disable status */
   , const sint32                dT               /* Scheduling time of the Calling process */
  );
__PRAGMA_USE__CODE__devlib__HighSpeed__END

/* Prototype for function Physical Range Check supporting 32-bit sensed physical value */
__PRAGMA_USE__CODE__devlib__HighSpeed__START
void DevLib_PhysRngChk_r32(
     const real32                 PhysVal_r32       /* Sensed physical value supported by real32 */
   , const DevLib_PhysRng_r32_t  *PhysValRng_pr32   /* Pointer to the physical value range supported by real32 */
   , const DSM_DFCType            DFC_PhysRngHi     /* DFC to report the Physical range high fault*/
   , const DSM_DFCType            DFC_PhysRngLo     /* DFC to report the Physical range low fault */
   , const DSM_FIdType            FId_PhysRngChk    /* FId to inhibit the physical out of range check*/
   , const bool                   stPhysRngChkDis   /* Physical range check disable status */
   , const sint32                 dT                /* Scheduling time of the Calling process */
  );
__PRAGMA_USE__CODE__devlib__HighSpeed__END

/* _DEVLIB_PHYSRNGCHK_PUB_H                                                                       */
#endif
