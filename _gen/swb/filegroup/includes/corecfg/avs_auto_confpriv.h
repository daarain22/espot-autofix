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

#ifndef _AVS_AUTO_CONFPRIV_H
#define _AVS_AUTO_CONFPRIV_H
/**
 ***************************************************************************************************
 * \moduledescription
 * Public header file for module Avs
 *
 * \scope               INTERN
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/**
    External declarations for function prototypes
*/
extern uint GbxNPos_VD_GetAvsRstFltStat(void);



typedef struct
{
    uint32 numDummy_u32;
    uint8 Avs_AdjValBuf_u8[2];
} Avs_AdjValBufStruct_t;

__PRAGMA_USE__avs__50ms_1s__RAM__s32__START
extern Avs_AdjValBufStruct_t Avs_AdjValBufStruct_s;
__PRAGMA_USE__avs__50ms_1s__RAM__s32__END


/* _AVS_AUTO_CONFPRIV_H */
#endif
