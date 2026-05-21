/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:rbf_SftyHw_WdgM_ErrHndl_Cbk.h$
 *
 * $Author____:HNAN1KOR$
 *
 * $Function__:Update the Header File$
 *
 ***********************************************************************************************************************
 * $Domain____:SDOM$
 * $User______:HNAN1KOR$
 * $Date______:11.09.2023$
 * $Class_____:SWHDR$
 * $Name______:rbf_SftyHw_WdgM_ErrHndl_Cbk$
 * $Variant___:10.1.0$
 * $Revision__:0$
 * $Type______:H$
 * $State_____:AVAILABLE$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


#ifndef RBF_SFTYHW_WDGM_ERRHNDL_CBK_H_
#define RBF_SFTYHW_WDGM_ERRHNDL_CBK_H_

#include  "Std_Types.h"
#include "common.h"


/* Important:
 * All the functions declared in this file are only to be called by rbf_SftyHw_WdgM_Error_Handling.
 * It is not allowed to call these functions anywhere else.
 * All the fucntions declared in this file have to be implemented by the integrator.
 */

#define RBF_SFTYHW_WDGM_START_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"

FUNC(void, AUTOMATIC) rbf_SftyHw_WdgM_Cfg_ErrorReaction(void);

#define RBF_SFTYHW_WDGM_STOP_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"


#endif
