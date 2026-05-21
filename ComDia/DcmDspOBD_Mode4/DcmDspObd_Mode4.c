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
* $Namespace_:\Comp\Dcm$
* $Class_____:C$
* $Name______:DcmDspObd_Mode4$
* $Variant___:AR40.10.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspObd_Mode4_Inf.h"

#if (DCM_CFG_DSPOBDSUPPORT_ENABLED != DCM_CFG_OFF)
#if (DCM_CFG_DSP_OBDMODE4_ENABLED != DCM_CFG_OFF)
#include "DcmDspObd_Mode4_Priv.h"


#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DspObdMode04Type_ten,DCM_VAR) Dcm_stDspObdMode04State_en;   /* Variable to store the state of OBD service 0X04 */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 **************************************************************************************************
 * Dcm_DcmObdMode04_Ini : Initialisaton function for OBD Mode 0x04 service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DcmObdMode04_Ini(void)
{
	/* Call the API Dem_DcmCancelOperation if the state is not INIT/UNINIT */
    if((Dcm_stDspObdMode04State_en != DCM_DSP_MODE04_INIT) && (Dcm_stDspObdMode04State_en != DCM_DSP_MODE04_UNINIT))
    {
    	Dem_DcmCancelOperation();
    }
    /* Initialisation of OBD Service 0x04 state to INIT state  */
    Dcm_stDspObdMode04State_en = DCM_DSP_MODE04_INIT;
}


/**
 **************************************************************************************************
 * Dcm_DcmOBDMODE04 :
 * This OBD service is used to clear all emission related diagnostic information.
 * This function is called by DSD, when SID is 0x04,
 * this service is provided in DSP module and configured in DCM identifier table.
 * When the DSP receives such a request it executes DEM function Dem_ClearDTC with
 * parameter DTCGroup Emission related DTCs and all related information from the fault memory.
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmObdMode04 (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC)  dataNegRespCode_u8; /* Local variable to get Negative response code */
    VAR(Dcm_ReturnClearDTCType_tu8,AUTOMATIC) dataDemClrRetVal_u8;      /* for temporary storage of the DEM return values (enum) */
    VAR(Std_ReturnType,AUTOMATIC) stObdMode04Appl_u8;            /* check conditions for OBD Mode 04 */

    dataNegRespCode_u8   = 0x0u;                  /* Initialisation of local variables */
    dataDemClrRetVal_u8 = DEM_CLEAR_OK;
    stObdMode04Appl_u8 = E_NOT_OK;

    switch(Dcm_stDspObdMode04State_en)
    {
        case DCM_DSP_MODE04_INIT:
        {
            /* Check if the request Data Length is equal to 0 */
            if(pMsgContext->reqDataLen == DCM_OBDMODE04_REQ_LEN)
            {
                /* check whether the conditions like ignition is ON, engine is not running are satisfied
                this check is done by APPL function call DcmAppl_OBD_Mode04() */
                stObdMode04Appl_u8 = DcmAppl_OBD_Mode04();

                /* if the above conditions are satisfied then application function DcmAppl_OBD_Mode04() returns E_OK
                if the conditions are not satisfied then application function returns E_NOT_OK*/
                if(stObdMode04Appl_u8 == E_OK)
                {
                    /* Update the OBD MODE 04 state to call DEM */
                	Dcm_stDspObdMode04State_en = DCM_DSP_MODE04_CLEAR;
                }
                else
                {
                    /*Set Negative response code */
                    dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
                    break;
                }
            }
            else
            {
                /*Set Negative response code Request Length Invalid
                NRC 0x12 is suppressed in DCM module for OBD service since its functional addressing*/
                dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;

                /*report development error "INVALID LENGTH" to DET module if the DET module is enabled */
                DCM_DET_ERROR(DCM_OBDMODE04_ID, DCM_E_INVALID_LENGTH)
                break;
            }
        }
        /*MR12 RULE 16.3 VIOLATION: Controlling expression is not and does not end with a 'jump' statement. Execution will fall through. MISRA C:2012 Rule-16.3*/
        case DCM_DSP_MODE04_CLEAR:
        {
            /* Request DEM to clear all emission related diagnostic information
               Parameter to Dem_ClearDTC are DTCGROUP is group of emission related DTCS,
                                             DTCFORMATTYPE is the format of DTCS
                                             DTCORIGIN is DTCS in primary memory*/

            dataDemClrRetVal_u8 = Dem_ClearDTC( DEM_DTC_GROUP_ALL_DTCS, DEM_DTC_FORMAT_OBD,
                                                      DEM_DTC_ORIGIN_PRIMARY_MEMORY);

            switch(dataDemClrRetVal_u8)
            {
                /* if the clearing of emission related diagnostic information is successful */
                case (Dem_ReturnClearDTCType)DEM_CLEAR_OK:
                {
                    /* reset the state machine */
                	Dcm_stDspObdMode04State_en = DCM_DSP_MODE04_INIT;
                    break;
                }
                /* If DEM needs more time to clear the information */
                case (Dem_ReturnClearDTCType)DEM_CLEAR_PENDING:
                {
                    /* Remain in the same state */
                    break;
                }
                /* If the wrong DTC or the DTC origin is incorrect or some problems in DEM or error when writing to a memory location  */
                case (Dem_ReturnClearDTCType)DEM_CLEAR_WRONG_DTC:
                case (Dem_ReturnClearDTCType)DEM_CLEAR_WRONG_DTCORIGIN:
                case (Dem_ReturnClearDTCType)DEM_CLEAR_FAILED:
                case (Dem_ReturnClearDTCType)DEM_CLEAR_MEMORY_ERROR:
                default:
                {
                    /*Report DET error that Parameter passed to DEM interface are incorrect*/
                    DCM_DET_ERROR(DCM_OBDMODE04_ID, DCM_E_PARAM)

                    dataNegRespCode_u8  = DCM_E_CONDITIONSNOTCORRECT; /* Set NRC 0x22*/
                    break;
                }
            }
            break;
        }
        case DCM_DSP_MODE04_UNINIT:
        default:
        {

            /*report development error "DCM uninitialised" to DET module if the DET module is enabled */
            DCM_DET_ERROR(DCM_OBDMODE04_ID, DCM_E_UNINIT)

            /*in order to avoid the Dcm layer to call this service handler once again,
            send negative response 0x12 and due to functional addressing this negative response
            is suppressed hence no response is sent by ECU */

            /* Call function to set Negative response code */
            Dcm_SetNegResponse(pMsgContext, 0x12);

            /* Call function Processing_done to finish processing */
            Dcm_ProcessingDone (pMsgContext);

            break;
        }
    }

    /* If negative response code is set */
    if(dataNegRespCode_u8 != 0x0u)
    {
        /* reset the state machine */
    	Dcm_stDspObdMode04State_en = DCM_DSP_MODE04_INIT;

        /* Call function to set Negative response code */
        Dcm_SetNegResponse(pMsgContext, dataNegRespCode_u8);
    }


    if(Dcm_stDspObdMode04State_en == DCM_DSP_MODE04_INIT)
    {
        pMsgContext->resDataLen = 0x0u; /* Set response length to 0 */
        /* Call function Processing_done to finish processing */
        Dcm_ProcessingDone (pMsgContext);
    }
    return;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 3     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 2     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 1     19.04.2015 GET1COB
*   CSCRM00778907
* 
* AR40.10.0.0; 0     14.04.2015 BSY5KOR
*   CSCRM00722042
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     13.11.2013 GIN9COB
*   CSCRM00588368
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 3     18.06.2013 GET1COB
*   CSCRM00540870: [Dcm] Call Dem_DcmCancelOperation in CDI / Mode4 also in 
*   Non-RTE projects
* 
* AR40.6.0.0; 2     16.05.2013 CRA4KOR
*   CSCRM00525978
*   Revert back the Comasso changes in Dcm
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
