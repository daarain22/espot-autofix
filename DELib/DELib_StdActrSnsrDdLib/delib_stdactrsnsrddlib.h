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

#ifndef DELIB_STDACTRDDSENSLIB_H_
#define DELIB_STDACTRDDSENSLIB_H_




#if (COL_STDACTR_FEAT == 1)	


void DELib_StdActrDDSens( ActrElec_DDSens                  *msg,
                          ActrElec_DDSensStat              *stat,
                          uint32                           swtConf_C,
						  uint32                           swtConf2_C,
                          DELib_StdActr_Cal_t             const  *cal,
                          sint32                           Dt);
#endif
#endif /* DELIB_STDACTRCOLIB_H_ */
