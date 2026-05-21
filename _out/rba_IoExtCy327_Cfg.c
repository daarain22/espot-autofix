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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCy327_Prv.h"

#include "rba_MemLay.h"




#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

boolean rba_IoExtCy327_switchToIntrptMode_b;
boolean rba_IoExtCy327_stSpiInterruptMode_b= FALSE ;
boolean rba_IoExtCy327_CanTout_b = FALSE ;
boolean rba_IoExtCy327_stComErrHeal_ab[RBA_IOEXTCY327_NUM_CHIPS]; /* Heal Status communication error */
boolean rba_IoExtCy327_KeepAliveDrvErr_ab[RBA_IOEXTCY327_NUM_CHIPS]; /* Pheripheral Error */
boolean rba_IoExtCy327_stIniErr_ab[RBA_IOEXTCY327_NUM_CHIPS]; /*Initialization Error*/

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

uint8 rba_IoExtCy327_wak1_u8;
uint8 rba_IoExtCy327_wak2_u8;
uint8 rba_IoExtCy327_wak3_u8;
uint8 rba_IoExtCy327_ctComErr_au8[RBA_IOEXTCY327_NUM_CHIPS];  /* Communication Error Counter*/
uint8 rba_IoExtCy327_numLastTrans_u8  = RBA_IOEXTCY327_NOTRANS_E;
uint8 rba_IoExtCy327_ChipStep_u8;
uint8  rba_IoExtCy327_EvtPortCtrlNumTstpls_u8; /* config data for no. of testpulses*/

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_16BIT
#include RBA_IOEXTCY327_MEMMAP_H

rba_IoSigDio_idSignal_tu16 rba_IoExtCy327_xMcuDio_u16;
uint16 rba_IoExtCy327_EvtTstPlsOnTimeBegin_u16; /* config data for Offtime*/
uint16 rba_IoExtCy327_EvtTstPlsOnTimeEnd_u16;/*config data for ontime + offtime*/

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_16BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

rba_IoSigDio_stSignal_ten rba_IoExtCy327_xEvtPinStActive_e;
rba_IoSigDio_stSignal_ten rba_IoExtCy327_xEvtPinStIdle_e;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

uint8 rba_IoExtCy327_Init_u8;   // Cy327 init successful
uint8 rba_IoExtCy327_ComErr_ini;
uint8 rba_IoExtCy327_ComErrInitReg_ini;
Spi_DataType rba_IoExtCy327_xPowerSetBuffer_auo[RBA_IOEXTCY327_PWRSET_0_LEN];
Spi_DataType rba_IoExtCy327_xPowerSetInitRegBuffer_auo[RBA_IOEXTCY327_PWRSETINITREG_0_LEN];
Spi_DataType rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_STCREGSET_0_LEN];
uint16 rba_IoExtCy327_PwrLen_u16;
uint16 rba_IoExtCy327_PwrSetInitRegLen_u16;
uint16 rba_IoExtCy327_STCRegSetLen_u16;
uint16 rba_IoExtCy327_TI1Len_u16;
uint16 rba_IoExtCy327_TI2Len_u16;
rba_IoExtCy327_VarChipInfo_t rba_IoExtCy327_VarChipInfo_s;
uint32  rba_IoExtCy327_stIniErr_au32[RBA_IOEXTCY327_NUM_CHIPS]; /*Initialization Error*/

#define  RBA_IOEXTCY327_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

Spi_DataType  rba_IoExtCy327_xPowerGetBuffer_auo[RBA_IOEXTCY327_PWRGET_LEN] = {RBA_IOEXTCY327_PWRGET_SEQ};
Spi_DataType  rba_IoExtCy327_xNvramWriteBuffer_auo[RBA_IOEXTCY327_NVRWR_LEN] = {RBA_IOEXTCY327_NVRWR_SEQ};

#define  RBA_IOEXTCY327_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
uint32 ASWSettiStamp_u32; 
/*************************************************************  
 * rba_IoExtCy327_0_ASWSet_Seq_Callback_wrapper                                
 *************************************************************/ 
void rba_IoExtCy327_0_ASWSet_Seq_Callback_wrapper(void)                        
{                                                               
    ASWSettiStamp_u32 = rba_IoExtCy327_Timestamp();                                    
}                                                               
                                                                
uint32 QERGettiStamp_u32; 
/*************************************************************  
 * rba_IoExtCy327_0_QERGet_Seq_Callback_wrapper                                
 *************************************************************/ 
void rba_IoExtCy327_0_QERGet_Seq_Callback_wrapper(void)                        
{                                                               
    QERGettiStamp_u32 = rba_IoExtCy327_Timestamp();                                    
}                                                               
                                                                
uint32 TIMSettiStamp_u32; 
/*************************************************************  
 * rba_IoExtCy327_0_TIMSet_Seq_Callback_wrapper                                
 *************************************************************/ 
void rba_IoExtCy327_0_TIMSet_Seq_Callback_wrapper(void)                        
{                                                               
    TIMSettiStamp_u32 = rba_IoExtCy327_Timestamp();                                    
}                                                               
                                                                

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H


#define  RBA_IOEXTCY327_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoExtCy327_PbConfig_tst  *const rba_IoExtCy327_PbConfigTable_apst[RBA_IOEXTCY327_CFG_NUM_CONFIGSETS]=
{
/*******POSTBUILD DataSet for _4Cyl**********/
    &rba_IoExtCy327_PbConfigSet_4Cyl
};


#define  RBA_IOEXTCY327_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

#endif /** #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/




