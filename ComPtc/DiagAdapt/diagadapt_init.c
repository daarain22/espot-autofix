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
* $Class_____:C$
* $Name______:diagadapt_init$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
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

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/* Definition of global variables used in ADAPTER */
/* State variable for ADAPTER */
DiagAdapt_State_t DiagAdapt_State_s;

/*
 * DataLink Virtual Table
 * Only ExecFunction_p is relevant for ADAPTER.
 */
DataLinkVirtualTable    DiagAdapt_InterfaceTable_s;

/*
 * Pointer to DataLinkVirtualTable
 * Extern declaration is available in diagcom_pub.h file
 */
/* pbt2kor : Change the name */
const DataLinkVirtualTable*  DiagAdapt_Medium_pcs;

/*
 * Request function pointer.
 * This pointer is updated in function DiagAdapt_ExecFunction().
 * This function will be executed after the transmission of the response.
 */
 void (*DiagAdapt_reqFunction_pf)(void);

/*
 * Global configuration structure pointer in ADAPTER.
 * This is initialised with configuration structure in function DiagAdapt_Init()
 */
DiagAdapt_Config_t* DiagAdapt_Config_pcs;

/*
 * Currently active medium.
 * This information is updated in DiagAdapt_StartProtocol() function.
 */
uint8   DiagAdapt_Medium_u8;

    /*
     * TRUE - For the current protocol configured Rx & Tx buffers are same.
     * FALSE - For the current protocol configured Rx & Tx buffers are different.
     * This variable is updated in  DiagAdapt_StartProtocol(), based on the protocol to be activated.
     * The initial value of this variable is TRUE.
     */
bool    RxTxBuffer_b;


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

 /**
 ***************************************************************************************************
 * DiagAdapt_Co_Proc_Ini -  Initialisation function for ADAPTER
 *  This function will be configured in Ini proc of OS.
 *
 * \param           void
 * \return
 * \retval          none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void DiagAdapt_Co_Proc_Ini(void)
{
    /* Call the ADAPTER Ini function with the configuration pointer */
    DiagAdapt_Init(&DiagAdapt_Config_cs);

}

/**
 ***************************************************************************************************
 * DiagAdapt_Init -  Initialisation function for ADAPTER
 *  This function will be called from the function DiagAdapt_Co_Proc_Ini.
 *
 * \param           config_pcs : Pointer to ADAPTER configuration structure
 * \return
 * \retval          none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DiagAdapt_Init(DiagAdapt_Config_t* config_pcs)
{
    /* Initialise global pointer with the configuration pointer passed */
    DiagAdapt_Config_pcs = config_pcs;

    /* Initialise RAM structure */
    DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_INI;
    DiagAdapt_State_s.pMsgContext = NULL_PTR;
    DiagAdapt_State_s.index_u8 = 0xFF;

    /* Scheduling is made inactive */
    DiagAdapt_State_s.ScheduleActive_b = FALSE;

    /* DCM uses same Rx & Tx buffer for the current protocol */
    RxTxBuffer_b = TRUE;

    /* Initiliase Exec function pointer with DiagAdapt_ExecFunction */
    DiagAdapt_InterfaceTable_s.ExecFunction_p = &DiagAdapt_ExecFunction;
    /* Initialise pointer to Data Link Virtual table */
    DiagAdapt_Medium_pcs = &DiagAdapt_InterfaceTable_s;

    /* Initialise Request function pointer to NULL */
    DiagAdapt_reqFunction_pf = NULL_PTR;

    DiagAdapt_Medium_u8 =(uint8)DIAGCOM_NOMEDIUM;

}
