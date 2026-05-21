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
* $Namespace_:\Comp\PduR$
* $Class_____:C$
* $Name______:PduR_Init$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#include "IPduR.h"
#include "Dem.h"           /* For Dem_ReportErrorStatus */
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "PduR_BufferPool.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_dInit - PDU Router initialization
 *
 * \param           const PduR_PBConfigType * ConfigPtr
 *                  Pointer to post build configuration
 *
 * \retval          None
 * \seealso
 * \usedresources   PDUR108 (PDUR_CUBAS 108)
 **************************************************************************************************
 */

FUNC( void, PDUR_CODE ) PduR_dInit( P2CONST( PduR_PBConfigType, AUTOMATIC, PDUR_APPL_CONST ) ConfigPtr )
{
    /* PDUR108:In case this function is called in any state other than PDUR_UNINIT, the
       request shall be ignored and the error PDUR_E_INVALID_REQUEST shall be
       reported to DET if development error detection is enabled.*/
    if (PduR_State != PDUR_UNINIT)
    {
        PDUR_REPORT_ERROR(PDUR_SID_INIT,PDUR_E_INVALID_REQUEST);
    }
    else if( !ConfigPtr )
    {
        /* PDUR222: ConfigPtr of initialization function PduR_Init() shall not be NULL.
           Otherwise PDUR_E_CONFIG_PTR_INVALID shall be reported to DET.*/
        PDUR_REPORT_ERROR(PDUR_SID_INIT,PDUR_E_CONFIG_PTR_INVALID);
    }
    else
    {

        #if (PDUR_DISABLE_CONFIGTYPE_MAGIC == 0)
        if (ConfigPtr->magic != PDUR_CONFIGTYPE_MAGIC)
        #else
        if (ConfigPtr->configId == 0) /* ConfigID cannot be 0 */
        #endif
        {
            PDUR_REPORT_ERROR(PDUR_SID_INIT,PDUR_E_CONFIG_PTR_INVALID);
        }
        /* PDU Router initialization */
        PduR_iInit( ConfigPtr );
    }
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_iInit - PDU Router initialization
 *
 * Note of deviation from the spec:
 * PDUR108 states that PduR_Init() should initialize the PDU Router state according to PDUR260,
 * PDUR254 and PDUR257. However, since it is impossible to call PduR_Init() more than once, the
 * behaviour in the spec is functionally equivalent to performing the relevant initialisation in
 * static initialisers in the generated code. Furthermore, the latter saves on memory. So that is
 * what we will do.
 *
 * \param           const PduR_PBConfigType * ConfigPtr
 *                  Pointer to post build configuration
 *
 * \retval          None
 * \seealso
 * \usedresources   PDUR108, PDUR106 , PDUR203 (PDUR_CUBAS 108, PDUR_CUBAS 106, PDUR_CUBAS 203)
 **************************************************************************************************
 */


FUNC( void, PDUR_CODE ) PduR_iInit( P2CONST( PduR_PBConfigType, AUTOMATIC, PDUR_APPL_CONST ) ConfigPtr)
{
    if (PduR_State == PDUR_UNINIT)
    {
        /**************  DEM report Good Condition  **************************/

        /*PDUR_E_PDU_INSTANCE_LOST: A PASSED condition shall be called during initialization */
            #if defined(PDUR_DEM_PDU_INSTANCE_LOST) && (PDUR_DEM_PDU_INSTANCE_LOST != 0)
              Dem_ReportErrorStatus( PDUR_E_PDU_INSTANCE_LOST, DEM_EVENT_STATUS_PASSED );
            #endif /* PDUR_DEM_PDU_INSTANCE_LOST */

        /*****************************************************************/

        if( !ConfigPtr ) /* Check for NULL pointer */
        {

            /* MISRA RULE 86 VIOLATION: return value is not used */
            #if defined(PDUR_DEM_INIT_FAILED) && (PDUR_DEM_INIT_FAILED != 0)
             Dem_ReportErrorStatus( PDUR_E_INIT_FAILED, DEM_EVENT_STATUS_FAILED );
            #endif /* PDUR_DEM_INIT_FAILED */
        }
        else
        {
            PduR_State = PDUR_REDUCED;

            /**************  DEM report Good Condition  **************************/
            #if defined(PDUR_DEM_INIT_FAILED) && (PDUR_DEM_INIT_FAILED != 0)
              Dem_ReportErrorStatus( PDUR_E_INIT_FAILED, DEM_EVENT_STATUS_PASSED );
            #endif /* PDUR_DEM_INIT_FAILED */

            /*****************************************************************/

            /* RCMS00328030: PDUR: Optimise Magic number.*/
            #if (PDUR_DISABLE_CONFIGTYPE_MAGIC == 0)
            if ( ConfigPtr->magic == PDUR_CONFIGTYPE_MAGIC )
            #endif
            {
                /* initialize the PDU Router module */
                PduR_Base = ConfigPtr;

                /* disable multicast initialisation if no multicast support */
                #if (PDUR_DISABLE_MULTICAST_SUPPORT == 0)
                if (PDUR_LOTP_TX_STATE_BASE)
                {
                    PduIdType i;
                    for(i=0; i<PDUR_NR_VALID_IDS(loTpTxToUpMc); i++)
                    {
                        PduR_iInit_multicast(PDUR_LOTP_TX_STATE_BASE+i);
                    }
                }
                #endif

                /*If Buffer pools are configured, then initialize all the buffers inside the pools*/
                #if defined(PDUR_BUFFERPOOL_SUPPORT)
                    PduR_BufferPoolInit(&PduR_BufferPool_Config);
                #endif
                /* After having finished the module initialization without errors, the PDU
                   Router state shall change to PDUR_ONLINE state, in case of errors the PDU
                   Router shall change to PDUR_REDUCED state and the error PDUR_E_INIT_FAILED shall be reported to DEM.
                */
                PduR_State = PDUR_ONLINE;

            }

        }
    }
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_iInit_multicast - Initialize a multicast state variable to default value
 *
 * \param           PduR_MS_LoTpTxToUp state.
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( void, PDUR_CODE ) PduR_iInit_multicast(P2VAR( PduR_MS_LoTpTxToUp, AUTOMATIC, PDUR_VAR_NOINIT) state)
{
    state->pduPtr     = NULL_PTR;
    state->allocError = BUFREQ_OK;
    state->txFailure  = NTFRSLT_OK;
    state->txConf     = 0;
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   CSCRM00759929	[CUBAS_Nm]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00756289	[PduR] Modify current design in PduR to support buffer pool 
*   and queueing
*   CSCRM00765399	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00754926	[PduR] Support for Buffer Pools in PduR
*   CSCRM00768952	[PduR 4.0] Fix for the defect CSCRM00756928 (Err4473)
*   CSCRM00759918	[CUBAS_PduR]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00586606	[PduR]Provide function-reference of BSW-diagnostics to support
*    DSM MULTICORE concept (call-context)
*   CSCRM00582070	[PduR AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
*   CSCRM00582026	[PduR] oAW TypeSystem BugFix
*   CSCRM00582246	[PduR] Make shortnames in PduRRoutingPath unique
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.5.0.0; 0     25.09.2012 MUS5KOR
*   CSCRM00440940 : [Pdur] Pdur Sources Merging, OAW templates update and RTMG 
*   extensions
* 
* $
*********************************************************************************************************
</BASDKey>*/
