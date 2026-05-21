/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_SyC$
* $Class_____:H$
* $Name______:rba_SyC_Environment_Cfg$
* $Variant___:AR40.6.0.0_PRE$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_SYC_ENVIRONMENT_CFG_H_
#define RBA_SYC_ENVIRONMENT_CFG_H_

#include "Std_Types.h"


/* PVER settings */
//#define RBA_SYC_TESTING       // TestCd is used in example configuration. Has to be commented out if no TestCd is integrated)
#define RBA_SYC_ENV_DGS       // Inclusion of DGS header files (e.g. dsm.h) is used in example configuration.


/* other manual settings */
#define RBA_SYC_POWERUNDERVOLTAGE_USE_GTM                 // enable this define to use GTM instead of ERU/SUIL
#define RBA_SYC_USER_API_VERSION 2                        // 1 = old APIs, 2 = new API implementation to save resources (default)


/* RBA_SYC_ENVIRONMENT_CFG_H_*/
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0_PRE; 0     16.10.2014 RKS2COB
*   Delivery E10/2014 (PreRelease)
*   20d4a69abaa038247a65f359f6217b9baa6f7af2
* 
* AR40.5.0.0; 1     23.07.2014 TSS1FE
*   Update for Delivery E07/2014 (Release)
* 
* AR40.5.0.0; 0     04.07.2014 EGN2FE
*   Delivery E07/2014 (Release)
*   (git 08414d0d7a4075aa1b089328d063def3de63e9c5)
* 
* AR40.4_CSCRM00602649; 0     15.01.2014 TSS1FE
*   Tigger new shutdown with OS tasks
* 
* AR40.4.0.0_PRE_COMMON; 0     25.10.2013 TSS1FE
*   PreRelease E10/2013
*   
*   CSCRM00578390 [SysB] Provide PAC: SysB for PreRelease E10/2013 
*   (AR40.4.0.0_PRE)
*   CSCRM00523749 [CUBAS] Provide a MemMap header for each COMP (AR4.0.x) with 
*   default configuration for TC27/JDP57
*   CSCRM00568352 [SysB] Provide automated integration test cases for ESB1 based
*    on BSW-Integrated Test Framework
*   CSCRM00562892 [SysB][rba_SyC] Rework 5V undervoltage
*   CSCRM00568344 [SysB][rba_SyC] Improve Implementation
*   CSCRM00577195 [SysB][rba_SyC] Reference to Dem operation cycle in 
*   rba_Syc_ObservationCounters_Prot_EcucValues.arxml causes BCT validation 
*   error
*   CSCRM00564996 [SysB][rba_SyC] Rework integration code
*   CSCRM00566361 [SysB][rba_SyC] Use diagnosis results of abstraction layer for
*    StopCounter
*   
*   (git 88d4290904673e41a55a669c191a7aa0dfe68b96)
* 
* AR40.3.0.0; 1     12.07.2013 TSS1FE
*   Fixed review findings
* 
* AR40.3.0.0; 0     10.07.2013 TSS1FE
*   E07/2013 Delivery
*   (git 9f7aa4c53ca333f4ce66e7d29470a110357d0a1e)
* 
* AR40.3_2013-05; 0     13.05.2013 TSS1FE
*   BASD_TRANSFER_2013_05
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_SyC_Environment_Cfg$
**********************************************************************************************************************
</BASDKey>*/
