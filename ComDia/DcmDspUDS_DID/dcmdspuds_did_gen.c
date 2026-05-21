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
</RBHead>*//* Exporter Version(s):
 AR31CFileExporter.java,v 1.1.2.1 2012/05/01 18:41:10 eschlot Exp 
 ConfigExporter.java,v 1.5.2.5 2012/05/07 21:56:31 eschlot Exp 
*/

#include "DcmDspUDS_DID_gen.h"


#ifndef EPM_MEASURE_SY
  #error '>>> EPM_MEASURE_SY undefined!'
#endif

#ifndef CMBTYP_SY
  #error '>>> CMBTYP_SY undefined!'
#endif

#ifndef CMBTYP_GS
  #error '>>> CMBTYP_GS undefined!'
#endif


/* output of signal: SyC_stSub_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0xf202_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_stSub_s);
}

/* output of signal: SyC_stPreDrv_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0xf202_1_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_stPreDrv_s);
}

/* output of signal: SyC_stPostDrv_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0xf202_2_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_stPostDrv_s);
}

/* output of signal: SyC_tiPreDrv_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0xf202_3_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_tiPreDrv_s);
}

/* output of signal: SyC_tiIniEnd_mp_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0xf202_4_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_tiIniEnd_mp_s);
}

/* output of signal: SyC_tiBoot_mp_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0xf201_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_tiBoot_mp_s);
}

/* output of signal: SyC_tiDrv_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0xf200_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_tiDrv_s);
}

/* output of signal: Epm_nEng_s : Engine Speed */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1000_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_Epm_nEng_s);
}

/* output of signal: SyC_tiDrv_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1002_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_tiDrv_s);
}

/* output of signal: APP1_uRaw_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1002_1_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_APP1_uRaw_s);
}

/* output of signal: BattU_uRaw_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1002_2_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_BattU_uRaw_s);
}

/* output of signal: BrkP_uRaw_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1002_3_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_BrkP_uRaw_s);
}

/* output of signal: bitfield_1003 : Bitfield on T15 state */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1003_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_Virtual_bitfield_1003);
}

/* output of signal: SyC_stSub_s : System State */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1005_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_stSub_s);
}

/* output of signal: DFES_numDFC_0__s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1006_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_DFES_numDFC_0__s);
}

/* output of signal: DFES_stChk_0__s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1006_1_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_DFES_stChk_0__s);
}

/* output of signal: EngDa_tEng_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1007_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_EngDa_tEng_s);
}

/* output of signal: Epm_tiSpd2Zero_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1008_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_Epm_tiSpd2Zero_s);
}

/* output of signal: Epm_tiSegRaw_mp_s :  */

#if !((EPM_MEASURE_SY>0))
#error   >>> error: existence condition not fulfilled for 'Epm_tiSegRaw_mp'
#endif
#ifndef SIGNALS_LENGTH_Epm_tiSegRaw_mp_s_DIA
#error   >>> error: signal not existent for 'Epm_tiSegRaw_mp'
#endif
FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1008_1_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_Epm_tiSegRaw_mp_s);
}

/* output of signal: EnvT_uRaw_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1008_2_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_EnvT_uRaw_s);
}

/* output of signal: TECU_t_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1009_0_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_TECU_t_s);
}

/* output of signal: vfzg_s :  */

#if ((CMBTYP_SY==CMBTYP_GS))
#ifdef SIGNALS_LENGTH_vfzg_s_DIA
FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1009_1_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_vfzg_s);
}
#else
#error >>> signal not existent for 'vfzg_s' but existence condition is fulfilled! 
#endif
#endif

/* output of signal: SyC_tiDrv_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1009_2_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_SyC_tiDrv_s);
}

/* output of signal: OilP_p_s :  */

FUNC(Std_ReturnType, DCM_CODE) DcmDspUDS_RDBI_ID_0x1009_3_ReadData(uint8* Data)
{
  return DcmDspUDS_DID_ReadSignal(Data,SIGNALS_OilP_p_s);
}

/* Signal for Bitfield function: bitfield_1003: Bitfield on T15 state */
uint32 bitfield_1003_func(sint32 param)
{
  uint32 value;
  PARAM_UNUSED(param);
  value=0x00;
  /* Description: b */
  if (GET_T15_flgOn) {
    value|=(1<<1);
  }
/* Description: c */
  if (GET_T15_st) {
    value|=(1<<2);
  }
  return value;
}
