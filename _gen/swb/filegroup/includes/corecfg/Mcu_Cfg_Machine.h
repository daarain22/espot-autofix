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

#ifndef MCU_MACHINE_CFG_H
#define MCU_MACHINE_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

/* numeric values which are assigned to MCU_RB_BYTE_ORDER */
#define MCU_RB_LITTLE_ENDIAN 0
#define MCU_RB_BIG_ENDIAN    1

/* Numbers >= 1  and < 10  are used for MachineFamilies */
/* Numbers >= 10 and < 50  are used for MachineTypes    */
/* Numbers >= 50 and < 150 are used for MachineSubTypes */
/* Numbers >= 150          are used for MachineDevTypes */

/* Machine Types and Subtypes for deprecated CPUs                                             */
/* they are dummy defined here that software which has #if statements in the code with the    */
/* deprecated machine type do not generate a C-compiler warning                               */
#define MCU_RB_IFX_UC1_DEV3_PRE 9999

#define MCU_RB_IFX_UC1                                                                   1
#define MCU_RB_IFX_UC1_DEV2_B                                                            10
#define MCU_RB_IFX_UC1_DEV3                                                              11
#define MCU_RB_IFX_UC1_DEV3_B                                                            12
#define MCU_RB_IFX_UC1_DEV3_C                                                            13
#define MCU_RB_IFX_UC1_DEV3_D                                                            14
#define MCU_RB_IFX_UC1_DEV4                                                              15
#define MCU_RB_IFX_UC1_DEV4_B                                                            16
#define MCU_RB_IFX_UC1_DEV2_B_LQFP_144                                                   50
#define MCU_RB_IFX_UC1_DEV2_B_LQFP_176                                                   51
#define MCU_RB_IFX_UC1_DEV3_B_LQFP_176                                                   52
#define MCU_RB_IFX_UC1_DEV3_B_BGA_292                                                    53
#define MCU_RB_IFX_UC1_DEV3_C_LQFP_176                                                   54
#define MCU_RB_IFX_UC1_DEV3_C_BGA_292                                                    55
#define MCU_RB_IFX_UC1_DEV3_D_LQFP_176                                                   56
#define MCU_RB_IFX_UC1_DEV3_D_BGA_292                                                    57
#define MCU_RB_IFX_UC1_DEV3_LQFP                                                         58
#define MCU_RB_IFX_UC1_DEV3_BGA_292                                                      59
#define MCU_RB_IFX_UC1_DEV4_BGA_416                                                      60
#define MCU_RB_IFX_UC1_DEV4_B_BGA_416                                                    61
#define MCU_RB_IFX_UC1_DEV4_B_BGA_516                                                    62
#define MCU_RB_IFX_UC1_DEV2_ALL                                                          151
#define MCU_RB_IFX_UC1_DEV3_ALL                                                          152
#define MCU_RB_IFX_UC1_DEV4_ALL                                                          153
#define MCU_RB_JDP_UC1                                                                   2
#define MCU_RB_JDP_UC1_DEV1                                                              17
#define MCU_RB_JDP_UC1_DEV2                                                              18
#define MCU_RB_JDP_UC1_DEV2_C2                                                           19
#define MCU_RB_JDP_UC1_DEV3                                                              20
#define MCU_RB_JDP_UC1_DEV3_C2                                                           21
#define MCU_RB_JDP_UC1_DEV4                                                              22
#define MCU_RB_JDP_UC1_DEV4_C2                                                           23
#define MCU_RB_JDP_UC1_DEV1_LQFP_80                                                      63
#define MCU_RB_JDP_UC1_DEV1_LQFP_100                                                     64
#define MCU_RB_JDP_UC1_DEV2_LQFP_144                                                     65
#define MCU_RB_JDP_UC1_DEV2_C2_LQFP_144                                                  66
#define MCU_RB_JDP_UC1_DEV2_C2_LQFP_176                                                  67
#define MCU_RB_JDP_UC1_DEV3_LQFP                                                         68
#define MCU_RB_JDP_UC1_DEV3_C2_LQFP_176                                                  69
#define MCU_RB_JDP_UC1_DEV3_C2_BGA_292                                                   70
#define MCU_RB_JDP_UC1_DEV4_BGA_416                                                      71
#define MCU_RB_JDP_UC1_DEV4_C2_BGA_416                                                   72
#define MCU_RB_JDP_UC1_DEV4_C2_BGA_516                                                   73
#define MCU_RB_JDP_UC1_DEV1_ALL                                                          154
#define MCU_RB_JDP_UC1_DEV2_ALL                                                          155
#define MCU_RB_JDP_UC1_DEV3_ALL                                                          156
#define MCU_RB_JDP_UC1_DEV4_ALL                                                          157
#define MCU_RB_ST_UC1_DEV3PLUS_C1                                                        24
#define MCU_RB_ST_UC1_DEV3PLUS_C1_LQFP_176                                               74
#define MCU_RB_ST_UC1_DEV3PLUS_C1_BGA_292                                                75
#define MCU_RB_ST_UC1_DEV3PLUS_ALL                                                       158


#define MCU_RB_MACHINE_FAM                                                               MCU_RB_IFX_UC1
#define MCU_RB_MACHINE_DEV                                                               MCU_RB_IFX_UC1_DEV4_ALL
#define MCU_RB_MACHINE_TYPE                                                              MCU_RB_IFX_UC1_DEV4_B
#define MCU_RB_MACHINE_SUBTYPE                                                           MCU_RB_IFX_UC1_DEV4_B_BGA_416
#define MCU_RB_BYTE_ORDER                                                                MCU_RB_LITTLE_ENDIAN
#define MCU_RB_ARCHITECTURE                                                              32
#define MCU_RB_NR_OF_AVL_CORES                                                           3u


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
