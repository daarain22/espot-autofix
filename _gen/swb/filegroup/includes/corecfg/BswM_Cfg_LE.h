/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */

#ifndef _BSWM_CFG_LE_H
#define _BSWM_CFG_LE_H

/***************************************************************************************************************/
/* BswM Logical Expression */
/***************************************************************************************************************/

#define BSWMLOGEXP_LE_OS_TASK10MS_REQFULLCOMM  \
        ( 0  ==  BswM_Prv_ModeReq_auo[BSWM_IDX_MRP_OSTASK10MS] )

#define BSWMLOGEXP_LE_OS_TASK10MS_ALLOWCOMM  \
        ( 1  ==  BswM_Prv_ModeReq_auo[BSWM_IDX_MRP_OSTASK10MS] )

#define BSWMLOGEXP_LE_DCM_DRX_DTX_FA  \
        ( DCM_DISABLE_RX_TX_NORMAL  ==  BswM_Prv_DcmComMode_aen[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN] )

#define BSWMLOGEXP_LE_DCM_ERX_ETX_FA  \
        ( DCM_ENABLE_RX_TX_NORM_NM  ==  BswM_Prv_DcmComMode_aen[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN] )

#define BSWMLOGEXP_LE_DCM_ERX_DTX_FA  \
        ( DCM_ENABLE_RX_DISABLE_TX_NORM  ==  BswM_Prv_DcmComMode_aen[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN] )

#define BSWMLOGEXP_LE_DCM_DRX_ETX_FA  \
        ( DCM_DISABLE_RX_ENABLE_TX_NORM  ==  BswM_Prv_DcmComMode_aen[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN] )

#define BSWMLOGEXP_LE_DCM_D_NM_TX_FA  \
        ( DCM_ENABLE_RX_DISABLE_TX_NM  ==  BswM_Prv_DcmComMode_aen[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN] )

#define BSWMLOGEXP_LE_DCM_E_NM_TX_FA  \
        ( DCM_ENABLE_RX_TX_NM  ==  BswM_Prv_DcmComMode_aen[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN] )

/***************************************************************************************************************/
/* Macros for checking the ModeValues are not undefined */
/***************************************************************************************************************/

#define BSWMMODEVALUE_LE_OS_TASK10MS_REQFULLCOMM  \
        ( FALSE  !=  BswM_Prv_ModeReqInfo_ast[BSWM_IDX_MRP_OSTASK10MS].ModeReqVld_bl )

#define BSWMMODEVALUE_LE_OS_TASK10MS_ALLOWCOMM  \
        ( FALSE  !=  BswM_Prv_ModeReqInfo_ast[BSWM_IDX_MRP_OSTASK10MS].ModeReqVld_bl )

#define BSWMMODEVALUE_LE_DCM_DRX_DTX_FA  \
        ( FALSE  !=  BswM_Prv_DcmComModeInfo_ast[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN].ModeReqVld_bl )

#define BSWMMODEVALUE_LE_DCM_ERX_ETX_FA  \
        ( FALSE  !=  BswM_Prv_DcmComModeInfo_ast[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN].ModeReqVld_bl )

#define BSWMMODEVALUE_LE_DCM_ERX_DTX_FA  \
        ( FALSE  !=  BswM_Prv_DcmComModeInfo_ast[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN].ModeReqVld_bl )

#define BSWMMODEVALUE_LE_DCM_DRX_ETX_FA  \
        ( FALSE  !=  BswM_Prv_DcmComModeInfo_ast[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN].ModeReqVld_bl )

#define BSWMMODEVALUE_LE_DCM_D_NM_TX_FA  \
        ( FALSE  !=  BswM_Prv_DcmComModeInfo_ast[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN].ModeReqVld_bl )

#define BSWMMODEVALUE_LE_DCM_E_NM_TX_FA  \
        ( FALSE  !=  BswM_Prv_DcmComModeInfo_ast[BSWM_IDX_DCMCOMMCHANNEL_PT_CAN].ModeReqVld_bl )

#endif 			/* BSWM_CFG_LE_H */
