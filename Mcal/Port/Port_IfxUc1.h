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

#ifndef PORT_IFXUC1_H_
#define PORT_IFXUC1_H_

/*-------------------------------------------------------------------------------------------------------------------*
 * Types
 *-------------------------------------------------------------------------------------------------------------------*/

/* Bitmap Index for register access
 * (Note: This section must be in sync with all other IFX_SFR_REGISTER sections) */
#define PORT_REG_IDX_OMSR                            0u
#define PORT_REG_IDX_PDR0                            1u  // ENDINIT protected
#define PORT_REG_IDX_PDR1                            2u  // ENDINIT protected
#define PORT_REG_IDX_ESR                             3u  // ENDINIT protected
#define PORT_REG_IDX_IOCR0                           4u
#define PORT_REG_IDX_IOCR4                           5u
#define PORT_REG_IDX_IOCR8                           6u
#define PORT_REG_IDX_IOCR12                          7u
#define PORT_REG_IDX_PDISC                           8u
#define PORT_REG_IDX_EICR0                           9u
#define PORT_REG_IDX_EICR1                          10u
#define PORT_REG_IDX_EICR2                          11u
#define PORT_REG_IDX_EICR3                          12u
#define PORT_REG_IDX_IGCR0                          13u
/* Current EIRQ implementation only uses IGCR0 and SCUERU0 interrupt source: */
// #define PORT_REG_IDX_IGCR1                          14
// #define PORT_REG_IDX_IGCR2                          15
// #define PORT_REG_IDX_IGCR3                          16

#define PORT_REG_IDX_MAX                            14u  // One more than last index

/* Offsets for register access */
#define PORT_REG_OFS_OMSR                           0x090
#define PORT_REG_OFS_PDR0                           0x040
#define PORT_REG_OFS_PDR1                           0x044
#define PORT_REG_OFS_ESR                            0x050
#define PORT_REG_OFS_IOCR0                          0x010
#define PORT_REG_OFS_IOCR4                          0x014
#define PORT_REG_OFS_IOCR8                          0x018
#define PORT_REG_OFS_IOCR12                         0x01C
#define PORT_REG_OFS_PDISC                          0x060
#define PORT_REG_OFS_EICR0                          ((uint32)&SCU.EICR0 -   (uint32)&SCU)
#define PORT_REG_OFS_EICR1                          ((uint32)&SCU.EICR1 -   (uint32)&SCU)
#define PORT_REG_OFS_EICR2                          ((uint32)&SCU.EICR2 -   (uint32)&SCU)
#define PORT_REG_OFS_EICR3                          ((uint32)&SCU.EICR3 -   (uint32)&SCU)
#define PORT_REG_OFS_IGCR0                          ((uint32)&SCU.IGCR[0] - (uint32)&SCU)
#define PORT_REG_OFS_IGCR1                          ((uint32)&SCU.IGCR[1] - (uint32)&SCU)
#define PORT_REG_OFS_IGCR2                          ((uint32)&SCU.IGCR[2] - (uint32)&SCU)
#define PORT_REG_OFS_IGCR3                          ((uint32)&SCU.IGCR[3] - (uint32)&SCU)

/* Offsets for PortPin data access */
#define PORT_PIN_DATA_PIN                           0u
#define PORT_PIN_DATA_PORT_IDX                      1u
#define PORT_PIN_DATA_BITMAP                        2u
#define PORT_PIN_DATA_CHARACTERISTIC                3u   // Available if bit PORT_PIN_IDX_CHARACTERISTIC is set in PORT_PIN_DATA_BITMAP
// Position of further bytes is not fix (depends on availability of Characteristic byte)
// #define PORT_PIN_DATA_MUX_ARRAY                  X   // Available if bit PORT_PIN_IDX_MUX_ARRAY is set in PORT_PIN_DATA_BITMAP

/* Bitmap Index for PortPin extra data access */
#define PORT_PIN_IDX_CHARACTERISTIC                 0u
#define PORT_PIN_IDX_MUX_ARRAY                      1u
#define PORT_PIN_IDX_MUX_MAX                        7u
// Note 1; The data bitmap is large enough to indicate up to 7 Modes (0-6)
// Note 2: Adjacent to each pin mode byte is another byte storing the Mux setting

/* Port Pin Mode defines */
// (Note: This section must be in sync with all other IFX_MODE sections)
//        (Needs to be synchronous to %portPinMode_h in Port_IfxDev.pm)
#define PORT_PIN_MODE_OUTPUT_DIO                    0u
#define PORT_PIN_MODE_OUTPUT_ALT1                   1u
#define PORT_PIN_MODE_OUTPUT_ALT2                   2u
#define PORT_PIN_MODE_OUTPUT_ALT3                   3u
#define PORT_PIN_MODE_OUTPUT_ALT4                   4u
#define PORT_PIN_MODE_OUTPUT_ALT5                   5u
#define PORT_PIN_MODE_OUTPUT_ALT6                   6u
#define PORT_PIN_MODE_OUTPUT_ALT7                   7u

#define PORT_PIN_MODE_LOOKUP_OUTPUT                 7u

#define PORT_PIN_MODE_OUTPUT_ADC                    8u
#define PORT_PIN_MODE_OUTPUT_ASC                    9u
#define PORT_PIN_MODE_OUTPUT_CAN                   10u
#define PORT_PIN_MODE_OUTPUT_DIGRF                 11u
#define PORT_PIN_MODE_OUTPUT_DSADC                 12u
// #define PORT_PIN_MODE_OUTPUT_EMM                                     // Only for JDP
#define PORT_PIN_MODE_OUTPUT_ERAY                  13u
#define PORT_PIN_MODE_OUTPUT_ETH                   14u
#define PORT_PIN_MODE_OUTPUT_EXTCLK                15u
#define PORT_PIN_MODE_OUTPUT_GTM                   16u
#define PORT_PIN_MODE_OUTPUT_I2C                   17u
#define PORT_PIN_MODE_OUTPUT_MSC                   18u
#define PORT_PIN_MODE_OUTPUT_PSI                   19u
#define PORT_PIN_MODE_OUTPUT_SCU                   20u
#define PORT_PIN_MODE_OUTPUT_SENT                  21u
#define PORT_PIN_MODE_OUTPUT_SPI                   22u

#define PORT_PIN_MODE_MAX_OUTPUT                   22u

#define PORT_PIN_MODE_INPUT_ADC                    23u
#define PORT_PIN_MODE_INPUT_ASC                    24u                   // Has also to be used for LIN pins
#define PORT_PIN_MODE_INPUT_CAN                    25u
#define PORT_PIN_MODE_INPUT_DIGRF                  26u
#define PORT_PIN_MODE_INPUT_DIO                    27u
#define PORT_PIN_MODE_INPUT_DSADC                  28u
#define PORT_PIN_MODE_INPUT_ERAY                   29u
#define PORT_PIN_MODE_INPUT_ETH                    30u
#define PORT_PIN_MODE_INPUT_GTM                    31u
#define PORT_PIN_MODE_INPUT_I2C                    32u
#define PORT_PIN_MODE_INPUT_MSC                    33u
#define PORT_PIN_MODE_INPUT_PSI                    34u
#define PORT_PIN_MODE_INPUT_SCU                    35u
#define PORT_PIN_MODE_INPUT_SENT                   36u
#define PORT_PIN_MODE_INPUT_SPI                    37u

/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 OUT;                 // [0xF003A000] : Port 00 Output Register
    volatile uint32 OMR;                 // [0xF003A004] : Port 00 Output Modification Register
    volatile uint32 ID;                  // [0xF003A008] : Identification Register
    volatile uint32 RESERVED0[1];        // [0xF003A00C...0xF003A00F] : reserved space
    volatile uint32 IOCR[4];             // [0xF003A010...0xF003A01F] : Port 00 Input/Output Control Register 0/4/8/12
    volatile uint32 RESERVED1[1];        // [0xF003A020...0xF003A023] : reserved space
    volatile uint32 IN;                  // [0xF003A024] : Port 00 Input Register
    volatile uint32 RESERVED2[6];        // [0xF003A028...0xF003A03F] : reserved space
    volatile uint32 PDR0;                // [0xF003A040] : Port 00 Pad Driver Mode 0 Register
    volatile uint32 PDR1;                // [0xF003A044] : Port 00 Pad Driver Mode 1 Register
    volatile uint32 RESERVED3[2];        // [0xF003A048...0xF003A04F] : reserved space
    volatile uint32 ESR;                 // [0xF003A050] : Port 00 Emergency Stop Register
    volatile uint32 RESERVED4[7];        // [0xF003A054...0xF003A06F] : reserved space
    volatile uint32 OMSR0;               // [0xF003A070] : Port 00 Output Modification Set Register 0
    volatile uint32 OMSR4;               // [0xF003A074] : Port 00 Output Modification Set Register 4
    volatile uint32 OMSR8;               // [0xF003A078] : Port 00 Output Modification Set Register 8
    volatile uint32 OMSR12;              // [0xF003A07C] : Port 00 Output Modification Set Register 12
    volatile uint32 OMCR0;               // [0xF003A080] : Port 00 Output Modification Clear Register 0
    volatile uint32 OMCR4;               // [0xF003A084] : Port 00 Output Modification Clear Register 4
    volatile uint32 OMCR8;               // [0xF003A088] : Port 00 Output Modification Clear Register 8
    volatile uint32 OMCR12;              // [0xF003A08C] : Port 00 Output Modification Clear Register 12
    volatile uint32 OMSR;                // [0xF003A090] : Port 00 Output Modification Set Register
    volatile uint32 OMCR;                // [0xF003A094] : Port 00 Output Modification Clear Register
    volatile uint32 RESERVED5[24];       // [0xF003A098...0xF003A0F7] : reserved space
    volatile uint32 ACCEN1;              // [0xF003A0F8] : Port 00 Access Enable Register 1
    volatile uint32 ACCEN0;              // [0xF003A0FC] : Port 00 Access Enable Register 0
} Port_RegMap_t;

#endif
/* #endif PORT_IFXUC1_H_ */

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
