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
 * $Namespace_:\Comp\rba_ComScl$
 * $Class_____:H$
 * $Name______:rba_ComScl_ChecksumLib$
 * $Variant___:AR40.16.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/
#ifndef COMSCL_CMN_DGSDSMADAPTER_H_
#define COMSCL_CMN_DGSDSMADAPTER_H_

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_ComScl_Cubas_ComStackAdap_Sigaccwrap.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#ifndef C_TestNotOk_b
#define C_TestNotOk_b      ((B)TRUE)
#endif

#ifndef C_TestOk_b
#define C_TestOk_b         ((B)FALSE)
#endif

#define CID_N DSM_DFCType
#define MID_N CID_N
#define DSM_INFINITE (65535u)

/* Chechsum calculation */
uint8 rba_ComScl_GenChk_XOR8_Motorola_UB(uint8* PduPtr, uint8 len_u8, uint8 strt_u8, uint8 sigLen_u8);
uint8 rba_ComScl_GenChk_XOR8_Intel_UB(uint8* PduPtr, uint8 len_u8, uint8 strt_u8, uint8 sigLen_u8);
boolean rba_ComScl_EvalChk_XOR8_B(uint8* PduPtr, uint8 len_u8, uint8 strt_u8, uint8 sigLen_u8, uint8* l_Checksum_UB);


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#endif /* COMSCL_CMN_DGSDSMADAPTER_H_ */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 *
 * AR40.16.0.0; 0     13.01.2015 BSH4KOR
 *   CSCRM00755955	[ComStd][rba_Nds]AEEE-Pro 2014.2.0 tool compatibility changes
 *    required in ComStd modules
 *   CSCRM00766259	[ComStd]Integrate rba_Nds and rba_ComScl components into
 *   PAC:ComStd AR40.16.0.0
 *   CSCRM00769996	[ComVeh] - Make BSW able to be processed with EcuWorX2014.2.1
 *
 * AR40.3.0.0; 0     03.12.2014 BSH4KOR
 *   CSCRM00753081	[ComStd]Integration activities for AR40.15.10.0
 *
 * AR40.3.0; 0     25.11.2014 BSH4KOR
 *   CSCRM00753081	[ComStd]Integration activities for AR40.15.10.0
 *
 * AR40.2.0.2; 0     07.10.2014 BSH4KOR
 *   [rba_ComScl][rba_Nds] Missing information in Delivery note
 *   [rba_Nds][rba_ComScl] Transfer components rba_NDS and rba_ComScl from Git
 *   to BASD
 *
 * AR40.2.0.1; 0     22.08.2014 BSH4KOR
 *   CSCRM00711123	[rba_NDS][rba_ComScl]Transfer components from GIT to BASD
 *
 * AR40.1.0.0; 0     30.04.2014 BSH4KOR
 *   CSCRM00661364	Transfer the components rba_NDS and rba_ComScl from the GIT
 *   intoo BASD cm.
 *   CSCRM00662149	[ComStd]Integration tasks for April baseline
 *
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_ComScl_ChecksumLib$
 **********************************************************************************************************************
</BASDKey>*/
