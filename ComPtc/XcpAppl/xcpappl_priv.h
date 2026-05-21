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

#ifndef XCPAPPL_PRIV_H_
#define XCPAPPL_PRIV_H_

/**************************************************************************************************/
/*     Typedefs                                                                                   */
/**************************************************************************************************/

typedef enum {
    XCPAPPL_ACTVN_SERIES_E,
    XCPAPPL_ACTVN_APPLICATION_E,
    XCPAPPL_ACTVN_PENDING_E,
    XCPAPPL_ACTVN_ERROR_E
} XcpAppl_stActvn_e;

/**************************************************************************************************/
/*     Externals                                                                                  */
/**************************************************************************************************/

/**
 *  The external declaration of XcpAppl_stActvn is only added in private header, as this variable is
 *  within XcpAppl component. However, XcpAppl_stActvn is not declared static in order to make it
 *  visible in the debugger. The external declaration is required to remove MISRA warning
 *  MISRA-C:2004 Rule 8.8: XcpAppl_stActvn has external linkage but is being defined without any
 *  previous declaration.
 **/
extern XcpAppl_stActvn_e XcpAppl_stActvn;

#endif /* XCPAPPL_PRIV_H_ */
