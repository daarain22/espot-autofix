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

#ifndef _DEVLIB_PWRSTGSTATE_INL_H                       /* protect multiple includes              */
#define _DEVLIB_PWRSTGSTATE_INL_H                       /* obsolete when consolidation is ready   */
/**
 ***************************************************************************************************
 * \moduledescription
 *                      Inline header for variant is powerstage state evaluation
 *
 * \scope               [INTERN]
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Static variables
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#if (DEVLIB_PWRSTGSTATE_INLINE_ENABLE != 0)
    #define DEVLIB_PWRSTGSTATE_INLINE LOCAL_INLINE /*inline implementation for DevLib is  on */
#else
    #define DEVLIB_PWRSTGSTATE_INLINE                  /*inline implementation for DevLib is  off*/
#endif

/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */


DEVLIB_PWRSTGSTATE_INLINE void DevLib_PsState_Var( uint16 *stPs );

DEVLIB_PWRSTGSTATE_INLINE void DevLib_PsState_IniVar( void );

/*
 ***************************************************************************************************
 * Defines used only in this file
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */
    DEVLIB_PWRSTGSTATE_INLINE void DevLib_PsState_Var( uint16 *stPs )
    {
       /* To avoid compiler varning */
       PARAM_UNUSED(stPs);
    }

/***************************************************************************************************
 * Inline function to initialize bits 6&7 of powerstage
 ***************************************************************************************************
*/
    DEVLIB_PWRSTGSTATE_INLINE void DevLib_PsState_IniVar( void )
    {
       return;
    }


#endif
