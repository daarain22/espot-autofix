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
</RBHead>*/

#ifndef RBA_BYPEHOOKS_PRIV_H
#define RBA_BYPEHOOKS_PRIV_H


#if (RBA_BYP_EHOOKS_ENABLE == 1)

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

RBA_MEMLAY_USE_LABEL(extern uint32,__EHOOKS_DSERAP_START[]);
RBA_MEMLAY_USE_LABEL(extern uint32,__EHOOKS_DSERAP_END[]);
RBA_MEMLAY_USE_LABEL(extern uint32,__PTA_DATA_START[]);
RBA_MEMLAY_USE_LABEL(extern uint32,__PTA_DATA_END[]);
RBA_MEMLAY_USE_LABEL(extern uint32,__PTA_STARTVECT[]);
RBA_MEMLAY_USE_LABEL(extern uint32,__PTA_ENDVECT[]);

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* Variables */
#define  RBA_BYP_START_SEC_CONST_8
#include RBA_BYP_MEMMAP_H
extern const uint8 rba_BypEhooks_mrkModified_cu8;   /* shall be located in code section */
#define  RBA_BYP_STOP_SEC_CONST_8
#include RBA_BYP_MEMMAP_H

#define  RBA_BYP_START_SEC_PTAVECT_32
#include RBA_BYP_MEMMAP_H
extern const uint32* const rba_BypEhooks_PtaVectEntries_cpcau32[RBA_BYPEHOOKS_NUM_DSERAP_VECTORS];
#define  RBA_BYP_STOP_SEC_PTAVECT_32
#include RBA_BYP_MEMMAP_H

/* Functions */


/* (RBA_BYP_EHOOKS_ENABLE != 0) */
#endif


/* RBA_BYPEHOOKS_PRIV_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
