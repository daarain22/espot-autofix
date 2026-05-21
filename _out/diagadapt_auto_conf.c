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
* $Namespace_:\Misc\DiagAdapt$
* $Class_____:CT$
* $Name______:diagadapt_template_conf$
* $Variant___:AR40.8.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/


/*
 ***************************************************************************************************
 *    Include files
 ***************************************************************************************************
 */

#include "common.h"
#include "diagadapt_inf.h"
#include "diagadapt_prot.h"

/* User included headers */
#include	"comptc.h"
#include	"comdia.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 * This lookup table is required to convert the session ID information from DCM-DSP domain to MEDC17
 * domain.
 * Each element of the array will have the session ID configured in DCM-DSP DSC service and these will be defined in
 * the same order in which they are defined in DCM-DSP DSC service.
 */
static const uint8 DiagAdapt_SessionArray_acu8[] = {0x01}; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */

/*
 * This lookup table is required to convert the security level information from DCM-DSP domain to MEDC17
 * domain.
 * Each element of the array will have the security level configured in DCM-DSP DSC service.The elements will be
 * defined in the same order in which they are defined in DCM-DSP SECA service.
 * CUBAS DCM module defines the default security level separately, which is not defined in DCM-DSP SECA service.
 * This value is 0x00, but the same is not configured in DCM-DSP SECA service.
 * In such cases the user has to include this default security level in this array.
 */
static const uint8 DiagAdapt_SecurityArray_acu8[] ={0x00}; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */

/*
 * The following is the configuration structure for Protocol Information.
 * For a given protocol, it is possible to configure the same buffer or different buffers for Rx & Tx purpose in DCM. 
 * This information is required in ADAPTER.MEDC17 services use the function DiagCom_GetMediumId() function to read the 
 * active medium information. But DCM doesnt provide any similar interface function. Hence it is necessary to provide 
 * this information in the configuration.
 */
static DiagAdapt_ProtocolBuffer_Config_t  DiagAdapt_ProtocolBufferConfig_cs[] ={{DCM_UDS_ON_CAN, DIAGCOM_CAN, FALSE} }; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */

/*
 * Configuration of ADAPTER service table.
 * The structure contains the following information.
 * MEDC17 service interpreter, MEDC17 service ini function(if supported, otherwise NULL) & SID.
 */
static DiagAdapt_SrvTable_t DiagAdapt_ServiceTable_Config_cs[] = {{NULL_PTR, NULL_PTR, 0x00} }; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */

/* 
 * Main configuration structure in ADAPTER.
 * This structure contains the pointers to other configuration structures and 
 */
DiagAdapt_Config_t DiagAdapt_Config_cs = {DiagAdapt_ServiceTable_Config_cs, DiagAdapt_SessionArray_acu8, DiagAdapt_SecurityArray_acu8,     DiagAdapt_ProtocolBufferConfig_cs, 1, 1, 1}; /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */


/* 
 * The following section contains the function definitions of ADAPTER services.
 * ADAPTER has to implement service interpreter and service ini functions for all the services that are supported
 * in ADAPTER.These functions should be configured in DcmDsd service table.
 */

/*
 * ADAPTER service ini:
 * In the following section ini functions of all the services are written.
 * The user has to implement this function and this should be configured in DslDsd service table.
 * This function is called by DCM
 * 1)At the beginning of the protocol
 * 2)While sending General Reject negative response code (0x78)
 * The service has to be implemented in the following way
 * 1)Call the corresponding service ini function
 *      If it is a TYPE_1 service , call the corresponding MEDC17 ini function
 *      If it is a TYPE_2 service, call the corresponding DCM-DSP ini function(this type is not supported in ADAPTER)
 * 2)Initialise the following global variables in ADAPTER.
 *      DiagAdapt_State_s.CurrentActiveService_e
 *      DiagAdapt_State_s.ScheduleActive_b
 * The following function is implemented as an example
 */


/*
 * ADAPTER service interpreter:
 * In the following section ADAPTER interpreter for all the services are written.
 * The user has to implement this function and this should be configured in DslDsd service table.
 * This function is called by DCM when the tester requests the corresponding service.
 * The service has to be implemented in the following way
 *  1)Store the "index of this service in DiagAdapt_ServiceTable_Config_cs" in the global variable
 *    DiagAdapt_State_s.index_u8
 *  2)Call the internal function DiagAdapt_ProcessService()
 */

