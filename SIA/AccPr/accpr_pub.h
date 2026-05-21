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

#ifndef ACCPR_PUB_H_
#define ACCPR_PUB_H_


/*
 ***************************************************************************************************
 *    Defines
 ***************************************************************************************************
 */

// Defines for parameter arg_direction_u8 of AccPr interface function
#define ACCPR_ST_READ               0x00    // request for read access
#define ACCPR_ST_WRITE              0x01    // request for write access

// Defines for return values of AccPr interface function
#define ACCPR_PERMDENIED_DU16       0x0000  // permission denied
#define ACCPR_OK_DU16               0x0001  // access allowed
#define ACCPR_CNC_DU16              0x0002  // condition not correct
#define ACCPR_INVALID_ADDRESS_DU16  0x0003  // invalid address

// Define for support of MEDC17 legacy AccPr
#define ACCPR_DEFAULT               0x00    // bit position of default security level after initialisation


/*
 ***************************************************************************************************
 * Support the MEDC17 legacy AccPr: Security level definitions
 ***************************************************************************************************
 */

enum
{
    ACCPR_SECLEVEL1_2_E = ACCPR_DEFAULT,    // Default security level
    ACCPR_SECLEVEL3_4_E,
    ACCPR_SECLEVEL5_6_E,
    ACCPR_SECLEVEL7_8_E,
    ACCPR_SECLEVEL9_10_E,
    ACCPR_SECLEVEL11_12_E,
    ACCPR_SECLEVEL13_14_E,
    ACCPR_SECLEVEL15_16_E,
    ACCPR_SECLEVELFREE_1_E,
    ACCPR_SECLEVELFREE_2_E,
    ACCPR_SECLEVELFREE_3_E,
    ACCPR_SECLEVELFREE_4_E,
    ACCPR_SECLEVELFREE_5_E,
    ACCPR_SECLEVELFREE_6_E,
    ACCPR_SECLEVELFREE_7_E,
    ACCPR_SECLEVELFREE_8_E,
    ACCPR_NUM_SECLEVELS_E   // last element equals number of elements only if ACCPR_DEFAULT == 0
};

// Support the MEDC17 legacy AccPr: Bit encoded security levels
#define ACCPR_SECLEVEL1_2           (1 << ACCPR_SECLEVEL1_2_E)  // Default security level
#define ACCPR_SECLEVEL3_4           (1 << ACCPR_SECLEVEL3_4_E)
#define ACCPR_SECLEVEL5_6           (1 << ACCPR_SECLEVEL5_6_E)
#define ACCPR_SECLEVEL7_8           (1 << ACCPR_SECLEVEL7_8_E)
#define ACCPR_SECLEVEL9_10          (1 << ACCPR_SECLEVEL9_10_E)
#define ACCPR_SECLEVEL11_12         (1 << ACCPR_SECLEVEL11_12_E)
#define ACCPR_SECLEVEL13_14         (1 << ACCPR_SECLEVEL13_14_E)
#define ACCPR_SECLEVEL15_16         (1 << ACCPR_SECLEVEL15_16_E)
#define ACCPR_SECLEVELFREE_1        (1 << ACCPR_SECLEVELFREE_1_E)
#define ACCPR_SECLEVELFREE_2        (1 << ACCPR_SECLEVELFREE_2_E)
#define ACCPR_SECLEVELFREE_3        (1 << ACCPR_SECLEVELFREE_3_E)
#define ACCPR_SECLEVELFREE_4        (1 << ACCPR_SECLEVELFREE_4_E)
#define ACCPR_SECLEVELFREE_5        (1 << ACCPR_SECLEVELFREE_5_E)
#define ACCPR_SECLEVELFREE_6        (1 << ACCPR_SECLEVELFREE_6_E)
#define ACCPR_SECLEVELFREE_7        (1 << ACCPR_SECLEVELFREE_7_E)
#define ACCPR_SECLEVELFREE_8        (1 << ACCPR_SECLEVELFREE_8_E)

// Support the MEDC17 legacy AccPr: #Defines for compatibility with old accpr_conf.xml file
#define ACCPR_BP_DEFAULT_E          ACCPR_SECLEVEL1_2_E
#define ACCPR_BP_RBPROG_E           ACCPR_SECLEVEL3_4_E
#define ACCPR_BP_PROG_E             ACCPR_SECLEVEL5_6_E
#define ACCPR_BP_DEVELOPMENT_E      ACCPR_SECLEVEL7_8_E
#define ACCPR_BP_ECUADJUSTMENT_E    ACCPR_SECLEVEL9_10_E
#define ACCPR_BP_EOLVEHMANU_E       ACCPR_SECLEVEL11_12_E
#define ACCPR_BP_SAE_VEHI_E         ACCPR_SECLEVEL13_14_E
#define ACCPR_BP_SAE_CUST_E         ACCPR_SECLEVEL15_16_E
#define ACCPR_BP_SAE_FLET_E         ACCPR_SECLEVELFREE_1_E
#define ACCPR_BP_SAE_UNPR_E         ACCPR_SECLEVELFREE_2_E
#define ACCPR_BP_SAE_OEM_E          ACCPR_SECLEVELFREE_3_E
#define ACCPR_BP_SAE_ASS_E          ACCPR_SECLEVELFREE_4_E
#define ACCPR_BP_SEQLEV13_E         ACCPR_SECLEVELFREE_5_E
#define ACCPR_BP_SEQLEV14_E         ACCPR_SECLEVELFREE_6_E
#define ACCPR_BP_SEQLEV15_E         ACCPR_SECLEVELFREE_7_E
#define ACCPR_BP_SEQLEV16_E         ACCPR_SECLEVELFREE_8_E

#define ACCPR_BP_DEFAULT            ACCPR_SECLEVEL1_2       // Default level
#define ACCPR_BP_RBPROG             ACCPR_SECLEVEL3_4       // RB flash programming
#define ACCPR_BP_PROG               ACCPR_SECLEVEL5_6       // Customer flash programming
#define ACCPR_BP_DEVELOPMENT        ACCPR_SECLEVEL7_8       // Development level
#define ACCPR_BP_ECUADJUSTMENT      ACCPR_SECLEVEL9_10      // ECU Adjustment level
#define ACCPR_BP_EOLVEHMANU         ACCPR_SECLEVEL11_12     // EOL level
#define ACCPR_BP_SAE_VEHI           ACCPR_SECLEVEL13_14     // vehicle
#define ACCPR_BP_SAE_CUST           ACCPR_SECLEVEL15_16     // customer
#define ACCPR_BP_SAE_FLET           ACCPR_SECLEVELFREE_1    // fleet
#define ACCPR_BP_SAE_UNPR           ACCPR_SECLEVELFREE_2    // unprotected
#define ACCPR_BP_SAE_OEM            ACCPR_SECLEVELFREE_3    // OEM
#define ACCPR_BP_SAE_ASS            ACCPR_SECLEVELFREE_4    // assembly
#define ACCPR_BP_SEQLEV13           ACCPR_SECLEVELFREE_5    // Additional seqlevel for future
#define ACCPR_BP_SEQLEV14           ACCPR_SECLEVELFREE_6    // Additional seqlevel for future
#define ACCPR_BP_SEQLEV15           ACCPR_SECLEVELFREE_7    // Additional seqlevel for future
#define ACCPR_BP_SEQLEV16           ACCPR_SECLEVELFREE_8    // Additional seqlevel for future


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

extern uint16 AccPr_ChkAccPermExt(uint32 arg_adStart_u32, uint32 arg_size_u32, uint8 arg_direction_u8, uint16 arg_accPerm_u16);


#endif /* ACCPR_PUB_H_ */
