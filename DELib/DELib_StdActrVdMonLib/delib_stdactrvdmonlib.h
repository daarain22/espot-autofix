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
#ifndef _DELIB_STDACTRVDMONLIB_H
#define _DELIB_STDACTRVDMONLIB_H

#if (COL_STDACTR_FEAT == 1)	

void DELib_StdActrVDMon( DELib_StdActr_VDMonMsg         *msg,
                    #if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1)
                    DELib_ElecActr_MSErrCal_t     const *MSErrCal,
#endif
                    DELib_StdActr_Cal_t          const *cal,
                    uint32                              swtConf_C,
					 uint32                             swtConf2_C,
                    DELib_StdActr_VDMonstat             *stat,
					DELib_StdActr_VDMon_mp				*mp,
                    sint32 Dt);
#endif
					#endif
