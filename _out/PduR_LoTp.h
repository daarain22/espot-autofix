

/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

 
/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: PduR  / AR40.18.0.1                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.3.0.4                ECU Parameter Definition Version
 *
 
 </VersionHead>*/


#ifndef PDUR_LOTP_H
#define PDUR_LOTP_H

#include "PduR_Cfg.h"

#include "PduR.h"


#include "PduR_CanTp.h"
#include "CanTp.h"
#if (!defined(CANTP_AR_RELEASE_MAJOR_VERSION) || (CANTP_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANTP_AR_RELEASE_MINOR_VERSION) || (CANTP_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/* Service IDs */

#define PDUR_SID_CANTPTPRXBUF  (11)    /* PduR_CanTpCopyRxData */
#define PDUR_SID_CANTPTPRXIND  (12)    /* PduR_CanTpRxIndication */
#define PDUR_SID_CANTPTPSTARTOFRECEP  (13)    /* PduR_CanTpStartOfReception */
#define PDUR_SID_CANTPTPTXBUF  (14)    /* PduR_CanTpCopyTxData */
#define PDUR_SID_CANTPTPTXCONF (15)    /* PduR_CanTpTxConfirmation */




#endif /* PDUR_LOTP_H */

