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


#ifndef _DSQ_PROT_H
#define _DSQ_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *             DSM - signal quality array declaration
 *                   Declaration of the status array data
 *                   Data types and access macros
 *
 * \scope          INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* maximum value */
#define DSM_ST_QUALITY_MAX     15u




/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/* total count of quality array entries + 1 */
__PRAGMA_USE__dsm__1_5ms__constant__x16__START
extern const uint16    DSM_ctCfgDSQMax;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END
/* status Array for all fault checks and signal qualities */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern uint8 DSQ_st[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
/* local inhibited DSQs: Array with local inhibited DSQs for all DSQs */
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
extern const uint16 DSQ_numDSQLclInh[];
/* local inhibited DSQs: Array with start index for each DSQ */
extern const uint16 DSQ_idxOfsDSQLclInh[];
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END



/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSQ_Meas_Proc(void);
void DSQ_Proc_Ini(void);                              /* init process                              */
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif
