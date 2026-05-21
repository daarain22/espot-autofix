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

#ifndef RBA_BYP_H
#define RBA_BYP_H


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Std_Types.h"
#include "SchM_rba_BypEtk.h"
#include "SchM_rba_BypDrv.h"
#include "SchM_rba_BypXcp.h"
#include "SchM_rba_BypInt.h"

#include "rba_Byp_Cfg.h"

#if (RBA_BYP_ETK_ENABLE == 1)
    #include "rba_Memlay.h"
#endif

/* Include rba_byp headers for re-export*/
#include "rba_BypEtk.h"
#include "rba_BypDrv.h"
#include "rba_BypDrv_Cfg_CalPrms.h"
#include "rba_Byp_CalPrms.h"
#include "rba_BypDrv_Cfg.h"
#include "rba_BypInt.h"
#include "rba_BypXcp.h"
#include "rba_BypEhooks.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Vendor and module identification */
#define RBA_BYP_VENDOR_ID   (6)
#define RBA_BYP_MODULE_ID   (255)
#define RBA_BYP_INSTANCE_ID (0)


/* Module version information */
#define RBA_BYP_SW_MAJOR_VERSION (2)
#define RBA_BYP_SW_MINOR_VERSION (0)
#define RBA_BYP_SW_PATCH_VERSION (0)

#define RBA_BYP_APIID_GET_VERSION_INFO    0x09 //!< rba_Byp_GetVersionInfo() API identifier.
#define RBA_BYP_E_PARAM_IS_NULL           0x82 //!< Parameter is ::NULL_PTR.



/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* variables  */
/* Export internal variable for inline functions. Do not use directly */

#define  RBA_BYP_START_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"
extern uint8 rba_Byp_stDisableActivation_u8;
#define  RBA_BYP_STOP_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"



/* functions  */

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

#if (RBA_BYP_ENABLE && ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) ) )
extern uint32 rba_Byp_GetState(void);
#else
/* This function will not be called by every file that includes byp.h !                           */
LOCAL_INLINE uint32 rba_Byp_GetState(void);
LOCAL_INLINE uint32 rba_Byp_GetState(void)
{
    return 0;
}
#endif

extern void rba_Byp_Init(void);
extern void rba_Byp_InitEnd(void);
extern void rba_Byp_StateMachine(void);

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"


/*
 ***************************************************************************************************
 * inline functions
 ***************************************************************************************************
 */

/**
 *********************************************************************
 * rba_Byp_DisableActivation - disable the activation of Hook Based Bypass in critical Situation
 *
 * Function can be called by ASW
 * This function will not be called by every file that includes byp.h !
 *
 * \param
 * \return
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
LOCAL_INLINE void rba_Byp_DisableActivation(void);
LOCAL_INLINE void rba_Byp_DisableActivation(void)
{
    #if RBA_BYP_ENABLE
    #if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )
    rba_Byp_stDisableActivation_u8 = 1;
    #endif
    #endif
}

/**
 *********************************************************************
 * rba_Byp_EnableActivation - remove disabling the activation of Bypass in critical Situation
 *
 * Function can be called by ASW
 * This function will not be called by every file that includes byp.h !
 *
 * \param
 * \return
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
LOCAL_INLINE void rba_Byp_EnableActivation(void);
LOCAL_INLINE void rba_Byp_EnableActivation(void)
{
    #if RBA_BYP_ENABLE
    #if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )
    rba_Byp_stDisableActivation_u8 = 0;
    #endif
    #endif
}





/* RBA_BYP_H */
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
