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

#ifndef BYP_H
#define BYP_H

#include "rba_Byp.h"
#include "rba_BypAdapt_Cfg.h"

/* Vendor and module identification */
#define RBA_BYPADAPT_VENDOR_ID   (6)
#define RBA_BYPADAPT_MODULE_ID   (255)
#define RBA_BYPADAPT_INSTANCE_ID (0)


/* Module version information */
#define RBA_BYPADAPT_SW_MAJOR_VERSION (2)
#define RBA_BYPADAPT_SW_MINOR_VERSION (0)
#define RBA_BYPADAPT_SW_PATCH_VERSION (0)

#define RBA_BYPADAPT_APIID_GET_VERSION_INFO    0x09 //!< Byp_GetVersionInfo() API identifier.
#define RBA_BYPADAPT_E_PARAM_IS_NULL           0x82 //!< Parameter is ::NULL_PTR.


#define RBA_BYPADAPT_GET_VERSION_INFO_AVAILABLE 1

#if (RBA_BYPADAPT_GET_VERSION_INFO_AVAILABLE == 1)
#include "Std_Types.h"
#endif

#ifdef RBA_BYPADAPT_ENABLE_ADAPTER

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------------------------------------------------*
 * Globals
 *-------------------------------------------------------------------------------------------------------------------*/


/*--------------------------------------------------------------------------------------------------
 * Compatibility Defines
 *--------------------------------------------------------------------------------------------------
 */

// Needed for Ascet generated Code
#define Byp_CodeGen(IpName, InputValue) rba_Byp_CodeGen(IpName, InputValue)

/* The following defines are provided for compatibility reasons, they will be removed in future */


/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define Byp_EnableActivation()   rba_Byp_EnableActivation()
#define Byp_DisableActivation()  rba_Byp_DisableActivation()
#define BypDrv_GetState()        rba_Byp_GetState()
// #define BypCan_AllowActivate() (0)  not supported anymore: 0 -> bypass can not be started, 1 -> bypass can be started

#if (RBA_BYPADAPT_GET_VERSION_INFO_AVAILABLE == 1)
#if (RBA_BYPADAPT_VERSION_INFO_API == STD_ON)
extern void rba_BypAdapt_GetVersionInfo(Std_VersionInfoType *Info_pst);
#endif
#endif



/* RBA_BYPADAPT_ENABLE_ADAPTER */
#endif


/* BYP_H */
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
