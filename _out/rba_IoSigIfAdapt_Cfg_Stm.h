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

#ifndef RBA_IOSIGIFADAPT_CFG_STM_H
#define RBA_IOSIGIFADAPT_CFG_STM_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------
/* Activate module */
#define RBA_IOSIGIFADAPT_STM_CFG_MODULE_ACTIVE                  STD_ON

//Macro for the development error
#define RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT               STD_OFF

//Macro for the IoDiagPs detection
#define RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE                    STD_ON

//Macro for the IoSigStm detection
#define RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE                   STD_ON

//Macro for the Memory API of rba_IoExtCy150
#define RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE                    STD_OFF

//Macro for the Powerstage configuration from rba_IoSigStm
#define RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED                     STD_ON
#define RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED                     STD_ON
#define  rba_IoSigIfAdapt_Stm_Ps1                               rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg1
#define  rba_IoSigIfAdapt_Stm_Ps2                               rba_IoSigDioConf_rba_IoSigDio_Signal_Stm_PwrStg2

#endif /* RBA_IOSIGIFADAPT_CFG_STM_H */
