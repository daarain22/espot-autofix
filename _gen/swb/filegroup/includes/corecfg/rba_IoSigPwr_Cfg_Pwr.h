/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGPWR_CFG_PWR_H
#define RBA_IOSIGPWR_CFG_PWR_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Routing for rba_IoSigPwr_GetReg_SIGNAL(boolean *isActive_b)
#define rba_IoSigPwr_GetReg_Bo_En(stp)              rba_IoExtCy327_GetReg_Bo_En(stp)
#define rba_IoSigPwr_GetReg_Boost_TLim(stp)         rba_IoExtCy327_GetReg_Boost_TLim(stp)
#define rba_IoSigPwr_GetReg_Can_Wak_Cond(stp)       rba_IoExtCy327_GetReg_Can_Wak_Cond(stp)
#define rba_IoSigPwr_GetReg_Can_Wak_En(stp)         rba_IoExtCy327_GetReg_Can_Wak_En(stp)
#define rba_IoSigPwr_GetReg_Fin_Wak(stp)            rba_IoExtCy327_GetReg_Fin_Wak(stp)
#define rba_IoSigPwr_GetReg_Fin_Wak_E(stp)          rba_IoExtCy327_GetReg_Fin_Wak_E(stp)
#define rba_IoSigPwr_GetReg_Nl(stp)                 rba_IoExtCy327_GetReg_Nl(stp)
#define rba_IoSigPwr_GetReg_NlRst(stp)              rba_IoExtCy327_GetReg_NlRst(stp)
#define rba_IoSigPwr_GetReg_Pf_U_Sup(stp)           rba_IoExtCy327_GetReg_Pf_U_Sup(stp)
#define rba_IoSigPwr_GetReg_PsOff(stp)              rba_IoExtCy327_GetReg_PsOff(stp)
#define rba_IoSigPwr_GetReg_R_Wak1_Event(stp)       rba_IoExtCy327_GetReg_R_Wak1_Event(stp)
#define rba_IoSigPwr_GetReg_R_Wak2_Event(stp)       rba_IoExtCy327_GetReg_R_Wak2_Event(stp)
#define rba_IoSigPwr_GetReg_R_Wak3_Event(stp)       rba_IoExtCy327_GetReg_R_Wak3_Event(stp)
#define rba_IoSigPwr_GetReg_Vpr_Conf(stp)           rba_IoExtCy327_GetReg_Vpr_Conf(stp)
#define rba_IoSigPwr_GetReg_Bo_On(stp)              rba_IoExtCy327_GetReg_Bo_On(stp)                // Read only feature
#define rba_IoSigPwr_GetReg_R_SetMr(stp)            rba_IoExtCy327_GetReg_R_SetMr(stp)              // Read only feature
#define rba_IoSigPwr_GetReg_R_Wak_Can(stp)          rba_IoExtCy327_GetReg_R_Wak_Can(stp)            // Read only feature
#define rba_IoSigPwr_GetReg_R_Wak_Pin1(stp)         rba_IoExtCy327_GetReg_R_Wak_Pin1(stp)           // Read only feature
#define rba_IoSigPwr_GetReg_R_Wak_Pin2(stp)         rba_IoExtCy327_GetReg_R_Wak_Pin2(stp)           // Read only feature
#define rba_IoSigPwr_GetReg_R_Wak_Pin3(stp)         rba_IoExtCy327_GetReg_R_Wak_Pin3(stp)           // Read only feature
#define rba_IoSigPwr_GetReg_R_Wak_Stc(stp)          rba_IoExtCy327_GetReg_R_Wak_Stc(stp)            // Read only feature
#define rba_IoSigPwr_GetReg_St(stp)                 rba_IoExtCy327_GetReg_St(stp)                   // Read only feature
#define rba_IoSigPwr_GetReg_Wak_Pin1(stp)           rba_IoExtCy327_GetReg_Wak_Pin1(stp)             // Read only feature
#define rba_IoSigPwr_GetReg_Wak_Pin2(stp)           rba_IoExtCy327_GetReg_Wak_Pin2(stp)             // Read only feature
#define rba_IoSigPwr_GetReg_Wak_Pin3(stp)           rba_IoExtCy327_GetReg_Wak_Pin3(stp)             // Read only feature

// Routing for rba_IoSigPwr_SetReg_SIGNAL(boolean isActive_b)
#define rba_IoSigPwr_SetReg_Bo_En(st)               rba_IoExtCy327_SetReg_Bo_En(st)
#define rba_IoSigPwr_SetReg_Boost_TLim(st)          rba_IoExtCy327_SetReg_Boost_TLim(st)
#define rba_IoSigPwr_SetReg_Can_Wak_Cond(st)        rba_IoExtCy327_SetReg_Can_Wak_Cond(st)
#define rba_IoSigPwr_SetReg_Can_Wak_En(st)          rba_IoExtCy327_SetReg_Can_Wak_En(st)
#define rba_IoSigPwr_SetReg_Fin_Wak(st)             rba_IoExtCy327_SetReg_Fin_Wak(st)
#define rba_IoSigPwr_SetReg_Fin_Wak_E(st)           rba_IoExtCy327_SetReg_Fin_Wak_E(st)
#define rba_IoSigPwr_SetReg_Nl(st)                  rba_IoExtCy327_SetReg_Nl(st)
#define rba_IoSigPwr_SetReg_NlRst(st)               rba_IoExtCy327_SetReg_NlRst(st)
#define rba_IoSigPwr_SetReg_Pf_U_Sup(st)            rba_IoExtCy327_SetReg_Pf_U_Sup(st)
#define rba_IoSigPwr_SetReg_PsOff(st)               rba_IoExtCy327_SetReg_PsOff(st)
#define rba_IoSigPwr_SetReg_R_Wak1_Event(st)        rba_IoExtCy327_SetReg_R_Wak1_Event(st)
#define rba_IoSigPwr_SetReg_R_Wak2_Event(st)        rba_IoExtCy327_SetReg_R_Wak2_Event(st)
#define rba_IoSigPwr_SetReg_R_Wak3_Event(st)        rba_IoExtCy327_SetReg_R_Wak3_Event(st)
#define rba_IoSigPwr_SetReg_Vpr_Conf(st)            rba_IoExtCy327_SetReg_Vpr_Conf(st)


#endif
