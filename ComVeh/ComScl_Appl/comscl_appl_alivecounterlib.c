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

#include "rba_Nds_CommonSettings.h"


boolean rba_ComScl_EvalAc_EA888_B(uint8 l_AliveCounter_u8,
                                uint8 *g_ComScl_BufferedRxAliveCounter)
{
    boolean retVal_b;

    retVal_b = TRUE;

    if( (l_AliveCounter_u8 == *g_ComScl_BufferedRxAliveCounter) )
    {
        retVal_b = FALSE;
    }

    *g_ComScl_BufferedRxAliveCounter = l_AliveCounter_u8;

    return(retVal_b);

}



uint8 rba_ComScl_GenAc_EA888_UB(uint8 *g_ComScl_BufferedTxAliveCounter)
{
    uint8 msgCtr_u8;

    msgCtr_u8 = *g_ComScl_BufferedTxAliveCounter;

    if(msgCtr_u8 < 15)
    {
        msgCtr_u8++;
    }
    else
    {
        msgCtr_u8 = 0;
    }

    *g_ComScl_BufferedTxAliveCounter = msgCtr_u8;

    return (msgCtr_u8);
}
