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
/* Exporter Version(s):
 AR31CFileExporter.java,v 1.1.2.1 2012/05/01 18:41:10 eschlot Exp 
 ConfigExporter.java,v 1.5.2.5 2012/05/07 21:56:31 eschlot Exp 
*/
#ifndef _DCMDSPUDS_DID_GEN_H_
#define _DCMDSPUDS_DID_GEN_H_

#include "DcmDspUDS_DID.h"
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


/* output of signal: SyC_stPreDrv_s :  */


/* output of signal: SyC_stPostDrv_s :  */


/* output of signal: SyC_tiPreDrv_s :  */


/* output of signal: SyC_tiIniEnd_mp_s :  */


/* output of signal: SyC_tiBoot_mp_s :  */


/* output of signal: SyC_tiDrv_s :  */


/* output of signal: Epm_nEng_s : Engine Speed */


/* output of PID: MIL Reading and Control */


/* output of signal: SyC_tiDrv_s :  */


/* output of signal: APP1_uRaw_s :  */


/* output of signal: BattU_uRaw_s :  */


/* output of signal: BrkP_uRaw_s :  */


/* output of signal: bitfield_1003 : Bitfield on T15 state */


/* output of PID: rba_OsShell_Cntr20msTask */


/* output of signal: SyC_stSub_s : System State */


/* output of signal: DFES_numDFC_0__s :  */


/* output of signal: DFES_stChk_0__s :  */


/* output of signal: EngDa_tEng_s :  */


/* output of signal: Epm_tiSpd2Zero_s :  */


/* output of signal: Epm_tiSegRaw_mp_s :  */

#if !((EPM_MEASURE_SY>0))
#error   >>> error: existence condition not fulfilled for 'Epm_tiSegRaw_mp'
#endif
#ifndef SIGNALS_LENGTH_Epm_tiSegRaw_mp_s_DIA
#error   >>> error: signal not existent for 'Epm_tiSegRaw_mp'
#endif

/* output of signal: EnvT_uRaw_s :  */


/* output of signal: TECU_t_s :  */


/* output of signal: vfzg_s :  */

#if ((CMBTYP_SY==CMBTYP_GS))
#ifdef SIGNALS_LENGTH_vfzg_s_DIA
#else
#error >>> signal not existent for 'vfzg_s' but existence condition is fulfilled! 
#endif
#endif

/* output of signal: SyC_tiDrv_s :  */


/* output of signal: OilP_p_s :  */


/* output of PID: EGR Reading and Control */


/* output of PID: C100_AVSTest1 */


/* output of PID: C101_AVSTest2 */


/* output of PID: C102_AVSTest3 */


/* output of PID: C103_AVSTest4 */


/* output of PID:  */


/* output of PID: ActiveDiagnosticSessionDataIdentifier */


/* output of PID: VIN */


/* output of PID:  */


/* output of PID: repairShopCodeOrTesterSerialNumberDataIdentifier */


/* output of PID: programmingDateDataIdentifier */


/* output of PID: systemSupplierCBIdentification */


/* output of PID: systemSupplierBootCtrlIdentification */


/* output of PID: systemSupplierInfoBlockTTNumbers */


/* output of PID: systemSupplierInfoBlockTestResults */


/* Signal for Bitfield function: bitfield_1003: Bitfield on T15 state */
uint32 bitfield_1003_func(sint32 param);


#endif /* double include protection*/
