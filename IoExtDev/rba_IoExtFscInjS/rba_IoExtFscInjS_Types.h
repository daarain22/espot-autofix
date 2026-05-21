/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

#ifndef RBA_IOEXTFSCINJS_TYPES_H
#define RBA_IOEXTFSCINJS_TYPES_H

/*
 ***************************************************************************************************
 * Bit position for chip specific common errors
 ***************************************************************************************************
 */
typedef enum
{
    /* rba_IoExtFscSrv Error bits */
    RBA_IOEXTFSCINJS_POS_CE_UVCCP         = RBA_IOEXTFSCSRV_CERR_UVCCP_POS,
    RBA_IOEXTFSCINJS_POS_CE_UVCC5         = RBA_IOEXTFSCSRV_CERR_UVCC5_POS,
    RBA_IOEXTFSCINJS_POS_CE_UVBOOST       = RBA_IOEXTFSCSRV_CERR_UVBOOST_POS,
    RBA_IOEXTFSCINJS_POS_CE_OT            = RBA_IOEXTFSCSRV_CERR_OT_POS,
    RBA_IOEXTFSCINJS_POS_CE_LOSSCLK       = RBA_IOEXTFSCSRV_CERR_LOSSCLK_POS,
    RBA_IOEXTFSCINJS_POS_CE_SPI_WORD      = RBA_IOEXTFSCSRV_CERR_SPI_WORD_POS,
    RBA_IOEXTFSCINJS_POS_CE_SPI_FRAME     = RBA_IOEXTFSCSRV_CERR_SPI_FRAME_POS,
    RBA_IOEXTFSCINJS_POS_CE_SPI_CKSYS     = RBA_IOEXTFSCSRV_CERR_SPI_CKSYS_POS,
    RBA_IOEXTFSCINJS_POS_CE_DIAG10        = RBA_IOEXTFSCSRV_CERR_DIAG10_POS,
    RBA_IOEXTFSCINJS_POS_CE_DIAG11        = RBA_IOEXTFSCSRV_CERR_DIAG11_POS,
    RBA_IOEXTFSCINJS_POS_CE_DIAG20        = RBA_IOEXTFSCSRV_CERR_DIAG20_POS,
    RBA_IOEXTFSCINJS_POS_CE_DIAG21        = RBA_IOEXTFSCSRV_CERR_DIAG21_POS,
    RBA_IOEXTFSCINJS_POS_CE_DIAG30        = RBA_IOEXTFSCSRV_CERR_DIAG30_POS,
    RBA_IOEXTFSCINJS_POS_CE_DIAG31        = RBA_IOEXTFSCSRV_CERR_DIAG31_POS,
    RBA_IOEXTFSCINJS_POS_CE_DRVEN         = RBA_IOEXTFSCSRV_CERR_DRVEN_POS,
    RBA_IOEXTFSCINJS_POS_CE_CHKSUM        = RBA_IOEXTFSCSRV_CERR_CHKSUM_POS,
    RBA_IOEXTFSCINJS_POS_CE_CODE          = RBA_IOEXTFSCSRV_CERR_CODE_POS,
    RBA_IOEXTFSCINJS_POS_CE_REGMON        = RBA_IOEXTFSCSRV_CERR_REGMON_POS,
    /* rba_IoExtFscInjS common errors */
    RBA_IOEXTFSCINJS_POS_CE_SPIINIT       = 16,
    RBA_IOEXTFSCINJS_POS_CE_SPIREQ        = 17,
    RBA_IOEXTFSCINJS_POS_CE_SPITX         = 18,
    RBA_IOEXTFSCINJS_POS_CE_VALDIFF       = 19,
    RBA_IOEXTFSCINJS_POS_CE_TICOUNTOVR    = 20
} rba_IoExtFscInjS_commonErrors_ten;

/*
 ***************************************************************************************************
 * Types
 ***************************************************************************************************
 */

typedef enum
{
    RBA_IOEXTFSCINJS_UNIT_NONE,              /* no physical unit                      */
    RBA_IOEXTFSCINJS_UNIT_NS,                /* Nanoseconds                           */
    RBA_IOEXTFSCINJS_UNIT_MA_BOOST,          /* MilliAmpere with Boost amplification  */
    RBA_IOEXTFSCINJS_UNIT_MA_PULL,           /* MilliAmpere with Pull  amplification  */
    RBA_IOEXTFSCINJS_UNIT_MA_HOLD            /* MilliAmpere with Hold  amplification  */
} rba_IoExtFscInjS_xUnit_ten;

typedef enum
{
    RBA_IOEXTFSCINJS_PARA_TYPE_INVALID           = 0,
    RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG = 1,
    RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_VAR    = 2,
    RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR      = 3,
    RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_ACT    = 4,
    RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_ACT      = 5,
    RBA_IOEXTFSCINJS_PARA_TYPE_VARGRP_INTF_DSET  = 6,
    RBA_IOEXTFSCINJS_PARA_TYPE_OTHER             = 7
} rba_IoExtFscInjS_ParaType_ten;

typedef void (*rba_IoExtFscInjS_ParaCbk_tpfct)(void);

/*
 ***************************************************************************************************
 * Channel info array, all channels with at least one InjS bank
 ***************************************************************************************************
 */
typedef struct
{
    uint16 startRegMask_u16;           /* Start register mask for changing *only* InjS signals */
    uint8  idxDev_u8;                  /* Device on which the channel is located               */
    uint8  idxCh_u8;                   /* The channel on which the InjS bank is located        */
} rba_IoExtFscInjS_xUsedChannelInfo_tst;

/*
 ***************************************************************************************************
 * Injector to hardware ressource assignment
 * => Hardware config from point of view of injectors
 ***************************************************************************************************
 */
typedef struct
{
    uint16 idxStartRegBitPos_u16;     /* Start register bit for this signal                       */
    uint8  idxUsedCh_u8;              /* Index of the channel description in used channels array  */
    uint8  idxBank_u8;                /* Bank on which the injector is located                    */
    uint8  idxRelNum_u8;              /* relative number inside the bank                          */
} rba_IoExtFscInjS_xInjectorInfo_tst;

/*
 ***************************************************************************************************
 * Bank to hardware ressource assignment
 * => Hardware config from point of view of banks
 ***************************************************************************************************
 */
typedef struct
{
    uint16                        xAdrStatusReg_u16;          /* Address of status register                          */
    uint16                        xAdrCtrlReg_u16;            /* Address of control register                         */
    uint16                        xRelAdrDiagData_u16;        /* Relative address of diagnostic data                 */
    uint16                        xRelAdrDiagStatus_u16;      /* Relative address of status word of diagnostic data  */
    uint16                        xRelAdrDSetSel_u16;         /* Relative Address of Dataset selector in DRAM layout */
    uint16                        xRelAdrTiCounter_u16;       /* Relative Address of TiCounter in DRAM layout        */
    uint8                         idxDev_u8;                  /* Device  on which the bank is located                */
    uint8                         idxCh_u8;                   /* Channel on which the bank is located                */
    uint8                         idxSeq_u8;                  /* Seq.    on which the bank is located                */
    uint8                         idxDRamInstInfo_u8;         /* counter for DRamInstInfo                            */
    uint8                         idxFirstSig_u8;             /* Index of first signal of the bank                   */
    uint8                         idxLastSig_u8;              /* Index of last signal of the bank                    */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethSetBankPara_en;   /* Identifier of SpiMethod to write a Bank spec. Para  */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGetBankPara_en;   /* Identifier of SpiMethod to read  a Bank spec. Para  */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGetStReg_en;      /* Method-ID for reading status register               */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethSetCrReg_en;      /* Method-ID for writing control register              */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGetDiagData_en;   /* Method-ID for reading diagnostic data               */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethSetDiagData_en;   /* Method-ID for writing diagnostic status word        */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGetTiCounter_en;  /* Method-ID for reading ti counter                    */
} rba_IoExtFscInjS_xBankInfo_tst;

/*
 ***************************************************************************************************
 * DRAM Instances to hardware ressource assignment
 * Every eMGS channel which runs rba_IoExtFscInjS is a DRAM instance (=DRAM of the very channel).
 * => The DRam Instances are directly related to the *logic* enumeration of all eMGS channels!
 ***************************************************************************************************
 */
typedef struct
{
    const uint16 *                xDramInstInitContent_pcau16; /* Ptr to init values of this DRAM instance              */
    const uint8 *                 xParaVarAddr_pcau8;          /* Ptr to array of addresses for paras with intf         */
    const uint8 *                 xParaVarGrpAddr_pcau8;       /* Ptr to array of addresses for para groups with intf   */
    uint16                        xDRamInstBaseAddr_u16;       /* DRAM instance base address                            */
    uint16                        idxDRamInstInitBufStart_u16; /* DRAM instance init buffer start index                 */
    uint16                        xDramInstSize_u16;           /* Size of this DRAM instance in words                   */
    uint8                         idxDev_u8;                   /* Device on which the channel is located                */
    uint8                         idxCh_u8;                    /* The channel on which the dram inst is located         */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGlobSetDSet_en;    /* Identifier of SpiMethod to write a Global Datasets    */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGlobGetDSet_en;    /* Identifier of SpiMethod to read  a Global Datasets    */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGlobSetPara_en;    /* Identifier of SpiMethod to write a Global Parameter   */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethGlobGetPara_en;    /* Identifier of SpiMethod to read  a Global Parameter   */
    rba_IoExtFscSrv_MethodId_ten  idxSpiMethInit_en;           /* Identifier of SpiMethod to init the complete DRamInst */
} rba_IoExtFscInjS_xDRamInstInfo_tst;

/*
 ***************************************************************************************************
 * Parameter info
 ***************************************************************************************************
 */
typedef struct
{
    rba_IoExtFscInjS_ParaType_ten   xType_en;
    rba_IoExtFscInjS_xUnit_ten      xUnit_en;
    sint16                          xRTOffset_s16;
    uint8                           xValueIdx_u8;
    uint8                           xCallbackIdx_u8;
} rba_IoExtFscInjS_ParaInfo_tst;

#endif /* RBA_IOEXTFSCINJS_TYPES_H */

/*! @} */
