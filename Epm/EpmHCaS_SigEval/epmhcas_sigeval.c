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
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */
#include "common.h"

#include "epmhcas_sigeval_inf.h"

/*
 **************************************************************************************************
 * Defines
 **************************************************************************************************
 */
#ifndef CAS_I1_SY
  #error >>>> 'CAS_I1_SY' not defined!
#endif

#ifndef CAS_I2_SY
  #error >>>> 'CAS_I2_SY' not defined!
#endif

#ifndef CAS_O1_SY
  #error >>>> 'CAS_O1_SY' not defined!
#endif

#ifndef CAS_O2_SY
  #error >>>> 'CAS_O2_SY' not defined!
#endif

#if (( CAS_I1_SY==0) &&  ( CAS_I2_SY==0) && ( CAS_O1_SY==0) && ( CAS_O2_SY==0))
  #error >>>> No camshaft configured. At least one camshaft must be present!
#endif

#ifndef EPMHCAS_NUMCASMAX4BUFFER
  #error >>>> 'EPMHCAS_NUMCASMAX4BUFFER' not defined!
#endif


#define EPMHCAS1_ISR_ENTRY   1
#define EPMHCAS1_ISR_EXIT    2
#define EPMHCAS2_ISR_ENTRY   3
#define EPMHCAS2_ISR_EXIT    4
#define EPMHCAS3_ISR_ENTRY   5
#define EPMHCAS3_ISR_EXIT    6
#define EPMHCAS4_ISR_ENTRY   7
#define EPMHCAS4_ISR_EXIT    8

#define EPMHCAS_CTEDGE_NOT_VALID 0xFF

/*
 **************************************************************************************************
 * Type definition
 **************************************************************************************************
 */

/* Configuration struct of camshaft signal evaluation.                                            */
typedef struct
{
    volatile       uint32*   GtmTIM_NOTIFY;    /* pointer to TIM[0]_CH[x]_IRQ_NOTIFY register     */
    volatile       uint32*   GtmTIM_GPR0;      /* pointer to TIM[0]_CH[x]_GPR0 register           */
    volatile       uint32*   GtmTIM_GPR1;      /* pointer to TIM[0]_CH[x]_GPR1 register           */
    volatile       uint32*   GtmTIM_CTRL;      /* pointer to TIM[0]_CH[x]_CTRL register           */
    volatile       uint32*   GtmTIM_IRQ;       /* pointer to TIM[0]_CH[x]_IRQ_EN register         */
    volatile       sint32    phiCorREdg;
    volatile       sint32    phiCorFEdg;
} EpmHCaS_SigEvalCfg_t;

/*
 **************************************************************************************************
 * Variables
 **************************************************************************************************
 */
/* Configuration struct of camshaft signal evaluation.                                            */
static EpmHCaS_SigEvalCfg_t    EpmHCaS_SigEvalCfg[EPMHCAS_NUMCASMAX4BUFFER];

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
static uint32 EpmHCaS_ISR (enum EpmHCaS_numCaS_t numCaS);
static void EpmHCaS_CalcAbsEdgeCntr(enum EpmHCaS_numCaS_t numCaS, sint32 ctEdgeWcy);
/*
 **************************************************************************************************
 * Implementation
 **************************************************************************************************
 */


/*
 **************************************************************************************************
 * To avoid the MDG1-specific EpmCaS_Seg - module this function is still here but useless.
 * Instead of former used variable EpmHCaS_numEdgeMax[] EpmCaS_numSegSerLst[] is used directly.
 **************************************************************************************************
 */
void EpmHCaS_SetNumEdgeMax(enum EpmHCaS_numCaS_t ctCaS, uint8 numEdgeMax)
{
    PARAM_UNUSED(ctCaS);
    PARAM_UNUSED(numEdgeMax);
}

/*
 ***************************************************************************************************
 * Set edge to be detected
 *
 * This function sets the global camshaft-value in the RAM. This value defines which
 * edges should be detected: rising, falling or both.
 *
 * \param   stActEdge edge type to de detected
 * \arg     0 falling Edge
 * \arg     1 rising Edge
 * \arg     2 both Edges
 ***************************************************************************************************
 */
void EpmHCaS_SetActEdge(enum EpmHCaS_numCaS_t ctCaS, uint8 stActEdge)
{
    uint32 EdgeType = 0;
    EpmHCaS_stActEdge[ctCaS] = stActEdge;

    if(2 == EpmHCaS_stActEdge[ctCaS])
    {
        EdgeType = 1 << RBA_REG_GTM_TIMx_CHy_CTRL_ISL_POS;
    }
    else if(1 == EpmHCaS_stActEdge[ctCaS])
    {
        EdgeType = 1 << RBA_REG_GTM_TIMx_CHy_CTRL_DSL_POS;
    }
    else
    {
        //to remove warning
    }

    /* Clear ISL and DSL bit in case of Sync Ini                                                      */
    *EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_CTRL &= ~((1 << RBA_REG_GTM_TIMx_CHy_CTRL_ISL_POS)|(1 << RBA_REG_GTM_TIMx_CHy_CTRL_DSL_POS ));
    *EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_CTRL |= EdgeType;
}

/*
 ***************************************************************************************************
 * Programm filtertime for camshaft-signal to FLT subunit
 *
 * This function programms the filtertime for the camshaft-signal to the coresponding TIM channel.
 * The value is the same for all configured camshafts
 *
 * \param   tiGlitchFilter: filtertime in us
 ***************************************************************************************************
 */
void EpmHCaS_SetTiGlitchFilter(sint32 tiGlitchFilter)
{
    uint32                tiGlitch;
    enum EpmHCaS_numCaS_t ctCaS;
    uint8                 TimNum;
    uint8                 ChanNum;
    /* convert time to GTM-ticks                                                                  */
    tiGlitch = rba_Gtm_Clk1Us2Ticks((uint32)tiGlitchFilter);
    /* Fetch the TIM module number and channel number from MCAL for each existing camshaft.The
     * pointer ptrTimNum points to the cell number and ptrChanNum number points to the channel
     * number.And configure the filter time on both edges */
    for(ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < CASMAX; ctCaS++)
    {
      if((E_OK == rba_Gtm_GetTimModNum(EpmHCaS_gtmConf [ctCaS].GTM_ID, &TimNum)) && (E_OK == rba_Gtm_GetTimChanNum(EpmHCaS_gtmConf [ctCaS].GTM_ID, &ChanNum)))
        {
         GTM.TIM[TimNum].CH[ChanNum].FLT_RE = tiGlitch;
         GTM.TIM[TimNum].CH[ChanNum].FLT_FE = tiGlitch;
        }
    }
}


/*
 ***************************************************************************************************
 * Set angle-correction-values for camshaft-edges
 *
 * This function programs the correction-values for camshaft-edges to the RAM. This values are
 * added directly to the angle captured from the angle-clock
 *
 * \param   numCaS: camshaft number for which the correction should be added
 * \param   phiCorREdg: correction value for the rising edge
 * \param   phiCorFEdg: correction value for the falling edge
 ***************************************************************************************************
 */
void EpmHCaS_SetAgCor(enum EpmHCaS_numCaS_t numCaS, sint16 phiCorREdg, sint16 phiCorFEdg)
{
    /* initialize the array for the appropriate camshaft                                          */
    EpmHCaS_SigEvalCfg[numCaS].phiCorREdg = (sint32) phiCorREdg;
    EpmHCaS_SigEvalCfg[numCaS].phiCorFEdg = (sint32) phiCorFEdg;
}

/*
 **************************************************************************************************
 * Initialize function for camshaft-system
 *
 * detailed description of function: This function initializes all configured camshafts in the
 * system with the appropriate data e.g register addresses, enable service request node and
 * initialisation of camshaft's buffer
 **************************************************************************************************
 */
void EpmHCaS_Init(void)
{
    enum EpmHCaS_numCaS_t ctCaS;
    uint8                 TimNum;
    uint8                 ChanNum;

    //this function should be called before all camshaft relevant initializations
    EpmCaS_SnsrDeActvn_Proc_Ini();
	
    /* Initialize each existing camshafts with corresponding configuration data    */

    for(ctCaS = (enum EpmHCaS_numCaS_t)0;ctCaS < CASMAX; ctCaS++)
    {
        /* Fetch the TIM module number and channel number from MCAL for each existing camshaft.
         * The pointer ptrTimNum points to the cell number and ptrChanNum number points to the
         * channel number. */
        if((E_OK == rba_Gtm_GetTimModNum(EpmHCaS_gtmConf [ctCaS].GTM_ID, &TimNum)) && (E_OK == rba_Gtm_GetTimChanNum(EpmHCaS_gtmConf [ctCaS].GTM_ID, &ChanNum)))
        {
          EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_GPR1      = &GTM.TIM[TimNum].CH[ChanNum].GPR1;
          EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_GPR0      = &GTM.TIM[TimNum].CH[ChanNum].GPR0;
          EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_CTRL      = &GTM.TIM[TimNum].CH[ChanNum].CTRL;
          EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_NOTIFY    = &GTM.TIM[TimNum].CH[ChanNum].IRQ_NOTIFY;
          EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_IRQ      =  &GTM.TIM[TimNum].CH[ChanNum].IRQ_EN;
          /*----------------------------------HARDWARE INITIALIZATION-----------------------------*/
          /* disable TIM0  by clearing "TIM_EN Bit " in the TIM[0]_CH[5]_CTRL register            */
          *EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_CTRL &= ~(1 <<  RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS);
          /* clear the new value flag NEWVAL & GLITCHDETECT Bit  in the TIM[0]_CH[5]_IRQ_NOTIFY reg*/
          *EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_NOTIFY |= 1 <<  RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;

          if(EpmCaS_stSnsrDeActvn[ctCaS]==FALSE)
          {
          /* configure the TIM0 register                                                          */
          *EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_CTRL = EPMHCAS_TIMCTRL;
          /* enable the new value interrupt (NEWVAL_IRQ) in the TIM[0]_CH[5]_IRQ_EN register      */
          *EpmHCaS_SigEvalCfg[ctCaS].GtmTIM_IRQ |= 1 << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS;
          }
        }
    /* copy configured value from flash to ram-variable.*/
    /* This calibration values could be changed during op-mode */
        #if (EPM_INDCAMSFTCFG_SC == 1)
        EpmHCaS_SetActEdge(ctCaS, EpmCaS_stActEdge_CA[ctCaS]);
        EpmHCaS_SetNumEdgeMax(ctCaS, EpmCaS_numSegSerLst[ctCaS]);
        #else /* EPM_INDCAMSFTCFG_SC == 0 */
        EpmHCaS_SetActEdge(ctCaS, EpmCaS_stActEdge_C);
        EpmHCaS_SetNumEdgeMax(ctCaS, EpmCaS_numSegSerLst[ctCaS]);
        #endif		
		/* Update the CaS level by reading the port pint */
		EpmHCaS_stBuf[ctCaS].stCurLev = EpmHCaS_GetCurLev( ctCaS );
	}

    /* program camshaft-filtertime down to FLT */
    EpmHCaS_SetTiGlitchFilter(EpmCaS_tiGlitchFilter_C);
	
	#if (CAS_CY30CONF_SY != 0)
    EpmHCaS_CY30_Ini();             // initialization of CY30, CONF_TH & CONF_K
    #endif
}

/*
 ***************************************************************************************************
 * Function for camshaft-signal-evaluation
 *
 * detailed description of function: This function is called after an edge on the corresponding
 * camshaft was detected.
 *
 ***************************************************************************************************
 */
static uint32 EpmHCaS_ISR (enum EpmHCaS_numCaS_t numCaS)
{
    uint32  phi = 0;
    uint32  phiCor = 0;

    EpmHCaS_stBuf_t stBufTmp;

    /* pro Nockenwelle eine ISR -> gemeinsame Routine EpmHCaS_ISR (# der Nockenwlle) */
    /* pro Nockenwelle eine Kontrollstruktur EpmHCaS_stBuf [# Nockenwelle]           */
    /* copy values to local structure */
    stBufTmp = EpmHCaS_stBuf[numCaS];

    if(Bfx_GetBit_u32u8_u8(*EpmHCaS_SigEvalCfg[numCaS].GtmTIM_NOTIFY, RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_POS))
    {
        /* clear the glitch flag for the appropriate camshaft                                     */
        *EpmHCaS_SigEvalCfg[numCaS].GtmTIM_NOTIFY = 1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_POS;
        /* set the error status for the ASW                                                       */
        Bfx_PutBit_u8u8u8(&stBufTmp.stSig, EPMHCAS_GLITCHBIT_POS, TRUE);
    }

    /* check the signal level                                                                     */
    /* check register ECNT with the new HW                                                        */
    if (Bfx_GetBit_u32u8_u8(*EpmHCaS_SigEvalCfg[numCaS].GtmTIM_GPR1, 24))
    {
        /* rising edge is detected                                                                */
        /* signal level before edge was detected                                                  */
        EpmHCaS_Buf[numCaS][stBufTmp.ctBufIdx].stLev = 0;
        /* current signal level                                                                   */
        stBufTmp.stCurLev = 1;
        phiCor = (uint32)EpmHCaS_SigEvalCfg[numCaS].phiCorREdg;
    }
    else
    {
        /* falling edge is detected                                                               */
        /* signal level before edge was detected                                                  */
        EpmHCaS_Buf[numCaS][stBufTmp.ctBufIdx].stLev = 1;
        /* current signal level                                                                   */
        stBufTmp.stCurLev = 0;
        phiCor = (uint32)EpmHCaS_SigEvalCfg[numCaS].phiCorFEdg;
    }

    /* store the angle stamp to the buffer                                                        */
    phi = *EpmHCaS_SigEvalCfg[numCaS].GtmTIM_GPR1 & EPMHCAS_GPR0MSK;
    phi = (phi + phiCor) & EPM_PHIMAXMSK;
    EpmHCaS_Buf[numCaS][stBufTmp.ctBufIdx].phiEdge = (sint16)phi;
    /* store the time stamp to the buffer                                                         */
    EpmHCaS_Buf[numCaS][stBufTmp.ctBufIdx].tiEdge = \
    *EpmHCaS_SigEvalCfg[numCaS].GtmTIM_GPR0 & EPMHCAS_GPR0MSK;

    /* increment the valid time if not all values in the buffer are valid                         */
    if (stBufTmp.ctValidTime < EPMHCAS_NUMBUFSIZE)
    {
        stBufTmp.ctValidTime++;
    }

    // only for the first camshaft edge in backup mode
    if (AGCLK_STOPPED == EpmHAgClk_Gen_GetAgClkState())
    {
        if ((Bfx_GetBit_u32u8_u8 (GTM.DPLL_CTRL[1], (uint8)RBA_REG_GTM_DPLL_CTRL_1_DMO_POS)))
        {
            EpmHAgClk_Gen_SetAgClkState(TRUE); // angle clock is started now
        }
    }

    /* check if the subinc generation is ongoing or not                                           */
    if (AGCLK_RUNNING == EpmHAgClk_Gen_GetAgClkState())
    {
        if (stBufTmp.ctValidEdge < EPMHCAS_NUMBUFSIZE)
        {
            stBufTmp.ctValidEdge++;
        }
    }
    else
    {
        stBufTmp.ctValidEdge = 0;
    }

    /* point to the next element in the buffer                                                    */
    if (stBufTmp.ctBufIdx < (EPMHCAS_NUMBUFSIZE-1))
    {
        stBufTmp.ctBufIdx++;
    }
    else
    {
        stBufTmp.ctBufIdx = 0;
    }

    /* increment ctEdgeWcy                                                                        */
    if (stBufTmp.ctEdgeWcy < (sint8)EpmCaS_numSegSerLst[numCaS])
    {
        stBufTmp.ctEdgeWcy++;
    }
    else
    {
        stBufTmp.ctEdgeWcy = 0;
    }

    // increment edge-counter
    stBufTmp.ctEdge++;

    /* set common spin lock to guarantee a proper writing of the error handler buffer structure */
    // *** Lock all cores; disable interrupts ***
    Epm_GetNoNestLock();

    EpmHCaS_stBuf[numCaS] = stBufTmp;

    // *** Unlock all cores; enable interrupts ***
    Epm_ReleaseNoNestLock();

    /* clear the new value flag (NEWVAL)  in GTM                                                  */
    *EpmHCaS_SigEvalCfg[numCaS].GtmTIM_NOTIFY = 1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;

    // Calculate the absolute camshaft edge counter
    EpmHCaS_CalcAbsEdgeCntr(numCaS, stBufTmp.ctEdgeWcy);

    return (phi);
}

/*
 ***************************************************************************************************
 * Calculation of the absolute cam-shaft edge counter
 ***************************************************************************************************
 */
static void EpmHCaS_CalcAbsEdgeCntr(enum EpmHCaS_numCaS_t numCaS, sint32 ctEdgeWcy)
{
    // Engine position must be known and the according cam-shaft-info must be valid
    if ((Epm_stSync == EPM_FULL_SYNC) && EpmSyn_stCaSPosValid[numCaS])
    {
        // calculate index of current edge
        ctEdgeWcy = ctEdgeWcy + EpmSyn_ctEdgeWcyOfs[numCaS];
        // wrap over if ctEdgeWcy > maximum number of edges on camshaft
        if (ctEdgeWcy > EpmCaS_numSegSerLst[numCaS])
        {
            ctEdgeWcy = ctEdgeWcy - (EpmCaS_numSegSerLst[numCaS] + 1L);
        }
    }
    else
    {
        ctEdgeWcy = EPMHCAS_CTEDGE_NOT_VALID;
    }

    switch(numCaS)
    {
#if (CAS_I1_SY == 1)
        case CAS_I1:
        {
            EpmHCaS_ctEdgeCaSI1 = ctEdgeWcy;
            break;
        }
#endif
#if (CAS_O1_SY == 1)
        case CAS_O1:
        {
            EpmHCaS_ctEdgeCaSO1 = ctEdgeWcy;
            break;
        }
#endif
#if (CAS_I2_SY==1)
        case CAS_I2:
        {
            EpmHCaS_ctEdgeCaSI2 = ctEdgeWcy;
            break;
        }
#endif
#if (CAS_O2_SY == 1)
        case CAS_O2:
        {
            EpmHCaS_ctEdgeCaSO2 = ctEdgeWcy;
            break;
        }
#endif
        default:
        {
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * Reset of the absolute cam-shaft edge counter
 ***************************************************************************************************
 */
void EpmHCaS_RstAbsEdgeCntr(enum EpmHCaS_numCaS_t numCaS)
{
	switch(numCaS)
	{
#if (CAS_I1_SY == 1)
		case CAS_I1:
		{
			EpmHCaS_ctEdgeCaSI1 = EPMHCAS_CTEDGE_NOT_VALID;
			break;
		}
#endif
#if (CAS_O1_SY == 1)
		case CAS_O1:
		{
			EpmHCaS_ctEdgeCaSO1 = EPMHCAS_CTEDGE_NOT_VALID;
			break;
		}
#endif
#if (CAS_I2_SY==1)
		case CAS_I2:
		{
			EpmHCaS_ctEdgeCaSI2 = EPMHCAS_CTEDGE_NOT_VALID;
			break;
		}
#endif
#if (CAS_O2_SY == 1)
		case CAS_O2:
		{
			EpmHCaS_ctEdgeCaSO2 = EPMHCAS_CTEDGE_NOT_VALID;
			break;
		}
#endif
		default:
		{
			break;
		}
	}
}


/*
 ***************************************************************************************************
 * Interrupt routine for Service Request Node
 *
 * detailed description of function: This function is called after an edge is captured
 * at the input of the configured GTC for the appropriate camshaft
 ***************************************************************************************************
 */
#if (CAS_I1_SY == 1)
void EpmHCaS_IsrCAS1(void)
{
    uint32 eveCount;

    /* call ISR to handle service request on this camshaft                                        */
    eveCount = EpmHCaS_ISR((enum EpmHCaS_numCaS_t)EPM_CAS1_ID);
    // Call Event Handler
    (void)EpmSeq_Activate (CAS_1_EDGE, (uint32)eveCount);
}
#endif

#if (CAS_O1_SY == 1)
void EpmHCaS_IsrCAS2(void)
{
    uint32 eveCount;

    /* call ISR to handle service request on this camshaft                                        */
    eveCount = EpmHCaS_ISR((enum EpmHCaS_numCaS_t)EPM_CAS2_ID);

    // Call Event Handler
    (void)EpmSeq_Activate (CAS_2_EDGE, (uint32)eveCount);
}
#endif

#if (CAS_I2_SY == 1)
void EpmHCaS_IsrCAS3(void)
{
    uint32 eveCount;

    /* call ISR to handle service request on this camshaft                                        */
    eveCount = EpmHCaS_ISR((enum EpmHCaS_numCaS_t)EPM_CAS3_ID);

    // Call Event Handler
    (void)EpmSeq_Activate (CAS_3_EDGE, (uint32)eveCount);
}
#endif

#if (CAS_O2_SY == 1)
void EpmHCaS_IsrCAS4(void)
{
    uint32 eveCount;

    /* call ISR to handle service request on this camshaft                                        */
    eveCount = EpmHCaS_ISR((enum EpmHCaS_numCaS_t)EPM_CAS4_ID);

    // Call Event Handler
    (void)EpmSeq_Activate (CAS_4_EDGE, (uint32)eveCount);
}
#endif
void EpmHCaS_GapLev_Isr(void)
{
    if (EpmHCrS_stTwoAftGap)
    {
        enum EpmHCaS_numCaS_t ctCaS;
        for (ctCaS = (enum EpmHCaS_numCaS_t)0;ctCaS < CASMAX; ctCaS++)
        {
            EpmHCaS_stCaSSig[ctCaS] = EpmHCaS_GetCurLev(ctCaS);
        }
    }
}
