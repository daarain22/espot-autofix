/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 * $FDEF______:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef _CODEGEN_HWE_EEP_H
#define _CODEGEN_HWE_EEP_H


#define Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)    Eep_ReadRam(EEP_Index,&(xRdBuf))

#define Eep_WriteRam_SnglVal(EEP_Index,xWrBuf)   Eep_WriteRam(EEP_Index,&(xWrBuf))


/*Macros added for EBY-698*/
#define EEP_READRAM_CONT_ADV_U8_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_CONT_ADV_U16_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_CONT_ADV_U32_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_CONT_ADV_S8_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_CONT_ADV_S16_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_CONT_ADV_S32_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_CONT_ADV_REAL_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)

#define EEP_READRAM_SDISC_ADV_S8_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_SDISC_ADV_S16_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_SDISC_ADV_S32_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)

#define EEP_READRAM_UDISC_ADV_U8_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_UDISC_ADV_U16_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)
#define EEP_READRAM_UDISC_ADV_U32_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)		Eep_ReadRam(EEP_Index,xRdBuf)

#define EEP_READRAM_LOGIC_ADV_BOOL_Eep_ReadRam_SnglVal(EEP_Index,xRdBuf)	Eep_ReadRam(EEP_Index,xRdBuf)





#endif  /*#ifndef _CODEGEN_HWE_EEP_H*/

