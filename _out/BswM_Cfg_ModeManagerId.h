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

#ifndef _BSWM_CFG_MODEMANAGERID_H
#define _BSWM_CFG_MODEMANAGERID_H

/******************************************************************************/

/* USER IDS */

/******************************************************************************/

/* BswMGenericRequest - IDs of GenericRequests */
#define BSWM_CFG_USERID_MRP_OSTASK10MS    1

/* BswMGenericRequest - IDs of BswMRbGenericReqUserRef */

#define BSWM_USERID_8BIT_EXCEED         (FALSE)

/******************************************************************************/

/* INDEXES */

/******************************************************************************/

/* Generic requests -- Indexes of the Generic requests referenced by BswM -- BswMModeRequesterId*/
#define BSWM_IDX_MRP_OSTASK10MS    		0

/* Generic requests -- Indexes of the Generic requests referenced by BswM -- BswMRbGenericReqUserRef */

/* configured RTE request ports and generic requesters */
#define BSWM_NO_OF_USERS                (1)

#endif /* BSWM_CFG_MODEMANAGERID_H */

