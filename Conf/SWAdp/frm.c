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
/**************************************************************************************************/
/*                                                                                                */
/* (C) This information is confidential. Further transmission without the                         */
/*     expressed written consent of ROBERT BOSCH GmbH is not allowed.                             */
/*                                                                                                */
/**************************************************************************************************/
/*                                                                                                */
/* FUNCTIONAL DESCRIPTION: This is a dummy header file for build purposes    */
/*                                                                                                */
/*                                                                                                */
/**************************************************************************************************/

#include "common.h"
#include "frm.h"
#include "accpr.h"

const uint32 Frm_0x00_cu32  = 0x0ul;
const sint32 Frm_0x01_cs32        = 0x01;
const sint32 Frm_0x00_cs32 = 0x00;
//const uint32 Frm_0x3FC = 0x3FC;
const uint32 Frm_0xFFFE          = 0xFFFE;
const uint32 Frm_0xFFFFFFFE      = 0xFFFFFFFE ;
const uint32 Frm_0x3FFF          = 0x3FFF;
const uint32 Frm_0x3FFE          = 0x3FFE;
const uint32 Frm_0xFFFFF         = 0xFFFFF;
const uint32 Frm_0xFFFFE         = 0xFFFFE;
const uint32 Frm_0xFFFFFF        = 0xFFFFFFul;
const uint32 Frm_0xFFFFFFFF      = 0xFFFFFFFF;

//const uint32 Frm_0xFE            = 0xFE;
const uint32 Frm_0xFFFC          = 0xFFFC;
const uint32 Frm_0xFFFD          = 0xFFFD ;
const uint32 Frm_0x1FFE          = 0x1FFE;
const uint32 Frm_0xFFE           = 0xFFE;
const uint32 Frm_0xFFF           = 0xFFF;
const uint32 Frm_0xFFFF          = 0xFFFF;

//const uint32 Frm_0x00            = 0x00ul;
const uint32 Frm_0x01            = 0x01ul;
const uint32 Frm_0x02            = 0x02ul;
const uint32 Frm_0x03            = 0x03ul;
const uint32 Frm_0x04            = 0x04ul;
const uint32 Frm_0x07            = 0x07ul;
const uint32 Frm_0x0E            = 0x0Eul;
const uint32 Frm_0x3E            = 0x3Eul;
const uint32 Frm_0x3F            = 0x3Ful;
const uint32 Frm_0x64            = 0x64ul;
const uint32 Frm_0x7F            = 0x7Ful;
const uint32 Frm_0x0F            = 0x0Ful;
const uint32 Frm_0x1FF           = 0x1FFul;
const uint32 Frm_0x1F            = 0x1Ful;
const uint32 Frm_0x1C            = 0x1Cul;
const uint32 Frm_0x1E            = 0x1Eul;
const uint32 Frm_0xFE00          = 0xFE00ul;
const uint32 Frm_0xFF00          = 0xFF00ul;
const uint32 Frm_0xE4            = 0xE4ul;
const uint32 Frm_0xFA            = 0xFAul;
const uint32 Frm_0xFB            = 0xFBul;
const uint32 Frm_0x7FE           = 0x7FEul;
const uint32 Frm_0x7FF           = 0x7FFul;
const uint32 Frm_0xF9            = 0xF9ul;
const uint32 Frm_0xFD            = 0xFDul;
const uint32 Frm_0xB9            = 0xB9ul;
const uint32 Frm_0x80            = 0x80ul;

const uint32 Frm_0xFF            = 0xFF;
const uint32 Frm_0x1FE           = 0x1FE;
const uint32 Frm_0x1FD           = 0x1FD;
const uint32 Frm_0x3FA           = 0x3FA;
const uint32 Frm_0x3FC           = 0x3FC;
const uint32 Frm_0x3FD           = 0x3FD;
const uint32 Frm_0x3FE           = 0x3FE;
const uint32 Frm_0x3FF           = 0x3FF;
const uint32 Frm_0x1FFF          = 0x1FFF;
const uint32 Frm_0x1F40          = 0x1F40;
const sint32 Frm_tTempCels_60     = COM_TEMPCELS_60;

uint8  Can_MsgStatus_u8[CAN_MSG_OBJ_LEN_E];

const Can_MsgConfig_t Can_MsgDetails_cs[];

uint32 Frm_PhyConvINT2CAN       ( sint32 msgval
                               , const sint32 slope_s32
                               , const sint32 trans_off_s32
                               , const uint32 dFactRes_u32
                               , const uint32 dIntRes_u32
                               )
{
    uint retval_u32 = 1;  /* Indicate to user that the frame was not received  */
    PARAM_UNUSED(msgval);
    PARAM_UNUSED(slope_s32);
    PARAM_UNUSED(trans_off_s32);
    PARAM_UNUSED(dFactRes_u32);
    PARAM_UNUSED(dIntRes_u32);

    return((uint32)retval_u32);
}

sint32 Frm_PhyConvCAN2INT( uint32 msgval,
                            const sint32 slope_s32,
                            const sint32 trans_off_s32,
                            const uint32 dFactRes_u32,
                            const uint32 dIntRes_u32
                          )
{
    uint retval_s32 = 1;  /* Indicate to user that the frame was not received  */
    PARAM_UNUSED(msgval);
    PARAM_UNUSED(slope_s32);
    PARAM_UNUSED(trans_off_s32);
    PARAM_UNUSED(dFactRes_u32);
    PARAM_UNUSED(dIntRes_u32);

    return((uint32)retval_s32);
}

const FrmSch_SchedMsgTab_t *FrmSch_SchedLocal_ps;

const Frm_Ipdu_t Frm_Ipdu_acs []={{0,0,0,0,NULL,NULL,0,NULL,NULL,NULL,NULL,NULL,NULL,NULL,0}};

const FrmSch_SchedMsgTab_t FrmSch_SchedTab_cs[] =
{

    /* schedule count,   initvalue,  Variant mode,   timeout count ,   Dsm*/
       {0,                0,          NULL,            0,               0,            NULL}

};

uint8 Com_xTSK06MonBuf[8];

const Frm_Ipdu_t *Frm_ipdu_pcs;

bool FrmSch_GetNewMsg(uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
    return(TRUE);
}

void FrmSch_InitTimeoutDsm( uint stResult,bool stTest,uint stDebounce, uint stAttributes )
{
    PARAM_UNUSED(stResult);
    PARAM_UNUSED(stTest);
    PARAM_UNUSED(stDebounce);
    PARAM_UNUSED(stAttributes);
}

bool FrmSch_DisTimeoutDsmRep (uint8 framehdl_u8,uint8 errorstate_u8)
{
    PARAM_UNUSED(framehdl_u8);
    PARAM_UNUSED(errorstate_u8);
    return(TRUE);
}

bool FrmSch_EnTimeoutDsmRep (uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
    return(TRUE);
}

bool FrmSch_EnableFrame(uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
    return(TRUE);
}

bool FrmSch_DisableFrame(uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
    return(TRUE);
}

bool FrmSch_GetEnableFrameStatus(uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
    return(TRUE);
}

bool FrmSch_GetFrmRxOnce(uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
    return(TRUE);
}

void Frm_ResetChkDSMDtValue (uint8 frmhdl_u8)
{
    PARAM_UNUSED(frmhdl_u8);
}

void Frm_ResetPeriodCtr ( uint8 frmhdl_u8 )
{
    PARAM_UNUSED(frmhdl_u8);
}

uint8 FrmSch_EventTransfer(uint8 frmHandle_u8,uint8 direction_u8)
{
    PARAM_UNUSED(frmHandle_u8);
    PARAM_UNUSED(direction_u8);
    return (TRUE);
}

void FrmSch_EnTxFrmEnTimerCnt (uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
}

void FrmSch_DisTxFrmEnTimerCnt (uint8 framehdl_u8)
{
    PARAM_UNUSED(framehdl_u8);
}

bool Can_EnableMsg(uint16 canhdl_u16)
{
    PARAM_UNUSED(canhdl_u16);
    return(TRUE);
}

bool Can_DisableMsg(uint16 canhdl_u16)
{
    PARAM_UNUSED(canhdl_u16);
    return(TRUE);
}

uint8 Can_ReceiveMsg(uint16 msgHandle_u16, uint32 *msgId_pu32, uint8 *msgDlc_pu8 , uint8 *msgData_pu8)
{
	PARAM_UNUSED(msgHandle_u16);
	PARAM_UNUSED(msgId_pu32);
    PARAM_UNUSED(msgDlc_pu8);
	PARAM_UNUSED(msgData_pu8);
	return(TRUE);
}


uint8 Can_ReadMsgBuffer(uint16 msgHandle_u16)
{
	PARAM_UNUSED(msgHandle_u16);
    /* Return the corresponding data length */
    return(0x01);
}


bool Can_StartNode(uint8 node_u8)
{
	PARAM_UNUSED(node_u8);
	return TRUE;
}	


bool Can_StopNode(uint8 node_u8)
{
	PARAM_UNUSED(node_u8);
	return TRUE;
}

MEMLAY_USE_PROTRAM(uint8, SyC_stPostDrvFin);

