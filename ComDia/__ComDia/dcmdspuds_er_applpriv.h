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
* $Name______:DcmDspUds_Er_ApplPriv$
* $Variant___:13.03.00_JDP4_BGA_416$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_ER_APPLPRIV_H
#define _DCMDSPUDS_ER_APPLPRIV_H

#if (DCM_DSP_ECURESET_ENABLED != DCM_CFG_OFF)

extern FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmEcuResetPreparation(
                                                                VAR(uint8,AUTOMATIC) ResetType,                                                              
                                                                P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                                );

#endif  
#endif   /* _DCMDSPUDS_ER_APPLPRIV_H */
