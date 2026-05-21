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
* $Name______:PduR_Gateway_DDIfTxConf_FiFo$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#include "IPduR.h"
#if defined(PDUR_IFGATEWAY_SUPPORT) && (PDUR_IFGATEWAY_SUPPORT != 0)
#include "PduR_Gw.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_TTIf_FIFO_TxConfirmation
 *      The signature must be compatible with <Up>_TxConfirmation()
 *  Handle TxConfirmation from a lower interface layer which uses
 *  data direct transmission and which is configured with a DD-FIFO.
 *
 * \param           PduIdType gwayId
 *
 * \retval          None
 * \seealso         PDUR252, PDUR259, PDUR196, PDUR198, PDUR194, Bugzilla 13110
 * \usedresources
 **************************************************************************************************
 */

FUNC( void, PDUR_CODE ) PduR_GF_DDIf_FIFO_TxConfirmation_Func( VAR(PduIdType, AUTOMATIC) gwayId )
{
    P2CONST( PduR_GT_If, AUTOMATIC, PDUR_CONST ) gt = PDUR_GW_IF_BASE + gwayId;
    PduR_FifoType        fifo   = (PduR_FifoType)(gt->buffer);
    PduR_FifoDynIfPtr    dyn    = (PduR_FifoDynIfPtr)(fifo->dyn);
    VAR(PduInfoType, AUTOMATIC)          info;
    VAR(Std_ReturnType, AUTOMATIC)       txResult;

    /* Enter Critical Section*/
    SchM_Enter_PduR_LockIFGatewayTxConf();

    /* PDUR_CUBAS_begin 259 *//* PDUR_CUBAS 194 PDUR_CUBAS 196 PDUR_CUBAS 198 */
    if( 0 != dyn->txConfPending )  /* MEDC17 Core Adaptation */
    {
        uint8 BreakFlag = 0;    //When this flag is 1; break of the loop will be executed
        /* Loop until we have transmitted an entry from the FIFO, or until the FIFO is empty. */
        while( BreakFlag == 0 )
        {
            if( 0 == dyn->used )
            {
                /* The FIFO is empty */
                dyn->txConfPending = 0;
                BreakFlag = 1;
            }
            else
            {
                /* The FIFO is non-empty, so we must transmit the next pending PDU. */
                info.SduDataPtr = dyn->readPtr;
                info.SduLength = dyn->actLen;

                /* We really ought to unlock the resource protecting the FIFO before we call <Lo>If_Transmit(),
                 * however if we do so there is a risk that our call to <Lo>If_Transmit() will be pre-empted
                 * by a call to PduR_GF_DDIf_FIFO_Transmit_Func() for the same PDU ID. If this occurs, and if the
                 * FIFO is full, the FIFO will be flushed from under our feet and <Lo>If_Transmit() will be
                 * called re-entrantly for the same PDU ID by PduR_GF_DDIf_FIFO_Transmit_Func().
                 *
                 * We cannot allow either of these things to happen, so we keep the resource locked for the
                 * duration of the call to <Lo>If_Transmit().
                 *
                 * A solution which avoids the need to lock the resource in this manner is available, but
                 * Autosar are shy of modifying the spec accordingly without further discussion. See
                 * Bugzilla 13110 for a complete discussion. */

                txResult = PduR_loTransmitTable[gt->transmitID].PduR_loTransmitFunc( gt->loId, &info );

                /* Remove the transmitted PDU from the FIFO. */
                PDUR_FIFO_INC_AND_WRAP( fifo, dyn->readPtr );
                dyn->used--;

                /* Stop looping if we have successfully transmitted a PDU. */
                
                if( E_OK == txResult )
                {
                    BreakFlag = 1;
                }
            }
        }    /* end of while loop */

    } /* End of if block */

    SchM_Exit_PduR_LockIFGatewayTxConf();
    /* Exit Critical Section*/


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
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389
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
* AR40.6.0.0; 1     21.12.2012 KNA1COB
*   CSCRM00469902 : [PDUR] Code Coverage and RTMG improvement for PDUR.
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
* $
*********************************************************************************************************
</BASDKey>*/
