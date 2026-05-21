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


#ifndef _CDSHDG_GTMINPUTLIB_H
#define _CDSHDG_GTMINPUTLIB_H

#include "rba_Gtm.h"
#include "rba_Reg.h"
#include "cdshdg_gtmlib_inp_mcsass.h"
#include "cdshdg_gtmlib_mcsasm.h"
#include "cdrv_gtmlib_conf.h"
#include "Bfx.h"
#include "Mfx.h"


/* MCS data that must not be written by CPU when MCS program is running.
   they have to be initialized on any new start of the MCS channel program. */
typedef struct
{
    /* counter which is incremented at every event, reset at sequence start */
    uint32 eventctr;
    /* interrupt state: set to eventctr in case the MCS channel performs a CPU interrupt, reset at pulse start  */
    uint32 irstate;
    /* edge data address */
    uint32 workdata_p;
    /* base address where captured data (SR0/SR1) shall be stored */
    uint32 storedata_p;
    /* remaining number of repetitions */
    uint32 cntrpt;
    /* MCS write address / port [0:23] */
    uint32 MCSWrSlot;
	/*Number of elements to be captured*/
	uint32 numElm;
	/* Delay till Start of sequence in Time or Phi*/
	uint32 StrtDly;
	/* End of Sequence in Ti*/
	uint32 TiSeqEnd;
	/*Filter lenght for ignored Events in Ticks*/
	uint32 TiFilDurn;
} CDShdg_GTMInputLib_ChlData_t;


/* MCS work data that must never be written by CPU. Internal MCS work data. */
#define CDSHDG_GTMINPUTLIB_CHLSTACKLEN 0x7
typedef struct
{
    /* actual address where captured data (SR0/SR1) shall be stored */
    uint32 storeactdata_p;
    /* channel program's stack area */
    uint32 stack[CDSHDG_GTMINPUTLIB_CHLSTACKLEN];
} CDShdg_GTMInputLib_ChlWrkData_t;



/* Layout of the MCS channel data */
typedef struct
{
    CDShdg_GTMInputLib_ChlData_t Data;
    CDShdg_GTMInputLib_ChlWrkData_t MCSWrkData;
} CDShdg_GTMInputLib_ChlMCSRam_t;

/* data structure for initialisation information */
typedef struct
{
    /* number of the used MCS module */
    uint32 numMCS;
    /* number of the used MCS channel */
    uint32 numMCSChl;
    /* pointer to the channel specific MCS data structure */
    CDShdg_GTMInputLib_ChlMCSRam_t* chlMCSRam_p;
    /* pointer to the MCS sequence RAM */
    uint32* seqBuf_p;
    /* pointer to the MCS RAM where captured data is stored */
    uint32* storeBuf_p;
} CdShdg_GTMLib_InitMcs_t;

enum cdshdg_gtminputlib_Modes
{
    cdshdg_input_mode_enable,
    cdshdg_input_mode_time,
    cdshdg_input_mode_angle,
    cdshdg_input_mode_disable=255
};

enum cdshdg_gtminputlib_Edges
{
    cdshdg_input_edge_none,
    cdshdg_input_edge_rising,
    cdshdg_input_edge_falling
};

#define CDSHDG_GTMLIB_INP_CAPTRE	1
#define CDSHDG_GTMLIB_INP_IGNORERE	0
#define CDSHDG_GTMLIB_INP_CAPTFE	1
#define CDSHDG_GTMLIB_INP_IGNOREFE	0
#define CDSHDG_GTMLIB_INP_GENTINT	1
#define CDSHDG_GTMLIB_INP_NOINT		0
#define CDSHDG_GTMLIB_INP_OVRWRT	1
#define CDSHDG_GTMLIB_INP_CONTCAP	0
#define CDSHDG_GTMLIB_INP_SAVEVAL	1
#define CDSHDG_GTMLIB_INP_DISCVAL	0
#define CDSHDG_GTMLIB_INP_EOS		1
#define CDSHDG_GTMLIB_INP_NOTEOS	0


#define CDSHDG_GTMLIB_INP_SEQUENCE(capRe, capFe, genInt, OvrwrMod, SavVal, EoS) ( \
    (((capRe) << CDSHDG_MCSASS_CAPT_RE_POS) & CDSHDG_MCSASS_CAPT_RE_MSK) |    \
    (((capFe) << CDSHDG_MCSASS_CAPT_FE_POS) & CDSHDG_MCSASS_CAPT_FE_MSK) |    \
	(((genInt) << CDSHDG_MCSASS_GEN_INT_POS) & CDSHDG_MCSASS_GEN_INT_MSK) |   \
    (((OvrwrMod) << CDSHDG_MCSASS_OVR_MOD_POS) & CDSHDG_MCSASS_OVR_MOD_MSK) | \
    (((SavVal) << CDSHDG_MCSASS_SAV_VAL_POS) & CDSHDG_MCSASS_SAV_VAL_MSK)|    \
    (((EoS) << CDSHDG_MCSASS_EOS_POS) & CDSHDG_MCSASS_EOS_MSK ) )



/************************************************************************************
*   start the MCS channel
*
*   parameter: CdShdg_GTMLib_InitMcs_t*: pointer to data structure with required
*              information to set up the initialization sequence
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_inp_StartMcsChl (const CdShdg_GTMLib_InitMcs_t* CdShdg_GTMLib_InitMcs);

/************************************************************************************
*   build the initialisation sequence for the MCS channel to set TIM *
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_InitTim(uint8 numTIM_u8, uint8 numTIMChl_u8, uint8 enableInterrupt_u8, enum cdshdg_gtminputlib_Modes ToutMode_e, uint8 Tout_u8, uint8 numClkTout_u8, uint32 tiFilDur_u32);

/************************************************************************************
*   calculate the best Time out Unit value for given Time with actual configured clocks
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_cnvTBUToClk(uint32 Tout_u32, uint32* tiClk_pu32, uint8* numClk_pu8, uint32* tiMaxDe_pu32);

/************************************************************************************
*   Clear all signal related infos of TIM-Channel
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_inp_ClrChanDynData(CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st);

/************************************************************************************
*   set number of element for TIM-Channel
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_inp_SetNumElem(uint32 numElem_u32, CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st);

/************************************************************************************
*   set Start delay for TIM-Channel
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_inp_SetStrtDly(uint32 StrtDly_u32, enum cdshdg_gtminputlib_Modes StrtDlyMode_e, CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st);

/************************************************************************************
*   set sequence end for TIM-Channel
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_inp_SetSeqEnd(uint32 SeqEnd_u32, enum cdshdg_gtminputlib_Modes SeqEndMode_e, CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st);

/************************************************************************************
*   set Filter time for TIM-Channel
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_inp_SetFilDur(uint32 FilDur_u32, enum cdshdg_gtminputlib_Modes FilDurMode_e, CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st);

/************************************************************************************
*   set Read-Adress for MCS
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_inp_SetTimAddr(uint8 numAruAddr_u8, CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st);

/************************************************************************************
*   set Filter time for TIM-Channel
*
*   parameter:
*   return value: void
**************************************************************************************/
void cdshdg_gtmib_inp_GetParamSet(uint32 TmrWrd1_u32, uint32 TmrWrd2_u32, uint32* tiVal_u32, uint32* agVal_u32,  enum cdshdg_gtminputlib_Edges* EdgeDir_e, uint8* IntrptGen_u8, uint8* OvrWrtElem_u8, uint8* ToutEvnt, uint8* FiltMode, uint8* ValdVal);

void cdshdg_gtmlib_inp_GetCaptVal(uint32* TmrWrd1_u32, uint32* TmrWrd2_u32, uint8 numSampl_u8, CdShdg_GTMLib_InitMcs_t * CdShdg_GTMLib_InitMcs_st);

Std_ReturnType cdshdg_gtmlib_inp_GetLtstVal 
(uint8* numLtstVal_u8,
 const CdShdg_GTMLib_InitMcs_t* CdShdg_GTMLib_InitMcs_st);

boolean cdshdg_gtmib_inp_GetToutSt(uint32 TmrWrd1_u32);

void cdshdg_gtmlib_inp_StopMCSChan (const CdShdg_GTMLib_InitMcs_t* ptrChanData);
#endif
