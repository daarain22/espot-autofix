/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_Can$
* $Class_____:H$
* $Name______:rba_Can_Reg$
* $Variant___:AR40_TC27XX.18.0.2$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_CAN_REG_H
#define RBA_CAN_REG_H


/*ul suffix in C context */
#define RBA_CAN_REG_UL(x) x##UL

/* Node Control Register*/
#define RBA_CAN_REG_NCR_CCE                        RBA_CAN_REG_UL(0x00000040)
#define RBA_CAN_REG_NCR_INIT                       RBA_CAN_REG_UL(0x00000001)
#define RBA_CAN_REG_NCR_ALIE                       RBA_CAN_REG_UL(0x00000008)
#define RBA_CAN_REG_NCR_TRIE                       RBA_CAN_REG_UL(0x00000002)
#define RBA_CAN_REG_NCR_FDEN                       RBA_CAN_REG_UL(0x00000200)

/*Node Error Count Register*/
#define RBA_CAN_REG_NECNT_EWRNLVL                  RBA_CAN_REG_UL(0x00FF0000)

/* Node Status Register */
#define RBA_CAN_REG_NSR_BOFF                       RBA_CAN_REG_UL(0x00000080)
#define RBA_CAN_REG_NSR_EWRN                       RBA_CAN_REG_UL(0x00000040)

/* Command Panel Registers */
#define RBA_CAN_REG_PANCTR_BUSY                    RBA_CAN_REG_UL(0x00000100)
#define RBA_CAN_REG_PANCTR_PANCMD_STAT_ALLOC       RBA_CAN_REG_UL(0x00000002)

/******** Message Object Registers ****************/
#define RBA_CAN_REG_MOCTR_RXPND                    RBA_CAN_REG_UL(0x00000001)
#define RBA_CAN_REG_MOCTR_TXPND                    RBA_CAN_REG_UL(0x00000002)
#define RBA_CAN_REG_MOCTR_MSGVAL_SET               RBA_CAN_REG_UL(0x00200000)
#define RBA_CAN_REG_MOCTR_NEWDAT                   RBA_CAN_REG_UL(0x00000008)
#define RBA_CAN_REG_MOCTR_MSGLST                   RBA_CAN_REG_UL(0x00000010)
#define RBA_CAN_REG_MOCTR_TXEN0                    RBA_CAN_REG_UL(0x00000200)
#define RBA_CAN_REG_MOCTR_TXEN1                    RBA_CAN_REG_UL(0x00000400)
#define RBA_CAN_REG_MOCTR_DIR                      RBA_CAN_REG_UL(0x00000800)
#define RBA_CAN_REG_MOCTR_RTSEL_SET                RBA_CAN_REG_UL(0x00400000)
#define RBA_CAN_REG_MOCTR_RXEN_SET                 RBA_CAN_REG_UL(0x00800000)
#define RBA_CAN_REG_MOCTR_TXEN0_SET                RBA_CAN_REG_UL(0x02000000)
#define RBA_CAN_REG_MOCTR_TXEN1_SET                RBA_CAN_REG_UL(0x04000000)
#define RBA_CAN_REG_MOCTR_DIR_SET                  RBA_CAN_REG_UL(0x08000000)
#define RBA_CAN_REG_MOCTR_RXEN                     RBA_CAN_REG_UL(0x00000080)
#define RBA_CAN_REG_MOCTR_TXRQ                     RBA_CAN_REG_UL(0x00000100)
#define RBA_CAN_REG_MOCTR_MSGVAL                   RBA_CAN_REG_UL(0x00000020)
#define RBA_CAN_REG_MOCTR_NEWDAT_SET               RBA_CAN_REG_UL(0x00080000)
#define RBA_CAN_REG_MOCTR_TXRQ_SET                 RBA_CAN_REG_UL(0x01000000)
#define RBA_CAN_REG_MOCTR_RXUPD                    RBA_CAN_REG_UL(0x00000004)
#define RBA_CAN_REG_MOCTR_RTSEL                    RBA_CAN_REG_UL(0x00000040)

/* Message Object Acceptance Mask Register */
#define RBA_CAN_REG_MOAMR_MIDE                     RBA_CAN_REG_UL(0x20000000)

/* Message Object Arbitration Register */
#define RBA_CAN_REG_MOAR_IDE_EXD                   RBA_CAN_REG_UL(0x20000000)

/* Message Object Function Control Register */
#define RBA_CAN_REG_MOFCR_RXIE                     RBA_CAN_REG_UL(0x00010000)
#define RBA_CAN_REG_MOFCR_TXIE                     RBA_CAN_REG_UL(0x00020000)
#define RBA_CAN_REG_MOFCR_BRS                      RBA_CAN_REG_UL(0x00000020)
#define RBA_CAN_REG_MOFCR_FDF                      RBA_CAN_REG_UL(0x00000040)
#define RBA_CAN_REG_MOFCR_MMC_FD                   RBA_CAN_REG_UL(0x00000005)
#define RBA_CAN_REG_MOFCR_MMC_STD                  RBA_CAN_REG_UL(0x0000000F)

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 ***************************************************************************************************
*/

/* RBA_CAN_REG_CLC_DISR (rw) */
#define RBA_CAN_REG_CLC_DISR_MASK                  RBA_CAN_REG_UL(0xFFFFFFFE)

/* RBA_CAN_REG_CLC_EDIS (rw) */
#define RBA_CAN_REG_CLC_EDIS_MASK                  RBA_CAN_REG_UL(0x08)

/* RBA_CAN_REG_MCR_CLKSEL (rw) */
#define RBA_CAN_REG_MCR_CLKSEL_MASK_RESET          RBA_CAN_REG_UL(0xFFFFFFF0)
#define RBA_CAN_REG_MCR_CLKSEL_MASK_SET            RBA_CAN_REG_UL(0xF)

/* RBA_CAN_REG_FDR_DM (rw) */
#define RBA_CAN_REG_FDR_DM_POS                     RBA_CAN_REG_UL(0x0E)
#define RBA_CAN_REG_FDR_DM_MASK_SET                RBA_CAN_REG_UL(0x03)
#define RBA_CAN_REG_FDR_DM_MASK_RESET              RBA_CAN_REG_UL(0xFFFF3FFF)

/* RBA_CAN_REG_FDR_STEP (rw) */
#define RBA_CAN_REG_FDR_STEP_MASK_RESET            RBA_CAN_REG_UL(0xFFFFFC00)
#define RBA_CAN_REG_FDR_STEP_MASK_SET              RBA_CAN_REG_UL(0x3FF)

/* Used when the message object is configured */
#define RBA_CAN_TX_CONFIGURED                       0x1

/* Reset Value */
#define RBA_CAN_RESET_VALUE                         0U

/* Max length of data which can be copied into CanDrv Buffer for Non FD objects */
#define RBA_CAN_MAX_DATA_LENGTH_NFD                 8u
#define RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD          36u
#define RBA_CAN_MAX_DATA_LENGTH_BOT_FD              28u
#define RBA_CAN_MAX_DATA_LENGTH_FD                  64u

#define RBA_CAN_MAX_DATA_LENGTH_NFD_IN_WORD         2u
#define RBA_CAN_MAX_DATA_LENGTH_BOT_TOP_FD_IN_WORD  9u
#define RBA_CAN_MAX_DATA_LENGTH_BOT_FD_IN_WORD      7u
#define RBA_CAN_MAX_DATA_LENGTH_FD_IN_WORD          16u

/* TimeOut Value for PANCTR at Init */
#define RBA_CAN_PANCTR_INIT_TIMEOUT_RESET           0x2710UL

/* TimeOut Value for PANCTR at Reset */
#define RBA_CAN_PANCTR_TIMEOUT_RESET                0x2710UL

/* NPCR Register Initial Reset Value */
#define RBA_CAN_REG_NPCR_RESET                      0UL

/* MODATA Register Initial Reset Value */
#define RBA_CAN_REG_MODATA_RESET                    0xFFFFFFFFUL

/* NECNT Register Initial Reset Value */
#define RBA_CAN_REG_NECNT_RESET                     0x00600000UL

/* NSR Register Initial Reset Value */
#define RBA_CAN_REG_NSR_RESET                       0UL

/* Bus off Interrupt Source */
#define RBA_CAN_BUSOFF_INTR_SRC                     0x5UL

/*Tx/Rx Interrupt Source*/
#define RBA_CAN_TX_RX_INTR_SRC                      0x2UL

/*Tx Interrupt Offset in MOIPR Register*/
#define RBA_CAN_TX_INTR_REG_OFFSET                  0x4u

/*EWRNLVL Mask in NECNT register*/
#define RBA_CAN_NECNT_EWRN                         0x00800000UL

/* Arbitration based on CAN Protocol */
#define RBA_CAN_PRIOR_PROTOCOL                      2UL

/* MOFGPR reset/set/offset values */
#define RBA_CAN_MOFGPR_RESET                        0x00000000UL


/* MSIMASK reset/set/offset values */
#define RBA_CAN_REG_MSIMASK_SET                     1UL

/* MSGPND Register Reset/set/offset Values */
#define RBA_CAN_REG_MSPND_RESET                     0x0UL
#define RBA_CAN_REG_MSPND_SET                       0x1UL
#define RBA_CAN_MSPND_REG_OFFSET                    13u
#define RBA_CAN_MSPND_BIT_OFFSET                    8u
#define RBA_CAN_REG_MSPND_BOT_OFFSET                8UL
#define RBA_CAN_MSPND_REG_SIZE                      32u

#define RBA_CAN_NUM_MSPND_REG                       8u

/*Can controller Base adress*/
#define RBA_CAN_BASE_ADDRESS                        0xF0018000UL
#define RBA_CAN_BASE_ADDRESS_MCANR                  0xF0028000UL

#define RBA_CAN_KRST_CLEAR_BIT                      (0x1)
#define RBA_CAN_KRST_BIT                            (0x1)
#define RBA_CAN_KRST0_RST_STATUS_MASK               (0x2)
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CAN on IFX_DEV3
 *
 * \scope           [API]
 ***************************************************************************************************
*/

/* sub-struct for message object definition */
typedef struct
{
    volatile uint32 MOFCR;           /* Message Object Function Control Register */
    volatile uint32 MOFGPR;          /* Message Object FIFO/Gateway Pointer Register */
    volatile uint32 MOIPR;           /* Message Object Interrupt Pointer Register */
    volatile uint32 MOAMR;           /* Message Object Acceptance Mask Register */
    volatile uint32 MODATAL;         /* Message Object Data Register Low */
    volatile uint32 MODATAH;         /* Message Object Data Register High */
    volatile uint32 MOAR;            /* Message Object Arbitration Register */
    volatile uint32 MOCTR;           /* Message Object Control Register */
} rba_Can_Reg_MsgObj_tst;

/*sub-struct for Node specific registers*/
typedef struct
{
    volatile uint32 NCR;              /* Node Control Register */
    volatile uint32 NSR;              /* Node Status Register */
    volatile uint32 NIPR;             /* Node Interrupt Pointer Register */
    volatile uint32 NPCR;             /* Node Port Control Register */
    volatile uint32 NBTR;             /* Node Bit Timing Register */
    volatile uint32 NECNT;            /* Node Error Counter Register */
    volatile uint32 NFCR;             /* Node Frame Counter Register */
    volatile uint32 NTCCR;            /* Node Timer Clock Control Register */
    volatile uint32 NTRTR;            /* Node Timer Receive Timeout Register */
    volatile uint32 NTATTR;           /* Node Timer A Transmit Trigger Register */
    volatile uint32 NTBTTR;           /* Node Timer B Transmit Trigger Register */
    volatile uint32 NTCTTR;           /* Node Timer C Transmit Trigger Register */
    volatile uint32 RESERVED0[2];     /* Reserved */
    volatile uint32 FNBTR;            /* Fast Data(FD BaudRate) Bit timing register */
    volatile uint32 NTDCR;            /* Transceiver Delay compensation register */
    volatile uint32 RESERVED1[48];    /* Reserved*/
} rba_Can_Reg_Node_tst;

/* C-structure definition for hardware module */
typedef struct {
    volatile uint32 CLC;              /* [0xF0018000] : CAN Clock Control Register */
    volatile uint32 RESERVED0[1];     /* [0xF0018004...0xF0018007] : reserved space */
    volatile uint32 ID;               /* [0xF0018008] : Module Identification Register */
    volatile uint32 FDR;              /* [0xF001800C] : CAN Fractional Divider Register */
    volatile uint32 RESERVED1[54];    /* [0xF0018010...0xF00180E7] : reserved space */
    volatile uint32 OCS;              /* [0xF00180E8] : OCDS Control and Status */
    volatile uint32 KRSTCLR;          /* [0xF00180EC] : Kernel Reset Status Clear Register */
    volatile uint32 KRST1;            /* [0xF00180F0] : Kernel Reset Register 1 */
    volatile uint32 KRST0;            /* [0xF00180F4] : Kernel Reset Register 0 */
    volatile uint32 ACCEN1;           /* [0xF00180F8] : Access Enable Register 1 */
    volatile uint32 ACCEN0;           /* [0xF00180FC] : Access Enable Register 0 */
    volatile uint32 LIST[16];         /* [0xF0018100...0xF001813F] : List Register */
    volatile uint32 MSPND[8];         /* [0xF0018140...0xF001815F] : Message Pending Register */
    volatile uint32 RESERVED2[8];     /* [0xF0018160...0xF001817F] : reserved space */
    volatile uint32 MSID[8];          /* [0xF0018180...0xF001819F] : Message Index Register */
    volatile uint32 RESERVED3[8];     /* [0xF00181A0...0xF00181BF] : reserved space */
    volatile uint32 MSIMASK;          /* [0xF00181C0] : Message Index Mask Register */
    volatile uint32 PANCTR;           /* [0xF00181C4] : Panel Control Register */
    volatile uint32 MCR;              /* [0xF00181C8] : Module Control Register */
    volatile uint32 MITR;             /* [0xF00181CC] : Module Interrupt Trigger Register */
    volatile uint32 RESERVED4[12];    /* [0xF00181D0...0xF00181FF] : reserved space */
    rba_Can_Reg_Node_tst Node[8];     /* Node specific registers */
    volatile uint32 RESERVED5[384];   /* [0xF0018964...0xF0018FFF] : reserved space */
    rba_Can_Reg_MsgObj_tst    MO[256];/* [0xF0019000...0xF001AFFF] : Message object register */
    volatile uint32 RESERVED6[1023];  /* [0xF001B000...0xF001BFFB] : reserved space */
    volatile uint32 STPTR0;           /* [0xF001BFFC] : Scheduler Start Pointer Node 0 Register */
} rba_Can_Reg_tst;

#define RBA_CAN_START_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

/*Defining the CAN controller's base address*/
extern CONSTP2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR)  rba_Can_BaseAddress_cpst;

extern CONSTP2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR)  rba_Can_BaseAddress_Mcanr_cpst;

#define RBA_CAN_STOP_SEC_DEFAULT_CONST_32
#include "rba_Can_MemMap.h"

/**************************************************************************************************/
#endif /*RBA_CAN_REG_H*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_TC27XX.18.0.2; 0     11.09.2015 ROP6KOR
*   Solve the new set of MISRA warnings generated from cchecker tool version 
*   1.4.1
* 
* AR40_TC27XX.18.0.1; 0     18.08.2015 ROP6KOR
*   CSCRM00955889 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_TC27XX.18.0.0; 0     26.06.2015 ROP6KOR
*   CSCRM00896417: Adding new element to rba_Can_Error_Report_tst to 
*   differentiate CAN IP version
* 
* AR40_TC27XX.16.0.1; 0     27.02.2015 SMD5KOR
*   CSCRM00764661: Transceiver Delay compensation feature supported for FD 
*   baudrate >= 2Mbps
* 
* AR40_TC27XX.15.0.0; 0     03.11.2014 SMD5KOR
*   CSCRM00710503: Software Support for IFX Dev3 D step
*   CSCRM00615756: CAN-FD support 64 Bytes IFX
*   CSCRM00547509: Software support of CAN Driver for for IFX2 Device(A and B 
*   step)
* 
* AR40_TC27XX.14.1.0; 0     26.08.2014 SMD5KOR
*   CSCRM00696806: Resource optimaztion points
* 
* AR40_TC27XX.14.0.0; 0     23.06.2014 SMD5KOR
*   CSCRM00588835: Support 2 MSBs in Can_IdType for FD and Extended
* 
* AR40_TC27XX.5.1.0; 1     29.04.2014 SMD5KOR
*   CSCRM00643209: [CUBAS_IFX_CAN disable COMP_CalloutFunc_acst() support
*   CSCRM00643300: [ComDrv_CAN] provide ErrorPassive and GetNodeStatus features
* 
* AR40_TC27XX.5.1.0; 0     24.04.2014 SMD5KOR
*   CSCRM00505013: [CUBAS_CAN] Support of flexible data rate CAN (FD-CAN)
* 
* AR40_TC27XX.5.0.0; 1     06.02.2014 SMD5KOR
*   Updated the file.
* 
* $
**********************************************************************************************************************
</BASDKey>*/
