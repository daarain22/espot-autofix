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
 * $Namespace_:\Comp\Memlf$
 * $Class_____:H$
 * $Name______:MemIf$
 * $Variant___:AR40.4.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef MEMIF_H
#define MEMIF_H

#include "Std_Types.h"
#include "MemIf_Cfg.h"
#if (MEMIF_FEE_USED == STD_ON)
#include "Fee.h"
#endif
#if (MEMIF_NUM_OF_EA_DEVICES > 0)
#include "Ea.h"
#endif

#define FEE_DEVICE_INDEX   1
#define EA_DEVICE_INDEX    2

#if (MEMIF_DEV_ERROR_DETECT != FALSE)
/* Error codes for API used for DET module */
#define MEMIF_E_PARAM_DEVICE          0x01      /* Error code for wrong device index */

/* API Service IDs used for DET module */
#define MEMIF_SID_CHECK_INDEX       0x81        /* Service ID for Memif chcek device index function.
                                                AUTOSAR spec doesn't specify any value for this checking and 
                                                hence 0x81 is used */
#endif

#if(MEMIF_VERSION_INFO_API == STD_ON)
extern void MemIf_GetVersionInfo( Std_VersionInfoType* VersionInfoPtr );
#endif /* MEMIF_VERSION_INFO_API */

extern MemIf_StatusType MemIf_Rb_GetStatus(void);
extern void MemIf_Rb_MainFunction(void);
extern void MemIf_CheckDeviceIndex(uint8 DeviceIndex);

#endif  /* MEMIF_H */


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/

