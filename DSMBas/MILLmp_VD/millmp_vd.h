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

#ifndef     MILLMP_VD_H_ModId
#define     MILLMP_VD_H_ModId                /* module identifier */

/*
 * This is a legacy header!
 */
#include "millmp_vd_pub.h"

/*
 * Legacy defines for downwards compatibility
 */

/* Masks */
#define MILLmp_DFES_MSK      (MILLMP_LMPREQ_ECM_MSK)
#define MILLmp_DMDMIL_MSK    (MILLMP_LMPREQ_ECM_DMDMIL_MSK)
#define MILLmp_TRAECU_MSK    (MILLMP_LMPREQ_TCM_MSK)
#define MILLmp_OWNECU_MSK    (MILLMP_OWNECU_MSK)
#define MILLmp_NOREQ_MSK     (MILLMP_NOREQ_MSK)
#define MILLmp_MILON_MSK     (MILLMP_MILON_MSK)
#define MILLmp_MILBLN_MSK    (MILLMP_MILBLN_MSK)
#define MILLmp_MILOFF        (MILLMP_MILOFF)
#define MILLmp_MIL1HZ        (MILLMP_MIL1HZ)
#define MILLmp_MILON         (MILLMP_MILON)
#define MILLmp_VISTST_MSK    (MILLMP_VISTIMER_MSK)
#define MILLmp_AFTSTRT_MSK   (MILLMP_SYNTIMER_MSK)

/* Functions */
#define MILLmp_VD_GetExtRequ MILLmp_VD_GetExtOnReq
#define MILLmp_VD_GetExtReq  MILLmp_VD_GetExtOnReq

#endif
