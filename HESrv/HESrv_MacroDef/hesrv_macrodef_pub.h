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

#ifndef _HESRV_MACRODEF_PUB_H
#define _HESRV_MACRODEF_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 * This module provides macros needed for twin-flow projects.
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

/*Function is only needed if control unit is not VCU or HCU*/
 #if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )

/* Macro to get the actual value out of the two bank specific values */
#define HESRV_RXBNK(dest, src, ext)   \
    if (Epm_ctNumBnk == BANK2)        \
    {                                 \
        (dest) = src##B2##ext;        \
    }                                 \
    else                              \
    {                                 \
        (dest) = src##B1##ext;        \
    }

/* Macro to set the actual value at one of the two bank specific values */
#define HESRV_TXBNK(dest, ext, src)   \
    if (Epm_ctNumBnk == BANK2)        \
    {                                 \
        dest##B2##ext = (src);        \
    }                                 \
    else                              \
    {                                 \
        dest##B1##ext = (src);        \
    }


 #endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/

/* _HESRV_MACRODEF_PUB_H                                                                          */
#endif
