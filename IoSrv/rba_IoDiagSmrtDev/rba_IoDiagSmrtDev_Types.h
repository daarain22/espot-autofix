/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IODIAGSMRTDEV_TYPES_H
#define RBA_IODIAGSMRTDEV_TYPES_H

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
/** Type for defining one complete data set of post-build configuration */
typedef struct
{
    /** pointer to array with SMRTDEV signals  */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IODIAGSMRTDEV_APPL_CONST) smrtDevSignalConfig_cpcau16;
} rba_IoDiagSmrtDev_xPbConfig_tst;

/** Type for ID of post-build configuration set */
typedef uint8 rba_IoDiagSmrtDev_ConfigType;



#endif /* RBA_IODIAGSMRTDEV_TYPES_H */
