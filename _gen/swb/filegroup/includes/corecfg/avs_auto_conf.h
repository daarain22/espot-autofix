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

#ifndef _AVS_AUTO_CONF_H
#define _AVS_AUTO_CONF_H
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
 * Defines
 ***************************************************************************************************
 */

/* EEP postdrive callback required */
#define EEP_POSTDRIVE_REQUIRED FALSE 


/* EEP nopostdrive callback required */
#define EEP_NOPOSTDRIVE_REQUIRED TRUE 


/* AVS Proc Ini required */
#define AVS_INI_PROC_REQUIRED FALSE 


/* Maximum size of adjustment values */
#define AVS_ADJVALSIZEMAX_U8 3 





/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

extern uint8 Avs_CoVeh_AdapTransptModeReq_u8;
extern uint8 Avs_CoVeh_ProdModeReq_au8[3];
extern uint8 Avs_CoVeh_RollrModeReq_u8;
extern uint8 Avs_CoVeh_RstProdModeReq_au8[3];
extern uint8 Avs_GBXNPOS_RESET_VAL_u8;
extern uint8 Avs_fetakhllfa_ADAP_VAL_u8;
extern uint8 Avs_fetakhtlfa_ADAP_VAL_u8;




/* Newly defined typedef for idAvs */
typedef enum
 {
    AVS_DEFAULT = 0,
    AvsId_COME1_ADAP_VAL = 1,
    AvsId_COME2_ADAP_VAL = 2,
    AvsId_CoVeh_AdapTransptModeReq = 3,
    AvsId_CoVeh_ProdModeReq = 4,
    AvsId_CoVeh_RollrModeReq = 5,
    AvsId_CoVeh_RstProdModeReq = 6,
    AvsId_EngDa_bChngRunInMlg = 7,
    AvsId_GBXNPOS_RESET_VAL = 8,
    AvsId_fetakhllfa_ADAP_VAL = 9,
    AvsId_fetakhtlfa_ADAP_VAL = 10,
    AVS_MAX_VAL = 11
} AVS_Id_t;

/* _AVS_AUTO_CONF_H */
#endif
