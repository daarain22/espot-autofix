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
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_SYC_RTE_H
#define RBA_SYC_RTE_H


/**
 * \file rba_SyC_Rte.h
 * \addtogroup rba_SyC_States
 * \brief Internal header of system control.
 *
 * @{
 */

#include "Std_Types.h"


/* (see rba_SyC_BSWMD.arxml) */
/* prototype of: rba_SyC_MainFunction() */
#include "SchM_rba_SyC.h"


#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_VERSIONINFOAPI
    #error rba_SyC: configuration of RBA_SYC_VERSIONINFOAPI is not available
#endif


/* entities (see rba_SyC_BSWMD.arxml) */
/* (prototypes are not generated from RTE gernator) */
#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"
FUNC(void, rba_SyC_CODE) rba_SyC_Init0(void);
FUNC(void, rba_SyC_CODE) rba_SyC_Init1(void);       // Early  initializations when OS is not running
FUNC(void, rba_SyC_CODE) rba_SyC_Init2(void);       // Middle initializations when OS is not running
FUNC(void, rba_SyC_CODE) rba_SyC_Init3(void);       // Late   initializations when OS is not running
FUNC(void, rba_SyC_CODE) rba_SyC_Init5(void);       //        Initializations when OS is     running after NvM_ReadAll
FUNC(void, rba_SyC_CODE) rba_SyC_ShutDown1(void);
FUNC(void, rba_SyC_CODE) rba_SyC_ShutDown3(void);
#if (RBA_SYC_VERSIONINFOAPI == 1)
FUNC(void, AUTOMATIC) rba_SyC_GetBSW_VersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif
#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
