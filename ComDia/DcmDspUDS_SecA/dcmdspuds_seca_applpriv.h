/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:DcmDspUds_Seca_ApplPriv$
 * $Variant___:0.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/

#ifndef _DCMDSPUDS_SECA_APPLPRIV_H
#define _DCMDSPUDS_SECA_APPLPRIV_H

#ifndef PARAM_UNUSED
#define PARAM_UNUSED(param) if ((param) != 0) {}
#endif
#if (DCM_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)


void DcmAppl_Random_Ini(void);
Std_ReturnType DcmAppl_GetRandom(uint8 numBytes_u8, uint8* Buffer_pu8);

#endif

#endif   /* _DCMDSPUDS_SECA_APPLPRIV_H */
