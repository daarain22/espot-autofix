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

#ifndef DELIB_STDACTRDDLIB_H_
#define DELIB_STDACTRDDLIB_H_

#if (COL_STDACTR_FEAT == 1)	


void DELib_StdActrDD( ActrElec_DDMsg                  *msg,
                    DELib_StdActr_Cal_t         const *cal,
                    uint32                            swtConf_C,
                    ActrElec_DDStat                   *stat,

                    DELib_StdActrDD_mp                *mp,

                    sint32 Dt);
#endif
#endif /* DELIB_STDACTRDDLIB_H_ */
