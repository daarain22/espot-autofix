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

#ifndef _CDSHDG_GTMINPUTLIB_MCSASS
#define _CDSHDG_GTMINPUTLIB_MCSASS


/* Macros related to location of MCS memory:
   this leaves space for an 8 channel jump table. */
#define GTMINPUTLIB_MCSCODE_START  0x174
/**********************************************************************************************/


/* Bit position and mask macros:
   Goes into cdshdg_gtmlib.h */

/*Definition of Edgedata command word*/
/*------------------------------------*/
/* 32 Bit command Word*/
/*BP23-0 not assigned yet */

/*BP 24: detect Rising Edge*/
#define CDSHDG_MCSASS_CAPT_RE_POS 24
#define CDSHDG_MCSASS_CAPT_RE_LEN 1
#define CDSHDG_MCSASS_CAPT_RE_MSK 0x01000000

/*BP 25: detect Falling Edge*/
#define CDSHDG_MCSASS_CAPT_FE_POS 25
#define CDSHDG_MCSASS_CAPT_FE_LEN 1
#define CDSHDG_MCSASS_CAPT_FE_MSK 0x02000000

/*BP 26: generate Interrupt*/
#define CDSHDG_MCSASS_GEN_INT_POS 26
#define CDSHDG_MCSASS_GEN_INT_LEN 1
#define CDSHDG_MCSASS_GEN_INT_MSK 0x04000000

/*BP 27: activate Overwrite Mode*/
#define CDSHDG_MCSASS_OVR_MOD_POS 27
#define CDSHDG_MCSASS_OVR_MOD_LEN 1
#define CDSHDG_MCSASS_OVR_MOD_MSK 0x08000000

/*BP 28: not in use yet*/
/*BP 29: not in use yet*/

/*BP 30: Save Captured Value*/
#define CDSHDG_MCSASS_SAV_VAL_POS 30
#define CDSHDG_MCSASS_SAV_VAL_LEN 1
#define CDSHDG_MCSASS_SAV_VAL_MSK 0x40000000

/*BP 31: End of Sequence*/
#define CDSHDG_MCSASS_EOS_POS 31
#define CDSHDG_MCSASS_EOS_LEN 1
#define CDSHDG_MCSASS_EOS_MSK 0x80000000

/*Definition of Output Words*/
/*------------------------------------*/
/*Lower Word*/
/*BP 0-23: TBU value*/
#define CDSHDG_MCSASS_SMP0_TBU_POS 0
#define CDSHDG_MCSASS_SMP0_TBU_LEN 24
#define CDSHDG_MCSASS_SMP0_TBU_MSK 0x00FFFFFF

/*BP 24: Rising Edge occured*/
#define CDSHDG_MCSASS_SMP0_RE_POS 24
#define CDSHDG_MCSASS_SMP0_RE_LEN 1
#define CDSHDG_MCSASS_SMP0_RE_MSK 0x01000000

/*BP 25: Falling Edge occured*/
#define CDSHDG_MCSASS_SMP0_FE_POS 25
#define CDSHDG_MCSASS_SMP0_FE_LEN 1
#define CDSHDG_MCSASS_SMP0_FE_MSK 0x02000000

/*BP 26: generate Interrupt*/
#define CDSHDG_MCSASS_SMP0_INT_POS 26
#define CDSHDG_MCSASS_SMP0_INT_LEN 1
#define CDSHDG_MCSASS_SMP0_INT_MSK 0x04000000

/*BP 27: activate Overwrite Mode*/
#define CDSHDG_MCSASS_SMP0_OVR_MOD_POS 27
#define CDSHDG_MCSASS_SMP0_OVR_MOD_LEN 1
#define CDSHDG_MCSASS_SMP0_OVR_MOD_MSK 0x08000000

/*BP 28: Time out occured*/
#define CDSHDG_MCSASS_SMP0_TOE_POS 28
#define CDSHDG_MCSASS_SMP0_TOE_LEN 1
#define CDSHDG_MCSASS_SMP0_TOE_MSK 0x10000000

/*BP 29: Low Pass Filter Used*/
#define CDSHDG_MCSASS_SMP0_LPF_POS 29
#define CDSHDG_MCSASS_SMP0_LPF_LEN 1
#define CDSHDG_MCSASS_SMP0_LPF_MSK 0x20000000

/*BP 30: not used*/

/*BP 31: Valid Value stored*/
#define CDSHDG_MCSASS_SMP0_VLD_POS 31
#define CDSHDG_MCSASS_SMP0_VLD_LEN 1
#define CDSHDG_MCSASS_SMP0_VLD_MSK 0x80000000

/*Upper Word*/
/*BP 0-23: TBU value*/
#define CDSHDG_MCSASS_SMP1_TBU_POS 0
#define CDSHDG_MCSASS_SMP1_TBU_LEN 24
#define CDSHDG_MCSASS_SMP1_TBU_MSK 0x00FFFFFF

/*BP 24 - 31 not used */

#endif
/* _CDSHDG_GTMLIB_MCSASS */
