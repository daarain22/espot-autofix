/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  __
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *  C O R E
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/


#ifndef _ETC_AUTO_CONFPRIV_H
#define _ETC_AUTO_CONFPRIV_H



/*
 ***************************************************************************************************
 * External declarations for all messages that are used for range check of the environment check
 ***************************************************************************************************
*/







/*
 ***************************************************************************************************
 * External declarations for all used test component functions
 ***************************************************************************************************
*/
/** External declaration for test: CamPhaActrIntk                                                 */
extern uint16 GEVCtl_stCamPhaActrIntk_StrtPermMsg;
extern uint16 GEVCtl_stCamPhaActrIntk_StMsg;
extern uint16 GEVCtl_stCamPhaActrIntk_AbrtReasonMsg;

/** External declaration for test: CamsftFineAdpnIntk                                             */
extern uint16 GEVCtl_stCamsftFineAdpnIntk_StrtPermMsg;
extern uint16 GEVCtl_stCamsftFineAdpnIntk_StMsg;
extern uint16 GEVCtl_stCamsftFineAdpnIntk_AbrtReasonMsg;

/** External declaration for test: Etc_DfltTest                                                   */
/** No external declaration for START function as NULL pointer was configured */
/** No external declaration for STOP function as NULL pointer was configured */
/** No external declaration for GETSTATUS function as NULL pointer was configured */
/** No external declaration for ABORTREASON function as NULL pointer was configured */

/** External declaration for test: UEGO_EOL_TST                                                   */
extern uint16 UEGO_SRVTESTCLASS_IMPL_UEGO_GetStrtPerm(uint8 numPar_8, uint8 *Par_pu8);
extern uint16 UEGO_SRVTESTCLASS_IMPL_UEGO_GetStopPerm(void);
extern uint16 UEGO_SRVTESTCLASS_IMPL_UEGO_GetStatus(void);
/** No external declaration for ABORTREASON function as NULL pointer was configured */



/* _ETC_AUTO_CONFPRIV_H */
#endif
