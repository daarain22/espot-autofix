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

#ifndef EPM_CONFADAP_PROT_H_
#define EPM_CONFADAP_PROT_H_

// Abstract layer of Epm Locks
#define Epm_GetNoNestLock() RBA_BSWSRV_GET_LOCK_NONEST(&Epm_stNoNestLock)
#define Epm_ReleaseNoNestLock() RBA_BSWSRV_RELEASE_LOCK_NONEST(&Epm_stNoNestLock)



extern rba_BswSrv_Lock_to Epm_stNoNestLock;

#endif /* EPM_CONFADAP_PROT_H_ */
