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
* $Class_____:H$
* $Name______:DcmDspUds_Rdpi_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RDPI_PROT_H
#define _DCMDSPUDS_RDPI_PROT_H


/**
 ***************************************************************************************************
            Read Data By Periodic Identifier(RDPI) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_READDATABYPERIODICIDENTIFIER_ENABLED != DCM_CFG_OFF)

#define DCM_DSP_RDPI_NONSTOPSENDINGMINREQLEN        0x2u        /* Minimum request length */
#define DCM_DSP_RDPI_STOPSENDINGMINREQLEN        0x1u        /* Minimum request length */
#define DCM_DSP_RDPI_POSTXMODE       0x0u

#define DCM_DSP_RDPI_SLOW_RATE      0x01u
#define DCM_DSP_RDPI_MEDIUM_RATE    0x02u
#define DCM_DSP_RDPI_FAST_RATE      0x03u
#define DCM_DSP_RDPI_STOP_SENDING   0x04u

/*MR12 RULE VIOLATION: The is required for implementation*/
#define DCMRDPIMINLENGTHCHECK(len,mode)   (((mode)==(DCM_DSP_RDPI_STOP_SENDING)))?(((len)>=DCM_DSP_RDPI_STOPSENDINGMINREQLEN) ? (TRUE) : (FALSE)):(((len)>=DCM_DSP_RDPI_NONSTOPSENDINGMINREQLEN) ? (TRUE) : (FALSE))
/*MR12 RULE VIOLATION: The is required for implementation*/
#define DCMRDPIMAXLENGTHCHECK(len)   (((len)<=(DCM_CFG_MAX_PERIODIC_DID_READ+1u)) ? (TRUE) : (FALSE))


/* Definitions of states of RDPI service */
typedef enum
{
    DCM_DSP_RDPI_INIT,              /* Initialization state            */
    DCM_DSP_RDPI_CHECKPERMISSION    /* RDPI state to check permissions */
}Dcm_DspRdpiState_ten;

#endif  /* DCM_CFG_DSP_READDATABYPERIODICIDENTIFIER_ENABLED */

#endif   /* _DCMDSPUDS_RDPI_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
$History___:

AR40.10.0.0; 1     14.07.2015 WUG3ABT
  Checkout by wug3abt

AR40.10.0.0; 0     01.07.2015 GET1COB
  CSCRM00791352

AR40.7.0.0; 0     20.10.2013 HNH2ABT
  CSCRM00583641

AR40.6.0.0; 1     12.06.2013 GET1COB
  CSCRM00514702: Misra Warnings Removal

AR40.6.0.0; 0     05.03.2013 CRA4KOR
  CSCRM00468188

AR40.5.0.0; 2     23.01.2013 GET1COB
  Removal of duplicate code

AR40.5.0.0; 1     31.12.2012 GET1COB
  CSCRM00386904

AR40.5.0.0; 0     29.11.2012 GET1COB
  CSCRM00287856,CSCRM00428446,CSCRM00386904

$
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */


