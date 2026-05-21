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
#include "epmhcrs_sampling_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef EPMHCRS_CRSSENSADD
    #error >>>> 'EPMHCRS_CRSSENSADD' not defined!
#endif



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

rba_Reg_GTM_Tim_Channel_tst* EpmHCrS_TimPtr;


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */



/**
 ***************************************************************************************************
 * EpmHCrS_SamplingIni
 * This function configures the TIM channels which are used for crankshaft
 * \param           arg_idxFil       Signal ID
 * \return          none
 ***************************************************************************************************
 */


void EpmHCrS_SamplingIni(Epm_SigId_t arg_idxSig)
{
    rba_Reg_GTM_Tim_Channel_tst* ptrTIM = EpmHwEIni_CfgTIM[arg_idxSig].ptrTIMCh;

    // reset the control register
    ptrTIM->CTRL = 0x00000000UL;
    // configure the control register
    ptrTIM->CTRL |= EPMHCRS_CTRL_MASK;
    #if (EPMHCRS_CRSSENSADD == 1)
    if(EPM_CRS_ID == arg_idxSig)
    {
        // use lower resolution for the time stamps
        ptrTIM->CTRL |= SAMPLING_LOWRES;
    }
    else if(EPM_CRS_ADD_ID == arg_idxSig)
    {
        // use predecessor channel as input for the additional channel
        ptrTIM->CTRL |= SAMPLING_PREDEC_CH;
    }
	else
	{
		// avoiding MISRA warning
	}
    EpmHCrS_TimPtr = EpmHwEIni_CfgTIM[EPM_CRS_ADD_ID].ptrTIMCh;
    #else
    EpmHCrS_TimPtr = EpmHwEIni_CfgTIM[EPM_CRS_ID].ptrTIMCh;
    #endif
}



#if (EPMHCRS_DGIDIRCORRN)

/*
 ***************************************************************************************************
 * This function restores the active and inactive edge stamps and the overflow counter
 *
 * Parameter: no
 *
 * Return : no
 *
 ***************************************************************************************************
 */


void EpmHCrS_RestoreStampsDGI(void)
{
    // get index of buffer element of last edge (one edge before the actual edge)
    sint16 idxRd         = EpmHCrS_GetRdIdx();
    // read the time stamp of last active edge from signal buffer
    uint32 tiActvEdgeOld = EpmHCrS_GetBufTiActv(idxRd);
    // check if there is an overflow at bit 26 between last and actual time stamp
    if (((tiActvEdgeOld ^ EpmHCrS_tiActvEdge) & BIT27_MSK) != 0)
    {
        // in this case decrease bit 27
        EpmHCrS_tiStampExt -= 0x8000000;
    }
    // restore active edge stamp from buffer
    EpmHCrS_tiActvEdge   = tiActvEdgeOld;
    // restore passive edge stamp from buffer
    EpmHCrS_tiPasEdge    = EpmHCrS_GetBufTiPas(idxRd);
    // restore angle stamp from buffer
    EpmHCrS_agActvEdge   = EpmHCrS_GetBufAgActv(idxRd);
}

#endif
