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
* $Class_____:H$
* $Name______:CanTp_Cbk$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _CANTP_CBK_H
#define _CANTP_CBK_H

#include "ComStack_Types.h"
#include "CanTp_Cfg.h"

/**
 * \defgroup CANTP_CBK_H    CanTp - AUTOSAR interfaces to CanIf (Lower Layer)
 * This interface exports CanTp call-backs which are invoked from CanIf to Component CanTp\n
 * To use this interface include the header <b>CanTp_Cbk.h</b>
 */
 
/*
 ***************************************************************************************************
 *    Function prototypes
 ***************************************************************************************************
 */

 /**
 * @ingroup CANTP_CBK_H
 *
 * [CANTP214] Call-back function provided to CanIf, it shall call this function after a successful reception of a Rx Pdu meant for CanTp\n
 *\n
 * @param[in]         CanTpRxPduId - Rx N-Pdu Id/ Rx FC N-Pdu Id on which the CAN message was received\n
 * @param[in]         CanTpRxPduPtr - Pointer to Pdu Info Structure which contains the length (DLC) of the received CAN message and a pointer to the received data\n
 */

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

extern FUNC( void, CANTP_CODE ) CanTp_RxIndication(
                                                    VAR( PduIdType, AUTOMATIC )                         CanTpRxPduId,
                                                    P2CONST( PduInfoType, AUTOMATIC, CANTP_APPL_DATA )  CanTpRxPduPtr
                                                  );

 /**
 * @ingroup CANTP_CBK_H
 *
 * [CANTP215] Call-back function provided to CanIf, it shall call this function after a successful transmission of a Tx Pdu which was requested to be transmitted by CanTp\n
 *\n
 * @param[in]         CanTpTxPduId - Confirmation Tx N-Pdu Id/ Confirmation Tx FC N-Pdu Id on which the CAN message was transmitted\n
 */
 
extern FUNC( void, CANTP_CODE ) CanTp_TxConfirmation( VAR( PduIdType, AUTOMATIC )                       CanTpTxPduId );

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"
#endif /* _CANTP_CBK_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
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
* AR40.6.0.0; 0     16.04.2013 NAL2KOR
*   CSCRM00514095_CSCRM00509573
* 
* AR40.5.0.0; 1     28.11.2012 AMN2KOR
*   CSCRM00440342: fixing typo in comments
* 
* AR40.5.0.0; 0     26.11.2012 AMN2KOR
*   CSCRM00440342: for review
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
* AR40.1.0.0; 1     28.09.2011 AMN2KOR
*   Updated file name for CamelCase naming convention
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

