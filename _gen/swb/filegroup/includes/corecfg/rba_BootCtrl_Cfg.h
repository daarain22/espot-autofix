/*<BASDKey>
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:$
 * $Namespace_:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 ***********************************************************************************************************************
</BASDKey>*/

#ifndef rba_BootCTRL_CFG_H
#define rba_BootCTRL_CFG_H


#define RBA_BOOTCTRL_CFG_PATTERN_START  0xA5A5A5A5uL
#define RBA_BOOTCTRL_CFG_PATTERN_END    0xC3C3C3C3uL

/* Start address for entry symbol in elf file */
#define RBA_BOOTCTRL_ELF_START_ADR      0x80000198

/* Access macro for BootCtrl frequencies */
#define RBA_BootCtrl_GetFreq(FreqName)  RBA_BOOTCTRL_##FreqName

/* Different values for frequencies */
#define RBA_BOOTCTRL_F_ASCLINF          100000uL
#define RBA_BOOTCTRL_F_ASCLINS          20000uL
#define RBA_BOOTCTRL_F_BAUD1            20000uL
#define RBA_BOOTCTRL_F_BAUD2            100000uL
#define RBA_BOOTCTRL_F_CPU0             200000uL
#define RBA_BOOTCTRL_F_CPU1             300000uL
#define RBA_BOOTCTRL_F_CPU2             300000uL
#define RBA_BOOTCTRL_F_ERAY             80000uL
#define RBA_BOOTCTRL_F_ETH              100000uL
#define RBA_BOOTCTRL_F_FSI              100000uL
#define RBA_BOOTCTRL_F_FSI2             300000uL
#define RBA_BOOTCTRL_F_GTM              100000uL
#define RBA_BOOTCTRL_F_MAX              300000uL
#define RBA_BOOTCTRL_F_MCU_SYSTIMER     100000uL
#define RBA_BOOTCTRL_F_PLL              300000uL
#define RBA_BOOTCTRL_F_PLL_ERAY         80000uL
#define RBA_BOOTCTRL_F_SPB              100000uL
#define RBA_BOOTCTRL_F_SRI              300000uL
#define RBA_BOOTCTRL_F_STM              100000uL


/* Location of CB start */
#define RBA_BOOTCTRL_CBSTART            0x8001C000

/* Location of CB2 start */
#define RBA_BOOTCTRL_CB2START           0x8020C000

#ifndef LINK_RUN
typedef struct
{
    uint32          xStartPattern_u32;              /* Start pattern for BootCtrl configuration                       */
    uint32          xVersionInfo_u32;               /* Configuration version                                          */
    uint32          xCpuFreq_u32;                   /* Configured cpu frequency                                       */
    uint32          adMain_u32;                     /* Configured start address of application                        */
    uint32          adCB_u32;                       /* Configured start address of CB                                 */
    uint32          adCB2_u32;                      /* Configured start address of CB2                                */
    uint32          xCanFDRValue_u32;               /* Configured of can FDR register value                           */
    uint32          xCanBdr_u32;                    /* Configured of can BDR register value                           */
    uint32          adCanPortAdr_u32;               /* Address of can port                                            */
    uint32          xCanPortMsk_u32;                /* Mask for can port                                              */
    uint32          xCanPortVal_u32;                /* Value for can port                                             */
    uint32          xResetLoopCond_u32;             /* Configuration of behavior in case of reset loop                */
    uint32          xRxCanId_u32;                   /* Configured can Rx id                                           */
    uint32          xTxCanId_u32;                   /* Configured can Tx id                                           */
    uint16          xCanNode_u16;                   /* Configured can node                                            */
    uint16          xDummy_u16;                     /* Dummy for alignment                                            */
    uint32          adCanPortJdpAdrTx_u32;          /* Tx Address of jdp can port                                     */
    uint32          xTxCanPortMsk_u32;              /* Tx Mask for jdp can port                                       */
    uint32          xTxCanPortVal_u32;              /* Tx Value for jdp can port                                      */
    uint32          adCanPortJdpAdrRx_u32;          /* Rx Address of jdp can port                                     */
    uint32          xRxCanPortMsk_u32;              /* Rx Mask for jdp can port                                       */
    uint32          xRxCanPortVal_u32;              /* Rx Value for jdp can port                                      */
    uint32          adCanPortJdpAdrRxIp_u32;        /* RxIp Address of jdp can port                                   */
    uint32          xRxIpCanPortMsk_u32;            /* RxIp Mask for jdp can port                                     */
    uint32          xRxIpCanPortVal_u32;            /* RxIp Value for jdp can port                                    */
    uint32          xCanStdIdVal_u32;               /* StdId Value for jdp can node                                   */
    uint32          xCanRxFifoVal_u32;              /* RxFifo Value for jdp can node                                  */
    uint32          xCanTxBufVal_u32;               /* TxBuffer Value for jdp can node                                */
    uint32          adrRST5IOCR_u32;                /* Address port for IOCR register for reading RST5 input signal   */
    uint32          xMskRST5IOCR_u32;               /* Mask for IOCR register for reading RST5 input signal           */
    uint32          adrRST5IN_u32;                  /* Address port for reading RST5 input signal                     */
    uint32          xMskRST5IN_u32;                 /* Mask for reading RST5 input signal                             */
    uint32          xEcuVarPortAddress_u32;         /* Ecu variants port address                                      */
    uint32          xEcuVarPortMask_u32;            /* Ecu variants port mask                                         */
    uint32          xEcuVarPattern0_u32;            /* Ecu variants pattern 0                                         */
    uint32          xEcuVar0RxCanId_u32;            /* Ecu variants Can Rx Id 0                                       */
    uint32          xEcuVar0TxCanId_u32;            /* Ecu variants Can Tx Id 0                                       */
    uint32          xEcuVarPattern1_u32;            /* Ecu variants pattern 1                                         */
    uint32          xEcuVar1RxCanId_u32;            /* Ecu variants Can Rx Id 1                                       */
    uint32          xEcuVar1TxCanId_u32;            /* Ecu variants Can Tx Id 1                                       */
    uint32          xEcuVarPattern2_u32;            /* Ecu variants pattern 2                                         */
    uint32          xEcuVar2RxCanId_u32;            /* Ecu variants Can Rx Id 2                                       */
    uint32          xEcuVar2TxCanId_u32;            /* Ecu variants Can Tx Id 2                                       */
    uint32          xEcuVarPattern3_u32;            /* Ecu variants pattern 3                                         */
    uint32          xEcuVar3RxCanId_u32;            /* Ecu variants Can Rx Id 3                                       */
    uint32          xEcuVar3TxCanId_u32;            /* Ecu variants Can Tx Id 3                                       */
    uint32          xEcuVarPattern4_u32;            /* Ecu variants pattern 4                                         */
    uint32          xEcuVar4RxCanId_u32;            /* Ecu variants Can Rx Id 4                                       */
    uint32          xEcuVar4TxCanId_u32;            /* Ecu variants Can Tx Id 4                                       */
    uint32          xEcuVarPattern5_u32;            /* Ecu variants pattern 5                                         */
    uint32          xEcuVar5RxCanId_u32;            /* Ecu variants Can Rx Id 5                                       */
    uint32          xEcuVar5TxCanId_u32;            /* Ecu variants Can Tx Id 5                                       */
    uint32          xEcuVarPattern6_u32;            /* Ecu variants pattern 6                                         */
    uint32          xEcuVar6RxCanId_u32;            /* Ecu variants Can Rx Id 6                                       */
    uint32          xEcuVar6TxCanId_u32;            /* Ecu variants Can Tx Id 6                                       */
    uint32          xEcuVarPattern7_u32;            /* Ecu variants pattern 7                                         */
    uint32          xEcuVar7RxCanId_u32;            /* Ecu variants Can Rx Id 7                                       */
    uint32          xEcuVar7TxCanId_u32;            /* Ecu variants Can Tx Id 7                                       */
    uint32 *        xScComPort01Adr_pu32;           /* ScCom port 1 adress                                            */
    uint32          xScComPort01Msk_u32;            /* ScCom port 1 mask                                              */
    uint32          xScComPort01Val_u32;            /* ScCom port 1 value                                             */
    uint32 *        xScComPort02Adr_pu32;           /* ScCom port 2 adress                                            */
    uint32          xScComPort02Msk_u32;            /* ScCom port 2 mask                                              */
    uint32          xScComPort02Val_u32;            /* ScCom port 2 value                                             */
    uint32 *        xScComPort03Adr_pu32;           /* ScCom port 3 adress                                            */
    uint32          xScComPort03Msk_u32;            /* ScCom port 3 mask                                              */
    uint32          xScComPort03Val_u32;            /* ScCom port 3 value                                             */
    uint32 *        xScComPort04Adr_pu32;           /* ScCom port 4 adress                                            */
    uint32          xScComPort04Msk_u32;            /* ScCom port 4 mask                                              */
    uint32          xScComPort04Val_u32;            /* ScCom port 4 value                                             */
    uint32 *        xScComPort05Adr_pu32;           /* ScCom port 5 adress                                            */
    uint32          xScComPort05Msk_u32;            /* ScCom port 5 mask                                              */
    uint32          xScComPort05Val_u32;            /* ScCom port 5 value                                             */
    uint32 *        xScComPort06Adr_pu32;           /* ScCom port 6 adress                                            */
    uint32          xScComPort06Msk_u32;            /* ScCom port 6 mask                                              */
    uint32          xScComPort06Val_u32;            /* ScCom port 6 value                                             */
    uint32 *        xScComPort07Adr_pu32;           /* ScCom port 7 adress                                            */
    uint32          xScComPort07Msk_u32;            /* ScCom port 7 mask                                              */
    uint32          xScComPort07Val_u32;            /* ScCom port 7 value                                             */
    uint32 *        xScComPort08Adr_pu32;           /* ScCom port 8 adress                                            */
    uint32          xScComPort08Msk_u32;            /* ScCom port 8 mask                                              */
    uint32          xScComPort08Val_u32;            /* ScCom port 8 value                                             */
    uint32 *        xScComPort09Adr_pu32;           /* ScCom port 9 adress                                            */
    uint32          xScComPort09Msk_u32;            /* ScCom port 9 mask                                              */
    uint32          xScComPort09Val_u32;            /* ScCom port 9 value                                             */
    uint32 *        xScComPort10Adr_pu32;           /* ScCom port 10 adress                                           */
    uint32          xScComPort10Msk_u32;            /* ScCom port 10 mask                                             */
    uint32          xScComPort10Val_u32;            /* ScCom port 10 value                                            */
    uint32 *        xScComPort11Adr_pu32;           /* ScCom port 11 adress                                           */
    uint32          xScComPort11Msk_u32;            /* ScCom port 11 mask                                             */
    uint32          xScComPort11Val_u32;            /* ScCom port 11 value                                            */
    uint32 *        xScComPort12Adr_pu32;           /* ScCom port 12 adress                                           */
    uint32          xScComPort12Msk_u32;            /* ScCom port 12 mask                                             */
    uint32          xScComPort12Val_u32;            /* ScCom port 12 value                                            */
    void *          xScComBaseAdr1_pv;              /* ScCom base address 1                                           */
    void *          xScComBaseAdr2_pv;              /* ScCom base address 2                                           */
    uint32          xScComCfg01_u32;                /* ScCom config value 1                                           */
    uint32          xScComCfg02_u32;                /* ScCom config value 2                                           */
    uint32          xScComCfg03_u32;                /* ScCom config value 3                                           */
    uint32          xScComCfg04_u32;                /* ScCom config value 4                                           */
    uint32          xScComCfg05_u32;                /* ScCom config value 5                                           */
    uint32          xScComCfg06_u32;                /* ScCom config value 6                                           */
    uint32          xScComType_u32;                 /* ScCom system chip type                                         */
    uint32          xDisableRBProg_u32;             /* Disable RB programming                                         */
    uint32          xDisableNoKL15RBProg_u32;       /* Disable RB programming with no KL15                            */
    uint32          xSwitchMSCFreq_u32;             /* Switch MSC module clock to 100Mhz (only JDP Dev3 and Dev4)     */
    uint32          xLCL0Cond_u32;                  /* Lockstep comparator logic for CPU0 activation                  */
    uint32          adCanPortJdpAdrTxRxEn_u32;      /* TxRx Enable signal Address of jdp can port                     */
    uint32          xCanPortJdpValueTxRxEn_u32;     /* TxRx Enable signal Value of jdp can port                       */
    uint32          adCanPortJdpAdrTxRxNstb_u32;    /* TxRx NSTB signal Address of jdp can port                       */
    uint32          xCanPortJdpValueTxRxNstb_u32;   /* TxRx NSTB signal Value of jdp can port                         */
    uint32          adCanPortJdpAdrTxRxGpdo1_u32;   /* TxRx Enable signal GPDO Address of jdp can port                */
    uint32          adCanPortJdpAdrTxRxGpdo2_u32;   /* TxRx NSTB signal GPDO Address of jdp can port                  */
    uint8           xCanPortJdpValueTxRxGpdo1_u8;   /* TxRx Enable signal GPDO Value of jdp can port                  */
    uint8           xCanPortJdpValueTxRxGpdo2_u8;   /* TxRx NSTB signal GPDO Value of jdp can port                    */
    uint8           xReserved[54];                  /* Reserved bytes                                                 */
    uint32          xEndPattern_u32;                /* End pattern for BootCtrl configuration                         */
    uint32          xChecksum_u32;                  /* Checksum over BootCtrl configuration                           */
} rba_BootCrtl_Config_t;

#pragma section ".ram0" awB
extern const rba_BootCrtl_Config_t BootCrtl_Config_cs;
#pragma section
#endif

/* rba_BootCTRL_CFG_H */
#endif


/*<BASDKey>
 ***********************************************************************************************************************
 * $History___:$
 ***********************************************************************************************************************
</BASDKey>*/
