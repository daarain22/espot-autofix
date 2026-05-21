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

#ifndef _AVS_PRIV_H
#define _AVS_PRIV_H


/**
 ***************************************************************************************************
 * \moduledescription
 * Private headerfile for module AVS
 *
 * \scope              INTERN
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__avs__LowSpeed__START
void Avs_Proc_Ini(void);
__PRAGMA_USE__CODE__avs__LowSpeed__END

__PRAGMA_USE__CODE__avs__HighSpeed__START
/* OLD extern uint Avs_GetValueDirect(uint idxAdjVal_ui, uint8* AdjValBuf_pu8); */
extern AVS_GetReturn_t Avs_GetValueDirect(AVS_Id_t id, AVS_BufMSB_t* buffer);
/* OLD extern uint Avs_SetValueDirect(uint idxAdjVal_ui, const uint8* const AdjValBuf_pu8); */
extern AVS_SetReturn_t Avs_SetValueDirect(AVS_Id_t id, AVS_BufMSB_t* buffer);


__PRAGMA_USE__CODE__avs__HighSpeed__END



/* Pointer to the internal buffer of AdjVal. Used in the function Avs_StoreValue */
__PRAGMA_USE__avs__50ms_1s__InitRAM__x32__START
extern AVS_BufMSB_t* const Avs_AdjValBuf_pu8;
__PRAGMA_USE__avs__50ms_1s__InitRAM__x32__END



/* AdjVal configuration table */
__PRAGMA_USE__avs__50ms_1s__constant__s32__START
extern Avs_AdjValCfgTab_t const Avs_AdjValCfgTab_cs[];
__PRAGMA_USE__avs__50ms_1s__constant__s32__END

/* variable to check if the adjustment value is in use or not */
__PRAGMA_USE__avs__1_5ms__RAM__arr8__START
extern uint8 Avs_Adjval_InUse_AU8[];
__PRAGMA_USE__avs__1_5ms__RAM__arr8__END


#endif /* _AVS_PRIV_H */
