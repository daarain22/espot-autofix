/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanTrcv$
* $Class_____:C$
* $Name______:CanTrcv$
* $Variant___:AR40.18.0.3$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/*
 ***************************************************************************************************
 * \moduledescription
 *                      Public source file for CANTRCV
 *
 * \scope               API
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "CanTrcv_Prv.h"
#ifdef CANTRCV_CFG_CONFIGURED

#include "CanTrcv_Cfg_SchM.h"
#include "CanIf.h"
#include "CanIf_Cbk.h"
#include "rba_Trcv.h"

#if (CANTRCV_CFG_DET_ENABLE == STD_ON)
# include "Det.h"
#endif
#if (CANTRCV_CFG_DEM_ENABLE == STD_ON)
# include "Dem.h"
#endif
#if CANTRCV_CFG_CY327_USED == STD_ON
# include "rba_IoExtCy327.h"
#endif
#if CANTRCV_CFG_CS9XX_USED == STD_ON
# include "RBWAU_ClientInterface.h"
#endif

/**
***************************************************************************************************
*
*
*               Version Check
*
*
****************************************************************************************************
*/
#if(CANTRCV_PRV_EXPECTED_GEN_MAJOR_VERSION != CANTRCV_PRV_GEN_MAJOR_VERSION)
# error "Generator version does not fit to software version"
#endif
#if(CANTRCV_PRV_EXPECTED_GEN_MINOR_VERSION != CANTRCV_PRV_GEN_MINOR_VERSION)
# error "Generator version does not fit to software version"
#endif
#ifdef RBA_TRCV_CFG_CONFIGURED
# if(RBA_TRCV_PRV_SUITABLE_CANTRCV_MAJOR_VERSION != CANTRCV_PRV_GEN_MAJOR_VERSION)
#  error "rba_Trcv version does not fit to software version"
# endif
# if(RBA_TRCV_PRV_SUITABLE_CANTRCV_MINOR_VERSION != CANTRCV_PRV_GEN_MINOR_VERSION)
#  error "rba_Trcv version does not fit to software version"
# endif
#endif
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION < 3))
# error "CANIF AUTOSAR major version undefined or mismatched."
#endif
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION > 4))
# error "CANIF AUTOSAR major version undefined or mismatched."
#endif
#if (CANTRCV_CFG_DET_ENABLE == STD_ON)
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION < 3))
#  error "DET AUTOSAR major version undefined or mismatched."
# endif
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION > 4))
#  error "DET AUTOSAR major version undefined or mismatched."
# endif
#endif
#if (CANTRCV_CFG_DEM_ENABLE == STD_ON)
# if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION < 3))
#  error "DEM AUTOSAR major version undefined or mismatched."
# endif
# if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION > 4))
#  error "DEM AUTOSAR major version undefined or mismatched."
# endif
#endif

/**
 ***************************************************************************************************
*
*
*               DEFINES
*
*
****************************************************************************************************
*/
#if (CANTRCV_CFG_DET_ENABLE == STD_ON)

# ifndef CANTRCV_DET_REPORTERROR
#  define CANTRCV_DET_REPORTERROR ((void)Det_ReportError)
# endif

# define CANTRCV_CHECKDET_RETURN(Idx, FuncId, ErrId) \
           do{(void)Det_ReportError(CANTRCV_MODULE_ID,Idx,FuncId, ErrId); return E_NOT_OK;}while(0)
# define CANTRCV_CHECKDET_NORETURN(Idx, FuncId, ErrId) \
           do{(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, ErrId); }while(0)
# define CANTRCV_CHECKDETINIT_RETURN(state, Idx, FuncId)   do{if((state) == CANTRCV_FALSE_B) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, CANTRCV_E_UNINIT); return E_NOT_OK;}}while(0)
# define CANTRCV_CHECKDETINIT_NORETURN(state, Idx, FuncId)  do{if((state) == CANTRCV_FALSE_B) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, CANTRCV_E_UNINIT);}}while(0)
# define CANTRCV_CHECKDETTRCVIDX_RETURN(Idx,FuncId)  do{if((Idx) >= CANTRCV_CFG_NUMBER_OF_CANTRCV) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, CANTRCV_E_INVALID_TRANSCEIVER);return E_NOT_OK;}}while(0)
# define CANTRCV_CHECKDETNULLPTR_RETURN(Idx, Ptr, FuncId)  do{if((Ptr) == NULL_PTR) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId,   CANTRCV_E_PARAM_POINTER);return E_NOT_OK;}}while(0)
# define CANTRCV_CHECKDET_TRCVSTATE_RETURN(Idx, CurrentMode, AllowedMode1, AllowedMode2, FuncId, ErrId) do \
           {if(((CurrentMode) != (AllowedMode1)) || ((CurrentMode) != (AllowedMode2))) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, ErrId);}}while(0)
# define CANTRCV_CHECKDETTRUE_RETURN(Cond, Idx, FuncId, ErrId)  do{if((Cond) == CANTRCV_FALSE_B) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, ErrId); return E_NOT_OK;}}while(0)
# define CANTRCV_CHECKDETTRUE_RETURN_NOVAL(Cond, Idx, FuncId, ErrId)  do{if((Cond) == CANTRCV_FALSE_B) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, ErrId); return;}}while(0)
# define CANTRCV_CHECKDETTRUE_NORETURN(Cond, Idx, FuncId, ErrId)  do{if((Cond) == CANTRCV_FALSE_B) \
           {(void)Det_ReportError(CANTRCV_MODULE_ID, Idx, FuncId, ErrId);}}while(0)

#else
# define CANTRCV_CHECKDET_RETURN(Idx,FuncId,ErrId)              do{}while(0)
# define CANTRCV_CHECKDET_NORETURN(Idx,FuncId,ErrId)            do{}while(0)
# define CANTRCV_CHECKDETINIT_RETURN(state,Idx,FuncId)          do{}while(0)
# define CANTRCV_CHECKDETINIT_NORETURN(state,Idx,FuncId)        do{}while(0)
# define CANTRCV_CHECKDETTRCVIDX_RETURN(Idx,FuncId)             do{}while(0)
# define CANTRCV_CHECKDETTRCVIDX_NORETURN(Idx,FuncId)           do{}while(0)
# define CANTRCV_CHECKDETNULLPTR_RETURN(Idx,Ptr,FuncId)         do{}while(0)
# define CANTRCV_CHECKDETNULLPTR_NORETURN(Idx,Ptr,FuncId)       do{}while(0)
# define CANTRCV_CHECKDET_TRCVSTATE_RETURN(Idx,CurrentMode,AllowedMode1,AllowedMode2,FuncId,ErrId) do {}while(0)
# define CANTRCV_CHECKDETTRUE_RETURN(Cond, Idx, FuncId, ErrId)         do{}while(0)
# define CANTRCV_CHECKDETTRUE_RETURN_NOVAL(Cond, Idx, FuncId, ErrId)   do{}while(0)
# define CANTRCV_CHECKDETTRUE_NORETURN(Cond, Idx, FuncId, ErrId)       do{}while(0)
#endif


#if (CANTRCV_VARIANT == CANTRCV_VARIANT_PRECOMPILE)
# define CANTRCV_TRCVTYPE           CanTrcv_TrcvType
# define CANTRCV_CDDIDMAPPING_AU8   CanTrcv_CddIdMapping_au8
# define CANTRCV_FCTP_ST            CanTrcv_FctP_st
# if CANTRCV_CFG_SPI_USED == STD_ON
#  define CANTRCV_CFG_SPIPOS_AU8     CanTrcv_Cfg_SpiPos_au8
#  define CANTRCV_SPIARRAY_AST       CanTrcv_SpiArray_ast
#  define CANTRCV_CFGSPICHANNEL_AO   CanTrcv_CfgSpiChannel_ao
#  define CANTRCV_PNTRCV_ST          CanTrcv_PnTrcv_st
# endif
#else

P2CONST(CanTrcv_FctP_tst, AUTOMATIC, CANTRCV_CFG)   CanTrcv_FctP_pst ;
# if CANTRCV_CFG_SPI_USED == STD_ON
P2CONST(CanTrcv_Spi_tst, AUTOMATIC, CANTRCV_CFG)    CanTrcv_SpiArray_past ;
# endif
# define CANTRCV_TRCVTYPE           CanTrcv_ConfigData_st[0].CanTrcv_TrcvType
# define CANTRCV_CDDIDMAPPING_AU8   CanTrcv_ConfigData_st[0].CanTrcv_CddIdMapping_au8
# define CANTRCV_FCTP_ST            CanTrcv_FctP_pst
# define CANTRCV_CFG_SPIPOS_AU8     CanTrcv_ConfigData_st[0].CanTrcv_Cfg_SpiPos_au8
# define CANTRCV_SPIARRAY_AST       CanTrcv_SpiArray_past
# define CANTRCV_CFGSPICHANNEL_AO   CanTrcv_ConfigData_st[0].CanTrcv_CfgSpiChannel_ao
# define CANTRCV_PNTRCV_ST          CanTrcv_ConfigData_st[0].CanTrcv_PnTrcv_st
#endif



/**
 ***************************************************************************************************
*
*
*               Global variables
*
*
****************************************************************************************************
*/
#if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
/* WakeupModeState is specific for CAN so value is stored in CanTrcv and not in rba_Trcv*/
boolean CanTrcv_WakeupModeState_ab[CANTRCV_CFG_NUMBER_OF_CANTRCV];
#endif
#if (CANTRCV_CFG_DET_ENABLE == STD_ON)
/* MR12 RULE 10.3 VIOLATION: type boolean assigned to FALSE. This should always be ok */
VAR(boolean,CANTRCV_VAR) CanTrcv_Prv_InitState_b = FALSE;    /* 0:=FALSE not init, TRUE: init */
#endif

#if ( CANTRCV_CFG_SPI_TJA1145_USED == STD_ON )
/* Bitmask to store activities and states and requests. Specific for CAN so value are stored in CanTrcv and not in rba_Trcv*/
VAR(uint16, CANTRCV_VAR)  CanTrcv_Prv_TJA1145_SpiState[CANTRCV_CFG_TJA1145_MAX];
#define CANTRCV_TJA1145_SPI_STATE_INIT_MASK             0x0001u   // Bit-Mask in CanTrcv_Prv_TJA1145_SpiState
#define CANTRCV_TJA1145_SPI_STATE_INITDATA_MASK         0x0002u   // Bit-Maks in CanTrcv_Prv_TJA1145_SpiState shown possibly init data
#define CANTRCV_TJA1145_SPI_STATE_CLEAR_WUP_MASK        0x0004u   // Bit-Mask in CanTrcv_Prv_TJA1145_SpiState to clear wakeup reasons
#define CANTRCV_TJA1145_SPI_STATE_CLEAR_TIMEOUT_MASK    0x0008u   // Bit-Mask in CanTrcv_Prv_TJA1145_SpiState to clear timeout flag
#define CANTRCV_TJA1145_SPI_STATE_CLEAR_PNACTIVATE_MASK 0x0010u  // Bit-Mask in CanTrcv_Prv_TJA1145_SpiState to clear ActivationState
#define CANTRCV_TJA1145_SPI_STATE_SET_PNACTIVATE_MASK   0x0020u  // Bit-Mask in CanTrcv_Prv_TJA1145_SpiState to set  ActivationState
#define CANTRCV_TJA1145_SPI_STATE_MODE_INDICATION_MASK  0x0040u  // Bit-Mask in CanTrcv_Prv_TJA1145_SpiState to set  CanTrcvSetOpMode called
#define CANTRCV_TJA1145_SPI_STATE_CLEAR_TRCV_WUF_FLAG_INDICATION_MASK  0x0080u // Bit-Mask in CanTrcv_Prv_TJA1145_SpiState to set  CanIf_ClearTrcvWufFlagIndication called
#define CANTRCV_TJA1145_SPI_STATE_SETOPMODE             0x0100u  // function SetOpMode was called

VAR(CanTrcv_TrcvModeType, CANTRCV_VAR)   CanTrcv_Prv_TJA1145_State[CANTRCV_CFG_TJA1145_MAX];
VAR(CanTrcv_TrcvModeType, CANTRCV_VAR)   CanTrcv_Prv_TJA1145_ReqState[CANTRCV_CFG_TJA1145_MAX];
// Buffer for SPI to receive init data from trcv. Possibility to check initialization
VAR(Spi_DataType, CANTRCV_VAR)           CanTrcv_Prv_TJA1145_SpiInitRxBuf_ao[CANTRCV_CFG_TJA1145_MAX][CANTRCV_CFG_TJA1145_SPI_INIT_MAX];
// Buffer for SPI to receive data from trcv
VAR(Spi_DataType, CANTRCV_VAR)           CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[CANTRCV_CFG_TJA1145_MAX][CANTRCV_CFG_TJA1145_SPI_CTRL_MAX];
// Buffer for SPI to transmit changed data to trcv
VAR(Spi_DataType, CANTRCV_VAR)           CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[CANTRCV_CFG_TJA1145_MAX][CANTRCV_CFG_TJA1145_SPI_CTRL_MAX];
VAR(uint8, CANTRCV_VAR)                  CanTrcv_Prv_TJA1145_Wakeup_au8[CANTRCV_CFG_TJA1145_MAX];   /* 0=no wakeup; 1=wakeup detected */
#endif

/**
****************************************************************************************************
*
*
*              AUTOSAR CAN TRANSCEIVER DRIVER SPECIFIC FUNCTIONS
*              Function declarations
*
*
****************************************************************************************************
*/
/**
 ***************************************************************************************************
 * \moduledescription
 * Init Function for Can Transceiver function. One function for all transceivers.
 *
 * \param   -
 * \arg     -
 * \return  void
 * \see
 * \note    Initialization of global variables
 ***************************************************************************************************
 */
FUNC (void, CANTRCV_CODE) CanTrcv_Init( void)
{
    uint8_least TrcvIdx_qu8;
#if (CANTRCV_CFG_DET_ENABLE == STD_ON)
    /* MR12 RULE 10.3 VIOLATION: type boolean assigned to TRUE. This should always be ok */
    CanTrcv_Prv_InitState_b = TRUE;    /* 0=FALSE: not init, TRUE: init */
#endif


#if (CANTRCV_VARIANT != CANTRCV_VARIANT_PRECOMPILE)
    CanTrcv_FctP_pst        = CanTrcv_ConfigData_st[0].CanTrcv_FctP_st;
# if CANTRCV_CFG_SPI_USED == STD_ON
    CanTrcv_SpiArray_past   = CanTrcv_ConfigData_st[0].CanTrcv_SpiArray_ast;
# endif
#endif

    for(TrcvIdx_qu8 = 0; TrcvIdx_qu8 < CANTRCV_CFG_NUMBER_OF_CANTRCV; TrcvIdx_qu8++ )
    {
        if(CANTRCV_FCTP_ST[TrcvIdx_qu8].Init != NULL_PTR)
        {
            CANTRCV_FCTP_ST[TrcvIdx_qu8].Init((uint8)TrcvIdx_qu8 );
        }
#if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
        /* MR12 RULE 10.3 VIOLATION: type boolean assigned to FALSE. This should always be ok */
        CanTrcv_WakeupModeState_ab[TrcvIdx_qu8] = FALSE;
#endif
    }
}

/**
 ***************************************************************************************************
 * \moduledescription
 * Init Function for Can Transceiver.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return  void
 * \see
 * \note    Initialization of global variables and bring trcv to configured init mode
 ***************************************************************************************************
 */
#if CANTRCV_CFG_DIO_DEFAULT == STD_ON
FUNC (void, CANTRCV_CODE) CanTrcv_Init_rba( uint8 Transceiver)
{
    CANTRCV_CHECKDETTRUE_RETURN_NOVAL((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_DEFAULT),
            Transceiver, CANTRCV_SID_INIT, CANTRCV_E_INVALID_TRANSCEIVER);
    rba_Trcv_Init(Transceiver + CANTRCV_INDEX_OFFSET);
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Init Function for Can Transceiver function.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return  void
 * \see
 * \note    Initialization of global variables. Configurable initmode is not used as it is implemented
 *          in rba_IoExtCy327 component.
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CY327_USED == STD_ON
FUNC (void, CANTRCV_CODE) CanTrcv_Init_CY327( uint8 Transceiver)
{
    CANTRCV_CHECKDETTRUE_RETURN_NOVAL((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CY327),
            Transceiver, CANTRCV_SID_INIT, CANTRCV_E_INVALID_TRANSCEIVER);
    rba_IoExtCy327_CanTrcvInit();
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Init Function for Can Transceiver function. One function for all transceivers
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return  void
 * \see
 * \note    Initialization of global variables
 ***************************************************************************************************
 */
#if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
FUNC (void, CANTRCV_CODE) CanTrcv_Init_TJA1145( uint8 Transceiver)
{
    uint8  TrcvNo_u8;
    uint16 SpiPos_u16;
    uint16 start_u16;
    uint16 size_u16;
    uint16 n;
    Spi_SequenceType sequence;
    const Spi_DataType     *src_o;

    CANTRCV_CHECKDETTRUE_RETURN_NOVAL((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
            Transceiver, CANTRCV_SID_INIT, CANTRCV_E_INVALID_TRANSCEIVER);

    SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
    TrcvNo_u8    = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] = CANTRCV_TJA1145_SPI_STATE_INIT_MASK + CANTRCV_TJA1145_SPI_STATE_INITDATA_MASK;
    start_u16   = CANTRCV_SPIARRAY_AST[SpiPos_u16].InitStartPos;
    size_u16    = CANTRCV_SPIARRAY_AST[SpiPos_u16].ControlStartPos - start_u16;
    sequence    = CANTRCV_SPIARRAY_AST[SpiPos_u16].Sequence;

    // Write Initdata
#if CANTRCV_SPI_EXTERNBUFFER == STD_ON
    if(E_OK != Spi_SetupEB(CANTRCV_SPIARRAY_AST[SpiPos_u16].Channel,           // Channel: get out of SPI config
                &CANTRCV_CFGSPICHANNEL_AO[start_u16],               // points to Trcv generated data in ROM for initdata
                &CanTrcv_Prv_TJA1145_SpiInitRxBuf_ao[TrcvNo_u8][0], // points to Trcv reserved array to read result of initdata. Not used in curr impl
                size_u16 ))
    {
        CANTRCV_CHECKDET_NORETURN(Transceiver , CANTRCV_SID_INIT, CANTRCV_E_SPI);
    }

#else
    if(E_OK != Spi_WriteIB(CANTRCV_SPIARRAY_AST[SpiPos_u16].Channel, &CANTRCV_CFGSPICHANNEL_AO[start_u16]))     // points to Trcv generated data in ROM for initdata
    {
        CANTRCV_CHECKDET_NORETURN(Transceiver , CANTRCV_SID_INIT, CANTRCV_E_SPI);
    }
#endif
    if ( CANTRCV_SPI_TRANSMIT(sequence ) != E_OK)
    {
        CANTRCV_CHECKDET_NORETURN(Transceiver , CANTRCV_SID_INIT, CANTRCV_E_PARAM_TRCV_WRONG_CONF);
    }

    // Prepare Control Table
    // Copy Rom-Table into Ram (values are modified and read out in main trcv-function)
    // Initmode is set by generated Register values. No extra setmode is required.
    start_u16   = CANTRCV_SPIARRAY_AST[SpiPos_u16].ControlStartPos;
    size_u16    = CANTRCV_SPIARRAY_AST[SpiPos_u16].ControlEndPos - start_u16;
    src_o       = &(CANTRCV_CFGSPICHANNEL_AO[start_u16]);
    for(n = 0; n < size_u16; n++)
    {
        CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][n] = src_o[n];
    }
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function sets the transceiver mode
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType        CanTrcv_TrcvModeType
 * \arg     OpMode                      Selects the state the transceiver will transit to
 * \return     E_OK:                    The state request was successful
 *             E_NOT_OK:                The state request could not be executed, because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode(uint8 Transceiver,
                                                            CanTrcv_TrcvModeType OpMode)
{
    Std_ReturnType RetVal_o = E_OK;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b != FALSE), Transceiver, CANTRCV_SID_SETOPMODE);
    CANTRCV_CHECKDETTRCVIDX_RETURN(Transceiver, CANTRCV_SID_SETOPMODE);
    CANTRCV_CHECKDETTRUE_RETURN((OpMode <= CANTRCV_TRCVMODE_STANDBY),
                                  Transceiver, CANTRCV_SID_SETOPMODE, CANTRCV_E_PARAM_TRCV_OPMODE);

    if(CANTRCV_FCTP_ST[Transceiver].SetOpMode != NULL_PTR)
    {
        RetVal_o = CANTRCV_FCTP_ST[Transceiver].SetOpMode(Transceiver, OpMode );
    }

    return RetVal_o;
}

/**
 ***************************************************************************************************
 * \moduledescription
 * This function sets the transceiver mode
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType        CanTrcv_TrcvModeType
 * \arg     OpMode                      Selects the state the transceiver will transit to
 * \return     E_OK:                    The state request was successful
 *             E_NOT_OK:                The state request could not be executed, because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_DIO_DEFAULT == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_rba(uint8 Transceiver,
                                                            CanTrcv_TrcvModeType OpMode)
{
    Std_ReturnType RetVal_o = E_OK;
    rba_Trcv_TrcvModeType_ten Mode_u8;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_DEFAULT),
            Transceiver, CANTRCV_SID_SETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);
    switch (OpMode)
    {
        case CANTRCV_TRCVMODE_NORMAL:
            Mode_u8 = RBA_TRCV_TRCVMODE_NORMAL;
        break;
        case CANTRCV_TRCVMODE_SLEEP:
            Mode_u8 = RBA_TRCV_TRCVMODE_SLEEP;
        break;
        case CANTRCV_TRCVMODE_STANDBY:
            Mode_u8 = RBA_TRCV_TRCVMODE_STANDBY;
        break;
        default:
            /* Autosar meaning of CANTRCV_E_PARAM_TRCV_OPMODE is different. It is used here, even not 100per cent
               fitting, to avoid inflationary creating of different errors */
            CANTRCV_CHECKDET_NORETURN(Transceiver, CANTRCV_SID_SETOPMODE, CANTRCV_E_PARAM_TRCV_OPMODE);
            RetVal_o = E_NOT_OK;
        break;
    }
    if(RetVal_o == E_OK)
    {
        /* MR12 RULE 10.5 VIOLATION: Det API is a general API. Human can check and think about result. */
        RetVal_o = rba_Trcv_SetTransceiverMode(Transceiver + CANTRCV_INDEX_OFFSET,Mode_u8);

# if (CANTRCV_CFG_USE_ASR31_API == STD_OFF)
// for rba_Trcv mode is always reached immediately
        if( RetVal_o == E_OK)
        {
            CanIf_TrcvModeIndication(Transceiver, OpMode);
        }
# endif
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function sets the transceiver mode
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType        CanTrcv_TrcvModeType
 * \arg     OpMode                      Selects the state the transceiver will transit to
 * \return     E_OK:                    The state request was successful
 *             E_NOT_OK:                The state request could not be executed, because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CY327_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_CY327(uint8 Transceiver,
                                                            CanTrcv_TrcvModeType OpMode)
{
    Std_ReturnType RetVal_o = E_OK;
    CanTrcv_TrcvModeType OpModeCheck_en;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CY327),
            Transceiver, CANTRCV_SID_SETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);
    RetVal_o = rba_IoExtCy327_CanTrcvSetOpMode( OpMode );
    if (RetVal_o == E_OK)
    {
        // Because of delayed SPI-transfer it is not guaranteed that CY-Mode is in requested state
        // after call of function rba_IoExtCy327_CanTrcvSetOpMode. So an additional read to check state is requied
        RetVal_o = rba_IoExtCy327_CanTrcvGetOpMode(&OpModeCheck_en);
        // If read of state is ok and requested state equal to read out state, then returnval is E_OK.
        if((RetVal_o == E_OK) && (OpMode != OpModeCheck_en))
        {
            // Upper layers are informed that requested state is not yet set.
            RetVal_o = E_NOT_OK;
        }

# if (CANTRCV_CFG_USE_ASR31_API == STD_OFF)
// always work async as the state is read back as discussed with DGS
        if( RetVal_o == E_OK)
        {
            CanIf_TrcvModeIndication(Transceiver, OpMode);
        }
# endif

    }
    (void) (Transceiver);  // (CANTRCV_PRV_PARAM_UNUSED) not required if no DET is used
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function sets the transceiver mode
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType        CanTrcv_TrcvModeType
 * \arg     OpMode                      Selects the state the transceiver will transit to
 * \return     E_OK:                    The state request was successful
 *             E_NOT_OK:                The state request could not be executed, because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note    For CX9xx it is not possible to change the mode by SW
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CS9XX_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_CS9xx(uint8 Transceiver,
                                                            CanTrcv_TrcvModeType OpMode)
{

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CS9XX),
            Transceiver, CANTRCV_SID_SETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);
    (void) (Transceiver); // CANTRCV_PRV_PARAM_UNUSED
    (void) (OpMode);      // CANTRCV_PRV_PARAM_UNUSED
# if (CANTRCV_CFG_USE_ASR31_API == STD_OFF)
    // always work immediatelly as there is no info from WAU component when state is reached.
    CanIf_TrcvModeIndication(Transceiver, OpMode);
# endif

    return E_OK;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function sets the transceiver mode
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType        CanTrcv_TrcvModeType
 * \arg     OpMode                      Selects the state the transceiver will transit to
 * \return     E_OK:                    The state request was successful
 *             E_NOT_OK:                The state request could not be executed, because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_TJA1145(uint8 Transceiver,
                                                            CanTrcv_TrcvModeType OpMode)
{
    Std_ReturnType RetVal_o = E_OK;
    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
            Transceiver, CANTRCV_SID_SETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
    TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;
    CanTrcv_Prv_TJA1145_ReqState[TrcvNo_u8] = OpMode;

    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_SETOPMODE;

# if (CANTRCV_HW_PN_SUPPORT == STD_ON)
    if(OpMode == CANTRCV_TRCVMODE_NORMAL)
    {
        CanIf_ConfirmPnAvailability(Transceiver);
    }
# endif
# if (CANTRCV_CFG_USE_ASR31_API == STD_OFF)
#  if (CANTRCV_CFG_RB_INDICATION_BEHAVIOUR == CANTRCV_INDICATION_IMMEDIATELY)
    CanIf_TrcvModeIndication(Transceiver, OpMode);
#  else
    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_MODE_INDICATION_MASK;
#  endif
# endif

    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the actual state of the transceiver.
 *
 * \param   uint8                   Transceiver
 * \arg     Transceiver             identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType*   CanTrcv_TrcvModeType
 * \arg     OpMode                  Current state of the transceiver
 * \return     E_OK:        The state can be evaluated
 *             E_NOT_OK:    The state could not be evaluated, either because of transceiver error
 *                          or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode(uint8 Transceiver,
                                                P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode )
{
    Std_ReturnType RetVal_o = E_OK;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b  != FALSE), Transceiver, CANTRCV_SID_GETOPMODE);
    CANTRCV_CHECKDETTRCVIDX_RETURN(Transceiver,CANTRCV_SID_GETOPMODE);
    CANTRCV_CHECKDETNULLPTR_RETURN(Transceiver,OpMode,CANTRCV_SID_GETOPMODE);

    if(CANTRCV_FCTP_ST[Transceiver].GetOpMode != NULL_PTR)
    {
        RetVal_o = CANTRCV_FCTP_ST[Transceiver].GetOpMode(Transceiver, OpMode );
    }
    return RetVal_o;
}
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the actual state of the transceiver.
 *
 * \param   uint8                   Transceiver
 * \arg     Transceiver             identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType*   CanTrcv_TrcvModeType
 * \arg     OpMode                  Current state of the transceiver
 * \return     E_OK:        The state can be evaluated
 *             E_NOT_OK:    The state could not be evaluated, either because of transceiver error
 *                          or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_DIO_DEFAULT == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_rba(uint8 Transceiver,
                                                P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode )
{
    Std_ReturnType RetVal_o  = E_OK;
    rba_Trcv_TrcvModeType_ten  Mode_u8;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_DEFAULT),
            Transceiver, CANTRCV_SID_GETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    RetVal_o = rba_Trcv_GetTransceiverMode(Transceiver + CANTRCV_INDEX_OFFSET, &Mode_u8);
    switch(Mode_u8)
    {
        case RBA_TRCV_TRCVMODE_NORMAL:
            *OpMode = CANTRCV_TRCVMODE_NORMAL;
            break;
        case RBA_TRCV_TRCVMODE_STANDBY:
            *OpMode = CANTRCV_TRCVMODE_STANDBY;
            break;
        case RBA_TRCV_TRCVMODE_SLEEP:
            *OpMode = CANTRCV_TRCVMODE_SLEEP;
            break;
        default:
            /* Autosar meaning of CANTRCV_E_PARAM_TRCV_OPMODE is different. It is used here, even not 100per cent
               fitting, to avoid inflationary creating of different errors */
            CANTRCV_CHECKDET_NORETURN(Transceiver, CANTRCV_SID_GETOPMODE, CANTRCV_E_PARAM_TRCV_OPMODE);
            RetVal_o = E_NOT_OK;
            break;
    }

    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the actual state of the transceiver.
 *
 * \param   uint8                   Transceiver
 * \arg     Transceiver             identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType*   CanTrcv_TrcvModeType
 * \arg     OpMode                  Current state of the transceiver
 * \return     E_OK:        The state can be evaluated
 *             E_NOT_OK:    The state could not be evaluated, either because of transceiver error
 *                          or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CY327_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_CY327(uint8 Transceiver,
                                                P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode )
{
    Std_ReturnType RetVal_o = E_OK;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CY327),
            Transceiver, CANTRCV_SID_GETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);
    RetVal_o = rba_IoExtCy327_CanTrcvGetOpMode(OpMode);
    (void) (Transceiver);   // CANTRCV_PRV_PARAM_UNUSED unused parameter if no DET is used

    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the actual state of the transceiver.
 *
 * \param   uint8                   Transceiver
 * \arg     Transceiver             identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType*   CanTrcv_TrcvModeType
 * \arg     OpMode                  Current state of the transceiver
 * \return     E_OK:        The state can be evaluated
 *             E_NOT_OK:    The state could not be evaluated, either because of transceiver error
 *                          or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CS9XX_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_CS9xx(uint8 Transceiver,
                                                P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode )
{
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CS9XX),
            Transceiver, CANTRCV_SID_GETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    *OpMode = CANTRCV_TRCVMODE_NORMAL;  // In current hardware always hardwired. There is no API to change Mode

    (void) (Transceiver);   // CANTRCV_PRV_PARAM_UNUSED unused parameter if no other Trcv is used
    return E_OK;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the actual state of the transceiver.
 *
 * \param   uint8                   Transceiver
 * \arg     Transceiver             identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvModeType*   CanTrcv_TrcvModeType
 * \arg     OpMode                  Current state of the transceiver
 * \return     E_OK:        The state can be evaluated
 *             E_NOT_OK:    The state could not be evaluated, either because of transceiver error
 *                          or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_TJA1145(uint8 Transceiver,
                                                P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode )
{
    Std_ReturnType RetVal_o = E_OK;

    uint8  TrcvNo_u8;
    uint16 SpiPos_u16;
    Spi_DataType RegVal01_o;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
            Transceiver, CANTRCV_SID_GETOPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
    TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

    if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_INITDATA_MASK) == 0u)
    {
        RegVal01_o  = CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] & CANTRCV_CFG_TJA1145_SPI_MC_AND_MASK;
        if( RegVal01_o ==  CANTRCV_CFG_TJA1145_SPI_MC_NM_OR_MASK)
        {
            *OpMode = CANTRCV_TRCVMODE_NORMAL;
        }
        else if ( RegVal01_o ==  CANTRCV_CFG_TJA1145_SPI_MC_SBM_OR_MASK)
        {
            *OpMode = CANTRCV_TRCVMODE_STANDBY;
        }
        else if ( RegVal01_o ==  CANTRCV_CFG_TJA1145_SPI_MC_SM_OR_MASK)
        {
            *OpMode = CANTRCV_TRCVMODE_SLEEP;
        }
        else
        {
            /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
            CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b  != FALSE), Transceiver, CANTRCV_E_PARAM_TRCV_OPMODE);
        }
    }
    else
    {
        RetVal_o = E_NOT_OK;
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the wakeup reason.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupReasonType*  reason
 * \arg     reason                      Evaluated wakeup reason
 * \return     E_OK:                    The wakeup reason can be evaluated
 *             E_NOT_OK:                The wakeup reason could not be evaluated, either because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason(uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason )
{
    Std_ReturnType RetVal_o = E_OK;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b != FALSE), Transceiver, CANTRCV_SID_GETBUSWUREASON);
    CANTRCV_CHECKDETTRCVIDX_RETURN(Transceiver,CANTRCV_SID_GETBUSWUREASON);
    CANTRCV_CHECKDETNULLPTR_RETURN(Transceiver,reason,CANTRCV_SID_GETBUSWUREASON);

    if(CANTRCV_FCTP_ST[Transceiver].GetBusWuReason != NULL_PTR)
    {
        RetVal_o = CANTRCV_FCTP_ST[Transceiver].GetBusWuReason(Transceiver, reason);
    }
    return RetVal_o;
}
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the wakeup reason.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupReasonType*  reason
 * \arg     reason                      Evaluated wakeup reason
 * \return     E_OK:                    The wakeup reason can be evaluated
 *             E_NOT_OK:                The wakeup reason could not be evaluated, either because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_DIO_DEFAULT == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_rba(uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason )
{
    Std_ReturnType RetVal_o = E_OK;
    rba_Trcv_TrcvWUReasonType_ten LocalReason_en = RBA_TRCV_WU_NOT_SUPPORTED;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_DEFAULT),
            Transceiver, CANTRCV_SID_GETBUSWUREASON, CANTRCV_E_INVALID_TRANSCEIVER);

    RetVal_o = rba_Trcv_GetTransceiverWUReason(Transceiver + CANTRCV_INDEX_OFFSET, &LocalReason_en);
    switch (LocalReason_en)
    {
        case RBA_TRCV_WU_ERROR:
            *reason = CANTRCV_WU_ERROR;
        break;
        case RBA_TRCV_WU_NOT_SUPPORTED:
            *reason = CANTRCV_WU_NOT_SUPPORTED;
        break;
        case RBA_TRCV_WU_BY_BUS:
            *reason = CANTRCV_WU_BY_BUS;
        break;
        case RBA_TRCV_WU_INTERNALLY:
            *reason = CANTRCV_WU_INTERNALLY;
        break;
        case RBA_TRCV_WU_RESET:
            *reason = CANTRCV_WU_RESET;
        break;
        case RBA_TRCV_WU_POWER_ON:
            *reason = CANTRCV_WU_POWER_ON;
        break;
        case RBA_TRCV_WU_BY_PIN:
            *reason = CANTRCV_WU_BY_PIN;
        break;
        default:
            /* Autosar meaning of CANTRCV_E_PARAM_TRCV_WAKEUP_MODE is different. It is used here, even not 100per cent
               fitting, to avoid inflationary creating of different errors */
            CANTRCV_CHECKDET_NORETURN(Transceiver, CANTRCV_SID_GETBUSWUREASON, CANTRCV_E_PARAM_TRCV_WAKEUP_MODE);
            RetVal_o = E_NOT_OK;
        break;
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the wakeup reason.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupReasonType*  reason
 * \arg     reason                      Evaluated wakeup reason
 * \return     E_OK:                    The wakeup reason can be evaluated
 *             E_NOT_OK:                The wakeup reason could not be evaluated, either because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CY327_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_CY327(uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason )
{
    Std_ReturnType RetVal_o;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CY327),
            Transceiver, CANTRCV_SID_GETBUSWUREASON, CANTRCV_E_INVALID_TRANSCEIVER);

    RetVal_o = rba_IoExtCy327_CanTrcvGetBusWuReason(reason);
    (void) (Transceiver);     // CANTRCV_PRV_PARAM_UNUSED
    return RetVal_o;
}
#endif

/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the wakeup reason.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupReasonType*  reason
 * \arg     reason                      Evaluated wakeup reason
 * \return     E_OK:                    The wakeup reason can be evaluated
 *             E_NOT_OK:                The wakeup reason could not be evaluated, either because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CS9XX_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_CS9xx(uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason )
{
    uint8   LocTrcvNo;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CS9XX),
            Transceiver, CANTRCV_SID_GETBUSWUREASON, CANTRCV_E_INVALID_TRANSCEIVER);


    /// @return  0 = FALSE = if no wakeup signal by this clients source detected
    ///               !0 = if a wakeup signal is detected
    ///
    ///  @note If source is not initially enabled
    ///        (as part of RBMIC-ASIC-Init-Config)
    ///        RBWAU_EnableWakeupSource_Async need to be called before
    ///        and this might take up to 20ms until it will reflect here.
    //LocTrcvNo =
    // RBWAU_Client client

    LocTrcvNo = CANTRCV_CDDIDMAPPING_AU8[Transceiver];
    *reason = CANTRCV_WU_NOT_SUPPORTED;
    /* MR12 RULE 10.5, 10.4 VIOLATION: CanTrcv should handle different CDD-Transceivers (like this CS9xx). A general type (uint8) is used in CanTrcv to adress different CDD. Comparison of boolean with FALSE is ok */
    if( RBWAU_WasWakeupInitiallyActive((RBWAU_Client)LocTrcvNo) != FALSE)
    {
        *reason = CANTRCV_WU_BY_BUS;
    }
    return E_OK;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This function returns the wakeup reason.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupReasonType*  reason
 * \arg     reason                      Evaluated wakeup reason
 * \return     E_OK:                    The wakeup reason can be evaluated
 *             E_NOT_OK:                The wakeup reason could not be evaluated, either because of transceiver error
 *                                      or wrong parameters
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_TJA1145(uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason )
{
    Std_ReturnType RetVal_o = E_OK;

    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;
    uint16 mask_u16 = 0;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
            Transceiver, CANTRCV_SID_GETBUSWUREASON, CANTRCV_E_INVALID_TRANSCEIVER);

    SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
    TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

    if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_INITDATA_MASK) == 0u)
    {

        *reason = CANTRCV_WU_NOT_SUPPORTED;
        if ((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] & CANTRCV_CFG_TJA1145_SPI_CW_MASK) != 0u)  // Reg 0x63: CW in Transceiver event status
        {
            mask_u16 |= 1u;
        }
        if ((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG4B] & CANTRCV_CFG_TJA1145_SPI_WPVS_MASK) != 0u)  // Reg 0x4B: WAKE pin status
        {
            mask_u16 |= 2u;
        }
        if ((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG61] & CANTRCV_CFG_TJA1145_SPI_PO_MASK) != 0u)  // Reg 0x61: Power on status
        {
            if((CANTRCV_PNTRCV_ST[TrcvNo_u8].PnEnabled == FALSE) || (CANTRCV_PNTRCV_ST[TrcvNo_u8].PowerOnFlag == TRUE))
            {
                mask_u16 |= 4u;
            }
        }
        switch (mask_u16)
        {
            case 0u:
                *reason = CANTRCV_WU_NOT_SUPPORTED;
            break;
            case 1u:
                *reason = CANTRCV_WU_BY_BUS;
            break;
            case 2u:
                *reason = CANTRCV_WU_BY_PIN;
            break;
            case 3u:
                *reason = CANTRCV_CFG_WU_BY_BUS_AND_PIN;
            break;
            case 4u:
                *reason = CANTRCV_WU_POWER_ON;
            break;
            case 5u:
                *reason = CANTRCV_CFG_WU_BY_BUS_AND_POWER_ON;
            break;
            case 6u:
                *reason = CANTRCV_CFG_WU_BY_PIN_AND_POWER_ON;
            break;
            case 7u:
                *reason = CANTRCV_CFG_WU_BY_BUS_AND_PIN_AND_POWER_ON;
            break;
            default:
                CANTRCV_CHECKDET_NORETURN(Transceiver, CANTRCV_SID_GETBUSWUREASON, CANTRCV_E_PARAM_TRCV_WAKEUP_MODE);
                RetVal_o = E_NOT_OK;
            break;
        }
    }
    else
    {
        RetVal_o = E_NOT_OK;
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * This service returns the version information of this module.
 *
 * \param   Std_VersionInfoType*         versioninfo
 * \arg     versioninfo                  maps to Buffer of version information
 * \return  void
 * \see
 * \note
 ***************************************************************************************************
 */
#if (CANTRCV_GET_VERSION_INFO == STD_ON)
FUNC (void,CANTRCV_CODE) CanTrcv_GetVersionInfo(
                                P2VAR(Std_VersionInfoType, AUTOMATIC, CANTRCV_APPL_DATA) versioninfo)
{
    CANTRCV_CHECKDETTRUE_RETURN_NOVAL((versioninfo != NULL_PTR), 0, CANTRCV_SID_GETVERSIONINFO, CANTRCV_E_PARAM_POINTER);

    versioninfo->vendorID         = CANTRCV_VENDOR_ID;
    versioninfo->moduleID         = CANTRCV_MODULE_ID;
    versioninfo->sw_major_version = CANTRCV_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = CANTRCV_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = CANTRCV_SW_PATCH_VERSION;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Enables, disables or clears wake-up events of the Transceiver according to TrcvWakeupMode..
 *
 * \param   uint8           Transceiver
 * \arg     Transceiver     identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupModeType  WakeupMode
 * \arg     TrcvWakeupMode            requested wakeup mode
 * \return  E_OK:           The wakeup reason can be changed
 *          E_NOT_OK:       Error orrcured
 * \see
 * \note
 ***************************************************************************************************
 */
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode( uint8 Transceiver,
                                                                CanTrcv_TrcvWakeupModeType TrcvWakeupMode)
{
    Std_ReturnType RetVal_o = E_NOT_OK;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b != FALSE), Transceiver, CANTRCV_SID_SETWAKEUPMODE);
    CANTRCV_CHECKDETTRCVIDX_RETURN(Transceiver,CANTRCV_SID_SETWAKEUPMODE);
    CANTRCV_CHECKDETTRUE_RETURN((TrcvWakeupMode <= CANTRCV_WUMODE_CLEAR),
                                  Transceiver, CANTRCV_SID_SETWAKEUPMODE, CANTRCV_E_PARAM_TRCV_WAKEUP_MODE);

    if(CANTRCV_FCTP_ST[Transceiver].SetWakeupMode != NULL_PTR)
    {
        RetVal_o = CANTRCV_FCTP_ST[Transceiver].SetWakeupMode(Transceiver, TrcvWakeupMode);
    }
    return RetVal_o;
}

/**
 ***************************************************************************************************
 * \moduledescriptionSetWakeupMode
 * Enables, disables or clears wake-up events of the Transceiver according to TrcvWakeupMode..
 *
 * \param   uint8           Transceiver
 * \arg     Transceiver     identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupModeType  WakeupMode
 * \arg     TrcvWakeupMode            requested wakeup mode
 * \return  E_OK:           The wakeup reason can be changed
 *          E_NOT_OK:       Error orrcured
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_DIO_DEFAULT == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_rba( uint8 Transceiver,
                                                                CanTrcv_TrcvWakeupModeType TrcvWakeupMode)
{
    Std_ReturnType RetVal = E_OK;

    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_DEFAULT),
            Transceiver, CANTRCV_SID_SETWAKEUPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    switch(TrcvWakeupMode)
    {
        case CANTRCV_WUMODE_CLEAR:
        {   /* in case of clear wakeup the mode is not changed */
            RetVal = rba_Trcv_ClearTransceiverWakeup(Transceiver + CANTRCV_INDEX_OFFSET);
# if (CANTRCV_CFG_CLEAR_WUPREASON_IN_SETWAKEUPMODE == STD_ON)
            rba_Trcv_ClearTransceiverWuReason(Transceiver + CANTRCV_INDEX_OFFSET);
# endif
        }
        break;
        case CANTRCV_WUMODE_DISABLE:
        {
# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
            /* MR12 RULE 10.3 VIOLATION: type boolean assigned with FALSE. This should always be ok */
            CanTrcv_WakeupModeState_ab[Transceiver] = FALSE;
# endif
        }
        break;
    case CANTRCV_WUMODE_ENABLE:
        {   /* Mode is change as requested (TRCV_WU_ENABLE/TRCV_WU_DISABLE)  */
# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
            /* MR12 RULE 10.3 VIOLATION: type boolean assigned with TRUE. This should always be ok */
            CanTrcv_WakeupModeState_ab[Transceiver] = TRUE;
# endif
        }
        break;
        default:
        {
            /* Autosar meaning of CANTRCV_E_PARAM_TRCV_WAKEUP_MODE is different. It is used here, even not 100per cent
               fitting, to avoid inflationary creating of different errors */
            CANTRCV_CHECKDET_NORETURN(Transceiver, CANTRCV_SID_SETWAKEUPMODE, CANTRCV_E_PARAM_TRCV_WAKEUP_MODE);
            break;
        }
    }
    return RetVal;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Enables, disables or clears wake-up events of the Transceiver according to TrcvWakeupMode..
 *
 * \param   uint8           Transceiver
 * \arg     Transceiver     identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupModeType  WakeupMode
 * \arg     TrcvWakeupMode            requested wakeup mode
 * \return  E_OK:           The wakeup reason can be changed
 *          E_NOT_OK:       Error orrcured
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CY327_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_CY327( uint8 Transceiver,
                                                                CanTrcv_TrcvWakeupModeType TrcvWakeupMode)
{
    Std_ReturnType RetVal = E_OK;
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CY327),
            Transceiver, CANTRCV_SID_SETWAKEUPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    switch(TrcvWakeupMode)
    {
        case CANTRCV_WUMODE_CLEAR:
#if (CANTRCV_CFG_CY327_WAKEPIN_USED == STD_OFF)
            RetVal = rba_IoExtCy327_CanTrcvSetWakeupMode(CANTRCV_WUMODE_CLEAR);
#else
            RetVal = rba_Trcv_ClearTransceiverWakeup(Transceiver + CANTRCV_INDEX_OFFSET);
# if (CANTRCV_CFG_CLEAR_WUPREASON_IN_SETWAKEUPMODE == STD_ON)
            rba_Trcv_ClearTransceiverWuReason(Transceiver + CANTRCV_INDEX_OFFSET);
# endif
#endif
        break;
        case CANTRCV_WUMODE_DISABLE:
        {
#if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
            /* MR12 RULE 10.3 VIOLATION: type boolean assigned with FALSE. This should always be ok */
            CanTrcv_WakeupModeState_ab[Transceiver] = FALSE;
            RetVal = rba_IoExtCy327_CanTrcvSetWakeupMode(CANTRCV_WUMODE_DISABLE);
#endif
        }
        break;
        case CANTRCV_WUMODE_ENABLE:
        {   /* Mode is change as requested (TRCV_WU_ENABLE/TRCV_WU_DISABLE)  */
#if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
            /* MR12 RULE 10.3 VIOLATION: type boolean assigned with TRUE. This should always be ok */
            CanTrcv_WakeupModeState_ab[Transceiver] = TRUE;
            RetVal = rba_IoExtCy327_CanTrcvSetWakeupMode(CANTRCV_WUMODE_ENABLE);
#endif
        }
        break;
        default:
        {
            //nothing to do
        }
        break;
    }
    return RetVal;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Enables, disables or clears wake-up events of the Transceiver according to TrcvWakeupMode..
 *
 *
 *
 * \param   uint8           Transceiver
 * \arg     Transceiver     identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupModeType  WakeupMode
 * \arg     TrcvWakeupMode            requested wakeup mode
 * \return  E_OK:           The wakeup reason can be changed
 *          E_NOT_OK:       Error orrcured
 * \see
 * \note    Not supported by rbWAU  component
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CS9XX_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_CS9xx( uint8 Transceiver,
                                                                CanTrcv_TrcvWakeupModeType TrcvWakeupMode)
{
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CS9XX),
            Transceiver, CANTRCV_SID_SETWAKEUPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    (void) (Transceiver);     // CANTRCV_PRV_PARAM_UNUSED If no DET is used. With DET this line has no effect
    (void) (TrcvWakeupMode);  // CANTRCV_PRV_PARAM_UNUSED

    return E_OK;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Enables, disables or clears wake-up events of the Transceiver according to TrcvWakeupMode..
 *
 * \param   uint8           Transceiver
 * \arg     Transceiver     identifies Transceiver to which the API has to be applied
 * \param   CanTrcv_TrcvWakeupModeType  WakeupMode
 * \arg     TrcvWakeupMode            requested wakeup mode
 * \return  E_OK:           The wakeup reason can be changed
 *          E_NOT_OK:       Error orrcured
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_TJA1145( uint8 Transceiver,
                                                                CanTrcv_TrcvWakeupModeType TrcvWakeupMode)
{
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
            Transceiver, CANTRCV_SID_SETWAKEUPMODE, CANTRCV_E_INVALID_TRANSCEIVER);

    switch(TrcvWakeupMode)
    {
        case CANTRCV_WUMODE_CLEAR:
        {   /* in case of clear wakeup the mode is not changed */
            uint16 SpiPos_u16;
            uint8  TrcvNo_u8;

            SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
            TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;
            CanTrcv_Prv_TJA1145_Wakeup_au8[TrcvNo_u8] = 0; /* 0: no wakeup; 1=wakeup detected */
            // CANTRCV_CFG_CLEAR_WUPREASON_IN_SETWAKEUPMODE is not used for TJA1145 as the reason is always
            // directly read out of registers
            CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_CLEAR_WUP_MASK;
        }
        break;
        case CANTRCV_WUMODE_DISABLE:
        {
# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
            /* MR12 RULE 10.3 VIOLATION: type boolean assigned with FALSE. This should always be ok */
            CanTrcv_WakeupModeState_ab[Transceiver] = FALSE;
# endif
        }
        break;
    case CANTRCV_WUMODE_ENABLE:
        {   /* Mode is change as requested (TRCV_WU_ENABLE/TRCV_WU_DISABLE)  */
# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
            /* MR12 RULE 10.3 VIOLATION: type boolean assigned with TRUE. This should always be ok */
            CanTrcv_WakeupModeState_ab[Transceiver] = TRUE;
# endif
        }
        break;
        default:
        {
            /* Autosar meaning of CANTRCV_E_PARAM_TRCV_WAKEUP_MODE is different. It is used here, even not 100per cent
               fitting, to avoid inflationary creating of different errors */
            CANTRCV_CHECKDET_NORETURN(Transceiver, CANTRCV_SID_SETWAKEUPMODE, CANTRCV_E_PARAM_TRCV_WAKEUP_MODE);
            break;
        }
    }
    return E_OK;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Checks HW for current or previous wakeup and returns value
 * This function notifies the calling function if a wakeup is detected in the Transceiver by returning E_OK else returns E_NOT_OK
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    The wakeup occured
 *             E_NOT_OK:                The wakeup not occured
 * \see
 * \note       Service is called by underlying CANIF in case a wake up interrupt is detected.
 ***************************************************************************************************
 */
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup(uint8 Transceiver)
{
#if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
    Std_ReturnType RetVal_o = E_NOT_OK;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b != FALSE), Transceiver, CANTRCV_SID_CHECKWAKEUP);
    CANTRCV_CHECKDETTRCVIDX_RETURN(Transceiver,CANTRCV_SID_CHECKWAKEUP);

    if(CANTRCV_FCTP_ST[Transceiver].CheckWakeup != NULL_PTR)
    {
        RetVal_o = CANTRCV_FCTP_ST[Transceiver].CheckWakeup(Transceiver );
    }
    return RetVal_o;
#else
    (void) (Transceiver);   // CANTRCV_PRV_PARAM_UNUSED
    return E_NOT_OK;        // if not configured, then "no wakeup" should be returned
#endif
}
/**
 ***************************************************************************************************
 * \moduledescription
 * Checks HW for current or previous wakeup and returns value
 * This function notifies the calling function if a wakeup is detected in the Transceiver by returning E_OK else returns E_NOT_OK
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    The wakeup occured
 *             E_NOT_OK:                The wakeup not occured
 * \see
 * \note       Service is called by underlying CANIF in case a wake up interrupt is detected.
 ***************************************************************************************************
 */
#if CANTRCV_CFG_DIO_DEFAULT == STD_ON
# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_rba(uint8 Transceiver)
{
    Std_ReturnType RetVal_o = E_NOT_OK;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    if(FALSE != CanTrcv_WakeupModeState_ab[Transceiver])
    {
        RetVal_o = rba_Trcv_CheckWakeupByTransceiver(Transceiver + CANTRCV_INDEX_OFFSET); //E_NOT_OK:no wakeup
    }

    return RetVal_o;
}
# endif
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Checks HW for current or previous wakeup and returns value
 * This function notifies the calling function if a wakeup is detected in the Transceiver by returning E_OK else returns E_NOT_OK
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    The wakeup occured
 *             E_NOT_OK:                The wakeup not occured
 * \see
 * \note       Service is called by underlying CANIF in case a wake up interrupt is detected.
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CY327_USED == STD_ON
# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_CY327(uint8 Transceiver)
{
    Std_ReturnType RetVal_o = E_NOT_OK;

    // Pin-Check required as SPI-Bits can have wrong state.
#  if (CANTRCV_CFG_CY327_WAKEPIN_USED == STD_OFF)
    RetVal_o = rba_IoExtCy327_CanTrcvCheckWakeup();
#  else
    RetVal_o = rba_Trcv_CheckWakeupByTransceiver(Transceiver + CANTRCV_INDEX_OFFSET); //E_NOT_OK:no wakeup
#  endif

    (void) (Transceiver);   // CANTRCV_PRV_PARAM_UNUSED unused parameter if only CY is used. Otherwise code does not have any effect

    return RetVal_o;
}
# endif
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Checks HW for current or previous wakeup and returns value
 * This function notifies the calling function if a wakeup is detected in the Transceiver by returning E_OK else returns E_NOT_OK
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    The wakeup occured
 *             E_NOT_OK:                The wakeup not occured
 * \see
 * \note       Service is called by underlying CANIF in case a wake up interrupt is detected.
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CS9XX_USED == STD_ON
//# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_CS9xx(uint8 Transceiver)
{
    Std_ReturnType RetVal_o = E_NOT_OK;
    uint8          LocTrcvNo;
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_CS9XX),
            Transceiver, CANTRCV_SID_CHECKWAKEUP, CANTRCV_E_INVALID_TRANSCEIVER);

    /// @return  0 = FALSE = if no wakeup signal by this clients source detected
    ///               !0 = if a wakeup signal is detected
    ///
    ///  @note If source is not initially enabled
    ///        (as part of RBMIC-ASIC-Init-Config)
    ///        RBWAU_EnableWakeupSource_Async need to be called before
    ///        and this might take up to 20ms until it will reflect here.

    LocTrcvNo = CANTRCV_CDDIDMAPPING_AU8[Transceiver];
    /* MR12 RULE 10.5, 10.3 VIOLATION: CanTrcv should handle different CDD-Transceivers (like this CS9xx). A general type (uint8) is used in CanTrcv to adress different CDD. type boolean compared with FALSE. This should always be ok */
    if(RBWAU_IsWakeupActive((RBWAU_Client)LocTrcvNo) != FALSE)
    {
        RetVal_o = E_OK;
    }   // E_NOT_OK is default value
    return RetVal_o;
}
//# endif
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Checks HW for current or previous wakeup and returns value
 * This function notifies the calling function if a wakeup is detected in the Transceiver by returning E_OK else returns E_NOT_OK
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    The wakeup occured
 *             E_NOT_OK:                The wakeup not occured
 * \see
 * \note       Service is called by underlying CANIF in case a wake up interrupt is detected.
 ***************************************************************************************************
 */
#if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
# if (CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON)
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_TJA1145(uint8 Transceiver)
{
    Std_ReturnType RetVal_o = E_NOT_OK;
    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    if ( FALSE != CanTrcv_WakeupModeState_ab[Transceiver])
    {
        SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
        TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

        if( CanTrcv_Prv_TJA1145_Wakeup_au8[TrcvNo_u8] == 1)   /* 0=no wakeup; 1=wakeup detected */
        {
            RetVal_o = E_OK;
        }
    }
    return RetVal_o;
}
# endif
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Requests to check the status of the wakeup flag from the transceiver hardware.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    Check was allowed
 *             E_NOT_OK:                Error in function
 * \see
 * \note    This function is not used as the wakeupflag is read cyclicly in main function
 ***************************************************************************************************
 */
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeFlag(uint8 Transceiver)
{
    Std_ReturnType RetVal_o = E_NOT_OK;
#if (CANTRCV_HW_PN_SUPPORT == STD_ON)
    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;

    CANTRCV_CHECKDETTRCVIDX_RETURN(Transceiver,CANTRCV_SID_CHECKWAKEFLAG);
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
                                  Transceiver, CANTRCV_SID_CHECKWAKEFLAG, CANTRCV_E_INVALID_TRANSCEIVER);

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
# if (CANTRCV_ECUM_USED == STD_ON)
    if (FALSE != CanTrcv_WakeupModeState_ab[Transceiver])
    {
        SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
        TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

        if(0 != CanTrcv_Prv_TJA1145_Wakeup_au8[TrcvNo_u8])
        {
            if(CANTRCV_SPIARRAY_AST[SpiPos_u16].WakeupSourceRef != 0u)
            {
                EcuM_SetWakeupEvent(CANTRCV_SPIARRAY_AST[SpiPos_u16].WakeupSourceRef );
            }
        }
    }
# else
    (void)SpiPos_u16;
    (void)TrcvNo_u8;
# endif
    // Always give indication as AR4.x Req is wrong. See sequence diagramm in AR4.0 spec
    // As the bits are cyclic read out in main function, this callback can be given sync.
    CanIf_CheckTrcvWakeFlagIndication(Transceiver);
    RetVal_o = E_OK;
#else
    (void) (Transceiver);   // CANTRCV_PRV_PARAM_UNUSED
#endif
    return RetVal_o;
}
/**
 ***************************************************************************************************
 * \moduledescription
 * Reads the status of the timeout flag from the transceiver hardware.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return  E_OK: Will be returned, if status of the timeout flag is success-fully read.
 *          E_NOT_OK: Will be returned, if status of the timeout flag could not be read.
 * \see
 * \note  This API shall exist only if CanTrcvHwPnSupport = TRUE..
 ***************************************************************************************************
 */
#if CANTRCV_HW_PN_SUPPORT == STD_ON
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_ReadTrcvTimeoutFlag( uint8 Transceiver, CanTrcv_TrcvFlagStateType* FlagState )
{
    Std_ReturnType RetVal_o = E_NOT_OK;
    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;

    CANTRCV_CHECKDETTRUE_RETURN((Transceiver < CANTRCV_CFG_NUMBER_OF_CANTRCV),
                                  Transceiver, CANTRCV_SID_READTRCVTIMEOUTFLAG, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
                                  Transceiver, CANTRCV_SID_READTRCVTIMEOUTFLAG, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((FlagState != NULL_PTR),
                                  Transceiver, CANTRCV_SID_READTRCVTIMEOUTFLAG, CANTRCV_E_PARAM_POINTER);

    if (CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145)
    {
        // Bit CFS in Reg 22h  Transceiver status register
        SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
        TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

        if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_INITDATA_MASK) == 0u)
        {
            *FlagState = CANTRCV_FLAG_CLEARED;
            if((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] & CANTRCV_CFG_TJA1145_SPI_CBS_MASK) != 0u)
            {
                *FlagState = CANTRCV_FLAG_SET;
            }

            RetVal_o = E_OK;
        }
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Clears the status of the timeout flag in the transceiver hardware.
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    Check was allowed
 *             E_NOT_OK:                Error in function
 * \see
 * \note  This API shall exist only if CanTrcvHwPnSupport = TRUE..
 *!Reg 63  CBS R/W 0 CAN bus is active
 *                 1 no activity on CAN bus for tto(silence)
 *
 * Reg 22 CBSS R   0 CAN bus active (communication detected on bus)
 *                 1 CAN bus inactive (for longer than tto(silence))
 * Reg 23 CBSE R/W 0 CAN bus silence detection disabled
 * Reg 22  CFS R   0 no TXD dominant timeout event detected
 ***************************************************************************************************
 */
#if CANTRCV_HW_PN_SUPPORT == STD_ON
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_ClearTrcvTimeoutFlag( uint8 Transceiver )
{
    Std_ReturnType RetVal_o = E_NOT_OK;
    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;

    CANTRCV_CHECKDETTRUE_RETURN((Transceiver < CANTRCV_CFG_NUMBER_OF_CANTRCV),
                                  Transceiver, CANTRCV_SID_CLEARTRCVTIMEOUTFLAG, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
                                  Transceiver, CANTRCV_SID_CLEARTRCVTIMEOUTFLAG, CANTRCV_E_INVALID_TRANSCEIVER);

    if (CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145)
    {
        // Bit CFS in Reg 22h  Transceiver status register
        SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
        TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

        CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_CLEAR_TIMEOUT_MASK;
        RetVal_o = E_OK;
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Reads the status of the silence flag from the transceiver hardware
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    Check was allowed
 *             E_NOT_OK:                Error in function
 * \see
 * \note  This API shall exist only if CanTrcvHwPnSupport = TRUE..
 ***************************************************************************************************
 */
#if CANTRCV_HW_PN_SUPPORT == STD_ON
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_ReadTrcvSilenceFlag( uint8 Transceiver, CanTrcv_TrcvFlagStateType* FlagState )
{
    Std_ReturnType RetVal_o = E_NOT_OK;

    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;

    CANTRCV_CHECKDETTRUE_RETURN((Transceiver < CANTRCV_CFG_NUMBER_OF_CANTRCV),
                                  Transceiver, CANTRCV_SID_READTRCVSILENCEFLAG, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
                                  Transceiver, CANTRCV_SID_READTRCVSILENCEFLAG, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((FlagState != NULL_PTR),
                                  Transceiver, CANTRCV_SID_READTRCVSILENCEFLAG, CANTRCV_E_PARAM_POINTER);

    if (CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145)
    {
        // Bit CFS in Reg 22h  Transceiver status register
        SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
        TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

        if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_INITDATA_MASK) == 0u)
        {

            *FlagState = CANTRCV_FLAG_SET;  // Value=0
            if((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG22] & CANTRCV_CFG_TJA1145_SPI_CBSS_MASK) != 0u)
            {
                *FlagState = CANTRCV_FLAG_CLEARED;  // Value 1
            }

            RetVal_o = E_OK;
        }
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * The API configures the wake-up of the transceiver for Standby and Sleep Mode: Either the CAN
 * transceiver is woken up by a remote wake-up pattern (standard CAN wake-up) or by the
 * configured remote wake-up frame.
 *
 * \param   CanTrcv_PNActivationType    CANTRCV_PN_ENABLED  = 0,    CANTRCV_PN_DISABLED = 1
 * \arg     ActivationState             identifies Transceiver to which the API has to be applied
 * \return      E_OK: Will be returned, if the PN has been changed to the requested configuration.
 *              E_NOT_OK: Will be returned, if the PN configuration change has failed. The previous
 *                        configuration has not been changed.
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_HW_PN_SUPPORT == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetPNActivationState(CanTrcv_PNActivationType ActivationState)
{
    Std_ReturnType RetVal_o = E_NOT_OK;
    uint8  TrcvNo_u8;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b != FALSE), 0, CANTRCV_SID_SETPNACTIVATIONSTATE);

    for(TrcvNo_u8 = 0; TrcvNo_u8 < CANTRCV_CFG_TJA1145_MAX; TrcvNo_u8++)
    {
        if( ActivationState == CANTRCV_PN_ENABLED)
        {
            CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_SET_PNACTIVATE_MASK;
        }
        else    // CANTRCV_PN_DISABLED = 1
        {
            CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_CLEAR_PNACTIVATE_MASK;
        }
        RetVal_o = E_OK;
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * Gets the configuration/status of the transceiver hardware.
 *
 * \param   CanTrcv_PNActivationType    CANTRCV_PN_ENABLED  = 0,    CANTRCV_PN_DISABLED = 1
 * \arg     ActivationState             identifies Transceiver to which the API has to be applied
 * \return      E_OK: Will be returned, if the PN has been changed to the requested configuration.
 *              E_NOT_OK: Will be returned, if the PN configuration change has failed. The previous
 *                        configuration has not been changed.
 * \see
 * \note
 ***************************************************************************************************
 */
#if (CANTRCV_HW_PN_SUPPORT == STD_ON)
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetTrcvSystemData(uint8 Transceiver, const uint32* TrcvSysData )
{
    Std_ReturnType RetVal_o = E_OK;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b != FALSE), Transceiver, CANTRCV_SID_GETTRCVSYSTEMDATA);
    CANTRCV_CHECKDETTRUE_RETURN((Transceiver < CANTRCV_CFG_NUMBER_OF_CANTRCV),
                                  Transceiver, CANTRCV_SID_GETTRCVSYSTEMDATA, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
                                  Transceiver, CANTRCV_SID_GETTRCVSYSTEMDATA, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((TrcvSysData != NULL_PTR),
                                  Transceiver, CANTRCV_SID_GETTRCVSYSTEMDATA, CANTRCV_E_PARAM_POINTER);

    if (CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145)
    {
        // Not supported for TJA1145
        RetVal_o = E_NOT_OK;
    }

    (void) (*TrcvSysData);    // CANTRCV_PRV_PARAM_UNUSED

    return RetVal_o;
}
#endif

/**
 ***************************************************************************************************
 * \moduledescription
 * Clears the WUF flag in the transceiver hardware.
 *
 *
 *
 * \param   uint8                       Transceiver
 * \arg     Transceiver                 identifies Transceiver to which the API has to be applied
 * \return     E_OK:                    Check was allowed
 *             E_NOT_OK:                Error in function
 * \see
 * \note
 ***************************************************************************************************
 */
#if (CANTRCV_HW_PN_SUPPORT == STD_ON)
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_ClearTrcvWufFlag(uint8 Transceiver)
{
    Std_ReturnType RetVal_o = E_OK;
    uint16 SpiPos_u16;
    uint8  TrcvNo_u8;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETINIT_RETURN((CanTrcv_Prv_InitState_b != FALSE), Transceiver, CANTRCV_SID_CLEARTRCVWUFFLAG);
    CANTRCV_CHECKDETTRUE_RETURN((Transceiver < CANTRCV_CFG_NUMBER_OF_CANTRCV),
                                  Transceiver, CANTRCV_SID_CLEARTRCVWUFFLAG, CANTRCV_E_INVALID_TRANSCEIVER);
    CANTRCV_CHECKDETTRUE_RETURN((CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145),
                                  Transceiver, CANTRCV_SID_CLEARTRCVWUFFLAG, CANTRCV_E_INVALID_TRANSCEIVER);


    if (CANTRCV_TRCVTYPE[Transceiver] == CANTRCV_TRCVTYPE_TJA1145)
    {
        // Bit CFS in Reg 22h  Transceiver status register
        SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[Transceiver];
        TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;
        CanTrcv_Prv_TJA1145_Wakeup_au8[TrcvNo_u8] = 0;

        CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_CLEAR_WUP_MASK;
# if (CANTRCV_CFG_RB_INDICATION_BEHAVIOUR == CANTRCV_INDICATION_IMMEDIATELY)
        CanIf_ClearTrcvWufFlagIndication(Transceiver);
# else
        CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] |= CANTRCV_TJA1145_SPI_STATE_CLEAR_TRCV_WUF_FLAG_INDICATION_MASK;
# endif
    }
    return RetVal_o;
}
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * cyclic function of transceiver driver
 *
 *
 *
 * \param   -
 * \arg     -
 * \return  -
 * \see
 * \note
 ***************************************************************************************************
 */
#if ((CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON) || ( CANTRCV_CFG_SPI_TJA1145_USED == STD_ON ))
FUNC (void, CANTRCV_CODE) CanTrcv_MainFunction(void )
{
    uint8_least index_qu8;

    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETTRUE_RETURN_NOVAL((CanTrcv_Prv_InitState_b != FALSE), 0, CANTRCV_SID_MAINFUNCTION, CANTRCV_E_UNINIT);

    for(index_qu8 = 0; index_qu8 < CANTRCV_CFG_NUMBER_OF_CANTRCV; index_qu8++)
    {
# if CANTRCV_CFG_WAKEUP_BY_NODE_USED == STD_ON
        // The wakeup is checked but nothing will be done with result
        (void)CanTrcv_CheckWakeup((uint8)index_qu8);
# endif
# if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
        if(CANTRCV_TRCVTYPE[index_qu8] == CANTRCV_TRCVTYPE_TJA1145)
        {
            //  SPI_SEQ_OK,               //!< Sequence transfer complete.
            //  SPI_SEQ_PENDING,          //!< Sequence transfer pending.
            //  SPI_SEQ_FAILED,           //!< Sequence transfer has failed.
            //  SPI_SEQ_CANCELED,         //!< Sequence was canceled.
            //  SPI_SEQ_CANCEL_PENDING    //!< Cancel was requested but not yet executed.

            uint16  start_u16;
            uint16  size_u16;
            uint16  SpiPos_u16;
            uint16  n_u16;
            uint8   TrcvNo_u8;
            boolean ChangeFlag_b = FALSE;
            Spi_SequenceType        sequence;
            Spi_SeqResultType       Spi_SeqResult;
            Spi_DataType            RegVal01_o;
            Spi_DataType            RegVal22_o;
            CanTrcv_TrcvModeType    StateReadBack;

            SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[index_qu8];
            sequence    = CANTRCV_SPIARRAY_AST[SpiPos_u16].Sequence;
            TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

            Spi_SeqResult = Spi_GetSequenceResult(sequence);

            if (( Spi_SeqResult == SPI_SEQ_OK) ||
                    (Spi_SeqResult == SPI_SEQ_CANCELED) ||
                    (Spi_SeqResult == SPI_SEQ_FAILED))
            {
                if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_INIT_MASK) != 0u)
                {
                    // Only for first call of main function. In that function Spi was directly filled in CanTrcv_Init_TJA1145 with Rom-Config data
                    // in CanTrcv_Init_TJA1145 CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao is also filled with control registers
                    // Change state and clear INIT-Flag
                    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &=(uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_INIT_MASK);
                    // Possible extension here (not requested yet): Check Init Configuration if required.
                }
                else // if read-registers are valid with control registers:
                {    //   Check for wakeup
                    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &= (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_INITDATA_MASK); // Rx-Data are valid now

                    if(((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] & CANTRCV_CFG_TJA1145_SPI_CW_MASK)   != 0u) || // Reg 0x63: CW in Transceiver event status
                       ((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG4B] & CANTRCV_CFG_TJA1145_SPI_WPVS_MASK) != 0u))   // Reg 0x4B: WAKE pin status
                    {
                        CanTrcv_Prv_TJA1145_Wakeup_au8[TrcvNo_u8] = 1;   /* 0 = no wakeup; 1 = wakeup detected */
                    }
                    // Only check PON-Wakeup if configured at PN
                    if( ((CANTRCV_PNTRCV_ST[TrcvNo_u8].PnEnabled == FALSE) || (CANTRCV_PNTRCV_ST[TrcvNo_u8].PowerOnFlag == TRUE)) &&
                       ((CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG61] & CANTRCV_CFG_TJA1145_SPI_PO_MASK)   != 0u))   // Reg 0x4B: Power on status
                    {
                        CanTrcv_Prv_TJA1145_Wakeup_au8[TrcvNo_u8] = 1;   /* 0 = no wakeup; 1 = wakeup detected */
                    }

                    // Check if CanIf_ClearTrcvWufFlagIndication should be called
                    //  This is done if the request CANTRCV_TJA1145_SPI_STATE_CLEAR_WUP_MASK is already done and correct sent
                    //  (see note1 in AR SWS4.0.3 chapter 9.4)
#  if (CANTRCV_HW_PN_SUPPORT == STD_ON)
                    if(((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_CLEAR_TRCV_WUF_FLAG_INDICATION_MASK) != 0u) &&
                       ((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_CLEAR_WUP_MASK) == 0u) &&
                       (Spi_SeqResult == SPI_SEQ_OK))
                    {
                        CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &=  (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_CLEAR_TRCV_WUF_FLAG_INDICATION_MASK);
                        CanIf_ClearTrcvWufFlagIndication(TrcvNo_u8);
                    }
#  endif
                    // Read out state out of registers and store it in CanTrcv_Prv_TJA1145_State
                    RegVal01_o  = CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] & CANTRCV_CFG_TJA1145_SPI_MC_AND_MASK;
                    RegVal22_o  = CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG22] & CANTRCV_CFG_TJA1145_SPI_CTS_MASK;
                    if( RegVal01_o ==  CANTRCV_CFG_TJA1145_SPI_MC_NM_OR_MASK)
                    {   // If in mode is on, check if there is a failure to disable the CAN-communication by checking bit CTS in Reg22
                        if ( RegVal22_o != 0 )  // if transmitter is also on, than TJA1145 is really in normal mode
                        {
                            StateReadBack = CANTRCV_TRCVMODE_NORMAL;
                        }
                        else    // There was a failure somewhere which disables transmitting. It is assumed that TRCV is is standby mode
                        {
                            StateReadBack = CANTRCV_TRCVMODE_STANDBY;
                        }
                    }
                    else if ( RegVal01_o ==  CANTRCV_CFG_TJA1145_SPI_MC_SBM_OR_MASK)
                    {
                        StateReadBack = CANTRCV_TRCVMODE_STANDBY;
                    }
                    else if ( RegVal01_o ==  CANTRCV_CFG_TJA1145_SPI_MC_SM_OR_MASK)
                    {
                        StateReadBack = CANTRCV_TRCVMODE_SLEEP;
                    }
                    else
                    {   // in error case, set StateReadBack same as CanTrcv_Prv_TJA1145_State
                        StateReadBack = CanTrcv_Prv_TJA1145_State[TrcvNo_u8];
                        CANTRCV_CHECKDETTRUE_NORETURN((FALSE), TrcvNo_u8, CANTRCV_SID_MAINFUNCTION, CANTRCV_E_SPI);
                    }

#  if (CANTRCV_CFG_RB_INDICATION_BEHAVIOUR != CANTRCV_INDICATION_IMMEDIATELY)
                    // Send async mode indication if read back state is same as requested state
                    // Com-Stack does not request sleep state, so it is no problem if this indication is never sent
                    if(((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_MODE_INDICATION_MASK) != 0u) &&
                        (StateReadBack == CanTrcv_Prv_TJA1145_ReqState[TrcvNo_u8]))
                    {
                        CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &=  (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_MODE_INDICATION_MASK);
                        CanIf_TrcvModeIndication((uint8)index_qu8, StateReadBack);
                    }
#  endif
                    // The read state if different than expected state.
                    if(StateReadBack != CanTrcv_Prv_TJA1145_State[TrcvNo_u8])
                    {
                        CanTrcv_Prv_TJA1145_State[TrcvNo_u8] = StateReadBack;
                    }
                }

                if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_CLEAR_WUP_MASK) != 0u)  // Check if request is set in CanTrcv_SetWakeupMode_TJA1145
                {
                    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &=  (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_CLEAR_WUP_MASK);
                    // Clear WakePinEvent
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG60] |= CANTRCV_CFG_TJA1145_SPI_WPE_MASK;
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG60] &= (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    // Clear PowerOn event
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG61] |= CANTRCV_CFG_TJA1145_SPI_PO_MASK;
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG61] &= (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    // Clear CAN wake-up event detected   CW
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] |= CANTRCV_CFG_TJA1145_SPI_CW_MASK;
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] &= (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    // Clear WAKE pin event status register WPF + WPR
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG64] |= CANTRCV_CFG_TJA1145_SPI_WPR_MASK + CANTRCV_CFG_TJA1145_SPI_WPF_MASK;
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG64] &= (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    // Clear stored wakeup
                    CanTrcv_Prv_TJA1145_Wakeup_au8[TrcvNo_u8] = 0; /* 0: no wakeup; 1=wakeup detected */
                    ChangeFlag_b = TRUE;
                }

                if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_CLEAR_TIMEOUT_MASK) != 0u) // Check if request is set in CanTrcv_ClearTrcvTimeoutFlag
                {
                    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &=  (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_CLEAR_TIMEOUT_MASK);
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] |= CANTRCV_CFG_TJA1145_SPI_CBS_MASK;
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] &= (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    ChangeFlag_b = TRUE;
                }

                if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_CLEAR_PNACTIVATE_MASK) != 0u)   // Check if request is set in CanTrcv_SetPNActivationState
                {   // CPNC =0 = disable CAN selective wake-up
                    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &= (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_CLEAR_PNACTIVATE_MASK);
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20]   &=  (Spi_DataType)~(CANTRCV_CFG_TJA1145_READ_ONLY_MASK + CANTRCV_CFG_TJA1145_SPI_CPNC_MASK);
                    ChangeFlag_b = TRUE;
                }
                if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_SET_PNACTIVATE_MASK) != 0u) // Check if request is set in CanTrcv_SetPNActivationState
                {
                    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &=  (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_SET_PNACTIVATE_MASK);
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20]   |=  CANTRCV_CFG_TJA1145_SPI_CPNC_MASK;
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20]   &=  (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    ChangeFlag_b = TRUE;
                }

                // Write registers to set state if requested
                if((CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] & CANTRCV_TJA1145_SPI_STATE_SETOPMODE) != 0u)

                {
                    CanTrcv_Prv_TJA1145_SpiState[TrcvNo_u8] &= (uint16)~((uint16)CANTRCV_TJA1145_SPI_STATE_SETOPMODE);

                    switch (CanTrcv_Prv_TJA1145_ReqState[TrcvNo_u8])
                    {
                        case CANTRCV_TRCVMODE_NORMAL:
                        {
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] &= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_MC_NM_AND_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] |= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_MC_NM_OR_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20] &= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_CMC_NM_AND_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20] |= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_CMC_NM_OR_MASK;
                        }
                        break;
                        case CANTRCV_TRCVMODE_SLEEP:
                        {
                            // clear outstanding error and statusbits
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG60] = (Spi_DataType)0xC00D;   // write 1 = clear bits for Reg60
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG61] = (Spi_DataType)0xC216;   // write 1 = clear bits for Reg61
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG63] = (Spi_DataType)0xC633;   // write 1 = clear bits for Reg63
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG64] = (Spi_DataType)0xC803;   // write 1 = clear bits for Reg64

                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] &= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_MC_SM_AND_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] |= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_MC_SM_OR_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20] &= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_CMC_SM_AND_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20] |= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_CMC_SM_OR_MASK;
                        }
                        break;
                        case CANTRCV_TRCVMODE_STANDBY:
                        {
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] &= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_MC_SBM_AND_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG01] |= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_MC_SBM_OR_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20] &= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_CMC_SBM_AND_MASK;
                            CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG20] |= (Spi_DataType)CANTRCV_CFG_TJA1145_SPI_CMC_SBM_OR_MASK;
                        }
                        break;
                        default:
                        {
                            CANTRCV_CHECKDET_NORETURN(TrcvNo_u8, CANTRCV_SID_MAINFUNCTION, 0);
                        }
                        break;
                    }
                    ChangeFlag_b = TRUE;
                }

                // Nothing changed -> nothing to write
                // Set all "ReadOnlybits"
                if (ChangeFlag_b == FALSE)
                {
                    for(n_u16 = 0; n_u16 < CANTRCV_CFG_TJA1145_SPI_CTRL_RW_MAX; n_u16++)
                    {
                        CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][n_u16] |= (Spi_DataType)CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    }
                }
                else
                {
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG0A_A] &= (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                    CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][CANTRCV_CFG_TJA1145_SPI_REG0A_E] &= (Spi_DataType)~CANTRCV_CFG_TJA1145_READ_ONLY_MASK;
                }

                SpiPos_u16 = CANTRCV_CFG_SPIPOS_AU8[index_qu8];
                start_u16 =  CANTRCV_SPIARRAY_AST[SpiPos_u16].ControlStartPos;
                size_u16  =  CANTRCV_SPIARRAY_AST[SpiPos_u16].ControlEndPos - start_u16;

                // Prepare to read Registers
#if CANTRCV_SPI_EXTERNBUFFER == STD_ON
                if(E_OK != Spi_SetupEB(CANTRCV_SPIARRAY_AST[SpiPos_u16].Channel,    // generated by SPI
                            &CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][0],     // points to RAM-Tx buffer
                            &CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][0],     // points to RAM-Rx buffer
                            size_u16 ))
                {
                    CANTRCV_CHECKDET_NORETURN(TrcvNo_u8 , CANTRCV_SID_MAINFUNCTION, CANTRCV_E_SPI);
                }
#else
                if(E_OK != Spi_ReadIB(CANTRCV_SPIARRAY_AST[SpiPos_u16].Channel,  &CanTrcv_Prv_TJA1145_SpiCtrlRxBuf_ao[TrcvNo_u8][0]))
                {
                    CANTRCV_CHECKDET_NORETURN(TrcvNo_u8 , CANTRCV_SID_MAINFUNCTION, CANTRCV_E_SPI);
                }

                if(E_OK != Spi_WriteIB(CANTRCV_SPIARRAY_AST[SpiPos_u16].Channel, &CanTrcv_Prv_TJA1145_SpiCtrlTxBuf_ao[TrcvNo_u8][0]))
                {
                    CANTRCV_CHECKDET_NORETURN(TrcvNo_u8 , CANTRCV_SID_MAINFUNCTION, CANTRCV_E_SPI);
                }

#endif
                if ( CANTRCV_SPI_TRANSMIT(sequence ) != E_OK)
                {
                    CANTRCV_CHECKDET_NORETURN((uint8)index_qu8 , CANTRCV_SID_MAINFUNCTION, CANTRCV_E_SPI);
                }
            }
            else
            {
                // SPI Communication fails
                CANTRCV_CHECKDET_NORETURN((uint8)index_qu8 , CANTRCV_SID_MAINFUNCTION, CANTRCV_E_PARAM_TRCV_WRONG_CONF);
            }
        }
# endif // CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
    }
}
#endif

/**
 ***************************************************************************************************
 * \moduledescription
 * Reads the transceiver diagnostic status periodically and sets product/development accordingly
 *
 *
 *
 * \param   -
 * \arg     -
 * \return  -
 * \see
 * \note    // not used in current impl.
 ***************************************************************************************************
 */
#if (CANTRCV_HW_PN_SUPPORT == STD_ON)
# if (CANTRCV_CFG_BUS_ERR_FLAG_GENERAL == STD_ON)
FUNC (void, CANTRCV_CODE) CanTrcv_MainFunctionDiagnostics( void )
{
    uint8_least index_qu8;
    uint16      SpiPos_u16;

    CANTRCV_CHECKDETTRUE_RETURN_NOVAL((CanTrcv_Prv_InitState_b == TRUE), 0, CANTRCV_SID_MAINFUNCTIONDIAGNOSTICS, CANTRCV_E_UNINIT);

    for(index_qu8 = 0; index_qu8 < CANTRCV_CFG_NUMBER_OF_CANTRCV; index_qu8++)
    {
        if(CANTRCV_TRCVTYPE[index_qu8] == CANTRCV_TRCVTYPE_TJA1145)
        {
            uint8   TrcvNo_u8;

            SpiPos_u16  = CANTRCV_CFG_SPIPOS_AU8[index_qu8];
            TrcvNo_u8   = CANTRCV_SPIARRAY_AST[SpiPos_u16].No;

            if( CANTRCV_PNTRCV_ST[TrcvNo_u8].BusErrFlag == TRUE)
            {
                // Do something. To be specified!
            }
        }
    }
    return;
}
# endif
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 * function to read out error bits of CY327
 *
 *
 *
 * \param   -
 * \arg     -
 * \return  -
 * \see
 * \note
 ***************************************************************************************************
 */
#if CANTRCV_CFG_CY327_USED == STD_ON
FUNC(Std_ReturnType, CANTRCV_CODE) CanTrcv_Rb_GetError(P2VAR(uint32, AUTOMATIC, CANTRCV_APPL_DATA) Error_pu32)
{
    /* MR12 RULE 10.3 VIOLATION: type boolean compared with FALSE. This should always be ok */
    CANTRCV_CHECKDETTRUE_RETURN((CanTrcv_Prv_InitState_b == TRUE), 0, CANTRCV_SID_RB_GETERROR, CANTRCV_E_UNINIT);
    CANTRCV_CHECKDETTRUE_RETURN((Error_pu32 != NULL_PTR),
                                  0, CANTRCV_SID_RB_GETERROR, CANTRCV_E_PARAM_POINTER);

    return( rba_IoExtCy327_CanTrcvGetError( Error_pu32 ));
}
#endif
#endif  // CANTRCV_CFG_CONFIGURED

/*<BASDKey>
 **********************************************************************************************************************
* $History___:
* 
* AR40.18.0.3; 0     25.09.2015 SUJ1SI
*   update
* 
* AR40.18.0.2; 0     18.09.2015 SUJ1SI
*   CSCRM00983749 [ComStd][CanTrcv] TJA1145 startup may not work correct
*   CSCRM00983727 [ComStd][CanTrcv][FrTrcv] Forwarding Errors due to SPI 
*   dependency by usage of NON-SPI Transceiver
* 
* AR40.18.0.1; 1     11.08.2015 SUJ1SI
*   no change
* 
* AR40.18.0.1; 0     27.07.2015 SUJ1SI
*   update local variable name
* 
* AR40.18.0.0; 1     16.07.2015 SUJ1SI
*   Checkout after review finding
* 
* AR40.18.0.0; 0     06.07.2015 SUJ1SI
*   update according CSCRM and review
* 
* AR40.17.1.2; 0     27.05.2015 SUJ1SI
*   -
* 
* AR40.17.1.0; 1     04.05.2015 SUJ1SI
*   update for SPI
* 
* AR40.17.1.0; 0     24.04.2015 SUJ1SI
*   see CSCRM
* 
* AR40.17.0.0; 0     01.04.2015 SUJ1SI
*   Review, PB, errata
* 
* $
**********************************************************************************************************************
</BASDKey>*/
