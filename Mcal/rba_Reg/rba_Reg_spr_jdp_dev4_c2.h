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

#ifndef RBA_SPR_JDP_DEV4_C2_H
#define RBA_SPR_JDP_DEV4_C2_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SPR on MPC5746M
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtspr() _mfspr(). They are NOT usable with __mtspr __mfspr */

#define RBA_REG_SPR_XER_MXSPR_OFFSET            0x0001           // Integer Exception Register
#define RBA_REG_SPR_LR_MXSPR_OFFSET             0x0008           // Link Register
#define RBA_REG_SPR_CTR_MXSPR_OFFSET            0x0009           // Count Register
#define RBA_REG_SPR_SRR0_MXSPR_OFFSET           0x001A           // Save/Restore Register 0
#define RBA_REG_SPR_SRR1_MXSPR_OFFSET           0x001B           // Save/Restore Register 1
#define RBA_REG_SPR_PID0_MXSPR_OFFSET           0x0030           // Process ID Register
#define RBA_REG_SPR_CSRR0_MXSPR_OFFSET          0x003A           // Critical Save/Restore Register 0
#define RBA_REG_SPR_CSRR1_MXSPR_OFFSET          0x003B           // Critical Save/Restore Register 1
#define RBA_REG_SPR_DEAR_MXSPR_OFFSET           0x003D           // Data Exception Address Register
#define RBA_REG_SPR_ESR_MXSPR_OFFSET            0x003E           // Exception Syndrome Register
#define RBA_REG_SPR_IVPR_MXSPR_OFFSET           0x003F           // Interrupt Vector Prefix Regsiter
#define RBA_REG_SPR_SPRG0_MXSPR_OFFSET          0x0110           // SPR General 0
#define RBA_REG_SPR_SPRG1_MXSPR_OFFSET          0x0111           // SPR General 1
#define RBA_REG_SPR_SPRG2_MXSPR_OFFSET          0x0112           // SPR General 2
#define RBA_REG_SPR_SPRG3_MXSPR_OFFSET          0x0113           // SPR General 3
#define RBA_REG_SPR_PIR_MXSPR_OFFSET            0x011E           // Processor ID Regsiter
#define RBA_REG_SPR_PVR_MXSPR_OFFSET            0x011F           // Processor Version Regsiter
#define RBA_REG_SPR_DBSR_MXSPR_OFFSET           0x0130           // Debug Status Register
#define RBA_REG_SPR_DBCR0_MXSPR_OFFSET          0x0134           // Debug Control Register 0
#define RBA_REG_SPR_DBCR1_MXSPR_OFFSET          0x0135           // Debug Control Register 1
#define RBA_REG_SPR_DBCR2_MXSPR_OFFSET          0x0136           // Debug Control Register 2
#define RBA_REG_SPR_IAC1_MXSPR_OFFSET           0x0138           // Instrcution Access Compare 1
#define RBA_REG_SPR_IAC2_MXSPR_OFFSET           0x0139           // Instrcution Access Compare 2
#define RBA_REG_SPR_IAC3_MXSPR_OFFSET           0x013A           // Instrcution Access Compare 3
#define RBA_REG_SPR_IAC4_MXSPR_OFFSET           0x013B           // Instrcution Access Compare 4
#define RBA_REG_SPR_DAC1_MXSPR_OFFSET           0x013C           // Data Address Compare 1
#define RBA_REG_SPR_DAC2_MXSPR_OFFSET           0x013D           // Data Address Compare 2
#define RBA_REG_SPR_DVC1_MXSPR_OFFSET           0x013E           // Data Value Compare 1
#define RBA_REG_SPR_DVC2_MXSPR_OFFSET           0x013F           // Data Value Compare 2
#define RBA_REG_SPR_SPEFSCR_MXSPR_OFFSET        0x0200           // LSP/EEP APU status and control register
#define RBA_REG_SPR_L1CFG0_MXSPR_OFFSET         0x0203           // L1 Cache Config Register
#define RBA_REG_SPR_L1CFG1_MXSPR_OFFSET         0x0204           // L2 Cache Config Register
#define RBA_REG_SPR_NPIDR_MXSPR_OFFSET          0x0205           // Nexus 3 Process ID Register
#define RBA_REG_SPR_DRCR3_MXSPR_OFFSET          0x0231           // Debug Control Register 3
#define RBA_REG_SPR_DBCNT_MXSPR_OFFSET          0x0232           // Debug Count Register
#define RBA_REG_SPR_DBCR4_MXSPR_OFFSET          0x0233           // Debug Control Register 4
#define RBA_REG_SPR_DBCR5_MXSPR_OFFSET          0x0234           // Debug Control Register 5
#define RBA_REG_SPR_IAC5_MXSPR_OFFSET           0x0235           // Instruction Address Compare 5
#define RBA_REG_SPR_IAC6_MXSPR_OFFSET           0x0236           // Instruction Address Compare 6
#define RBA_REG_SPR_IAC7_MXSPR_OFFSET           0x0237           // Instruction Address Compare 7
#define RBA_REG_SPR_IAC8_MXSPR_OFFSET           0x0238           // Instruction Address Compare 8
#define RBA_REG_SPR_MCSRR0_MXSPR_OFFSET         0x023A           // Machine Check Save/Restore Register 0
#define RBA_REG_SPR_MCSRR1_MXSPR_OFFSET         0x023B           // Machine Check Save/Restore Register 1
#define RBA_REG_SPR_MCSR_MXSPR_OFFSET           0x023C           // Machine Check Syndrome Register
#define RBA_REG_SPR_MCAR_MXSPR_OFFSET           0x023D           // Machine Check Address Register
#define RBA_REG_SPR_DSRR0_MXSPR_OFFSET          0x023E           // Debug Save/Restore Regsiter 0
#define RBA_REG_SPR_DSRR1_MXSPR_OFFSET          0x023F           // Debug Save/Restore Register 1
#define RBA_REG_SPR_DDAM_MXSPR_OFFSET           0x0240           // Debug Data Acquisition Messaging Register
#define RBA_REG_SPR_DAC3_MXSPR_OFFSET           0x0250           // Data Address Compare 3
#define RBA_REG_SPR_DAC4_MXSPR_OFFSET           0x0251           // Data Address Compare 4
#define RBA_REG_SPR_DBCR7_MXSPR_OFFSET          0x0254           // Debug Control Register 7
#define RBA_REG_SPR_DBCR8_MXSPR_OFFSET          0x0255           // Debug Control Register 8
#define RBA_REG_SPR_DDEAR_MXSPR_OFFSET          0x0258           // Debug Data Effective Address Register
#define RBA_REG_SPR_DVC1U_MXSPR_OFFSET          0x0259           // Data Value Compare 1 Upper
#define RBA_REG_SPR_DVC2U_MXSPR_OFFSET          0x0260           // Data Value Compare 2 Upper
#define RBA_REG_SPR_DBCR6_MXSPR_OFFSET          0x0261           // Debug Control Register 6
#define RBA_REG_SPR_MAS0_MXSPR_OFFSET           0x0270           // MPU Assist Register 0
#define RBA_REG_SPR_MAS1_MXSPR_OFFSET           0x0271           // MPU Assist Register 1
#define RBA_REG_SPR_MAS2_MXSPR_OFFSET           0x0272           // MPU Assist Regsiter 2
#define RBA_REG_SPR_MAS3_MXSPR_OFFSET           0x0273           // MPU Assist Register 3
#define RBA_REG_SPR_EDBRAC0_MXSPR_OFFSET        0x027E           // External Debug Resource Allocation Control Register 0
#define RBA_REG_SPR_MPU0CFG_MXSPR_OFFSET        0x02B4           // MPU0 Configuration Register
#define RBA_REG_SPR_DMEMCFG0_MXSPR_OFFSET       0x02B6           // DMEM Configuration Register 0
#define RBA_REG_SPR_IMEMCFG0_MXSPR_OFFSET       0x02B7           // IMEM Configuration Register 0
#define RBA_REG_SPR_L1FINV1_MXSPR_OFFSET        0x03BF           // L1 Cache Flush and Invalidate Control Register 1
#define RBA_REG_SPR_DEVENT_MXSPR_OFFSET         0x03CF           // Debug Event Register
#define RBA_REG_SPR_HID0_MXSPR_OFFSET           0x03F0           // Hardware Implementation Dependent Register 0
#define RBA_REG_SPR_HID1_MXSPR_OFFSET           0x03F1           // Hardware Implementation Dependent Register 1
#define RBA_REG_SPR_L1CSR0_MXSPR_OFFSET         0x03F2           // L1 Cache Control and Status Register 0
#define RBA_REG_SPR_L1CSR1_MXSPR_OFFSET         0x03F3           // L2 Cache Control and Status Register 1
#define RBA_REG_SPR_BUCSR_MXSPR_OFFSET          0x03F5           // Branch Unit Control and Status Register
#define RBA_REG_SPR_MPU0CSR0_MXSPR_OFFSET       0x03F6           // MPU0 Configuration Regsiter
#define RBA_REG_SPR_MMUCFG_MXSPR_OFFSET         0x03F7           // MMU/MPU Configuartion Register
#define RBA_REG_SPR_L1F1NV0_MXSPR_OFFSET        0x03F8           // L1 Cache Flush and Invalidate Control Register 0
#define RBA_REG_SPR_SVR_MXSPR_OFFSET            0x03FF           // System Version Register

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
