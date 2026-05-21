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

#ifndef RBA_IOEXTFSCPROVLV_TYPES_H
#define RBA_IOEXTFSCPROVLV_TYPES_H

/*
 **********************************************************************************************************************
 * Data set for current regulation (DSET0, DET1)
 **********************************************************************************************************************
 */
typedef struct
{
    sint32 iHigh_s32;   /* Upper current limit for 2 point governor */
    sint32 iLow_s32;    /* Lower current limit for 2 point governor */
    sint32 tiFw_s32;    /* Freewheeling time for 2 point governor   */
    sint32 tiLhOff_s32; /* HS-off period in limp home               */
    sint32 tiLhOn_s32;  /* HS-on period in limp home                */
} rba_IoExtFscProVlv_DSetPhys_tst;

/*
 **********************************************************************************************************************
 * Type of a measurement
 **********************************************************************************************************************
 */
typedef enum
{
    RBA_IOEXTFSCPROVLV_EDGE_NO_DATA,    /* No measurement data available  */
    RBA_IOEXTFSCPROVLV_EDGE_FALLING,    /* Measurement of falling current */
    RBA_IOEXTFSCPROVLV_EDGE_RISING,     /* Measurement of rising current  */
} rba_IoExtFscProVlv_EdgeType_ten;

/*
 **********************************************************************************************************************
 * Measurement of rising or falling current
 **********************************************************************************************************************
 */
typedef struct
{
    sint32                          iLo_s32;                /* Lower current level          */
    sint32                          iHi_s32;                /* Upper current level          */
    uint32                          tiFreeWheelingLo_u32;   /* Additional freewheeling time */
    uint32                          tiDelta_u32;            /* Time between current levels  */
    rba_IoExtFscProVlv_EdgeType_ten edgeType_en;            /* Type of measurement          */
} rba_IoExtFscProVlv_EdgeMeasurement_tst;

/*
 **********************************************************************************************************************
 * Bit position for chip specific common errors
 **********************************************************************************************************************
 */
typedef enum
{
    /* rba_IoExtFscSrv Error bits */
    RBA_IOEXTFSCPROVLV_POS_CE_UVCCP     = RBA_IOEXTFSCSRV_CERR_UVCCP_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_UVCC5     = RBA_IOEXTFSCSRV_CERR_UVCC5_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_UVBOOST   = RBA_IOEXTFSCSRV_CERR_UVBOOST_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_OT        = RBA_IOEXTFSCSRV_CERR_OT_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_LOSSCLK   = RBA_IOEXTFSCSRV_CERR_LOSSCLK_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_SPI_WORD  = RBA_IOEXTFSCSRV_CERR_SPI_WORD_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_SPI_FRAME = RBA_IOEXTFSCSRV_CERR_SPI_FRAME_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_SPI_CKSYS = RBA_IOEXTFSCSRV_CERR_SPI_CKSYS_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_DIAG10    = RBA_IOEXTFSCSRV_CERR_DIAG10_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_DIAG11    = RBA_IOEXTFSCSRV_CERR_DIAG11_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_DIAG20    = RBA_IOEXTFSCSRV_CERR_DIAG20_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_DIAG21    = RBA_IOEXTFSCSRV_CERR_DIAG21_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_DIAG30    = RBA_IOEXTFSCSRV_CERR_DIAG30_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_DIAG31    = RBA_IOEXTFSCSRV_CERR_DIAG31_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_DRVEN     = RBA_IOEXTFSCSRV_CERR_DRVEN_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_CHKSUM    = RBA_IOEXTFSCSRV_CERR_CHKSUM_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_CODE      = RBA_IOEXTFSCSRV_CERR_CODE_POS,
    RBA_IOEXTFSCPROVLV_POS_CE_REGMON    = RBA_IOEXTFSCSRV_CERR_REGMON_POS,
    /* rba_IoExtFscProVlv common errors */
    RBA_IOEXTFSCPROVLV_POS_CE_SPIINIT   = 16,   /* SPI request for initializing DRAM rejected                     */
    RBA_IOEXTFSCPROVLV_POS_CE_SPIREQ    = 17,   /* SPI request for reading/writing parameter/data set rejected    */
    RBA_IOEXTFSCPROVLV_POS_CE_SPITX     = 18    /* SPI transmission for reading/writing parameter/data set failed */
} rba_IoExtFscProVlv_CommonErrors_ten;

/*
 **********************************************************************************************************************
 * Unit and type for parameters
 **********************************************************************************************************************
 */

/* Conversion types */
typedef enum
{
    RBA_IOEXTFSCPROVLV_CNVN_NONE,     /* No conversion                     */
    RBA_IOEXTFSCPROVLV_CNVN_NS2EOC,   /* Nanoseconds <-> EOC value (ticks) */
    RBA_IOEXTFSCPROVLV_CNVN_MA2DAC,   /* Milliampere <-> DAC value         */
    RBA_IOEXTFSCPROVLV_CNVN_DSET,     /* Data set of actuation parameters  */
    RBA_IOEXTFSCPROVLV_CNVN_MEASMT    /* Measurement parameters            */
} rba_IoExtFscProVlv_Cnvn_ten;

/* Parameter interface types */
typedef enum
{
    RBA_IOEXTFSCPROVLV_PARA_TYPE_NO_INTF           = 0, /* No interface, parameter not supported   */
    RBA_IOEXTFSCPROVLV_PARA_TYPE_CONST_INTF_CONFIG = 1, /* Constant value, GetConfig interface     */
    RBA_IOEXTFSCPROVLV_PARA_TYPE_CONST_INTF_VAR    = 2, /* Constant value, GetVar interface        */
    RBA_IOEXTFSCPROVLV_PARA_TYPE_CVAR_INTF_VAR     = 3, /* C-variable, GetVar/SetVar interface     */
    RBA_IOEXTFSCPROVLV_PARA_TYPE_DRAM_INTF_VAR     = 4, /* DRAM value, GetVar/SetVar interface     */
    RBA_IOEXTFSCPROVLV_PARA_TYPE_DRAMGRP_INTF_DSET = 5, /* DRAM group, GetDSet/SetDset interface   */
    RBA_IOEXTFSCPROVLV_PARA_TYPE_OTHER             = 6  /* Internal parameter (DRAM group element) */
} rba_IoExtFscProVlv_ParaType_ten;

/* Callback types */
typedef void (*rba_IoExtFscProVlv_ParaCbk_tpfct)(void);
typedef void (*rba_IoExtFscProVlv_MethCbk_tpfct)(void);

/*
 **********************************************************************************************************************
 * Parameter info
 **********************************************************************************************************************
 */
typedef struct
{
    rba_IoExtFscProVlv_ParaType_ten xParaType_en;       /* Parameter type */
    uint8                           idxValue_u8;        /* Index of the parameter value in the value array */
    uint8                           xCnvnIdx_u8;        /* Index of the conversion rule in the conversion array */
    uint8                           xCallbackIdx_u8;    /* Index of the callback function in the callback array */
} rba_IoExtFscProVlv_ParaInfo_tst;

/*
 **********************************************************************************************************************
 * Conversion info
 **********************************************************************************************************************
 */
typedef struct
{
    sint16                      xCnvnPara1_s16; /* 1st conversion parameter */
    sint16                      xCnvnPara2_s16; /* 2nd conversion parameter */
    rba_IoExtFscProVlv_Cnvn_ten xCnvn_en;       /* Conversion type          */
} rba_IoExtFscProVlv_CnvnRule_tst;

/*
 **********************************************************************************************************************
 * Signal info / resource assignment
 **********************************************************************************************************************
 */
typedef struct
{
    /* Pointers to signal specific SPI callback functions */
    rba_IoExtFscProVlv_MethCbk_tpfct adrCbkSpiMethSetDSet_pfct;     /* Set data set                                   */
    rba_IoExtFscProVlv_MethCbk_tpfct adrCbkSpiMethGetDSet_pfct;     /* Get data set                                   */
    rba_IoExtFscProVlv_MethCbk_tpfct adrCbkSpiMethSetPara_pfct;     /* Set parameter                                  */
    rba_IoExtFscProVlv_MethCbk_tpfct adrCbkSpiMethGetPara_pfct;     /* Get parameter                                  */
    rba_IoExtFscProVlv_MethCbk_tpfct adrCbkSpiMethGetMeasmt_pfct;   /* Read measurement values                        */
    rba_IoExtFscProVlv_MethCbk_tpfct adrCbkSpiMethGetStReg_pfct;    /* Read status register                           */
    /* SpiMethod identifiers */
    rba_IoExtFscSrv_MethodId_ten     idxSpiMethSetDSet_en;          /* Set data set                                   */
    rba_IoExtFscSrv_MethodId_ten     idxSpiMethGetDSet_en;          /* Get data set                                   */
    rba_IoExtFscSrv_MethodId_ten     idxSpiMethSetPara_en;          /* Set parameter                                  */
    rba_IoExtFscSrv_MethodId_ten     idxSpiMethGetPara_en;          /* Get parameter                                  */
    rba_IoExtFscSrv_MethodId_ten     idxSpiMethGetMeasmt_en;        /* Read measurement values                        */
    rba_IoExtFscSrv_MethodId_ten     idxSpiMethGetStReg_en;         /* Read status register                           */
    rba_IoExtFscSrv_MethodId_ten     idxSpiMethInit_en;             /* DRAM initialization                            */
    /* Signal specific data */
    const uint16 *                   xDramInitContent_pcau16;       /* Pointer to DRAM initialization values          */
    const uint8 *                    xIdxIndir_pcau8;               /* Pointer to array of indirect parameter indices */
    uint16                           xDRamBaseAddr_u16;             /* Base address of the DRAM block                 */
    uint16                           xDramSize_u16;                 /* Size of the DRAM block in words                */
    uint16                           xAdrMeasmt_u16;                /* DRAM address of measurement data               */
    uint16                           xAdrStatusReg_u16;             /* Address of status register                     */
    uint16                           idxDRamInitBufStart_u16;       /* Index of 1st word in DRAM init buffer          */
} rba_IoExtFscProVlv_SignalInfo_tst;

/*
 **********************************************************************************************************************
 * Struct for holding PBS config set dependent data
 **********************************************************************************************************************
 */
typedef struct
{
    const rba_IoExtFscProVlv_SignalInfo_tst  * SignalInfo_pcast;        /* Pointer to signal information array */
    const uint8                              * idxSignalAlias_pcau8;    /* Pointer to signal alias array */
    uint8                                      numSig_u8;               /* Number of signals */
} rba_IoExtFscProVlv_ConfigAry_tst;

#endif /* RBA_IOEXTFSCPROVLV_TYPES_H */
