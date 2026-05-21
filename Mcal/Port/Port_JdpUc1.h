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

#ifndef PORT_JDPUC1_H_
#define PORT_JDPUC1_H_

/*-------------------------------------------------------------------------------------------------------------------*
 * Types
 *-------------------------------------------------------------------------------------------------------------------*/

/* Bitmap Index for register access
 * (Note: This section must be in sync with all other JDP_SFR_REGISTER sections) */
#define PORT_REG_IDX_MPGPDO                         0u
#define PORT_REG_IDX_MSCR0                          1u
#define PORT_REG_IDX_MSCR1                          2u
#define PORT_REG_IDX_MSCR2                          3u
#define PORT_REG_IDX_MSCR3                          4u
#define PORT_REG_IDX_MSCR4                          5u
#define PORT_REG_IDX_MSCR5                          6u
#define PORT_REG_IDX_MSCR6                          7u
#define PORT_REG_IDX_MSCR7                          8u
#define PORT_REG_IDX_MSCR8                          9u
#define PORT_REG_IDX_MSCR9                          10u
#define PORT_REG_IDX_MSCR10                         11u
#define PORT_REG_IDX_MSCR11                         12u
#define PORT_REG_IDX_MSCR12                         13u
#define PORT_REG_IDX_MSCR13                         14u
#define PORT_REG_IDX_MSCR14                         15u
#define PORT_REG_IDX_MSCR15                         16u
#define PORT_REG_IDX_IREER                          17u
#define PORT_REG_IDX_IFEER                          18u
#define PORT_REG_IDX_DIRSR                          19u
#define PORT_REG_IDX_DIRER                          20u

#define PORT_REG_IDX_MAX                            21u

/* Offsets for register access */
#define PORT_REG_OFS_IREER                          ((uint32)&SIUL2_PD.IREER0 - (uint32)&SIUL2_PD)
#define PORT_REG_OFS_IFEER                          ((uint32)&SIUL2_PD.IFEER0 - (uint32)&SIUL2_PD)
#define PORT_REG_OFS_DIRSR                          ((uint32)&SIUL2_PD.DIRSR0 - (uint32)&SIUL2_PD)
#define PORT_REG_OFS_DIRER                          ((uint32)&SIUL2_PD.DIRER0 - (uint32)&SIUL2_PD)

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
// (Note: This section must be in sync with all other JDP_MODE sections)
//        (Needs to be synchronous to %portPinMode_h in Port_JdpDev.pm)
#define PORT_PIN_MODE_OUTPUT_DIO                    0u
#define PORT_PIN_MODE_OUTPUT_ALT1                   1u
#define PORT_PIN_MODE_OUTPUT_ALT2                   2u
#define PORT_PIN_MODE_OUTPUT_ALT3                   3u
#define PORT_PIN_MODE_OUTPUT_ALT4                   4u
#define PORT_PIN_MODE_OUTPUT_ALT5                   5u
#define PORT_PIN_MODE_OUTPUT_ALT6                   6u
#define PORT_PIN_MODE_OUTPUT_ALT7                   7u
#define PORT_PIN_MODE_OUTPUT_ALT8                   8u
#define PORT_PIN_MODE_OUTPUT_ALT9                   9u
#define PORT_PIN_MODE_OUTPUT_ALT10                 10u
#define PORT_PIN_MODE_OUTPUT_ALT11                 11u
#define PORT_PIN_MODE_OUTPUT_ALT12                 12u
#define PORT_PIN_MODE_OUTPUT_ALT13                 13u
#define PORT_PIN_MODE_OUTPUT_ALT14                 14u
#define PORT_PIN_MODE_OUTPUT_ALT15                 15u

#define PORT_PIN_MODE_LOOKUP_OUTPUT                15u

#define PORT_PIN_MODE_OUTPUT_ADC                   16u
#define PORT_PIN_MODE_OUTPUT_ASC                   17u
#define PORT_PIN_MODE_OUTPUT_CAN                   18u
#define PORT_PIN_MODE_OUTPUT_DIGRF                 19u
#define PORT_PIN_MODE_OUTPUT_DSADC                 20u
#define PORT_PIN_MODE_OUTPUT_EMM                   21u              // Only for JDP
#define PORT_PIN_MODE_OUTPUT_ERAY                  22u
#define PORT_PIN_MODE_OUTPUT_ETH                   23u
#define PORT_PIN_MODE_OUTPUT_EXTCLK                24u
#define PORT_PIN_MODE_OUTPUT_GTM                   25u
#define PORT_PIN_MODE_OUTPUT_I2C                   26u
#define PORT_PIN_MODE_OUTPUT_MSC                   27u
#define PORT_PIN_MODE_OUTPUT_PSI                   28u
#define PORT_PIN_MODE_OUTPUT_SCU                   29u
#define PORT_PIN_MODE_OUTPUT_SENT                  30u
#define PORT_PIN_MODE_OUTPUT_SPI                   31u

#define PORT_PIN_MODE_MAX_OUTPUT                   31u

#define PORT_PIN_MODE_INPUT_ADC                    32u
#define PORT_PIN_MODE_INPUT_ASC                    33u              // Has also to be used for LIN pins
#define PORT_PIN_MODE_INPUT_CAN                    34u
#define PORT_PIN_MODE_INPUT_DIGRF                  35u
#define PORT_PIN_MODE_INPUT_DIO                    36u
#define PORT_PIN_MODE_INPUT_DSADC                  37u
#define PORT_PIN_MODE_INPUT_ERAY                   38u
#define PORT_PIN_MODE_INPUT_ETH                    39u
#define PORT_PIN_MODE_INPUT_GTM                    40u
#define PORT_PIN_MODE_INPUT_I2C                    41u
#define PORT_PIN_MODE_INPUT_MSC                    42u
#define PORT_PIN_MODE_INPUT_PSI                    43u
#define PORT_PIN_MODE_INPUT_SCU                    44u
#define PORT_PIN_MODE_INPUT_SENT                   45u
#define PORT_PIN_MODE_INPUT_SPI                    46u

#endif
/* #endif PORT_JDPUC1_H_ */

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
