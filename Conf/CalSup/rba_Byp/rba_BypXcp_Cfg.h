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
 * $Namespace_:\Comp\rba_Byp$
 * $Class_____:H$
 * $Name______:rba_BypXcp_Cfg$
 * $Variant___:AR40.1.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_BYPXCP_CFG_H
#define RBA_BYPXCP_CFG_H

#define RBA_BYPXCP_VX1000_DAQ_EVENT_SYN		0x10
#define RBA_BYPXCP_VX1000_DAQ_EVENT_1MS		0x11
#define RBA_BYPXCP_VX1000_DAQ_EVENT_5MS		0x12
#define RBA_BYPXCP_VX1000_DAQ_EVENT_10MS	0x13
#define RBA_BYPXCP_VX1000_DAQ_EVENT_100MS	0x14

#define RBA_BYPXCP_VX1000_STIM_EVENT_SYN	0x15
#define RBA_BYPXCP_VX1000_STIM_EVENT_1MS	0x16
#define RBA_BYPXCP_VX1000_STIM_EVENT_5MS	0x17
#define RBA_BYPXCP_VX1000_STIM_EVENT_10MS	0x18
#define RBA_BYPXCP_VX1000_STIM_EVENT_100MS	0x19

#define RBA_BYPXCP_VX1000_FIRST_STIM_EVENT  RBA_BYPXCP_VX1000_STIM_EVENT_SYN
#define RBA_BYPXCP_VX1000_STIM_EVENT_COUNT  0x5


#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"
extern void rba_BypXcp_Daq_syn (void);
extern void rba_BypXcp_Stim_syn (void);
extern void rba_BypXcp_Daq_1ms (void);
extern void rba_BypXcp_Stim_1ms (void);
extern void rba_BypXcp_Daq_5ms (void);
extern void rba_BypXcp_Stim_5ms (void);
extern void rba_BypXcp_Daq_10ms (void);
extern void rba_BypXcp_Stim_10ms (void);
extern void rba_BypXcp_Daq_100ms (void);
extern void rba_BypXcp_Stim_100ms (void);
#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"




/* RBA_BYPXCP_CFG_H */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.1.1.0; 0     22.10.2013 CM72FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_BypXcp_Cfg$$
**********************************************************************************************************************
</BASDKey>*/
