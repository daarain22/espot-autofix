/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
</BASDKey>*/

#ifndef COMSTACK_CFG_H
#define COMSTACK_CFG_H

/*
 **********************************************************************************************************************
 * Based on AUTOSAR_SWS_CommunicationStackTypes.pdf; Document Version 3.1.0; AR4.0; Rev 2
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Types and Defines
 **********************************************************************************************************************
 */

/* No special module ID is defined for ComStack_Cfg header. COMTYPE_CFG is chosen. */
#define COMTYPE_CFG_VENDOR_ID 6
#define COMTYPE_MODULE_ID 196
#define COMTYPE_CFG_SW_MAJOR_VERSION 4
#define COMTYPE_CFG_SW_MINOR_VERSION 0
#define COMTYPE_CFG_SW_PATCH_VERSION 0
#define COMTYPE_CFG_AR_RELEASE_MAJOR_VERSION 4
#define COMTYPE_CFG_AR_RELEASE_MINOR_VERSION 0
#define COMTYPE_CFG_AR_RELEASE_REVISION_VERSION 2


/* Chapter 8.1.1: Type of PDU ID. Allowed ranges: uint8/uint16 */
typedef uint16   PduIdType;

/* Chapter 8.1.2: Type of PDU Length. Allowed ranges: uint8/uint16/uint32 */
typedef uint16  PduLengthType;

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * ARXY.4.0.0; 0     30.06.2014 AFL8FE
 *   support of ar4.1.1
 * 
 * ARXY.3.0.0; 0     17.12.2013 AFL8FE
 *   CSCRM00603474	template for ComStackTypes.h to be applicable in CUBEC config
 *    environments as well as AR3.2 context
 *   CSCRM00609313	file header update
 *   
 * 
 * ARXY.2.0.0; 0     09.07.2013 VKA2FE
 *   Common ComStack Types.
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:ComStack_Cfg_h$
 **********************************************************************************************************************
</BASDKey>*/

/* COMSTACK_CFG_H */
#endif

