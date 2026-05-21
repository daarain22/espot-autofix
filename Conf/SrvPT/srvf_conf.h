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


#ifndef _SRVF_CONF_H
#define _SRVF_CONF_H


/**
 ***************************************************************************************************
 * \moduledescription
 *                          Configuration part of the Float service library.
 *
 * \scope                   CONF
 ***************************************************************************************************
*/

/* Macro for code location              */
/* Do not change these macros           */

#define SRVF_LOCATION_CACHED            1
#define SRVF_LOCATION_INLINE            2
#define SRVF_LOCATION_SPRAM             3

/*
 ***************************************************************************************************
 * Users Configuration
 ***************************************************************************************************
 */

/* Defines for optimization switches */
/* Do not change these macros        */
#define SRVF_CFG_NOOPTIMIZATION       0
#define SRVF_CFG_TC27XX               1
#define SRVF_CFG_MPCCOMMON            2

/**
    SRVB_CFG_OPTIMIZATION: definition of specific optimization 
    Values:     0  -  Assembler code is disabled 
                1  -  TC27xx assembler code is enabled
                2  -  MPCCommon assembler code is enabled
*/
#define SRVF_CFG_OPTIMIZATION                                  SRVF_CFG_TC27XX
/**************************************************************************************************/
/* Following services can be set to:                                                              */
/* SRVF_LOCATION_CACHED or SRVF_LOCATION_INLINE or SRVF_LOCATION_SPRAM                            */
/**************************************************************************************************/

#define SRVF_MEDIAN_R32_LOCATION                    SRVF_LOCATION_CACHED
#define SRVF_MEMCOPYR32_LOCATION                    SRVF_LOCATION_CACHED



/* Controller: Auxiliary Functions */
#define SRVF_CALCTEQ_R32_LOCATION                   SRVF_LOCATION_CACHED

/* Extended services */

/* Filter services */
#define SRVF_FILTERCALCK_R32_LOCATION               SRVF_LOCATION_CACHED
#define SRVF_FILTERCALCKAPP_R32_LOCATION            SRVF_LOCATION_CACHED

#define SRVF_LPFILTERCALC_LOCATION                  SRVF_LOCATION_CACHED
#define SRVF_LPFILTEROUT_R32_LOCATION               SRVF_LOCATION_CACHED
#define SRVF_LPFILTERSETSTATE_LOCATION              SRVF_LOCATION_CACHED

#define SRVF_HPFILTERCALC_LOCATION                  SRVF_LOCATION_CACHED
#define SRVF_HPFILTEROUT_R32_LOCATION               SRVF_LOCATION_CACHED
#define SRVF_HPFILTERSETSTATE_LOCATION              SRVF_LOCATION_CACHED


/**************************************************************************************************/
/* Following services can be set to:                                                              */
/* SRVF_LOCATION_CACHED or SRVF_LOCATION_SPRAM                                                    */
/**************************************************************************************************/

/* Controller: Main Routines */
/* New float services */
#define SRVF_ISNAN_B_LOCATION                       SRVF_LOCATION_CACHED
#define SRVF_ISGREATER_R32R32_B_LOCATION            SRVF_LOCATION_CACHED
#define SRVF_ISLOWER_R32R32_B_LOCATION              SRVF_LOCATION_CACHED
#define SRVF_VALIDATIONLIMITER_R32_LOCATION         SRVF_LOCATION_CACHED
#define SRVF_REALTOINTEGER_R32_U32_LOCATION         SRVF_LOCATION_CACHED
#define SRVF_REALTOINTEGER_R32_U16_LOCATION         SRVF_LOCATION_CACHED
#define SRVF_REALTOINTEGER_R32_U8_LOCATION          SRVF_LOCATION_CACHED
#define SRVF_REALTOINTEGER_R32_S32_LOCATION         SRVF_LOCATION_CACHED
#define SRVF_REALTOINTEGER_R32_S16_LOCATION         SRVF_LOCATION_CACHED
#define SRVF_REALTOINTEGER_R32_S8_LOCATION          SRVF_LOCATION_CACHED
#define SRVF_ISPLUSINFINITY_B_LOCATION              SRVF_LOCATION_CACHED
#define SRVF_ISMINUSINFINITY_B_LOCATION             SRVF_LOCATION_CACHED
#define SRVF_ISFINITE_B_LOCATION                    SRVF_LOCATION_CACHED
#define SRVF_ISEQUAL_R32_R32_B_LOCATION             SRVF_LOCATION_CACHED
#define SRVF_ROUND_R32_LOCATION                     SRVF_LOCATION_CACHED
#define SRVF_TRUNC_R32_LOCATION                     SRVF_LOCATION_CACHED
#define SRVF_EXTRACT_FLOATBITFIELDS_R32_LOCATION    SRVF_LOCATION_CACHED
/* _SRVF_CONF_H */
#endif
