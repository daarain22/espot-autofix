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
  *    Administrative Information (automatically filled in by [N]estor)   *
  *************************************************************************
  *
  * $Filename__:$
  *
  * $Author____:$
  *
  * $Function__:$
  *
  *************************************************************************
  * $Repository:$
  * $User______:$
  * $Date______:$
  * $Class_____:$
  * $Name______:$
  * $Variant___:$
  * $Revision__:$
  * $Type______:$
  * $State_____:$
  *************************************************************************
  *
  * $FDEF______:$
  *
  *************************************************************************
  * Points to be taken into consideration when/if the C-module is modified:
  *
  * $LinkTo____:$
  *
  *************************************************************************
  * List Of Changes
  *
  * $History$
  *
  *************************************************************************
 </RBHead>*/



 /* Include Headerfiles */
 /* ====================*/


#include "common.h"

#include "epmhagclk_gen_inf.h"
#include "epmhwe_adap.h"


 /************************************************************************/
 /*                 Check of system constants used in this module        */
 /************************************************************************/
#ifndef CAS_I1_SY
    #error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_O1_SY
    #error >>>> 'CAS_O1_SY' not defined!
#endif

#ifndef CRS_BACKUP_SY
  #error >>>> 'CRS_BACKUP_SY' not defined !
#endif

 /************************************************************************/
 /*                 Module Internal Definitions                          */
 /************************************************************************/


 /* Define-Constants                                                     */
 /* ================
                                                */
#define PDRNG_MSK                          (1 << 13)
#define PDSIGN_MSK                         (1 << 12)

// Offset size of RAM region 2
#define OSS_MSK                             0x00000100

#define WSYN_MSK                            0x40000000                  // WSYN-Bit
#define SYN_T_VAL_ONE_MSK                   0x00002000                  // SYN_T    -Wert 1
#define SYN_T_OLD_ONE_MSK                   0x00010000                  // SYN_T_OLD-Wert 1
// For setting of actual and old SYN_T value in NUTC register of DPLL to one
#define SYN_T_RNG_MSK                       0x0007E000
#define SYN_T_SET_MSK                      (SYN_T_VAL_ONE_MSK | SYN_T_OLD_ONE_MSK | WSYN_MSK)

/*
 ***************************************************************************************************
 * Definition of bit masks for DPLL CTRL_0 and CTRL_1 registers
 ***************************************************************************************************
 */

#define DPLL_CTRL_0_IFP_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_IFP_POS)    // Input Filter Position,
                                                                        // 0: Filter based on Time
                                                                        // 1: Filter based on sub
                                                                        // incs (micro ticks)
#define DPLL_CTRL_0_AMS_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_AMS_POS)    // Adapt mode for state:
                                                                        // values for physical
                                                                        // deviation are used
#define DPLL_CTRL_0_AMT_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_AMT_POS)    // Adapt mode for trigger:
                                                                        // values for physical
                                                                        // deviation are used
#define DPLL_CTRL_0_IDS_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_IDS_POS)    // Input delay for state:
                                                                        // filter delay from the TIM
                                                                        // channels are used for
                                                                        // time stamp calculation
#define DPLL_CTRL_0_IDT_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_IDT_POS)    // Input delay for trigger:
                                                                        // filter delay from the TIM
                                                                        // channels are used for
                                                                        // time stamp calculation
#define DPLL_CTRL_0_SEN_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_SEN_POS)    // State input enable
#define DPLL_CTRL_0_TEN_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_TEN_POS)    // Trigger input enable
#define DPLL_CTRL_0_RMO_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_0_RMO_POS)    // Refernce mode: selection
                                                                        // of the input signal for
                                                                        // the DPLL
                                                                        // 0: normal mode, input
                                                                        //    signal is trigger
                                                                        // 1: emergency mode, input
                                                                        //    signal is state

#define DPLL_CTRL_1_DMO_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_1_DMO_POS)    // DPLL mode select
                                                                        // 0: Automatic End Mode
                                                                        // 1: Continuous  Mode
#define DPLL_CTRL_1_DEN_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_1_DEN_POS)    // DPLL enable
#define DPLL_CTRL_1_COA_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_1_COA_POS)    // Correction strategy in
                                                                        // automatic end mode
                                                                        // 0: max freq is used for
                                                                        // correction
                                                                        // 1: missing ticks are
                                                                        // distributed (Mixed Mode)
#define DPLL_CTRL_1_PIT_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_1_PIT_POS)    // Plausibility window for
                                                                        // trigger signal
                                                                        // 0: plaus value is
                                                                        //    position related
                                                                        // 1: plaus value is time
                                                                        //    related
#define DPLL_CTRL_1_SGE1_MSK    (1<<RBA_REG_GTM_DPLL_CTRL_1_SGE1_POS)   // Sub-Inc generator 1
                                                                        // enable (Trigger)
#define DPLL_CTRL_1_DLM1_MSK    (1<<RBA_REG_GTM_DPLL_CTRL_1_DLM1_POS)   // Direct load mode for Sub-
                                                                        // Inc gen 1 (Trigger)
#define DPLL_CTRL_1_PCM1_MSK    (1<<RBA_REG_GTM_DPLL_CTRL_1_PCM1_POS)   // Pulse corection mode for
                                                                        // trigger
                                                                        // 0: DPLL does not use
                                                                        //    values in MPVAL1
                                                                        // 1: DPLL uses values
                                                                        //    in MPVAL1
#define DPLL_CTRL_1_SGE2_MSK    (1<<RBA_REG_GTM_DPLL_CTRL_1_SGE2_POS)   // Sub-Inc generator 2
                                                                        // enable (State)
#define DPLL_CTRL_1_DLM2_MSK    (1<<RBA_REG_GTM_DPLL_CTRL_1_DLM2_POS)   // Direct load mode for Sub-
                                                                        // Inc gen 2 (State)
#define DPLL_CTRL_1_PCM2_MSK    (1<<RBA_REG_GTM_DPLL_CTRL_1_PCM2_POS)   // Pulse corection mode for
                                                                        // state
                                                                        // 0: DPLL does not use
                                                                        //    values in MPVAL2
                                                                        // 1: DPLL uses values
                                                                        //    in MPVAL2
#define DPLL_CTRL_1_SWR_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_1_SWR_POS)    // Software reset for DPLL
#define DPLL_CTRL_1_SYSF_MSK    (1<<RBA_REG_GTM_DPLL_CTRL_1_SYSF_POS)   // Syn_NS for FULL_SCALE
                                                                        // 0: profile for state is
                                                                        //    used for half scale
                                                                        // 1: profile for state is
                                                                        //    used for full scale
#define DPLL_CTRL_1_TS0_HRS_MSK (1<<RBA_REG_GTM_DPLL_CTRL_1_TS0_HRS_POS)// Time stamp high res. for
                                                                        // state
#define DPLL_CTRL_1_TS0_HRT_MSK (1<<RBA_REG_GTM_DPLL_CTRL_1_TS0_HRT_POS)// Time stamp high res. for
                                                                        // trigger
#define DPLL_CTRL_1_SMC_MSK     (1<<RBA_REG_GTM_DPLL_CTRL_1_SMC_POS)    // Synchronous motor control
#define DPLL_CTRL_1_SSL_MSK     (0x03<<RBA_REG_GTM_DPLL_CTRL_1_SSL_POS) // State slope select
                                                                        // 00: no slope selelcted
                                                                        // 01: rising edge
                                                                        // 10: falling edge
                                                                        // 11: both edges
#define DPLL_CTRL_1_TSL_MSK     (0x03<<RBA_REG_GTM_DPLL_CTRL_1_TSL_POS) // Trigger slope select
                                                                        // 00: no slope selelcted
                                                                        // 01: rising edge
                                                                        // 10: falling edge
                                                                        // 11: both edges

#define DPLL_AOSV_2C_MSK        (0xFF << RBA_REG_GTM_DPLL_AOSV_2_AOSV_2c_POS)
#define DPLL_AOSV_2C_SHFT       (RBA_REG_GTM_DPLL_AOSV_2_AOSV_2c_POS-6)

#define MAP_CTRL_TSEL_MSK       (1 << RBA_REG_GTM_MAP_CTRL_TSEL_POS)    // Trigger Signal Output
                                                                        // (0 -> Tim 0 channel 0 is
                                                                        // selected)
#define GTM_MAP_CTRL_SSL_MSK    (0x07 << RBA_REG_GTM_MAP_CTRL_SSL_POS)  // State Signal Output

#define MAP_CTRL_TSPP0_EN_MSK   (1 << RBA_REG_GTM_MAP_CTRL_TSPP0_EN_POS)// Enable Submodule TSPP0

#define MAP_CTRL_TSPP0_I0V_MSK  (1 << RBA_REG_GTM_MAP_CTRL_TSPP0_I0V_POS)
#define MAP_CTRL_TSPP0_I1V_MSK  (1 << RBA_REG_GTM_MAP_CTRL_TSPP0_I1V_POS)
#define MAP_CTRL_TSPP0_I2V_MSK  (1 << RBA_REG_GTM_MAP_CTRL_TSPP0_I2V_POS)



// Definition of bit masks for DPLL registers
#define DPLL_STATUS_FTD_MSK     (1<<RBA_REG_GTM_DPLL_STATUS_FTD_POS)    // First trigger detected


// Compare in CCU0 only against TBU_TS0 - time based
#define CTRL_CCU0CMP_MSK        0x01000081
/*                                 |    ||
                                   |    |+--- Mode select:  1=SOMC mode
                                   |    +---- ATOM control bits 2 to 4 (ACB42):
                                   |          010=Compare in CCU0 only against TBU_TS0
                                   |          Compare against time base
                                   +--------- TRIGOUT (Trigger output selection):
                                              1 = TRIGOUT is TRIG_CCU0
*/

// Compare in CCU1 only against TBU_TS1 - angle based
#define CTRL_CCU1CMP_MSK        0x010000C1
/*                                 |    ||
                                   |    |+--- Mode select:  1=SOMC mode
                                   |    +---- ATOM control bits 2 to 4 (ACB42):
                                   |          011=Compare in CCU1 only against TBU_TS1
                                   |          Compare against angle base
                                   +--------- TRIGOUT (Trigger output selection):
                                              1 = TRIGOUT is TRIG_CCU0
*/

#define DPLL_RAM2_BLOCKSIZE     128        // RAM2 block sizes of the DPLL are 128, 256, 512, 1024
                                           // For further calculation during initialization
                                           // the definition of the min. block size is needed

#define DPLL_CH_MODE_MSK        0x0000000F


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


#if (CRS_TAA_SY > 0)
EpmHAgClk_TAACor_t            EpmHAgClk_TAACor_s[EPMHCRS_NUMINCMAX];
#endif

rba_Reg_GTM_Atom_Channel_tst* EpmHAgClk_dPllCor_PtrAtomChan;    // Pointer to ATOM channel
uint32                        EpmHAgClk_idxAdtOffs;             // Ram2b offset


/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */


void EpmHAgClk_Gen_DPLLCor_Proc_Isr (void);
void EpmHAgClk_Gen_RelsIAP_Proc_10ms (void);


 /* Local Prototypes (attribute static)  */
 /* ==================================== */

LOCAL_INLINE void   EpmHAgClk_Gen_StoreAddTick (void);
LOCAL_INLINE void   EpmHAgClk_Gen_SelSrcState (rba_Gtm_TimId_ten Epm_GtmId_Tim);
LOCAL_INLINE void   EpmHAgClk_Gen_SetPulsCor4DPLL (void);
LOCAL_INLINE void   EpmHAgClk_Gen_SetDPLLCorIntrpt (uint16 nrAgTicks);
LOCAL_INLINE sint16 EpmHAgClk_Gen_TickCorrnGap(sint16 ctIncStrt, sint16 numGap);
LOCAL_INLINE uint32 EpmHAgClk_Gen_MapActvEdge (uint8 actvEdge);

#if (CRS_TAA_SY > 0)
LOCAL_INLINE void   EpmHAgClk_Gen_SetStateTAACor(sint16 ctInc, sint16 phiIncCor);
#endif


 /*
 ***************************************************************************************************
 * EpmHAgClk_Gen_Init
 *
 * This function initalizes DPLL
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_Init (void)
{
    uint8  atomNum;
    uint8  atomChanNum;
    uint32 numTriggerEvents;
    uint32 dpllRegister;
    uint32 num_SYN_NT;
    uint32 ram2OffsetSize = 0;
    uint32 numRAM2Size;
    uint32 actEdge = 0;

    // Reset DPLL
    // This sequence is important: first disable, than reset. Commands must be separate
    // Disable the DPLL and initialize all bits
    GTM.DPLL_CTRL[1] = 0x00000000;
    // Trigger reset in the DPLL
    GTM.DPLL_CTRL[1] = DPLL_CTRL_1_SWR_MSK;

    #if (MCU_RB_MACHINE_FAM  == MCU_RB_IFX_UC1)
        // default values will be zero and IRQ_MODE for JDP will be in level mode
        GTM.DPLL_IRQ_MODE = 0x2;
    #endif

    /*
    ************************************************************************************************
    *   Setup of DPLL control register 0 (GTM.DPLL_CTRL[0])
    ************************************************************************************************
    */

    // Configure Trigger signal (Crank signal)
    // build up register configuration for control register 0
    // Calulate nummer of micro-ticks per increment - MLT value = number of ticks - 1
    EpmHAgClk_numAgTicksPerInc = (uint16)(EPM_PHIMAX / (EPM_NUMCRSREVWCY * EpmHCrS_numInc_Var));

    // Calculate number of trigger events - number of edges per revolution
    // The number of nominal TRIGGER events is the binary value plus 1.
    // This value can only be written when the DPLL is disabled
    numTriggerEvents = EpmHCrS_numInc_Var - 1;

    // prepare register content

    // nominal increment (number of ticks -1)
    dpllRegister =  (uint32)(EpmHAgClk_numAgTicksPerInc - 1);
    // number of edges per half scale
    dpllRegister |= (numTriggerEvents << RBA_REG_GTM_DPLL_CTRL_0_TNU_POS);
    // State enable (cam shaft)
    dpllRegister |= DPLL_CTRL_0_SEN_MSK;
    // Trigger enable (crank shaft)
    dpllRegister |= DPLL_CTRL_0_TEN_MSK;
    // Adapt mode for trigger -> used for additional ticks and for TAA
    dpllRegister |= DPLL_CTRL_0_AMT_MSK;

    // Write HW-register
    GTM.DPLL_CTRL[0] = dpllRegister;


    /*
    ************************************************************************************************
    *   Setup of DPLL control register 1 (GTM.DPLL_CTRL[1])
    ************************************************************************************************
    */


    // Set number of missing increments for trigger (increments in gap multiplied by number of gaps)
    num_SYN_NT   = (uint32)(EpmHCrS_numIncGapMiss * EpmHCrS_numGap_Var);
    dpllRegister = (num_SYN_NT << RBA_REG_GTM_DPLL_CTRL_1_SYN_NT_POS);
    // Activate direct load mode
    dpllRegister |= DPLL_CTRL_1_DLM1_MSK;

    // Set active slope for the crank signal
    actEdge = EpmHAgClk_Gen_MapActvEdge (EpmHCrS_stActEdge);
    dpllRegister |= (uint32)(actEdge << RBA_REG_GTM_DPLL_CTRL_1_TSL_POS);

    // Configure State signal (cam shaft signal)
    // Use both slopes as active slopes
    dpllRegister |= 0x3UL << RBA_REG_GTM_DPLL_CTRL_1_SSL_POS;
    // Write HW-register
    GTM.DPLL_CTRL[1] = dpllRegister;

    /*
    ************************************************************************************************
    *   Configure DPLL environment
    ************************************************************************************************
    */

    // Set the DPLL Mode
    EpmHAgClk_Gen_SetAgClkMode (AUTOMATICEND_MODE);

    // Connect TIM0 channel0 to DPLL for Trigger signal
    GTM.MAP_CTRL = 0;

    // Connect TIM channel to DPLL for State signal
    #if ((CAS_I1_SY>0) || (CAS_O1_SY>0))
    // Auswahl sollte konfigurierbar sein !!
    EpmHAgClk_Gen_SelSrcState(EpmHCaS_gtmConf [EpmCaS_numPriCamShft].GTM_ID);
    #endif

    // set RAM2 region extension, RAM2 size depends on the device type
    // possible choises are 128, 256, 512, 1024 elements for the profile
    // This configuration has to be done when the DPLL is disabled
    numRAM2Size = (uint32)(((EpmHCrS_numInc_Var * EPM_NUMCRSREVWCY) - 1) / DPLL_RAM2_BLOCKSIZE);
    while (numRAM2Size > 0)
    {
        numRAM2Size = numRAM2Size >> 1;
        ram2OffsetSize++;
    }
    GTM.DPLL_OSW = ram2OffsetSize << RBA_REG_GTM_DPLL_OSW_OSS_POS;

    // RAM2c offset depends on the chosen RAM size
    // Offset needs to be masked by the 2C section and multiplied by 2^6 to calculate the offset
    EpmHAgClk_idxAdtOffs = (GTM.DPLL_AOSV_2 & DPLL_AOSV_2C_MSK) >> DPLL_AOSV_2C_SHFT;

    // Disable TBU_CH1
    GTM.TBU_CHEN     &= ~TBU_CHEN_ENDIS_CH1_MSK;
    // CH1 clk source is CMU_CLK7 = angle ctr forw./backw. counter mode
    GTM.TBU_CH1_CTRL  = DPLL_CH_MODE_MSK;
    // Enable TBU_CH1
    GTM.TBU_CHEN     |=  TBU_CHEN_ENDIS_CH1_MSK;


    /*
    ************************************************************************************************
    *   Configure ATOM for DPLL correction
    ************************************************************************************************
    */

    // Fetch ATOM unit and channel number used for DPLL correction
    if ((E_OK == rba_Gtm_GetAtomIdx(rba_Gtm_Atom_EpmHCrS_dPllCor, &atomNum, &atomChanNum)))
    {
        // Store the pointer to the ATOM Channel
        EpmHAgClk_dPllCor_PtrAtomChan = &(GTM.ATOM[atomNum].CH[atomChanNum]);

        // Enable ATOM channel
        GTM.ATOM[atomNum].AGC.ENDIS_CTRL |= (uint32)(2 << (2*(atomChanNum)));
        // Enable global control register for the channel
        GTM.ATOM[atomNum].AGC.GLB_CTRL = (uint32)(ATOM_AGC_GLB_CTRL_HOST_TRIG_MSK |
                                            (ATOM_AGC_GLB_CTRL_UPEN_CTRL0_EN_MSK<<(2*atomChanNum)));

        #if (MCU_RB_MACHINE_FAM  == MCU_RB_IFX_UC1)
            EpmHAgClk_dPllCor_PtrAtomChan->IRQ_MODE = 0x02;
        #endif
    }
    else
    {
        // No ATOM was configured or ATOM was configured incorrectly
        // -> Report to error tracer
        (void)EpmErr_TraceErrRprt (EPMHAGCLK_GEN_ID, EPMERR_RPRT_E, NOT_INITIALISED_DPLLCOR_ATOM,0);
    }
    // Set synchronisation state of Ram2c address pointer to FALSE
    EpmHAgClk_stAPTSyn = FALSE;

    // Write distribution of additional ticks from calibration to buffer
    EpmHAgClk_Gen_StoreAddTick();

    #if (CRS_TAA_SY > 0)
    // Initialization of TAA correction buffer and profile for crankshaft signal
    EpmHAgClk_Gen_TAA_Ini();
    #else
    // Initialisation of profile for crankshaft signal
    EpmHAgClk_Gen_SetProfTrigger ();
    #endif
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_StoreAddTick
 *
 * This function writes the distribution of additional ticks from calibration to buffer
 *
 * \param           none
 * \retval          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_StoreAddTick (void)
{
    uint idx;
    for (idx = 0; idx < EPMHAGCLK_ADDTICKBUF_SIZE; idx++)
    {
        EpmHAgClk_AddTick[idx] = EpmHAgClk_numAddTick_CA[idx];
    }
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_RstSynT
 * This function sets actual and old SYN_T value in NUTC register of DPLL to one
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_RstSynT (void)
{
    GTM.DPLL_NUTC  = ((GTM.DPLL_NUTC & ~SYN_T_RNG_MSK) | SYN_T_SET_MSK);
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetProfPtr
 * This function writes ADT_T profile address pointer (DPLL RAM2c)
 * \param           apt2c - pointer
 * \return          none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_SetProfPtr (sint16 apt2c)
{
    if (apt2c != EPMHCRS_POS_UNDEF)
    {
        // Set actual and old SYN_T value in NUTC register of DPLL to one
        EpmHAgClk_Gen_RstSynT();
        // Set APT2c pointer
        GTM.DPLL_APT_2C = ((uint32)apt2c) << 2;
        // Set synchronisation state of DPLL profile to TRUE
        EpmHAgClk_stAPTSyn = TRUE;
    }
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SelSrcState
 * This function connects the TIM channel for the State (cam signal) input with the DPLL.
 * The cam shaft signal, that is used for the backup mode shall be connected here.
 *
 * \param           Epm_GtmId_Tim - the TIM identifier for the input TIM
 *                   valid values are:
 *                   - TIM0 channel 1
 *                   - TIM0 channel 2
 *                   - TIM0 channel 3
 *                   - TIM0 channel 4
 *                   - TIM0 channel 5
 *
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_SelSrcState (rba_Gtm_TimId_ten Epm_GtmId_Tim)
{
    uint8   timModNum;
    uint8   timChanNum;

    if((E_OK == rba_Gtm_GetTimModNum(Epm_GtmId_Tim, &timModNum)))
    {
        if (timModNum == 0)
        {
            if((E_OK == rba_Gtm_GetTimChanNum(Epm_GtmId_Tim, &timChanNum)))
            {
                // Only TIM 0 channel 1 to 5 are allowed values
                if ((timChanNum > 0) && (timChanNum < 6))
                {
                    // Read out map control register
                    uint32  mapCtrl = GTM.MAP_CTRL;

                    // Clear State Signal Output Select
                    mapCtrl &= ~GTM_MAP_CTRL_SSL_MSK;

                    // Calculate state signal select
                    // 00: Channel 1
                    // 01: Channel 2
                    // ...
                    // 04: Channel 5

                    // Set state signal output select
                    mapCtrl |= (timChanNum - 1) << RBA_REG_GTM_MAP_CTRL_SSL_POS;

                    // write back map control register
                    GTM.MAP_CTRL = mapCtrl;
                }
                else
                {
                    // TIM can not be connected to the DPLL - wrong TIM number
                    // call ErrorTracer
                }
            }
        }
        else
        {
            // Wrong TIM Module number
            // -> Call Error TRacer
        }
    }
}


#if (CRS_BACKUP_SY > 0)
/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetTiPerBkupMode
 *
 * This function sets the increment period duration during backup mode.
 * \param           tiPer    - increment time period in [us].
 * \return          none.
 ***************************************************************************************************
 */
void EpmHAgClk_Gen_SetTiPerBkupMode(sint32 tiPer)
{
    // Calculate ADD_IN for ticks generation
    EpmHAgClk_Gen_UpdUTickTime (tiPer, AGCLK_FRQ_NORMAL);
}

#endif


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetPulsCor4DPLL
 *
 * This function programs a compare event based on the time base to sets up the PCM1 bit
 * This must be done because the DPLL can clear the PCM1 bit in case of higher prio of the TASI
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_SetPulsCor4DPLL (void)
{
    uint32 ti;
    // Clear notify bit to acknowledge the interrupt
    EpmHAgClk_dPllCor_PtrAtomChan->IRQ_NOTIFY = ATOMx_CHy_IRQ_NOTIFY_CCU0TC_MSK;

    // Read out SR0 register to unlock the HW.
    ti = EpmHAgClk_dPllCor_PtrAtomChan->SR0;
    // Compare in CCU0 only against TBU_TS0
    EpmHAgClk_dPllCor_PtrAtomChan->CTRL = CTRL_CCU0CMP_MSK;
    // Calculate the time, when the PCM Bit can be written
    ti = (uint32)((GTM.TBU_CH0_BASE >> 3) + EpmHwe_CnvTimeClockUS2Ticks ((sint32)EPM_SETPCM1));
    // Programm this time to the ATOM
    EpmHAgClk_dPllCor_PtrAtomChan->CM0 = ti & 0xFFFFFF;
    /* Enable interrupt */
    EpmHAgClk_dPllCor_PtrAtomChan->IRQ_EN = 0x1;
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetDPLLCorIntrpt
 *
 * Configure and enable the interrupt for the DPLL correction
 * Corresponding ISR:   EpmHAgClk_Gen_DPLLCor_Proc_Isr
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_SetDPLLCorIntrpt (uint16 nrAgTicks)
{
    uint32 nrAgTemp;
    // Clear notify bit to acknowledge the interrupt
    EpmHAgClk_dPllCor_PtrAtomChan->IRQ_NOTIFY = ATOMx_CHy_IRQ_NOTIFY_CCU1TC_MSK;
    // Read out SR1 register to unlock the HW.
    nrAgTemp = EpmHAgClk_dPllCor_PtrAtomChan->SR1;
    //Switch to ATOM angle base
    EpmHAgClk_dPllCor_PtrAtomChan->CTRL = CTRL_CCU1CMP_MSK;
    /* setup an ATOM channel to trigger ISR in order to change the DPLL frequency  */
    EpmHAgClk_dPllCor_PtrAtomChan->CM1 = (EpmHCrS_agActvEdge + nrAgTicks) & 0xFFFFFF;
    /* Enable interrupt */
    EpmHAgClk_dPllCor_PtrAtomChan->IRQ_EN = 0x2;

    PARAM_UNUSED (nrAgTemp);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_DPLLCor_Proc_Isr
 *
 * This interrupt sets up the frequency for angle clock generation
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_DPLLCor_Proc_Isr (void)
{
    uint32 phi;

    if (((EpmHAgClk_dPllCor_PtrAtomChan->IRQ_EN     & ATOMx_CHy_IRQ_EN_CCU0TC_MSK)     != 0) &&
        ((EpmHAgClk_dPllCor_PtrAtomChan->IRQ_NOTIFY & ATOMx_CHy_IRQ_NOTIFY_CCU0TC_MSK) != 0))
    {
        EpmHAgClk_dPllCor_PtrAtomChan->IRQ_NOTIFY = ATOMx_CHy_IRQ_NOTIFY_CCU0TC_MSK;
        // Use Pulse Correction values from MPVAL. DPLL uses MPVAL at next active edge to calculate
        // corrections.
        // Set PCM Bit now to activate this function
        // PCM Bit can not be set in the ISR at the active edge because of timing issues with DPLL
        GTM.DPLL_CTRL[1] |= (1 << RBA_REG_GTM_DPLL_CTRL_1_PCM1_POS);
        EpmHAgClk_dPllCor_PtrAtomChan->IRQ_EN = 0x0;
    }
    else if (((EpmHAgClk_dPllCor_PtrAtomChan->IRQ_EN     & ATOMx_CHy_IRQ_EN_CCU1TC_MSK)     != 0) &&
             ((EpmHAgClk_dPllCor_PtrAtomChan->IRQ_NOTIFY & ATOMx_CHy_IRQ_NOTIFY_CCU1TC_MSK) != 0))
    {
        // DPLL fast update after first gap
        // Correction value of angle clock is reached, switch back to normal freq.
        EpmHAgClk_dPllCor_PtrAtomChan->IRQ_NOTIFY = ATOMx_CHy_IRQ_NOTIFY_CCU1TC_MSK;
        // read SR1 register contents
        phi = EpmHAgClk_dPllCor_PtrAtomChan->SR1;
        // update angle clock speed
        EpmHAgClk_Gen_UpdUTickTime (EpmHAgClk_tiIncPerBas, AGCLK_FRQ_NORMAL);

        EpmHAgClk_dPllCor_PtrAtomChan->IRQ_EN = 0x0;
        // phi necessary to read SR1 register but is no further used
        PARAM_UNUSED(phi);
    }
    else
    {
        /* The IRQ is shared, the other source has triggert the ISR -> do nothing */
    }
}

/**************************************************************************************************/
/* Process name        : EpmHAgClk_Gen_RelsIAP_Proc_10ms()                                        */
/* Process description : This process performs following actions                                  */
/*                      -time synchronous scheduled process for calculation of release conditions */
/* Input messages      : Name                  Description                                        */
/*                       None                                                                     */
/* Return value        : Name                  Description                                        */
/*                       None                                                                     */
/**************************************************************************************************/

void EpmHAgClk_Gen_RelsIAP_Proc_10ms (void)
{
    /* if IAP is activated: */
    if (EpmHAgClk_swtRlsIAP_C != FALSE)
    {
        /* engine speed thresholds depending on hysteresis state */
        sint16 nEngMin        = (EpmHAgClk_stRngMin) ? EpmHAgClk_nIAPMinLo_C : EpmHAgClk_nIAPMinHi_C;
        sint16 nEngMax        = (EpmHAgClk_stRngMax) ? EpmHAgClk_nIAPMaxHi_C : EpmHAgClk_nIAPMaxLo_C;
        /* state: engine speed minimum limit for extended IAP exceeded */
        EpmHAgClk_stRngMin    = (bool)(Epm_nEng10ms > nEngMin);
        /* state: maximum engine speed limit for extended IAP not exceeded */
        EpmHAgClk_stRngMax    = (bool)(Epm_nEng10ms < nEngMax);
        /* state: extended IAP released */
        EpmHAgClk_stIAPLoRls  = (EpmHAgClk_stRngMin  && EpmHAgClk_stRngMax);
        /* state: high frequency range reached and simple IAP mode in this range released */
        EpmHAgClk_stIAPHiFrq  = ((!EpmHAgClk_stRngMax) && EpmHAgClk_swtIAPHiFrq_C);
    }
    else
    {
        /* if IAP is deactivated extended IAP not released */
        EpmHAgClk_stIAPLoRls = FALSE;
        /* if IAP is deactivated high frequency IAP not released */
        EpmHAgClk_stIAPHiFrq = FALSE;
    }
    /* measurement point for active IAP */
    EpmHAgClk_stIAPActv_mp = (EpmHAgClk_stIAPLoFrq || EpmHAgClk_stIAPHiFrq);
    /* number of segments (TDCs) between reference range and prediction range */
    EpmHAgClk_numTDCIAP    = EpmHAgClk_numTDCIAP_C;
    /* selection number for IAP mode */
    EpmHAgClk_numIAPMode   = EpmHAgClk_numIAPMode_C;
}

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_GetTicks
 * This function calculates the number of micro ticks at APT2c pointer value ctAPT
 * consisting of standard tick number per nominal increment multiplied with number of nominal
 * increments and physical deviation (PD value consisting of additional ticks and TAA correction)
 * \param           idxRealInc - APT2c pointer (array index)
 * \return          number of micro ticks at the referenced increment
 ***************************************************************************************************
 */


sint32 EpmHAgClk_Gen_GetTicks(sint16 ctAPTPos)
{
    sint32 numTick = 0;
    if (ctAPTPos != EPMHCRS_POS_UNDEF)
    {
        uint32 numRR2Val  = GTM.DPLL_RR2[EpmHAgClk_idxAdtOffs + (uint32)ctAPTPos];
        // read number of nominal increments NTVal
        sint32 numNTVal   = (sint32)((numRR2Val & NT_MSK) >> NT_POS);
        // read physical deviation (TAA correction + additional ticks)
        sint32 numPDVal13 = (sint32)( numRR2Val & PD_MSK);
        sint32 numPDVal32;
        // transformation from sint13 to sint32
        if ((numPDVal13 & PDSIGN_MSK) != 0)
        {
            // negative value
            numPDVal32 = (sint32)(numPDVal13 - PDRNG_MSK);
        }
        else
        {
            // positive value
            numPDVal32 = (sint32)numPDVal13;
        }
        // calculate total nuber of ticks from both parts
        numTick = (numNTVal*EPMHCRS_NUM_MICROTICK) + numPDVal32;
    }
    return(numTick);
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_AddSubAgTicks
 * This function can be used for adding/subtracting the micro ticks directly.
 * Typical usage: additional ticks after the first gap was detected.
 * \param           nrAgTicks - Defines the number of ticks to be added/subtracted
 * \return          none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_AddSubAgTicks (sint32 nrAgTicks)
{
    // the bits from position 24 to 31 is masked by hardware
    GTM.DPLL_MPVAL1 = (uint32)(nrAgTicks);
    if (Epm_SensTypCrS == DGI)
    {
        // For DGI systems, this function is calculated at the inactive edge
        // No timing issues -> Set PCM Bit directly
        GTM.DPLL_CTRL[1] |= (1UL << RBA_REG_GTM_DPLL_CTRL_1_PCM1_POS);
    }
    else
    {
        // for all other systems, this function is calculated at the active edge
        // Set PCM Bit after a fixed delay time
        EpmHAgClk_Gen_SetPulsCor4DPLL();
    }
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_TickCorrnGap
 * This functions accumulates all ticks lost until driver state GAPFOUND is reached.
 * \param           ctIncStrt    - actual value of EpmHCrS_ctIncStrt (function call at first tooth
 *                                 after gap assumed
 *                  numGap       - number of gaps until driver state GAPFOUND (for asymmetrically
 *                                 distributed gaps numGap == 2, otherwise numGap == 1
 * \return          numLostTicks - number of lost ticks
 ***************************************************************************************************
 */


LOCAL_INLINE sint16 EpmHAgClk_Gen_TickCorrnGap(sint16 ctIncStrt, sint16 numGap)
{
    // number of real increments from start to detected gap
    sint16 numIncReal2Gap = (ctIncStrt - (EpmHCrS_numIncGapMiss*numGap)) + 2;
    // number of lost ticks
    sint16 numLostTicks = 0;
    // start value of HW address pointer of trigger profile
    sint16 ctAPTStrt = EpmHCrS_numIncRealWcy-numIncReal2Gap;
    sint16 ctAPT;
    // accumulate additional ticks of profile
    for (ctAPT = ctAPTStrt; ctAPT < (numIncReal2Gap+ctAPTStrt); ctAPT++)
    {
        numLostTicks += EpmHAgClk_Gen_GetAddTick((uint16)(ctAPT%EpmHCrS_numIncReal));
    }
    return (numLostTicks);
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetnrTthIAP
 *
 * This function sets up the tooth number to be used for DPLL to predict the next tooth.
 * \param           nrTth - The parameter defines the past tooth number from the current position
 *                         to be used for the prediction of next tooth.
 * \return          none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_SetnrTthIAP (uint16 nrTth)
{
    GTM.DPLL_NUTC |= (uint32)(nrTth);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetAgClkMode
 * This function can be used for selecting the DPLL operation mode, Automatic
 * end mode, continuous mode or mixed
 * \param      numModSel        - Select the mode of operation of DPLL
 * \return     none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_SetAgClkMode (uint8 numModSel)
{
    if (EpmHAgClk_numAgClkMode != numModSel)
    {
        // Read out register content
        uint32  stDPLLCtrl_0 = GTM.DPLL_CTRL[0];
        uint32  stDPLLCtrl_1 = GTM.DPLL_CTRL[1];

        uint32  stDPLLCtrlRef_0 = stDPLLCtrl_0;
        uint32  stDPLLCtrlRef_1 = stDPLLCtrl_1;

        switch (numModSel)
        {
            case AUTOMATICEND_MODE:
                {
                    // Refernce mode: Select trigger signal as trigger for DPLL -> clear RMO bit
                    stDPLLCtrl_0 &= ~(DPLL_CTRL_0_RMO_MSK);
                    // Clear DMO and COA Bit
                    stDPLLCtrl_1 &= (~(DPLL_CTRL_1_DMO_MSK | DPLL_CTRL_1_COA_MSK));
                }
                break;

            case CONTINUOUS_MODE:
                {
                    // Refernce mode: Select trigger signal as trigger for DPLL -> clear RMO bit
                    stDPLLCtrl_0 &= ~(DPLL_CTRL_0_RMO_MSK);
                    // Set DMO Bit, setting of COA bit is irrelevant in that case
                    stDPLLCtrl_1 |= DPLL_CTRL_1_DMO_MSK;
                }
                break;

            case MIXED_MODE:
                {
                    // Refernce mode: Select trigger signal as trigger for DPLL -> clear RMO bit
                    stDPLLCtrl_0 &= ~(DPLL_CTRL_0_RMO_MSK);
                    // Clear DMO Bit
                    stDPLLCtrl_1 &= ~(DPLL_CTRL_1_DMO_MSK);
                    // Set COA Bit
                    stDPLLCtrl_1 |= (DPLL_CTRL_1_COA_MSK);
                }
                break;

            case EMERGENCY_MODE:
                {
                    // Refernce mode: Select state (cam shaft) signal as trigger for DPLL
                    stDPLLCtrl_0 |= DPLL_CTRL_0_RMO_MSK;
                    // Set DMO Bit, setting of COA bit is irrelevant in that case
                    stDPLLCtrl_1 |= DPLL_CTRL_1_DMO_MSK;
                }
                break;

            default:
                {
                    // Default mode is set as automatic end mode
                    numModSel = AUTOMATICEND_MODE;
                    // Refernce mode: Select trigger signal as trigger for DPLL -> clear RMO bit
                    stDPLLCtrl_0 &= ~(DPLL_CTRL_0_RMO_MSK);
                    // Clear DMO and COA Bit
                    stDPLLCtrl_1 &= (~(DPLL_CTRL_1_DMO_MSK | DPLL_CTRL_1_COA_MSK));
                }
                break;

        }
        // Write back the register content of DPLL_CTRL[0]
        if (stDPLLCtrl_0 != stDPLLCtrlRef_0)
        {
            GTM.DPLL_CTRL[0] = stDPLLCtrl_0;
        }
        // Write back the register content of DPLL_CTRL[1]
        if (stDPLLCtrl_1 != stDPLLCtrlRef_1)
        {
            GTM.DPLL_CTRL[1] = stDPLLCtrl_1;
        }
        // Write back the selected mode
        EpmHAgClk_numAgClkMode = numModSel;
    }
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_GetAgClkMode
 *
 * This function returns the DPLL mode for the ASW
 * \param           none
 * \retval          EpmHAgClk_numAgClkMode : actual mode of DPLL
 ***************************************************************************************************
 */

uint8 EpmHAgClk_Gen_GetAgClkMode (void)
{
    return(EpmHAgClk_numAgClkMode);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetAgClkState
 *
 * This function sets the DPLL state
 * \param           state    DPLL state
 *                  1: DPLL is running
 *                  0: DPLL is not running
 * \retval          none
 ***************************************************************************************************
 */

void EpmHAgClk_Gen_SetAgClkState (bool state)
{
    if (state)
    {
        EpmHAgClk_numAgClkState = AGCLK_RUNNING;
    }
    else
    {
        EpmHAgClk_numAgClkState = AGCLK_STOPPED;
    }
}

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_GetAgClkState
 *
 * This function returns the state of the angle base
 * \param           none
 * \retval          1 angle base is running
 *                  0 angle base is not running
 ***************************************************************************************************
 */

uint8 EpmHAgClk_Gen_GetAgClkState (void)
{
    return(EpmHAgClk_numAgClkState);
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_MapActvEdge
 *
 * This function maps the definition of stActEdge to the definition of the DPLL register
 * Default return value is 0. With this value no slope will be selected inside the DPLL
 *
 * stActEdge     DPLL (TSL or SSL) value
 *   0 (falling edge)    ->  2
 *   1 (rising edge)     ->  1
 *   2 (both edges)      ->  3
 *   default             ->  0
 *
 * \param   actvEdge edge type to de detected
 * \arg     0 falling Edge
 * \arg     1 rising Edge
 * \arg     2 both Edges
 *
 * \retval  edge definition like it is used in the DPLL control register
 *
 ***************************************************************************************************
 */

LOCAL_INLINE uint32 EpmHAgClk_Gen_MapActvEdge (uint8 actvEdge)
{
    uint32 retval = 0;

    switch (actvEdge)
    {
        case 0: retval = 2;
            break;

        case 1: retval = 1;
            break;

        case 3: retval = 3;
            break;

        default: retval = 0;
            break;
    }

    return (retval);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_AgClkCorrn
 *
 * This function controls the angle clock correction at first detected gap.
 * The different stages of gap detection are indicated
 * by substate EpmHCrS_stGapSubState. If first gap criterion acknowledged
 * (EpmHCrS_stGapSubState == ONEAFTGAP) the gap correction of angle clock is prepared by
 * extending angle clock step size for next increment and mode is changed to MIXED_MODE...
 * If second gap criterion confirms first gap criterion (EpmHCrS_stGapSubState == TWOAFTGAP),
 * fast update is initiated and mode is set back to AUTOMATICEND_MODE. If not, preparation
 * of angle clock has to be undone. Here the mixed mode prevents an unwanted step of angle clock.
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


void EpmHAgClk_Gen_AgClkCorrn (sint16 numGap)
{
    if (!EpmHAgClk_stAPTSyn)
    {
        switch (EpmHCrS_stGapSubState)
        {
            case GAPSEARCH:
            {
                EpmHAgClk_Gen_SetAgClkMode(AUTOMATICEND_MODE);
                break;
            }

            case ONEAFTGAP:
            {
                EpmHAgClk_numMissTick  = EpmHAgClk_Gen_TickCorrnGap(EpmHCrS_ctIncStrt, numGap);
                EpmHAgClk_numMissTick += (sint16)EPMHCRS_NUM_MISSINGMICROTICK;
                // prepare correction of angle clock at next tooth
                EpmHAgClk_Gen_SetAgClkMode(MIXED_MODE);
                EpmHAgClk_Gen_AddSubAgTicks (EpmHAgClk_numMissTick);
                break;
            }
            case TWOAFTGAP:
            {
                // set angle clock frequency to maximum
                EpmHAgClk_numAgClkFrq = AGCLK_FRQ_HIGH;
                // initiate fast update of angle clock
                EpmHAgClk_Gen_SetDPLLCorIntrpt ((uint16)EpmHAgClk_numMissTick);
                EpmHAgClk_Gen_SetAgClkMode(AUTOMATICEND_MODE);
                break;
            }
            case GAP_NOTVERIFIED:
            {
                // ADD_IN_LD1 adaptation must be undone
                EpmHAgClk_Gen_AddSubAgTicks (-EpmHAgClk_numMissTick);
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

#if (CRS_TAA_SY > 0)

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetTAABuf/EpmHAgClk_Gen_SetTAABufHiRes
 *
 * This function receives the angle position correction values of CrS edges (output from tooth
 * angle adaptation (TAA)) and write this information to EpmHAgClk_TAACor_s.
 *
 * \param           IncCorBuf[]     Array of angle correction values of CrS edges (from TAA)
 * \param           numIncCorBuf    Number of elements to be coppied
 * \param           idxIncCorBuf    Start index of copy range
 *                                  (idxIncCorBuf + numIncCorBuf must not exceed array size)
 * \retval          none
 ***************************************************************************************************
 */

#if (TWCOR_HIRES_SC == 1)
void EpmHAgClk_Gen_SetTAABufHiRes( const sint16* phiIncCorBuf, sint numIncCorBuf, sint idxIncCorBuf)
#else
void EpmHAgClk_Gen_SetTAABuf( const sint8* phiIncCorBuf, sint numIncCorBuf, sint idxIncCorBuf)
#endif
{
    sint  idxIn;
    sint  ctIncAct;                   // actual value of CrS position counter

    // calculate the start index of HWE buffer in consideration of ASW offset
    ctIncAct = idxIncCorBuf + EpmSrv_CnvAg2Inc(EpmSyn_phiOffs);
    // conversion to allowed range
    while (ctIncAct >= EpmHCrS_numInc_Var)
    {
        ctIncAct -= EpmHCrS_numInc_Var;
    }

    // copy TAA correction to buffer
    for (idxIn = idxIncCorBuf; idxIn < (idxIncCorBuf+numIncCorBuf); idxIn++)
    {
        sint16 phiIncCorIn = phiIncCorBuf[idxIn];
        // copy a part of correction buffer
        if ((TAACOR[ctIncAct].phiCor) != phiIncCorIn)
        {
            // set TAA correction state of actual position to active
            EpmHAgClk_Gen_SetStateTAACor((sint16)ctIncAct, phiIncCorIn);
        }
        // increase actual position counter and convert to allowed range
        if (ctIncAct == (EpmHCrS_numInc_Var-1))
        {
            ctIncAct = 0;
        }
        else
        {
            ctIncAct++;
        }
    }
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetStateTAACor
 *
 * This function stores the TAA correction phiCor and the update state swtCor of according ADT_T
 * value at GTM hardware. swtCor is set to TRUE to indicate phiCor is not written to GTM hardware.
 * Both parts are stored in a struct to prevent inconsistent data at asynchronous access by function
 * EpmHAgClk_Gen_GetStateTAACor.
 *
 * \param           ctInc       CrS position counter
 * \param           phiIncCor   TAA correction value
 * \retval          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHAgClk_Gen_SetStateTAACor(sint16 ctInc, sint16 phiIncCor)
{
    EpmHAgClk_TAACor_t TAACorTmp;
    // assign TAA correction angle to structure
    TAACorTmp.phiCor = phiIncCor;
    TAACorTmp.swtCor = FALSE;
    // check if TAA correction has changed in representation of angle clock resolution
    if (((TAACOR[ctInc].phiCor - phiIncCor) / FAC_TAA_RESO) != 0)
    {
        // assign hardware update status to structure
        TAACorTmp.swtCor = TRUE;
        Epm_GetNoNestLock();
        // assign TAA structure to signal buffer
        TAACOR[ctInc] = TAACorTmp;
        Epm_ReleaseNoNestLock();
    }
    else
    {
        // assign TAA structure to signal buffer
        TAACOR[ctInc].phiCor = phiIncCor;
    }
}

#endif
