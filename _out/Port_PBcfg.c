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
#include "Std_Types.h"
#include "Port.h"
#include "Port_Prv.h"
#include "rba_Reg.h"
#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    #include RBA_REG_PORT_H
    #include RBA_REG_SCU_H
#elif(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    #include RBA_REG_SIUL2_H
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

/* Port Address Array */
#define  PORT_START_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"

Port_Prv_Address_tpo const Port_Prv_Address_acpo[] = {
/*  Address                           Description  */
    (void*) &P00,                  // Index  0  PORT_00
    (void*) &P01,                  // Index  1  PORT_01
    (void*) &P02,                  // Index  2  PORT_02
    (void*) &P10,                  // Index  3  PORT_10
    (void*) &P11,                  // Index  4  PORT_11
    (void*) &P13,                  // Index  5  PORT_13
    (void*) &P14,                  // Index  6  PORT_14
    (void*) &P23,                  // Index  7  PORT_23
    (void*) &P32,                  // Index  8  PORT_32
    (void*) &P33,                  // Index  9  PORT_33
    (void*) &P34,                  // Index 10  PORT_34
    (void*) &P40,                  // Index 11  PORT_40
    (void*) &SCU                   // Index 12  SCU EIRQ configuration
};

#define  PORT_STOP_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"



/* PostBuild NumPorts Array */
#define  PORT_START_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

const uint8 Port_Prv_Pb_NumPorts_acu8[Port_Cfg_NrPbCfg_e] =
{
    13
};

#define  PORT_STOP_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"



/* PostBuild MaxPortPinId Array */
#define  PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

const uint16 Port_Prv_Pb_MaxPortPinId_acu16[Port_Cfg_NrPbCfg_e] =
{
    77
};

#define  PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"



/* PostBuild PortPinCfg Array */
// +-------+---------+--------+----------------+--------+-----+--------+
// | PinNr | PortIdx | BitMap | Characteristic | Data 0 | ... | Data x |
// +-------+---------+--------+----------------+--------+-----+--------+
//
//  PinNr:          Pin number in the hardware port
//  PortIdx:        Index for lookup table Port_Prv_Address_acpo contains base addresses
//  BitMap:         LSB Bit 0 -> 1 Characteristic data present
//                      Bit 1 -> One PinMode present    (Data 0 + Data 1)
//                      Bit 2 -> Second PinMode present (Data 2 + Data 3)
//                      ...
//  Characteristic: Only exists if port pin is direction changeable
//                  If no characteristic data exists Data 0 is at that position
//                  MSB                           LSB
//                  +---+---+---+---+---+---+---+---+
//                  | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//                  +---+---+---+---+---+---+---+---+
//                  |           |       |   | PullUp / PullDown / NoPull
//                  |           |       | Not used
//                  |           | Push Pull / Open Drain
//                  | SpeedGrade  (this is needed because IFX uses the PDR registert for hysteresis and driver strength depending on the direction)
//
//  Data x:         Different PinModes JDP: SSS Register content IFX: IOCR Register content
//
//  Example:        (const uint8[]) {2, 26, 0x07, 0x22, 0x00, 0x00, 0x19, 0x08}    Data Bitmap 00000111
//                                            |     |     |     |     |     |
//                                            |     |     |     |     |     +-->   SSS or IOCR -> for ex. GTM Mode
//                                            |     |     |     |     +-------->   See Port_JdpUc1.h and  Port_IfxUc1.h
//                                            |     |     |     |                  for PORT_PIN_MODE_<INPUT|OUTPUT>
//                                            |     |     |     +-------------->   SSS or IOCR -> for ex. GTM Mode
//                                            |     |     +-------------------->   See Port_JdpUc1.h and  Port_IfxUc1.h
//                                            |     |                              for PORT_PIN_MODE_<INPUT|OUTPUT>
//                                            |     +-------------------------->   Characteristic Byte
//                                            +-------------------------------->   BitMap

#define  PORT_START_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"
/* MR12 RULE 1.1, 18.5 VIOLATION: more than 2 levels of indirection and compound literals are needed her by design */
const uint8* const * const * const Port_Prv_Pb_PortPinCfg_cpcpcpcu8 = (const uint8* const * const [])
{
    // Port Pin configuration for PostBuild variant PortConfigSet_4Cyl
    (const uint8* const []) {
        //                  { Pin[, PortIdx, Bitmap, Data] }   Description
        /* MISRA RULE 1.1 VIOLATION: C99 language element compound literal has been used */
        /* PORT_00_00 */ (const uint8[]) {  0,  0, 0x00 },          // Index  0 (0x0)   Data Bitmap 00000000  "OilP2_I_D"
        /* PORT_00_01 */ (const uint8[]) {  1,  0, 0x00 },          // Index  1 (0x1)   Data Bitmap 00000000  "ThrVlv_O_T_B1_P00_1"
        /* PORT_00_02 */ (const uint8[]) {  2,  0, 0x00 },          // Index  2 (0x2)   Data Bitmap 00000000  "DIR_ThrVlv_O_T_B1"
        /* PORT_00_03 */ (const uint8[]) {  3,  0, 0x00 },          // Index  3 (0x3)   Data Bitmap 00000000  "DIS_ThrVlv_O_T_B1"
        /* PORT_00_04 */ (const uint8[]) {  4,  0, 0x00 },          // Index  4 (0x4)   Data Bitmap 00000000  "CRCMNSWT_I_D"
        /* PORT_00_04 */ (const uint8[]) {  4,  0, 0x00 },          // Index  5 (0x5)   Data Bitmap 00000000  "KnDet_MeasWinCtl_Chl0_P00_4"
        /* PORT_00_08 */ (const uint8[]) {  8,  0, 0x00 },          // Index  6 (0x6)   Data Bitmap 00000000  "ClthIntrLck_I_D"
        /* PORT_00_08 */ (const uint8[]) {  8,  0, 0x00 },          // Index  7 (0x7)   Data Bitmap 00000000  "Stm_LockSignal"
        /* PORT_00_12 */ (const uint8[]) { 12,  0, 0x03, 0x18, 0x00, 0x00 }, // Index  8 (0x8)   Data Bitmap 00000011  "HEGO_adS2B1BiDirRi"
        /* PORT_00_14 */ (const uint8[]) { 14,  0, 0x00 },          // Index  9 (0x9)   Data Bitmap 00000000  "T50Rx_I_D"
        /* PORT_00_15 */ (const uint8[]) { 15,  0, 0x00 },          // Index 10 (0xA)   Data Bitmap 00000000  "rba_IoExtCj135_Clock_P00_15"
        /* PORT_01_05 */ (const uint8[]) {  5,  1, 0x00 },          // Index 11 (0xB)   Data Bitmap 00000000  "SPI3_MRST3"
        /* PORT_01_06 */ (const uint8[]) {  6,  1, 0x00 },          // Index 12 (0xC)   Data Bitmap 00000000  "SPI3_MTSR3"
        /* PORT_01_07 */ (const uint8[]) {  7,  1, 0x00 },          // Index 13 (0xD)   Data Bitmap 00000000  "SPI3_SCLK3"
        /* PORT_02_01 */ (const uint8[]) {  1,  2, 0x00 },          // Index 14 (0xE)   Data Bitmap 00000000  "SPI3_SLSO2"
        /* PORT_02_02 */ (const uint8[]) {  2,  2, 0x00 },          // Index 15 (0xF)   Data Bitmap 00000000  "CAN2_Tx"
        /* PORT_02_03 */ (const uint8[]) {  3,  2, 0x00 },          // Index 16 (0x10)  Data Bitmap 00000000  "CAN2_Rx"
        /* PORT_02_04 */ (const uint8[]) {  4,  2, 0x00 },          // Index 17 (0x11)  Data Bitmap 00000000  "SPI3_SLSO0"
        /* PORT_02_07 */ (const uint8[]) {  7,  2, 0x00 },          // Index 18 (0x12)  Data Bitmap 00000000  "E_F_HFM1"
        /* PORT_02_09 */ (const uint8[]) {  9,  2, 0x00 },          // Index 19 (0x13)  Data Bitmap 00000000  "CAN1_Tx"
        /* PORT_02_10 */ (const uint8[]) { 10,  2, 0x00 },          // Index 20 (0x14)  Data Bitmap 00000000  "CAN1_Rx"
        /* PORT_02_12 */ (const uint8[]) { 12,  2, 0x00 },          // Index 21 (0x15)  Data Bitmap 00000000  "SPI3_SLSO5"
        /* PORT_02_13 */ (const uint8[]) { 13,  2, 0x00 },          // Index 22 (0x16)  Data Bitmap 00000000  "SPI3_SLSO7"
        /* PORT_02_15 */ (const uint8[]) { 15,  2, 0x00 },          // Index 23 (0x17)  Data Bitmap 00000000  "SPI3_SLSO6"
        /* PORT_10_07 */ (const uint8[]) {  7,  3, 0x00 },          // Index 24 (0x18)  Data Bitmap 00000000  "IgnH_Chl01_P10_7"
        /* PORT_10_08 */ (const uint8[]) {  8,  3, 0x00 },          // Index 25 (0x19)  Data Bitmap 00000000  "RST5_IN_DIO"
        /* PORT_10_08 */ (const uint8[]) {  8,  3, 0x00 },          // Index 26 (0x1A)  Data Bitmap 00000000  "RST5_IN_GTM"
        /* PORT_10_10 */ (const uint8[]) { 10,  3, 0x00 },          // Index 27 (0x1B)  Data Bitmap 00000000  "E_P_NWGE"
        /* PORT_10_10 */ (const uint8[]) { 10,  3, 0x00 },          // Index 28 (0x1C)  Data Bitmap 00000000  "EpmCaSI1_I_D"
        /* PORT_10_14 */ (const uint8[]) { 14,  3, 0x00 },          // Index 29 (0x1D)  Data Bitmap 00000000  "IgnH_Chl00_P10_14"
        /* PORT_11_00 */ (const uint8[]) {  0,  4, 0x00 },          // Index 30 (0x1E)  Data Bitmap 00000000  "TrbCh_O_T_B1_P11_0"
        /* PORT_11_04 */ (const uint8[]) {  4,  4, 0x00 },          // Index 31 (0x1F)  Data Bitmap 00000000  "Clth_I_D"
        /* PORT_11_05 */ (const uint8[]) {  5,  4, 0x00 },          // Index 32 (0x20)  Data Bitmap 00000000  "Gpta_GetTog"
        /* PORT_11_13 */ (const uint8[]) { 13,  4, 0x00 },          // Index 33 (0x21)  Data Bitmap 00000000  "DIS_TrbCh_O_T_B1"
        /* PORT_13_00 */ (const uint8[]) {  0,  5, 0x00 },          // Index 34 (0x22)  Data Bitmap 00000000  "MSC0_CLK_N"
        /* PORT_13_01 */ (const uint8[]) {  1,  5, 0x00 },          // Index 35 (0x23)  Data Bitmap 00000000  "MSC0_CLK_P"
        /* PORT_13_02 */ (const uint8[]) {  2,  5, 0x00 },          // Index 36 (0x24)  Data Bitmap 00000000  "MSC0_DATA_N"
        /* PORT_13_03 */ (const uint8[]) {  3,  5, 0x00 },          // Index 37 (0x25)  Data Bitmap 00000000  "MSC0_DATA_P"
        /* PORT_13_04 */ (const uint8[]) {  4,  5, 0x00 },          // Index 38 (0x26)  Data Bitmap 00000000  "MSC2_CLK_N"
        /* PORT_13_05 */ (const uint8[]) {  5,  5, 0x00 },          // Index 39 (0x27)  Data Bitmap 00000000  "MSC2_CLK_P"
        /* PORT_13_06 */ (const uint8[]) {  6,  5, 0x00 },          // Index 40 (0x28)  Data Bitmap 00000000  "MSC2_DATA_N"
        /* PORT_13_07 */ (const uint8[]) {  7,  5, 0x00 },          // Index 41 (0x29)  Data Bitmap 00000000  "MSC2_DATA_P"
        /* PORT_13_12 */ (const uint8[]) { 12,  5, 0x00 },          // Index 42 (0x2A)  Data Bitmap 00000000  "E_P_KWDG1"
        /* PORT_14_03 */ (const uint8[]) {  3,  6, 0x00 },          // Index 43 (0x2B)  Data Bitmap 00000000  "MSC0_SDI"
        /* PORT_14_06 */ (const uint8[]) {  6,  6, 0x00 },          // Index 44 (0x2C)  Data Bitmap 00000000  "IgnH_Chl02_P14_6"
        /* PORT_14_07 */ (const uint8[]) {  7,  6, 0x00 },          // Index 45 (0x2D)  Data Bitmap 00000000  "DIR_TrbCh_O_T_B1"
        /* PORT_14_09 */ (const uint8[]) {  9,  6, 0x00 },          // Index 46 (0x2E)  Data Bitmap 00000000  "MSC0_EN11"
        /* PORT_14_10 */ (const uint8[]) { 10,  6, 0x00 },          // Index 47 (0x2F)  Data Bitmap 00000000  "MSC0_EN00"
        /* PORT_14_12 */ (const uint8[]) { 12,  6, 0x00 },          // Index 48 (0x30)  Data Bitmap 00000000  "MSC2_SDI"
        /* PORT_14_13 */ (const uint8[]) { 13,  6, 0x00 },          // Index 49 (0x31)  Data Bitmap 00000000  "MSC2_EN11"
        /* PORT_14_14 */ (const uint8[]) { 14,  6, 0x00 },          // Index 50 (0x32)  Data Bitmap 00000000  "MSC2_EN00"
        /* PORT_14_15 */ (const uint8[]) { 15,  6, 0x00 },          // Index 51 (0x33)  Data Bitmap 00000000  "IgnH_Chl03_P14_15"
        /* PORT_23_01 */ (const uint8[]) {  1,  7, 0x00 },          // Index 52 (0x34)  Data Bitmap 00000000  "GTM_ECLK0"
        /* PORT_32_02 */ (const uint8[]) {  2,  8, 0x00 },          // Index 53 (0x35)  Data Bitmap 00000000  "MfH_Msv0Chl1_P32_2"
        /* PORT_32_03 */ (const uint8[]) {  3,  8, 0x00 },          // Index 54 (0x36)  Data Bitmap 00000000  "E_F_FETH"
        /* PORT_32_04 */ (const uint8[]) {  4,  8, 0x00 },          // Index 55 (0x37)  Data Bitmap 00000000  "MfH_Msv0Chl0_P32_4"
        /* PORT_32_05 */ (const uint8[]) {  5,  8, 0x00 },          // Index 56 (0x38)  Data Bitmap 00000000  "InjHGdi_Chl03_P32_5"
        /* PORT_33_01 */ (const uint8[]) {  1,  9, 0x00 },          // Index 57 (0x39)  Data Bitmap 00000000  "KnDet_MeasWinCtl_Chl1_P33_1"
        /* PORT_33_02 */ (const uint8[]) {  2,  9, 0x00 },          // Index 58 (0x3A)  Data Bitmap 00000000  "rba_IoExtCj135_HtrCtrl"
        /* PORT_33_02 */ (const uint8[]) {  2,  9, 0x03, 0x32, 0x00, 0x00 }, // Index 59 (0x3B)  Data Bitmap 00000011  "rba_IoExtCj135_Isr_Toggle_Pin"
        /* PORT_33_03 */ (const uint8[]) {  3,  9, 0x00 },          // Index 60 (0x3C)  Data Bitmap 00000000  "InjHGdi_Chl01_P33_3"
        /* PORT_33_05 */ (const uint8[]) {  5,  9, 0x00 },          // Index 61 (0x3D)  Data Bitmap 00000000  "InjHGdi_Chl00_P33_5"
        /* PORT_33_06 */ (const uint8[]) {  6,  9, 0x00 },          // Index 62 (0x3E)  Data Bitmap 00000000  "InjHGdi_Chl02_P33_6"
        /* PORT_33_08 */ (const uint8[]) {  8,  9, 0x00 },          // Index 63 (0x3F)  Data Bitmap 00000000  "SMU_ErrorPin"
        /* PORT_33_10 */ (const uint8[]) { 10,  9, 0x00 },          // Index 64 (0x40)  Data Bitmap 00000000  "SPI4_SLSO0"
        /* PORT_33_11 */ (const uint8[]) { 11,  9, 0x00 },          // Index 65 (0x41)  Data Bitmap 00000000  "SPI4_SCLK4"
        /* PORT_33_12 */ (const uint8[]) { 12,  9, 0x00 },          // Index 66 (0x42)  Data Bitmap 00000000  "SPI4_MTSR4"
        /* PORT_33_13 */ (const uint8[]) { 13,  9, 0x00 },          // Index 67 (0x43)  Data Bitmap 00000000  "SPI4_MRST4"
        /* PORT_33_14 */ (const uint8[]) { 14,  9, 0x00 },          // Index 68 (0x44)  Data Bitmap 00000000  "Stm_StartSignal"
        /* PORT_33_15 */ (const uint8[]) { 15,  9, 0x00 },          // Index 69 (0x45)  Data Bitmap 00000000  "GbxNPos_I_P"
        /* PORT_34_04 */ (const uint8[]) {  4, 10, 0x00 },          // Index 70 (0x46)  Data Bitmap 00000000  "Fsc0_PinInt"
        /* PORT_40_01 */ (const uint8[]) {  1, 11, 0x00 },          // Index 71 (0x47)  Data Bitmap 00000000  "I_A_RAILPS_P40_1"
        /* PORT_40_02 */ (const uint8[]) {  2, 11, 0x00 },          // Index 72 (0x48)  Data Bitmap 00000000  "I_A_IP2_P40_2"
        /* PORT_40_03 */ (const uint8[]) {  3, 11, 0x00 },          // Index 73 (0x49)  Data Bitmap 00000000  "E_A_KND_P40_3"
        /* PORT_40_04 */ (const uint8[]) {  4, 11, 0x00 },          // Index 74 (0x4A)  Data Bitmap 00000000  "E_A_LDF_P40_4"
        /* PORT_40_05 */ (const uint8[]) {  5, 11, 0x00 },          // Index 75 (0x4B)  Data Bitmap 00000000  "I_A_IP1_P40_5"
        /* PORT_40_12 */ (const uint8[]) { 12, 11, 0x00 },          // Index 76 (0x4C)  Data Bitmap 00000000  "E_A_WG_P40_12"
        /* PORT_40_14 */ (const uint8[]) { 14, 11, 0x00 }           // Index 77 (0x4D)  Data Bitmap 00000000  "E_A_DSBKV_P40_14
    }
};

#define  PORT_STOP_SEC_NORMAL_CONST_32
#include "Port_Cfg_MemMap.h"


/* PostBuild Init Config Array */
#define PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"
/* MR12 RULE 1.1, 1.2, 9.2 VIOLATION: compound literals are needed her by design. Language extension will be changed if a compiler dose not support this language extension (the error 9.2 is a tool QAC error)*/
const Port_Prv_RegInitCfg_tst* const * const Port_Prv_Pb_RegInitCfg_cpcpcst = (const Port_Prv_RegInitCfg_tst* const [])
{
    // Register init configuration for PostBuild variant PortConfigSet_4Cyl
    (const Port_Prv_RegInitCfg_tst []) {
        {
            0,       // Base Address index of PORT_00
            0x00B7,  // Bitmap of used registers 00000000 10110111
            (const uint32[]) {     // SFR register value array:
                0x00000008uL,           // OMSR                  00000000 00000000 00000000 00001000 b
                0x3331111BuL,           // PDR0                  00110011 00110001 00010001 00011011 b
                0x31303331uL,           // PDR1                  00110001 00110000 00110011 00110001 b
                0x80808800uL,           // IOCR0                 10000000 10000000 10001000 00000000 b
                0x10101088uL,           // IOCR4                 00010000 00010000 00010000 10001000 b
                0x88001000uL            // IOCR12                10001000 00000000 00010000 00000000 b
            }
        },
        {
            1,       // Base Address index of PORT_01
            0x0022,  // Bitmap of used registers 00000000 00100010
            (const uint32[]) {     // SFR register value array:
                0x00933333uL,           // PDR0                  00000000 10010011 00110011 00110011 b
                0xA0A00010uL            // IOCR4                 10100000 10100000 00000000 00010000 b
            }
        },
        {
            2,       // Base Address index of PORT_02
            0x00F7,  // Bitmap of used registers 00000000 11110111
            (const uint32[]) {     // SFR register value array:
                0x0000B012uL,           // OMSR                  00000000 00000000 10110000 00010010 b
                0x33329303uL,           // PDR0                  00110011 00110010 10010011 00000011 b
                0x23003913uL,           // PDR1                  00100011 00000000 00111001 00010011 b
                0x00A89810uL,           // IOCR0                 00000000 10101000 10011000 00010000 b
                0x00101098uL,           // IOCR4                 00000000 00010000 00010000 10011000 b
                0x1000A810uL,           // IOCR8                 00010000 00000000 10101000 00010000 b
                0x90109090uL            // IOCR12                10010000 00010000 10010000 10010000 b
            }
        },
        {
            3,       // Base Address index of PORT_10
            0x00E6,  // Bitmap of used registers 00000000 11100110
            (const uint32[]) {     // SFR register value array:
                0x13333333uL,           // PDR0                  00010011 00110011 00110011 00110011 b
                0x31333139uL,           // PDR1                  00110001 00110011 00110001 00111001 b
                0x88101010uL,           // IOCR4                 10001000 00010000 00010000 00010000 b
                0x10001000uL,           // IOCR8                 00010000 00000000 00010000 00000000 b
                0x10881010uL            // IOCR12                00010000 10001000 00010000 00010000 b
            }
        },
        {
            4,       // Base Address index of PORT_11
            0x00B7,  // Bitmap of used registers 00000000 10110111
            (const uint32[]) {     // SFR register value array:
                0x00002000uL,           // OMSR                  00000000 00000000 00100000 00000000 b
                0x33133333uL,           // PDR0                  00110011 00010011 00110011 00110011 b
                0x33133333uL,           // PDR1                  00110011 00010011 00110011 00110011 b
                0x10101088uL,           // IOCR0                 00010000 00010000 00010000 10001000 b
                0x10100000uL,           // IOCR4                 00010000 00010000 00000000 00000000 b
                0x10108010uL            // IOCR12                00010000 00010000 10000000 00010000 b
            }
        },
        {
            5,       // Base Address index of PORT_13
            0x00B6,  // Bitmap of used registers 00000000 10110110
            (const uint32[]) {     // SFR register value array:
                0x04040404uL,           // PDR0                  00000100 00000100 00000100 00000100 b
                0x33313333uL,           // PDR1                  00110011 00110001 00110011 00110011 b
                0xA8A8A8A8uL,           // IOCR0                 10101000 10101000 10101000 10101000 b
                0xA8A8A8A8uL,           // IOCR4                 10101000 10101000 10101000 10101000 b
                0x10101000uL            // IOCR12                00010000 00010000 00010000 00000000 b
            }
        },
        {
            6,       // Base Address index of PORT_14
            0x00F7,  // Bitmap of used registers 00000000 11110111
            (const uint32[]) {     // SFR register value array:
                0x00006600uL,           // OMSR                  00000000 00000000 01100110 00000000 b
                0x13339333uL,           // PDR0                  00010011 00110011 10010011 00110011 b
                0x11193113uL,           // PDR1                  00010001 00011001 00110001 00010011 b
                0x00101010uL,           // IOCR0                 00000000 00010000 00010000 00010000 b
                0x80881010uL,           // IOCR4                 10000000 10001000 00010000 00010000 b
                0x10989810uL,           // IOCR8                 00010000 10011000 10011000 00010000 b
                0x88A0A000uL            // IOCR12                10001000 10100000 10100000 00000000 b
            }
        },
        {
            7,       // Base Address index of PORT_23
            0x0010,  // Bitmap of used registers 00000000 00010000
            (const uint32[]) {     // SFR register value array:
                0x1010A010uL            // IOCR0                 00010000 00010000 10100000 00010000 b
            }
        },
        {
            8,       // Base Address index of PORT_32
            0x0032,  // Bitmap of used registers 00000000 00110010
            (const uint32[]) {     // SFR register value array:
                0x33131133uL,           // PDR0                  00110011 00010011 00010001 00110011 b
                0x00881010uL,           // IOCR0                 00000000 10001000 00010000 00010000 b
                0x10108888uL            // IOCR4                 00010000 00010000 10001000 10001000 b
            }
        },
        {
            9,       // Base Address index of PORT_33
            0x00F7,  // Bitmap of used registers 00000000 11110111
            (const uint32[]) {     // SFR register value array:
                0x00000500uL,           // OMSR                  00000000 00000000 00000101 00000000 b
                0x31131113uL,           // PDR0                  00110001 00010011 00010001 00010011 b
                0x11B00230uL,           // PDR1                  00010001 10110000 00000010 00110000 b
                0x88808810uL,           // IOCR0                 10001000 10000000 10001000 00010000 b
                0x10888810uL,           // IOCR4                 00010000 10001000 10001000 00010000 b
                0x98981080uL,           // IOCR8                 10011000 10011000 00010000 10000000 b
                0x00100098uL            // IOCR12                00000000 00010000 00000000 10011000 b
            }
        },
        {
            10,      // Base Address index of PORT_34
            0x0002,  // Bitmap of used registers 00000000 00000010
            (const uint32[]) {     // SFR register value array:
                0x33313333uL            // PDR0                  00110011 00110001 00110011 00110011 b
            }
        },
        {
            11,      // Base Address index of PORT_40
            0x00B0,  // Bitmap of used registers 00000000 10110000
            (const uint32[]) {     // SFR register value array:
                0x00000010uL,           // IOCR0                 00000000 00000000 00000000 00010000 b
                0x10100000uL,           // IOCR4                 00010000 00010000 00000000 00000000 b
                0x10001000uL            // IOCR12                00010000 00000000 00010000 00000000 b
            }
        },
        {
            12,      // Base Address index of External Interrupt Request configuration
            0x2200,  // Bitmap of used registers 00100010 00000000
            (const uint32[]) {     // SFR register value array:
                0x09200000uL,           // EICR0                 00001001 00100000 00000000 00000000 b
                0x00004002uL            // IGCR0                 00000000 00000000 01000000 00000010 b
            }
        }
    }
};

#define PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"



/* PostBuild ConfigSet Container */
#define  PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"

const Port_ConfigType PortConfigSet_4Cyl = Port_Cfg_PortConfigSet_4Cyl_e;

#define  PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#include "Port_Cfg_MemMap.h"



/* Port Extra feature Code */
#include "rba_SyC_PowerUnderVoltage.h"

#define PORT_START_SEC_FAST_CONST_32
#include "Port_Cfg_MemMap.h"

static void (* const Port_Prv_EIRQcallback_aacpfct[Port_Cfg_NrPbCfg_e][8])(void) =
{
    // External Interrupt Request table for Callbacks of PostBuild variant PortConfigSet_4Cyl
    {
        NULL_PTR,
        &rba_SyC_PowerUnderVoltage_Isr,  // EIRQ1: Callback for PORT_10_08 on FALL
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR
    }
};

#define PORT_STOP_SEC_FAST_CONST_32
#include "Port_Cfg_MemMap.h"

#define  PORT_START_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"

/* ISR wrapper for SCUERU0-3 */
void Port_Prv_EIRQ_Isr(void)
{
    uint8_least  idxINTF_qu8;
    uint32       maskINTF_u32;
    /* Loop over INTF0-7 bits in EIFR register (External Input Flag Register) */
    for (idxINTF_qu8 = 0uL; idxINTF_qu8 <= 7uL; idxINTF_qu8++)
    {
        maskINTF_u32 = 1uL << idxINTF_qu8;
        // Check for pending IRQ (INTFx bit is set in EIFR)
        if ((SCU.EIFR & maskINTF_u32) != 0uL)
        {
            // Acknowledge IRQ (Set FCx bit in FMR (Flag Modification Register))
            maskINTF_u32 = maskINTF_u32 << 16uL;  // Shift mask by 16 bits to Clear Flag position
            Mcu_Rb_ResetEndInit();
            SCU.FMR = maskINTF_u32;
            Mcu_Rb_SetEndInit();
            // Start callback function
            if (Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxINTF_qu8] != NULL_PTR)
            {
                (void)(*Port_Prv_EIRQcallback_aacpfct[Port_Prv_PbCfg_en][idxINTF_qu8])();
            }
        }
    }
}

#define  PORT_STOP_SEC_FAST_CODE
#include "Port_Cfg_MemMap.h"


/* Direction Changeable Signals Workaround data */

#define  PORT_START_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

const uint8 Port_Prv_DirChgInit [1][2] =
{
    {
        0,   // HEGO_adS2B1BiDirRi
        0,   // rba_IoExtCj135_Isr_Toggle_Pin
    },
};

#define  PORT_STOP_SEC_NORMAL_CONST_8
#include "Port_Cfg_MemMap.h"

#define PORT_START_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"

uint8 Port_Prv_DirChg[2];

#define  PORT_STOP_SEC_NORMAL_RAM_CLEARED_8
#include "Port_Cfg_MemMap.h"


#define  PORT_START_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"

const Port_PinType Port_Prv_DirChgShortnameLookup_auo[2] =
{
    PortConf_PortPin_HEGO_adS2B1BiDirRi,
    PortConf_PortPin_rba_IoExtCj135_Isr_Toggle_Pin
};

#define  PORT_STOP_SEC_NORMAL_CONST_16
#include "Port_Cfg_MemMap.h"



/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
