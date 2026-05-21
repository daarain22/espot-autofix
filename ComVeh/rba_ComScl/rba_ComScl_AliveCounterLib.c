/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_ComScl$
 * $Class_____:C$
 * $Name______:rba_ComScl_AliveCounterLib$
 * $Variant___:AR40.16.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/
#include "Std_Types.h"
#include "rba_ComScl_AliveCounterLib.h"

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

boolean rba_ComScl_EvalAc_Std_B(uint8 l_AliveCounter_UB, uint8 *g_ComScl_BufferedRxAliveCounter_UB)
{
    boolean retVal_b;

    retVal_b = TRUE;

    if( (l_AliveCounter_UB == *g_ComScl_BufferedRxAliveCounter_UB) )
    {
        retVal_b = FALSE;
    }

    *g_ComScl_BufferedRxAliveCounter_UB = l_AliveCounter_UB;

    return(retVal_b);
}

uint8 rba_ComScl_GenAc_Std_UB(uint8 *g_ComScl_BufferedTxAliveCounter_UB)
{
    uint8 msgCtr_u8;

    msgCtr_u8 = *g_ComScl_BufferedTxAliveCounter_UB;

    if(msgCtr_u8 < 15)
    {
        msgCtr_u8++;
    }
    else
    {
        msgCtr_u8 = 0;
    }

    *g_ComScl_BufferedTxAliveCounter_UB = msgCtr_u8;

    return (msgCtr_u8);
}

uint8 FrPdu52_AC(uint8 *g_ComScl_BufferedTxAliveCounter_UB)
{
    uint8 msgCtr_u8;

    msgCtr_u8 = *g_ComScl_BufferedTxAliveCounter_UB;

    if(msgCtr_u8 < 15)
    {
        msgCtr_u8++;
    }
    else
    {
        msgCtr_u8 = 0;
    }

    *g_ComScl_BufferedTxAliveCounter_UB = msgCtr_u8;

    return (msgCtr_u8);
}
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 *
 * AR40.16.0.0; 0     13.01.2015 BSH4KOR
 *   CSCRM00755955	[ComStd][rba_Nds]AEEE-Pro 2014.2.0 tool compatibility changes
 *    required in ComStd modules
 *   CSCRM00766259	[ComStd]Integrate rba_Nds and rba_ComScl components into
 *   PAC:ComStd AR40.16.0.0
 *   CSCRM00769996	[ComVeh] - Make BSW able to be processed with EcuWorX2014.2.1
 *
 * AR40.3.0.0; 0     03.12.2014 BSH4KOR
 *   CSCRM00753081	[ComStd]Integration activities for AR40.15.10.0
 *
 * AR40.3.0; 0     25.11.2014 BSH4KOR
 *   CSCRM00753081	[ComStd]Integration activities for AR40.15.10.0
 *
 * AR40.2.0.1; 0     22.08.2014 BSH4KOR
 *   CSCRM00711123	[rba_NDS][rba_ComScl]Transfer components from GIT to BASD
 *
 * AR40.1.0.0; 1     03.06.2014 BSH4KOR
 *   CSCRM00677464 	[rba_NDS][rba_ComScl]Transfer components from GIT to BASD
 *
 * AR40.1.0.0; 0     30.04.2014 BSH4KOR
 *   CSCRM00661364	Transfer the components rba_NDS and rba_ComScl from the GIT
 *   intoo BASD cm.
 *   CSCRM00662149	[ComStd]Integration tasks for April baseline
 *
 * $
 **********************************************************************************************************************
</BASDKey>*/
