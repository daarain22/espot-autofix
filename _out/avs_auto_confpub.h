#ifndef _AVS_AUTO_CONFPUB_H
#define _AVS_AUTO_CONFPUB_H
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


/* Call Back Function prototypes */
extern AVS_SetReturn_t CoME_SetAdj_Lvl1(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t CoME_GetAdj_Lvl1(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t CoME_SetAdj_Lvl2(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t CoME_GetAdj_Lvl2(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t CoVeh_AdapTransptModeSetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t CoVeh_AdapTransptModeGetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t CoVeh_ProdModeSetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t CoVeh_ProdModeGetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t CoVeh_RollrModeSetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t CoVeh_RollrModeGetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t CoVeh_RstProdModeSetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t CoVeh_RstProdModeGetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t EngDa_LRunIn_SetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t EngDa_LRunIn_GetValue(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_StoreReturn_t EngDa_LRunIn_StoreValue(uint8* stOrder_u8, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t GbxNPos_VD_SetAvsRstFltMDG(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t GbxNPos_VD_GetAvsRstFltMDG(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t SetFETAKHLLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t GetFETAKHLLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_SetReturn_t SetFETAKHTLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);
extern AVS_GetReturn_t GetFETAKHTLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason);


/* _AVS_AUTO_CONFPUB_H */
#endif
