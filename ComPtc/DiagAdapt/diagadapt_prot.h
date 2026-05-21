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
* $Class_____:H$
* $Name______:diagadapt_prot$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DIAGADAPT_PROT_H
#define _DIAGADAPT_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *      Protected header for diagadapt module : Diagnostic Adapter
 *
 * \scope              [API]
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 **************************************************************************************************
 *    Defines
 **************************************************************************************************
 */

#define DIAGADAPT_SUBFUNCTION_POSITION  0u

/*
 ***************************************************************************************************
 * Type definitions & Enums
 ***************************************************************************************************
 */

#ifndef DCM_FORCE_RESPPEND_ENABLED
#define DCM_FORCE_RESPPEND_ENABLED DCM_CFG_ON
#endif

/* Services supported in ADAPTER: MEDC17 services can be called through ADAPTER */
typedef enum
{
    DIAGADAPT_MEDC17_SRV,
    DIAGADAPT_DCMDSP_SRV,
    DIAGADAPT_INI,
    DIAGADAPT_CONFIRMATION
}
DiagAdapt_ServiceCategory_t;

/********************** RAM STRUCTURE DEFINITIONS START **************************************/
typedef struct
{

    /*
     * This is a pointer to Dcm_MsgContextType. This is used to store the pMsgContext passed from DCM ,
     * while calling DCM-DSP service.
     * This is relevant when ADAPTER is providing scheduling.
     * This is set  in function DiagAdapt_ProcessService(), if the service to be called is DCM-DSP service.
     * This is set only of scheduling is required for the current DCM-DSP service.
     * This is reset to NULL in function DiagAdapt_Confirmation().
     */
    Dcm_MsgContextType *pMsgContext;
    /*
     * This variable contains the index of the current service in ADAPTER service table ie DiagAdapt_SrvTable_t.
     * This variable will be updated in the service interpreter of the ADAPTER,which will be written by user.
     */
    uint8   index_u8;

    /* Currently active service in ADAPTER.
     * DIAGADAPT_MEDC17_SRV: Current service is MEDC17 service.
     * DIAGADAPT_DCMDSP_SRV: Current service is DCM-DSP service.
     * The variable is set to one of the above values in function  DiagAdapt_ProcessService() depending on the service
     * to be called. The user can check which service was called , using this variable.
     * DIAGADAPT_INI : This is the initial value of the variable.
     * The variable is reset to DIAGADAPT_INI in function  DiagAdapt_Confirmation(), after the confirmation of the
     * response transmission.
     */
    DiagAdapt_ServiceCategory_t   CurrentActiveService_e;

    /*
     * This is relevant for scheduling of the adapter services.
     * TRUE - Scheduling of the service is active and in the proc ie.  DiagAdapt_Co_Proc(),the active service has to be
     * scheduled.
     * FALSE - Scheduling of  the service is not active and there is no need of calling the service in Proc.
     * This variable will be set based on the return value of the first call of the service in
     * DiagAdapt_ProcessService() and reset once the service finishes the processing.
     * The initial value of this will be FALSE.
     */
    bool    ScheduleActive_b;
}DiagAdapt_State_t;

/********************** RAM STRUCTURE DEFINITIONS END **************************************/


/*
 ***************************************************************************************************
 * Extern variable declarations
 ***************************************************************************************************
 */

extern DiagAdapt_State_t DiagAdapt_State_s;

extern DataLinkVirtualTable    DiagAdapt_InterfaceTable_s;

extern void (*DiagAdapt_reqFunction_pf)(void);

extern  DiagAdapt_Config_t* DiagAdapt_Config_pcs;

extern bool    RxTxBuffer_b;

/*
 ***************************************************************************************************
 * Extern function declarations
 ***************************************************************************************************
 */
extern void DiagAdapt_ExecFunction( void (*fct)(void) );

extern void DiagAdapt_Init(DiagAdapt_Config_t *config_pcs);

extern void DiagAdapt_ProcessService(Dcm_MsgContextType* pMsgContext);

#endif /* _DIAGADAPT_PROT_H */
