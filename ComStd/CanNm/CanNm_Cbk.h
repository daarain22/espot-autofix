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
* $Class_____:H$
* $Name______:CanNm_Cbk$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
\defgroup CANNM_CBK_H    CANNM - AUTOSAR interfaces Lower Layer
*/

#ifndef CANNM_CBK_H
#define CANNM_CBK_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/* APIs called by Can Interface */

/**
 * @ingroup CANNM_CBK_H
 *
 *  This is the AUTOSAR interface to get the indication of a received NM message by CAN
 *   This function is called by the CanIf after a CAN NM I-PDU has been received.\n
 *
 *  @param  In:     RxPduId - ID of the received I-PDU \n
 *  @param  In:     PduInfoPtr - Contains the length (SduLength) of the received I-PDU and a pointer to a buffer (SduDataPtr) containing the I-PDU \n
 *
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_RxIndication(
                                                    VAR(PduIdType, AUTOMATIC) RxPduId,
                                                    P2CONST(PduInfoType, AUTOMATIC, CANNM_APPL_DATA) PduInfoPtr
                                                );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_CBK_H
 *
 * This is the AUTOSAR interface to notify confirmation of a tranmsitted NM message over CAN.
 * This function is called by the CanIf after a CAN NM I-PDU has been transmitted\n
 *
 *  @param  In:     TxPduId - ID of the I-PDU that has been transmitted \n
 *
 * @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_TxConfirmation(VAR(PduIdType, AUTOMATIC) TxPduId);
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"


#endif /* CANNM_CBK_H */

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
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00677301	[CanNm Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513158 [CanNm40] Fix integration issues
*   CSCRM00499233 [NM40] Change certain validation ERROR to WARNING
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00403933	[CANNM4.0] P10 Version check
*   CSCRM00403934	[CANNM4.0] P11 CanNm_GetVersionInfo
*   CSCRM00403936	[CANNM4.0] P3 ChannelID harmonization
*   CSCRM00403939	[CANNM4.0] P4 CanNm_NetworkRelease
*   CSCRM00403940	[CANNM4.0] P5 CanNmTxConfirmationPduId
*   CSCRM00403942	[CANNM4.0] P6 Intramodule validations
*   CSCRM00403944	[CANNM4.0] P7 DEM
*   CSCRM00403945	[CANNM4.0] P8 DET
*   CSCRM00403946	[CANNM4.0] P9 RemoteSleepIndication
*   
*   
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   AR40.4.0.0
* 
* AR40.3.0.0; 2     21.03.2012 KNA1COB
*   Req:CSCRM00396524:[ComStd]Add registration of output artifacts to BAMF 
*   files.
*   Req:CSCRM00388880:[COMSTD]Introduce CamecCase typing for OAWscripts.
*   Req:CSCRM00389300:[ComStd] The Communication components shall support the 
*   BAMF (Build action manifest file) concept of the CDG.
*   Req:CSCRM00367575:[CANNM4.0] P1 single CanNm_MainFunction.
*   Req:CSCRM00367577:[CANNM4.0] P2 Misc Code Change - 1.
*   
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanNm_Cbk$
**********************************************************************************************************************
</BASDKey>*/
