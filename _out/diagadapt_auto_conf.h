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
* $Class_____:HT$
* $Name______:diagadapt_template_conf$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


#ifndef _DIAGADAPT_AUTO_CONF_H
#define _DIAGADAPT_AUTO_CONF_H

/**
 ***************************************************************************************************
 * \moduledescription
 *      Configuration header for diagadapt module : Diagnostic Adapter
 *
 * \scope              [API]
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* User included headers */
#include	"comptc.h"
#include	"comdia.h"


/*
 **************************************************************************************************
 *    Defines
 **************************************************************************************************
 */

/*
 * The following defines are relevant if
 * 1)Same buffer is configured per protocol, in DCM &
 * 2)DCM uses different reqData & resData pointers internally.
 * If the above conditions are not TRUE then these defines should be zero.
 * These should be configured in such a way that
 * 1)One define is zero and other is positive
 * 2)(reqData + DIAGADAPT_REQBUFFER_OFFSET) & (resData + DIAGADAPT_RESBUFFER_OFFSET) should be equal.
 * Note : DIAGADAPT_TXBUFFER_OFFSET is present for future purpose.
 * Currently it is not implemented as no known DCM has this offset.
 */
#define DIAGADAPT_RXBUFFER_OFFSET   2 /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */
#define DIAGADAPT_TXBUFFER_OFFSET   0 /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */

/* ECU physical address */
#define DIAGADAPT_ECU_PHYSICAL_ADDRESS  0x11 /* DUMMY VALUE, PLEASE GENERATE FILE AGAIN WITH SERVICE TABLE CONFIGURED */

/*
 * Note: The following parameter is valid only for requests where Rx & Tx buffer is same in DCM.
 * If MEDC17 service is to be called, then ADAPTER has to map the pointers reqData & resData present in
 * Dcm_MsgContextType to dBuf_pu8 present in DiagCom_Msg_t.
 * Since most of the services have response length greater than request length, ADAPTER copies the contents from
 * reqData to resData and assigns dBuf_pu8 with  resData and calls the service.
 * But for Flash Programming and Data writing (Ex: Write Data By Identifier)services, request length is more than
 * response length.Hence it is optimal to copy  resData to reqData in this case.
 * The following parameter is used to decide upon this length.
 * If the request length is smaller than  DIAGADAPT_OPTIMAL_REQUEST_LENGTH then  copy is done from  reqData to  resData
 * and otherwise if the length is greater.
 */
#define DIAGADAPT_OPTIMAL_REQUEST_LENGTH   150u

/*
 ***************************************************************************************************
 * Extern variable declarations
 ***************************************************************************************************
 */
/* Extern declaration of ADAPTER service interpreter and ADAPTER service ini functions */



/**************************************************************************************************/
/* DEFINITION OF DIAGNOSTIC MODES:                                                     */
/*
 * Use macro DGM(name_of_diagnostic_mode_x) to get bitposition of diagnostic mode.
 * name_of_diagnostic_mode_x:User should configure the name of the mode in capital letters only under the Session name parameter.
 * maximum 32 diagnostic modes are allowed.
*/


#define DIAGCOM_DIAMODES    





#endif    /* _DIAGADAPT_AUTO_CONF_H */

