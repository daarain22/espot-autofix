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

/**
 * \file rba_MRly.h
 * \brief Public header of component main relay
 *
 */

#ifndef RBA_MRLY_H
#define RBA_MRLY_H

/* Module  */
#define RBA_MRLY_VENDOR_ID                      (6)
#define RBA_MRLY_MODULE_ID                      (0x8003)
#define RBA_MRLY_INSTANCE_ID                    (0)

/* AR versions */
#define RBA_MRLY_AR_RELEASE_MAJOR_VERSION       (4)
#define RBA_MRLY_AR_RELEASE_MINOR_VERSION       (0)
#define RBA_MRLY_AR_RELEASE_REVISION_VERSION    (2)

/* Software versions */
#define RBA_MRLY_SW_MAJOR_VERSION               (7)
#define RBA_MRLY_SW_MINOR_VERSION               (0)
#define RBA_MRLY_SW_PATCH_VERSION               (0)

/* DET Error Ids*/
#define RBA_MRLY_INSTANCE_ID                    (0)


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "Std_Types.h"

#include "rba_MRly_Cfg.h"
#include "rba_MRly_PBcfg.h"         /* ToDo: Remove export of PbConfig when EcuM PB Concept finished */

#include "rba_MRly_Ctrl.h"          /* Public interfaces from rba_MRly_Ctrl */
#include "rba_MRly_Sens.h"          /* Public interfaces from rba_MRly_Sens */
#include "rba_MRly_Sens_Simd.h"     /* Public interfaces from rba_MRly_Sens */
#include "rba_MRly_Sens_Measd.h"    /* Public interfaces from rba_MRly_Sens */
#include "rba_MRly_Diag.h"          /* Public interfaces from rba_MRly_Diag */
#include "rba_MRly_OnRequest.h"     /* Public interfaces from rba_MRly_OnRequest */
#include "rba_MRly_GetVersionInfo.h"


/* service ids */
#define RBA_MRLY_DEBSTART_SERVICE_ID         (60)
#define RBA_MRLY_DEBELAPSED_SERVICE_ID       (61)
#define RBA_MRLY_DEBSETTIMES_SERVICE_ID      (62)
#define RBA_MRLY_GETVERSIONINFO_SERVICE_ID    (71)


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H

/*
 ***********************************************************************************************************************
 * Processes
 ***********************************************************************************************************************
 */

FUNC(void, AUTOMATIC) rba_MRly_Init(const rba_MRly_ConfigType *const PbConfig_cpcst);


#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H


#endif /* RBA_MRLY_H */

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

