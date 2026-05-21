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

#ifndef ACCPR_PRIV_H_
#define ACCPR_PRIV_H_


/*
 ***************************************************************************************************
 *    Type definitions
 ***************************************************************************************************
 */

// Type definition of an entry in the static/dynamic table
typedef struct
{
    uint32  adStart_u32;            // start address of the memory section
    uint32  adEnd_u32;              // end address of the memory section
    uint16  readProtMaskDev_u16;    // read  protection mask for development ECU
    uint16  writeProtMaskDev_u16;   // write protection mask for development ECU
    uint16  readProtMaskSer_u16;    // read  protection mask for series ECU
    uint16  writeProtMaskSer_u16;   // write protection mask for series ECU
    uint16  (*extFunc_pf)(uint32 arg_adStart_u32, uint32 arg_size_u32, uint8 arg_direction_u8); // external function
} AccPr_TableEntry_t;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

// AccPr static table
extern AccPr_TableEntry_t const AccPr_StatTable[NUM_STAT_SECTIONS];

#if (NUM_DYN_SECTIONS > 0)
// AccPr dynamic table
extern AccPr_TableEntry_t const AccPr_DynTable[NUM_DYN_SECTIONS];
#endif


#endif /* ACCPR_PRIV_H_ */
