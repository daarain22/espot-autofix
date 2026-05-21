/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanTp$
* $Class_____:C$
* $Name______:CanTp_Init$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "CanTp_Priv.h"

/**
 **************************************************************************************************
 * CanTp_Init - API provided to COM Manager to initialise CanTp Module
 *
 * \param           void
 *
 * \retval          void
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

FUNC( void, CANTP_CODE ) CanTp_Init( void )
{

    VAR( uint16_least, AUTOMATIC)                               Index_u;
    P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA )    ChanRamData_ps;

#if ( CANTP_CHANGEPARAMETERREQUEST == STD_ON )
    P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;
    P2CONST( CanTp_RxConnConf_t, AUTOMATIC, CANTP_APPL_CONST )  RxConnConf_pcs;
#endif

#if ( CANTP_OSTIMER_USE != FALSE )
       CanTp_PrevTick_u32 = 0;
#endif

    /* Initialise Free Running Timer of CanTp Module to zero, further update of this variable in CanTp_MainFunction */
    CanTp_FRT_u32 = 0;

    /* Initialise ChanRamData_ps to the first channel */
    ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps;

    /* Intialise all Channels which are configured in CanTp, one after the another */
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
	for ( Index_u = 0u; Index_u < (CANTP_CONNCHAN_NUM*2u) ; Index_u++ )
#else
	for ( Index_u = 0u; Index_u < CANTP_CONNCHAN_NUM ; Index_u++ )
#endif
    {
        ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->TxBuffer_a;
        ChanRamData_ps->TpState_e = CANTP_IDLE;
#if ( CANTP_TC != STD_OFF )
        ChanRamData_ps->TxRxIndctn_b = FALSE;
#endif
		ChanRamData_ps->NewRxPdu_b = FALSE;
        ChanRamData_ps++;
    }

#if ( CANTP_CHANGEPARAMETERREQUEST == STD_ON )
    /* Initialise the Connection to the first Rx Connection */
    ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + CANTP_TXCONN_NUM;

    /* For each of Rx Connection, get the STmin value from the Configuration & copy the same to RAM array */
    for ( Index_u = 0; Index_u < ( CANTP_CONN_NUM - CANTP_TXCONN_NUM ) ; Index_u++ )
    {
        RxConnConf_pcs = CanTp_ConfigParam_pcs->RxConnConf_pcs + ConnConf_pcs->AddtPrmIdx_u8;
        CanTp_STmin_au8[Index_u] = RxConnConf_pcs->STmin_u8;
        CanTp_BS_au8[Index_u] = RxConnConf_pcs->BSmax_u8;
        ConnConf_pcs++;
    }
#endif
    /* Set Main State variable of CanTp to CANTP_ON */
    CanTp_MainState = CANTP_ON;
}

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.8.0.0; 0     17.06.2014 NAL2KOR
*   CSCRM00677812
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     12.11.2013 PMJ3KOR
*   CSCRM00560860
* 
* AR40.7.0.0; 0     31.07.2013 NAL2KOR
*   CSCRM00545006_COMASSO_Changes
* 
* AR40.6.0.0; 0     15.03.2013 NAL2KOR
*   CSCRM00492737_TxBurstModeAR40
* 
* AR40.4.0.0; 0     04.07.2012 VEU2COB
*   Release AR40.4.0.0
* 
* AR40.4_2012-06; 1     03.07.2012 VEU2COB
*   BASD History Update
* 
* AR40.4_2012-06; 0     08.06.2012 VEU2COB
*   First Version with BASD Header for History
* 
* AR40.4_2012-05; 1     22.05.2012 VEU2COB
*   CSCRM00379015: Review Points implementation
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

