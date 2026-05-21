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
* $Name______:PduR_Gateway_TTIfTransmit_Buf$
* $Variant___:AR40.17.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Provides a single buffer for gatewaying to an IF layer which uses trigger transmit */

#include "IPduR.h"
#if defined(PDUR_IFGATEWAY_SUPPORT) && (PDUR_IFGATEWAY_SUPPORT != 0)
#include "PduR_Gw.h"
#include "PduR.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_TTIf_Buf_Transmit_Func - Provides a single buffer for gatewaying to an IF layer which uses trigger transmit
 *                  Forward the PDU to the configured lower layer
 *
 * \param           PduIdType gwayId - Gateway ID
 *                  PduR_TxPduInfoPtr info - pointer to tx buffer
 *
 *
 * \retval          Std_ReturnType - E_OK
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
/* The signature needs to be compatible with <Lo>_Transmit */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_GF_TTIf_Buf_Transmit_Func(VAR(PduIdType, AUTOMATIC) gwayId,
                                                                 PduR_TxPduInfoPtr info)
{
    P2CONST( PduR_GT_If, AUTOMATIC, PDUR_CONST )       gt;
    P2CONST( PduR_Buf_If_dynamic, AUTOMATIC, PDUR_CONST )       dyn;
    P2VAR( PduInfoType, AUTOMATIC, PDUR_APPL_DATA )  infoBuf;

    
    VAR(uint16, AUTOMATIC)  i;
    gt      = PDUR_GW_IF_BASE + gwayId;
    dyn     = (P2CONST( PduR_Buf_If_dynamic, AUTOMATIC, PDUR_CONST )) gt->buffer;
    infoBuf = dyn->gwBuf;

    /*This should be NoNest critical section*/
    SchM_Enter_PduR_LockIFGatewayTriggerTxNoNest(); /* enter critical area */
    /*check if sdulength is greater than conf length*/
    if(info->SduLength > dyn->confLen)
    {
        infoBuf->SduLength = dyn->confLen;
    }
    else
    {
        infoBuf->SduLength = info->SduLength;
    }

    /* Store the PDU in the buffer, overwrite the current contents if necessary. */
    

    for(i = 0 ; i < infoBuf->SduLength ; i++)
    {
        *((infoBuf->SduDataPtr)+i) = *((info->SduDataPtr)+i);
    }

    SchM_Exit_PduR_LockIFGatewayTriggerTxNoNest(); /* exit critical area */


    /* Forward the PDU to the configured lower layer. */
    /* Ignore the result of this function call. */
    (void)PduR_loTransmitTable[(gt->transmitID)].PduR_loTransmitFunc( gt->loId, infoBuf );

    /* This return code will always be discarded by one of our callers. */
    return E_OK;
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
#endif /* PDUR_IFGATEWAY_SUPPORT */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
* 
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00599668	[PduR AR40]  Correct file names in include statements.
*   CSCRM00591882	[PduR] Correct Id's in PduR has to be generated for SoAd
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
*   CSCRM00598180	[PduR 4.0] Multi-Core Support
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
* AR40.6.0.0; 0     05.12.2012 KNA1COB
*   CSCRM00437579 : [PDUR4.0] P9 I-PDU Gateway to IF's
* 
* AR40.4.0.0; 1     26.06.2012 KNA1COB
*   CSCRM00375217	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
*   CSCRM00418044	[ComStd]The signature of the API <msn>_TriggerTransmit() is 
*   changed in all 
*   
*   the modules.
*   CSCRM00418048	[ComStd]The signature of the API <msn>_TriggerTransmit() is 
*   changed in all 
*   
*   the modules.
*   CSCRM00418071	[PDUR] OAW templates causes Java Stack Overflow error in some 
*   scenarios
*   CSCRM00416194	[PduR]: Compiler error in PduR_IpduMTriggerTransmit.c (Defect:
*    
*   
*   CSCRM00414128)
*   CSCRM00404541	[PDUR4.0] P6 OAW Restructure
*   CSCRM00405678	[PDUR] P1 support interfaces for DCM and TP implementation 
*   specifics to 
*   
*   SAWJ1939Tp
*   CSCRM00404543	[PduR40] PDUR modifications to support Ethernet stack
*   CSCRM00423570	[PDUR] Dem.h header file include to be uniform across modules
*   CSCRM00423574	[PDUR] Update of DCM and Tp Related Interfaces to AR4.0.2
*   CSCRM00424827	[PDUR] GetVersion Info macro has to be moved into 
*   Pdur_GetVersion info file 	
*   
*   	       to avoid misra warning
*   
*   CSCRM00404028	[PduR40] PDUR modifications to support Ethernet stack
*   
*   CSCRM00410384	DNC_CUBAS_ComStack_COMMON	[ComStd] Package Delivery AR40.4.0.0
*   CSCRM00417080	DNC_CUBAS_ComStack_COMMON	[ComStd]EcuC-ParamDef change of path
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
* 
* AR40.3.0.0; 0     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* AR40.01.00.00; 1     30.09.2011 UDA1KOR
*   CamelCase Changes
* 
* $
*********************************************************************************************************
</BASDKey>*/
