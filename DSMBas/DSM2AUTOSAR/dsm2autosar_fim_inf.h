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


#ifndef _DSM2AUTOSAR_FIM_INF_H
#define _DSM2AUTOSAR_FIM_INF_H


/**
 ***************************************************************************************************
 * \moduledescription
 *             Fim - Interface header for the FiM adapter within DSM2AUTOSAR
 *
 * \scope      INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "dsm.h"                                     /* To include lower level DSM interfaces */
#include "fim.h"                                     /* To include declaration of own APIs    */

/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */
#include "dsm2autosar_fim_prot.h"                    /* Own protected header */
#include "dinh_prot.h"                               /* To access Fid max number DSM_ctCfgFIdMax */
#include "dsm2autosar_dat.h"
#include "dsm2autosar_fim_auto_pub.h"                /* for DSM2AUTOSAR_FIMVERSIONINFOAPI        */

#endif /* _DSM2AUTOSAR_FIM_INF_H */
