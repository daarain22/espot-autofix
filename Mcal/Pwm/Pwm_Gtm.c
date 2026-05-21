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

//- Includes ------------------------------------------------------------------

#include "Pwm.h"
//#include "epmhcrs_interface_pub.h"

#if ((defined PWM_CFG_HW_GTM_USED) && (PWM_CFG_HW_GTM_USED == STD_ON))

// Include private PWM header (microcontroller hardware specific PWM
// driver etc.)
# include "Pwm_Prv.h"
# include "rba_Gtm.h"


// ARREF: PWM075
# include "SchM_Pwm.h"

# define PWM_GTM_DEBUG_ON 0

# if (PWM_GTM_DEBUG_ON > 0)
// Mcu_Rb_WaitNop()  for debugging purpose
#  include "Mcu.h"
# endif

//#include "rba_IoMcuDio.h"

//- Macros --------------------------------------------------------------------

// OUTEN/UPEN/FUPD/ENDIS CTRL: Enable = 2, read back as 3, Disable = 1, read back as 0
# define PWM_RB_GTMREG_ENABLE  (2u)
# define PWM_RB_GTMREG_DISABLE (1u)

// 64 bit integer data types
typedef unsigned long long Pwm_uint64;

# define  PWM_START_SEC_VAR_CLEARED_32
# include PWM_MEMMAP_H
const Pwm_ConfigType* Pwm_GtmUsedConfig_pcst = NULL_PTR; // used in Pwm_Irq.c also
# define  PWM_STOP_SEC_VAR_CLEARED_32
# include PWM_MEMMAP_H

# if (PWM_GTM_DEBUG_ON > 0)

struct Pwm_Test_Type{
 uint32 CN0;
 uint32 SR0;
 uint32 SR1;
 uint32 CM0;
 uint32 CM1;
 uint32 Level;
};

#  define PWM_SETDUTY_ARRAY_SIZE 10u
#  define PWM_SNAPCALL_ARRAY_SIZE 11u

#  define  PWM_START_SEC_VAR_CLEARED_32
#  include PWM_MEMMAP_H
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_test_not0_ctr=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_test_not100_ctr=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
struct Pwm_Test_Type Pwm_Test_Struct[2];

/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
extern volatile uint32 Pwm_EpmNext720_u32;

static volatile uint32 Pwm_EpmTbu1_u32;
//static volatile uint32 Pwm_EpmCN0alt_u32;
static volatile uint32 Pwm_NextEdge_u32;
//static volatile sint32 Pwm_EpmCN0diff_s32;

/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_SetDuty_au32[PWM_SETDUTY_ARRAY_SIZE]={0};
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_SetDistance_au32[PWM_SETDUTY_ARRAY_SIZE]={0};
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_SetDuty_cnt=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
uint32  Pwm_SnapMaxReadGtmCnt_u32=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_SnapCntNewVal_u32=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_SnapCntFirstPer_u32=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_SnapCntSecPer_u32=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_SnapCntThirdPer_u32=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
uint32 Pwm_SnapCallDistance_u32[PWM_SNAPCALL_ARRAY_SIZE] = {0};
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
uint32 Pwm_SnapCallTBU0_u32[PWM_SNAPCALL_ARRAY_SIZE] = {0};
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
uint32 Pwm_SnapSecPeriod_u32[PWM_SNAPCALL_ARRAY_SIZE] = {0};
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
uint32 Pwm_SnapCallDistanceCnt=0;

#  define  PWM_STOP_SEC_VAR_CLEARED_32
#  include PWM_MEMMAP_H

# endif

//static uint32 Pwm_Api_RuntimeNS_u32;
//static uint32 Pwm_Api_MaxRuntimeNS_u32;
//static uint32 tiGtmTBU0_Trig_u32;
//static uint32 tiGtmTBU0_TrigDelta_u32;
//static uint32 tiGtmTBU0_TrigOld_u32;

# define  PWM_START_SEC_CODE
# include PWM_MEMMAP_H

// ---------------------------------------
//! \brief PWM driver initialization
//!
//! This function initializes all internal variables and the PWM structure of the
//! microcontroller according to the parameters specified in ConfigPtr_pcst.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \param ConfigPtr_pcst [in]: Pointer to PWM driver configuration set
//!
//! \return void
//!
//! \pre N/A
//!
//! \post PWM driver settings are initialized.
//!
//! See rba_Pwm_xxx_Init for low level driver specific notes!
//!
//! ARREF: PWM007, PWM009, PWM046, PWM051, PWM052, PWM062, PWM064, PWM095, PWM117, PWM118, PWM120 \n
//! ARREF: AR 4.0 PWM009a, PWM009b, PWM009c, PWM120a, PWM120b
// ---------------------------------------
void Pwm_GtmInit( const Pwm_ConfigType* ConfigPtr_pcst )
{
    const Pwm_Prv_ChannelConfig_tst*    SignalTab_pcst;
    const Pwm_Prv_GtmChannelConfig_tst* SignalTabGtm_pcst;
    Pwm_ChannelType SignalNumberMax_uo;
    Pwm_ChannelType SignalNumber_uo;
    uint32 tiGtmTBU0_u32;  // TBU0 [26..0], 50ns, max = 6.71s  for runtime measurement
    uint8  GtmUnit_u8;
    uint8  GtmChannel_u8;
    uint8  GtmTgc_u8;

# if (PWM_CFG_PRECOMPILE_SUPPORT == STD_ON)
    if (ConfigPtr_pcst == NULL_PTR)
    {
        Pwm_GtmUsedConfig_pcst = &Pwm_Cfg_ConfigInit_cst;
    }
    else
# endif // PWM_CFG_PRECOMPILE_SUPPORT
    {
        Pwm_GtmUsedConfig_pcst = ConfigPtr_pcst;
    }

    SignalNumberMax_uo = ConfigPtr_pcst->Pwm_Cfg_NumberOfChannels_uo;
    // Get channel configuration of Gtm features
    SignalTabGtm_pcst   = ConfigPtr_pcst->Pwm_Cfg_GtmChannel_cpcst;
    tiGtmTBU0_u32 = GTM.TBU_CH0_BASE; // timestamp for period activation

    // first for-loop for start preparation
    for (SignalNumber_uo=0; SignalNumber_uo < SignalNumberMax_uo; SignalNumber_uo++ )
    {
        if ( (SignalTabGtm_pcst[SignalNumber_uo].Pwm_Cfg_TimerFeature_cen == GTM_TOM) )
        {
            // get TOM and channel number for direct access
            if (rba_Gtm_GetTomIdx(SignalTabGtm_pcst[SignalNumber_uo].Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, &GtmUnit_u8, &GtmChannel_u8) == E_OK)
            {
                // calculate TGC register index (0 = TOM0...7; 1 = TOM8...15)
                GtmTgc_u8 = (uint8)(0x1u & (GtmChannel_u8 >> 3u));

                // enable output pin (with !Polarity)
                // OUTEN_STAT = |  0  | OUTEN |
                GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].OUTEN_STAT = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmChannel_u8 % 8u) << 1u);

                // if StartOffset is enabled for signal number,
                // bit coded signal flag for valid numbers 0...31, script will abort for >31
                if ( (ConfigPtr_pcst->Pwm_Cfg_StartOffsetEnable_u32 & ((uint32)1 << SignalNumber_uo)) != 0u)
                {
                    // without update trigger the clock setting will not be taken over, FX_CLK0 would be used,
                    // prepare a force update
                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].FUPD_CTRL = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmChannel_u8 % 8u) << 1u);

                    // HOST_TRIG = 1, execute force update per signal
                    // if next signal is controlled by same GLB_CTRL it will be no problem because call distance of (HOST_TRIG = 1) is about 1us
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].GLB_CTRL = (uint32)1 << RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG_POS;

                    //tiGtmTBU0_Trig_u32 = GTM.TBU_CH0_BASE;
                    //tiGtmTBU0_TrigDelta_u32 = (tiGtmTBU0_Trig_u32 - tiGtmTBU0_TrigOld_u32) & 0x7ffffff;
                    //tiGtmTBU0_TrigOld_u32 = tiGtmTBU0_Trig_u32;

                    // reset FUPD after channel enable or it will be ON for rest of driving cycle and used by other triggers ?
                }

                // Special handling of shifted channels with GtmUnit_u8 overlap only, like Master TOM0_15, Slave TOM1_0
                SignalTab_pcst = &(ConfigPtr_pcst->Pwm_Cfg_Channels_cpcst)[SignalNumber_uo];
                if (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR)
                {
                    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst;
                    uint8 SlaveShiftChanNum_u8;
                    uint8 SlaveChanCnt_u8;
                    rba_Gtm_TomId_ten SlaveShift_TomIdx_en;

                    SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
                    SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;

                    for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                    {
                        // get rba_Gtm signal name for function call
                        SlaveShift_TomIdx_en =  (&(ConfigPtr_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;

                        // Slave channels configured as ShiftManualStart begin with Stop status
                        if (SlaveShiftChannels_pst[SlaveChanCnt_u8].manual_start)
                        {
                            Pwm_PBcfg_ChannelBuffer_ast[SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id].ChanStop = TRUE;
                        }

                        if (rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmUnit_u8, &GtmChannel_u8) == E_OK)
                        {
                            // Special handling of shifted channels with GtmUnit_u8 overlap only, like Master TOM0_15, Slave TOM1_0
                            if (GtmChannel_u8 == 0)  // slave channel (A)TOMx_Ch0 found ?
                            {
                                // workaround for GtmUnit_u8 overlap only, like Master TOM0_15, Slave TOM1_0
                                // does not work for more than one SlaveShiftChanNum_u8, because only one INT_TRIG per TGC makes sense

                                // calculate TGC register index (0 = TOM0...7; 1 = TOM8...15)
                                GtmTgc_u8 = (uint8)(0x1u & (GtmChannel_u8 >> 3u));

                                // new mode shifted period, slave provides TRIG event (unfortunately for whole timer group)
                                // by INT_TRIG to be used to update CMx by FUPD of slave (one CLK-tick delay)
                                // INT_TRIG = |  0  | INT_TRIG |
                                GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].INT_TRIG  = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmChannel_u8 % 8u) << 1u);
                                // FUPD_CTRL = | RSTCN0 | FUPD |
                                GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].FUPD_CTRL = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmChannel_u8 % 8u) << 1u);
                            }
                        }
                        // copy runtime values into buffer
                        Pwm_PBcfg_ChannelBuffer_ast[SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id].master_id    = SignalNumber_uo;
                        Pwm_PBcfg_ChannelBuffer_ast[SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id].slave_offset = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                    }
                }
            }
        }
        else if ( (SignalTabGtm_pcst[SignalNumber_uo].Pwm_Cfg_TimerFeature_cen == GTM_ATOM) )
        {
            // get ATOM and channel number for direct access
            if (rba_Gtm_GetAtomIdx(SignalTabGtm_pcst[SignalNumber_uo].Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8) == E_OK)
            {
                // enable output pin (with !Polarity)
                // OUTEN_STAT = |  0  | OUTEN |
                GTM.ATOM[GtmUnit_u8].AGC.OUTEN_STAT = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmChannel_u8 << 1u);

                // if StartOffset is enabled for signal number,
                // bit coded signal flag for valid numbers 0...31, script will abort for >31
                if ( (ConfigPtr_pcst->Pwm_Cfg_StartOffsetEnable_u32 & ((uint32)1 << SignalNumber_uo)) != 0u)
                {
                    // without update trigger the clock setting will not be taken over, clock f_gtm = 100MHz would be used
                    // prepare a force update
                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.ATOM[GtmUnit_u8].AGC.FUPD_CTRL = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmChannel_u8 << 1u);

                    // HOST_TRIG = 1, execute force update per signal
                    // if next signal is controlled by same GLB_CTRL it will be no problem because call distance of (HOST_TRIG = 1) is about 1us
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = (uint32)1 << RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_POS;

                    // reset FUPD after channel enable or it will be ON for rest of driving cycle and used by other triggers ?
                }

                // Special handling of shifted channels with GtmUnit_u8 overlap only, like Master ATOM0_7, Slave ATOM1_0
                SignalTab_pcst = &(ConfigPtr_pcst->Pwm_Cfg_Channels_cpcst)[SignalNumber_uo];
                if (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR)
                {
                    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst;
                    uint8 SlaveShiftChanNum_u8;
                    uint8 SlaveChanCnt_u8;
                    rba_Gtm_AtomId_ten SlaveShift_AtomIdx_en;

                    SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
                    SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;

                    for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                    {
                        // get rba_Gtm signal name for function call
                        SlaveShift_AtomIdx_en =  (&(ConfigPtr_pcst->Pwm_Cfg_GtmChannel_cpcst)
                                               [SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;

                        // Slave channels configured as ShiftManualStart begin with Stop status
                        if (SlaveShiftChannels_pst[SlaveChanCnt_u8].manual_start)
                        {
                            Pwm_PBcfg_ChannelBuffer_ast[SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id].ChanStop = TRUE;
                        }

                        if (rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmUnit_u8, &GtmChannel_u8) == E_OK)
                        {
                            // Special handling of shifted channels with GtmUnit_u8 overlap only, like Master ATOM0_7, Slave ATOM1_0
                            if (GtmChannel_u8 == 0)  // slave channel (A)TOMx_Ch0 found ?
                            {
                                // workaround for GtmUnit_u8 overlap only, like Master ATOM0_7, Slave ATOM1_0
                                // does not work for more than one SlaveShiftChanNum_u8, because only one INT_TRIG per TGC makes sense

                                // new mode shifted period, slave provides TRIG event (unfortunately for whole timer group)
                                // by INT_TRIG to be used to update CMx by FUPD of slave (one CLK-tick delay)
                                // INT_TRIG = |  0  | INT_TRIG |
                                GTM.ATOM[GtmUnit_u8].AGC.INT_TRIG  = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmChannel_u8 << 1u);
                                // FUPD_CTRL = | RSTCN0 | FUPD |
                                GTM.ATOM[GtmUnit_u8].AGC.FUPD_CTRL = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmChannel_u8 << 1u);
                            }
                        }
                        // copy runtime values into buffer
                        Pwm_PBcfg_ChannelBuffer_ast[SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id].master_id    = SignalNumber_uo;
                        Pwm_PBcfg_ChannelBuffer_ast[SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id].slave_offset = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                    }
                }
            }
        }
        else
        {
            // other timer cells are not supported
        }
        // Get channel configuration
        SignalTab_pcst = &(ConfigPtr_pcst->Pwm_Cfg_Channels_cpcst)[SignalNumber_uo];
        // fill working buffer with config values
        Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].period = SignalTab_pcst->Pwm_Cfg_DefaultPeriodValue_cuo;
        Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].pulse  = SignalTab_pcst->Pwm_Cfg_DefaultDutyCycleValue_cu16;
        Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].tb0_new_sr = tiGtmTBU0_u32;
        // immediate start of period output means delta=0
        // Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].next_period_distance = 0; // default value
    }


    // second for-loop for start execution
    // runtime for each signal is about 400ns,
    // so even an offset=0 of multiple signals will generate a 400ns delay between two consecutive signals
    for (SignalNumber_uo=0; SignalNumber_uo < SignalNumberMax_uo; SignalNumber_uo++ )
    {
        if ( (SignalTabGtm_pcst[SignalNumber_uo].Pwm_Cfg_TimerFeature_cen == GTM_TOM) )
        {
            // get TOM and channel number for direct access
            if (rba_Gtm_GetTomIdx(SignalTabGtm_pcst[SignalNumber_uo].Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, &GtmUnit_u8, &GtmChannel_u8) == E_OK)
            {
                // calculate TGC register index (0 = TOM0...7; 1 = TOM8...15)
                GtmTgc_u8 = (uint8)(0x1u & (GtmChannel_u8 >> 3u));
                // if StartOffset is enabled for signal number,
                // bit coded signal flag for valid numbers 0...31, script will abort for >31
                if ( (ConfigPtr_pcst->Pwm_Cfg_StartOffsetEnable_u32 & ((uint32)1 << SignalNumber_uo)) != 0u)
                {
                    // force update filled SRx and CMx with StartOffset value, load configured period and pulse now into SRx
                    // to be enabled after StartOffset period event
                    // UPEN was set generally by rba_Gtm_Init()
                    GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].period;
                    GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].pulse;

                    // enable timer cell, CN0 starts running
                    // passive level for first whole period (CM0) output, because there is no start pulse (CM1) event if CN0 starts counting at 0
                    // ENDIS_STAT = |   0   | ENDIS |
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].ENDIS_STAT = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmChannel_u8 % 8u) << 1u);
                    // reset FUPD for StartOffset afterwards or it will be ON for rest of driving cycle and used by other triggers ?
                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].FUPD_CTRL = (uint32)(PWM_RB_GTMREG_DISABLE) << (((uint32)GtmChannel_u8 % 8u) << 1u);
                }
                else if (Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].ChanStop == FALSE)
                {
                    // enable timer cell, CN0 starts running
                    // passive level for first whole period (CM0) output, because there is no start pulse (CM1) event if CN0 starts counting at 0
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].ENDIS_STAT = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmChannel_u8 % 8u) << 1u);
                    // leave FUPD as it is (default: disabled, or for slave shift GtmUnit_u8 overlap: enabled)
                }
                else
                {
                    // Slave shift channel as ManualStart==TRUE is not enabled,
                    // there shall be no pulse or period event for ChanStop==TRUE (avoid ADC trigger)
                }
                // TOM does not support angle signal
           }
        }
        else if ( (SignalTabGtm_pcst[SignalNumber_uo].Pwm_Cfg_TimerFeature_cen == GTM_ATOM) )
        {
            // get ATOM and channel number for direct access
            if (rba_Gtm_GetAtomIdx(SignalTabGtm_pcst[SignalNumber_uo].Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8) == E_OK)
            {
                // if StartOffset is enabled for signal number,
                // bit coded signal flag for valid numbers 0...31, script will abort for >31
                if ( (ConfigPtr_pcst->Pwm_Cfg_StartOffsetEnable_u32 & ((uint32)1 << SignalNumber_uo)) != 0u)
                {
                    // force update filled SRx and CMx with StartOffset value, load configured period and pulse now into SRx
                    // to be enabled after StartOffset period event
                    // UPEN was set generally by rba_Gtm_Init()
                    GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].period;
                    GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].pulse;

                    // enable timer cell, CN0 starts running
                    // passive level for first whole period (CM0) output, because there is no start pulse (CM1) event if CN0 starts counting at 0
                    // ENDIS_STAT = |   0   | ENDIS |
                    GTM.ATOM[GtmUnit_u8].AGC.ENDIS_STAT = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmChannel_u8 << 1u);
                    // reset FUPD for StartOffset afterwards or it will be ON for rest of driving cycle and used by other triggers ?
                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.ATOM[GtmUnit_u8].AGC.FUPD_CTRL = (uint32)(PWM_RB_GTMREG_DISABLE) << ((uint32)GtmChannel_u8 << 1u);
                }
                else if (Pwm_PBcfg_ChannelBuffer_ast[SignalNumber_uo].ChanStop == FALSE)
                {
                    // enable timer cell, CN0 starts running
                    // passive level for first whole period (CM0) output, because there is no start pulse (CM1) event if CN0 starts counting at 0
                    GTM.ATOM[GtmUnit_u8].AGC.ENDIS_STAT = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmChannel_u8 << 1u);
                    // leave FUPD as it is (default: disabled, or for slave shift GtmUnit_u8 overlap: enabled)
                }
                else
                {
                    // Slave shift channel as ManualStart==TRUE is not enabled,
                    // there shall be no pulse or period event for ChanStop==TRUE (avoid ADC trigger)
                }
            }
        }
        else
        {
            // other timer cells are not supported
        }
    }
}


// ---------------------------------------
//! \brief PWM driver de-initialization
//!
//! This function de-initializes the PWM driver. It sets the PWM output signals to
//! idle state and disables the PWM interrupts and PWM signal edge notifications.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \return void
//!
//! \pre
//!
//! \post PWM driver settings are de-initialized.
//!
//! See rba_Pwm_xxx_DeInit for low level driver specific notes!
//!
//! ARREF: PWM096, PWM010, PWM011, PWM012, PWM051, PWM064, PWM080, PWM117, PWM051 \n
//! ARREF: AR 4.0 PWM080a, PWM080b, PWM051a, PWM051b, PWM051c
// ---------------------------------------
void Pwm_GtmDeInit( void )
{
}


// ---------------------------------------
//! \brief PWM channel duty cycle setting
//!
//! This function sets the duty cycle of a PWM channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param DutyCycle_u16 [in]:     PWM duty cycle value (0x0000 for 0% ... 0x8000 for 100%)
//!
//! \return void
//!
//! \pre
//!
//! \post PWM duty cycle setting has changed for the respective channel.
//!
// ---------------------------------------
void Pwm_GtmSetDutyCycle( Pwm_ChannelType ChannelNumber_uo, uint16 DutyCycle_u16 )
{
   uint32 tiPeriod_u32;

   // limitation to 16bit (TOM) or 24bit (ATOM) was done before buffer write
   tiPeriod_u32 = Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].period;
   // refresh period or period change once for component init still needed ?

   Pwm_GtmSetPeriodAndDuty( ChannelNumber_uo, tiPeriod_u32, DutyCycle_u16 );
}

// ---------------------------------------
//! \brief PWM channel period and duty cycle setting
//!
//! This function sets the period and the duty cycle of a PWM channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param Period_uo [in]:        Period_uo of the PWM signal [ticks]
//! \param DutyCycle_u16 [in]:    PWM duty cycle value (0x0000 for 0% ... 0x8000 for 100%)
//!
//! \return void
//!
//! \pre
//!
//! \post PWM period and duty cycle setting changed for the respective channel.
//!
// ---------------------------------------
void Pwm_GtmTomSetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, uint32 tiPeriod_u32, uint16 DutyCycle_u16 )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    const Pwm_Prv_ChannelConfig_tst*     SignalTab_pcst;
    Pwm_ChannelBufferType_tst* SignalBuffer_pst;
 # if (PWM_GTM_DEBUG_ON > 0)
    Pwm_OutputStateType        Pwm_Polarity;
    uint32                     Pwm_Dummy_u32;
 # endif
    uint32                     tiPulse_u32=0;
    uint32                     tiOffset_u32=0;
    uint32                     GtmGlobCtrlMstr_Enable_u32;      //
    uint32                     GtmGlobCtrlSlv_Enable_u32;      //
    uint8                      GtmUnit_u8;
    uint8                      GtmChannel_u8;
    uint8                      GtmTgcMaster_u8;
    uint8                      GtmTgcSlave_u8;
    boolean                    MasterShiftChannel_b = FALSE;
    uint8                      SlaveShiftChanNum_u8 = 0;
    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst = NULL_PTR;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    // Get channel configuration
    SignalTab_pcst =    &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo];

    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    if (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR)
    {
        MasterShiftChannel_b = TRUE;
        SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
        SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;
    }

    if (rba_Gtm_GetTomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
    {
        uint8  GtmSlaveUnit_u8 = GtmUnit_u8;    // in case of single master channel without slave

        if (tiPeriod_u32 > 0xFFFEuL)  // 16bit limitation TOM (ticks)
        {
            tiPeriod_u32 = 0xFFFEuL;  // but reserve value 0xFFFF for non-reachable shift-slave pulse end event (= 0% or 100%)
        }

        // special handling for 100%
        if (DutyCycle_u16 < 0x8000u)
        {
             // ((DC * Per) + 0.5 ) / 100%  // max value = 0x7FFEC001/0x8000 = 0xFFFD
             tiPulse_u32 = (uint32)((( (uint32)DutyCycle_u16 * tiPeriod_u32)) + (uint32)0x4000) >> 15u;
        }
        else
        {
            // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
            // both pulse and period event/ISR on period boundary
            // tiPulse_u32 = tiPeriod_u32 +1;
            // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
            // workaround: set pulse = period for 100%
            // generates both pulse and period event/ISR on period boundary
            tiPulse_u32 = tiPeriod_u32;
        }

        // calculate TGC register index for UPEN_CTRL (0 = TOM0...7; 1 = TOM8...15)
        GtmTgcMaster_u8 = (uint8)(0x1u & (GtmChannel_u8 >> 3u));
        GtmTgcSlave_u8  = GtmTgcMaster_u8;    // in case of single master channel without slave


# if (PWM_GTM_DEBUG_ON > 0)
         Pwm_Test_Struct[0].CN0 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
         Pwm_Test_Struct[0].SR0 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR0;
         Pwm_Test_Struct[0].SR1 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR1;
         Pwm_Test_Struct[0].CM0 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
         Pwm_Test_Struct[0].CM1 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
         Pwm_Test_Struct[0].Level = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].STAT;
# endif

         //  UPEN_CTRL[z] = False
         //  Write SR0, SR1 and CLK_SRC_SR
         //  UPEN_CTRL[z] = True

         // UPEN = Disable
         GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);

         SignalBuffer_pst->period_old = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
         SignalBuffer_pst->pulse_old  = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
         SignalBuffer_pst->next_period_distance = SignalBuffer_pst->period_old - GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
         SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]

# if (PWM_GTM_DEBUG_ON > 0)
         Pwm_SetDistance_au32[Pwm_SetDuty_cnt] = SignalBuffer_pst->next_period_distance;
         Pwm_SetDuty_au32[Pwm_SetDuty_cnt] = SignalBuffer_pst->tb0_new_sr; // [50ns]
# endif

         GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
         GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register

         // collect all Enable bits for simultaneous setting
         GtmGlobCtrlMstr_Enable_u32 = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);
         GtmGlobCtrlSlv_Enable_u32  = 0;     // default: no slave, write of 0 does nothing

         if (MasterShiftChannel_b)
         {
             uint8  SlaveChanCnt_u8;
             uint8  GtmSlaveChannel_u8;
             uint32 SlaveShift_Id_u32;
             rba_Gtm_TomId_ten SlaveShift_TomIdx_en;

             for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
             {
                 SlaveShift_Id_u32    = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                 SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];  // get slave buffer structure from global array
                 // update slave values only if (Class == MASTER_FOLLOWER) and channel is not stopped
                 if (((&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[SlaveShift_Id_u32])->Pwm_Cfg_ChannelClassValue_cen == PWM_RB_SHIFTED_MASTER_FOLLOWER)
                     && (SignalBuffer_pst->ChanStop == FALSE))
                 {
                     tiOffset_u32         = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                     SlaveShift_TomIdx_en =  (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;
                     if (rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                     {
                         GtmTgcSlave_u8 = (uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u));
                         if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
                         {
                             // collect all Enable bits for simultaneous setting in Master TGC
                             GtmGlobCtrlMstr_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                         }
                         else
                         {
                             // Master / Slave in different TGC: TomX_ch7, TomX_ch8 or TomX_ch15, TomX+1_ch0
                             // collect all Enable bits for simultaneous setting in Slave TGC
                             GtmGlobCtrlSlv_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                         }
                         // UPEN = Disable
                         GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL
                            = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);

                         if (tiPulse_u32 == 0u)
                         {
                             // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                             GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFF; // write offset as period shadow register
                             GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                         }
                         else
                         {
                             GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                             // write offset + pulse as duty shadow register,
                             // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                             if ( tiPulse_u32 > (0xFFFFu - tiOffset_u32)) // if (offset+pulse > 0xFFFF)
                             {
                                 GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFF;  // write duty shadow register
                             }
                             else
                             {
                                 GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiPulse_u32;  // write offset + pulse as duty shadow register
                             }
                         }
                         // UPEN = Enable, see below all channels simultaneously
                         SignalBuffer_pst->period = tiOffset_u32;
                         SignalBuffer_pst->pulse  = tiPulse_u32;
                     }
                 }
             }
             SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo]; // back to master buffer structure from global array
         }

# if (PWM_GTM_DEBUG_ON > 0)
         Pwm_SetDuty_cnt++;
         if (Pwm_SetDuty_cnt >= PWM_SETDUTY_ARRAY_SIZE)
         {
             Pwm_SetDuty_cnt = 0;
         }
# endif

         if (SignalBuffer_pst->immediate == 1 )     // signal individual immediate activated ?
         {   // rba enhancement: signal individual immediate, restart output with new duty
             // Normally cn0 = per-2 would create a positive spike of one tick (pulse match) if (CN0 >= CM1),
             // avoid spike by setting CM1 to non-reachable 0xFFFF (MaxPeriod limited to 0xFFFE)
             GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = 0xFFFF;       // write duty register
             GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
             // UPEN = Enable, all channels simultaneously
             if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
             {
                 // all channels on same TGC
                 GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
             }
             else
             {
                 // master and slave are on different TGC
                 GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                 GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
             }

             // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
             // because period compare match will not happen, so do "immediate" old school like.

             // Old algorithm CN0=per-1 does not work for a change from long period to short period
             // with new CM0, CM1 < current CN0 as this would create immediate compare event(s).
             // If these events happen in the same GTM tick as the per-1 setup, there is no period start event at all.
             // Use CN0=per-2 to spread both events and avoid positive spike of one tick
             // (pulse match because of CN0 >= CM1) by setting CM1 = 0xFFFF
             GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-2u;  // CN0 = CM0 - 2
             SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
             SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
             SignalBuffer_pst->pulse_old  = 0;

             SignalBuffer_pst->immediate = 0;            // signal individual immediate valid for one call only
# if (PWM_GTM_DEBUG_ON > 0)
             do{ // wait for counter reset
                 // waist some time to prevent continuous polling of the peripheral register
                 // -> continuous polling of the peripheral register would cause heavy internal bus load
                 //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                 Mcu_Rb_WaitNop(8); //IFX_DEV3_A only necessary once
             }while (GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 > (tiPeriod_u32-5u));
             Pwm_Test_Struct[1].CN0 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
             Pwm_Test_Struct[1].SR0 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR0;
             Pwm_Test_Struct[1].SR1 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR1;
             Pwm_Test_Struct[1].CM0 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
             Pwm_Test_Struct[1].CM1 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
             Pwm_Test_Struct[1].Level = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].STAT;
             if((tiPulse_u32 == 0u) && ((Pwm_Test_Struct[1].Level & 1u) != 1u)){
                 Pwm_test_not0_ctr++; // not expected High/passive level
             }
             else if ((tiPulse_u32 == tiPeriod_u32) && ((Pwm_Test_Struct[1].Level & 1u) != 0u)){
                 Pwm_test_not100_ctr++; // not expected Low/active level
             }
             else
             {
                 // normal level behavior
             }
# endif
         }
         else
         {
# if (PWM_CFG_PERIOD_UPDATED_ENDPERIOD != STD_ON)
             // does not work for change from big period to small period if CN0 > small period
             //GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
# endif
# if (PWM_CFG_DUTYCYCLE_UPDATED_ENDPERIOD != STD_ON)
             GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = tiPulse_u32;  // write duty register
# endif
             // UPEN = Enable, all channels simultaneously
             if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
             {
                 // all channels on same TGC
                 GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
             }
             else
             {
                 // master and slave are on different TGC
                 GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL     = GtmGlobCtrlMstr_Enable_u32;
                 GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
             }
         }
    } // TomIdx (Unit, Channel) valid

    // Even if (A)TomIdx (Unit, Channel) was invalid do no special error handling here, not worth it
    SignalBuffer_pst->period = tiPeriod_u32;   // new parameter into signal buffer
    SignalBuffer_pst->pulse  = tiPulse_u32;
}


// ---------------------------------------
//! \brief PWM channel period and duty cycle setting
//!
//! This function sets the period and the duty cycle of a PWM channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param Period_uo [in]:        Period_uo of the PWM signal [ticks]
//! \param DutyCycle_u16 [in]:    PWM duty cycle value (0x0000 for 0% ... 0x8000 for 100%)
//!
//! \return void
//!
//! \pre
//!
//! \post PWM period and duty cycle setting changed for the respective channel.
//!
// ---------------------------------------
void Pwm_GtmAtomSetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, uint32 tiPeriod_u32, uint16 DutyCycle_u16 )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    const Pwm_Prv_ChannelConfig_tst*     SignalTab_pcst;
    Pwm_ChannelBufferType_tst* SignalBuffer_pst;
    Pwm_ChannelClassType       Pwm_Cfg_ChannelClassValue_cen;
 # if (PWM_GTM_DEBUG_ON > 0)
    Pwm_OutputStateType        Pwm_Polarity;
    uint32                     Pwm_Dummy_u32;
 # endif
    Pwm_uint64                 tmp_u64;
    uint32                     tiPulse_u32=0;
    uint32                     tiOffset_u32=0;
    uint32                     GtmGlobCtrlMstr_Enable_u32;      //
    uint32                     GtmGlobCtrlSlv_Enable_u32;      //
    uint8                      GtmUnit_u8;
    uint8                      GtmChannel_u8;
    uint8                      SlaveShiftChanNum_u8 = 0;
    boolean                    MasterShiftChannel_b = FALSE;
    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst = NULL_PTR;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    // Get channel configuration
    SignalTab_pcst =    &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo];

    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array
    Pwm_Cfg_ChannelClassValue_cen = (Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo].Pwm_Cfg_ChannelClassValue_cen;

    if (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR)
    {
        MasterShiftChannel_b   = TRUE;
        SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
        SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;
    }

    if (rba_Gtm_GetAtomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
    {
        uint8  GtmSlaveUnit_u8 = GtmUnit_u8;    // in case of single master channel without slave

        if (tiPeriod_u32 > 0xFFFFFEuL)  // 24bit limitation ATOM (ticks)
        {
            tiPeriod_u32 = 0xFFFFFEuL;  // but reserve value 0xFFFFFF for non-reachable shift-slave pulse end event (= 0% or 100%)
        }
        // special handling for 100%
        if (DutyCycle_u16 < 0x8000u)
        {
            // ((DC * Per) + 0.5 ) / 100%  // max value = 0x7FFEFFC001/0x8000 = 0xFFFDFF
            tmp_u64 = (Pwm_uint64)((( (Pwm_uint64)DutyCycle_u16) * ( (Pwm_uint64)tiPeriod_u32)) + (Pwm_uint64)0x4000) >> 15u;
            tiPulse_u32 = (uint32)tmp_u64;
        }
        else
        {
            // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
            // both pulse and period event/ISR on period boundary
            // tiPulse_u32 = tiPeriod_u32 +1;
            // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
            // workaround: set pulse = period for 100%
            // generates both pulse and period event/ISR on period boundary
            tiPulse_u32 = tiPeriod_u32;
        }

# if (PWM_GTM_DEBUG_ON > 0)
        Pwm_Test_Struct[0].CN0 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
        Pwm_Test_Struct[0].SR0 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0;
        Pwm_Test_Struct[0].SR1 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR1;
        Pwm_Test_Struct[0].CM0 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
        Pwm_Test_Struct[0].CM1 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
        Pwm_Test_Struct[0].Level = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].STAT;
# endif

        if (Pwm_Cfg_ChannelClassValue_cen != PWM_RB_PERIOD_ANGLE)
        {
            //  UPEN_CTRL[z] = False
            //  Write SR0, SR1 and CLK_SRC_SR
            //  UPEN_CTRL[z] = True

            // UPEN = Disable
            // GLB_CTRL = | UPEN | RST |
            GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmChannel_u8 << 1u) +16u);
            SignalBuffer_pst->period_old = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
            SignalBuffer_pst->pulse_old  = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
            SignalBuffer_pst->next_period_distance = SignalBuffer_pst->period_old - GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
            SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]
# if (PWM_GTM_DEBUG_ON > 0)
           Pwm_SetDistance_au32[Pwm_SetDuty_cnt] = SignalBuffer_pst->next_period_distance;
           Pwm_SetDuty_au32[Pwm_SetDuty_cnt] = SignalBuffer_pst->tb0_new_sr; // [50ns]
# endif

            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register

# if (PWM_GTM_DEBUG_ON > 0)
           Pwm_SetDuty_cnt++;
           if (Pwm_SetDuty_cnt >= PWM_SETDUTY_ARRAY_SIZE)
           {
               Pwm_SetDuty_cnt = 0;
           }
# endif
            // collect all Enable bits for simultaneous setting
            GtmGlobCtrlMstr_Enable_u32 = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmChannel_u8 << 1u) +16u);
            GtmGlobCtrlSlv_Enable_u32  = 0;     // default: no slave, write of 0 does nothing

            if (MasterShiftChannel_b)
            {
                uint8  SlaveChanCnt_u8;
                uint8  GtmSlaveChannel_u8;
                uint32 SlaveShift_Id_u32;
                rba_Gtm_AtomId_ten SlaveShift_AtomIdx_en;

                for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                {
                    SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                    SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];  // get slave buffer structure from global array

                    // update slave values only if (Class == MASTER_FOLLOWER) and channel is not stopped
                    if (((&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[SlaveShift_Id_u32])->Pwm_Cfg_ChannelClassValue_cen == PWM_RB_SHIFTED_MASTER_FOLLOWER)
                        && (SignalBuffer_pst->ChanStop == FALSE))
                    {
                        tiOffset_u32          = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                        SlaveShift_AtomIdx_en =  (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;
                        if (rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                        {
                            if (GtmSlaveUnit_u8 == GtmUnit_u8)
                            {
                                // collect all Enable bits for simultaneous setting in Master TGC
                                GtmGlobCtrlMstr_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                            }
                            else
                            {
                                // Master / Slave in different TGC: AtomX_ch7, AtomX+1_ch0
                                // collect all Enable bits for simultaneous setting in Slave TGC
                                GtmGlobCtrlSlv_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                            }
                            // UPEN = Disable
                            GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);

                            if (tiPulse_u32 == 0u)
                            {
                                // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFF; // write offset as period shadow register
                                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                            }
                            else
                            {
                                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                                // write offset + pulse as duty shadow register,
                                // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                                if ( tiPulse_u32 > (0xFFFFFFuL - tiOffset_u32)) // if (offset+pulse > 0xFFFFFF)
                                {
                                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFFFF;  // write duty shadow register
                                }
                                else
                                {
                                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiPulse_u32;  // write offset + pulse as duty shadow register
                                }
                            }
                            // UPEN = Enable, see below all channels simultaneously
                            SignalBuffer_pst->period = tiOffset_u32;
                            SignalBuffer_pst->pulse  = tiPulse_u32;
                        }
                    }
                }
                SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo]; // back to master buffer structure from global array
            }

            if (SignalBuffer_pst->immediate == 1 )     // signal individual immediate activated ?
            {   // rba enhancement: signal individual immediate, restart output with new duty
                // Normally cn0 = per-2 would create a positive spike of one tick (pulse match) if (CN0 >= CM1),
                // avoid spike by setting CM1 to non-reachable 0xFFFFFF (MaxPeriod limited to 0xFFFFFE)
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = 0xFFFFFF;     // write duty register
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
                // UPEN = Enable, all channels simultaneously
                if (GtmSlaveUnit_u8 == GtmUnit_u8)
                {
                    // all channels on same TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL      = GtmGlobCtrlMstr_Enable_u32;
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }

                // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
                // because period compare match will not happen, so do "immediate" old school like.

                // Old algorithm CN0=per-1 does not work for a change from long period to short period
                // with new CM0, CM1 < current CN0 as this would create immediate compare event(s).
                // If these events happen in the same GTM tick as the per-1 setup, there is no period start event at all.
                // Use CN0=per-2 to spread both events and avoid positive spike of one tick
                // (pulse match because of CN0 >= CM1) by setting CM1 = 0xFFFFFF
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-2u;  // CN0 = CM0 - 2
                SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
                SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
                SignalBuffer_pst->pulse_old  = 0;
                SignalBuffer_pst->immediate  = 0;           // signal individual immediate valid for one call only
# if (PWM_GTM_DEBUG_ON > 0)
                do{ // wait for counter reset
                    // waist some time to prevent continuous polling of the peripheral register
                    // -> continuous polling of the peripheral register would cause heavy internal bus load
                    //    and therefore also affect the other CPUs in a multi core system as well as the DMA
                    Mcu_Rb_WaitNop(8); //IFX_DEV3_A only necessary once
                }while (GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 > (tiPeriod_u32-5u));
                Pwm_Test_Struct[1].CN0 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
                Pwm_Test_Struct[1].SR0 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0;
                Pwm_Test_Struct[1].SR1 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR1;
                Pwm_Test_Struct[1].CM0 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
                Pwm_Test_Struct[1].CM1 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
                Pwm_Test_Struct[1].Level = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].STAT;
                if((tiPulse_u32 == 0u) && ((Pwm_Test_Struct[1].Level & 1u) != 1u)){
                    Pwm_test_not0_ctr++; // not expected High/passive level
                }
                else if ((tiPulse_u32 == tiPeriod_u32) && ((Pwm_Test_Struct[1].Level & 1u) != 0u)){
                    Pwm_test_not100_ctr++; // not expected Low/active level
                }
                else
                {
                    // normal level behavior
                }
# endif
            }
            else
            {
# if (PWM_CFG_PERIOD_UPDATED_ENDPERIOD != STD_ON)
                // does not work for change from big period to small period if CN0 > small period
                //GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
# endif
# if (PWM_CFG_DUTYCYCLE_UPDATED_ENDPERIOD != STD_ON)
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = tiPulse_u32;  // write duty register
# endif
                // UPEN = Enable, all channels simultaneously
                if (GtmSlaveUnit_u8 == GtmUnit_u8)
                {
                    // all channels on same TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL      = GtmGlobCtrlMstr_Enable_u32;
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }
            }
        }   // Time Signals /////////////////////////////////////////////////////////////////////////////////////////////
#ifdef PWM_CFG_ANGLE_SIGNAL_USED
        else
        {   // Angle Signals, PWM_RB_PERIOD_ANGLE

            // tiPeriod_u32 [0x8000 = 720 degree]

        } // angle signal
#endif
    } // AtomIdx (Unit, Channel) valid

    // Even if (A)TomIdx (Unit, Channel) was invalid do no special error handling here, not worth it
    SignalBuffer_pst->period = tiPeriod_u32;   // new parameter into signal buffer
    SignalBuffer_pst->pulse  = tiPulse_u32;
}



// ---------------------------------------
//! \brief PWM channel period and duty cycle setting
//!
//! This function sets the period and the duty cycle of a PWM channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param Period_uo [in]:        Period_uo of the PWM signal [ticks]
//! \param DutyCycle_u16 [in]:    PWM duty cycle value (0x0000 for 0% ... 0x8000 for 100%)
//!
//! \return void
//!
//! \pre
//!
//! \post PWM period and duty cycle setting changed for the respective channel.
//!
// ---------------------------------------
void Pwm_GtmSetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16 )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;

    if (Period_uo == 0u)
    {
        // ARREF: PWM150
        // If the period is set to zero the setting of the duty-cycle is not
        // relevant. In this case the output shall be zero (zero percent
        // duty-cycle).
        // Derived behavior: treat 0 as an error (harms system if interrupts are enabled),
        // set period to minimum useful ticks (10000).
        // Next function call with period > 0 may take up to 10000 ticks until new values are active
        // 10000 = 0x2710 works also for Angle (720 degree = 0x8000)
        Period_uo = 10000;
        DutyCycle_u16 = 0;
    }

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];

    if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM))  // normal TimerOutput channel
    {
        Pwm_GtmTomSetPeriodAndDuty( ChannelNumber_uo, Period_uo, DutyCycle_u16 );
    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM) // ARU TimerOutput channel
    {
        Pwm_GtmAtomSetPeriodAndDuty( ChannelNumber_uo, Period_uo, DutyCycle_u16 );
    }
    else
    {
        // other timer cells are not supported
    }
}


// ---------------------------------------
//! \brief PWM output idle state setting
//!
//! This function sets the PWM output to the configured idle state immediately.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//!
//! \return void
//!
//! \pre
//!
//! \post PWM output is set to idle state (config parameter).
//!
// ---------------------------------------
void Pwm_GtmSetOutputToIdle( Pwm_ChannelType ChannelNumber_uo )
{
    const Pwm_Prv_ChannelConfig_tst*     SignalTab_pcst;
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    Pwm_ChannelBufferType_tst*           SignalBuffer_pst;
    uint32                               tiPeriod_u32;
    uint32                               tiPulse_u32;
    uint32                               tiOffset_u32=0;
    Pwm_OutputStateType                  IdleStateValue_en;
    Pwm_OutputStateType                  PolarityValue_en;
    uint8                                GtmUnit_u8;
    uint8                                GtmChannel_u8;
    uint8                                GtmTgc_u8;
    boolean                              MasterShiftChannel_b = FALSE;
    uint8                                SlaveShiftChanNum_u8 = 0;
    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst = NULL_PTR;

    // Get channel configuration
    SignalTab_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo];
    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array
    tiPeriod_u32 = SignalBuffer_pst->period;   // refresh period or period change once for component init still needed ?
    IdleStateValue_en = SignalTab_pcst->Pwm_Cfg_IdleStateValue_cen;
    PolarityValue_en  = SignalTab_pcst->Pwm_Cfg_PolarityValue_cen;

    if (IdleStateValue_en == PWM_HIGH)
    {
        if (PolarityValue_en == PWM_LOW)
        {
            tiPulse_u32 = 0;  // low active, set 0% duty for high
        }
        else
        {
           // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
           // workaround: set pulse = period for 100%
           // generates both pulse and period event/ISR on period boundary
           tiPulse_u32 = tiPeriod_u32;  // high active, set 100% duty for high
        }
    }
    else  // IdleStateValue_en == PWM_LOW
    {
        if (PolarityValue_en == PWM_LOW)
        {
           // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
           // workaround: set pulse = period for 100%
           // generates both pulse and period event/ISR on period boundary
           tiPulse_u32 = tiPeriod_u32;  // low active, set 100% duty for low
        }
        else
        {
            tiPulse_u32 = 0;  // high active, set 0% duty for low
        }
    }

    if (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR)
    {
        MasterShiftChannel_b   = TRUE;
        SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
        SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;
    }
    // use immediate sequence but not immediate function
    // to avoid buffer flag setting by two different API (unknown interrupt behavior)
    if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)  // normal TimerOutput channel
    {
        if (rba_Gtm_GetTomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
        {
            // calculate TGC register index for UPEN_CTRL (0 = TOM0...7; 1 = TOM8...15)
            GtmTgc_u8 = (uint8)(0x1u & (GtmChannel_u8 >> 3u));
            // UPEN = Disable
            GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);
            SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]

            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register
            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = tiPulse_u32;  // write duty register
            // UPEN = Enable
            GTM.TOM[GtmUnit_u8].TGC[GtmTgc_u8].GLB_CTRL = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);

            SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
            SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
            SignalBuffer_pst->pulse_old  = 0;

            if (MasterShiftChannel_b)
            {
                // MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel
                rba_Gtm_TomId_ten SlaveShift_TomIdx_en;
                uint8  SlaveChanCnt_u8;
                uint8  GtmSlaveUnit_u8;
                uint8  GtmSlaveChannel_u8;
                uint32 SlaveShift_Id_u32;

                for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                {
                    SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                    if ((&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[SlaveShift_Id_u32])->Pwm_Cfg_ChannelClassValue_cen == PWM_RB_SHIFTED_MASTER_FOLLOWER)
                    {
                        tiOffset_u32          = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                        SlaveShift_TomIdx_en  = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;

                        if (rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                        {
                            // UPEN = Disable
                            GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                                  = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0;                  // stop channel GTM-IP-136
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFu;            // SR0 > period, so active edge is never reached
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + 1u;  // passive edge = offset+1
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM1 = tiOffset_u32 + 1u;  // passive edge = offset+1
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0xFFFFu;            // CM0 > period, so active edge is never reached
                                                                                                      // CN0 increments again
                            // UPEN = Enable
                            GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                                  = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                            SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];    // get buffer structure from global array
                            SignalBuffer_pst->period = tiOffset_u32;
                            SignalBuffer_pst->pulse  = 0;
                        }
                    }
                }
                SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo]; // back to master buffer structure from global array
            }
            // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
            // because period compare match will not happen, so do "immediate" old school like.
            // per-2 would create a positive spike of one tick (pulse match because of CN0 >= CM1)
            // Old algorithm CN0=per-1 is OK here because there is no issue with change of period from large to small value
            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-1u;  // CN0 = CM0 - 1
        } // TomIdx (Unit, Channel) valid
    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM) // ARU TimerOutput channel
    {
        if (rba_Gtm_GetAtomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
        {
            // UPEN = Disable
            // GLB_CTRL = | UPEN | RST |
            GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmChannel_u8 << 1u) +16u);
            SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]

            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register
            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = tiPulse_u32;  // write duty register
            // UPEN = Enable
            GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmChannel_u8 << 1u) +16u);

            SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
            SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
            SignalBuffer_pst->pulse_old  = 0;

            if (MasterShiftChannel_b)
            {
                // MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel
                rba_Gtm_AtomId_ten SlaveShift_AtomIdx_en;
                uint8  SlaveChanCnt_u8;
                uint8  GtmSlaveUnit_u8;
                uint8  GtmSlaveChannel_u8;
                uint32 SlaveShift_Id_u32;

                for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                {
                    SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                    if ((&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[SlaveShift_Id_u32])->Pwm_Cfg_ChannelClassValue_cen == PWM_RB_SHIFTED_MASTER_FOLLOWER)
                    {
                        tiOffset_u32          = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                        SlaveShift_AtomIdx_en = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;

                        if (rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                        {
                            // UPEN = Disable
                            GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                                  = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0;                  // stop channel GTM-IP-136
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFFuL;         // SR0 > period, so active edge is never reached
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + 1u;  // passive edge = offset+1
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM1 = tiOffset_u32 + 1u;  // passive edge = offset+1
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0xFFFFFFuL;         // CM0 > period, so active edge is never reached
                                                                                                       // CN0 increments again
                            // UPEN = Enable
                            GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                                  = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                            SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];    // get buffer structure from global array
                            SignalBuffer_pst->period = tiOffset_u32;
                            SignalBuffer_pst->pulse  = 0;
                        }
                    }
                }
                SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo]; // back to master buffer structure from global array
            }
            // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
            // because period compare match will not happen, so do "immediate" old school like.
            // per-2 would create a positive spike of one tick (pulse match because of CN0 >= CM1)
            // Old algorithm CN0=per-1 is OK here because there is no issue with change of period from large to small value
            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-1u;  // CN0 = CM0 - 1
        } // AtomIdx (Unit, Channel) valid
    }
    else
    {
        // other timer cells are not supported
    }
    // Even if (A)TomIdx (Unit, Channel) was invalid do no special error handling here, not worth it
    SignalBuffer_pst->period = tiPeriod_u32;   // new parameter into signal buffer
    SignalBuffer_pst->pulse = tiPulse_u32;
}


// ---------------------------------------
//! \brief PWM internal output signal state reading
//!
//! This function reads the internal state of the PWM output signal.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//!
//! \return Pwm_OutputStateType PWM_HIGH The PWM output state is high. \n
//!                             PWM_LOW  The PWM output state is low.
//!
//! \pre
//!
//! \post PWM output signal state is provided to the caller.
//!
// ---------------------------------------
Pwm_OutputStateType Pwm_GtmGetOutputState( Pwm_ChannelType ChannelNumber_uo )
{
    const Pwm_Prv_GtmChannelConfig_tst* SignalTabGtm_pcst;
    Pwm_OutputStateType                 RtnOutputState_en;
    uint32                              Pwm_stat_flags_u32=0;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)
    {
        (void)rba_Gtm_GetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_STAT, &Pwm_stat_flags_u32 );
    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM)
    {
        (void)rba_Gtm_GetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, RBA_GTM_ATOM_CH_STAT, &Pwm_stat_flags_u32 );
    }
    else
    {
        // not possible
    }

    if ((Pwm_stat_flags_u32 & 0x1u) > 0u)  // no need for a Bfx-service GetBit
    {
        // stat_bit_0 == 1
        RtnOutputState_en = PWM_HIGH;
    }
    else
    {
        // stat_bit_0 == 0
        RtnOutputState_en = PWM_LOW;
    }

    return (RtnOutputState_en);
}


// ---------------------------------------
//! \brief PWM signal edge notification disable
//!
//! This function disables the PWM signal edge notification.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//!
//! \return void
//!
//! \pre
//!
//! \post No PWM signal edge notification is provided.
//!
// ---------------------------------------
void Pwm_GtmDisableNotification( Pwm_ChannelType ChannelNumber_uo )
{
    const Pwm_Prv_GtmChannelConfig_tst* SignalTabGtm_pcst;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)
    {
        (void)rba_Gtm_SetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_EN, 0 );
        (void)rba_Gtm_SetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_NOTIFY, 3 );
    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM)
    {
        (void)rba_Gtm_SetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_EN, 0 );
        (void)rba_Gtm_SetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_NOTIFY, 3 );
    }
    else
    {
        // not possible
    }
    Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].NotificationEnable = FALSE;
}


// ---------------------------------------
//! \brief PWM signal edge notification enable
//!
//! This function enables the PWM signal edge notification according to the
//! provided notification parameter.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param Notification [in]:  Type of notification PWM_RISING_EDGE \n
//!                                                 PWM_FALLING_EDGE \n
//!                                                 PWM_BOTH_EDGES
//! \return void
//!
//! \pre
//!
//! \post PWM signal edge notification is provided.
//!
// ---------------------------------------
void Pwm_GtmEnableNotification( Pwm_ChannelType ChannelNumber_uo, Pwm_EdgeNotificationType Notification_en )
{
    const Pwm_Prv_ChannelConfig_tst*    SignalTab_pcst;
    const Pwm_Prv_GtmChannelConfig_tst* SignalTabGtm_pcst;
    Pwm_ChannelBufferType_tst*          SignalBuffer_pst;
    Pwm_OutputStateType                 Pwm_Polarity;
    uint32                              Pwm_Irq_flags_u32;

    // Get channel configuration
    SignalTab_pcst    = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo];
    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array
    SignalBuffer_pst->NotificationEdge = Notification_en;
    SignalBuffer_pst->NotificationEnable = TRUE;

    Pwm_Polarity = SignalTab_pcst->Pwm_Cfg_PolarityValue_cen;

    switch (Notification_en)
    {
        case PWM_RISING_EDGE:
            if (Pwm_Polarity == PWM_LOW)
            {
                // rising edge is pulse edge, CN0 >= CM1 (CCU1TC)
                Pwm_Irq_flags_u32 = 0x2;
            }
            else
            {
                // rising edge is period edge, CN0 >= CM0 (CCU0TC)
                Pwm_Irq_flags_u32 = 0x1;
            }
            break;
        case PWM_FALLING_EDGE:
            if (Pwm_Polarity == PWM_LOW)
            {
                // falling edge is period edge, CN0 >= CM0 (CCU0TC)
                Pwm_Irq_flags_u32 = 0x1;
            }
            else
            {
                // falling edge is pulse edge, CN0 >= CM1 (CCU1TC)
                Pwm_Irq_flags_u32 = 0x2;
            }
            break;
        case PWM_BOTH_EDGES:
            Pwm_Irq_flags_u32 = 0x3; // CCU0TC + CCU1TC
            break;
        default:
            Pwm_Irq_flags_u32 = 0;
            break;
    }

    if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)
    {
        (void)rba_Gtm_SetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_NOTIFY, 3 );
        (void)rba_Gtm_SetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_EN, Pwm_Irq_flags_u32 );
    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM)
    {
        (void)rba_Gtm_SetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_NOTIFY, 3 );
        (void)rba_Gtm_SetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_EN, Pwm_Irq_flags_u32 );
    }
    else
    {
        // not possible
    }
}

// ---------------------------------------
//! \brief PWM channel read back period and duty cycle setting
//!
//! This function reads back the period and duty cycle setting from active timer cell
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param DutyCycleValues_ps [out]: Pointer to value structure of the PWM signal
//!                                  tiPulse [ticks]
//!                                  tiPeriod [ticks]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_GtmGetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, Pwm_DutyCycleType *DutyCycleValues_ps )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    uint32                               tiPeriod_u32=0;
    uint32                               tiPulse_u32=0;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)  // normal TimerOutput channel
    {
        (void)rba_Gtm_GetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_CM0, &tiPeriod_u32 ); // read period register
        (void)rba_Gtm_GetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_CM1, &tiPulse_u32 );  // read duty register

    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM) // ARU TimerOutput channel
    {
        (void)rba_Gtm_GetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, RBA_GTM_ATOM_CH_CM0, &tiPeriod_u32 );
        (void)rba_Gtm_GetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, RBA_GTM_ATOM_CH_CM1, &tiPulse_u32 );
    }
    else
    {
        // other timer cells are not supported
    }

    // return [ticks]
    DutyCycleValues_ps->tiPeriod_u32 = tiPeriod_u32;

    if (tiPulse_u32 <= tiPeriod_u32)
    {
        // default behavior DC 0% ... 100%
        DutyCycleValues_ps->tiPulse_u32 = tiPulse_u32;
    }
    else
    {
        // if DC 100% is given by pulse > period, return pulse = period
        DutyCycleValues_ps->tiPulse_u32 = DutyCycleValues_ps->tiPeriod_u32;
    }
}


// ---------------------------------------
//! \brief re-quantization from channel ticks to TBU0 ticks
//!
//! This function calculates TBU0 ticks from channel ticks
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channelticks
//!
//! \param channelticks [in]: channel time value [ticks]
//!        clockres     [in]: channel clockres [ns]
//!
//! \return uint32: channel ticks [TBU0-ticks]
//!
// ---------------------------------------
uint32 Pwm_GtmGetTbu0Ticks( uint32 channelticks, uint32 clockres )
{

    uint32 Tbu0Ticks; // [50ns]

    switch (clockres) // [ns]
    {
        case 25u:    Tbu0Ticks = channelticks >> 1u;  // FXCLK0, CLK0
            break;
        case 400u:  if (channelticks < (0xFFFFFFFFuL >> 3u)) // < (uint32 >> 3)
                {
                    Tbu0Ticks = channelticks << 3u;  // FXCLK1, CLK2
                }
                else
                {
                    Tbu0Ticks = 0xFFFFFFFFuL;  // max value 32bit

                }

            break;
        case 6400u:  if (channelticks < (0xFFFFFFFFuL >> 7u)) // < (uint32 >> 7)
                {
                    Tbu0Ticks = channelticks << 7u;  // FXCLK2
                }
                else
                {
                    Tbu0Ticks = 0xFFFFFFFFuL;  // max value 32bit

                }
            break;
        case 102400u: if (channelticks < (0xFFFFFFFFuL >> 11u)) // < (uint32 >> 11)
                {
                    Tbu0Ticks = channelticks << 11u;  // FXCLK3
                }
                else
                {
                    Tbu0Ticks = 0xFFFFFFFFuL;  // max value 32bit

                }
            break;
        case 1638400u: if (channelticks < (0xFFFFFFFFuL >> 15u)) // < (uint32 >> 15)
                {
                    Tbu0Ticks = channelticks << 15u;  // FXCLK4
                }
                else
                {
                    Tbu0Ticks = 0xFFFFFFFFuL;  // max value 32bit
                }
            break;
        default: Tbu0Ticks = 0xFFFFFFFFuL;
            break;
    }
    return (Tbu0Ticks);
}




// ---------------------------------------
//! \brief PWM channel read back current timing and timestamp values
//!
//! This function reads back counter, compare registers, signal level and buffer values from
//! last period
//! old pulse times after SetImmediate() are set to 0
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param tiSignalValues_ps [out]: Pointer to value structure of the PWM signal
//!                                  all timings are [ticks]
//!                                  tiCounter_u32  value of free running counter (since last period edge)
//!                                  tiEdge_u32[0]  tn distance to last (any) edge
//!                                  tiEdge_u32[1]  tn-1 pulse time
//!                                  tiEdge_u32[2]  tn-2 pulse time
//!                                  stLevel_u8     current signal level 0,1
//!
//! \return void
//!
// ---------------------------------------
void Pwm_GtmGetSnapshot( Pwm_ChannelType ChannelNumber_uo, Pwm_SnapshotType* tiSignalValues_ps )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
# if (PWM_GTM_DEBUG_ON > 0)
    uint32                      Pwm_SnapReadGtmCnt_u32=0;
# endif
    uint32                      tiPeriod_u32=0;
    uint32                      tiPulse_u32=0;
    uint32                      cntrChanClk_u32=0;
    uint32                      tiPeriodOld_u32=0;
    uint32                      tiPulseOld_u32=0;
    uint32                      tiCallDistance_u32=0;
    uint32                      tiPeriodDistance;
    uint32                      tiStartOfSecondPeriod_u32;
    uint8                       GtmUnit_u8;
    uint8                       GtmChannel_u8;
    uint8                       stLevel1_u8;
    uint8                       stLevel2_u8=0;
    Std_ReturnType              xGtmReturn=E_NOT_OK;
    Pwm_ChannelBufferType_tst*  SignalBuffer_pst;

    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array
    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)  // normal TimerOutput channel
    {
        xGtmReturn = rba_Gtm_GetTomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, &GtmUnit_u8, &GtmChannel_u8);
        if (xGtmReturn != E_NOT_OK)
        {
            // Start of locked code section.
            SchM_Enter_Pwm_Driver();
            do
            {
                stLevel1_u8 = (uint8)(GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].STAT & 0x1uL);
                cntrChanClk_u32 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
                tiPeriod_u32 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
                tiPulse_u32 = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
                stLevel2_u8 = (uint8)(GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].STAT & 0x1uL);
# if (PWM_GTM_DEBUG_ON > 0)
                Pwm_SnapReadGtmCnt_u32++;
# endif
            }
            while (stLevel1_u8 != stLevel2_u8);
            tiPeriodOld_u32 = SignalBuffer_pst->period_old;
            tiPulseOld_u32  = SignalBuffer_pst->pulse_old;

            // End of locked code section.
            SchM_Exit_Pwm_Driver();

# if (PWM_GTM_DEBUG_ON > 0)
            if (Pwm_SnapMaxReadGtmCnt_u32 < Pwm_SnapReadGtmCnt_u32)
            {
                Pwm_SnapMaxReadGtmCnt_u32=Pwm_SnapReadGtmCnt_u32;
            }
# endif
            tiSignalValues_ps->stOutControl_u8 = (((GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CTRL & (1uL << RBA_REG_GTM_TOMx_CHy_CTRL_SL_POS)) != 0u) ? 1u : 0u);
        }
    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM) // ARU TimerOutput channel
    {
        xGtmReturn = rba_Gtm_GetAtomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8);
        if (xGtmReturn != E_NOT_OK)
        {
            // Start of locked code section.
            SchM_Enter_Pwm_Driver();
            do
            {
                stLevel1_u8 = (uint8)(GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].STAT & 0x1uL);
                cntrChanClk_u32 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
                tiPeriod_u32 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
                tiPulse_u32 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
                stLevel2_u8 = (uint8)(GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].STAT & 0x1uL);
# if (PWM_GTM_DEBUG_ON > 0)
                Pwm_SnapReadGtmCnt_u32++;
# endif
            }
            while (stLevel1_u8 != stLevel2_u8);
            tiPeriodOld_u32 = SignalBuffer_pst->period_old;
            tiPulseOld_u32  = SignalBuffer_pst->pulse_old;

            // End of locked code section.
            SchM_Exit_Pwm_Driver();

# if (PWM_GTM_DEBUG_ON > 0)
            if (Pwm_SnapMaxReadGtmCnt_u32 < Pwm_SnapReadGtmCnt_u32)
            {
                Pwm_SnapMaxReadGtmCnt_u32=Pwm_SnapReadGtmCnt_u32;
            }
# endif
            tiSignalValues_ps->stOutControl_u8 = (((GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CTRL & (1uL << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS)) != 0u) ? 1u : 0u);
        }
    }
    else
    {
        // other timer cells are not supported
        // xGtmReturn = E_NOT_OK by default
    }

    // check for success
    if (xGtmReturn != E_NOT_OK)
    {
        if (tiPulseOld_u32 >= tiPeriodOld_u32)
        {
            // DC 100% means pulse was set to period or period+1
            tiPulseOld_u32 = tiPeriodOld_u32;
        }

        if (tiPulse_u32 >= tiPeriod_u32)
        {
            // DC 100% means pulse was set to period or period+1
            tiPulse_u32 = tiPeriod_u32;
        }

        if (cntrChanClk_u32 >= tiPulse_u32)
        {
            // pulse finished within current interval or 0%
            tiSignalValues_ps->tiEdge_u32[0] = cntrChanClk_u32 - tiPulse_u32;
            tiSignalValues_ps->tiEdge_u32[1] = tiPulse_u32;
            // default: current working registers were valid for more than one period
            tiSignalValues_ps->tiEdge_u32[2] = tiPeriod_u32 - tiPulse_u32;

            tiPeriodDistance = SignalBuffer_pst->next_period_distance;
            if (tiPeriodDistance != 0u)
            {
                // this is the first snapshot call after new output values are taken over
                // check distance to validate first or later period output
                // TBU0 [26..0], 50ns, max = 6.71s
                tiCallDistance_u32 = (GTM.TBU_CH0_BASE - SignalBuffer_pst->tb0_new_sr) & 0x7FFFFFFuL;
                tiStartOfSecondPeriod_u32 = Pwm_GtmGetTbu0Ticks(tiPeriodDistance + tiPeriod_u32, SignalTabGtm_pcst->Pwm_Prv_GtmClockRes_cu32);
# if (PWM_GTM_DEBUG_ON > 0)
                Pwm_SnapCallTBU0_u32[Pwm_SnapCallDistanceCnt] = SignalBuffer_pst->tb0_new_sr;
                Pwm_SnapSecPeriod_u32[Pwm_SnapCallDistanceCnt] = tiStartOfSecondPeriod_u32;
# endif
                // if first time (shadow = working register) use previous (old) ones
                if (tiCallDistance_u32 < tiStartOfSecondPeriod_u32)
                {
                    // first period output
                    // tiEdge_u32[2] calculation from old buffer values
                    tiSignalValues_ps->tiEdge_u32[2] = tiPeriodOld_u32 - tiPulseOld_u32;
# if (PWM_GTM_DEBUG_ON > 0)
                    Pwm_SnapCntFirstPer_u32++;
                    //Pwm_SnapCallDistance_u32[Pwm_SnapCallDistanceCnt] = (tiCallDistance_u32 * 3275 ) >> 16; // 50ns -> us
                    Pwm_SnapCallDistance_u32[Pwm_SnapCallDistanceCnt] = (tiCallDistance_u32);  // TBU0, 50ns
                    Pwm_SnapCallDistanceCnt++;
# endif
                }
                else
                {
                    // second or later period, use default tiEdge_u32[2] from above else
                    // reset mark of updated values
                    SignalBuffer_pst->next_period_distance = 0;
# if (PWM_GTM_DEBUG_ON > 0)
                    Pwm_SnapCntSecPer_u32++;
                    //Pwm_SnapCallDistance_u32[Pwm_SnapCallDistanceCnt] = (tiCallDistance_u32 * 3275 ) >> 16; // 50ns -> us
                    Pwm_SnapCallDistance_u32[Pwm_SnapCallDistanceCnt] = (tiCallDistance_u32);  // TBU0, 50ns
                    Pwm_SnapCallDistanceCnt++;
# endif
                }
            }
            else
            {
# if (PWM_GTM_DEBUG_ON > 0)
                // second or later period, use default tiEdge_u32[2] from above else
                Pwm_SnapCntThirdPer_u32++;
                Pwm_SnapCallDistanceCnt=0;
# endif
            }
        }
        else
        {
            // active phase of current interval, pulse edge will follow or 100%
            tiSignalValues_ps->tiEdge_u32[0] = cntrChanClk_u32;
            // default: current working registers were valid for more than one period
            tiSignalValues_ps->tiEdge_u32[1] = tiPeriod_u32 - tiPulse_u32;
            tiSignalValues_ps->tiEdge_u32[2] = tiPulse_u32;

            tiPeriodDistance = SignalBuffer_pst->next_period_distance;
            // if first time (shadow = working register) use previous (old) ones
            if (tiPeriodDistance != 0u)
            {
                // this is the first snapshot call after new output values are taken over
                // check distance to validate first or later period output
                // TBU0 [26..0], 50ns, max = 6.71s
                tiCallDistance_u32 = (GTM.TBU_CH0_BASE - SignalBuffer_pst->tb0_new_sr) & 0x7FFFFFFuL;
                tiStartOfSecondPeriod_u32 = Pwm_GtmGetTbu0Ticks(tiPeriodDistance + tiPeriod_u32, SignalTabGtm_pcst->Pwm_Prv_GtmClockRes_cu32);
# if (PWM_GTM_DEBUG_ON > 0)
                Pwm_SnapCallTBU0_u32[Pwm_SnapCallDistanceCnt] = SignalBuffer_pst->tb0_new_sr;
                Pwm_SnapSecPeriod_u32[Pwm_SnapCallDistanceCnt] = tiStartOfSecondPeriod_u32;
# endif
                // if first time (shadow = working register) use previous (old) ones
                if (tiCallDistance_u32 < tiStartOfSecondPeriod_u32)
                {
                    // first period output
                    // tiEdge_u32[2] calculation from old buffer values
                    tiSignalValues_ps->tiEdge_u32[1] = tiPeriodOld_u32 - tiPulseOld_u32;
                    tiSignalValues_ps->tiEdge_u32[2] = tiPulseOld_u32;
# if (PWM_GTM_DEBUG_ON > 0)
                    Pwm_SnapCntFirstPer_u32++;
                    Pwm_SnapCallDistance_u32[Pwm_SnapCallDistanceCnt] = tiCallDistance_u32;
                    Pwm_SnapCallDistanceCnt++;
# endif
                }
                else
                {
                    // second or later period, use default tiEdge_u32[2] from above else
                    // reset mark of updated values
                    SignalBuffer_pst->next_period_distance = 0;
# if (PWM_GTM_DEBUG_ON > 0)
                    Pwm_SnapCntSecPer_u32++;
                    Pwm_SnapCallDistance_u32[Pwm_SnapCallDistanceCnt] = tiCallDistance_u32;
                    Pwm_SnapCallDistanceCnt++;
# endif
                }
            }
            else
            {
# if (PWM_GTM_DEBUG_ON > 0)
                // second or later period, use default tiEdge_u32[2] from above else
                Pwm_SnapCntThirdPer_u32++;
                Pwm_SnapCallDistanceCnt=0;
# endif
            }
        }
        tiSignalValues_ps->stLevel_u8 = stLevel2_u8;
        tiSignalValues_ps->tiCounter_u32 = cntrChanClk_u32;
    }
    else
    {
        // unknown timer cell or
        // no Gtm ressources for signal (dummy in current PBVar)
        // may happen if Pwm config = GTM_TOM but Gtm config = Atom
        tiSignalValues_ps->tiEdge_u32[0] = 0;
        tiSignalValues_ps->tiEdge_u32[1] = 0;
        tiSignalValues_ps->tiEdge_u32[2] = 0;
        tiSignalValues_ps->stLevel_u8    = 0;
        tiSignalValues_ps->tiCounter_u32 = 0;
        tiSignalValues_ps->stOutControl_u8 = 0;
    }

# if (PWM_GTM_DEBUG_ON > 0)
    if (Pwm_SnapCallDistanceCnt == (uint32)PWM_SNAPCALL_ARRAY_SIZE)
    {
        Pwm_SnapCallDistanceCnt = (uint32)PWM_SNAPCALL_ARRAY_SIZE -1u;
    }
# endif
}

// ---------------------------------------
//! \brief Start shifted PWM channel at next master period event
//!
//! This function sets the duty cycle for the shifted channel, it is enabled at next master period event
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM master (recommended!) or shifted channel
//! \param Period_uo [in]: Period value of the master channel (necessary only if ChannelNumber_uo = shifted pwm,
//!                        will be ignored if ChannelNumber_uo = master pwm, because it is taken from master working buffer)
//! \param DutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_GtmStartShiftedSignal( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16)
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    const Pwm_Prv_ChannelConfig_tst*     SignalTab_pcst;
    Pwm_ChannelBufferType_tst* SignalBuffer_pst;
    Pwm_uint64                 tmp_u64;
    uint32                     tiShiftPulse_u32;     // pulse for shifted channel [ticks]
    uint32                     tiMasterPulse_u32;    // pulse for shifted channel [ticks]
    boolean                    MasterShiftChannel_b;
    uint32                     tiShiftPeriod_u32;
    uint32                     tiOffset_u32=0;
    uint8                      GtmSlaveUnit_u8;
    uint8                      GtmSlaveChannel_u8;
    uint8                      SlaveShiftChanNum_u8=0;
    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst = NULL_PTR;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    // Get channel configuration
    SignalTab_pcst    = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo];

    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    if ( (SignalTab_pcst->Pwm_Cfg_ChannelClassValue_cen < PWM_FIXED_PERIOD_SHIFTED)
           && (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR) )
    {
       // ChannelNumber_uo = MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel

       MasterShiftChannel_b = TRUE;
       tiShiftPeriod_u32    = SignalBuffer_pst->period;  // get master channel period
       //tiOffset_u32       = (*SlaveShiftChannels_pa)[SlaveChanCnt_u8][1]
       tiMasterPulse_u32    = SignalBuffer_pst->pulse;    // get master channel pulse width

       // get SlaveShift information
       SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
       SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;
    }
    else
    {
       // ChannelNumber_uo = ShiftedChannel or Master without ShiftStructurePointer

       MasterShiftChannel_b = FALSE;
       tiShiftPeriod_u32    = Period_uo;  // get period parameter from function call
       tiOffset_u32         = SignalBuffer_pst->period;  // get offset
       tiMasterPulse_u32    = 0;  // master channel pulse not available

       // no slave shift information
    }

    // special handling for DutyCycle_u16 = 0xFFFF, just take master waveform + offset
    if (DutyCycle_u16 == 0xFFFFu)
    {
       tiShiftPulse_u32 = tiMasterPulse_u32;
    }
    else if (DutyCycle_u16 < 0x8000u)  //  duty = 0% ... 99.9999%
    {
       if (DutyCycle_u16 != 0)
       {
           // duty != 0
           if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM))  // TOM channel 16bit timing register
           {
               if (tiShiftPeriod_u32 > 0xFFFEuL)  // 16bit limitation TOM (ticks) if Period_uo is used, otherwise buffer value is limited
               {
                   tiShiftPeriod_u32 = 0xFFFEuL;  // but reserve value 0xFFFF for non-reachable shift-slave pulse end event (= 0% or 100%)
               }
               // ((DC * Per) + 0.5 ) / 100%  // Per = 16bit; max value = 0x7FFEC001/0x8000 = 0xFFFD
               tiShiftPulse_u32 = (uint32)((( (uint32)DutyCycle_u16 * tiShiftPeriod_u32)) + (uint32)0x4000) >> 15u;
           }
           else
           {
               if (tiShiftPeriod_u32 > 0xFFFFFEuL)  // 24bit limitation ATOM (ticks) if Period_uo is used, otherwise buffer value is limited
               {
                   tiShiftPeriod_u32 = 0xFFFFFEuL;  // but reserve value 0xFFFFFF for non-reachable shift-slave pulse end event (= 0% or 100%)
               }
               // ((DC * Per) + 0.5 ) / 100%  // Per = 24bit; max value = 0x7FFEFFC001/0x8000 = 0xFFFDFF
              tmp_u64 = (Pwm_uint64)((( (Pwm_uint64)DutyCycle_u16) * ( (Pwm_uint64)tiShiftPeriod_u32)) + (Pwm_uint64)0x4000) >> 15u;
              tiShiftPulse_u32 = (uint32)tmp_u64;
           }
       }
       else
       {
           // duty = 0%,GTM-IP-120
           // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%

           // CM1 match will be set to offset
           tiShiftPulse_u32 = 0;
       }
    }
    else  // duty >= 100%
    {
       // CM1 match will be set to offset + period (after period event), so it will never be reached, only active edge on CM0 happens = 100%
       tiShiftPulse_u32 = tiShiftPeriod_u32;
       // no problem if function parameter Period_uo is too large (TOM 0xFFFF, Atom 0xFFFFFF), will be limited below
    }

    if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM))  // TOM channel 16bit timing register
    {
        rba_Gtm_TomId_ten SlaveShift_TomIdx_en;
        uint8  SlaveChanCnt_u8;
        uint32 SlaveShift_Id_u32;

        if (MasterShiftChannel_b)
        {
            // MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel
            for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
            {
                SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                tiOffset_u32          = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                SlaveShift_TomIdx_en  = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;

                if (rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                {
                    // UPEN = Disable
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);

                    if (GtmSlaveChannel_u8 == 0)  // slave channel TOMx_Ch0 found ?
                    {
                        // UPEN workaround for GtmUnit_u8 overlap only, like Master TOM0_15, Slave TOM1_0
                        // does not work for more than one SlaveShiftChanNum_u8, because only one INT_TRIG per TGC makes sense.
                        // UPEN does not block FUPD signals, you have to deactivate FUPD instead;

                        // FUPD_CTRL = | RSTCN0 | FUPD |
                        GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].FUPD_CTRL
                              = (uint32)(PWM_RB_GTMREG_DISABLE) << (((uint32)GtmSlaveChannel_u8 % 8u) << 1u);
                    }

                    // Master.CN0 and SlaveCN0 are out of sync, Slave.CN0 starts counting from its stop value,
                    // init CN0 with 0 to allow Master reach the RST_CCU0 event before Slave.CN0 overrun.
                    // Slave.SRx are not taken over into CMx before Master.RST_CCU0 event
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CN0 = 0;

                    if (tiShiftPulse_u32 == 0u)
                    {
                        // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                        GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFF; // write offset as period shadow register
                        GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                    }
                    else
                    {
                        GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                        // write offset + pulse as duty shadow register,
                        // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                        if ( tiShiftPulse_u32 > (0xFFFFu - tiOffset_u32)) // if (offset+pulse > 0xFFFF)
                        {
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFF;  // write duty shadow register
                        }
                        else
                        {
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiShiftPulse_u32;  // write offset + pulse as duty shadow register
                        }
                    }
                    // Tom Enable
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].ENDIS_STAT
                          = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_ENDIS_STAT_ENDIS_STAT_POS(GtmSlaveChannel_u8);
                    // UPEN = Enable
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);

                    if (GtmSlaveChannel_u8 == 0)  // slave channel TOMx_Ch0 found ?
                    {
                        // UPEN workaround for GtmUnit_u8 overlap only, like Master TOM0_15, Slave TOM1_0

                        // FUPD_CTRL = | RSTCN0 | FUPD |
                        GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].FUPD_CTRL
                              = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmSlaveChannel_u8 % 8u) << 1u);
                    }
                    SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];    // get buffer structure from global array
                    SignalBuffer_pst->period   = tiOffset_u32;   // new parameter into signal buffer
                    SignalBuffer_pst->pulse    = tiShiftPulse_u32;
                    SignalBuffer_pst->ChanStop = FALSE;
                }
            }
        }
        else
        {
            // direct access of (one) slave channel (or Master without ShiftStructurePointer)
            SlaveShift_TomIdx_en = SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;
            if (rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
            {
                // UPEN = Disable
                GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);

                if (GtmSlaveChannel_u8 == 0)  // slave channel TOMx_Ch0 found ?
                {
                    // UPEN workaround for GtmUnit_u8 overlap only, like Master TOM0_15, Slave TOM1_0
                    // does not work for more than one SlaveShiftChanNum_u8, because only one INT_TRIG per TGC makes sense.
                    // UPEN does not block FUPD signals, you have to deactivate FUPD instead;

                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].FUPD_CTRL
                          = (uint32)(PWM_RB_GTMREG_DISABLE) << (((uint32)GtmSlaveChannel_u8 % 8u) << 1u);
                }

                // Master.CN0 and SlaveCN0 are out of sync, Slave.CN0 starts counting from its stop value,
                // init CN0 with 0 to allow Master reach the RST_CCU0 event before Slave.CN0 overrun.
                // Slave.SRx are not taken over into CMx before Master.RST_CCU0 event
                // (except for GTM overlap with TRIG event)
                GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CN0 = 0;

                if (tiShiftPulse_u32 == 0u)
                {
                    // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFF; // write offset as period shadow register
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                }
                else
                {
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                    // write offset + pulse as duty shadow register,
                    // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                    if ( tiShiftPulse_u32 > (0xFFFFu - tiOffset_u32)) // if (offset+pulse > 0xFFFF)
                    {
                        GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFF;  // write duty shadow register
                    }
                    else
                    {
                        GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiShiftPulse_u32;  // write offset + pulse as duty shadow register
                    }
                }
                // Tom Enable
                GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].ENDIS_STAT
                      = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_ENDIS_STAT_ENDIS_STAT_POS(GtmSlaveChannel_u8);
                // UPEN = Enable
                GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);

                if (GtmSlaveChannel_u8 == 0)  // slave channel TOMx_Ch0 found ?
                {
                    // UPEN workaround for GtmUnit_u8 overlap only, like Master TOM0_15, Slave TOM1_0

                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].FUPD_CTRL
                          = (uint32)(PWM_RB_GTMREG_ENABLE) << (((uint32)GtmSlaveChannel_u8 % 8u) << 1u);
                }
                //SignalBuffer_pst->period = tiOffset_u32;   // offset got from buffer, do not re-write
                SignalBuffer_pst->pulse    = tiShiftPulse_u32;
                SignalBuffer_pst->ChanStop = FALSE;
            }
        }
    }
    else if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM))  // ATOM channel 24bit timing register
    {
        rba_Gtm_AtomId_ten SlaveShift_AtomIdx_en;
        uint8  SlaveChanCnt_u8;
        uint32 SlaveShift_Id_u32;

        if (MasterShiftChannel_b)
        {
            // MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel
            for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
            {
                SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                tiOffset_u32          = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                SlaveShift_AtomIdx_en = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;

                if (rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                {
                    // UPEN = Disable
                    // GLB_CTRL = | UPEN | RST |
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);

                    if (GtmSlaveChannel_u8 == 0)  // slave channel (A)TOMx_Ch0 found ?
                    {
                        // UPEN workaround for GtmUnit_u8 overlap only, like Master ATOM0_7, Slave ATOM1_0
                        // does not work for more than one SlaveShiftChanNum_u8, because only one INT_TRIG per TGC makes sense
                        // UPEN does not block FUPD signals, you have to deactivate FUPD instead;

                        // FUPD_CTRL = | RSTCN0 | FUPD |
                        GTM.ATOM[GtmSlaveUnit_u8].AGC.FUPD_CTRL = (uint32)(PWM_RB_GTMREG_DISABLE) << ((uint32)GtmSlaveChannel_u8 << 1u);
                    }

                    // Master.CN0 and SlaveCN0 are out of sync, Slave.CN0 starts counting from its stop value,
                    // init CN0 with 0 to allow Master reach the RST_CCU0 event before Slave.CN0 overrun.
                    // Slave.SRx are not taken over into CMx before Master.RST_CCU0 event
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CN0 = 0;

                    if (tiShiftPulse_u32 == 0u)
                    {
                        // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                        GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFF; // write offset as period shadow register
                        GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                    }
                    else
                    {
                        GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                        // write offset + pulse as duty shadow register,
                        // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                        if ( tiShiftPulse_u32 > (0xFFFFFFuL - tiOffset_u32)) // if (offset+pulse > 0xFFFFFF)
                        {
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFFFF;  // write duty shadow register
                        }
                        else
                        {
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiShiftPulse_u32;  // write offset + pulse as duty shadow register
                        }
                    }
                    // Atom enable
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.ENDIS_STAT
                          = (uint32)PWM_RB_GTMREG_ENABLE << ((uint32)GtmSlaveChannel_u8 << 1u);
                    // UPEN = Enable
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);

                    if (GtmSlaveChannel_u8 == 0)  // slave channel (A)TOMx_Ch0 found ?
                    {
                        // UPEN workaround for GtmUnit_u8 overlap only, like Master ATOM0_7, Slave ATOM1_0

                        // FUPD_CTRL = | RSTCN0 | FUPD |
                        GTM.ATOM[GtmSlaveUnit_u8].AGC.FUPD_CTRL = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmSlaveChannel_u8 << 1u);
                    }
                    SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];    // get buffer structure from global array
                    SignalBuffer_pst->period   = tiOffset_u32;   // new parameter into signal buffer
                    SignalBuffer_pst->pulse    = tiShiftPulse_u32;
                    SignalBuffer_pst->ChanStop = FALSE;
                }
            }
        }
        else
        {
            // direct access of (one) slave channel (or Master without ShiftStructurePointer)
            SlaveShift_AtomIdx_en = SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;
            if (rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
            {
                // UPEN = Disable
                GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);

                if (GtmSlaveChannel_u8 == 0)  // slave channel (A)TOMx_Ch0 found ?
                {
                    // UPEN workaround for GtmUnit_u8 overlap only, like Master ATOM0_7, Slave ATOM1_0
                    // does not work for more than one SlaveShiftChanNum_u8, because only one INT_TRIG per TGC makes sense
                    // UPEN does not block FUPD signals, you have to deactivate FUPD instead;

                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.FUPD_CTRL = (uint32)(PWM_RB_GTMREG_DISABLE) << ((uint32)GtmSlaveChannel_u8 << 1u);
                }

                // Master.CN0 and SlaveCN0 are out of sync, Slave.CN0 starts counting from its stop value,
                // init CN0 with 0 to allow Master reach the RST_CCU0 event before Slave.CN0 overrun.
                // Slave.SRx are not taken over into CMx before Master.RST_CCU0 event
                // (except for GTM overlap with TRIG event)
                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CN0 = 0;

                if (tiShiftPulse_u32 == 0u)
                {
                    // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFF; // write offset as period shadow register
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                }
                else
                {
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                    // write offset + pulse as duty shadow register,
                    // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                    if ( tiShiftPulse_u32 > (0xFFFFFFuL - tiOffset_u32)) // if (offset+pulse > 0xFFFFFF)
                    {
                        GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFFFF;  // write duty shadow register
                    }
                    else
                    {
                        GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiShiftPulse_u32;  // write offset + pulse as duty shadow register
                    }
                }
                // Atom enable
                GTM.ATOM[GtmSlaveUnit_u8].AGC.ENDIS_STAT
                      = (uint32)PWM_RB_GTMREG_ENABLE << ((uint32)GtmSlaveChannel_u8 << 1u);
                // UPEN = Enable
                GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);

                if (GtmSlaveChannel_u8 == 0)  // slave channel (A)TOMx_Ch0 found ?
                {
                    // UPEN workaround for GtmUnit_u8 overlap only, like Master ATOM0_7, Slave ATOM1_0

                    // FUPD_CTRL = | RSTCN0 | FUPD |
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.FUPD_CTRL = (uint32)(PWM_RB_GTMREG_ENABLE) << ((uint32)GtmSlaveChannel_u8 << 1u);
                }
                //SignalBuffer_pst->period = tiOffset_u32;   // offset got from buffer, do not re-write
                SignalBuffer_pst->pulse    = tiShiftPulse_u32;
                SignalBuffer_pst->ChanStop = FALSE;
            }
        }
    } // TOM or ATOM
    else
    {
       // other timer cells are not supported
    }
    // Even if (A)TomIdx (Unit, Channel) was invalid do no special error handling here, not worth it
}


// ---------------------------------------
//! \brief Stop shifted PWM channel immediately
//!
//! This function stops the output of the shifted channel, it is immediately set to passive level
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM master (recommended!) or shifted channel
//!
//! \return void
//!
// ---------------------------------------
void Pwm_GtmStopShiftedSignal( Pwm_ChannelType ChannelNumber_uo )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    const Pwm_Prv_ChannelConfig_tst*     SignalTab_pcst;
    Pwm_ChannelBufferType_tst* SignalBuffer_pst;
    boolean                    MasterShiftChannel_b;
    uint8                      GtmSlaveUnit_u8;
    uint8                      GtmSlaveChannel_u8;
    uint8                      SlaveShiftChanNum_u8 = 0;
    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst = NULL_PTR;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    // Get channel configuration
    SignalTab_pcst =    &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo];

    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    if ( (SignalTab_pcst->Pwm_Cfg_ChannelClassValue_cen < PWM_FIXED_PERIOD_SHIFTED)
           && (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR) )
    {
       // ChannelNumber_uo = MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel
       MasterShiftChannel_b = TRUE;
       //tiOffset_u32       = (*SlaveShiftChannels_pa)[SlaveChanCnt_u8][1]

       // get SlaveShift information
       SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
       SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;
    }
    else
    {
       // ChannelNumber_uo = ShiftedChannel or Master without ShiftStructurePointer
       MasterShiftChannel_b = FALSE;

       // no slave shift information
    }

    if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM))  // TOM channel 16bit timing register
    {
        rba_Gtm_TomId_ten SlaveShift_TomIdx_en;
        uint8  SlaveChanCnt_u8;
        uint32 SlaveShift_Id_u32;

        if (MasterShiftChannel_b)
        {
            // MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel
            for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
            {
                SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                SlaveShift_TomIdx_en  = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;

                if (rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                {
                    // UPEN = Disable
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                    // Tom Disable, counter CN0 is stopped and the FlipFlop SOUR is set to the inverse value of control bit SL
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].ENDIS_STAT
                          = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_ENDIS_STAT_ENDIS_STAT_POS(GtmSlaveChannel_u8);
                    SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32]; // get buffer structure from global array
                    SignalBuffer_pst->pulse     = 0;
                    SignalBuffer_pst->ChanStop  = TRUE;
                    // preparation for next start (only SRx are written there), set events out of period (no ADC trigger)
                    // As update SRx - CMx is going to be enabled and is triggered by Master, SRx register must be set also
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFF;
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFF;
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0xFFFF;        // CM0 > period, so active edge is never reached
                    GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM1 = 0xFFFF;        // CM1 > period, so passive edge is never reached
                    // UPEN = Enable
                    GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                }
            }
        }
        else
        {
            // direct access of (one) slave channel (or Master without ShiftStructurePointer)
            SlaveShift_TomIdx_en = SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;
            if (rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
            {
                // UPEN = Disable
                GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                // Tom Disable, counter CN0 is stopped and the FlipFlop SOUR is set to the inverse value of control bit SL
                GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].ENDIS_STAT
                      = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_ENDIS_STAT_ENDIS_STAT_POS(GtmSlaveChannel_u8);
                SignalBuffer_pst->pulse     = 0;
                SignalBuffer_pst->ChanStop  = TRUE;
                // preparation for next start (only SRx are written there), set events out of period (no ADC trigger)
                // As update SRx - CMx is going to be enabled and is triggered by Master, SRx register must be set also
                GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFF;
                GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFF;
                GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0xFFFF;        // CM0 > period, so active edge is never reached
                GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM1 = 0xFFFF;        // CM1 > period, so passive edge is never reached
                // UPEN = Enable
                GTM.TOM[GtmSlaveUnit_u8].TGC[(uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u))].GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
            }
        }
    }
    else if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM))  // ATOM channel 24bit timing register
    {
        rba_Gtm_AtomId_ten SlaveShift_AtomIdx_en;
        uint8  SlaveChanCnt_u8;
        uint32 SlaveShift_Id_u32;

        if (MasterShiftChannel_b)
        {
            // MasterChannel (PWM_VARIABLE_PERIOD, PWM_FIXED_PERIOD) with a link to a shift channel
            for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
            {
                SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                SlaveShift_AtomIdx_en = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;

                if (rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                {
                    // UPEN = Disable
                    // GLB_CTRL = | UPEN | RST |
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                    // Atom Disable, counter CN0 is stopped and the FlipFlop SOUR is set to the inverse value of control bit SL
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.ENDIS_STAT
                          = (uint32)PWM_RB_GTMREG_DISABLE << ((uint32)GtmSlaveChannel_u8 << 1u);
                    SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32]; // get buffer structure from global array
                    SignalBuffer_pst->pulse     = 0;
                    SignalBuffer_pst->ChanStop  = TRUE;
                    // preparation for next start (only SRx are written there), set events out of period (no ADC trigger)
                    // As update SRx - CMx is going to be enabled and is triggered by Master, SRx register must be set also
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFF;
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFFFF;
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0xFFFFFF;     // CM0 > period, so active edge is never reached
                    GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM1 = 0xFFFFFF;     // CM1 > period, so passive edge is never reached
                    // UPEN = Enable
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                          = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                }
            }
        }
        else
        {
            // direct access of (one) slave channel (or Master without ShiftStructurePointer)
            SlaveShift_AtomIdx_en = SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;
            if (rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
            {
                // UPEN = Disable
                GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                // Atom Disable, counter CN0 is stopped and the FlipFlop SOUR is set to the inverse value of control bit SL
                GTM.ATOM[GtmSlaveUnit_u8].AGC.ENDIS_STAT
                      = (uint32)PWM_RB_GTMREG_DISABLE << ((uint32)GtmSlaveChannel_u8 << 1u);
                SignalBuffer_pst->pulse     = 0;
                SignalBuffer_pst->ChanStop  = TRUE;
                // preparation for next start (only SRx are written there), set events out of period (no ADC trigger)
                // As update SRx - CMx is going to be enabled and is triggered by Master, SRx register must be set also
                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFF;
                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFFFF;
                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM0 = 0xFFFFFF;     // CM0 > period, so active edge is never reached
                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].CM1 = 0xFFFFFF;     // CM1 > period, so passive edge is never reached
                // UPEN = Enable
                GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL
                      = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
            }
        }
    } // TOM or ATOM
    else
    {
       // other timer cells are not supported
    }
    // Even if (A)TomIdx (Unit, Channel) was invalid do no special error handling here, not worth it
}

// ---------------------------------------
//! \brief Set duty cycle of both channels, master and shifted
//!
//! This function sets the duty cycle for the master channel and shifted channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param MasterChannelNumber_uo [in]: Numeric identifier of the PWM master
//! \param MasterDutyCycle_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ShiftDutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_GtmSetShiftedDutyCycle( Pwm_ChannelType MasterChannelNumber_uo, uint16 MasterDutyCycle_u16, uint16 ShiftDutyCycle_u16 )
{
   uint32 tiPeriod_u32;

   // limitation to 16bit (TOM) or 24bit (ATOM) was done before buffer write
   tiPeriod_u32 = Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo].period;
   // refresh period or period change once for component init still needed ?

   Pwm_GtmSetShiftedPeriodAndDuty( MasterChannelNumber_uo, tiPeriod_u32, MasterDutyCycle_u16, ShiftDutyCycle_u16 );
}

// ---------------------------------------
//! \brief Set period and duty cycle of both channels, master and shifted
//!
//! This function sets the period and duty cycle for the master channel and shifted channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param MasterChannelNumber_uo [in]: Numeric identifier of the PWM master
//! \param Period_uo [in]: period [ticks] of master and shift channel
//! \param MasterDutyCycle_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ShiftDutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_GtmSetShiftedPeriodAndDuty( Pwm_ChannelType MasterChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 MasterDutyCycle_u16, uint16 ShiftDutyCycle_u16 )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    const Pwm_Prv_ChannelConfig_tst*     SignalTab_pcst;
    Pwm_ChannelBufferType_tst* SignalBuffer_pst;
    Pwm_uint64                 tmp_u64;
    uint32                     tiPeriod_u32;        // period [ticks] for master and shift channel
    uint32                     tiPulse_u32=0;       // pulse for master channel [ticks]
    uint32                     tiShiftPulse_u32=0;  // pulse for shift channel [ticks]
    uint32                     tiOffset_u32=0;      //
    uint32                     GtmGlobCtrlMstr_Enable_u32;      //
    uint32                     GtmGlobCtrlSlv_Enable_u32;      //
    uint8                      GtmUnit_u8;
    uint8                      GtmChannel_u8;
    uint8                      GtmTgcMaster_u8;
    uint8                      GtmTgcSlave_u8;
    uint8                      SlaveShiftChanNum_u8 = 0;
    boolean                    MasterShiftChannel_b = FALSE;
    const Pwm_ShiftChanInfo_tst* SlaveShiftChannels_pst = NULL_PTR;

    // Get channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[MasterChannelNumber_uo];
    // Get channel configuration
    SignalTab_pcst =    &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[MasterChannelNumber_uo];

    // Get channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo];    // get buffer structure from global array
    tiPeriod_u32 = Period_uo;

    if (SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst != NULL_PTR)
    {
        MasterShiftChannel_b   = TRUE;
        SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;
        SlaveShiftChannels_pst = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanInfo_pst;
    }
    //  UPEN_CTRL[z] = False
    //  Write SR0, SR1 and CLK_SRC_SR
    //  UPEN_CTRL[z] = True
    if (tiPeriod_u32 == 0u)
    {
       // ARREF: PWM150
       // If the period is set to zero the setting of the duty-cycle is not
       // relevant. In this case the output shall be zero (zero percent
       // duty-cycle).
       // Derived behavior: treat 0 as an error (harms system if interrupts are enabled),
       // set period to minimum useful ticks (10000).
       // Next function call with period > 0 may take up to 10000 ticks until new values are active
       tiPeriod_u32 = 10000u;
       MasterDutyCycle_u16 = 0;
    }

    if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM))  // TOM channel 16bit timing register
    {
        if (rba_Gtm_GetTomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
        {
            uint8 GtmSlaveUnit_u8 = GtmUnit_u8;    // in case of single master channel without slave

            if (tiPeriod_u32 > 0xFFFEuL)  // 16bit limitation TOM (ticks)
            {
                tiPeriod_u32 = 0xFFFEuL;  // but reserve value 0xFFFF for non-reachable shift-slave pulse end event (= 0%)
            }

            // calculate master pulse, special handling for 100%
            if (MasterDutyCycle_u16 < 0x8000u) // duty < 100% ?
            {
                // ((DC * Per) + 0.5 ) / 100%  // max value = 0x7FFEC001/0x8000 = 0xFFFD
                tiPulse_u32 = (uint32)((( (uint32)MasterDutyCycle_u16 * tiPeriod_u32)) + (uint32)0x4000) >> 15u;
            }
            else
            {
                // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
                // both pulse and period event/ISR on period boundary
                // tiPulse_u32 = tiPeriod_u32 +1;
                // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
                // workaround: set pulse = period for 100%
                // generates both pulse and period event/ISR on period boundary
                tiPulse_u32 = tiPeriod_u32;
            }

            // calculate slave pulse
            if (ShiftDutyCycle_u16 < 0x8000u) // duty < 100% ?
            {
                if (ShiftDutyCycle_u16 != 0)
                {
                    // duty != 0
                    // ((DC * Per) + 0.5 ) / 100%  // max value = 0x7FFEC001/0x8000 = 0xFFFD
                    tiShiftPulse_u32 = (uint32)((( (uint32)ShiftDutyCycle_u16 * tiPeriod_u32)) + (uint32)0x4000) >> 15u;
                }
                else
                {
                    // duty = 0%, GTM-IP-120
                    // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%

                    // CM1 match will be set to offset + 0
                    tiShiftPulse_u32 = 0;
                }
            }
            else
            {
                // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
                // both pulse and period event/ISR on period boundary
                // tiPulse_u32 = tiPeriod_u32 +1;
                // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
                // workaround: set pulse = period for 100%
                // generates both pulse and period event/ISR on period boundary
                // CM1 match will be set to offset + period and will never be reached, only active edge on CM0 happens = 100%
                tiShiftPulse_u32 = tiPeriod_u32;
            }

            // calculate TGC register index for UPEN_CTRL (0 = TOM0...7; 1 = TOM8...15)
            GtmTgcMaster_u8 = (uint8)(0x1u & (GtmChannel_u8 >> 3u));
            GtmTgcSlave_u8  = GtmTgcMaster_u8;    // in case of single master channel without slave

            // UPEN = Disable
            GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL
               = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);

            SignalBuffer_pst->period_old = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
            SignalBuffer_pst->pulse_old  = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
            SignalBuffer_pst->next_period_distance = SignalBuffer_pst->period_old - GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
            SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]

            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register

            // collect all Enable bits for simultaneous setting
            GtmGlobCtrlMstr_Enable_u32 = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);
            GtmGlobCtrlSlv_Enable_u32  = 0;     // default: no slave, write of 0 does nothing

            if (MasterShiftChannel_b)
            {
                uint8  SlaveChanCnt_u8;
                uint8  GtmSlaveChannel_u8;
                uint32 SlaveShift_Id_u32;
                rba_Gtm_TomId_ten SlaveShift_TomIdx_en;

                for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                {
                    SlaveShift_Id_u32    = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                    tiOffset_u32         = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                    SlaveShift_TomIdx_en = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;
                    SignalBuffer_pst     = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];  // get slave buffer structure from global array

                    // check for valid GTM signal id, get GTM unit and channel number
                    // update slave values only if channel is not stopped
                    if ((rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                        && (SignalBuffer_pst->ChanStop == FALSE))
                    {
                        GtmTgcSlave_u8 = (uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u));
                        if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
                        {
                            // collect all Enable bits for simultaneous setting in Master TGC
                            GtmGlobCtrlMstr_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                        }
                        else
                        {
                            // Master / Slave in different TGC: TomX_ch7, TomX_ch8 or TomX_ch15, TomX+1_ch0
                            // collect all Enable bits for simultaneous setting in Slave TGC
                            GtmGlobCtrlSlv_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                        }
                        // UPEN = Disable
                        GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL
                           = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);

                        if (tiShiftPulse_u32 == 0u)
                        {
                            // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                            // Even MAXPERIOD is limited to 0xFFFE, means 0xFFFF is reserved for slave shift 0%
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFF; // write offset as period shadow register
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                        }
                        else
                        {
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                            // write offset + pulse as duty shadow register,
                            // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                            if ( tiShiftPulse_u32 > (0xFFFFu - tiOffset_u32)) // if (offset+pulse > 0xFFFF)
                            {
                                GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFF;  // write duty shadow register
                            }
                            else
                            {
                                GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiShiftPulse_u32;  // write offset + pulse as duty shadow register
                            }
                        }
                        // UPEN = Enable, see below all channels simultaneously
                        SignalBuffer_pst->period = tiOffset_u32;
                        SignalBuffer_pst->pulse =  tiShiftPulse_u32;
                    }
                }
                SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo]; // back to master buffer structure from global array
            }

            if (SignalBuffer_pst->immediate == 1 )     // master signal individual immediate activated ?
            {   // rba enhancement: signal individual immediate, restart output with new duty
                // Normally cn0 = per-2 would create a positive spike of one tick (pulse match) if (CN0 >= CM1),
                // avoid spike by setting CM1 to non-reachable 0xFFFF (MaxPeriod limited to 0xFFFE)
                GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = 0xFFFF;  // write duty register
                GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register

                // UPEN = Enable, all channels simultaneously
                if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
                {
                    // all channels on same TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                    GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }

                // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
                // because period compare match will not happen, so do "immediate" old school like.

                // Old algorithm CN0=per-1 does not work for a change from long period to short period
                // with new CM0, CM1 < current CN0 as this would create immediate compare event(s).
                // If these events happen in the same GTM tick as the per-1 setup, there is no period start event at all.
                // Use CN0=per-2 to spread both events and avoid positive spike of one tick
                // (pulse match because of CN0 >= CM1) by setting CM1 = 0xFFFF
                GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-2u;  // CN0 = CM0 - 2
                SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
                SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
                SignalBuffer_pst->pulse_old  = 0;

                SignalBuffer_pst->immediate = 0;            // signal individual immediate valid for one call only
            }
            else
            {
                // UPEN = Enable, all channels simultaneously
                if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
                {
                    // all channels on same TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL     = GtmGlobCtrlMstr_Enable_u32;
                    GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }
            }
        } // TomIdx (Unit, Channel) valid
    }
    else if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM))  // ATOM channel 24bit timing register
    {
        if (rba_Gtm_GetAtomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
        {
            uint8 GtmSlaveUnit_u8 = GtmUnit_u8;    // in case of single master channel without slave

            if (tiPeriod_u32 > 0xFFFFFEuL)  // 24bit limitation ATOM (ticks)
            {
                tiPeriod_u32 = 0xFFFFFEuL;  // but reserve value 0xFFFFFF for non-reachable shift-slave pulse end event (= 0%)
            }

            // calculate master pulse, special handling for 100%
            if (MasterDutyCycle_u16 < 0x8000u) // duty < 100% ?
            {
                // ((DC * Per) + 0.5 ) / 100%  // Per = 24bit; max value = 0x7FFEFFC001/0x8000 = 0xFFFDFF
                tmp_u64 = (Pwm_uint64)((( (Pwm_uint64)MasterDutyCycle_u16) * ( (Pwm_uint64)tiPeriod_u32)) + (Pwm_uint64)0x4000u) >> 15u;
                tiPulse_u32 = (uint32)tmp_u64;
            }
            else
            {
                // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
                // both pulse and period event/ISR on period boundary
                // tiPulse_u32 = tiPeriod_u32 +1;
                // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
                // workaround: set pulse = period for 100%
                // generates both pulse and period event/ISR on period boundary
                tiPulse_u32 = tiPeriod_u32;
            }

            // calculate slave pulse
            if (ShiftDutyCycle_u16 < 0x8000u) // duty < 100% ?
            {
                if (ShiftDutyCycle_u16 != 0)
                {
                    // duty != 0
                    // ((DC * Per) + 0.5 ) / 100%  // Per = 24bit; max value = 0x7FFEFFC001/0x8000 = 0xFFFDFF
                    tmp_u64 = (Pwm_uint64)((( (Pwm_uint64)ShiftDutyCycle_u16) * ( (Pwm_uint64)tiPeriod_u32)) + (Pwm_uint64)0x4000) >> 15u;
                    tiShiftPulse_u32 = (uint32)tmp_u64;
                }
                else
                {
                    // duty = 0%, GTM-IP-120
                    // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%

                    // CM1 match will be set to offset + 0
                    tiShiftPulse_u32 = 0;
                }
            }
            else
            {
                // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
                // both pulse and period event/ISR on period boundary
                // tiPulse_u32 = tiPeriod_u32 +1;
                // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
                // workaround: set pulse = period for 100%
                // generates both pulse and period event/ISR on period boundary
                // CM1 match will be set to offset + period and will never be reached, only active edge on CM0 happens = 100%
                tiShiftPulse_u32 = tiPeriod_u32;
            }

            // UPEN = Disable
            // GLB_CTRL = | UPEN | RST |
            GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmChannel_u8 << 1u) +16u);
            SignalBuffer_pst->period_old = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
            SignalBuffer_pst->pulse_old  = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
            SignalBuffer_pst->next_period_distance = SignalBuffer_pst->period_old - GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
            SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]

            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register

            // collect all Enable bits for simultaneous setting
            GtmGlobCtrlMstr_Enable_u32 = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmChannel_u8 << 1u) +16u);
            GtmGlobCtrlSlv_Enable_u32  = 0;     // default: no slave, write of 0 does nothing

            if (MasterShiftChannel_b)
            {
                uint8  SlaveChanCnt_u8;
                uint8  GtmSlaveChannel_u8;
                uint32 SlaveShift_Id_u32;
                rba_Gtm_AtomId_ten SlaveShift_AtomIdx_en;

                for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                {
                    SlaveShift_Id_u32     = SlaveShiftChannels_pst[SlaveChanCnt_u8].slave_id;
                    tiOffset_u32          = SlaveShiftChannels_pst[SlaveChanCnt_u8].offset;
                    SlaveShift_AtomIdx_en = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;
                    SignalBuffer_pst      = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];  // get slave buffer structure from global array

                    // check for valid GTM signal id, get GTM unit and channel number
                    // update slave values only if channel is not stopped
                    if ((rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                        && (SignalBuffer_pst->ChanStop == FALSE))
                    {
                        if (GtmSlaveUnit_u8 == GtmUnit_u8)
                        {
                            // collect all Enable bits for simultaneous setting in Master TGC
                            GtmGlobCtrlMstr_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                        }
                        else
                        {
                            // Master / Slave in different TGC: AtomX_ch7, AtomX+1_ch0
                            // collect all Enable bits for simultaneous setting in Slave TGC
                            GtmGlobCtrlSlv_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                        }
                        // UPEN = Disable
                        GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);

                        if (tiShiftPulse_u32 == 0u)
                        {
                            // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                            // Even MAXPERIOD is limited to 0xFFFFFE, means 0xFFFFFF is reserved for slave shift 0%
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFF; // write offset as period shadow register
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32;  // write offset as duty shadow register
                        }
                        else
                        {
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = tiOffset_u32; // write offset as period shadow register
                            // write offset + pulse as duty shadow register,
                            // design decision: restricted duty range, because duty 99% results in SR1 > period, never reached, no edge
                            if ( tiShiftPulse_u32 > (0xFFFFFFuL - tiOffset_u32)) // if (offset+pulse > 0xFFFFFF)
                            {
                                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0xFFFFFFuL;  // write duty shadow register
                            }
                            else
                            {
                                GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = tiOffset_u32 + tiShiftPulse_u32;  // write offset + pulse as duty shadow register
                            }
                        }
                        // UPEN = Enable, see below all channels simultaneously
                        SignalBuffer_pst->period = tiOffset_u32;
                        SignalBuffer_pst->pulse =  tiShiftPulse_u32;
                    }
                }
                SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo]; // back to master buffer structure from global array
            }

            if (SignalBuffer_pst->immediate == 1 )     // master signal individual immediate activated ?
            {   // rba enhancement: signal individual immediate, restart output with new duty
                // Normally cn0 = per-2 would create a positive spike of one tick (pulse match) if (CN0 >= CM1),
                // avoid spike by setting CM1 to non-reachable 0xFFFFFF (MaxPeriod limited to 0xFFFFFE)
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = 0xFFFFFF;     // write duty register
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
                // UPEN = Enable, all channels simultaneously
                if (GtmSlaveUnit_u8 == GtmUnit_u8)
                {
                    // all channels on same TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL      = GtmGlobCtrlMstr_Enable_u32;
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }

                // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
                // because period compare match will not happen, so do "immediate" old school like.

                // Old algorithm CN0=per-1 does not work for a change from long period to short period
                // with new CM0, CM1 < current CN0 as this would create immediate compare event(s).
                // If these events happen in the same GTM tick as the per-1 setup, there is no period start event at all.
                // Use CN0=per-2 to spread both events and avoid positive spike of one tick
                // (pulse match because of CN0 >= CM1) by setting CM1 = 0xFFFFFF
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-2u;  // CN0 = CM0 - 2
                SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
                SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
                SignalBuffer_pst->pulse_old  = 0;

                SignalBuffer_pst->immediate = 0;            // signal individual immediate valid for one call only
            }
            else
            {
                // UPEN = Enable, all channels simultaneously
                if (GtmSlaveUnit_u8 == GtmUnit_u8)
                {
                    // all channels on same TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL      = GtmGlobCtrlMstr_Enable_u32;
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }
            }
        } // AtomIdx (Unit, Channel) valid
    }
    else
    {
        // other timer cells are not supported
    }
    // Even if (A)TomIdx (Unit, Channel) was invalid do no special error handling here, not worth it
    SignalBuffer_pst->period = tiPeriod_u32;   // new master parameter into signal buffer
    SignalBuffer_pst->pulse  = tiPulse_u32;
}


// ---------------------------------------
//! \brief Set period and duty cycle of given channel array
//!
//! This function sets the period and duty cycle for the shifted channels, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param ChannelNumber_pcauo [in]: Numeric identifier array of the PWM slaves
//! \param Period_uo [in]: period [ticks] of (master and) shift channel
//! \param DutyCycle_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as ChannelNumber_pcauo
//!
//! \return void
//!
// ---------------------------------------
void Pwm_GtmSetGroupPeriodAndDuty( const Pwm_ChannelType* ChannelNumber_pcauo, Pwm_PeriodType Period_uo, const uint16* DutyCycle_pcau16 )
{
    const Pwm_Prv_GtmChannelConfig_tst*  SignalTabGtm_pcst;
    const Pwm_Prv_ChannelConfig_tst*     SignalTab_pcst;
    Pwm_ChannelBufferType_tst* SignalBuffer_pst;
    Pwm_uint64                 tmp_u64;
    uint32                     tiPeriod_u32;        // period [ticks] for master and shift channel
    uint32                     tiPulse_u32=0;       // pulse for master channel [ticks]
    uint32                     tiShiftPulse_u32=0;  // pulse for shift channel [ticks]
#if ( (!defined PWM_CFG_SETGROUP_CENTER_ALIGNED) || (PWM_CFG_SETGROUP_CENTER_ALIGNED == 0) )
    uint32                     tiOffset_u32;
#endif
    uint32                     GtmGlobCtrlMstr_Enable_u32;
    uint32                     GtmGlobCtrlSlv_Enable_u32;
    Pwm_ChannelType            MasterChannelNumber_uo;
    uint16                     ShiftDutyCycle_u16;
    uint8                      GtmUnit_u8;
    uint8                      GtmChannel_u8;
    uint8                      GtmTgcMaster_u8;
    uint8                      GtmTgcSlave_u8;
    uint8                      SlaveShiftChanNum_u8 = 0;
//    uint32 Pwm_Api_Start_u32;
//    uint32 Pwm_Api_Stop_u32;

    // As ChannelNumber_pcauo is an array of slave channels, get master number from buffer
    // master is still necessary as sync channel, master number is copied during Ini to each slave buffer
    // simply use first array entry
    MasterChannelNumber_uo = Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_pcauo[0]].master_id;
    // Get master channel configuration of Gtm features
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[MasterChannelNumber_uo];
    // Get master channel configuration
    SignalTab_pcst =    &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[MasterChannelNumber_uo];

    // Get master channel buffer
    SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo];    // get buffer structure from global array
    tiPeriod_u32 = Period_uo;

    // Get number of slave shift channels from configuration table
    SlaveShiftChanNum_u8   = SignalTab_pcst->Pwm_Cfg_ShiftContainer_cpcst->Pwm_Cfg_ShiftChanNum_cu8;

    //  Update sequence:
    //  UPEN_CTRL[z] = False
    //  Write SR0, SR1 and CLK_SRC_SR
    //  UPEN_CTRL[z] = True

    if (tiPeriod_u32 == 0u)
    {
       // ARREF: PWM150
       // If the period is set to zero the setting of the duty-cycle is not
       // relevant. In this case the output shall be zero (zero percent
       // duty-cycle).
       // Derived behavior: treat 0 as an error (harms system if interrupts are enabled),
       // set period to minimum useful ticks (10000).
       // Next function call with period > 0 may take up to 10000 ticks until new values are active
       tiPeriod_u32 = 10000u;
    }

    if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM))  // TOM channel 16bit timing register
    {
        if (rba_Gtm_GetTomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
        {
            uint8 GtmSlaveUnit_u8 = GtmUnit_u8;    // assume no GtmUnit_u8 overlap

            if (tiPeriod_u32 > 0xFFFEuL)  // 16bit limitation TOM (ticks)
            {
                tiPeriod_u32 = 0xFFFEuL;  // but reserve value 0xFFFF for non-reachable shift-slave pulse end event (= 0%)
            }

            // calculate TGC register index for UPEN_CTRL (0 = TOM0...7; 1 = TOM8...15)
            GtmTgcMaster_u8 = (uint8)(0x1u & (GtmChannel_u8 >> 3u));
            GtmTgcSlave_u8  = GtmTgcMaster_u8;    //  assume no TGC overlap

//            Pwm_Api_Start_u32 = GTM.TBU_CH0_BASE; // [50ns]
            // UPEN = Disable
            GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL
               = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);

            SignalBuffer_pst->period_old = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
            SignalBuffer_pst->pulse_old  = GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
            SignalBuffer_pst->next_period_distance = SignalBuffer_pst->period_old - GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
            SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]

            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
            GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register

            // collect all Enable bits for simultaneous setting
            GtmGlobCtrlMstr_Enable_u32 = (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmChannel_u8);
            GtmGlobCtrlSlv_Enable_u32  = 0;     // default: no slave, write of 0 does nothing

            {
                uint8  SlaveChanCnt_u8;
                uint8  GtmSlaveChannel_u8;
                uint32 SlaveShift_Id_u32;
                uint32 PulseStartEdge_u32;
                uint32 PulseEndEdge_u32;
                rba_Gtm_TomId_ten SlaveShift_TomIdx_en;

                // loop over all slave signals of parameter ChannelNumber_pcauo
                for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                {
                    SlaveShift_Id_u32    = ChannelNumber_pcauo[SlaveChanCnt_u8];
                    SignalBuffer_pst     = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];  // get slave buffer structure from global array
#if ( (!defined PWM_CFG_SETGROUP_CENTER_ALIGNED) || (PWM_CFG_SETGROUP_CENTER_ALIGNED == 0) )
                    tiOffset_u32         = SignalBuffer_pst->slave_offset;
#endif
                    // script takes care about GTM errata regarding CM0 = 0 or 1, min_value_offset = 2 ticks
                    SlaveShift_TomIdx_en = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en;

                    // check for valid GTM signal id, get GTM unit and channel number
                    // stop slave channel is not supported
                    if ((rba_Gtm_GetTomIdx(SlaveShift_TomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                        /*&& (SignalBuffer_pst->ChanStop == FALSE)*/)
                    {
                        GtmTgcSlave_u8 = (uint8)(0x1u & (GtmSlaveChannel_u8 >> 3u));
                        if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
                        {
                            // collect all Enable bits for simultaneous setting in Master TGC
                            GtmGlobCtrlMstr_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                        }
                        else
                        {
                            // Master / Slave in different TGC: TomX_ch7, TomX_ch8 or TomX_ch15, TomX+1_ch0
                            // collect all Enable bits for simultaneous setting in Slave TGC
                            GtmGlobCtrlSlv_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);
                        }

                        // UPEN = Disable
                        GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL
                           = (uint32)PWM_RB_GTMREG_DISABLE << RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(GtmSlaveChannel_u8);

                        // get duty cycle from parameter array
                        ShiftDutyCycle_u16 = DutyCycle_pcau16[SlaveChanCnt_u8];

                        // calculate slave pulse
                        if (ShiftDutyCycle_u16 < 0x8000u) // duty < 100% ?
                        {
                            if (ShiftDutyCycle_u16 != 0u)
                            {
                                // duty != 0
                                // ((DC * Per) + 0.5 ) / 100%  // max value = 0x7FFEC001/0x8000 = 0xFFFD
                                tiShiftPulse_u32 = (uint32)((( (uint32)ShiftDutyCycle_u16 * tiPeriod_u32)) + (uint32)0x4000) >> 15u;
                            }
                            else
                            {
                                // duty = 0%, GTM-IP-120
                                // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%

                                // CM1 match will be set to offset + 0
                                tiShiftPulse_u32 = 0;
                            }
                        }
                        else
                        {
                            // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
                            // both pulse and period event/ISR on period boundary
                            // tiPulse_u32 = tiPeriod_u32 +1;
                            // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
                            // workaround: set pulse = period for 100%
                            // generates both pulse and period event/ISR on period boundary
                            // CM1 match will be set to offset + period and will never be reached, only active edge on CM0 happens = 100%
                            tiShiftPulse_u32 = tiPeriod_u32;
                        }

                        if (tiShiftPulse_u32 == 0u)
                        {
                            // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                            // Even MAXPERIOD is limited to 0xFFFE, means 0xFFFF is reserved for slave shift 0%
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFF; // write offset as period shadow register
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0x2;    // write offset as duty shadow register
                        }
                        else
                        {
#if ( (defined PWM_CFG_SETGROUP_CENTER_ALIGNED) && (PWM_CFG_SETGROUP_CENTER_ALIGNED == 1) )
                            // center aligned
                            // pulse start = period/2 - pulse/2
                            // pulse end = period/2 + pulse/2 = pulse start + pulse
                            PulseStartEdge_u32 = (tiPeriod_u32 - tiShiftPulse_u32) >> 1u;
                            if (PulseStartEdge_u32 < 2u)
                            {
                                // take care about GTM errata regarding CM0 = 0 or 1, min_value = 2 ticks
                                PulseStartEdge_u32 = 2u;
                            }
#else
                            // left aligned
                            PulseStartEdge_u32 = tiOffset_u32;
#endif
                            PulseEndEdge_u32 = PulseStartEdge_u32 + tiShiftPulse_u32;
                            if (PulseEndEdge_u32 >= tiPeriod_u32)
                            {
                                // CM1 match will be set to > period and will never be reached,
                                // only active edge on CM0 happens = 100%
                                PulseEndEdge_u32 = tiPeriod_u32 +1u;
                            }

                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = PulseStartEdge_u32; // write offset as period shadow register
                            GTM.TOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = PulseEndEdge_u32;  // write offset + pulse as duty shadow register
                        }
                        // UPEN = Enable, see below all channels simultaneously
                        SignalBuffer_pst->period = tiPeriod_u32;
                        SignalBuffer_pst->pulse =  tiShiftPulse_u32;
                    }
                }
                SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo]; // back to master buffer structure from global array
            }

            if (SignalBuffer_pst->immediate == 1 )     // master signal individual immediate activated ?
            {   // rba enhancement: signal individual immediate, restart output with new duty
                // Normally cn0 = per-2 would create a positive spike of one tick (pulse match) if (CN0 >= CM1),
                // avoid spike by setting CM1 to non-reachable 0xFFFF (MaxPeriod limited to 0xFFFE)
                GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = 0xFFFF;  // write duty register
                GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register

                // UPEN = Enable, all channels simultaneously
                if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
                {
                    // all channels on same TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                    GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }

//                Pwm_Api_Stop_u32 = GTM.TBU_CH0_BASE; // [50ns]
                // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
                // because period compare match will not happen, so do "immediate" old school like.

                // Old algorithm CN0=per-1 does not work for a change from long period to short period
                // with new CM0, CM1 < current CN0 as this would create immediate compare event(s).
                // If these events happen in the same GTM tick as the per-1 setup, there is no period start event at all.
                // Use CN0=per-2 to spread both events and avoid positive spike of one tick
                // (pulse match because of CN0 >= CM1) by setting CM1 = 0xFFFF
                GTM.TOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-2u;  // CN0 = CM0 - 2
                SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
                SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
                SignalBuffer_pst->pulse_old  = 0;

                SignalBuffer_pst->immediate = 0;            // signal individual immediate valid for one call only
            }
            else
            {
                // UPEN = Enable, all channels simultaneously
                if (GtmTgcSlave_u8 == GtmTgcMaster_u8)
                {
                    // all channels on same TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.TOM[GtmUnit_u8].TGC[GtmTgcMaster_u8].GLB_CTRL     = GtmGlobCtrlMstr_Enable_u32;
                    GTM.TOM[GtmSlaveUnit_u8].TGC[GtmTgcSlave_u8].GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }
//                Pwm_Api_Stop_u32 = GTM.TBU_CH0_BASE; // [50ns]
            }
//            Pwm_Api_RuntimeNS_u32 = 50 * ((Pwm_Api_Stop_u32 - Pwm_Api_Start_u32) & 0x7FFFFFF); // [50ns]
        } // TomIdx (Unit, Channel) valid
    }
    else if ((SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM))  // ATOM channel 24bit timing register
    {
        if (rba_Gtm_GetAtomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
        {
            uint8 GtmSlaveUnit_u8 = GtmUnit_u8;    // assume no GtmUnit_u8 overlap

            if (tiPeriod_u32 > 0xFFFFFEuL)  // 24bit limitation ATOM (ticks)
            {
                tiPeriod_u32 = 0xFFFFFEuL;  // but reserve value 0xFFFFFF for non-reachable shift-slave pulse end event (= 0%)
            }

//            Pwm_Api_Start_u32 = GTM.TBU_CH0_BASE; // [50ns]
            // UPEN = Disable
            // GLB_CTRL = | UPEN | RST |
            GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmChannel_u8 << 1u) +16u);
            SignalBuffer_pst->period_old = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0;
            SignalBuffer_pst->pulse_old  = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1;
            SignalBuffer_pst->next_period_distance = SignalBuffer_pst->period_old - GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0;
            SignalBuffer_pst->tb0_new_sr = GTM.TBU_CH0_BASE; // [50ns]

            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0 = tiPeriod_u32; // write period shadow register
            GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR1 = tiPulse_u32;  // write duty shadow register

            // collect all Enable bits for simultaneous setting
            GtmGlobCtrlMstr_Enable_u32 = (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmChannel_u8 << 1u) +16u);
            GtmGlobCtrlSlv_Enable_u32  = 0;     // default: no slave, write of 0 does nothing

            {
                uint8  SlaveChanCnt_u8;
                uint8  GtmSlaveChannel_u8;
                uint32 SlaveShift_Id_u32;
                uint32 PulseStartEdge_u32;
                uint32 PulseEndEdge_u32;
                rba_Gtm_AtomId_ten SlaveShift_AtomIdx_en;

                // loop over all slave signals of parameter ChannelNumber_pcauo
                for (SlaveChanCnt_u8=0; SlaveChanCnt_u8 < SlaveShiftChanNum_u8; SlaveChanCnt_u8++ )
                {
                    SlaveShift_Id_u32    = ChannelNumber_pcauo[SlaveChanCnt_u8];
                    SignalBuffer_pst     = &Pwm_PBcfg_ChannelBuffer_ast[SlaveShift_Id_u32];  // get slave buffer structure from global array
#if ( (!defined PWM_CFG_SETGROUP_CENTER_ALIGNED) || (PWM_CFG_SETGROUP_CENTER_ALIGNED == 0) )
                    tiOffset_u32         = SignalBuffer_pst->slave_offset;
#endif
                    // script takes care about GTM errata regarding CM0 = 0 or 1, min_value_offset = 2 ticks
                    SlaveShift_AtomIdx_en = (&(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[SlaveShift_Id_u32])->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en;

                    // check for valid GTM signal id, get GTM unit and channel number
                    // stop slave channel is not supported
                    if ((rba_Gtm_GetAtomIdx(SlaveShift_AtomIdx_en, &GtmSlaveUnit_u8, &GtmSlaveChannel_u8) != E_NOT_OK)
                        /*&& (SignalBuffer_pst->ChanStop == FALSE)*/)
                    {
                        if (GtmSlaveUnit_u8 == GtmUnit_u8)
                        {
                            // collect all Enable bits for simultaneous setting in Master TGC
                            GtmGlobCtrlMstr_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                        }
                        else
                        {
                            // Master / Slave in different TGC: AtomX_ch7, AtomX+1_ch0
                            // collect all Enable bits for simultaneous setting in Slave TGC
                            GtmGlobCtrlSlv_Enable_u32 |= (uint32)PWM_RB_GTMREG_ENABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);
                        }
                        // UPEN = Disable
                        GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = (uint32)PWM_RB_GTMREG_DISABLE << (((uint32)GtmSlaveChannel_u8 << 1u) +16u);

                        // get duty cycle from parameter array
                        ShiftDutyCycle_u16 = DutyCycle_pcau16[SlaveChanCnt_u8];

                        // calculate slave pulse
                        if (ShiftDutyCycle_u16 < 0x8000u) // duty < 100% ?
                        {
                            if (ShiftDutyCycle_u16 != 0u)
                            {
                                // duty != 0
                                // ((DC * Per) + 0.5 ) / 100%  // Per = 24bit; max value = 0x7FFEFFC001/0x8000 = 0xFFFDFF
                                tmp_u64 = (Pwm_uint64)((( (Pwm_uint64)ShiftDutyCycle_u16) * ( (Pwm_uint64)tiPeriod_u32)) + (Pwm_uint64)0x4000) >> 15u;
                                tiShiftPulse_u32 = (uint32)tmp_u64;
                            }
                            else
                            {
                                // duty = 0%, GTM-IP-120
                                // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%

                                // CM1 match will be set to offset + 0
                                tiShiftPulse_u32 = 0;
                            }
                        }
                        else
                        {
                            // DutyCycle_u16 = 100% (0x8000), set pulse > period to avoid
                            // both pulse and period event/ISR on period boundary
                            // tiPulse_u32 = tiPeriod_u32 +1;
                            // ERRATUM GTM-IP-46/47 for V1.3 (a)tom_cm1 > (a)tom_cm0 for 100% works but blocks immediate 0% afterwards,
                            // workaround: set pulse = period for 100%
                            // generates both pulse and period event/ISR on period boundary
                            // CM1 match will be set to offset + period and will never be reached, only active edge on CM0 happens = 100%
                            tiShiftPulse_u32 = tiPeriod_u32;
                        }

                        if (tiShiftPulse_u32 == 0u)
                        {
                            // set active edge CM0 after period event, so it will never be reached, only passive edge on CM1 happens = 0%
                            // Even MAXPERIOD is limited to 0xFFFFFE, means 0xFFFFFF is reserved for slave shift 0%
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = 0xFFFFFF; // write offset as period shadow register
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = 0x2;      // write offset as duty shadow register
                        }
                        else
                        {
#if ( (defined PWM_CFG_SETGROUP_CENTER_ALIGNED) && (PWM_CFG_SETGROUP_CENTER_ALIGNED == 1) )
                            // center aligned
                            // pulse start = period/2 - pulse/2
                            // pulse end = period/2 + pulse/2 = pulse start + pulse
                            PulseStartEdge_u32 = (tiPeriod_u32 - tiShiftPulse_u32) >> 1u;
                            if (PulseStartEdge_u32 < 2u)
                            {
                                // take care about GTM errata regarding CM0 = 0 or 1, min_value = 2 ticks
                                PulseStartEdge_u32 = 2u;
                            }
#else
                            // left aligned
                            PulseStartEdge_u32 = tiOffset_u32;
#endif
                            PulseEndEdge_u32 = PulseStartEdge_u32 + tiShiftPulse_u32;
                            if (PulseEndEdge_u32 >= tiPeriod_u32)
                            {
                                // CM1 match will be set to > period and will never be reached,
                                // only active edge on CM0 happens = 100%
                                PulseEndEdge_u32 = tiPeriod_u32 +1u;
                            }

                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR0 = PulseStartEdge_u32; // write offset as period shadow register
                            GTM.ATOM[GtmSlaveUnit_u8].CH[GtmSlaveChannel_u8].SR1 = PulseEndEdge_u32;  // write offset + pulse as duty shadow register
                        }
                        // UPEN = Enable, see below all channels simultaneously
                        SignalBuffer_pst->period = tiPeriod_u32;
                        SignalBuffer_pst->pulse =  tiShiftPulse_u32;
                    }
                }
                SignalBuffer_pst = &Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo]; // back to master buffer structure from global array
            }

            if (SignalBuffer_pst->immediate == 1 )     // master signal individual immediate activated ?
            {   // rba enhancement: signal individual immediate, restart output with new duty
                // Normally cn0 = per-2 would create a positive spike of one tick (pulse match) if (CN0 >= CM1),
                // avoid spike by setting CM1 to non-reachable 0xFFFFFF (MaxPeriod limited to 0xFFFFFE)
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = 0xFFFFFF;     // write duty register
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = tiPeriod_u32; // write period register
                // UPEN = Enable, all channels simultaneously
                if (GtmSlaveUnit_u8 == GtmUnit_u8)
                {
                    // all channels on same TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL      = GtmGlobCtrlMstr_Enable_u32;
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }

//                Pwm_Api_Stop_u32 = GTM.TBU_CH0_BASE; // [50ns]
                // FUPD + HOST_TRIG does not work for active (period) edge, even with CN0_RST,
                // because period compare match will not happen, so do "immediate" old school like.

                // Old algorithm CN0=per-1 does not work for a change from long period to short period
                // with new CM0, CM1 < current CN0 as this would create immediate compare event(s).
                // If these events happen in the same GTM tick as the per-1 setup, there is no period start event at all.
                // Use CN0=per-2 to spread both events and avoid positive spike of one tick
                // (pulse match because of CN0 >= CM1) by setting CM1 = 0xFFFFFF
                GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CN0 = tiPeriod_u32-2u;  // CN0 = CM0 - 2
                SignalBuffer_pst->next_period_distance = 1; // minimum value to notice first period for Snapshot()
                SignalBuffer_pst->period_old = 0;           // mark old pulse values as invalid, to complex for calculation
                SignalBuffer_pst->pulse_old  = 0;

                SignalBuffer_pst->immediate = 0;            // signal individual immediate valid for one call only
            }
            else
            {
                // UPEN = Enable, all channels simultaneously
                if (GtmSlaveUnit_u8 == GtmUnit_u8)
                {
                    // all channels on same TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlMstr_Enable_u32;
                }
                else
                {
                    // master and slave are on different TGC
                    GTM.ATOM[GtmUnit_u8].AGC.GLB_CTRL      = GtmGlobCtrlMstr_Enable_u32;
                    GTM.ATOM[GtmSlaveUnit_u8].AGC.GLB_CTRL = GtmGlobCtrlSlv_Enable_u32;
                }
//                Pwm_Api_Stop_u32 = GTM.TBU_CH0_BASE; // [50ns]
            }
//            Pwm_Api_RuntimeNS_u32 = 50 * ((Pwm_Api_Stop_u32 - Pwm_Api_Start_u32) & 0x7FFFFFF); // [50ns]
        } // AtomIdx (Unit, Channel) valid
    }
    else
    {
        // other timer cells are not supported
    }
    // Even if (A)TomIdx (Unit, Channel) was invalid do no special error handling here, not worth it
    SignalBuffer_pst->period = tiPeriod_u32;   // new master parameter into signal buffer
    SignalBuffer_pst->pulse  = tiPulse_u32;

//    if ( Pwm_Api_MaxRuntimeNS_u32 < Pwm_Api_RuntimeNS_u32) // [1ns]
//    {
//        Pwm_Api_MaxRuntimeNS_u32 = Pwm_Api_RuntimeNS_u32; // [1ns]
//    }
}


# define  PWM_STOP_SEC_CODE
# include PWM_MEMMAP_H

//-------------------- End of Code -------------------------------------------

#endif

//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
