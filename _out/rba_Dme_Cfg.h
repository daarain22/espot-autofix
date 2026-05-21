/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_DME_CFG_H
#define RBA_DME_CFG_H


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define RBA_DME_CFG_PRV_GENERATED

/* RBA_DME_CFG_AMU_ENABLE must be defined to provide support for consistent AMU data. */
//RBA_DME_CFG_AMU_ENABLE is not defined !!

/* RBA_DME_CFG_DISABLE_BY_TPROT must be defined to check for tuning protection before enabling calibration support. */
#define RBA_DME_CFG_DISABLE_BY_TPROT

/* RBA_DME_CFG_TPROT_OPTIONAL enables calibration support even if ECUSECUSRV0 block is not present at runtime.
   This enables compatibility to early prototype ECUs without ECUSECUSRV. */
//RBA_DME_CFG_TPROT_OPTIONAL is not defined !!

/* RBA_DME_CFG_ETKS_ENABLE must be defined for resource sharing if ETKS component is present and enabled in Distab. */
#define RBA_DME_CFG_ETKS_ENABLE

/* RBA_DME_CFG_UNSORTED_VECTTAB enables support for unsorted PTA/DSERAP Vector table. CAUTION: requires a lot of runtime on big datasets if enabled! */
//RBA_DME_CFG_UNSORTED_VECTTAB is not defined !!


#define RBA_DME_USER_DIAG  0u
#define RBA_DME_USER_XCP  1u
#define RBA_DME_USER_XCP_0  2u

#define RBA_DME_NUM_USER  3u   /* number of DME users */


/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */



/* RBA_DME_CFG_H*/
#endif


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
