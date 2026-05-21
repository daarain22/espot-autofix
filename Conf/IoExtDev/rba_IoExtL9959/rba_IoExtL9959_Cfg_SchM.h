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
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:rba_IoExtL9959_Cfg_SchM$
 * $Variant___:13.11.00_MDG1_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_IOEXTL9959_CFG_SCHM_H
#define RBA_IOEXTL9959_CFG_SCHM_H

#include "rba_BswSrv.h"

/* Reading of one sint16 variable.
 * case 16Bit and wider processors => no protection reading is atomic.
 * case  8Bit                      =>    protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                                                       RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */

#define SchM_Enter_rba_IoExtL9959_ReadSint16Variable()  RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtL9959_ReadSint16Variable()   RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Writing of one sint16 variable.
 * case 16Bit and wider processors => no protection writing is atomic.
 * case  8Bit                      =>    protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                                                       RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoExtL9959_WriteSint16Variable()   RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtL9959_WriteSint16Variable()    RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Writing of one uint32 variable.
 * case 32Bit processor   => no protection writing is atomic.
 * case 16Bit and smaller =>    protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                                             RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoExtL9959_WriteUint32Variable()   RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtL9959_WriteUint32Variable()    RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Variables which are used in different tasks. */
/*
 * Case: 1ms and 10ms tasks on same Core:
 * 1ms  manipulation => no protection needed because of higher prio
 * 10ms manipulation =>    protection via RBA_BSWSRV_SUSPEND_CORE_LOCAL_INT
 *                                        RBA_BSWSRV_RESUME_CORE_LOCAL_INT
 * Case 1ms and 10ms tasks on different Cores:
 * 1ms manipulation =>     protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                                        RBA_BSWSRV_RELEASE_LOCK_COMMON()
 * 1ms manipulation =>     protection via RBA_BSWSRV_GET_LOCK_COMMON()
 *                                        RBA_BSWSRV_RELEASE_LOCK_COMMON()
 *
 */
#define SchM_Enter_rba_IoExtL9959_MultipleTasksVariables_HighPrio() RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtL9959_MultipleTasksVariables_HighPrio()  RBA_BSWSRV_RELEASE_LOCK_COMMON()

#define SchM_Enter_rba_IoExtL9959_MultipleTasksVariables_LowPrio() RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtL9959_MultipleTasksVariables_LowPrio()  RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* Global variables exclusive area
 * Due to data consitencies => protection via via RBA_BSWSRV_GET_LOCK_COMMON()
 *                                            RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoExtL9959_GlobalVariables()     RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtL9959_GlobalVariables()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* "Spi validation" exclusive area
 * Due to data consitencies => protection via via RBA_BSWSRV_GET_LOCK_COMMON()
 *                                            RBA_BSWSRV_RELEASE_LOCK_COMMON()
 */
#define SchM_Enter_rba_IoExtL9959_SpiValidation()       RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_IoExtL9959_SpiValidation()        RBA_BSWSRV_RELEASE_LOCK_COMMON()

#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * 13.11.00_MDG1_COMMON; 0     24.10.2013 PBR4KOR
 *   Git Synchronization:
 *   Tag : BASD_TRANSFER_13.11.00_1 
 *   SHA1 Id : 46494b4bad67a38260061c998bb6dc763c925a0f
 *   
 * 
 * 13.05.00_COMMON; 0     30.05.2013 PBR4KOR
 *   Git Synchronization of the May 2013 delivery
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IoExtL9959_Cfg_SchM$
 **********************************************************************************************************************
</BASDKey>*/

