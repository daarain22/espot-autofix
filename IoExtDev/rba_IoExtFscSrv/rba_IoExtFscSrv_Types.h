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

#ifndef RBA_IOEXTFSCSRV_TYPES_H
#define RBA_IOEXTFSCSRV_TYPES_H

typedef struct
{
    void (*IsrDiag10_pfct)(void);         /*-----------------------------------------------------*/
    void (*IsrDiag11_pfct)(void);         /*                                                     */
    void (*IsrDiag20_pfct)(void);         /* The pointer is NULL if there is no callback for the */
    void (*IsrDiag21_pfct)(void);         /* specific error is configured.                       */
    void (*IsrDiag30_pfct)(void);         /*                                                     */
    void (*IsrDiag31_pfct)(void);         /* If there is one or more configured callbacks then   */
    void (*IsrCode10_pfct)(void);         /* a function is generated which call the callbacks    */
    void (*IsrCode11_pfct)(void);         /*                                                     */
    void (*IsrCode20_pfct)(void);         /* This function will be referenced here.              */
    void (*IsrCode21_pfct)(void);         /*                                                     */
    void (*IsrCode30_pfct)(void);         /*                                                     */
    void (*IsrCode31_pfct)(void);         /*                                                     */
    void (*IsrCrc1_pfct)(void);           /*                                                     */
    void (*IsrCrc2_pfct)(void);           /*                                                     */
    void (*IsrCrc3_pfct)(void);           /*                                                     */
    void (*IsrDrvEn_pfct)(void);          /*                                                     */
    void (*IsrSpi_pfct)(void);            /*                                                     */
    void (*IsrCkSys_pfct)(void);          /*-----------------------------------------------------*/
} rba_IoExtFscSrv_IsrCallbackC_tst;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
/* because of a self-reference of the following structure it is not possible to declare the
   structure within the type definition as it is usually done
   the mechanism below is taken from ISO/IEC 9899:1999, chapter 6.7.2.3 Tags, section 10 */
typedef struct rba_IoExtFscSrv_RomCh_struct rba_IoExtFscSrv_RomCh_tst;
struct  rba_IoExtFscSrv_RomCh_struct
{
    const Spi_DataType              * dataTx_puo;       /* const ptr to TX buffer of channel     */
    Spi_DataType                    * dataRx_puo;             /* ptr to RX buffer of channel     */
    const rba_IoExtFscSrv_RomCh_tst * nextCh_pcst;            /* ptr to next channel (NULL=last) */
    const Spi_ChannelType             Id_cu8;                 /* channel id                      */
    Spi_NumberOfDataType              NumData_u16;            /* data length                     */
};
typedef struct rba_IoExtFscSrv_RamCh_struct rba_IoExtFscSrv_RamCh_tst;
struct  rba_IoExtFscSrv_RamCh_struct
{
    Spi_DataType                    * dataTx_puo;             /* ptr to TX buffer of channel     */
    Spi_DataType                    * dataRx_puo;             /* ptr to RX buffer of channel     */
    const rba_IoExtFscSrv_RamCh_tst * nextCh_pcst;            /* ptr to next channel (NULL=last) */
    const Spi_ChannelType             Id_cu8;                 /* channel id                      */
    Spi_NumberOfDataType              NumData_u16;            /* data length                     */
};
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
typedef struct
{
    const rba_IoExtFscSrv_RomCh_tst * Ch_pcst;                /* pointer to first channel        */
    const Spi_SequenceType            Id_cu8;                 /* sequence id                     */
} rba_IoExtFscSrv_RomSeq_tst;
#define RBA_IOEXTFSCSRV_ROMSEQ_TST_NULL    NULL_PTR,0u
typedef struct
{
    const rba_IoExtFscSrv_RamCh_tst * Ch_pcst;                /* pointer to first channel        */
    const Spi_SequenceType            Id_cu8;                 /* sequence id                     */
} rba_IoExtFscSrv_RamSeq_tst;
#define RBA_IOEXTFSCSRV_RAMSEQ_TST_NULL    NULL_PTR,0u

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/


/*--------------------------------------------------------------------------------------------------------*/
/* CHANNEL specific types                                                                                 */
/*--------------------------------------------------------------------------------------------------------*/
typedef struct
{
    uint16    mskSeq0_u16;                    /* mask for all valid bitpos of seq0       */
    uint16    mskSeq1_u16;                    /* mask for all valid bitpos of seq1       */
    uint16    shftSeq1_u16;                   /* shift for seq1                          */
} rba_IoExtFscSrv_StartRegC_tst;
#define RBA_IOEXTFSCSRV_STARTREGC_TST_NULL    0u,0u,0u
#define RBA_IOEXTFSCSRV_STARTREGC_TST_T0      0x003Fu,0x0FC0u,2u
#define RBA_IOEXTFSCSRV_STARTREGC_TST_T1      0x00FFu,0xFF00u,0u

typedef struct
{
    void     (*xCallback_pfct)(void);         /* user callback                           */
    sint32  * datUserBuf_ps32;                /* Data pointer (in case of read)          */
#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    uint32    tiClbk_u32;                     /* callback runtime of last method acces   */
    uint32    tiClbkMax_u32;                  /* maximum runtime of  callback            */
#endif
    uint16    xValue_u16;                     /* value        (in case of write)         */
    uint16    xError_u16;                     /* error information of the communication  */
    uint16    stItf_u16;                      /* indication if free or not               */
} rba_IoExtFscSrv_StartReg_tst;

typedef struct
{
    rba_IoExtFscSrv_RomSeq_tst               SeqCod_st;               /* Ini code  sequence        */
#ifdef RBA_IOEXTFSCSRV_CFG_SILICON3325_AC
    // In case we have a device type T1=3325 we must provide two different hexfiles for two incompatible silicon revisions.
    // During ini phase the currently build in silicon is detected and the correct hex file is selected
    // This requires a lot of FLASH resources but it is needed for compatible reason during a transition period of 1 year
    rba_IoExtFscSrv_RomSeq_tst               SeqCodOld_st;               /* +++++++++++++++++++++++++ Ini code  sequence        */
#endif
    rba_IoExtFscSrv_RamSeq_tst               SeqStr_st;               /* Start Reg sequence        */
    rba_IoExtFscSrv_StartRegC_tst            StartReg_st;             /* Start Reg values          */
} rba_IoExtFscSrv_ChannelC_tst;
#define RBA_IOEXTFSCSRV_CHANNELC_TST_NULL    RBA_IOEXTFSCSRV_ROMSEQ_TST_NULL,RBA_IOEXTFSCSRV_RAMSEQ_TST_NULL,RBA_IOEXTFSCSRV_STARTREGC_TST_NULL

typedef struct
{
    rba_IoExtFscSrv_StartReg_tst     StartReg_st;               /* Start register       */

} rba_IoExtFscSrv_Channel_tst;

/*--------------------------------------------------------------------------------------------------------*/
/* DEVICE specific types (always once per device)                                                         */
/*--------------------------------------------------------------------------------------------------------*/
typedef struct
{
    void     (*xCallback_pfct)(void);         /* user callback                           */
    sint32  * datUserBuf_ps32;                /* Data pointer (in case of read)          */
#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    uint32    tiClbk_u32;                     /* callback runtime of last method acces   */
    uint32    tiClbkMax_u32;                  /* maximum runtime of  callback            */
#endif
    uint16    xError_u16;                     /* error information of the communication  */
    uint16    stItf_u16;                      /* indication if free or not               */
} rba_IoExtFscSrv_DrvenStatus_tst;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
typedef struct
{
    uint16                           regIdent_u16;
    uint8                            cntIsr_u8;
    rba_IoExtFscSrv_DrvenStatus_tst  DrvEn_st;                        /* drive eneable status          */
} rba_IoExtFscSrv_Device_tst;
#define RBA_IOEXTFSCSRV_DEVICE_TST_NULL    0u,0u,0u

typedef struct
{
    rba_IoExtFscSrv_RomSeq_tst               SeqVer_st;               /* version id sequence           */
    rba_IoExtFscSrv_RomSeq_tst               SeqReg_st;               /* Ini Register sequence         */
#ifdef RBA_IOEXTFSCSRV_CFG_SILICON3325_AC
    // In case we have a device type T1=3325 we must provide two different hexfiles for two incompatible silicon revisions.
    // During ini phase the currently build in silicon is detected and the correct hex file is selected
    // This requires a lot of FLASH resources but it is needed for compatible reason during a transition period of 1 year
    rba_IoExtFscSrv_RomSeq_tst               SeqRegOld_st;               /* +++++++++++++ Ini Register sequence         */
#endif
    rba_IoExtFscSrv_RomSeq_tst               SeqClk_st;               /* Ini sequence                  */
    rba_IoExtFscSrv_RomSeq_tst               SeqExe_st;               /* start microcode sequence      */
    rba_IoExtFscSrv_RamSeq_tst               SeqSta_st;               /* status sequence               */
    rba_IoExtFscSrv_RomSeq_tst               SeqIsr_st;               /* interrupt sequence            */
    rba_IoExtFscSrv_RomSeq_tst               SeqDve_st;               /* Drive enable sequence         */
#ifdef RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE
    rba_IoExtFscSrv_RamSeq_tst               SeqRegMon_st;            /* Register Monitoring sequence  */
#endif
    Std_ReturnType                        (* SetupSpi_pfct)(void);    /* function to init spi buffer   */
    Std_ReturnType                        (* SetupIsr_pfct)(void);    /* function to init srn          */
    const rba_IoExtFscSrv_IsrCallbackC_tst * IsrCallback_pcst;        /* pointer to the ISR callbacks  */

    const rba_IoExtFscSrv_ChannelC_tst     * Cha_pca;                 /* ptr to array of channel data  */
          rba_IoExtFscSrv_Channel_tst      * Cha_pa;                  /* ptr to array of channel data  */
    uint16                                   nrCha_u16;               /* number of channels (2,3)      */
#ifdef RBA_IOEXTFSCSRV_CFG_PERIMON_ENABLE
    uint16                                   regSpiConf_u16;          /* expected value for SPI_CONFIG register */
#endif
    uint16                                   regIdent_u16;            /* expected value for IDENT register */
#ifdef RBA_IOEXTFSCSRV_CFG_SILICON3325_AC
    // In case we have a device type T1=3325 we must provide two different hexfiles for two incompatible silicon revisions.
    // During ini phase the currently build in silicon is detected and the correct hex file is selected
    // This requires a lot of FLASH resources but it is needed for compatible reason during a transition period of 1 year
    uint16                                   regIdentOld_u16;            /* ++++++++++++++++++++++++++++++expected value for IDENT register */
#endif
} rba_IoExtFscSrv_DeviceC_tst;

/*--------------------------------------------------------------------------------------------------------*/
/* METHOD specific types                                                                                  */
/*--------------------------------------------------------------------------------------------------------*/
typedef struct
{
    void      (*xCallback_pfct)(void);   /* user callback                           */
#ifdef RBA_IOEXTFSCSRV_CFG_DEBUG_CALLBACK_ENABLE
    uint32    tiClbk_u32;                /* callback runtime of last method acces   */
    uint32    tiClbkMax_u32;             /* maximum runtime of  callback            */
#endif
    uint16    xError_u16;                /* execution errors                        */
    uint16    stItf_u16;                 /* indication if free or not               */
} rba_IoExtFscSrv_Method_tst;

typedef struct
{
    void                             * datUserBuf_pv;        /* Data pointer                     */
    const rba_IoExtFscSrv_RamSeq_tst   Seq_st;               /* Method spi sequence              */
} rba_IoExtFscSrv_MethodC_tst;
#define RBA_IOEXTFSCSRV_METHODC_TST_NULL    NULL_PTR,{RBA_IOEXTFSCSRV_RAMSEQ_TST_NULL}

/*--------------------------------------------------------------------------------------------------------*/
/* DIAG specific types                                                                                    */
/*--------------------------------------------------------------------------------------------------------*/
typedef struct
{
    uint16    stCerr_u16;              /* value if the central error instance      */
} rba_IoExtFscSrv_Diag_tst;
#define RBA_IOEXTFSCSRV_DIAG_TST_NULL    0u

typedef struct
{
    uint16    Map_u16;                /* involved devices for this instance */
} rba_IoExtFscSrv_DiagC_tst;
#define RBA_IOEXTFSCSRV_DIAGC_TST_NULL    0u


/*--------------------------------------------------------------------------------------------------------*/
/* REGMON specific types                                                                                  */
/*--------------------------------------------------------------------------------------------------------*/

typedef struct
{
   uint16                        stItf_u16;          /* state of currently monitored register    */
   uint16                        idxCurr_u16;        /* Index of currently monitored register    */
   uint16                        idxFailedFirst_u16; /* Index of register where the monitoring failed the first time since init */
   uint16                        regFailedFirst_u16; /* Value of register where the monitoring failed the first time since init */
   uint16                        idxFailedLst_u16;   /* Index of register where the monitoring failed last */
   uint16                        regFailedLst_u16;   /* Value of register where the monitoring failed last */
} rba_IoExtFscSrv_RegMon_tst;
#define RBA_IOEXTFSCSRV_REGMON_TST_NULL    RBA_IOEXTFSCSRV_ITF_FREE,0u,0xFFFFu,0,0xFFFFu,0u

typedef struct
{
    uint8                        idxDev_u8;          /* Device index of monitored register       */
    uint8                        adrReg_u8;          /* address (low byte) of monitored register */
    uint16                       regExpt_u16;        /* Expected register value                  */
    uint16                       dataMask_u16;       /* Bit mask for selection of monitored bits */
} rba_IoExtFscSrv_RegMonC_tst;

/*--------------------------------------------------------------------------------------------------------*/
/* Global postbuild selectable container                                                                  */
/*--------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const rba_IoExtFscSrv_DeviceC_tst   * Dev_pca;        /* ptr to array of device data FLASH */
          rba_IoExtFscSrv_Device_tst    * Dev_pa;         /* ptr to array of device data RAM   */
    const rba_IoExtFscSrv_MethodC_tst   * Method_pca;     /* ptr to array of Method data       */
          rba_IoExtFscSrv_Method_tst    * Method_pa;      /* ptr to array of Method data RAM   */
    const rba_IoExtFscSrv_DiagC_tst     * Diag_pca;       /* ptr to array of Diag data         */
#ifdef RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE
    const rba_IoExtFscSrv_RegMonC_tst   * RegMon_pca;     /* ptr to array of Regmon data       */
#endif
    uint16                                nrDev_u16;      /* number of devices                 */
    uint16                                nrMethod_u16;   /* number of methods                 */
    uint16                                nrDiag_u16;     /* number of diag instances          */
#ifdef RBA_IOEXTFSCSRV_CFG_REGMON_ENABLE
    uint16                                nrRegMon_u16;   /* number of RegMon entries          */
#endif
} rba_IoExtFscSrv_PbC_tst;

typedef uint32 rba_IoExtFscSrv_ConfigType;

#endif
