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

#ifndef DELIB_ELECACTRCOLIB_H_
#define DELIB_ELECACTRCOLIB_H_

#if (COL_ELECACTR_FEAT == 1)

void ActrLib_CO( ActrLib_CO_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        DELib_ElecActr_Cal_t const *cal,
        ActrLib_CO_mp *mp,
        ActrLib_CO_stat *stat,
        uint32 swtConf_C,
        uint32 swtConf2_C,
        const DELib_Eep_t *DELibEEP,
        sint32 Dt);
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
 void DELib_ElecActr_NoiseRngTestCalcIMPL(uint32 *stActr, 
							ActrLib_CO_mp *mp, 
							ActrLib_CO_stat *stat, 
							DELib_ElecActr_NoiseCal_t const *cal, 
							ActrLib_CO_msg *msg, 
							uint8 numArrSize, 
							DELIB_GLBDEF_FIR_T_IMPL * self, 
							DELIB_GLBDEF_FIRREAD_T_IMPL *NRead, 
							sint16 *uRawAry, 
							sint16 *uRawAryTmp);
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
#endif


#endif //DELIB_ELECACTRCOLIB_H_
