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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"

#include "epmhwe_ini_inf.h"
#include "epmhwe_adap.h"


// if CPU is IFX
#if ( MDG1CPUVENDOR_SC == 1)
#include "rba_Reg.h"
#include RBA_REG_SRC_H
#endif

#ifndef RBA_DMA_SW_MAJOR_VERSION
  #error >>>> 'RBA_DMA_SW_MAJOR_VERSION' not defined !
#endif

#ifndef RBA_DMA_SW_MINOR_VERSION
  #error >>>> 'RBA_DMA_SW_MINOR_VERSION' not defined !
#endif

#ifndef CRS_BACKUP_SY
  #error >>>> 'CRS_BACKUP_SY' not defined !
#endif

#ifndef CRSSENSTYP_SY
  #error >>>> 'CRSSENSTYP_SY' not defined !
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define NOT_RESOLVED_CHANNEL_ID 0


// define DMA masks for JDP
// VALUE for DMAMUX CHCONFIG, Trigger-Source: TIM[0]CH[0].IRQ[0] (NEWVAL_IRQ_EN)
#define EPM_DMA_VALUE_CHANNEL                                                                      \
                                    (0 << RBA_REG_DMAMUX_1_CHCONFIGx_ENBL_POS) |                   \
                                    (0 << RBA_REG_DMAMUX_1_CHCONFIGx_TRIG_POS)

#define EPM_DMA_TCD_ATTR_VALUE                                                                     \
                                   (0x2 << RBA_REG_DMA_TCDx_ATTR_DSIZE_POS) |                      \
                                   (0 << RBA_REG_DMA_TCDx_ATTR_DMOD_POS) |                         \
                                   (0x2 << RBA_REG_DMA_TCDx_ATTR_SSIZE_POS) |                      \
                                   (0 << RBA_REG_DMA_TCDx_ATTR_SMOD_POS)


#define EPM_DMA_CITER_BITER_FIRST_SECOND_CHANNEL                                                   \
                                  (1 << RBA_REG_DMA_TCDx_CITER_ELINKYES_ELINK_POS) |               \
                                  (0x2 << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS)

#define EPM_DMA_CITER_BITER_THIRD_CHANNEL                                                          \
                                  (0x2 << RBA_REG_DMA_TCDx_CITER_ELINKYES_CITER_POS)



#define EPM_DMA_CR_VALUE_FIRST_SECOND_CHANNEL                                                      \
                                  (1 << RBA_REG_DMA_TCDx_CSR_MAJORELINK_POS)

////////////////////////////////////////////////////////////////////////////////////////////////////
// define DMA masks for IFX Dev. 3 A_Step

#define EPM_DMA_IFX_ASTEP_CHCR_FIRST_CHANNEL                                                       \
                                 (1 << RBA_REG_DMA_CHCR_CHMODE_POS) |                              \
                                 (0x02 << RBA_REG_DMA_CHCR_CHDW_POS) |                             \
                                 (1 << RBA_REG_DMA_CHCR_ECH_POS)

#define EPM_DMA_IFX_ASTEP_CHCR_SECOND_THIRD_CHANNEL                                                \
                                 (1 << RBA_REG_DMA_CHCR_CHMODE_POS) |                              \
                                 (0x02 << RBA_REG_DMA_CHCR_CHDW_POS) |                             \
                                 (1 << RBA_REG_DMA_CHCR_ECH_POS) |                                 \
                                 (1 << RBA_REG_DMA_CHCR_PRSEL_POS)


#define EPM_DMA_IFX_ASTEP_CHICR_FIRST_SECOND_CHANNEL                                               \
                                 (0x02 << RBA_REG_DMA_CHICR_INTCT_POS)

#define EPM_DMA_IFX_ASTEP_CHICR_THIRD_CHANNEL                                                      \
                                 (1 << RBA_REG_DMA_CHICR_WRPDE_POS)

#define EPM_DMA_IFX_ASTEP_ADRCR                                                                    \
                                 (1 << RBA_REG_DMA_ADRCR_INCD_POS) |                               \
                                 (0x03 << RBA_REG_DMA_ADRCR_CBLD_POS)

#define EPM_DMA_IFX_ASTEP_GTMTIM_SRC                                                               \
                                 (1 << RBA_REG_SRC_GTMTIMxy_SRE_POS) |                             \
                                 (0x04 << RBA_REG_SRC_GTMTIMxy_TOS_POS)
///////////////////////////////////////////////////////////////////////////////////////////////////
// define DMA masks for IFX other devices than Dev. 3 A_Step

#define EPM_DMA_IFX_CHCFGR_FIRST_SECOND_CHANNEL                                                    \
                                 (1 << RBA_REG_DMA_CHCFGRx_TREL_POS) |                             \
                                 (1 << RBA_REG_DMA_CHCFGRx_CHMODE_POS) |                           \
                                 (0x02 << RBA_REG_DMA_CHCFGRx_CHDW_POS) |                          \
                                 (1 << RBA_REG_DMA_CHCFGRx_PRSEL_POS)

#define EPM_DMA_IFX_CHCFGR_THIRD_CHANNEL                                                           \
                                 (0x02 << RBA_REG_DMA_CHCFGRx_TREL_POS) |                             \
                                 (1 << RBA_REG_DMA_CHCFGRx_CHMODE_POS) |                           \
                                 (0x02 << RBA_REG_DMA_CHCFGRx_CHDW_POS)

#define EPM_DMA_IFX_TSR          (1 << RBA_REG_DMA_TSRx_ECH_POS)

#define EPM_DMA_IFX_FIRST_SECOND_ADICR                                                             \
                                 (1 << RBA_REG_DMA_ADICRx_INCD_POS) |                              \
                                 (0x03 << RBA_REG_DMA_ADICRx_CBLD_POS)|                            \
                                 (1 << RBA_REG_DMA_ADICRx_SCBE_POS)|                               \
                                 (1 << RBA_REG_DMA_ADICRx_DCBE_POS)

#define EPM_DMA_IFX_THIRD_ADICR                                                                    \
                                 (1 << RBA_REG_DMA_ADICRx_INCD_POS) |                              \
                                 (0x03 << RBA_REG_DMA_ADICRx_CBLD_POS)|                            \
                                 (1 << RBA_REG_DMA_ADICRx_SCBE_POS)|                               \
                                 (1 << RBA_REG_DMA_ADICRx_DCBE_POS)|                               \
                                 (0x02 << RBA_REG_DMA_ADICRx_INTCT_POS)

#define EPM_DMA_IFX_GTMTIM_SRC                                                                     \
                                 (1 << RBA_REG_SRC_SRE_POS) | (0x03 << RBA_REG_SRC_TOS_POS)



//////////////////////////////////////////////////////////////////////////////////////////////////

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

EpmHwEIni_CfgTIM_t EpmHwEIni_CfgTIM[EPM_MAX_ID];

static uint8 EpmHCrS_DMAChn_First;
static uint8 EpmHCrS_DMAChn_Scnd;
static uint8 EpmHCrS_DMAChn_Thrd;
static uint8 EpmHCrS_DMAUnit_First;
static uint8 EpmHCrS_DMAUnit_Scnd;
static uint8 EpmHCrS_DMAUnit_Thrd;

volatile uint32* EpmHCrS_tiTBUBaseActv;
volatile uint32* EpmHCrS_tiGPR0Actv;
volatile uint32* EpmHCrS_agGPR1Actv;
volatile uint32* EpmHCrS_tiTBUBaseInActv;
volatile uint32* EpmHCrS_tiGPR0InActv;
volatile uint32* EpmHCrS_agGPR1InActv;


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHwE_DMA_BufAcsInin (void);

/**
 ***************************************************************************************************
 *
 * ECU Ini of EpmHwe System
 *
 * Typ: INI PROCESS
 *
 * Initialize all relevant data for EpmHwe during ECU start up.
 * This initialize process calls the initialize functions of epm hardware encapsulation
 *
 ***************************************************************************************************
 */
void EpmHwe_Proc_Ini( void )
{

    rba_Reg_GTM_Tim_Channel_tst* ptrTIM;

#if (CRSSENSTYP_SY == 1)
    Epm_SensTypCrS = DGI;
#else
    Epm_SensTypCrS = STD;
#endif


    if(E_OK == rba_Gtm_GetTimChBaseAdr( Adap_GtmID, &ptrTIM))
    {
        EpmHwEIni_CfgTIM[EPM_CRS_ID].ptrTIMCh = ptrTIM;
    }
    else
    {
        EpmErr_TraceErrRprt (EPMHWE_INI_ID, EPMERR_RPRT_E, NOT_RESOLVED_CHANNEL_ID,0);
    }

    EpmHCrS_SamplingIni( EPM_CRS_ID);

    // Filter initialization for Crankshaft signal
    EpmHwE_FilIniGlbStruct();
    EpmHwE_FilIni (EPM_CRS_ID);


    #if (EPMHCRS_CRSSENSADD == 1)

    if(E_OK == rba_Gtm_GetTimChBaseAdr( Adap_GtmID_Add, &ptrTIM))
    {
        EpmHwEIni_CfgTIM[EPM_CRS_ADD_ID].ptrTIMCh = ptrTIM;
    }
    else
    {
        EpmErr_TraceErrRprt (EPMHWE_INI_ID, EPMERR_RPRT_E, NOT_RESOLVED_CHANNEL_ID,0);
    }

    EpmHCrS_SamplingIni( EPM_CRS_ADD_ID);
    EpmHwE_FilIni (EPM_CRS_ADD_ID);

    #endif
    // Initialization of increment counters
    EpmHCrS_InctCntrInin();
    // Initialization of crankshaft buffer
    EpmHCrS_IniSigBuf();
    // Initialization of camshaft system
    //Functions dependent on the interfaces EpmCaS_numPriCamShft and EpmCaS_stSnsrDeActvn[]
    //should ensure that EpmHCaS_Init() is called before these interface are used
    EpmHCaS_Init();
    // Initialization of angle clock
    EpmHAgClk_Gen_Init ();
    // Initialization of access pointer for DMA buffer
    EpmHwE_DMA_BufAcsInin();
    // Initialization of CrS Interrupt Handler
    EpmHCrS_IntHndlrIni();
    // Initialization of dynamical plausibilisation
    EpmHCrS_DynPlausInin();
    // Initialization of direction evaluation
    EpmHCrS_DirEvlnInin();
    // Initialization of interface values
    EpmHCrS_InterfaceInin();
    #if (CRS_BACKUP_SY > 0)
    // Initialization for angle based events
    EpmHAgClk_TrigEveInin();
    #endif
}



LOCAL_INLINE void EpmHwE_DMA_BufAcsInin (void)
{
    EpmHCrS_tiTBUBaseActv   = &(EpmHwE_DMARam[0]);
    EpmHCrS_tiTBUBaseInActv = &(EpmHwE_DMARam[1]);
    EpmHCrS_tiGPR0Actv      = &(EpmHwE_DMARam[2]);
    EpmHCrS_tiGPR0InActv    = &(EpmHwE_DMARam[3]);
    EpmHCrS_agGPR1Actv      = &(EpmHwE_DMARam[4]);
    EpmHCrS_agGPR1InActv    = &(EpmHwE_DMARam[5]);
}



/**
***************************************************************************************************
*
* Initialization and Activation of DMA Channels to read the GTM Registers and save them in the
* DMA buffer
*
* Return : -
*
* Parameter : flgIntrptActv: Interrupt activation flag: TRUE: DMA Interrupt activate
*                                                       FALSE: DMA Interrupt deactivate
*
***************************************************************************************************
 */


void EpmHwE_DMAActv (bool flgIntrptActv)
{
    rba_Reg_GTM_Tim_Channel_tst* EpmHCrS_pTIM_GPR0;
    rba_Reg_GTM_Tim_Channel_tst* EpmHCrS_pTIM_GPR1;

    //Get DMA Unit for all three DMA Channels
    EpmHCrS_DMAUnit_First = rba_Dma_GetUnitNum(rba_Dma_EpmHCrS_DMACh_First);
    EpmHCrS_DMAUnit_Scnd = rba_Dma_GetUnitNum(rba_Dma_EpmHCrS_DMACh_Scnd);
    EpmHCrS_DMAUnit_Thrd = rba_Dma_GetUnitNum(rba_Dma_EpmHCrS_DMACh_Thrd);

    // Get DMA channel number for all three DMA Channels
    EpmHCrS_DMAChn_First = rba_Dma_GetChanNum(rba_Dma_EpmHCrS_DMACh_First);
    EpmHCrS_DMAChn_Scnd = rba_Dma_GetChanNum(rba_Dma_EpmHCrS_DMACh_Scnd);
    EpmHCrS_DMAChn_Thrd = rba_Dma_GetChanNum(rba_Dma_EpmHCrS_DMACh_Thrd);


#if (EPMHCRS_CRSSENSADD == 1)  //Bugfix Version

    EpmHCrS_pTIM_GPR0 = EpmHwEIni_CfgTIM[EPM_CRS_ADD_ID].ptrTIMCh;
#else
    EpmHCrS_pTIM_GPR0 = EpmHwEIni_CfgTIM[EPM_CRS_ID].ptrTIMCh;

#endif

    EpmHCrS_pTIM_GPR1 = EpmHwEIni_CfgTIM[EPM_CRS_ID].ptrTIMCh;

/***********************************************************************************************************************
 * if CPU is IFX
 **********************************************************************************************************************/
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    {
        uint16 EpmDMA_SPRN_Value;
        uint8  TimNr;
        uint8  TimCh;

    // if the Device is Device 3 A_STEP
    #if ( MDG1CPUDEVICE_SC == 3  && MDG1CPUSTEP_SC == 1)

         // Enable Interrupt for TIM_NEWVAL
        GTM.TIM[0].CH[0].IRQ_EN |= (1 << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS);

        // First Channel Control Register (Set ECH bit to set CHCSR.HTRE  Bit to set the DMA Channel
        // to respond the Hardware Requests, Set the Channel Width to 32 Bits, set in continious mode)
        DMA.SB[EpmHCrS_DMAUnit_First].CH[EpmHCrS_DMAChn_First].CHCR = \
            EPM_DMA_IFX_ASTEP_CHCR_FIRST_CHANNEL;
        // Second Channel Control Register (Set ECH bit to set CHCSR.HTRE  Bit to set the DMA Channel
        // to respond the Hardware Requests, Set the Channel Width to 32 Bits, set in continious mode,
        // Set the Daisy Chin mode)
        DMA.SB[EpmHCrS_DMAUnit_Scnd].CH[EpmHCrS_DMAChn_Scnd].CHCR = \
            EPM_DMA_IFX_ASTEP_CHCR_SECOND_THIRD_CHANNEL;
        // Third Channel Control Register (Set ECH bit to set CHCSR.HTRE  Bit to set the DMA Channel
        // to respond the Hardware Requests, Set the Channel Width to 32 Bits, set in continious mode,
        // Set the Daisy Chin mode)
        DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd].CHCR = \
            EPM_DMA_IFX_ASTEP_CHCR_SECOND_THIRD_CHANNEL;


        // First Channel Interrupt Control Register (Interrupt trigger is generated to activate
        // the next channel in Daisy chain)
        DMA.SB[EpmHCrS_DMAUnit_First].CH[EpmHCrS_DMAChn_First].CHICR = \
            EPM_DMA_IFX_ASTEP_CHICR_FIRST_SECOND_CHANNEL;
        // Second Channel Interrupt Control Register (Interrupt trigger is generated to activate
        // the next channel in Daisy chain)
        DMA.SB[EpmHCrS_DMAUnit_Scnd].CH[EpmHCrS_DMAChn_Scnd].CHICR = \
            EPM_DMA_IFX_ASTEP_CHICR_FIRST_SECOND_CHANNEL;
        // Third Channel Interrupt Control Register (Wrap destination buffer interrupt enabled)
        DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd].CHICR = \
            EPM_DMA_IFX_ASTEP_CHICR_THIRD_CHANNEL;



        // First Channel Address Control Register(Increment Destination address +1 Channel Width(32b)
        // ,Destination address DADR[31:3] is not updated)
        DMA.SB[EpmHCrS_DMAUnit_First].CH[EpmHCrS_DMAChn_First].ADRCR = EPM_DMA_IFX_ASTEP_ADRCR;
        // Second Channel Address Control Register(Increment Destination address +1 Channel Width(32b)
        // ,Destination address DADR[31:3] is not updated)
        DMA.SB[EpmHCrS_DMAUnit_Scnd].CH[EpmHCrS_DMAChn_Scnd].ADRCR = EPM_DMA_IFX_ASTEP_ADRCR;
            // Third Channel Address Control Register(Increment Destination address +1 Channel Width(32b)
        // ,Destination address DADR[31:3] is not updated)
        DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd].ADRCR = EPM_DMA_IFX_ASTEP_ADRCR;

        // First Channel Source Address Register
        DMA.SB[EpmHCrS_DMAUnit_First].CH[EpmHCrS_DMAChn_First].SADR = (uint32)(&GTM.TBU_CH0_BASE);
        // Second Channel Source Address Register
        DMA.SB[EpmHCrS_DMAUnit_Scnd].CH[EpmHCrS_DMAChn_Scnd].SADR = (uint32)\
            (&(EpmHCrS_pTIM_GPR0->GPR0));
        // Third Channel Source Address Register
        DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd].SADR = (uint32)\
            (&(EpmHCrS_pTIM_GPR1->GPR1));


        // First Channel Destination Address Register
        DMA.SB[EpmHCrS_DMAUnit_First].CH[EpmHCrS_DMAChn_First].DADR = (uint32)(&EpmHwE_DMARam[0]);
        // Second Channel Destination Address Register
        DMA.SB[EpmHCrS_DMAUnit_Scnd].CH[EpmHCrS_DMAChn_Scnd].DADR = (uint32)(&EpmHwE_DMARam[2]);
        // Third Channel Destination Address Register
        DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd].DADR = (uint32)(&EpmHwE_DMARam[4]);

        // SPRN for DMA Channel = SRPN = (Channel * 2) + Move Engine
        EpmDMA_SPRN_Value = (EpmHCrS_DMAChn_First * 2) + EpmHCrS_DMAUnit_First;

        // get the TIM Nr. und Tim Channelof Crankshaft TIM
        if((E_OK == rba_Gtm_GetTimModNum( Adap_GtmID, &TimNr)) && (E_OK == rba_Gtm_GetTimChanNum\
            ( Adap_GtmID, &TimCh)))
        {
            // Set the SRC Register of TIM Register to activate DMA transfer with TIM Interrupt activation
            SRC.GTM.TIM[TimNr][TimCh] = ( EPM_DMA_IFX_ASTEP_GTMTIM_SRC | ((uint32)(EpmDMA_SPRN_Value) << \
                RBA_REG_SRC_GTMTIMxy_SRPN_POS));
        }
        else
        {
            EpmErr_TraceErrRprt (EPMHWE_INI_ID, EPMERR_RPRT_E, NOT_RESOLVED_CHANNEL_ID,0);
        }

        if ( flgIntrptActv)             //DMA Interrupt activate?
        {

            // Clear all interrupt indicating flags.
            SRC.DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd] |= (1 << RBA_REG_SRC_CLRR_POS)          \
                                                              | (1 << RBA_REG_SRC_IOVCLR_POS)                \
                                                              | (1 << RBA_REG_SRC_SWSCLR_POS);

            // Enable Interrupt for third Channel
            SRC.DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd] |= \
                ( 1 << RBA_REG_SRC_DMAMExCHy_SRE_POS);
        }
    //////////////////////////////////////////////////////////////////////////////////////////////////
    // other IFX devices
    #else

         // Enable Interrupt for TIM_NEWVAL
        GTM.TIM[0].CH[0].IRQ_EN |= (1 << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS);

        // First Channel Configuration Register TREL = 1 Transfer Reload Value, set in continious mode
        // Set the Channel Width to 32 Bits, SET PRSEL to activate Daisy Chain for the next channel
        DMA.CH[EpmHCrS_DMAChn_First].CHCFGR = EPM_DMA_IFX_CHCFGR_FIRST_SECOND_CHANNEL;
        // Second Channel Configuration Register TREL = 1 Transfer Reload Value, set in continious mode
        // Set the Channel Width to 32 Bits, SET PRSEL to activate Daisy Chain for the next channel)
        DMA.CH[EpmHCrS_DMAChn_Scnd].CHCFGR = EPM_DMA_IFX_CHCFGR_FIRST_SECOND_CHANNEL;
        // Third Channel Configuration Register TREL = 2 Transfer Reload Value, set in continious mode
        // Set the Channel Width to 32 Bits
        DMA.CH[EpmHCrS_DMAChn_Thrd].CHCFGR = EPM_DMA_IFX_CHCFGR_THIRD_CHANNEL;


        // First Channel Transaction State Register Set ECH bit to set HTRE Bit (set the DMA Channel
        // to respond the Hardware Requests)
        DMA.TSR[EpmHCrS_DMAChn_First] = EPM_DMA_IFX_TSR;

        // First Channel Address and Interrupt Control Register(Increment Destination address +1 Channel
        // Width(32b),Destination address DADR[31:3] is not updated, SCBE= DCBE = 1 source & Destination
        // circular buffer enable)
        DMA.CH[EpmHCrS_DMAChn_First].ADICR = EPM_DMA_IFX_FIRST_SECOND_ADICR;
        // Second Channel Address and Interrupt Control Register(Increment Destination address +1 Channel
        // Width(32b),Destination address DADR[31:3] is not updated, SCBE= DCBE = 1 source & Destination
        // circular buffer enable)
        DMA.CH[EpmHCrS_DMAChn_Scnd].ADICR = EPM_DMA_IFX_FIRST_SECOND_ADICR;
        // Third Channel Address and Interrupt Control Register(Increment Destination address +1 Channel
        // Width(32b),Destination address DADR[31:3] is not updated, SCBE= DCBE = 1 source & Destination
        // circular buffer enable, INTCT = 0x01 activate interrupt when ADICR.IRDV = 0(After two
        // transfe0r(TREL =2))
        DMA.CH[EpmHCrS_DMAChn_Thrd].ADICR = EPM_DMA_IFX_THIRD_ADICR;

        // First Channel Source Address Register
        DMA.CH[EpmHCrS_DMAChn_First].SADR = (uint32)(&GTM.TBU_CH0_BASE);
        // Second Channel Source Address Register
        DMA.CH[EpmHCrS_DMAChn_Scnd].SADR = (uint32)(&(EpmHCrS_pTIM_GPR0->GPR0));
        // Third Channel Source Address Register
        DMA.CH[EpmHCrS_DMAChn_Thrd].SADR = (uint32)(&(EpmHCrS_pTIM_GPR1->GPR1));


        // First Channel Destination Address Register
        DMA.CH[EpmHCrS_DMAChn_First].DADR = (uint32)(&EpmHwE_DMARam[0]);
        // Second Channel Destination Address Register
        DMA.CH[EpmHCrS_DMAChn_Scnd].DADR = (uint32)(&EpmHwE_DMARam[2]);
        // Third Channel Destination Address Register
        DMA.CH[EpmHCrS_DMAChn_Thrd].DADR = (uint32)(&EpmHwE_DMARam[4]);

        // SPRN for DMA Channel = SRPN = (DMA Channel)
        EpmDMA_SPRN_Value = EpmHCrS_DMAChn_First;

        // get the TIM Nr. und Tim Channel of Crankshaft TIM
        if((E_OK == rba_Gtm_GetTimModNum( Adap_GtmID, &TimNr)) && (E_OK == rba_Gtm_GetTimChanNum\
            ( Adap_GtmID, &TimCh)))
        {
            // Set the SRC Register of TIM Register to activate DMA transfer with TIM Interrupt activation
            SRC.GTM.TIM[TimNr][TimCh] = ( EPM_DMA_IFX_GTMTIM_SRC | ((uint32)(EpmDMA_SPRN_Value) << \
                RBA_REG_SRC_SRPN_POS));
        }
        else
        {
            EpmErr_TraceErrRprt (EPMHWE_INI_ID, EPMERR_RPRT_E, NOT_RESOLVED_CHANNEL_ID,0);
        }

        if ( flgIntrptActv)             //DMA Interrupt activate?
        {

            // Clear all interrupt indicating flags.
            SRC.DMACH[EpmHCrS_DMAChn_Thrd] |= (1 << RBA_REG_SRC_CLRR_POS)                              \
                                           | (1 << RBA_REG_SRC_IOVCLR_POS)                             \
                                           | (1 << RBA_REG_SRC_SWSCLR_POS);

            // Enable Interrupt for third Channel
            SRC.DMACH[EpmHCrS_DMAChn_Thrd] |= ( 1 << RBA_REG_SRC_SRE_POS);
        }
    #endif
    }
#else
/***********************************************************************************************************************
 * CPU is JDP or ST
 **********************************************************************************************************************/
    #if ((RBA_DMA_SW_MAJOR_VERSION > 4) || ((RBA_DMA_SW_MAJOR_VERSION == 4) && (RBA_DMA_SW_MINOR_VERSION > 20)))
    /*******************************************************************************************************************
     * The BSW supports the new DMA engines
     ******************************************************************************************************************/
    {
        uint16 EpmDMA_BITER_CITER;
        uint16 EpmDMA_CSR_Value;

        //Disable first DMA Channel
        rba_Dma_DsblCh (rba_Dma_EpmHCrS_DMACh_First);

        // DMA Strat address transfer for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].SADDR = (uint32)(&GTM.TBU_CH0_BASE);
        // DMA Destination address  for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].DADDR = (uint32)(&EpmHwE_DMARam[0]);
        // DMA transfer start offset for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].SOFF = 0;
        // DMA transfer destination offset for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].DOFF = 4;
        // DMA transfer attributes for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].ATTR = EPM_DMA_TCD_ATTR_VALUE;
        // DMA transfer last source address adjustment for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].SLAST = 0;
        // DMA transfer last destination address adjustment for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].DLASTSGA = 0xFFFFFFF8;
        // DMA transfer minor byte count for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].NBYTES_MLX = 4;
        // DMA transfer current minor loop link, major loop count for first channel
        EpmDMA_BITER_CITER = EPM_DMA_CITER_BITER_FIRST_SECOND_CHANNEL | (EpmHCrS_DMAChn_Scnd << \
            RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS);
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].CITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer beginning minor loop link, major loop count for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].BITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer control for first channel
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].CSR &= ~(1 << \
            RBA_REG_DMA_TCDx_CSR_DONE_POS); //disable bit DONE
        // enable major link, link channel = second channel
        EpmDMA_CSR_Value = EPM_DMA_CR_VALUE_FIRST_SECOND_CHANNEL | \
            (EpmHCrS_DMAChn_Scnd << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS);
        eDMA_PTR(EpmHCrS_DMAUnit_First)->TCD[EpmHCrS_DMAChn_First].CSR = EpmDMA_CSR_Value;



        // DMA Strat address transfer for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].SADDR = (uint32)\
            (&(EpmHCrS_pTIM_GPR0->GPR0));
        // DMA Destination address  for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].DADDR = (uint32)(&EpmHwE_DMARam[2]);
        // DMA transfer start offset for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].SOFF = 0;
        // DMA transfer destination offset for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].DOFF = 4;
        // DMA transfer attributes for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].ATTR =  EPM_DMA_TCD_ATTR_VALUE;
        // DMA transfer last source address adjustment for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].SLAST = 0;
        // DMA transfer last destination address adjustment for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].DLASTSGA = 0xFFFFFFF8;
        // DMA transfer minor byte count for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].NBYTES_MLX = 4;
        // DMA transfer current minor loop link, major loop count for second channel
        EpmDMA_BITER_CITER = EPM_DMA_CITER_BITER_FIRST_SECOND_CHANNEL | (EpmHCrS_DMAChn_Thrd << \
            RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS);
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].CITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer beginning minor loop link, major loop count for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].BITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer control for second channel
        //disable bit DONE
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].CSR &= ~(1 << \
            RBA_REG_DMA_TCDx_CSR_DONE_POS);
        // enable major link, link channel = third channel
        EpmDMA_CSR_Value = EPM_DMA_CR_VALUE_FIRST_SECOND_CHANNEL | \
            (EpmHCrS_DMAChn_Thrd << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS);
        eDMA_PTR(EpmHCrS_DMAUnit_Scnd)->TCD[EpmHCrS_DMAChn_Scnd].CSR = EpmDMA_CSR_Value;


        // DMA Strat address transfer for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].SADDR = (uint32)\
            (&(EpmHCrS_pTIM_GPR1->GPR1));
        // DMA Destination address  for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].DADDR = (uint32)(&EpmHwE_DMARam[4]);
        // DMA transfer start offset for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].SOFF = 0;
        // DMA transfer destination offset for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].DOFF = 4;
        // DMA transfer attributes for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].ATTR =  EPM_DMA_TCD_ATTR_VALUE;
        // DMA transfer last source address adjustment for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].SLAST = 0;
        // DMA transfer last destination address adjustment for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].DLASTSGA = 0xFFFFFFF8;
        // DMA transfer minor byte count for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].NBYTES_MLX = 4;
        // DMA transfer current minor loop link, major loop count for third channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].CITER_ELINKX = \
            EPM_DMA_CITER_BITER_THIRD_CHANNEL;
        // DMA transfer current minor loop link, major loop count for second channel
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].BITER_ELINKX = \
            EPM_DMA_CITER_BITER_THIRD_CHANNEL;
        // DMA transfer control for third channel
        //disable bit DONE
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].CSR &= ~(1 << \
            RBA_REG_DMA_TCDx_CSR_DONE_POS);
        // disable major link, link channel = 0
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].CSR = 0;

        // The DMA request signal for the first channel is enabled

         eDMA_PTR(EpmHCrS_DMAUnit_First)->SERQ = EpmHCrS_DMAChn_First;

        // Enable Interrupt for TIM_NEWVAL
        EpmHCrS_pTIM_GPR1->IRQ_EN |= (1 << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS);

        if ( flgIntrptActv)             //DMA Interrupt activate?
        {
            EpmHwE_DMAIntrptReq_Clr();
            // Enable Interrupt for third Channel
            eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].CSR |= (1 << \
                RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);
        }
        // Enable DMA first Channel
        rba_Dma_EnblCh(rba_Dma_EpmHCrS_DMACh_First);
    }
    #else
    /*******************************************************************************************************************
     * Downward comatibility, this is still an old BSW
     ******************************************************************************************************************/
    {
        uint16 EpmDMA_BITER_CITER;
        uint16 EpmDMA_CSR_Value;

        //Disable first DMA Channel
        rba_Dma_DsblCh (rba_Dma_EpmHCrS_DMACh_First);

        // DMA Strat address transfer for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].SADDR = (uint32)(&GTM.TBU_CH0_BASE);
        // DMA Destination address  for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].DADDR = (uint32)(&EpmHwE_DMARam[0]);
        // DMA transfer start offset for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].SOFF = 0;
        // DMA transfer destination offset for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].DOFF = 4;
        // DMA transfer attributes for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].ATTR = EPM_DMA_TCD_ATTR_VALUE;
        // DMA transfer last source address adjustment for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].SLAST = 0;
        // DMA transfer last destination address adjustment for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].DLASTSGA = 0xFFFFFFF8;
        // DMA transfer minor byte count for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].NBYTES_MLX = 4;
        // DMA transfer current minor loop link, major loop count for first channel
        EpmDMA_BITER_CITER = EPM_DMA_CITER_BITER_FIRST_SECOND_CHANNEL | (EpmHCrS_DMAChn_Scnd << \
            RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS);
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].CITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer beginning minor loop link, major loop count for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].BITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer control for first channel
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].CSR &= ~(1 << \
            RBA_REG_DMA_TCDx_CSR_DONE_POS); //disable bit DONE
        // enable major link, link channel = second channel
        EpmDMA_CSR_Value = EPM_DMA_CR_VALUE_FIRST_SECOND_CHANNEL | \
            (EpmHCrS_DMAChn_Scnd << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS);
        eDMA[EpmHCrS_DMAUnit_First].TCD[EpmHCrS_DMAChn_First].CSR = EpmDMA_CSR_Value;



        // DMA Strat address transfer for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].SADDR = (uint32)\
            (&(EpmHCrS_pTIM_GPR0->GPR0));
        // DMA Destination address  for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].DADDR = (uint32)(&EpmHwE_DMARam[2]);
        // DMA transfer start offset for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].SOFF = 0;
        // DMA transfer destination offset for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].DOFF = 4;
        // DMA transfer attributes for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].ATTR =  EPM_DMA_TCD_ATTR_VALUE;
        // DMA transfer last source address adjustment for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].SLAST = 0;
        // DMA transfer last destination address adjustment for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].DLASTSGA = 0xFFFFFFF8;
        // DMA transfer minor byte count for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].NBYTES_MLX = 4;
        // DMA transfer current minor loop link, major loop count for second channel
        EpmDMA_BITER_CITER = EPM_DMA_CITER_BITER_FIRST_SECOND_CHANNEL | (EpmHCrS_DMAChn_Thrd << \
            RBA_REG_DMA_TCDx_CITER_ELINKYES_LINKCH_POS);
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].CITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer beginning minor loop link, major loop count for second channel
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].BITER_ELINKX = EpmDMA_BITER_CITER;
        // DMA transfer control for second channel
        //disable bit DONE
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].CSR &= ~(1 << \
            RBA_REG_DMA_TCDx_CSR_DONE_POS);
        // enable major link, link channel = third channel
        EpmDMA_CSR_Value = EPM_DMA_CR_VALUE_FIRST_SECOND_CHANNEL | \
            (EpmHCrS_DMAChn_Thrd << RBA_REG_DMA_TCDx_CSR_MAJORLINKCH_POS);
        eDMA[EpmHCrS_DMAUnit_Scnd].TCD[EpmHCrS_DMAChn_Scnd].CSR = EpmDMA_CSR_Value;


        // DMA Strat address transfer for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].SADDR = (uint32)\
            (&(EpmHCrS_pTIM_GPR1->GPR1));
        // DMA Destination address  for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].DADDR = (uint32)(&EpmHwE_DMARam[4]);
        // DMA transfer start offset for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].SOFF = 0;
        // DMA transfer destination offset for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].DOFF = 4;
        // DMA transfer attributes for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].ATTR =  EPM_DMA_TCD_ATTR_VALUE;
        // DMA transfer last source address adjustment for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].SLAST = 0;
        // DMA transfer last destination address adjustment for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].DLASTSGA = 0xFFFFFFF8;
        // DMA transfer minor byte count for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].NBYTES_MLX = 4;
        // DMA transfer current minor loop link, major loop count for third channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].CITER_ELINKX = \
            EPM_DMA_CITER_BITER_THIRD_CHANNEL;
        // DMA transfer current minor loop link, major loop count for second channel
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].BITER_ELINKX = \
            EPM_DMA_CITER_BITER_THIRD_CHANNEL;
        // DMA transfer control for third channel
        //disable bit DONE
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].CSR &= ~(1 << \
            RBA_REG_DMA_TCDx_CSR_DONE_POS);
        // disable major link, link channel = 0
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].CSR = 0;

        // The DMA request signal for the first channel is enabled

         eDMA[EpmHCrS_DMAUnit_First].SERQ = EpmHCrS_DMAChn_First;

        // Enable Interrupt for TIM_NEWVAL
        EpmHCrS_pTIM_GPR1->IRQ_EN |= (1 << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS);

        if ( flgIntrptActv)             //DMA Interrupt activate?
        {
            EpmHwE_DMAIntrptReq_Clr();
            // Enable Interrupt for third Channel
            eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].CSR |= (1 << \
                RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);
        }
        // Enable DMA first Channel
        rba_Dma_EnblCh(rba_Dma_EpmHCrS_DMACh_First);
    }
    #endif  // ((RBA_DMA_SW_MAJOR_VERSION > 4) || ((RBA_DMA_SW_MAJOR_VERSION == 4) && (RBA_DMA_SW_MINOR_VERSION > 20)))
#endif  // ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
}


/**
***************************************************************************************************
*
*
* Disable DMA Interrupt
*
* Return : -
*
* Parameter : -
*
*
***************************************************************************************************
 */

void EpmHwE_DMAIntrpt_Di(void)
{
   EpmHCrS_DMAUnit_Thrd = rba_Dma_GetUnitNum(rba_Dma_EpmHCrS_DMACh_Thrd);
   EpmHCrS_DMAChn_Thrd  = rba_Dma_GetChanNum(rba_Dma_EpmHCrS_DMACh_Thrd);

/***********************************************************************************************************************
 * if CPU is IFX
 **********************************************************************************************************************/
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )

    // if the Device is Device 3 A_STEP
    #if ( MDG1CPUDEVICE_SC == 3  && MDG1CPUSTEP_SC == 1)
    // Disable Interrupt for third Channel
    SRC.DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd] &= ~(1 << \
        RBA_REG_SRC_DMAMExCHy_SRE_POS);

    #else
    // for other IFX Devices
    // Disable Interrupt for third Channel
    SRC.DMACH[EpmHCrS_DMAChn_Thrd] &= ~( 1 << RBA_REG_SRC_SRE_POS);
    #endif
#else
/***********************************************************************************************************************
 * CPU is JDP or ST
 **********************************************************************************************************************/
    #if ((RBA_DMA_SW_MAJOR_VERSION > 4) || ((RBA_DMA_SW_MAJOR_VERSION == 4) && (RBA_DMA_SW_MINOR_VERSION > 20)))
    /*******************************************************************************************************************
     * The BSW supports the new DMA engines
     ******************************************************************************************************************/
    {
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->TCD[EpmHCrS_DMAChn_Thrd].CSR &= ~(1 << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);
    }
    #else
    /*******************************************************************************************************************
     * Downward comatibility, this is still an old BSW
     ******************************************************************************************************************/
    {
        eDMA[EpmHCrS_DMAUnit_Thrd].TCD[EpmHCrS_DMAChn_Thrd].CSR &= ~(1 << RBA_REG_DMA_TCDx_CSR_INTMAJOR_POS);
    }
    #endif
#endif
}


/**
***************************************************************************************************
*
*
* Clear Interrupt Request for DMA Interrupt
*
* Return : -
*
* Parameter : -
*
*
***************************************************************************************************
 */

void EpmHwE_DMAIntrptReq_Clr(void)
{

/***********************************************************************************************************************
 * if CPU is IFX
 **********************************************************************************************************************/
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    // if the Device is Device 3 A_STEP
    #if ( MDG1CPUDEVICE_SC == 3  && MDG1CPUSTEP_SC == 1)
        // Clear interrupt request for third Channel
        SRC.DMA.SB[EpmHCrS_DMAUnit_Thrd].CH[EpmHCrS_DMAChn_Thrd] |= (1 << RBA_REG_SRC_DMAMExCHy_CLRR_POS);

    #else

        // for other IFX Devices
        SRC.DMACH[EpmHCrS_DMAChn_Thrd] |= (1 << RBA_REG_SRC_CLRR_POS);

    #endif
#else
/***********************************************************************************************************************
 * CPU is JDP or ST
 **********************************************************************************************************************/
    #if ((RBA_DMA_SW_MAJOR_VERSION > 4) || ((RBA_DMA_SW_MAJOR_VERSION == 4) && (RBA_DMA_SW_MINOR_VERSION > 20)))
    /*******************************************************************************************************************
     * The BSW supports the new DMA engines
     ******************************************************************************************************************/
    {
        // Clear Interrupt Request for third Channel 15(last channel in DMA channel linking)
        eDMA_PTR(EpmHCrS_DMAUnit_Thrd)->CINT |= (EpmHCrS_DMAChn_Thrd << RBA_REG_DMA_CINT_CINT_POS);
    }
    #else
    /*******************************************************************************************************************
     * Downward comatibility, this is still an old BSW
     ******************************************************************************************************************/
    {
        // Clear Interrupt Request for third Channel 15(last channel in DMA channel linking)
        eDMA[EpmHCrS_DMAUnit_Thrd].CINT |= (EpmHCrS_DMAChn_Thrd << RBA_REG_DMA_CINT_CINT_POS);
    }
    #endif
#endif
}
