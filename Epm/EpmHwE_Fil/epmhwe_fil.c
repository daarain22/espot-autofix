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
#include "epmhwe_fil_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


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
EpmHwE_CfgTIM_t EpmHwE_CfgTIM[EPM_MAX_ID];

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * EpmHwE_FilIni
 * This function configures the TIM channel which is used for crankshaft or camshaft signal input
 * \param	 		arg_idxFil		 Signal ID
 * \return 			none
 ***************************************************************************************************
 */
void EpmHwE_FilIni(Epm_SigId_t arg_idxFil)
{
    // fetch the TIM pointer from global structure EpmHwEIni_CfgTIM                                
    rba_Reg_GTM_Tim_Channel_tst* ptrTIM = EpmHwEIni_CfgTIM[arg_idxFil].ptrTIMCh;

    // set the frequency and counter mode                                                         
    ptrTIM->CTRL |= EPMHWE_FIL_INI_MASK;
    // set the filter mode for the rising edge                                                    
    EpmHwE_FilSetMod(arg_idxFil, TRUE, TRUE);
    // set the filter mode for the falling edge                                                   
    EpmHwE_FilSetMod(arg_idxFil, FALSE, TRUE); 
    // enable TIM channel                                                                         
    ptrTIM->CTRL |= EPMHWE_FIL_TIM_ENA_MSK;
}

/**
 ***************************************************************************************************
 * EpmHwE_FilSetMod
 * This function configures the filter mode for given edge
 * \param 		arg_idxFil			Signal ID
 *				arg_stRisngEdge     0: falling edge
 *									1: rising 
 *				arg_stFilMod		0: Immediate edge propagation mode
 *									1 : De-glitch mode
 * \return  	none
 ***************************************************************************************************
 */
void EpmHwE_FilSetMod(Epm_SigId_t arg_idxFil, bool arg_stRisngEdge, bool arg_stFilMod)
{
    rba_Reg_GTM_Tim_Channel_tst* ptrTIM = EpmHwEIni_CfgTIM[arg_idxFil].ptrTIMCh;
	// disable filter in TIM_Control 										                      
    ptrTIM->CTRL &= ~(1UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN_POS);
	
    // Set the filter mode for falling edge		  											      
	if (!arg_stRisngEdge)  
    {
        EpmHwE_CfgTIM[arg_idxFil].stFilModFallEdge = arg_stFilMod;
        // immediate propagation mode 														      
        if (!arg_stFilMod)
        {
            ptrTIM->CTRL &= ~(1UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE_POS);
        }
        // de-glitch mode 
        else
        {
            ptrTIM->CTRL |= (1UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE_POS);
        }
    }
	// Set the filter mode for rising edge		  											      
    else     
    {
        EpmHwE_CfgTIM[arg_idxFil].stFilModRisngEdge = arg_stFilMod;
        // immediate propagation mode 													         
        if (!arg_stFilMod)
        {
            ptrTIM->CTRL &= ~(1UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE_POS);
        }
        // de-glitch mode 																          
        else
        {
            ptrTIM->CTRL |= (1UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE_POS);
		}
    }
    // enable filter enable in TIM_Control 											              
    ptrTIM->CTRL |= (1UL << RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN_POS);	
}

/**
 ***************************************************************************************************
 * EpmHwE_FilSetTiFE
 * This function will set the glitch time (in de-glitch mode) or acceptance time (in immediate
 * edge propagation mode) for falling edge. 
 * \param 		arg_idxFil			Signal ID
 *				arg_tiFil     		time for filtering in micro second
 * \return  	none
 ***************************************************************************************************
 */
void EpmHwE_FilSetTiFE(Epm_SigId_t arg_idxFil, sint32 arg_tiFil)
{
    rba_Reg_GTM_Tim_Channel_tst* ptrTIM = EpmHwEIni_CfgTIM[arg_idxFil].ptrTIMCh;
    uint32 tiGlitch = EpmHwe_CnvModuleClockUS2Ticks(arg_tiFil);
	static uint32 tiGlitch_Old = 0;

    if (tiGlitch != tiGlitch_Old)
    {
        ptrTIM->FLT_FE = tiGlitch;
        EpmHwE_CfgTIM[arg_idxFil].tiGlitchFallEdge = tiGlitch;
		#if (EPMHCRS_CRSSENSADD == 1) 
		if(EPM_CRS_ID == arg_idxFil)
		{
			EpmHCrS_TimPtr->FLT_FE = tiGlitch;
			EpmHwE_CfgTIM[EPM_CRS_ADD_ID].tiGlitchFallEdge = tiGlitch;
		}
		#endif
    }
	tiGlitch_Old = tiGlitch;
}

/**
 ***************************************************************************************************
 * EpmHwE_FilSetTiRE
 * This function will set the glitch time (in de-glitch mode) or acceptance time (in immediate
 * edge propagation mode) for rising edge. 
 * \param 		arg_idxFil			Signal ID
 *				arg_tiFil     		time for filtering in micro second
 * \return  	none
 ***************************************************************************************************
 */
void EpmHwE_FilSetTiRE(Epm_SigId_t arg_idxFil, sint32 arg_tiFil)
{
    rba_Reg_GTM_Tim_Channel_tst* ptrTIM = EpmHwEIni_CfgTIM[arg_idxFil].ptrTIMCh;
    uint32 tiGlitch = EpmHwe_CnvModuleClockUS2Ticks(arg_tiFil);
	static uint32 tiGlitch_Old = 0;

    if (tiGlitch != tiGlitch_Old)
    {
        ptrTIM->FLT_RE = tiGlitch;
        EpmHwE_CfgTIM[arg_idxFil].tiGlitchRisngEdge = tiGlitch;
		#if (EPMHCRS_CRSSENSADD == 1) 
		if(EPM_CRS_ID == arg_idxFil)
		{
			EpmHCrS_TimPtr->FLT_RE = tiGlitch;
			EpmHwE_CfgTIM[EPM_CRS_ADD_ID].tiGlitchRisngEdge = tiGlitch;
		}
		#endif
    }
	tiGlitch_Old = tiGlitch;
}

/**
****************************************************************************************************
* EpmHwE_FilIniGlbStruct
* This function initializes the global structure: EpmHwE_CfgTIMIdx[EPM_MAX_ID]
* \param  		none
* \return 		none
****************************************************************************************************
*/
void EpmHwE_FilIniGlbStruct(void)
{
    uint8 i;

    for (i = 0; i < EPM_MAX_ID; i++)
    {
        EpmHwE_CfgTIM[i].tiGlitchFallEdge  = 0;
        EpmHwE_CfgTIM[i].tiGlitchRisngEdge = 0;
        EpmHwE_CfgTIM[i].stFilModFallEdge  = 0;
        EpmHwE_CfgTIM[i].stFilModRisngEdge = 0;
    }
}

/**
 ***************************************************************************************************
 * EpmHwE_FilGetTiDlyFE
 * This function returns the value of the filter time for falling edge
 * \param 		arg_idxFil			Signal ID
 * \return 		filter time in individual de-glitch mode
 *				or 0 in immediate propagation mode
 ***************************************************************************************************
 */
uint32 EpmHwE_FilGetTiDlyFE(Epm_SigId_t arg_idxFil)
{
    if (EpmHwE_CfgTIM[arg_idxFil].stFilModFallEdge)
    {
        return (EpmHwE_CfgTIM[arg_idxFil].tiGlitchFallEdge);
    }
    else
    {
        return (0);
    }
}

/**
 ***************************************************************************************************
 * EpmHwE_FilGetTiDlyRE
 * This function returns the value of the filter time for falling edge
 * \param 		arg_idxFil			Signal ID
 * \return 		filter time in individual de-glitch mode
 *				or 0 in immediate propagation mode
 ***************************************************************************************************
 */
uint32 EpmHwE_FilGetTiDlyRE(Epm_SigId_t arg_idxFil)
{
    if (EpmHwE_CfgTIM[arg_idxFil].stFilModRisngEdge)
    {
        return (EpmHwE_CfgTIM[arg_idxFil].tiGlitchRisngEdge);
    }
    else
    {
        return (0);
    }
}
