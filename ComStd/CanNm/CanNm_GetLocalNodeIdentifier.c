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
* $Namespace_:\Comp\CanNm$
* $Class_____:C$
* $Name______:CanNm_GetLocalNodeIdentifier$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm_Priv.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * \Function: CanNm_GetLocalNodeIdentifier
 *
 * This function is used to get the node identifier configured for the local node.
 *
 * \param               nmChannelHandle   - Identification of the NM-channel.
 * \param               nmNodeIdPtr     - Pointer where node identifier of the local node shall be copied to
 *
 * \return              Nm_ReturnType
 * \retval              NM_E_OK         - No error
 * \retval              NM_E_NOT_OK     - Getting of local node identifier has failed.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(Nm_ReturnType, CANNM_CODE) CanNm_GetLocalNodeIdentifier(
                                                              CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                              CONSTP2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) nmNodeIdPtr
                                                               )
{

    /* pointer to configuration data */
    P2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST)    ConfigPtr_pcs;

    /* Return Value of the API */
    VAR(uint8_least, AUTOMATIC)  RetVal_ui;

    VAR(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle;
    /**** End of declarations ****/

    /* Receive the Internal CanNmChannel structure index from the received ComM NetworkHandle*/
    CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

    /********************************* Start: DET *************************************/

    /* Report DET if CANNM is Uninitialised */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_RamData_s[CanNm_NetworkHandle].State_u8 == NM_STATE_UNINIT),
                                nmChannelHandle, CANNM_SID_GETNODEIDENTIFIER, CANNM_E_NO_INIT)

    /* Report DET if Network Handle is Invalid */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_NetworkHandle >= CANNM_NUMBER_OF_CHANNELS),
                                nmChannelHandle, CANNM_SID_GETNODEIDENTIFIER, CANNM_E_INVALID_CHANNEL)

    /* Report DET if received Pointer is a Null Pointer*/
    CANNM_DET_REPORT_ERROR_NOK((nmNodeIdPtr == NULL_PTR),
                                nmChannelHandle, CANNM_SID_GETNODEIDENTIFIER, CANNM_E_NULL_POINTER)

   /*********************************  End: DET  *************************************/

   /* Initialise the pointer to configuration data structure of channel NetworkHandle */
   ConfigPtr_pcs = &CanNm_ConfigData_cs[CanNm_NetworkHandle];

   if(CANNM_PDU_OFF != ConfigPtr_pcs->NodeIdPos_u8)
   {
       /* Copy the local Node Id */
       *nmNodeIdPtr = ConfigPtr_pcs->NodeId_u8;

       /* Return successful operation */
       RetVal_ui = NM_E_OK;
   }
   else
   {
        /* API rejected as source node id is not configured */
       RetVal_ui = NM_E_NOT_OK;
   }

   return((Nm_ReturnType)RetVal_ui);
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00855712;CSCRM00874858;CSCRM00857403
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582038	[CanNm AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     27.05.2013 KHS4KOR
*   CSCRM00514113 [CANNM 40]:Implement Repeat Message Request feature
* 
* $
*********************************************************************************************************
</BASDKey>*/
