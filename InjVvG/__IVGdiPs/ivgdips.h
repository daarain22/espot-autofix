
#ifndef INJVLVPS_H
#define INJVLVPS_H

/************************************************************************/
/* Includes */
/************************************************************************/
#include "common.h"
#include "bitutil.h"
#include "srvb.h"
#include "cdrv_memlay.h"
#include "cdrv_shared.h"
#include "fsc.h"
#if (ECU_GENR_SY == 6)
#include "Std_Types.h"
#endif
/************************************************************************/
/* Defines */
/************************************************************************/

/* The following define is missing for MDG1, this is a temporary solution,
 * which should be removed in the incoming versions */
#if (ECU_GENR_SY == 6)
#ifndef FSCINJS_NUM_BANKS
#define FSCINJS_NUM_BANKS       RBA_IOEXTFSCINJS_NUM_BANKS
#endif
#endif

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

	/* public functions */
extern void IVGdiPs_Ini(void);

	/* Prototypes of the I/O functions                                                                */

CODE_FAST( bool  InjVlvPs_Dia_RequestWDA (uint8 InjVlvPs_ChipNr_ui8) );
CODE_FAST( uint8 InjVlvPs_Dia_ReadWDA (uint8 InjVlvPs_ChipNr_ui8) );
CODE_FAST( void  InjVlvPs_Dia_SetLokAbmMask(uint8 temp_abm_mask_u8) );

#if (ECU_GENR_SY == 6)
CODE_FAST( Std_ReturnType InjVlv_requestABE(void) );
CODE_FAST( Std_ReturnType InjVlv_readABE(uint32 *stABE) );
#endif

INLINE_FUNCTION bool InjVlvPs_dia_requestWDA (uint8 InjVlvPs_ChipNr_ui8);
INLINE_FUNCTION uint8 InjVlvPs_dia_readWDA (uint8 InjVlvPs_ChipNr_ui8);

#if (SY_DHDEVOE == 1)
CODE_NORM( void   InjVlvPs_ConCJ_BnkEnable(uint8 bnkact_u8) );
#endif   /*  SY_DHDEVOE == 1  */

/**********************************************************************************************/
/* bool InjVlvPs_Dia_RequestWDA (uint8 InjVlvPS_ChipNr_u8)                                    */
/* Wird z.B. von ueberwachungsfunktionen aufgerufen. Es wird eine Anfrage an den Fsc-Core     */
/* gestellt, zum Auslesen des Enable-Pin-Status der DGDI-S-Endstufe.                          */
INLINE_FUNCTION bool InjVlvPs_dia_requestWDA (uint8 InjVlvPs_ChipNr_ui8)
	{
	 return (InjVlvPs_Dia_RequestWDA (InjVlvPs_ChipNr_ui8));
	}
/**********************************************************************************************/
/* uint8 InjVlvPs_Dia_ReadWDA (uint8 InjVlvPS_ChipNr_u8)                                      */
/* Wird z.B. von Ueberwachungsfunktionen aufgerufen. Der Status des Enable-Pin der            */
/* DGDI-S-Endstufe wird zurueck gegeben.                                                      */
INLINE_FUNCTION uint8 InjVlvPs_dia_readWDA (uint8 InjVlvPs_ChipNr_ui8)
	{
	 return (InjVlvPs_Dia_ReadWDA (InjVlvPs_ChipNr_ui8));
	}

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetStrtSig                                                                */
/* Outputs the Start signal number corresponding to the given SW-cylinder                   */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Start signal number of the IC                                           */
/********************************************************************************************/
extern uint8 InjVlvPs_ConCJ_GetINJSNum(uint8 cyl);

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetCplCyl                                                                 */
/* Gives the complementary SW-cylinder                                                      */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Corresponding complementary cylinder                                    */
/********************************************************************************************/
extern sint8 InjVlvPs_ConCJ_GetCplCyl(uint8 cyl);

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetBnk                                                                    */
/* Gives the Bank associated to the SW-cylinder                                             */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Bank                                                                    */
/********************************************************************************************/
extern uint8 InjVlvPs_ConCJ_GetBnk(uint8 cyl);

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetStLine                                                                 */
/* Gives the stateline for the given SW-cylinder                                            */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Stateline                                                               */
/********************************************************************************************/
extern uint8 InjVlvPs_ConCJ_GetStLine(uint8 cyl);

/********************************************************************************************/
/* InjVlvPs_ConCJ_GetNrOfBnk                                                                */
/* Gives the number of banks available                                                      */
/* Parameter:       Cylinder number                                                         */
/* Return value:    Number of banks                                                         */
/********************************************************************************************/
extern uint8 InjVlvPs_ConCJ_GetNrOfBnk(void);

#endif   /* INJVLVPS_H */

