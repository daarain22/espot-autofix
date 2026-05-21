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
* $Name______:DcmDspUds_Uds_Did_F186$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Uds_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)


/**
 **************************************************************************************************
 * Dcm_DidServices_F186_ReadData : API to read the Session ID (DID 0xF186)
 * \param          adrData_pu8: pointer to array to be filled
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_CODE) Dcm_DidServices_F186_ReadData(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) adrData_pu8)
{
    VAR(Std_ReturnType,AUTOMATIC)  dataRetVal_u8;
    VAR(Dcm_SesCtrlType,AUTOMATIC) dataSessId_u8;

    /* get current active session Id */
    dataRetVal_u8 = Dcm_GetSesCtrlType(&dataSessId_u8);

    /* and copy it to the response buffer if no error was returned */
    if(dataRetVal_u8 == E_OK)
    {
    	adrData_pu8[0] = (uint8)dataSessId_u8;
    }

    return dataRetVal_u8;
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif


/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 2     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.6.0.0; 1     20.02.2013 MER3KOR
*   CSCRM00433782
* 
* AR40.6.0.0; 0     20.02.2013 MER3KOR
*   AR40.6.0.0
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.1.0.0; 2     29.09.2011 GET1COB
*   Camel case for file names
* 
* AR40.1.0.0; 1     27.09.2011 OPI2KOR
*   Integration of AR40.1.0.0 changes from AR40.1.0.0_INT variant
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
