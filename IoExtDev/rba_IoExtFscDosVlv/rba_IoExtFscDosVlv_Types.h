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
 * \rba_comp rba_IoExtFscDosVlv
 *  @{
 */

#ifndef RBA_IOEXTFSCDOSVLV_TYPES_H
#define RBA_IOEXTFSCDOSVLV_TYPES_H

/*
 ***************************************************************************************************
 * Bit position for chip specific common errors
 ***************************************************************************************************
 */
typedef enum
{
    /* rba_IoExtFscSrv Error bits */
    RBA_IOEXTFSCDOSVLV_POS_CE_UVCCP         = RBA_IOEXTFSCSRV_CERR_UVCCP_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_UVCC5         = RBA_IOEXTFSCSRV_CERR_UVCC5_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_UVBOOST       = RBA_IOEXTFSCSRV_CERR_UVBOOST_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_OT            = RBA_IOEXTFSCSRV_CERR_OT_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_LOSSCLK       = RBA_IOEXTFSCSRV_CERR_LOSSCLK_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_SPI_WORD      = RBA_IOEXTFSCSRV_CERR_SPI_WORD_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_SPI_FRAME     = RBA_IOEXTFSCSRV_CERR_SPI_FRAME_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_SPI_CKSYS     = RBA_IOEXTFSCSRV_CERR_SPI_CKSYS_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_DIAG10        = RBA_IOEXTFSCSRV_CERR_DIAG10_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_DIAG11        = RBA_IOEXTFSCSRV_CERR_DIAG11_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_DIAG20        = RBA_IOEXTFSCSRV_CERR_DIAG20_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_DIAG21        = RBA_IOEXTFSCSRV_CERR_DIAG21_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_DIAG30        = RBA_IOEXTFSCSRV_CERR_DIAG30_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_DIAG31        = RBA_IOEXTFSCSRV_CERR_DIAG31_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_DRVEN         = RBA_IOEXTFSCSRV_CERR_DRVEN_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_CHKSUM        = RBA_IOEXTFSCSRV_CERR_CHKSUM_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_CODE          = RBA_IOEXTFSCSRV_CERR_CODE_POS,
    RBA_IOEXTFSCDOSVLV_POS_CE_REGMON        = RBA_IOEXTFSCSRV_CERR_REGMON_POS,
    /* rba_IoExtFscDosVlv common errors */
    RBA_IOEXTFSCDOSVLV_POS_CE_SPIINIT       = 16,
    RBA_IOEXTFSCDOSVLV_POS_CE_SPIREQ        = 17,
    RBA_IOEXTFSCDOSVLV_POS_CE_SPITX         = 18,
    RBA_IOEXTFSCDOSVLV_POS_CE_VALDIFF       = 19
} rba_IoExtFscDosVlv_commonErrors_ten;

/*
 ***************************************************************************************************
 * Unit and type for parameters
 ***************************************************************************************************
 */
typedef enum
{
    RBA_IOEXTFSCDOSVLV_UNIT_NONE, /* no physical unit */
    RBA_IOEXTFSCDOSVLV_UNIT_NS    /* Nanoseconds      */
} rba_IoExtFscDosVlv_xUnit_ten;

typedef enum
{
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_INVALID           = 0,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_CONST_INTF_CONFIG = 1,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_CONST_INTF_VAR    = 2,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_CONST_INTF_INT    = 3,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_VAR_INTF_VAR      = 4,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_CONST_INTF_ACT    = 5,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_VAR_INTF_ACT      = 6,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_VARGRP_INTF_DSET  = 7,
    RBA_IOEXTFSCDOSVLV_PARA_TYPE_OTHER             = 8
} rba_IoExtFscDosVlv_ParaType_ten;

typedef void (*rba_IoExtFscDosVlv_ParaCbk_tpfct)(void);
typedef void (*rba_IoExtFscDosVlv_MethCbk_tpfct)(void);
typedef void (*rba_IoExtFscDosVlv_SpiCbk_tpfct)(void);

/*
 ***************************************************************************************************
 * Parameter info
 ***************************************************************************************************
 */
typedef struct
{
    rba_IoExtFscDosVlv_ParaType_ten   xType_en;         /* Parameter type, see rba_IoExtFscDosVlv_ParaType_ten */
    rba_IoExtFscDosVlv_xUnit_ten      xUnit_en;         /* Parameter unit, see rba_IoExtFscDosVlv_xUnit_ten */
    sint16                            xRTOffset_s16;    /* End of count value correction for timer modification during runtime */
    uint8                             xValueIdx_u8;     /* Index of the value in the value array (holds direct value for const, dram offset for variable) */
    uint8                             xCallbackIdx_u8;  /* Index of the callback in the callback array */
} rba_IoExtFscDosVlv_ParaInfo_tst;

/*
 ***************************************************************************************************
 * Signal info / resource assignment
 ***************************************************************************************************
 */
typedef struct
{
    rba_IoExtFscSrv_MethodId_ten            idxSpiMethSetDSet_en;        /* Identifier of SpiMethod to write a signal specific dataset         */
    rba_IoExtFscSrv_MethodId_ten            idxSpiMethGetDSet_en;        /* Identifier of SpiMethod to read  a signal specific dataset         */
    rba_IoExtFscSrv_MethodId_ten            idxSpiMethSetPara_en;        /* Identifier of SpiMethod to write a signal specific parameter       */
    rba_IoExtFscSrv_MethodId_ten            idxSpiMethGetPara_en;        /* Identifier of SpiMethod to read  a signal specific parameter       */
    rba_IoExtFscSrv_MethodId_ten            idxSpiMethInit_en;           /* Identifier of SpiMethod to init signal specific dram content       */
    rba_IoExtFscSrv_MethodId_ten            idxSpiMethGetStReg_en;       /* Identifier of SpiMethod to read the status register                */
    rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethSetDSet_tpfct;  /* Method callback for SpiMethod to write a signal specific dataset   */
    rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethGetDSet_tpfct;  /* Method callback for SpiMethod to read  a signal specific dataset   */
    rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethSetPara_tpfct;  /* Method callback for SpiMethod to write a signal specific parameter */
    rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethGetPara_tpfct;  /* Method callback for SpiMethod to read  a signal specific parameter */
    rba_IoExtFscDosVlv_MethCbk_tpfct        adrCbkSpiMethGetStReg_tpfct; /* Method callback for SpiMethod to read the status register          */
    const uint16 *                          xDramInitContent_pcau16;     /* Ptr to init values for signal specific DRAM block                  */
    const rba_IoExtFscDosVlv_ParaInfo_tst * xParaInfo_pcast;             /* Ptr to signal specific parameter info, size equal for all signals  */
    const sint32 *                          xParaConst_pcas32;           /* Ptr to signal specific const values                                */
    const uint8 *                           xParaVarAddr_pcau8;          /* Ptr to array of addresses for parameter with interface             */
    const uint8 *                           xParaVarGrpAddr_pcau8;       /* Ptr to array of addresses for parameter groups with interf.        */
    uint16                                  xAdrStatusReg_u16;           /* Address of status register                                         */
    uint16                                  xDRamBaseAddr_u16;           /* Base address of the DRAM block for this signal                     */
    uint16                                  xDramSize_u16;               /* Size of the DRAM block for this signal in words                    */
    uint16                                  idxDRamInitBufStart_u16;     /* Index of the 1st word of this signal dram in dram init buffer      */
    uint8                                   idxDev_u8;                   /* Device  on which the signal is located                             */
    uint8                                   idxCh_u8;                    /* Channel on which the signal is located                             */
    uint8                                   idxSeq_u8;                   /* Seq.    on which the signal is located                             */
} rba_IoExtFscDosVlv_xSignalInfo_tst;

#endif /* RBA_IOEXTFSCDOSVLV_TYPES_H */

/*! @} */
