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
</RBHead>*/

#ifndef RBA_SVBB_H
#define RBA_SVBB_H


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Std_Types.h"

#include "SchM_rba_SvbbEtk.h"
#include "SchM_rba_SvbbDrv.h"
#include "SchM_rba_SvbbXcp.h"

#include "rba_Svbb_Types.h"

#include "rba_Svbb_Cfg.h"

/* Include rba_svbb headers for re-export*/
#include "rba_SvbbEtk.h"
#include "rba_SvbbXcp.h"





/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Vendor and module identification */
#define RBA_SVBB_VENDOR_ID   (6u)
#define RBA_SVBB_MODULE_ID   (255u)
#define RBA_SVBB_INSTANCE_ID (0u)


/* Module version information */
#define RBA_SVBB_SW_MAJOR_VERSION (2u)
#define RBA_SVBB_SW_MINOR_VERSION (0u)
#define RBA_SVBB_SW_PATCH_VERSION (0u)

#define RBA_SVBB_APIID_GET_VERSION_INFO    0x09u //!< rba_Svbb_GetVersionInfo() API identifier.
#define RBA_SVBB_E_PARAM_IS_NULL           0x82u //!< Parameter is ::NULL_PTR.



/* defines for SvbbEtk_SrvPtResId_C[0] */
#define RBA_SVBB_ETK_INTECRIO_ACTIVE_V3 0x44u             /* Value of SvbbEtk_SrvPtResId_C[0] */
                                                          /* Bit 6+7: SVBB Feature Mode */
                                                          /* Bit 4+5: SVBB Config.Structure_Type */
                                                          /* Bit 0-3: SVBB Config.Structure_Version */



#define RBA_SVBB_ETK_SHIFT_POS  0u
#define RBA_SVBB_XCP_SHIFT_POS 16u



/*
 ***************************************************************************************************
 * Extern declarations: variables
 ***************************************************************************************************
*/


/* Export internal variable for inline functions. Do not use directly */



/*
 ***************************************************************************************************
 * Extern declarations: functions
 ***************************************************************************************************
*/


#if (RBA_SVBB_ENABLE == 1)

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"
extern uint32 rba_Svbb_isActive(void);
extern uint32 rba_Svbb_GetState(void);
#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

#else

/* This function will not be called by every file that includes svbb.h !                           */
LOCAL_INLINE uint32 rba_Svbb_isActive(void);
LOCAL_INLINE uint32 rba_Svbb_isActive(void)
{
    return 0;
}

/* This function will not be called by every file that includes svbb.h !                           */
LOCAL_INLINE uint32 rba_Svbb_GetState(void);
LOCAL_INLINE uint32 rba_Svbb_GetState(void)
{
    return 0;
}
#endif

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

extern void rba_Svbb_Init(void);
extern void rba_Svbb_InitEnd(void);
extern void rba_Svbb_Monitor_Proc(void);

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* RBA_SVBB_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
