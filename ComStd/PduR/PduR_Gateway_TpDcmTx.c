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
* $Name______:PduR_Gateway_TpDcmTx$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Support for PduR_Dcmxxx()  */


#include "PduR_Cfg.h"
/* FC_FileVariationPoint_START */

/*
 * khs4kor: COMASSO Release: As multicast gateway involving any UpTp module is not supported as of now(due to patenting issue), this API will never be called.
 * So this entire file is not required for COMASSO release. Whenever, this API is supported, that time we can remove the COMASSO tags.
 */

/* Only enabled if Multicast from Tp support is enabled */
/* This macro has to be generated in PduR_Cfg.h if TP Multicast is required */
#if defined(PDUR_MULTICAST_FROM_TP_SUPPORT) && (PDUR_MULTICAST_FROM_TP_SUPPORT != 0)

#if defined(PDUR_DCM_SUPPORT) && (PDUR_DCM_SUPPORT != 0)
#if defined(PDUR_TPGATEWAY_SUPPORT) && (PDUR_TPGATEWAY_SUPPORT != 0)

#include "IPduR.h"
#include "PduR_Dcm.h"
#include "PduR_Gw.h"
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_Dcm_Transmit
 *      Handle "transmission" to DCM (TP) as part of a combined gateway and reception operation
 *
 * \param           PduIdType dcmId      :ID of I-PDU to be transmitted.
 *                  PduR_TxPduInfoPtr src:Pointer to pointer to PduInfoStructure containing SDU data pointer and
 *                                        SDU length of a transmit buffer.
 *
 * \retval          E_OK, E_NOT_OK
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_GF_Dcm_Transmit_Func( VAR(PduIdType, AUTOMATIC) dcmId,
                                                             PduR_TxPduInfoPtr src)
{
    PduR_UpRxPduInfoPtr   dcmBuf;
/*  Start: MEDC17 Core Adaptation, added following declaration  */
    VAR(uint16_least, AUTOMATIC)  i;
/* END: MEDC17 Core Adaptation, added following declaration  */

    Std_ReturnType rtn;

    /* Request a buffer for reception */
    BufReq_ReturnType req = BUFREQ_E_NOT_OK; /* Dcm_ProvideRxBuffer(dcmId, src->SduLength, &dcmBuf); */
    if (BUFREQ_OK == req)
    {
        /* Buffer request succeeded: perform the data copy */

        /* START: MEDC17 Core Adaptation as memcpy( ) is present in string.h file which we are not including  */

        for(i = 0 ; i < src->SduLength ; i++)
        {
            dcmBuf->SduDataPtr[i] = src->SduDataPtr[i];
        }

        /* END: MEDC17 Core Adaptation as memcpy( ) is present in string.h file which we are not including  */

        /* Inform the higher layer that reception has completed */
        Dcm_TpRxIndication(dcmId, NTFRSLT_OK);

        rtn = E_OK;
    }
    else
    {
        /* Buffer request failed */
        rtn = E_NOT_OK;
    }

    return rtn;
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
#endif /* PDUR_TPGATEWAY_SUPPORT */
#endif /* PDUR_DCM_SUPPORT */

#endif /* PDUR_MULTICAST_FROM_TP_SUPPORT */
/* FC_FileVariationPoint_END */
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
* AR40.17.2.0; 0     16.06.2015 BSH4KOR
*   CSCRM00874884;CSCRM00880573;CSCRM00830296;CSCRM00850495;CSCRM00878616
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
* 
* AR40.14.0.0; 0     02.07.2014 KHS4KOR
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
*   CSCRM00671005	[PduR Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00677277	[ComStd PDUR40] PduR component shall be updated due to the 
*   change of the SoAd API name according to AUTOSAR 4.1.1
*   CSCRM00679947	[ComStd][PduR] Code generation should not generate unnecessary
*    defines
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
* AR40.9.0.0; 0     28.08.2013 KHS4KOR
*   CSCRM00555602	[ComStd][PduRouter] Provide DLT interface: PduR_DltTransmit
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
* AR40.5.0.0; 0     25.09.2012 MUS5KOR
*   CSCRM00440940 : [Pdur] Pdur Sources Merging, OAW templates update and RTMG 
*   extensions
*   CSCRM00404539 : [PDUR4.0] P5 Mischellaneous_Code_Changes_01
* 
* $
*********************************************************************************************************
</BASDKey>*/
