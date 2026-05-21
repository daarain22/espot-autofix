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

#ifndef  _EPMHCRS_INTERFACE_INL_H
#define  _EPMHCRS_INTERFACE_INL_H                   /* module identifier */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define EPMHCRS_SHFTPLSRNG          (EPMHCRS_MINPF_POS-EPMHCRS_PLAUS_MINPF_POS)
#define EPMHCRS_TIRSLSHFT           3


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


static uint32 EpmHCrS_ctGlitchOld;

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

 /* Inline Functions                                                                              */
 /* ====================================                                                          */

LOCAL_INLINE void EpmHCrS_InctIf (void);
LOCAL_INLINE void EpmHCrS_IfCntIncEngPos(sint16 ctIncPos);




// to execute at every tooth
LOCAL_INLINE void EpmHCrS_InctIf (void)
{
    if (EpmHCrS_stDirEvln != 0)
    {
        // glitch counter: ist vermutlich nicht notwendig, da Glitches durch die anderen Bedingungen erfasst werden
        EpmHCrS_stSigErr |= (uint16)((EpmHCrS_stDirEvln & EPMHCRS_PLSRNG_MSK) << EPMHCRS_SHFTPLSRNG);
    }
    // EPMHCRS_REVINC_POS should be removed from EpmHCrS_stSigErr
    // Reset in future only if rotation direction change
    /*
    if (EpmHCrS_stRotDir == EPMHCRS_ROT_RVS)
    {
        EpmHCrS_stSigErr |= (uint16)(1 << EPMHCRS_REVINC_POS);
    }
    */
    // EPMHCRS_GLITCHFILT_POS should be removed from EpmHCrS_stSigErr
    if (EpmHCrS_ctGlitch != EpmHCrS_ctGlitchOld)
    {
        EpmHCrS_ctGlitchOld = EpmHCrS_ctGlitch;
        EpmHCrS_stSigErr |= (uint16)(1 << EPMHCRS_GLITCHFILT_POS);
    }
}


// interface to obsolete counter EpmHCrS_ctIncEngPos
LOCAL_INLINE void EpmHCrS_IfCntIncEngPos(sint16 ctIncPos)
{
    if (ctIncPos != EPMHCRS_POS_UNDEF)
    {
        EpmHCrS_ctIncEngPos = (uint16)ctIncPos;
    }
    else
    {
        EpmHCrS_ctIncEngPos = MAXUINT16;
    }
}

#endif  // _EPMHCRS_INTERFACE_INL_H
