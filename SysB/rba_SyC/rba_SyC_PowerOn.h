/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/**
 * \file rba_SyC_PowerOff.h
 * \addtogroup rba_SyC_Power
 * \brief System Control Power Supply Device Switch-On Reasons Header
 *
 * @{
 *
 */

#ifndef RBA_SYC_POWERON_H_
#define RBA_SYC_POWERON_H_

#include "Std_Types.h"


/**
 * \brief Enumeration for bit index of switch-on- and wakeup-sources.
 *
 * Bit index of switch-on- and wakeup-sources.
 * \internal bit index starts with 0
 */
typedef enum
{
    RBA_SYC_POWERON_REASON_WAK1_IDX    = 0,  //!< Bit-index of WAK1-Pin
    RBA_SYC_POWERON_REASON_STC_IDX     = 1,  //!< Bit-index of StopCounter wakeup
    RBA_SYC_POWERON_REASON_CAN_IDX     = 2,  //!< Bit-index of CAN wakeup
    RBA_SYC_POWERON_REASON_ON_IDX      = 3,  //!< Bit-index of ON-Pin
    RBA_SYC_POWERON_REASON_WAK2_IDX    = 4,  //!< Bit-index of WAK2-Pin
    RBA_SYC_POWERON_REASON_WAK3_IDX    = 5   //!< Bit-index of WAK3-Pin
} rba_SyC_PowerOn_ReasonIdx_ten;


/**
 * \brief Enumeration for power fail detection status
 *
 * Power fail detection status.
 */
typedef enum
{
    RBA_SYC_POWERON_POWERFAIL_UNKNOWN = 0, //!< Power supply status is unknown, e.g. hardware weas not read yet
    RBA_SYC_POWERON_POWERFAIL_TRUE    = 1, //!< Power supply was not disconnected
    RBA_SYC_POWERON_POWERFAIL_FALSE   = 2  //!< Power supply was disconnected
} rba_SyC_PowerOn_PowerFail_ten;



/* service ids */
#define RBA_SYC_POWERON_GETSWITCHONREASONS_SERVICE_ID                      (87)
#define RBA_SYC_POWERON_GETPOWERFAILINFORMATION_SERVICE_ID                 (88)


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

FUNC(void, AUTOMATIC) rba_SyC_PowerOn_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_PowerOn_Init2(void);

/* API */
FUNC(uint8,                         AUTOMATIC) rba_SyC_PowerOn_GetSwitchOnReasons(void);
FUNC(rba_SyC_PowerOn_PowerFail_ten, AUTOMATIC) rba_SyC_PowerOn_GetPowerFailInformation(void);

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_POWERON_H_ */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
