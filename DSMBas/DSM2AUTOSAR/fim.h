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


#ifndef _DSM2AUTOSAR_FIM_H
#define _DSM2AUTOSAR_FIM_H

/**
 ***************************************************************************************************
 * \moduledescription
 *             Fim - Export header
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* dsm2autosar_fim_types.h corresponds to FiM_Types.h of AUTOSAR Standard */
#include "dsm2autosar_fim_types.h"
#include "dsm2autosar_fim_cfg.h"                    /* Export of Fim fids foreach fid             */
#include "fim_cfg.h"                                /* Export of BSW fid symbols                  */


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

#define FIM_START_SEC_CODE
#include "FiM_MemMap.h"
void FiM_GetVersionInfo (Std_VersionInfoType* versioninfo);
void FiM_Init(const FiM_ConfigType* FiMConfigPtr);
void FiM_MainFunction(void);
void FiM_DemInit(void);
Std_ReturnType FiM_GetFunctionPermission
                   (
                       FiM_FunctionIdType   FID,
                       boolean*   Permission
                   );
#define FIM_STOP_SEC_CODE
#include "FiM_MemMap.h"
#endif /* _DSM2AUTOSAR_FIM_H */
