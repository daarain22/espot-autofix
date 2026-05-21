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

#ifndef _DFC_DEMDEB_SHARE_H
#define _DFC_DEMDEB_SHARE_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DFC shared declarations with DemDeb module
 *
 * \scope           INTERN
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* internal DFC Status */

/* Bit position */
#define DSM_ST_CHECK_INT_FAULT_POS     0u
/* number of bits */
#define DSM_ST_CHECK_INT_FAULT_LEN     2u
/* access mask */
#define DSM_ST_CHECK_INT_FAULT_MSK     \
        ((((1u << (DSM_ST_CHECK_INT_FAULT_LEN))-1u)) << (DSM_ST_CHECK_INT_FAULT_POS))


/* single Bits */

/* most significant bit of fault level (DFES relevance) */
#define DSM_ST_CHECK_INT_MSB_FLT_POS   1u
#define DSM_ST_CHECK_INT_MSB_FLT_MSK \
        (1u << (DSM_ST_CHECK_INT_MSB_FLT_POS))

/* Debounce active status */
#define DSM_ST_CHECK_INT_DA_POS        2u
#define DSM_ST_CHECK_INT_DA_MSK      \
        (1u << (DSM_ST_CHECK_INT_DA_POS))

/* Test status */
#define DSM_ST_CHECK_INT_TST_POS       3u
#define DSM_ST_CHECK_INT_TST_MSK     \
        (1u << (DSM_ST_CHECK_INT_TST_POS))

/* Last debounced digital fault state */
#define DSM_ST_CHECK_INT_LDF_POS       4u
#define DSM_ST_CHECK_INT_LDF_MSK     \
        (1u << (DSM_ST_CHECK_INT_LDF_POS))

/* Test status since clear (new) */
#define DSM_ST_CHECK_INT_TSC_POS       5u
#define DSM_ST_CHECK_INT_TSC_MSK     \
        (1u << (DSM_ST_CHECK_INT_TSC_POS))

/* MaxFault has replaced the Mem flag */
#define DSM_ST_CHECK_INT_MAXFLT_POS       6u
#define DSM_ST_CHECK_INT_MAXFLT_MSK     \
        (1u << (DSM_ST_CHECK_INT_MAXFLT_POS))

/* Fault since clear status */
#define DSM_ST_CHECK_INT_FSC_POS       7u
#define DSM_ST_CHECK_INT_FSC_MSK     \
        (1u << (DSM_ST_CHECK_INT_FSC_POS))


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/**
internal SFC = Status Fault Check.
 container for the status bits of fault checks and signal Qualities
 This is a simple scalar type because access shall happen with Masks
 instead of bit fields                                                */
/*******************************/
typedef uint8 DSM_SFCInt_t;


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* status Array for all fault checks */
MEMLAY_USE_ENVRAM(extern DSM_SFCInt_t, DFC_st[]);

#endif
