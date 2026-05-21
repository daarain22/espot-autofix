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

#ifndef PORT_PRV_H_
#define PORT_PRV_H_

/* Enable/Disable Port Debugging variables (Port_Prv_Debug_*) */
//#define PORT_DEBUG

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Mcu.h"
#include "Port_Cfg.h"
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
    #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR major version undefined or mismatched"
    #endif
    #if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR minor version undefined or mismatched"
    #endif
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

// This macro corrects machine type specific deviations from logic MSCR numbering scheme
// It fixes the PortPin to MSCR register mapping for the two NOT OK cases below
// PortPin | MSCR Number | SIUL Base Adr Port_PBCfg.c | Calculated MSCR for PortPin (Base Idx + PinNumber)
// ------------------------------------------------------------------------------------------------
// PW[15]    320           &SIUL2_PD.MSCR[305]          [305+15 = 320] -> OK
// PX[0]     321           &SIUL2_PD.MSCR[320]          [320+0  = 320] -> NOT OK should be 321 !!!
// PX[1]     322           &SIUL2_PD.MSCR[320]          [320+1  = 321] -> NOT OK should be 322 !!!
// PX[2]     240           &SIUL2_PD.MSCR[238]          [238+2  = 240] -> OK
// PX[3]     323           &SIUL2_PD.MSCR[320]          [320+3  = 323] -> OK
// PX[4]     324           &SIUL2_PD.MSCR[320]          [320+4  = 324] -> OK

#define PORT_PRV_WORKAROUND_JDP(BaseAdr, PinNr)                      \
    if (((BaseAdr) == &SIUL2_PD.MSCR[320]) && ((PinNr) == 0uL))      \
    {                                                                \
        (BaseAdr) = &SIUL2_PD.MSCR[321];                             \
    }                                                                \
    else if (((BaseAdr) == &SIUL2_PD.MSCR[320]) && ((PinNr) == 1uL)) \
    {                                                                \
        (BaseAdr) = &SIUL2_PD.MSCR[321];                             \
    }                                                                \
    else { /* For MISRA/QAC: Do nothing here */ }

/*-------------------------------------------------------------------------------------------------------------------*
 * Types
 *-------------------------------------------------------------------------------------------------------------------*/

/* Type for Machine Type specific base address table */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    typedef void* Port_Prv_Address_tpo;
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    typedef volatile uint32* Port_Prv_Address_tpo;
#endif

/* Type for storing register initialisation data */
typedef struct
{
    const Port_PortIndex_tuo  portIdx_u8;                   // Index into Port Address Array
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    const uint16              regBitmap_u16;                // Bitmap with used SFR registers in the data array
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    const uint32              regBitmap_u32;                // Bitmap with used SFR registers in the data array
#endif
    const uint32*             data_Pau32;                   // Pointer to Register array containing init values
} Port_Prv_RegInitCfg_tst;

/*-------------------------------------------------------------------------------------------------------------------*
 * Variables
 *-------------------------------------------------------------------------------------------------------------------*/
#define  PORT_START_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"

extern Port_Prv_Address_tpo const    Port_Prv_Address_acpo[];                           // Port Address Array (Machine dependent type)

/* Variable for storing all relevant Pin information for runtime API's:
   Data Index 0: Pin (last entry if 0xFF)
   Data Index 1: PortIdx
   Data Index 2: Bitmap with valid data like Characteristic or available Alternate Output Modes
                 and info like DirectionChangeable
   Data Index 3: Characteristic Data
   Data Index 4..: Up to 7 Mode MUX settings */
/* MR12 RULE 18.5 VIOLATION: more than 2 levels of indirection are needed her by design */
extern const uint8* const * const * const Port_Prv_Pb_PortPinCfg_cpcpcpcu8;             // PortPin configuration

#define  PORT_STOP_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  PORT_START_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

extern const uint8                   Port_Prv_Pb_NumPorts_acu8     [Port_Cfg_NrPbCfg_e]; // Number of used port's

#define  PORT_STOP_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

#define  PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

extern const uint16                  Port_Prv_Pb_MaxPortPinId_acu16[Port_Cfg_NrPbCfg_e]; // Maximum PortPinId

#define  PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

extern const Port_Prv_RegInitCfg_tst* const * const Port_Prv_Pb_RegInitCfg_cpcpcst;     // Register Init configuration

#define PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

//----------------------------------------------------------------------------------------------------------------------

#define PORT_START_SEC_DEFAULT_PBS_CLEARED_16
#include "Port_Cfg_MemMap.h"

extern       Port_PinType              Port_Prv_MaxPortPinId_uo;        // Maximum PortPinId of one PB variant

#define PORT_STOP_SEC_DEFAULT_PBS_CLEARED_16
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define PORT_START_SEC_DEFAULT_PBS_CLEARED_32
#include "Port_Cfg_MemMap.h"

extern const uint8* const *            Port_Prv_PortPinCfg_pcpcu8;      // Pointer to the PortPin configuration of one PB variant
extern const Port_Prv_RegInitCfg_tst*  Port_Prv_RegInitCfg_pcst;        // Pointer to the Register Init configuration of one PB variant

#define PORT_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define PORT_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

extern       Port_ConfigType           Port_Prv_PbCfg_en;               // Currently used PB config

#define PORT_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

extern uint8_least Port_Prv_Bitcount(uint32 n);

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

#ifdef PORT_DEBUG
extern void Port_Prv_DebugHandler(uint8 serviceId_u8, Port_PinType pinId_uo);
#endif

#endif
/* #endif PORT_PRV_H_ */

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
