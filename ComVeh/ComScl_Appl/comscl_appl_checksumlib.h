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

#ifndef COMSCL_APPL_CHECKSUMLIB_H_
#define COMSCL_APPL_CHECKSUMLIB_H_

extern boolean rba_ComScl_EvalChk_EA888_B(uint8* data_pub,
                                uint8 value_ub,
                                uint8 BitOffset_ub,
                                uint8 BitLen_ub,
                                uint8* Checksum_ub);

extern uint8 rba_ComScl_GenChk_EA888_UB(uint8* PduPtr, uint8 PduLen_u8, uint8 BitOffset_u8, uint8 BitLen_u8);

#endif /* COMSCL_APPL_CHECKSUMLIB_H_ */
