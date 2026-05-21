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

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
/*!
 * \rba_comp Port
 *  @{
 */
#include "Port.h"
#include "Mcu.h"
#include "Port_Prv.h"
#include "rba_Reg.h"
#include "rba_BswSrv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    #include RBA_REG_PORT_H
    #include RBA_REG_SCU_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    #include RBA_REG_SIUL2_H
#else
    #error "MCU_RB_MACHINE_FAM not supported"
#endif

#if (PORT_DEV_ERROR_DETECT == STD_ON)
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
#define PORT_RUNTIME 0

#if (PORT_RUNTIME == 1)
static volatile uint32 Port_StopWatch_u32;

#define Port_StartTimer(Var) (Var = Mcu_Rb_GetSysTicks())

#define Port_MinMaxRuntime(Var, StartTime)                                      \
{                                                                               \
    static volatile uint32 Port_RunTime##Var##Max_u32 = 0;                      \
    static volatile uint32 Port_RunTime##Var##Min_u32 = 0xFFFFFFFF;             \
    uint32 timediff_u32;                                                        \
    timediff_u32 = MCU_RB_TICKS_TO_US(Mcu_Rb_GetSysTicks()-StartTime);          \
                                                                                \
    if(timediff_u32 > Port_RunTime##Var##Max_u32)                               \
    {                                                                           \
        Port_RunTime##Var##Max_u32 = timediff_u32;                              \
    }                                                                           \
    if(timediff_u32 < Port_RunTime##Var##Min_u32)                               \
    {                                                                           \
        Port_RunTime##Var##Min_u32 = timediff_u32;                              \
    }                                                                           \
}
#else
#define Port_StartTimer(Var)
#define Port_MinMaxRuntime(Var, StartTime)
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Globals
 *-------------------------------------------------------------------------------------------------------------------*/

//----------------------------------------------------------------------------------------------------------------------

#define PORT_START_SEC_DEFAULT_PBS_CLEARED_16
#include "Port_Cfg_MemMap.h"

Port_PinType                    Port_Prv_MaxPortPinId_uo;               // Maximum PortPinId

#define PORT_STOP_SEC_DEFAULT_PBS_CLEARED_16
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------
#define PORT_START_SEC_DEFAULT_PBS_CLEARED_32
#include "Port_Cfg_MemMap.h"

const uint8* const *            Port_Prv_PortPinCfg_pcpcu8;  // Pointer to the PortPin configuration of one PB variant
const Port_Prv_RegInitCfg_tst*  Port_Prv_RegInitCfg_pcst;    // Pointer to the Register Init configuration of one PB variant

#define PORT_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define PORT_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

Port_ConfigType                 Port_Prv_PbCfg_en;                      // Currently used PB config

#define PORT_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include "Port_Cfg_MemMap.h"


#ifdef PORT_DEBUG
uint8_least                     Port_Prv_Debug_PortIdx_qu8 = 0xFF;
uint32                          Port_Prv_Debug_PortAdr_u32 = 0x0;
uint8                           Port_Prv_Debug_Trigger_u8 = 0;
uint8                           Port_Prv_Debug_serviceId_u8 = 0xFF;
Port_PinType                    Port_Prv_Debug_pinId_uo = 0xFFFF;
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  PORT_START_SEC_SLOW_CODE
#include "Port_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief The Port_Init function initializes all global variables of the Port module
 *
 * \param[in] ConfigPtr     Pointer to a PostBuild configuration structure
 *
 * \attention               Has to be called before any other Dio function.
 *
 * \note                    Normally not called by the user. This function is called by EcuM
 *
 * \return                  void
 *
 * \rba_example
 * \code
 * #include "Port.h"
 * void main(void)
 * {
 *       Port_Init((const Port_ConfigType*)&Port_PostBuildConfigName_Ex_4Cyl);
 * }
 * \endcode
 ***************************************************************************************************
 */

void Port_Init(const Port_ConfigType* xPbCfg_pcen)
{
    volatile uint32*    adPortBase_po;                                  // Port base address of current port
    volatile uint32*    adPortReg_pvt = NULL_PTR;                       // Port register address of current port SFR
    uint32              bitMap_u32 = 0;                                 // Register Bitmap
    uint32              numPorts_u32;                                   // Number of used port's
    uint16_least        adRegOffset_qu16 = 0;                           // SFR Register offset
    uint8_least         idxAddress_qu8;                                 // Index into PB Port Address array
    uint8_least         idxArray_qu8;                                   // Register index into PB Port Config array
    uint8_least         bitPos_qu8;                                     // Position in Register Init array
    Port_PortIndex_tuo  idxPort_uo;                                     // Index of current port structure

    if (xPbCfg_pcen == NULL_PTR)
    {
        /* Invalid PB pointer */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError (PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_INIT, PORT_E_PARAM_POINTER);
#endif
    }
    else
    {
        /* Store current PostBuild configuration data */
        // <Port_ConfigType> Currently used PB config
        Port_Prv_PbCfg_en = *xPbCfg_pcen;
        // Number of used port's
        numPorts_u32 = Port_Prv_Pb_NumPorts_acu8[*xPbCfg_pcen];
        // <Port_PinType> Maximum PortPinId
        Port_Prv_MaxPortPinId_uo = Port_Prv_Pb_MaxPortPinId_acu16[*xPbCfg_pcen];
        // <const uint8* const * const> PortPin configuration
        Port_Prv_PortPinCfg_pcpcu8 = Port_Prv_Pb_PortPinCfg_cpcpcpcu8[*xPbCfg_pcen];
        // <Port_Prv_RegInitCfg_tst> Port Register Init configuration
        Port_Prv_RegInitCfg_pcst = Port_Prv_Pb_RegInitCfg_cpcpcst[*xPbCfg_pcen];

    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    #if (PORT_NUM_DIR_CHG_SIG > 0)
        {
            uint32              i_u32;

            // copy init values for direction change workaround from selected postbuild data
            for (i_u32=0; i_u32 < PORT_NUM_DIR_CHG_SIG; i_u32++)
            {
                Port_Prv_DirChg[i_u32] = Port_Prv_DirChgInit[*xPbCfg_pcen][i_u32];
            }

        }
    #endif
        /* ToDO remove this for final BGA support */
        /* Do this only for Device 3 in BGA292 */
        if (rba_Reg_GetBitField(SCU, CHIPID, CHIPID_CHID) == 0x71uL)
        {
            Mcu_Rb_ResetEndInit();
            // WORKAROUND: Needed for current stepping of IFX DEV3 BGA
            *(volatile uint32*) 0xf003b260uL = 0x00000000uL;
            *(volatile uint32*) 0xf003c260uL = 0x00000000uL;
            *(volatile uint32*) 0xf003c360uL = 0x00000000uL;
            *(volatile uint32*) 0xf003d260uL = 0x00000000uL;
            *(volatile uint32*) 0xf003d360uL = 0x00000000uL;
            Mcu_Rb_SetEndInit();
        }
    #endif

        /* Loop over all ports in this PB configuration */
        for (idxPort_uo = 0; idxPort_uo < numPorts_u32; idxPort_uo++)
        {
            /* SFR access via loop over registers:
             *** IFX ***
             *  OMSR, PDR0, PDR1, ESR, IOCR0, IOCR4, IOCR8, IOCR12, PDISC, EICR0, EICR1, EICR2, EICR3, IGCR0
             * (EndInit protected: PDR0, PDR1, ESR)
             *** JDP ***
             *  MPGPDO, MSCRx, MSCRx+1, ... , MSCRx+15, IREER, IFEER, DIRSR, DIRER
             */
            /* Get index into Port Address array */
            idxAddress_qu8 = Port_Prv_RegInitCfg_pcst[idxPort_uo].portIdx_u8;
            /* MR12 RULE 11.5 VIOLATION: cast is necessary here by design */
            adPortBase_po = Port_Prv_Address_acpo[idxAddress_qu8];
            /* Evaluate register bitmap */
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            bitMap_u32 = Port_Prv_RegInitCfg_pcst[idxPort_uo].regBitmap_u16;
            Mcu_Rb_ResetEndInit();
        #if (PORT_RUNTIME == 1)
            Port_StartTimer(StopWatch_u32);
        #endif
    #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            bitMap_u32 = Port_Prv_RegInitCfg_pcst[idxPort_uo].regBitmap_u32;
    #endif
            idxArray_qu8 = 0;
            bitPos_qu8 = 0;
    #ifdef PORT_DEBUG
            if ( (Port_Prv_Debug_PortIdx_qu8 < 0xFFuL) && (idxPort_uo == Port_Prv_Debug_PortIdx_qu8) )
            {
                Port_Prv_Debug_Trigger_u8++;
            }
    #endif
            while (bitPos_qu8 < PORT_REG_IDX_MAX)
            {
                /* Test bit */
                /* MR12 RULE 10.8 VIOLATION: Legacy code proven in use */
                if ((bitMap_u32 & (uint32)(1u << bitPos_qu8)) != 0uL)
                {
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                    /* Select SFR register offset
                     * (Note: This section must be in sync with all other IFX_SFR_REGISTER sections) */
                    switch (bitPos_qu8)
                    {
                        case PORT_REG_IDX_IOCR0:
                            adRegOffset_qu16 = PORT_REG_OFS_IOCR0;
                            break;
                        case PORT_REG_IDX_IOCR4:
                            adRegOffset_qu16 = PORT_REG_OFS_IOCR4;
                            break;
                        case PORT_REG_IDX_IOCR8:
                            adRegOffset_qu16 = PORT_REG_OFS_IOCR8;
                            break;
                        case PORT_REG_IDX_IOCR12:
                            adRegOffset_qu16 = PORT_REG_OFS_IOCR12;
                            break;
                        case PORT_REG_IDX_PDR0:
                            adRegOffset_qu16 = PORT_REG_OFS_PDR0;
                            break;
                        case PORT_REG_IDX_PDR1:
                            adRegOffset_qu16 = PORT_REG_OFS_PDR1;
                            break;
                        case PORT_REG_IDX_ESR:
                            adRegOffset_qu16 = PORT_REG_OFS_ESR;
                            break;
                        case PORT_REG_IDX_OMSR:
                            adRegOffset_qu16 = PORT_REG_OFS_OMSR;
                            break;
                        case PORT_REG_IDX_PDISC:
                            adRegOffset_qu16 = PORT_REG_OFS_PDISC;
                            break;
                        case PORT_REG_IDX_EICR0:
                            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast between a pointer to object and an integral type is necessary here and used as an offset to a base address */
                            adRegOffset_qu16 = PORT_REG_OFS_EICR0;
                            break;
                        case PORT_REG_IDX_EICR1:
                            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast between a pointer to object and an integral type is necessary here and used as an offset to a base address */
                            adRegOffset_qu16 = PORT_REG_OFS_EICR1;
                            break;
                        case PORT_REG_IDX_EICR2:
                            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast between a pointer to object and an integral type is necessary here and used as an offset to a base address */
                            adRegOffset_qu16 = PORT_REG_OFS_EICR2;
                            break;
                        case PORT_REG_IDX_EICR3:
                            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast between a pointer to object and an integral type is necessary here and used as an offset to a base address */
                            adRegOffset_qu16 = PORT_REG_OFS_EICR3;
                            break;
                        case PORT_REG_IDX_IGCR0:
                            /* MR12 RULE 11.4, 11.6 VIOLATION: Cast between a pointer to object and an integral type is necessary here and used as an offset to a base address */
                            adRegOffset_qu16 = PORT_REG_OFS_IGCR0;
                            break;
                        /* Current EIRQ implementation only uses IGCR0 and SCUERU0 interrupt source: */
                        // case PORT_REG_IDX_IGCR1:
                            // adRegOffset_qu16 = PORT_REG_OFS_IGCR1;
                            // break;
                        // case PORT_REG_IDX_IGCR2:
                            // adRegOffset_qu16 = PORT_REG_OFS_IGCR2;
                            // break;
                        // case PORT_REG_IDX_IGCR3:
                            // adRegOffset_qu16 = PORT_REG_OFS_IGCR3;
                            // break;
                        default:
                            /* This bitPos should never occur => Offset = 0
                             * ==> Debug halt */
                            RBA_BSWSRV_DEBUG_HALT();
                            break;
                    }
                    /* Calculate SFR address: base address + offset
                     * (Because of pointer arithmetic a division by 4 is necessary) */
                    adPortReg_pvt = adPortBase_po + (adRegOffset_qu16 / 4uL);
    #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
                    /* Select SFR register offset
                     * (Note: This section must be in sync with all other JDP_SFR_REGISTER sections) */
                    switch (bitPos_qu8)
                    {
                        case PORT_REG_IDX_MPGPDO:   /* MPGPDOx offset to MPGPDO0 */
                            /* Calculate MPGPDO index */
                            adRegOffset_qu16 = (uint16_least)(adPortBase_po - &SIUL2_PD.MSCR[0]) / 16uL;
                            /* Subtract Port base address because it will be added again in the next step */
                            adRegOffset_qu16 = (uint16_least)(&SIUL2_PD.MPGPDO[adRegOffset_qu16] - adPortBase_po);
                            break;
                        case PORT_REG_IDX_IREER:    /* IREER offset (division by 4 because of pointer arithmetic) */
                            adRegOffset_qu16 = PORT_REG_OFS_IREER / 4uL;
                            break;
                        case PORT_REG_IDX_IFEER:    /* IFEER offset (division by 4 because of pointer arithmetic) */
                            adRegOffset_qu16 = PORT_REG_OFS_IFEER / 4uL;
                            break;
                        case PORT_REG_IDX_DIRSR:    /* DIRSR offset (division by 4 because of pointer arithmetic) */
                            adRegOffset_qu16 = PORT_REG_OFS_DIRSR / 4uL;
                            break;
                        case PORT_REG_IDX_DIRER:    /* DIRER offset (division by 4 because of pointer arithmetic) */
                            adRegOffset_qu16 = PORT_REG_OFS_DIRER / 4uL;
                            break;
                        case PORT_REG_IDX_MSCR0:    /* MSCRx offset to first MSCR of this port */
                        case PORT_REG_IDX_MSCR1:
                        case PORT_REG_IDX_MSCR2:
                        case PORT_REG_IDX_MSCR3:
                        case PORT_REG_IDX_MSCR4:
                        case PORT_REG_IDX_MSCR5:
                        case PORT_REG_IDX_MSCR6:
                        case PORT_REG_IDX_MSCR7:
                        case PORT_REG_IDX_MSCR8:
                        case PORT_REG_IDX_MSCR9:
                        case PORT_REG_IDX_MSCR10:
                        case PORT_REG_IDX_MSCR11:
                        case PORT_REG_IDX_MSCR12:
                        case PORT_REG_IDX_MSCR13:
                        case PORT_REG_IDX_MSCR14:
                        case PORT_REG_IDX_MSCR15:
                            adRegOffset_qu16 = bitPos_qu8 - PORT_REG_IDX_MSCR0;
                            break;
                        default:
                            /* This bitPos should never occur => Offset = 0
                             * ==> Debug halt */
                            RBA_BSWSRV_DEBUG_HALT();
                            break;
                    }
                    /* Calculate SFR address: base address + offset */
                    adPortReg_pvt = adPortBase_po + adRegOffset_qu16;
    #endif
    #ifdef PORT_DEBUG
                    if ( (Port_Prv_Debug_PortAdr_u32 != 0) && ((uint32)adPortReg_pvt == Port_Prv_Debug_PortAdr_u32) )
                    {
                        Port_Prv_Debug_Trigger_u8++;
                    }
    #endif
                    /* Port SFR access */
                    *adPortReg_pvt = Port_Prv_RegInitCfg_pcst[idxPort_uo].data_Pau32[idxArray_qu8];
                    /* Advance to next position in array */
                    idxArray_qu8++;
                }
                bitPos_qu8++;
            }
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    #if (PORT_RUNTIME == 1)
            Port_MinMaxRuntime(EndInitTime_u32, StopWatch_u32)
    #endif
            Mcu_Rb_SetEndInit();
#endif
        }

        // call configurable initialisation extension
        // -> this can be used to apply hot-fixes to port initialisation
        Port_Prv_CfgInit();
    }
}

#define  PORT_STOP_SEC_SLOW_CODE
#include "Port_Cfg_MemMap.h"

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief The Port_Prv_Bitcount function returns the number of set bits in an integer
 *
 * \param[in] n             Integer
 *
 * \note                    Fast implementation using the Nifty Bitcount Algorithm
 *
 * \return                  void
 *
 * \rba_example
 * \code
 * #include "Port_Prv.h"
 * void main(void)
 * {
 *      uint8  c_u8;
 *      c_u8 = Port_Prv_Bitcount(n);
 * }
 * \endcode
 ***************************************************************************************************
 */
uint8_least Port_Prv_Bitcount(uint32 n)
{
    n = n - ((n >> 1uL) & 0x55555555uL);
    n = (n & 0x33333333uL) + ((n >> 2uL) & 0x33333333uL);
    return (((n + (n >> 4uL)) & 0xF0F0F0FuL) * 0x1010101uL) >> 24uL;
}

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#ifdef PORT_DEBUG

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

void Port_Prv_DebugHandler(uint8 serviceId_u8, Port_PinType pinId_uo)
{
    if ( (serviceId_u8 == Port_Prv_Debug_serviceId_u8) && (pinId_uo == Port_Prv_Debug_pinId_uo) )
    {
        Port_Prv_Debug_Trigger_u8++;
    }
}

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

/* PORT_DEBUG */
#endif

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
