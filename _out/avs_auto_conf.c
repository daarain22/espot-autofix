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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "avs_inf.h"
#include "avs_priv.h"
#include "avs_auto_confpriv.h"



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

uint8 Avs_CoVeh_AdapTransptModeReq_u8 = 0;
uint8 Avs_CoVeh_ProdModeReq_au8[3] = {0,0,0};
uint8 Avs_CoVeh_RollrModeReq_u8 = 0;
uint8 Avs_CoVeh_RstProdModeReq_au8[3] = {0,0,0};
uint8 Avs_GBXNPOS_RESET_VAL_u8 = 0;
uint8 Avs_fetakhllfa_ADAP_VAL_u8 = 0;
uint8 Avs_fetakhtlfa_ADAP_VAL_u8 = 0;

Avs_AdjValCfgTab_t const Avs_AdjValCfgTab_cs[11] =
{
    {
        0,
        0,
        0,
        0,0,0,
        0,
        0,
        0,
        0,
        0,
        0,
        0
    },
    {
        (const void*)&RP_BasSvrAppl_EepCome1Adap_C,
        NULL,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoME_GetAdj_Lvl1),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoME_SetAdj_Lvl1),
        NULL,
        NULL,
        NULL,
        EEP_AVSNOPOSTDRIVE_COME1_ADAP_VAL_S16,
        16,
        0,
        AVS_NONVOLATILE_BIT0,

    },
    {
        (const void*)&RP_BasSvrAppl_EepCome2Adap_C,
        NULL,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoME_GetAdj_Lvl2),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoME_SetAdj_Lvl2),
        NULL,
        NULL,
        NULL,
        EEP_AVSNOPOSTDRIVE_COME2_ADAP_VAL_S16,
        16,
        0,
        AVS_NONVOLATILE_BIT0,

    },
    {
        NULL,
        &Avs_CoVeh_AdapTransptModeReq_u8,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_AdapTransptModeGetValue),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_AdapTransptModeSetValue),
        NULL,
        NULL,
        NULL,
        0,0,1,
        8,
        0,
        0,

    },
    {
        NULL,
        Avs_CoVeh_ProdModeReq_au8,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_ProdModeGetValue),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_ProdModeSetValue),
        NULL,
        NULL,
        NULL,
        0,0,3,
        8,
        0,
        0,

    },
    {
        NULL,
        &Avs_CoVeh_RollrModeReq_u8,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_RollrModeGetValue),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_RollrModeSetValue),
        NULL,
        NULL,
        NULL,
        0,0,1,
        8,
        0,
        0,

    },
    {
        NULL,
        Avs_CoVeh_RstProdModeReq_au8,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_RstProdModeGetValue),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&CoVeh_RstProdModeSetValue),
        NULL,
        NULL,
        NULL,
        0,0,3,
        8,
        0,
        0,

    },
    {
        NULL,
        NULL,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&EngDa_LRunIn_GetValue),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&EngDa_LRunIn_SetValue),
        (AVS_StoreReturn_t(*)(uint8* stOrder_pu8, AVS_errorReason_t* errorReason)) (&EngDa_LRunIn_StoreValue),
        NULL,
        NULL,
        0,0,1,
        8,
        0,
        0,

    },
    {
        NULL,
        &Avs_GBXNPOS_RESET_VAL_u8,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&GbxNPos_VD_GetAvsRstFltMDG),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&GbxNPos_VD_SetAvsRstFltMDG),
        NULL,
        &GbxNPos_VD_GetAvsRstFltStat,
        NULL,
        0,0,1,
        8,
        0,
        0,

    },
    {
        NULL,
        &Avs_fetakhllfa_ADAP_VAL_u8,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&GetFETAKHLLFA),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&SetFETAKHLLFA),
        NULL,
        NULL,
        NULL,
        0,0,1,
        8,
        0,
        0,

    },
    {
        NULL,
        &Avs_fetakhtlfa_ADAP_VAL_u8,
        (AVS_GetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&GetFETAKHTLFA),
        (AVS_SetReturn_t(*)(AVS_BufMSB_t* adjValBuf, AVS_errorReason_t* errorReason)) (&SetFETAKHTLFA),
        NULL,
        NULL,
        NULL,
        0,0,1,
        8,
        0,
        0,

    }
};

__PRAGMA_USE__avs__1_5ms__RAM__arr8__START
uint8 Avs_Adjval_InUse_AU8[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
__PRAGMA_USE__avs__1_5ms__RAM__arr8__END

/* Copybuffer make sure that buffer is present and size is correct                                */
__PRAGMA_USE__avs__50ms_1s__RAM__s32__START
Avs_AdjValBufStruct_t Avs_AdjValBufStruct_s;
__PRAGMA_USE__avs__50ms_1s__RAM__s32__END


/* Pointer to the internal buffer of AdjVal. Used in the function Avs_StoreValue                  */
__PRAGMA_USE__avs__50ms_1s__InitRAM__x32__START
AVS_BufMSB_t *const Avs_AdjValBuf_pu8 = Avs_AdjValBufStruct_s.Avs_AdjValBuf_u8;
__PRAGMA_USE__avs__50ms_1s__InitRAM__x32__END
