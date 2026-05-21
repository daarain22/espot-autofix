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

#include "cdshdg_gtmlib_inp.h"
#include "cdshdg_gtmlib.h"
#include "cdshdg_gtmlib_prot.h"



/* Start MCS channel with sequences */
void
cdshdg_gtmlib_inp_StartMcsChl (const CdShdg_GTMLib_InitMcs_t* CdShdg_GTMLib_InitMcs)
{
    uint8 numMCS;
    uint8 numMCSChl;
    CDShdg_GTMInputLib_ChlData_t* chlData_p;
    uint32* stack_p;

    /* initialize pointer to the channel data */
    chlData_p = &(CdShdg_GTMLib_InitMcs->chlMCSRam_p->Data);
    /* initialize pointer to the stack area */
    stack_p = &(CdShdg_GTMLib_InitMcs->chlMCSRam_p->MCSWrkData.stack[0]);
    /* number of the used MCS module */
    numMCS = (uint8)CdShdg_GTMLib_InitMcs->numMCS;
    /* number of the used MCS channel */
    numMCSChl = (uint8)CdShdg_GTMLib_InitMcs->numMCSChl;

	/* Set all channel related registers to their reset values and
	 * stop the channel operation. */
	cdshdg_gtmlib_reset_mcs_channel (numMCS, numMCSChl);

    /* initialize pointer to the store data buffer in the MCS-Ram */
    chlData_p->workdata_p = CdShdg_GtmLib_MakeMCSRamPtr
		((uint32 *)CdShdg_GTMLib_InitMcs->seqBuf_p, numMCS);

    /* initialize pointer to the sequence data buffer in the MCS-Ram */
    chlData_p->storedata_p = CdShdg_GtmLib_MakeMCSRamPtr
		((uint32 *)CdShdg_GTMLib_InitMcs->storeBuf_p, numMCS);

    /* init R5 and R7 of MCS channel */
    /* assign instance of the channel data to the MCS channel */
    GTM.MCS[numMCS].CH[numMCSChl].R5 = CdShdg_GtmLib_MakeMCSRamPtr
		((uint32*)(void*)chlData_p, numMCS);
    /* initialize the stack pointer */
    GTM.MCS[numMCS].CH[numMCSChl].R7 = CdShdg_GtmLib_MakeMCSRamPtr((uint32*)stack_p, numMCS);

    /* reenable MCS channel interrupt */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_EN = 1u;
    /* notify the interrupt on the MCS
       TODO: eventually also interrupts on IFX service request nodes have to be cleared */
    GTM.MCS[numMCS].CH[numMCSChl].IRQ_NOTIFY = 0x1;
    /* start the MCS channel */
    GTM.MCS[numMCS].CH[numMCSChl].CTRL = 1u;
}

/* Initialize TIM */
void
cdshdg_gtmlib_InitTim (uint8 numTIM_u8, uint8 numTIMChl_u8, uint8 enableInterrupt_u8,
					   enum cdshdg_gtminputlib_Modes ToutMode_e, uint8 Tout_u8,
					   uint8 numClkTout_u8, uint32 tiFilDur_u32)
{
    uint32 temp_u32;
    uint32 ctrlWrd_u32;
    /* Reset TIM-Channel */
    ctrlWrd_u32 = 0;

	/* difference between GTM1.4 and 1.5 for Timeout unit */
#   if(CDSHDG_GTM_VAR == CDSHDG_GTM_VER_LESS_1_5_x)
    /* Reset TIM */
	GTM.TIM[numTIM_u8].RST |= (uint32)(1 << numTIMChl_u8);
	/* Check, if timeout desired */
	if (ToutMode_e != cdshdg_input_mode_disable)
	{
		/* Enable TDU */
	    temp_u32  = 1;
		/* choose CMU_CLK1 for TDU */
	    temp_u32 += (numClkTout_u8<<1);
		/* shift Tout-Value to right position */
	    temp_u32 += (uint32)(Tout_u8<<8);
	    GTM.TIM[numTIM_u8].CH[numTIMChl_u8].TDU = temp_u32;
	}
#   else
    /* Reset TIM */
	GTM.TIM[numTIM_u8].GC.RST |= (uint32)(1 << numTIMChl_u8);
	/* Check, if timeout desired */
	if (ToutMode_e != cdshdg_input_mode_disable)
	{

		/* Set Bit 30 and 31 to enable Time out for both edges */
		ctrlWrd_u32 = 0xC0000000;
		/* choose CMU_CLK_X for TDU */
	    temp_u32 = (numClkTout_u8<<28);
		/* shift Tout-Value to right position */
	    temp_u32 += (Tout_u8);
	    GTM.TIM[numTIM_u8].CH[numTIMChl_u8].TDUV = temp_u32;
	}
#   endif
	/* Set give filter time to fliter registers */
	GTM.TIM[numTIM_u8].CH[numTIMChl_u8].FLT_FE = rba_Gtm_Clk0Ns2Ticks(tiFilDur_u32);
	GTM.TIM[numTIM_u8].CH[numTIMChl_u8].FLT_RE = rba_Gtm_Clk0Ns2Ticks(tiFilDur_u32);

	/* Basic setup for TIM */
	/* if TIM0 is used, the upper 23 Bits of TBU0 must be used (50ns-config forEPM) */
	if (numTIM_u8 == 0)
	{
		/* TIM_EN=1, TIM_MODE=TIEM,, OSM=Continuous, ARU_EN=1,
		 * CICTRL=0, GPR0=TBU0, GPR1=TBU1, TBU0_SEL = 1 (Bit 26..3) CNTS_SEL= use CNT,
		 * DSL=0, ISL= Irgnore DSL, FLT= Enable, Flt_RE = Debounce Up/Down,
		 * Flt_Re = Debounce Up/Down */
		ctrlWrd_u32 |= 0x005144A5;
	}
	else
	{
		/* all other TIM-Modules have the 400ns Ticks per default */
		/* TIM_EN=1, TIM_MODE=TIEM,, OSM=Continuous, ARU_EN=1,
		 * CICTRL=0, GPR0=TBU0, GPR1=TBU1, CNTS_SEL= use CNT, DSL=0, ISL= Irgnore DSL,
		 * FLT= Enable, Flt_RE = Debounce Up/Down, Flt_Re = Debounce Up/Down */
		ctrlWrd_u32 |= 0x00514425;
	}

	/* TIM-CTRL-Register Set */
    GTM.TIM[numTIM_u8].CH[numTIMChl_u8].CTRL = ctrlWrd_u32 ;
    /* enable/disable TIM interrupt, interrupts can also be triggered by MCS channel program */
    GTM.TIM[numTIM_u8].CH[numTIMChl_u8].IRQ_EN = enableInterrupt_u8;
}


void
cdshdg_gtmlib_cnvTBUToClk (uint32 Tout_u32, uint32* tiClk_pu32, uint8* numClk_pu8,
						   uint32* tiMaxDe_pu32)
{
	/* Time value from TBU converted to ns (nano seconds) */
    uint32 tiTbuNs_u32;
	/* time value converted to the corresponding clok*/
    uint32 tiClkVal_u32;

    *tiClk_pu32 = 0;     /* Default feedback value */
    *numClk_pu8= 0xff;   /* Default feedback value */

    /* convert input value to ns*/
    tiTbuNs_u32 = Mfx_Mul_u32u32_u32( rba_Gtm_Tbu0Ticks2Us(Tout_u32), 1000);


    /* check if clock line is configured */
#   ifdef RBA_GTM_CLK0_T_NS
    /* convert given time in ns to Ticks on Clk x */
    tiClkVal_u32 = Mfx_Div_u32u32_u32 (tiTbuNs_u32, (uint32)RBA_GTM_CLK0_T_NS);
    /* check if converted ticks is bigger than maximum allowed TOUT by TIM (8Bit) */
    if (tiClkVal_u32 < 0xFF)
    {
        /*When converted value is smaller use as feedback*/
        *tiClk_pu32 = tiClkVal_u32+1;
        /*name Clk x as used one*/
        *numClk_pu8 = 0;
        /*calculate maximum deviation from +1 Tick*/
        *tiMaxDe_pu32 = rba_Gtm_Tbu0Us2Ticks
			(Mfx_Div_u32u32_u32((uint32)RBA_GTM_CLK0_T_NS, 1000) + 1);
    }
    else
#   endif
    {
		/* when converted value is bigger than allowed continued on next clock line */
#       ifdef RBA_GTM_CLK1_T_NS
        tiClkVal_u32 = Mfx_Div_u32u32_u32 (tiTbuNs_u32, (uint32)RBA_GTM_CLK1_T_NS);
        if (tiClkVal_u32 < 0xFF)
        {
            /* When converted value is smaller use as feedback */
            *tiClk_pu32 = tiClkVal_u32+1;
            /* name Clk x as used one */
            *numClk_pu8 = 1;
            /* calculate maximum deviation from +1 Tick */
            *tiMaxDe_pu32 = rba_Gtm_Tbu0Us2Ticks
				(Mfx_Div_u32u32_u32((uint32)RBA_GTM_CLK1_T_NS, 1000) + 1);
        }
        else
#       endif
        {
#           ifdef RBA_GTM_CLK2_T_NS
            tiClkVal_u32 = Mfx_Div_u32u32_u32(tiTbuNs_u32,(uint32)RBA_GTM_CLK2_T_NS);
            if (tiClkVal_u32 < 0xFF)
            {
                /* When converted value is smaller use as feedback */
                *tiClk_pu32 = tiClkVal_u32+1;
                /* name Clk x as used one */
                *numClk_pu8 = 2;
                /* calculate maximum deviation from +1 Tick */
                *tiMaxDe_pu32 = rba_Gtm_Tbu0Us2Ticks
					( Mfx_Div_u32u32_u32((uint32)RBA_GTM_CLK2_T_NS, 1000) + 1);
            }
            else
#           endif
            {
#               ifdef RBA_GTM_CLK3_T_NS
                tiClkVal_u32 = Mfx_Div_u32u32_u32 (tiTbuNs_u32, (uint32)RBA_GTM_CLK3_T_NS);
                if (tiClkVal_u32 < 0xFF)
                {
                    /* When converted value is smaller use as feedback */
                    *tiClk_pu32 = tiClkVal_u32 + 1;
                    /* name Clk x as used one */
                    *numClk_pu8 = 3;
                    /* calculate maximum deviation from +1 Tick */
                    *tiMaxDe_pu32 = rba_Gtm_Tbu0Us2Ticks
						(Mfx_Div_u32u32_u32 ((uint32)RBA_GTM_CLK3_T_NS, 1000) + 1);
                }
                else
#               endif
                {
#                   ifdef RBA_GTM_CLK4_T_NS
                    tiClkVal_u32 = Mfx_Div_u32u32_u32(tiTbuNs_u32, (uint32)RBA_GTM_CLK4_T_NS);
                    if (tiClkVal_u32 < 0xFF)
                    {
                        /* When converted value is smaller use as feedback */
                        *tiClk_pu32 = tiClkVal_u32+1;
                        /* name Clk x as used one */
                        *numClk_pu8 = 4;
                        /* calculate maximum deviation from +1 Tick */
                        *tiMaxDe_pu32 = rba_Gtm_Tbu0Us2Ticks
							(Mfx_Div_u32u32_u32((uint32)RBA_GTM_CLK4_T_NS, 1000) + 1);
                    }
                    else
#                   endif
					{
#                       ifdef RBA_GTM_CLK5_T_NS
                        tiClkVal_u32 = Mfx_Div_u32u32_u32 (tiTbuNs_u32, (uint32)RBA_GTM_CLK5_T_NS);
                        if (tiClkVal_u32 < 0xFF)
                        {
                            /* When converted value is smaller use as feedback */
                            *tiClk_pu32 = tiClkVal_u32+1;
                            /* name Clk x as used one */
                            *numClk_pu8 = 4;
                            /* calculate maximum deviation from +1 Tick */
                            *tiMaxDe_pu32 = rba_Gtm_Tbu0Us2Ticks
								(Mfx_Div_u32u32_u32((uint32)RBA_GTM_CLK4_T_NS, 1000) + 1);
                        }
#                       endif
                    }
                }
            }
        }
    }
}

void 
cdshdg_gtmlib_inp_ClrChanDynData (CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st)
{
    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.StrtDly 	= 0xFFFFFFFF;
    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.TiFilDurn 	= 0;
    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.TiSeqEnd 	= 0xFFFFFFFF;
    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.numElm 		= 0xFFFFFFFF;
	CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.eventctr 	= 0;
	CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.irstate		= 0;
}

void
cdshdg_gtmlib_inp_SetNumElem (uint32 numElem_u32,
							  CdShdg_GTMLib_InitMcs_t* CdShdg_GTMLib_InitMcs_st)
{
	CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.numElm      = numElem_u32;
}

void
cdshdg_gtmlib_inp_SetStrtDly (uint32 StrtDly_u32,
							  enum cdshdg_gtminputlib_Modes StrtDlyMode_e,
							  CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st)
{
    uint32 tempSetWord_u32;

    if (StrtDlyMode_e == cdshdg_input_mode_disable)
    {
        tempSetWord_u32 = 0x80000000;
    }
    else if(StrtDlyMode_e == cdshdg_input_mode_time)
    {
        tempSetWord_u32 = (StrtDly_u32)&0xffffff; /* Limit to 24 Bit */
    }
    else if(StrtDlyMode_e == cdshdg_input_mode_angle)
    {
        tempSetWord_u32 = 0x01000000;
        tempSetWord_u32 += (StrtDly_u32)&0xffffff; /* Limit to 24 Bit */
    }
    else
    {
        tempSetWord_u32  = 0xffffffff;
    }
    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.StrtDly = tempSetWord_u32;
}

void
cdshdg_gtmlib_inp_SetSeqEnd (uint32 SeqEnd_u32,
							 enum cdshdg_gtminputlib_Modes SeqEndMode_e,
							 CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st)
{
	uint32 tempSetWord_u32;

	if (SeqEndMode_e == cdshdg_input_mode_disable)
	{
	    tempSetWord_u32 = 0x80000000;
	}
	else if (SeqEndMode_e == cdshdg_input_mode_time)
	{
	    tempSetWord_u32 = (SeqEnd_u32)&0xffffff; /*Limit to 24 Bit*/
	}
    else if (SeqEndMode_e == cdshdg_input_mode_angle)
    {
        tempSetWord_u32 = 0x01000000;
        tempSetWord_u32 += (SeqEnd_u32)&0xffffff; /*Limit to 24 Bit*/
    }
    else
    {
        tempSetWord_u32  = 0xffffffff;
    }
    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.TiSeqEnd    = tempSetWord_u32;
}

void
cdshdg_gtmlib_inp_SetFilDur (uint32 FilDur_u32,
							 enum cdshdg_gtminputlib_Modes FilDurMode_e,
							 CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st)
{
    uint32 tempSetWord_u32;

    if ((FilDurMode_e == cdshdg_input_mode_time) ||
		(FilDurMode_e == cdshdg_input_mode_enable))
    {
		/* Limit to 24 Bit */
        tempSetWord_u32 = (FilDur_u32)&0xffffff;
    }
    else
    {
       tempSetWord_u32  = 0x80000000;
    }

    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.TiFilDurn   = tempSetWord_u32;
}

void
cdshdg_gtmlib_inp_SetTimAddr (uint8 numAruAddr_u8,
							  CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st)
{
    CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.MCSWrSlot = (uint32)numAruAddr_u8;
}


void
cdshdg_gtmib_inp_GetParamSet (uint32 TmrWrd1_u32, uint32 TmrWrd2_u32, uint32* tiVal_u32,
							  uint32* agVal_u32,  enum cdshdg_gtminputlib_Edges * EdgeDir_e,
							  uint8* IntrptGen_u8, uint8* OvrWrtElem_u8, uint8* ToutEvnt,
							  uint8* FiltMode, uint8* ValdVal)
{
    /* get captured value */
    *tiVal_u32 = Bfx_GetBits_u32u8u8_u32 
		(TmrWrd1_u32, CDSHDG_MCSASS_SMP0_TBU_POS, CDSHDG_MCSASS_SMP0_TBU_LEN);
    *agVal_u32 = Bfx_GetBits_u32u8u8_u32
		(TmrWrd2_u32, CDSHDG_MCSASS_SMP1_TBU_POS, CDSHDG_MCSASS_SMP1_TBU_LEN);

    /* Check for Edge direction */
    /* check for Risng edge */
    if (Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_RE_POS))
    {
        *EdgeDir_e = cdshdg_input_edge_rising;
    }
    /*check for Falling edge*/
    else if (Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_FE_POS))
    {
        *EdgeDir_e = cdshdg_input_edge_falling;
    }
    else
    {
        *EdgeDir_e = cdshdg_input_edge_none;
    }

    /* Copy Interrput generation Bit */
    *IntrptGen_u8 = (uint8) Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_INT_POS);

    /* Copy Overwrite Mode Bit */
    *OvrWrtElem_u8 = (uint8) Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_OVR_MOD_POS);

    /*Copy Time Out Bit*/
    *ToutEvnt = (uint8) Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_TOE_POS);

    /* Copy Filter Mode Bit */
    *FiltMode = (uint8) Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_LPF_POS);

    /* Copy Valid Bit */
    *ValdVal = (uint8) Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_VLD_POS);
}

boolean
cdshdg_gtmib_inp_GetToutSt (uint32 TmrWrd1_u32)
{
    boolean retVal_b;

    retVal_b = (boolean) Bfx_GetBit_u32u8_u8 (TmrWrd1_u32, CDSHDG_MCSASS_SMP0_TOE_POS);

    return (retVal_b);
}

void
cdshdg_gtmlib_inp_GetCaptVal (uint32* TmrWrd1_u32, uint32* TmrWrd2_u32, uint8 numSampl_u8,
							  CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st)
{
    uint8 arrAcces_u8;
    arrAcces_u8 = numSampl_u8*2;
    *TmrWrd1_u32 = CdShdg_GTMLib_InitMcs_st->storeBuf_p[arrAcces_u8];
    *TmrWrd2_u32 = CdShdg_GTMLib_InitMcs_st->storeBuf_p[arrAcces_u8+1];
    CdShdg_GTMLib_InitMcs_st->storeBuf_p[arrAcces_u8] = 0;
    CdShdg_GTMLib_InitMcs_st->storeBuf_p[arrAcces_u8+1] = 0;
}

Std_ReturnType 
cdshdg_gtmlib_inp_GetLtstVal (uint8* numLtstVal_u8,
							  const CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st)
{
	uint32 tempAddr_u32;
	uint32 storeAct_u32;
	uint32 storeBas_u32;
	Std_ReturnType stRetType_t;

	stRetType_t = E_NOT_OK;
	storeAct_u32 = CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->MCSWrkData.storeactdata_p;
	storeBas_u32 = CdShdg_GTMLib_InitMcs_st->chlMCSRam_p->Data.storedata_p;

	/* Substract actual write address from basic adress to get last write element */
	if(storeAct_u32 != 0)
	{
		tempAddr_u32= storeAct_u32 - storeBas_u32;
		*numLtstVal_u8 = (uint8)tempAddr_u32/2;
		stRetType_t = E_OK;
	}

	*numLtstVal_u8 = 0;
	return (stRetType_t);
}

void
cdshdg_gtmlib_inp_StopMCSChan (const CdShdg_GTMLib_InitMcs_t* ptrChanData)
{
	/* Set all channel related registers to their reset values and
	 * stop the channel operation. */
	cdshdg_gtmlib_reset_mcs_channel ((uint8)ptrChanData->numMCS, (uint8)ptrChanData->numMCSChl);
}
