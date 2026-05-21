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

#ifndef DELIB_STDACTRCOLIB_H_
#define DELIB_STDACTRCOLIB_H_


#if (COL_STDACTR_FEAT == 1)

  void DELib_StdActrCo( ActrElec_CoMsg                  *msg,
                        ActrElec_CoStat                 *stat,
                      uint32                            swtConf_C,
                      DELib_StdActr_Cal_t          const *cal,
                      sint32 Dt);
#endif /* DELIB_STDACTRCOLIB_H_ */
#endif		
