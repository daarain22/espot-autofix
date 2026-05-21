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
#ifndef IGNCLPSDD_PRIV_H
#define IGNCLPSDD_PRIV_H

/* ##################### */
/* ### Configuration ### */
/* ##################### */

#define IGNCLPS_CONF_SPI_TICKS              0x1E
#define IGNCLPS_CONF_NENGLIMIT				2800
#define IGNCLPS_CONF_CK200_INIT_ATTEMPTS    7u      /* number of CK200 initialization attempts before registration of error in DSM */
#define IGNCLPS_CONF_CK200_OSC_FREQ         4000UL  /* Nominal frequency of CK200 internal RC oscillator = 4 MHz */
#define IGNCLPS_CONF_CK200_OSC_MIN_CALVAL   0x00    /* Minimum allowable value for oscillator calibration register */
#define IGNCLPS_CONF_CK200_OSC_MAX_CALVAL   0x3F    /* Maximum allowable value for oscillator calibration register */
#define IGNCLPS_CONF_CK200_OSC_INIT_CALVAL  0x20    /* Standard value for oscillator calibration register after initalization*/
#define IGNCLPS_CONF_CK200_OSC_TOLERANCE    5u      /* Allowable oscillator frequency tolerance in percent = 5% */
#define IGNCLPS_CONF_CK200_OSC_CALATTEMPTS  7u      /* Number of oscillator calibration attempts before error entry in DSM */

/* ################# */
/* ### Constants ### */
/* ################# */

/* IC identfications */
#define IGNCLPS_CONST_IC_CK200              0xA5
#define IGNCLPS_CONST_IC_CK240              0xA6
#define IGNCLPS_CONST_IC_CK260              0xA9
#define IGNCLPS_CONST_IC_CJ721              0x72
#define IGNCLPS_CONST_IC_L9779              0x97
#define IGNCLPS_CONST_IC_NONE               0

/* number of HW channels for the ICs */
#define IGNCLPS_CONST_HWCH_CK200            6u
#define IGNCLPS_CONST_HWCH_CK240            4u      /* same for CK260 */
#define IGNCLPS_CONST_HWCH_CK260            6u

/* length of spi communication in words */
#define IGNCLPS_CONST_CHLEN_CK200           2u      /* 2 words = 32 bit */
#define IGNCLPS_CONST_CHLEN_CK240           1u      /* 1 word = 16 bit */
#define IGNCLPS_CONST_CHLEN_CK260           2u      /* 2 words = 32 bit */

/*number of sequences/read commands in the sequence definition */
#define IGNCLPS_CONST_SEQCNT_CK240        2u
#define IGNCLPS_CONST_SEQCNT_CK260        2u
#define IGNCLPS_CONST_SEQCNT_CK200        4u
#define IGNCLPS_CONST_SEQCNT_CK200C       5u

/* available CK240 read commands */
#define IGNCLPS_CONST_READ_IDENT_16         0x4100
#define IGNCLPS_CONST_READ_DIAG_16          0x4D00

/* available CK200 read commands */
#define IGNCLPS_CONST_READ_IDENT_32         0x4700
#define IGNCLPS_CONST_READ_DIAG_32          0x4D00
#define IGNCLPS_CONST_READ_INIT_32          0x4B00
#define IGNCLPS_CONST_READ_CLOCK_32         0x7700
#define IGNCLPS_CONST_WRITE_INIT_32         0x4A01
#define IGNCLPS_CONST_WRITE_CLOCK_32        0x7600
#define IGNCLPS_CONST_DUMMY_32              0x0000

/* defined CK200 read sequences (32 bit SPI transmission = 1x 16bit + 16bit dummy = 32 bit) */
#define IGNCLPS_CONST_CK200_RDID_SEQDEF     {IGNCLPS_CONST_READ_IDENT_32,IGNCLPS_CONST_DUMMY_32}
#define IGNCLPS_CONST_CK200_RDDIAG_SEQDEF  {IGNCLPS_CONST_READ_DIAG_32,IGNCLPS_CONST_DUMMY_32}

/* defined CK200 read sequences (32 bit SPI transmission = 1x 16bit + 16bit dummy = 32 bit) */
#define IGNCLPS_CONST_CK240_RDID_SEQDEF     {IGNCLPS_CONST_READ_IDENT_16}
#define IGNCLPS_CONST_CK240_RDDIAG_SEQDEF   {IGNCLPS_CONST_READ_DIAG_16}

/* defined CK200 write sequences (32 bit SPI transmission = 1x 16bit + 16bit dummy = 32 bit) */
#define IGNCLPS_CONST_CK200_RDINI_SEQDEF   {IGNCLPS_CONST_READ_INIT_32,IGNCLPS_CONST_DUMMY_32}
#define IGNCLPS_CONST_CK200_WRINI_SEQDEF   {IGNCLPS_CONST_WRITE_INIT_32,IGNCLPS_CONST_DUMMY_32}
#define IGNCLPS_CONST_CK200_WRCLK_SEQDEF   {IGNCLPS_CONST_WRITE_CLOCK_32,IGNCLPS_CONST_DUMMY_32}

/* calculation formulas for CK200 oscillator calibration */
#define IGNCLPS_CALC_CK200_FREQ_NORMVAL     ((IGNCLPS_CONF_CK200_OSC_FREQ/IGNCLPS_CONF_SPI_BAUD_RATE)*(IGNCLPS_CONF_SPI_TICKS))
#define IGNCLPS_CALC_CK200_FREQ_MINVAL      ((IGNCLPS_CALC_CK200_FREQ_NORMVAL *(100 - IGNCLPS_CONF_CK200_OSC_TOLERANCE)) / 100)
#define IGNCLPS_CALC_CK200_FREQ_MAXVAL      ((IGNCLPS_CALC_CK200_FREQ_NORMVAL *(100 + IGNCLPS_CONF_CK200_OSC_TOLERANCE)) / 100)

/* register masks */
#define IGNCLPS_MSK_CK200_HW_RESET          0x10000         /* register mask for check of ck200 hw reset */
#define IGNCLPS_MSK_CK200_INIT_DATA         0xFFFF          /* register mask for verify of received initialization data */
#define IGNCLPS_MSK_SPI_VERIF               0x2A            /* register mask for check of verification byte */
#define IGNCLPS_MSK_SPI_SHIFT16             0x10            /* register mask for 16 bit shift */
#define IGNCLPS_MSK_SPI_32_16UP             0xFFFF0000      /* register mask for upper 16 bit */

/* register lengths */
#define IGNCLPS_LEN_CK200_DATALOW           16u             /* Lower CK240 data length */
#define IGNCLPS_LEN_CK200_DATAUP            8u              /* Upper CK240 data length */
#define IGNCLPS_LEN_CK200_OCT               8u              /* CK200 oct register position */
#define IGNCLPS_LEN_CK200_DIAG_HWCH         4u              /* CK200 diagnosis register length per HwCh */
#define IGNCLPS_LEN_CK200_IMODE             1u              /* CK200 imode register length */
#define IGNCLPS_LEN_CK200_LSSWITCH          1u              /* CK200 lsswitch register length */
#define IGNCLPS_LEN_CK200_ITH               6u              /* CK200 ith register length */
#define IGNCLPS_LEN_CK200_TCOMP             8u              /* CK200 tcomp register length */
#define IGNCLPS_LEN_CK200_OSCCAL            6u              /* CK200 osccal register length */
#define IGNCLPS_LEN_CK200_COIL              2u              /* IC line diagnosis length per HwCh */

#define IGNCLPS_LEN_CK240_DATA              8u              /* CK240 data length */
#define IGNCLPS_LEN_CK240_DIAG_HWCH         2u              /* CK240 diagnosis length per HwCh */
#define IGNCLPS_LEN_CK_IDENT                8u              /* IC ident length */
#define IGNCLPS_LEN_CK_LINE_HWCH            2u              /* IC line diagnosis length per HwCh */
#define IGNCLPS_LEN_CK_VERIF                6u              /* verification byte length*/

/* register positions */
#define IGNCLPS_POS_CK200_DATA              0u              /* CK200 data position */
#define IGNCLPS_POS_CK200_ID                8u              /* CK200 id register position */
#define IGNCLPS_POS_CK200_OCT               0u              /* CK200 oct register position */
#define IGNCLPS_POS_CK200_IMODE             14u             /* CK200 imode register position */
#define IGNCLPS_POS_CK200_LSSWITCH          15u             /* CK200 lsswitch register position */
#define IGNCLPS_POS_CK200_ITH               8u              /* CK200 ith register position */
#define IGNCLPS_POS_CK200_TCOMP             0u              /* CK200 tcomp register position */
#define IGNCLPS_POS_CK200_OSCCAL            0u              /* CK200 osccal register position */
#define IGNCLPS_POS_CK200_COIL_OFFSET       2u              /* CK200 coil diag offset position in diag register */
#define IGNCLPS_POS_CK240_DATA              0u              /* CK240 data position */
#define IGNCLPS_POS_CK240_ID                0u              /* CK240 id register position */
#define IGNCLPS_POS_CK_VERIF                8u              /* verification byte position */

/* sequence index declaration */
#define IGNCLPS_SEQIDX_RDID                 0u
#define IGNCLPS_SEQIDX_RDDIAG               1u
#define IGNCLPS_SEQIDX_RDINIT               2u
#define IGNCLPS_SEQIDX_WRINIT               3u
#define IGNCLPS_SEQIDX_WRCLK                4u

/* status flag definition */
#define IGNCLPS_ICINIT_REQINIT              1u
#define IGNCLPS_ICINIT_OK                   2u
#define IGNCLPS_ICINIT_TXERROR              4u
#define IGNCLPS_ICINIT_ERROR                8u

#define IGNCLPS_OSCCAL_REQCAL               1u
#define IGNCLPS_OSCCAL_OK                   2u
#define IGNCLPS_OSCCAL_TXERROR              4u
#define IGNCLPS_OSCCAL_ERROR                8u

#define IGNCLPS_COILDIAG_UNEXPERROR         0u
#define IGNCLPS_COILDIAG_LOWCURR            1u
#define IGNCLPS_COILDIAG_HIGHCURR           2u
#define IGNCLPS_COILDIAG_OK                 3u
#define IGNCLPS_COILDIAG_NOEXEC             4u

#define IGNCLPS_LINEDIAG_SCTOGND            0u
#define IGNCLPS_LINEDIAG_OPENLOAD           1u
#define IGNCLPS_LINEDIAG_SCTOUBATT          2u
#define IGNCLPS_LINEDIAG_OK                 3u
#define IGNCLPS_LINEDIAG_COMERROR           4u

/* ########################### */
/* ### IgnCh configuration ### */
/* ########################### */

/* configuration of ignition outputs per cylinder */
#ifdef SY_ZNDAUS
    #if (SY_ZNDAUS == 1)
        #define IGNCLPS_CONF_IGN_CNT        NUMCYLMAX_SY
        #define IGNCLPS_CONF_IGN_CNT_USED   Epm_numCyl
    #elif (SY_ZNDAUS == 2)
        #define IGNCLPS_CONF_IGN_CNT        (NUMCYLMAX_SY/2)
        #define IGNCLPS_CONF_IGN_CNT_USED   (Epm_numCyl/2)
    #elif (SY_ZNDAUS == 3)
        #define IGNCLPS_CONF_IGN_CNT        (NUMCYLMAX_SY*2)
        #define IGNCLPS_CONF_IGN_CNT_USED   (Epm_numCyl*2)
    #else
        #error +++ Invalid configuration - SY_ZNDAUS - wrong value!
    #endif
#else
    #error +++ Invalid configuration - SY_ZNDAUS - not defined!
#endif

/* ######################## */
/* ### IC configuration ### */
/* ######################## */

/* configuration for CK200 */
#ifdef SY_CK200
    #if (SY_CK200 > 0 && SY_CK200 < 4)
        #define IGNCLPS_CONF_IC_CNT     SY_CK200
        #define IGNCLPS_CONF_IC_TYPE    IGNCLPS_CONST_IC_CK200
        #define IGNCLPS_CONF_CK_MODE
        #define IGNCLPS_CONF_ENAINIT

        #if (SY_IGIFLAG == 1)
            #define IGNCLPS_CONF_ENACOIL

            #if (SY_FFZ > 0)
                #if (MSI_SC > 0)
                    #define IGNCLPS_CONF_ENACOIL_MSI
                #else
                    #define IGNCLPS_CONF_ENACOIL_FFZ
                #endif
            #endif
        #endif

        #if (IGNCLPS_CONF_IGN_CNT > (IGNCLPS_CONF_IC_CNT*IGNCLPS_CONST_HWCH_CK200))
            #error +++ Invalid configuration - CK200 - max. ignition channels exceeded - check SY_ZNDAUS, NUMCYLMAX_SY or SY_CK200!
        #endif
    #endif
#endif

/* configuration for CK240 */
#ifdef SY_CK240
    #if (SY_CK240 > 0 && SY_CK240 < 4)
        #define IGNCLPS_CONF_IC_CNT     SY_CK240
        #define IGNCLPS_CONF_IC_TYPE    IGNCLPS_CONST_IC_CK240
        #define IGNCLPS_CONF_CK_MODE

        #if (IGNCLPS_CONF_IGN_CNT > (IGNCLPS_CONF_IC_CNT*IGNCLPS_CONST_HWCH_CK240))
            #error +++ Invalid configuration - CK240 - max. ignition channels exceeded - check SY_ZNDAUS, NUMCYLMAX_SY or SY_CK240!
        #endif
    #endif
#endif

/* configuration for CK260 */
#ifdef SY_CK260
    #if (SY_CK260 > 0 && SY_CK260 < 4)
        #define IGNCLPS_CONF_IC_CNT     SY_CK260
        #define IGNCLPS_CONF_IC_TYPE    IGNCLPS_CONST_IC_CK260
        #define IGNCLPS_CONF_CK_MODE

        #if (IGNCLPS_CONF_IGN_CNT > (IGNCLPS_CONF_IC_CNT*IGNCLPS_CONST_HWCH_CK260))
            #error +++ Invalid configuration - CK260 - max. ignition channels exceeded - check SY_ZNDAUS, NUMCYLMAX_SY or SY_CK260!
        #endif
    #endif
#endif

/* configuration for CJ721 */
#ifdef CJ721_SC
    #if (CJ721_SC == 1)
        #define IGNCLPS_CONF_IC_CNT     CJ721_SC
        #define IGNCLPS_CONF_IC_TYPE    IGNCLPS_CONST_IC_CJ721
        #define IGNCLPS_CONF_IOEXT_MODE

        #if (IGNCLPS_CONF_IGN_CNT > 4)
            #error +++ Invalid configuration - CJ721 - max. 4 channels are supported - check SY_ZNDAUS or NUMCYLMAX_SY!
        #endif
    #endif
#endif

/* configuration for L9779 */
#ifdef L9779_SC
    #if (L9779_SC == 1)
        #define IGNCLPS_CONF_IC_CNT     L9779_SC
        #define IGNCLPS_CONF_IC_TYPE    IGNCLPS_CONST_IC_L9779
        #define IGNCLPS_CONF_IOEXT_MODE

        #if (IGNCLPS_CONF_IGN_CNT > 4)
            #error +++ Invalid configuration - L9779 - max. 4 channels are supported - check SY_ZNDAUS or NUMCYLMAX_SY!
        #endif
    #endif
#endif

/* Check the IC configuration:
 * currently the only one IC type at the same time is supported:
 *  - one CJ721
 *  OR
 *  - one L9779
 *  OR
 *  - max. three CK200
 *  OR
 *  - max. three CK240
 *  OR
 *  - max. three CK260 */

#ifndef IGNCLPS_CONF_IC_CNT
    #error +++ Invalid configuration - SY_CK2xx, CJ721_SC or L9779_SC - wrong value or not defined!
#endif

/* ########################### */
/* ### Bench Configuration ### */
/* ########################### */

#ifndef IGNCLPS_BENCHERR_SC
    #define IGNCLPS_CONF_ENABENCHERR 0
#else
    #define IGNCLPS_CONF_ENABENCHERR IGNCLPS_BENCHERR_SC
#endif

/* ######################### */
/* ### SPI Configuration ### */
/* ######################### */

#if (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200)

    #define IGNCLPS_CONF_MAXHWCH            IGNCLPS_CONST_HWCH_CK200
    #define IGNCLPS_CONF_CHLEN              IGNCLPS_CONST_CHLEN_CK200

    #ifdef IGNCLPS_CONF_ENACOIL
        #define IGNCLPS_CONF_SEQCNT   		IGNCLPS_CONST_SEQCNT_CK200C
    #else
        #define IGNCLPS_CONF_SEQCNT   		IGNCLPS_CONST_SEQCNT_CK200
    #endif
#elif (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK240)
    #define IGNCLPS_CONF_SEQCNT           IGNCLPS_CONST_SEQCNT_CK240
    #define IGNCLPS_CONF_MAXHWCH            IGNCLPS_CONST_HWCH_CK240
    #define IGNCLPS_CONF_CHLEN              IGNCLPS_CONST_CHLEN_CK240
#elif (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK260)
    #define IGNCLPS_CONF_SEQCNT             IGNCLPS_CONST_SEQCNT_CK260
    #define IGNCLPS_CONF_MAXHWCH            IGNCLPS_CONST_HWCH_CK260
    #define IGNCLPS_CONF_CHLEN              IGNCLPS_CONST_CHLEN_CK260
#else
#endif

#if (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK200)
    #ifdef IGNCLPS_CONF_ENACOIL
        #define IGNCLPS_CONF_IC_SEQDEF  	{IGNCLPS_CONST_CK200_RDID_SEQDEF,IGNCLPS_CONST_CK200_RDDIAG_SEQDEF,\
                                        	IGNCLPS_CONST_CK200_RDINI_SEQDEF,IGNCLPS_CONST_CK200_WRINI_SEQDEF,\
                                        	IGNCLPS_CONST_CK200_WRCLK_SEQDEF}
    #else
        #define IGNCLPS_CONF_IC_SEQDEF  	{IGNCLPS_CONST_CK200_RDID_SEQDEF,IGNCLPS_CONST_CK200_RDDIAG_SEQDEF,\
                                        	IGNCLPS_CONST_CK200_RDINI_SEQDEF,IGNCLPS_CONST_CK200_WRINI_SEQDEF}
    #endif
#elif (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK240)
    #define IGNCLPS_CONF_IC_SEQDEF          {IGNCLPS_CONST_CK240_RDID_SEQDEF,IGNCLPS_CONST_CK240_RDDIAG_SEQDEF}
#elif (IGNCLPS_CONF_IC_TYPE == IGNCLPS_CONST_IC_CK260)
    #define IGNCLPS_CONF_IC_SEQDEF          {IGNCLPS_CONST_CK200_RDID_SEQDEF,IGNCLPS_CONST_CK200_RDDIAG_SEQDEF}
#else
#endif

/* ######################## */
/* ### type definitions ### */
/* ######################## */

/* type definition for SPI job and channel data */
typedef struct
{
    Spi_SequenceType                SeqID;
    Spi_JobType                     JobID;                  /* job id configured by SPI driver */
    Spi_ChannelType                 ChID;                   /* channel id configured by SPI driver */
    Spi_DataType                  * TXBuf;                  /* pointer to TX buffer of job/channel */
    Spi_DataType                  * RXBuf;                  /* pointer to RX buffer of job/channel */
} IgnClPs_DataSPI_t;

typedef struct
{
    uint32                          Buf;
    rba_IoSigDio_idSignal_tu16      SigID;
} IgnClPs_DataIoExt_t;

/* type definition for IC data */
typedef struct
{
    IgnClPs_DataSPI_t               *SPI;                   /* pointer to the first SPI sequence data element */
    IgnClPs_DataIoExt_t             *IoExt;                 /* pointer to the first external device data element */
    uint8                           ICtype;                 /* type of configured IC */
    uint8                           Osc_Val;                /* current oscillator value readout from IC */
    uint8                           Clk_Val;                /* current clock value for oscillator calibration*/
} IgnClPs_DataIC_t;

/* ############################# */
/* ### variable declarations ### */
/* ############################# */

#ifdef IGNCLPS_CONF_CK_MODE
extern Spi_DataType IgnClPs_DataSPI_RXBuf[IGNCLPS_CONF_IC_CNT][IGNCLPS_CONF_SEQCNT][IGNCLPS_CONF_CHLEN];
extern Spi_DataType IgnClPs_DataSPI_TXBuf[IGNCLPS_CONF_IC_CNT][IGNCLPS_CONF_SEQCNT][IGNCLPS_CONF_CHLEN];
extern IgnClPs_DataSPI_t IgnClPs_DataSPI[IGNCLPS_CONF_IC_CNT][IGNCLPS_CONF_SEQCNT];
#endif
extern IgnClPs_DataIC_t IgnClPs_DataIC[IGNCLPS_CONF_IC_CNT];

/* ############################# */
/* ### function declarations ### */
/* ############################# */

#ifdef IGNCLPS_CONF_CK_MODE
    Std_ReturnType IgnClPsDD_InitTx(void);
    Std_ReturnType IgnClPsDD_ChkICId(uint8 IC);
    Std_ReturnType IgnClPsDD_ChkIdDiaSeq (uint8 IC);
    void IgnClPsDD_GetRdId(uint8 IC);
    void IgnClPsDD_GetRdDiag(uint8 IC);
    void IgnClPsDD_StrtSeqTx(uint8 IC, uint8 SeqIdx);
    Std_ReturnType IgnClPsDD_GetSeqRes(uint8 IC, uint8 SeqIdx);
    uint32 IgnClPsDD_GetSeqData(uint8 IC, uint8 SeqIdx);

    #ifdef IGNCLPS_CONF_ENACOIL
        uint8 IgnClPs_ChkCoilDiag(uint8 Ign);
        Std_ReturnType IgnClPsDD_ChkOscCal(uint8 IC);
        void IgnClPsDD_StrtOscCal(uint8 IC);
    #endif

    #ifdef IGNCLPS_CONF_ENAINIT
        Std_ReturnType IgnClPsDD_ChkICInit(uint8 IC);
        Std_ReturnType IgnClPsDD_ChkInitSeq(uint8 IC);
        void IgnClPsDD_StrtICInit(uint8 IC);
        void IgnClPsDD_GetICInit(uint8 IC);
    #endif
#endif

uint8 IgnClPsDD_ChkLineDiag(uint8 Ign);
uint8 IgnClPsDD_GetICtype(uint8 IC);
uint8 IgnClPsDD_GetIgnIC(uint8 Ign);

#endif
