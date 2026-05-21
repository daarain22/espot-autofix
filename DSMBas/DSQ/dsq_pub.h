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


#ifndef _DSQ_PUB_H
#define _DSQ_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - Public header for Diagnostic Signal Quality
 *              Definition and declarations of public interfaces
 *
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* predefined Signal qualities */

/* old definitions, which will be removed on long term */
#define    DSM_SIGNAL_OK           0u
#define    DSM_SIGNAL_MODEL        4u
#define    DSM_SIGNAL_FROZEN       8u
#define    DSM_SIGNAL_DEFAULT      12u
#define    DSM_SIGNAL_INVALID      15u


/* definitions for signals */
#define    DSM_QUAL_ALL_OK         0u
#define    DSM_QUAL_MEAS           2u
#define    DSM_QUAL_PREMFROZEN     3u
#define    DSM_QUAL_MODEL          4u
#define    DSM_QUAL_REDUCED        6u
#define    DSM_QUAL_FROZEN         8u
#define    DSM_QUAL_TESTER         11u
#define    DSM_QUAL_DEFAULT        12u
#define    DSM_QUAL_INVALID        15u


/* definitions for actuators */
#define    DSM_ACTR_NORMAL         0u
#define    DSM_ACTR_RESTRICTED     8u
#define    DSM_ACTR_DISABLED       15u

/* generic definitions */
#define    DSM_QUAL_0              0u
#define    DSM_QUAL_1              1u
#define    DSM_QUAL_2              2u
#define    DSM_QUAL_3              3u
#define    DSM_QUAL_4              4u
#define    DSM_QUAL_5              5u
#define    DSM_QUAL_6              6u
#define    DSM_QUAL_7              7u
#define    DSM_QUAL_8              8u
#define    DSM_QUAL_9              9u
#define    DSM_QUAL_10             10u
#define    DSM_QUAL_11             11u
#define    DSM_QUAL_12             12u
#define    DSM_QUAL_13             13u
#define    DSM_QUAL_14             14u
#define    DSM_QUAL_15             15u


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/**
 DSQ = Diagnostic signal quality reference type.
 Integer packed into structure to enable parameter checking */
/***********************************/
typedef struct
{
    uint16 id; /* reference number  */
} DSM_DSQType;



/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_RepSignalQuality(  DSM_DSQType      SQName     /* Reference for signal quality           */
                          , uint             stQuality  /* Quality of signal                      */
                         );


DSM_DSQType DSM_DSQArray( DSM_DSQType SQName
                         ,uint  idx
                        );


__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#endif
