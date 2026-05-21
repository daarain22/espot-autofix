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
</RBHead>*/

#ifndef RBA_BYPDRV_H
#define RBA_BYPDRV_H


//#include "rba_BypDrv_Cfg.h"

#define rba_BypDrv_CodeGen(IpName, InputValue) (InputValue)

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


/* Functions */
#if (RBA_BYP_ENABLE != 0)

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

extern uint32 rba_BypDrv_Read32(
                                uint32 Value_u32
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern uint16 rba_BypDrv_Read16(
                                uint16 Value_u16
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );


extern uint8 rba_BypDrv_Read8(
                                uint8 Value_u8
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern float32 rba_BypDrv_Readf32(
                                float32 Value_f32
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern sint32 rba_BypDrv_Adds32(
                                sint32 xValue_s32,
                                sint32 xMin_s32,
                                sint32 xMax_s32
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern uint32 rba_BypDrv_Addu32(
                                uint32 xValue_u32,
                                uint32 xMin_u32,
                                uint32 xMax_u32
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern sint16 rba_BypDrv_Adds16(
                                sint16 xValue_s16,
                                sint16 xMin_s16,
                                sint16 xMax_s16
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern uint16 rba_BypDrv_Addu16(
                                uint16 xValue_u16,
                                uint16 xMin_u16,
                                uint16 xMax_u16
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern sint8 rba_BypDrv_Adds8(
                                sint8 xValue_s8,
                                sint8 xMin_s8,
                                sint8 xMax_s8
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern uint8 rba_BypDrv_Addu8(
                                uint8 xValue_u8,
                                uint8 xMin_u8,
                                uint8 xMax_u8
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );

extern float32 rba_BypDrv_Addf32(
                                float32 xValue_f32,
                                float32 xMin_f32,
                                float32 xMax_f32
                                #if ( (RBA_BYP_ETK_ENABLE) != 0)
                                , volatile const rba_BypEtk_TabStructImpl_tst* const EtkVectorChannelTable_cpvcs
                                #endif
                                #if ( (RBA_BYP_INT_ENABLE != 0) || (RBA_BYP_XCP_ENABLE != 0) )
                                , const uint32 idxHookTable_cu32
                                #endif
                             );


#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_ENABLE != 0) */
#endif


/* RBA_BYPDRV_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
