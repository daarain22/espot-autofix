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
 * $Class_____:C$
 * $Name______:rba_ComScl_ChecksumLib$
 * $Variant___:AR40.16.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#include "Std_Types.h"
#include "rba_ComScl_ChecksumLib.h"

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

uint8 rba_ComScl_GenChk_XOR8_Motorola_UB(uint8* PduPtr, uint8 len_u8, uint8 strt_u8, uint8 sigLen_u8)
{
    uint8 indx_ui;
    uint8 chksum_u8;

	indx_ui = 0;
    chksum_u8 = 0x00;

    rba_ComScl_EncodeSignalUB_V(PduPtr, chksum_u8, strt_u8, sigLen_u8, (boolean) FALSE, len_u8);
    for(indx_ui=0; indx_ui<len_u8; indx_ui++)
    {
        chksum_u8 = chksum_u8 ^ PduPtr[indx_ui];
    }

    return (chksum_u8);
}

uint8 rba_ComScl_GenChk_XOR8_Intel_UB(uint8* PduPtr, uint8 len_u8, uint8 strt_u8, uint8 sigLen_u8)
{
    uint8 indx_ui;
    uint8 chksum_u8;

	indx_ui = 0;
    chksum_u8 = 0x00;

    rba_ComScl_EncodeSignalUB_V(PduPtr, chksum_u8, strt_u8, sigLen_u8, (boolean) TRUE, len_u8);
    for(indx_ui=0; indx_ui<len_u8; indx_ui++)
    {
        chksum_u8 = chksum_u8 ^ PduPtr[indx_ui];
    }

    return (chksum_u8);
}

boolean rba_ComScl_EvalChk_XOR8_B(uint8* PduPtr, uint8 len_u8, uint8 strt_u8, uint8 sigLen_u8, uint8* l_Checksum_UB)
{
    uint8 indx_ui;
    uint8 chksum_u8;
    boolean retVal_b;

	indx_ui = 0;
    chksum_u8 = 0x00;
    retVal_b = TRUE;
    
	PARAM_UNUSED(strt_u8)       /*to avoid compiler warning*/
    PARAM_UNUSED(sigLen_u8)     /*to avoid compiler warning*/
    PARAM_UNUSED(l_Checksum_UB) /*to avoid compiler warning*/
	
    for(indx_ui=0; indx_ui<len_u8; indx_ui++)
    {
         chksum_u8 = chksum_u8 ^ PduPtr[indx_ui];
    }

    /* Checksum logic is XOR: If the checksum received is wrong value is a non zero value */
    if (chksum_u8 != 0)
    {
        retVal_b = FALSE;
    }
    else
    {
        ; /* do nothing */
    }

    return(retVal_b);
}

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
 * AR40.2.0.1; 0     22.08.2014 BSH4KOR
 *   CSCRM00711123	[rba_NDS][rba_ComScl]Transfer components from GIT to BASD
 *
 * AR40.1.0.0; 1     03.06.2014 BSH4KOR
 *   CSCRM00677464 	[rba_NDS][rba_ComScl]Transfer components from GIT to BASD
 *
 * AR40.1.0.0; 0     30.04.2014 BSH4KOR
 *   CSCRM00661364	Transfer the components rba_NDS and rba_ComScl from the GIT
 *   intoo BASD cm.
 *   CSCRM00662149	[ComStd]Integration tasks for April baseline
 *
 * $
 **********************************************************************************************************************
</BASDKey>*/
