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

 #ifndef RBA_ETH_IFX_DEV4B_H
 #define RBA_ETH_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_ETH_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module ETH on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF001D000] : Clock Control Register
    volatile uint32 ID;                                              //[0xF001D004] : Module Identification Register
    volatile uint32 GPCTL;                                           //[0xF001D008] : Input and Output Control Register
    volatile uint32 ACCEN[2];                                        //[0xF001D00C...0xF001D010] : Access Enable Register 0
    volatile uint32 KRST[2];                                         //[0xF001D014...0xF001D018] : Kernel Reset Register 0
    volatile uint32 KRSTCLR;                                         //[0xF001D01C] : Kernel Reset Status Clear Register
    volatile uint32 RESERVED0[1016];                                 //[0xF001D020...0xF001DFFF] : reserved space
    volatile uint32 MAC_CONFIGURATION;                               //[0xF001E000] : Register 0 - MAC Configuration Register
    volatile uint32 MAC_FRAME_FILTER;                                //[0xF001E004] : Register 1 - MAC Frame Filter
    volatile uint32 HASH_TABLE_HIGH;                                 //[0xF001E008] : Register 2 - Hash Table High Register
    volatile uint32 HASH_TABLE_LOW;                                  //[0xF001E00C] : Register 3 - Hash Table Low Register
    volatile uint32 GMII_ADDRESS;                                    //[0xF001E010] : Register 4 - GMII Address Register
    volatile uint32 GMII_DATA;                                       //[0xF001E014] : Register 5 - GMII Data Register
    volatile uint32 FLOW_CONTROL;                                    //[0xF001E018] : Register 6 - Flow Control Register
    volatile uint32 VLAN_TAG;                                        //[0xF001E01C] : Register 7 - VLAN Tag Register
    volatile uint32 VERSION;                                         //[0xF001E020] : Register 8 - Version Register
    volatile uint32 DEBUG;                                           //[0xF001E024] : Register 9 - Debug Register
    volatile uint32 REMOTE_WAKE_UP_FRAME_FILTER;                     //[0xF001E028] : Register 10 - Remote Wake-Up Frame Filter Register
    volatile uint32 PMT_CONTROL_STATUS;                              //[0xF001E02C] : Register 11 - PMT Control and Status Register
    volatile uint32 RESERVED1[2];                                    //[0xF001E030...0xF001E037] : reserved space
    volatile uint32 INTERRUPT_STATUS;                                //[0xF001E038] : Register 14 - Interrupt Register
    volatile uint32 INTERRUPT_MASK;                                  //[0xF001E03C] : Register 15 - Interrupt Mask Register
    volatile uint32 MAC_ADDRESS0_HIGH;                               //[0xF001E040] : Register 16 - MAC Address0 High Register
    volatile uint32 MAC_ADDRESS0_LOW;                                //[0xF001E044] : Register 17 - MAC Address0 Low Register
    volatile uint32 MAC_ADDRESS1_HIGH;                               //[0xF001E048] : Register 18 - MAC Address1 High Register
    volatile uint32 MAC_ADDRESS1_LOW;                                //[0xF001E04C] : Register 19 - MAC Address1 Low Register
    volatile uint32 MAC_ADDRESS2_HIGH;                               //[0xF001E050] : Register 20 - MAC Address2 High Register
    volatile uint32 MAC_ADDRESS2_LOW;                                //[0xF001E054] : Register 21 - MAC Address2 Low Register
    volatile uint32 MAC_ADDRESS3_HIGH;                               //[0xF001E058] : Register 22 - MAC Address3 High Register
    volatile uint32 MAC_ADDRESS3_LOW;                                //[0xF001E05C] : Register 23 - MAC Address3 Low Register
    volatile uint32 MAC_ADDRESS4_HIGH;                               //[0xF001E060] : Register 24 - MAC Address4 High Register
    volatile uint32 MAC_ADDRESS4_LOW;                                //[0xF001E064] : Register 25 - MAC Address4 Low Register
    volatile uint32 MAC_ADDRESS5_HIGH;                               //[0xF001E068] : Register 26 - MAC Address5 High Register
    volatile uint32 MAC_ADDRESS5_LOW;                                //[0xF001E06C] : Register 27 - MAC Address5 Low Register
    volatile uint32 MAC_ADDRESS6_HIGH;                               //[0xF001E070] : Register 28 - MAC Address6 High Register
    volatile uint32 MAC_ADDRESS6_LOW;                                //[0xF001E074] : Register 29 - MAC Address6 Low Register
    volatile uint32 MAC_ADDRESS7_HIGH;                               //[0xF001E078] : Register 30 - MAC Address7 High Register
    volatile uint32 MAC_ADDRESS7_LOW;                                //[0xF001E07C] : Register 31 - MAC Address7 Low Register
    volatile uint32 MAC_ADDRESS8_HIGH;                               //[0xF001E080] : Register 32 - MAC Address8 High Register
    volatile uint32 MAC_ADDRESS8_LOW;                                //[0xF001E084] : Register 33 - MAC Address8 Low Register
    volatile uint32 MAC_ADDRESS9_HIGH;                               //[0xF001E088] : Register 34 - MAC Address9 High Register
    volatile uint32 MAC_ADDRESS9_LOW;                                //[0xF001E08C] : Register 35 - MAC Address9 Low Register
    volatile uint32 MAC_ADDRESS10_HIGH;                              //[0xF001E090] : Register 36 - MAC Address10 High Register
    volatile uint32 MAC_ADDRESS10_LOW;                               //[0xF001E094] : Register 37 - MAC Address10 Low Register
    volatile uint32 MAC_ADDRESS11_HIGH;                              //[0xF001E098] : Register 38 - MAC Address11 High Register
    volatile uint32 MAC_ADDRESS11_LOW;                               //[0xF001E09C] : Register 39 - MAC Address1 Low Register
    volatile uint32 MAC_ADDRESS12_HIGH;                              //[0xF001E0A0] : Register 40 - MAC Address12 High Register
    volatile uint32 MAC_ADDRESS12_LOW;                               //[0xF001E0A4] : Register 41 - MAC Address12 Low Register
    volatile uint32 MAC_ADDRESS13_HIGH;                              //[0xF001E0A8] : Register 42 - MAC Address13 High Register
    volatile uint32 MAC_ADDRESS13_LOW;                               //[0xF001E0AC] : Register 43 - MAC Address13 Low Register
    volatile uint32 MAC_ADDRESS14_HIGH;                              //[0xF001E0B0] : Register 44 - MAC Address14 High Register
    volatile uint32 MAC_ADDRESS14_LOW;                               //[0xF001E0B4] : Register 45 - MAC Address14 Low Register
    volatile uint32 MAC_ADDRESS15_HIGH;                              //[0xF001E0B8] : Register 46 - MAC Address15 High Register
    volatile uint32 MAC_ADDRESS15_LOW;                               //[0xF001E0BC] : Register 47 - MAC Address15 Low Register
    volatile uint32 RESERVED2[16];                                   //[0xF001E0C0...0xF001E0FF] : reserved space
    volatile uint32 MMC_CONTROL;                                     //[0xF001E100] : Register 64 - MMC Control Register
    volatile uint32 MMC_RECEIVE_INTERRUPT;                           //[0xF001E104] : Register 65 - MMC Receive Interrupt Register
    volatile uint32 MMC_TRANSMIT_INTERRUPT;                          //[0xF001E108] : Register 66 - MMC Transmit Interrupt Register
    volatile uint32 MMC_RECEIVE_INTERRUPT_MASK;                      //[0xF001E10C] : -
    volatile uint32 MMC_TRANSMIT_INTERRUPT_MASK;                     //[0xF001E110] : Register 68 - MMC Transmit Interrupt Mask Register
    volatile uint32 TX_OCTET_COUNT_GOOD_BAD;                         //[0xF001E114] : Register 69 - Transmit Octet Count for Good and Bad Frames
    volatile uint32 TX_FRAME_COUNT_GOOD_BAD;                         //[0xF001E118] : Register 70 - Transmit Frame Count for Good and Bad Frames
    volatile uint32 TX_BROADCAST_FRAMES_GOOD;                        //[0xF001E11C] : Register 71 - Transmit Frame Count for Good Broadcast Frames
    volatile uint32 TX_MULTICAST_FRAMES_GOOD;                        //[0xF001E120] : Register 72 - Transmit Frame Count for Good Multicast Frames
    volatile uint32 TX_64OCTETS_FRAMES_GOOD_BAD;                     //[0xF001E124] : Register 73 - Transmit Octet Count for Good and Bad 64 Byte Frames
    volatile uint32 TX_65TO127OCTETS_FRAMES_GOOD_BAD;                //[0xF001E128] : Register 74 - Transmit Octet Count for Good and Bad 65 to 127 Bytes Frames
    volatile uint32 TX_128TO255OCTETS_FRAMES_GOOD_BAD;               //[0xF001E12C] : Register 75 - Transmit Octet Count for Good and Bad 128 to 255 Bytes Frames
    volatile uint32 TX_256TO511OCTETS_FRAMES_GOOD_BAD;               //[0xF001E130] : Register 76 - Transmit Octet Count for Good and Bad 256 to 511 Bytes Frames
    volatile uint32 TX_512TO1023OCTETS_FRAMES_GOOD_BAD;              //[0xF001E134] : Register 77 - Transmit Octet Count for Good and Bad 512 to 1023 Bytes Frames
    volatile uint32 TX_1024TOMAXOCTETS_FRAMES_GOOD_BAD;              //[0xF001E138] : Register 78 - Transmit Octet Count for Good and Bad 1024 to Maxsize Bytes Frames
    volatile uint32 TX_UNICAST_FRAMES_GOOD_BAD;                      //[0xF001E13C] : Register 79 - Transmit Frame Count for Good and Bad Unicast Frames
    volatile uint32 TX_MULTICAST_FRAMES_GOOD_BAD;                    //[0xF001E140] : Register 80 - Transmit Frame Count for Good and Bad Multicast Frames
    volatile uint32 TX_BROADCAST_FRAMES_GOOD_BAD;                    //[0xF001E144] : Register 81 - Transmit Frame Count for Good and Bad Broadcast Frames
    volatile uint32 TX_UNDERFLOW_ERROR_FRAMES;                       //[0xF001E148] : Register 82 - Transmit Frame Count for Underflow Error Frames
    volatile uint32 TX_SINGLE_COLLISION_GOOD_FRAMES;                 //[0xF001E14C] : Register 83 - Transmit Frame Count for Frames Transmitted after Single Collision
    volatile uint32 TX_MULTIPLE_COLLISION_GOOD_FRAMES;               //[0xF001E150] : Register 84 - Transmit Frame Count for Frames Transmitted after Multiple Collision
    volatile uint32 TX_DEFERRED_FRAMES;                              //[0xF001E154] : Register 85 - Transmit Frame Count for Deferred Frames
    volatile uint32 TX_LATE_COLLISION_FRAMES;                        //[0xF001E158] : Register 86 - Transmit Frame Count for Late Collision Error Frames
    volatile uint32 TX_EXCESSIVE_COLLISION_FRAMES;                   //[0xF001E15C] : Register 87 - Transmit Frame Count for Excessive Collision Error Frames
    volatile uint32 TX_CARRIER_ERROR_FRAMES;                         //[0xF001E160] : Register 88 - Transmit Frame Count for Carrier Sense Error Frames
    volatile uint32 TX_OCTET_COUNT_GOOD;                             //[0xF001E164] : Register 89 - Transmit Octet Count for Good Frames
    volatile uint32 TX_FRAME_COUNT_GOOD;                             //[0xF001E168] : Register 90 - Transmit Frame Count for Good Frames
    volatile uint32 TX_EXCESSIVE_DEFERRAL_ERROR;                     //[0xF001E16C] : Register 91 - Transmit Frame Count for Excessive Deferral Error Frames
    volatile uint32 TX_PAUSE_FRAMES;                                 //[0xF001E170] : Register 92 - Transmit Frame Count for Good PAUSE Frames
    volatile uint32 TX_VLAN_FRAMES_GOOD;                             //[0xF001E174] : Register 93 - Transmit Frame Count for Good VLAN Frames
    volatile uint32 TX_OSIZE_FRAMES_GOOD;                            //[0xF001E178] : Register 94 - Transmit Frame Count for Good Oversize Frames
    volatile uint32 RESERVED3[1];                                    //[0xF001E17C...0xF001E17F] : reserved space
    volatile uint32 RX_FRAMES_COUNT_GOOD_BAD;                        //[0xF001E180] : Register 96 - Receive Frame Count for Good and Bad Frames
    volatile uint32 RX_OCTET_COUNT_GOOD_BAD;                         //[0xF001E184] : Register 97 - Receive Octet Count for Good and Bad Frames
    volatile uint32 RX_OCTET_COUNT_GOOD;                             //[0xF001E188] : Register 98 - Receive Octet Count for Good Frames
    volatile uint32 RX_BROADCAST_FRAMES_GOOD;                        //[0xF001E18C] : Register 99 - Receive Frame Count for Good Broadcast Frames
    volatile uint32 RX_MULTICAST_FRAMES_GOOD;                        //[0xF001E190] : Register 100 - Receive Frame Count for Good Multicast Frames
    volatile uint32 RX_CRC_ERROR_FRAMES;                             //[0xF001E194] : Register 101 - Receive Frame Count for CRC Error Frames
    volatile uint32 RX_ALIGNMENT_ERROR_FRAMES;                       //[0xF001E198] : Register 102 - Receive Frame Count for Alignment Error Frames
    volatile uint32 RX_RUNT_ERROR_FRAMES;                            //[0xF001E19C] : Register 103 - Receive Frame Count for Runt Error Frames
    volatile uint32 RX_JABBER_ERROR_FRAMES;                          //[0xF001E1A0] : Register 104 - Receive Frame Count for Jabber Error Frames
    volatile uint32 RX_UNDERSIZE_FRAMES_GOOD;                        //[0xF001E1A4] : Register 105 - Receive Frame Count for Undersize Frames
    volatile uint32 RX_OVERSIZE_FRAMES_GOOD;                         //[0xF001E1A8] : Register 106 - Receive Frame Count for Oversize Frames
    volatile uint32 RX_64OCTETS_FRAMES_GOOD_BAD;                     //[0xF001E1AC] : Register 107 - Receive Frame Count for Good and Bad 64 Byte Frames
    volatile uint32 RX_65TO127OCTETS_FRAMES_GOOD_BAD;                //[0xF001E1B0] : Register 108 - Receive Frame Count for Good and Bad 65 to 127 Bytes Frames
    volatile uint32 RX_128TO255OCTETS_FRAMES_GOOD_BAD;               //[0xF001E1B4] : Register 109 - Receive Frame Count for Good and Bad 128 to 255 Bytes Frames
    volatile uint32 RX_256TO511OCTETS_FRAMES_GOOD_BAD;               //[0xF001E1B8] : Register 110 - Receive Frame Count for Good and Bad 256 to 511 Bytes Frames
    volatile uint32 RX_512TO1023OCTETS_FRAMES_GOOD_BAD;              //[0xF001E1BC] : Register 111 - Receive Frame Count for Good and Bad 512 to 1,023 Bytes Frames
    volatile uint32 RX_1024TOMAXOCTETS_FRAMES_GOOD_BAD;              //[0xF001E1C0] : Register 112 - Receive Frame Count for Good and Bad 1,024 to Maxsize Bytes Frames
    volatile uint32 RX_UNICAST_FRAMES_GOOD;                          //[0xF001E1C4] : Register 113 - Receive Frame Count for Good Unicast Frames
    volatile uint32 RX_LENGTH_ERROR_FRAMES;                          //[0xF001E1C8] : Register 114 - Receive Frame Count for Length Error Frames
    volatile uint32 RX_OUT_OF_RANGE_TYPE_FRAMES;                     //[0xF001E1CC] : Register 115 - Receive Frame Count for Out of Range Frames
    volatile uint32 RX_PAUSE_FRAMES;                                 //[0xF001E1D0] : Register 116 - Receive Frame Count for PAUSE Frames
    volatile uint32 RX_FIFO_OVERFLOW_FRAMES;                         //[0xF001E1D4] : Register 117 - Receive Frame Count for FIFO Overflow Frames
    volatile uint32 RX_VLAN_FRAMES_GOOD_BAD;                         //[0xF001E1D8] : Register 118 - Receive Frame Count for Good and Bad VLAN Frames
    volatile uint32 RX_WATCHDOG_ERROR_FRAMES;                        //[0xF001E1DC] : Register 119 - Receive Frame Count for Watchdog Error Frames
    volatile uint32 RX_RECEIVE_ERROR_FRAMES;                         //[0xF001E1E0] : Register 120 - Receive Frame Count for Receive Error Frames
    volatile uint32 RX_CONTROL_FRAMES_GOOD;                          //[0xF001E1E4] : Register 121 - Receive Frame Count for Good Control Frames Frames
    volatile uint32 RESERVED4[6];                                    //[0xF001E1E8...0xF001E1FF] : reserved space
    volatile uint32 MMC_IPC_RECEIVE_INTERRUPT_MASK;                  //[0xF001E200] : Register 128 - MMC Receive Checksum Offload Interrupt Mask Register
    volatile uint32 RESERVED5[1];                                    //[0xF001E204...0xF001E207] : reserved space
    volatile uint32 MMC_IPC_RECEIVE_INTERRUPT;                       //[0xF001E208] : Register 130 - MMC Receive Checksum Offload Interrupt Register
    volatile uint32 RESERVED6[1];                                    //[0xF001E20C...0xF001E20F] : reserved space
    volatile uint32 RXIPV4_GOOD_FRAMES;                              //[0xF001E210] : Register 132 - Receive IPV4 Good Frame Counter Register
    volatile uint32 RXIPV4_HEADER_ERROR_FRAMES;                      //[0xF001E214] : Register 133 - Receive IPV4 Header Error Frame Counter Register
    volatile uint32 RXIPV4_NO_PAYLOAD_FRAMES;                        //[0xF001E218] : Register 134 - Receive IPV4 No Payload Frame Counter Register
    volatile uint32 RXIPV4_FRAGMENTED_FRAMES;                        //[0xF001E21C] : Register 135 - Receive IPV4 Fragmented Frame Counter Register
    volatile uint32 RXIPV4_UDP_CHECKSUM_DISABLED_FRAMES;             //[0xF001E220] : Register 136 - Receive IPV4 UDP Checksum Disabled Frame Counter Register
    volatile uint32 RXIPV6_GOOD_FRAMES;                              //[0xF001E224] : Register 137 - Receive IPV6 Good Frame Counter Register
    volatile uint32 RXIPV6_HEADER_ERROR_FRAMES;                      //[0xF001E228] : Register 138 - Receive IPV6 Header Error Frame Counter Register
    volatile uint32 RXIPV6_NO_PAYLOAD_FRAMES;                        //[0xF001E22C] : Register 139 - Receive IPV6 No Payload Frame Counter Register
    volatile uint32 RXUDP_GOOD_FRAMES;                               //[0xF001E230] : Register 140 - Receive UDP Good Frame Counter Register
    volatile uint32 RXUDP_ERROR_FRAMES;                              //[0xF001E234] : Register 141 - Receive UDP Error Frame Counter Register
    volatile uint32 RXTCP_GOOD_FRAMES;                               //[0xF001E238] : Register 142 - Receive TCP Good Frame Counter Register
    volatile uint32 RXTCP_ERROR_FRAMES;                              //[0xF001E23C] : Register 143 - Receive TCP Error Frame Counter Register
    volatile uint32 RXICMP_GOOD_FRAMES;                              //[0xF001E240] : Register 144 - Receive ICMP Good Frame Counter Register
    volatile uint32 RXICMP_ERROR_FRAMES;                             //[0xF001E244] : Register 145 - Receive ICMP Error Frame Counter Register
    volatile uint32 RESERVED7[2];                                    //[0xF001E248...0xF001E24F] : reserved space
    volatile uint32 RXIPV4_GOOD_OCTETS;                              //[0xF001E250] : Register 148 - Receive IPV4 Good Octet Counter Register
    volatile uint32 RXIPV4_HEADER_ERROR_OCTETS;                      //[0xF001E254] : Register 149 - Receive IPV4 Header Error Octet Counter Register
    volatile uint32 RXIPV4_NO_PAYLOAD_OCTETS;                        //[0xF001E258] : Register 150 - Receive IPV4 No Payload Octet Counter Register
    volatile uint32 RXIPV4_FRAGMENTED_OCTETS;                        //[0xF001E25C] : Register 151 - Receive IPV4 Fragmented Octet Counter Register
    volatile uint32 RXIPV4_UDP_CHECKSUM_DISABLE_OCTETS;              //[0xF001E260] : Register 152 - Receive IPV4 Fragmented Octet Counter Register
    volatile uint32 RXIPV6_GOOD_OCTETS;                              //[0xF001E264] : Register 153 - Receive IPV6 Good Octet Counter Register
    volatile uint32 RXIPV6_HEADER_ERROR_OCTETS;                      //[0xF001E268] : Register 154 - Receive IPV6 Header Error Octet Counter Register
    volatile uint32 RXIPV6_NO_PAYLOAD_OCTETS;                        //[0xF001E26C] : Register 155 - Receive IPV6 No Payload Octet Counter Register
    volatile uint32 RXUDP_GOOD_OCTETS;                               //[0xF001E270] : Register 156 - Receive UDP Good Octet Counter Register
    volatile uint32 RXUDP_ERROR_OCTETS;                              //[0xF001E274] : Register 157 - Receive UDP Error Octet Counter Register
    volatile uint32 RXTCP_GOOD_OCTETS;                               //[0xF001E278] : Register 158 - Receive TCP Good Octet Counter Register
    volatile uint32 RXTCP_ERROR_OCTETS;                              //[0xF001E27C] : Register 159 - Receive TCP Error Octet Counter Register
    volatile uint32 RXICMP_GOOD_OCTETS;                              //[0xF001E280] : Register 160 - Receive ICMP Good Octet Counter Register
    volatile uint32 RXICMP_ERROR_OCTETS;                             //[0xF001E284] : Register 161 - Receive ICMP Error Octet Counter Register
    volatile uint32 RESERVED8[286];                                  //[0xF001E288...0xF001E6FF] : reserved space
    volatile uint32 TIMESTAMP_CONTROL;                               //[0xF001E700] : Register 448 - Timestamp Control Register
    volatile uint32 SUB_SECOND_INCREMENT;                            //[0xF001E704] : Register 449 - Sub-Second Increment Register
    volatile uint32 SYSTEM_TIME_SECONDS;                             //[0xF001E708] : Register 450 - System Time - Seconds Register
    volatile uint32 SYSTEM_TIME_NANOSECONDS;                         //[0xF001E70C] : Register 451 - System Time - Nanoseconds Register
    volatile uint32 SYSTEM_TIME_SECONDS_UPDATE;                      //[0xF001E710] : Register 452 - System Time - Seconds Update Register
    volatile uint32 SYSTEM_TIME_NANOSECONDS_UPDATE;                  //[0xF001E714] : Register 453 - System Time - Nanoseconds Update Register
    volatile uint32 TIMESTAMP_ADDEND;                                //[0xF001E718] : Register 454 - Timestamp Addend Register
    volatile uint32 TARGET_TIME_SECONDS;                             //[0xF001E71C] : Register 455 - Target Time Seconds Register
    volatile uint32 TARGET_TIME_NANOSECONDS;                         //[0xF001E720] : Register 456 - Target Time Nanoseconds Register
    volatile uint32 SYSTEM_TIME_HIGHER_WORD_SECONDS;                 //[0xF001E724] : Register 457 - System Time - Higher Word Seconds Register
    volatile uint32 TIMESTAMP_STATUS;                                //[0xF001E728] : Register 458 - Timestamp Status Register
    volatile uint32 PPS_CONTROL;                                     //[0xF001E72C] : Register 459 - PPS Control Register
    volatile uint32 RESERVED9[52];                                   //[0xF001E730...0xF001E7FF] : reserved space
    volatile uint32 MAC_ADDRESS16_HIGH;                              //[0xF001E800] : Register 512 - MAC Address16 High Register
    volatile uint32 MAC_ADDRESS16_LOW;                               //[0xF001E804] : Register 513 - MAC Address16 Low Register
    volatile uint32 MAC_ADDRESS17_HIGH;                              //[0xF001E808] : Register 514 - MAC Address17 High Register
    volatile uint32 MAC_ADDRESS17_LOW;                               //[0xF001E80C] : Register 515 - MAC Address17 Low Register
    volatile uint32 MAC_ADDRESS18_HIGH;                              //[0xF001E810] : Register 516 - MAC Address18 High Register
    volatile uint32 MAC_ADDRESS18_LOW;                               //[0xF001E814] : Register 517 - MAC Address18 Low Register
    volatile uint32 MAC_ADDRESS19_HIGH;                              //[0xF001E818] : Register 518 - MAC Address19 High Register
    volatile uint32 MAC_ADDRESS19_LOW;                               //[0xF001E81C] : Register 519 - MAC Address19 Low Register
    volatile uint32 MAC_ADDRESS20_HIGH;                              //[0xF001E820] : Register 520 - MAC Address20 High Register
    volatile uint32 MAC_ADDRESS20_LOW;                               //[0xF001E824] : Register 521 - MAC Address20 Low Register
    volatile uint32 MAC_ADDRESS21_HIGH;                              //[0xF001E828] : Register 522 - MAC Address21 High Register
    volatile uint32 MAC_ADDRESS21_LOW;                               //[0xF001E82C] : Register 523 - MAC Address21 Low Register
    volatile uint32 MAC_ADDRESS22_HIGH;                              //[0xF001E830] : Register 524 - MAC Address22 High Register
    volatile uint32 MAC_ADDRESS22_LOW;                               //[0xF001E834] : Register 525 - MAC Address22 Low Register
    volatile uint32 MAC_ADDRESS23_HIGH;                              //[0xF001E838] : Register 526 -
    volatile uint32 MAC_ADDRESS23_LOW;                               //[0xF001E83C] : Register 527 - MAC Address23 Low Register
    volatile uint32 MAC_ADDRESS24_HIGH;                              //[0xF001E840] : Register 528 - MAC Address24 High Register
    volatile uint32 MAC_ADDRESS24_LOW;                               //[0xF001E844] : Register 529 - MAC Address24 Low Register
    volatile uint32 MAC_ADDRESS25_HIGH;                              //[0xF001E848] : Register 530 - MAC Address25 High Register
    volatile uint32 MAC_ADDRESS25_LOW;                               //[0xF001E84C] : Register 531 - MAC Address25 Low Register
    volatile uint32 MAC_ADDRESS26_HIGH;                              //[0xF001E850] : Register 532 - MAC Address26 High Register
    volatile uint32 MAC_ADDRESS26_LOW;                               //[0xF001E854] : Register 533 - MAC Address26 Low Register
    volatile uint32 MAC_ADDRESS27_HIGH;                              //[0xF001E858] : Register 534 - MAC Address27 High Register
    volatile uint32 MAC_ADDRESS27_LOW;                               //[0xF001E85C] : Register 535 - MAC Address27 Low Register
    volatile uint32 MAC_ADDRESS28_HIGH;                              //[0xF001E860] : Register 536 - MAC Address28 High Register
    volatile uint32 MAC_ADDRESS28_LOW;                               //[0xF001E864] : Register 537 - MAC Address28 Low Register
    volatile uint32 MAC_ADDRESS29_HIGH;                              //[0xF001E868] : Register 538 - MAC Address29 High Register
    volatile uint32 MAC_ADDRESS29_LOW;                               //[0xF001E86C] : Register 539 - MAC Address29 Low Register
    volatile uint32 MAC_ADDRESS30_HIGH;                              //[0xF001E870] : Register 540 - MAC Address30 High Register
    volatile uint32 MAC_ADDRESS30_LOW;                               //[0xF001E874] : Register 541 - MAC Address30 Low Register
    volatile uint32 MAC_ADDRESS31_HIGH;                              //[0xF001E878] : Register 542 - MAC Address31 High Register
    volatile uint32 MAC_ADDRESS31_LOW;                               //[0xF001E87C] : Register 543 - MAC Address31 Low Register
    volatile uint32 RESERVED10[480];                                 //[0xF001E880...0xF001EFFF] : reserved space
    volatile uint32 BUS_MODE;                                        //[0xF001F000] : Register 0 - Bus Mode Register
    volatile uint32 TRANSMIT_POLL_DEMAND;                            //[0xF001F004] : Register 1 - Transmit Poll Demand Register
    volatile uint32 RECEIVE_POLL_DEMAND;                             //[0xF001F008] : Register 2 - Receive Poll Demand Register
    volatile uint32 RECEIVE_DESCRIPTOR_LIST_ADDRESS;                 //[0xF001F00C] : Register 3 - Receive Descriptor List Address Register
    volatile uint32 TRANSMIT_DESCRIPTOR_LIST_ADDRESS;                //[0xF001F010] : Register 4 - Transmit Descriptor List Address Register
    volatile uint32 STATUS;                                          //[0xF001F014] : Register 5 - Status Register
    volatile uint32 OPERATION_MODE;                                  //[0xF001F018] : Register 6 - Operation Mode Register
    volatile uint32 INTERRUPT_ENABLE;                                //[0xF001F01C] : Register 7 - Interrupt Enable Register
    volatile uint32 MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER;        //[0xF001F020] : Register 8 - Missed Frame and Buffer Overflow Counter Register
    volatile uint32 RECEIVE_INTERRUPT_WATCHDOG_TIMER;                //[0xF001F024] : Register 9 - Receive Interrupt Watchdog Timer Register
    volatile uint32 RESERVED11[1];                                   //[0xF001F028...0xF001F02B] : reserved space
    volatile uint32 AHB_OR_AXI_STATUS;                               //[0xF001F02C] : Register 11 - AHB or AXI Status Register
    volatile uint32 RESERVED12[6];                                   //[0xF001F030...0xF001F047] : reserved space
    volatile uint32 CURRENT_HOST_TRANSMIT_DESCRIPTOR;                //[0xF001F048] : Register 18 - Current Host Transmit Descriptor Register
    volatile uint32 CURRENT_HOST_RECEIVE_DESCRIPTOR;                 //[0xF001F04C] : Register 19 - Current Host Receive Descriptor Register
    volatile uint32 CURRENT_HOST_TRANSMIT_BUFFER_ADDRESS;            //[0xF001F050] : Register 20 - Current Host Transmit Buffer Address Register
    volatile uint32 CURRENT_HOST_RECEIVE_BUFFER_ADDRESS;             //[0xF001F054] : Register 21 - Current Host Receive Buffer Address Register
    volatile uint32 HW_FEATURE;                                      //[0xF001F058] : Register 22 - HW Feature Register
} rba_Reg_ETH_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_ETH_tst ETH              RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 0                      |              Bit 31
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* RBA_REG_ETH_CLC_DISR (RW) */
#define RBA_REG_ETH_CLC_DISR_POS                                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_CLC_DISR_LEN                                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_CLC_DISS (RH) */
#define RBA_REG_ETH_CLC_DISS_POS                                           RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_CLC_DISS_LEN                                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ID_MODREV (R) */
#define RBA_REG_ETH_ID_MODREV_POS                                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_ID_MODREV_LEN                                          RBA_REG_ETH_UL(8)

/* RBA_REG_ETH_ID_MODTYPE (R) */
#define RBA_REG_ETH_ID_MODTYPE_POS                                         RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_ID_MODTYPE_LEN                                         RBA_REG_ETH_UL(8)

/* RBA_REG_ETH_ID_MODNUM (R) */
#define RBA_REG_ETH_ID_MODNUM_POS                                          RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_ID_MODNUM_LEN                                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_GPCTL_ALTI0 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI0_POS                                        RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_GPCTL_ALTI0_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI1 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI1_POS                                        RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_GPCTL_ALTI1_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI2 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI2_POS                                        RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_GPCTL_ALTI2_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI3 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI3_POS                                        RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_GPCTL_ALTI3_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI4 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI4_POS                                        RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_GPCTL_ALTI4_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI5 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI5_POS                                        RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_GPCTL_ALTI5_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI6 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI6_POS                                        RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_GPCTL_ALTI6_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI7 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI7_POS                                        RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_GPCTL_ALTI7_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI8 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI8_POS                                        RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_GPCTL_ALTI8_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI9 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI9_POS                                        RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_GPCTL_ALTI9_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_ALTI10 (RW) */
#define RBA_REG_ETH_GPCTL_ALTI10_POS                                       RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_GPCTL_ALTI10_LEN                                       RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_GPCTL_EPR (RW) */
#define RBA_REG_ETH_GPCTL_EPR_POS                                          RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_GPCTL_EPR_LEN                                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_GPCTL_DIV (RW) */
#define RBA_REG_ETH_GPCTL_DIV_POS                                          RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_GPCTL_DIV_LEN                                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN0 (RW) */
#define RBA_REG_ETH_ACCEN0_EN0_POS                                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_ACCEN0_EN0_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN1 (RW) */
#define RBA_REG_ETH_ACCEN0_EN1_POS                                         RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_ACCEN0_EN1_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN2 (RW) */
#define RBA_REG_ETH_ACCEN0_EN2_POS                                         RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_ACCEN0_EN2_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN3 (RW) */
#define RBA_REG_ETH_ACCEN0_EN3_POS                                         RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_ACCEN0_EN3_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN4 (RW) */
#define RBA_REG_ETH_ACCEN0_EN4_POS                                         RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_ACCEN0_EN4_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN5 (RW) */
#define RBA_REG_ETH_ACCEN0_EN5_POS                                         RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_ACCEN0_EN5_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN6 (RW) */
#define RBA_REG_ETH_ACCEN0_EN6_POS                                         RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_ACCEN0_EN6_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN7 (RW) */
#define RBA_REG_ETH_ACCEN0_EN7_POS                                         RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_ACCEN0_EN7_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN8 (RW) */
#define RBA_REG_ETH_ACCEN0_EN8_POS                                         RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_ACCEN0_EN8_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN9 (RW) */
#define RBA_REG_ETH_ACCEN0_EN9_POS                                         RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_ACCEN0_EN9_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN10 (RW) */
#define RBA_REG_ETH_ACCEN0_EN10_POS                                        RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_ACCEN0_EN10_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN11 (RW) */
#define RBA_REG_ETH_ACCEN0_EN11_POS                                        RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_ACCEN0_EN11_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN12 (RW) */
#define RBA_REG_ETH_ACCEN0_EN12_POS                                        RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_ACCEN0_EN12_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN13 (RW) */
#define RBA_REG_ETH_ACCEN0_EN13_POS                                        RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_ACCEN0_EN13_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN14 (RW) */
#define RBA_REG_ETH_ACCEN0_EN14_POS                                        RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_ACCEN0_EN14_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN15 (RW) */
#define RBA_REG_ETH_ACCEN0_EN15_POS                                        RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_ACCEN0_EN15_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN16 (RW) */
#define RBA_REG_ETH_ACCEN0_EN16_POS                                        RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_ACCEN0_EN16_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN17 (RW) */
#define RBA_REG_ETH_ACCEN0_EN17_POS                                        RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_ACCEN0_EN17_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN18 (RW) */
#define RBA_REG_ETH_ACCEN0_EN18_POS                                        RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_ACCEN0_EN18_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN19 (RW) */
#define RBA_REG_ETH_ACCEN0_EN19_POS                                        RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_ACCEN0_EN19_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN20 (RW) */
#define RBA_REG_ETH_ACCEN0_EN20_POS                                        RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_ACCEN0_EN20_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN21 (RW) */
#define RBA_REG_ETH_ACCEN0_EN21_POS                                        RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_ACCEN0_EN21_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN22 (RW) */
#define RBA_REG_ETH_ACCEN0_EN22_POS                                        RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_ACCEN0_EN22_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN23 (RW) */
#define RBA_REG_ETH_ACCEN0_EN23_POS                                        RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_ACCEN0_EN23_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN24 (RW) */
#define RBA_REG_ETH_ACCEN0_EN24_POS                                        RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_ACCEN0_EN24_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN25 (RW) */
#define RBA_REG_ETH_ACCEN0_EN25_POS                                        RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_ACCEN0_EN25_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN26 (RW) */
#define RBA_REG_ETH_ACCEN0_EN26_POS                                        RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_ACCEN0_EN26_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN27 (RW) */
#define RBA_REG_ETH_ACCEN0_EN27_POS                                        RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_ACCEN0_EN27_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN28 (RW) */
#define RBA_REG_ETH_ACCEN0_EN28_POS                                        RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_ACCEN0_EN28_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN29 (RW) */
#define RBA_REG_ETH_ACCEN0_EN29_POS                                        RBA_REG_ETH_UL(29)
#define RBA_REG_ETH_ACCEN0_EN29_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN30 (RW) */
#define RBA_REG_ETH_ACCEN0_EN30_POS                                        RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_ACCEN0_EN30_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_ACCEN0_EN31 (RW) */
#define RBA_REG_ETH_ACCEN0_EN31_POS                                        RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_ACCEN0_EN31_LEN                                        RBA_REG_ETH_UL(1)
/* RBA_REG_ETH_KRSTx_RST (RWH) */
#define RBA_REG_ETH_KRSTx_RST_POS                                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_KRSTx_RST_LEN                                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_KRSTCLR_CLR (W) */
#define RBA_REG_ETH_KRSTCLR_CLR_POS                                        RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_KRSTCLR_CLR_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_PRELEN (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_PRELEN_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_CONFIGURATION_PRELEN_LEN                           RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_MAC_CONFIGURATION_RE (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_RE_POS                               RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MAC_CONFIGURATION_RE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_TE (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_TE_POS                               RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MAC_CONFIGURATION_TE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_DC (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_DC_POS                               RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MAC_CONFIGURATION_DC_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_BL (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_BL_POS                               RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MAC_CONFIGURATION_BL_LEN                               RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_MAC_CONFIGURATION_ACS (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_ACS_POS                              RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_MAC_CONFIGURATION_ACS_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_LUD (R) */
#define RBA_REG_ETH_MAC_CONFIGURATION_LUD_POS                              RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MAC_CONFIGURATION_LUD_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_DR (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_DR_POS                               RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MAC_CONFIGURATION_DR_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_IPC (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_IPC_POS                              RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MAC_CONFIGURATION_IPC_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_DM (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_DM_POS                               RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_MAC_CONFIGURATION_DM_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_LM (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_LM_POS                               RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_MAC_CONFIGURATION_LM_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_DO (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_DO_POS                               RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_MAC_CONFIGURATION_DO_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_FES (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_FES_POS                              RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_MAC_CONFIGURATION_FES_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_PS (R) */
#define RBA_REG_ETH_MAC_CONFIGURATION_PS_POS                               RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_MAC_CONFIGURATION_PS_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_DCRS (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_DCRS_POS                             RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MAC_CONFIGURATION_DCRS_LEN                             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_IFG (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_IFG_POS                              RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MAC_CONFIGURATION_IFG_LEN                              RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_MAC_CONFIGURATION_JE (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_JE_POS                               RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MAC_CONFIGURATION_JE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_BE (R) */
#define RBA_REG_ETH_MAC_CONFIGURATION_BE_POS                               RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MAC_CONFIGURATION_BE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_JD (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_JD_POS                               RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_MAC_CONFIGURATION_JD_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_WD (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_WD_POS                               RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_MAC_CONFIGURATION_WD_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_TC (R) */
#define RBA_REG_ETH_MAC_CONFIGURATION_TC_POS                               RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_CONFIGURATION_TC_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_CST (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_CST_POS                              RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_MAC_CONFIGURATION_CST_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_SFTERR (R) */
#define RBA_REG_ETH_MAC_CONFIGURATION_SFTERR_POS                           RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_MAC_CONFIGURATION_SFTERR_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_TWOKPE (RW) */
#define RBA_REG_ETH_MAC_CONFIGURATION_TWOKPE_POS                           RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_MAC_CONFIGURATION_TWOKPE_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_CONFIGURATION_SARC (R) */
#define RBA_REG_ETH_MAC_CONFIGURATION_SARC_POS                             RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_MAC_CONFIGURATION_SARC_LEN                             RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_MAC_FRAME_FILTER_PR (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_PR_POS                                RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_FRAME_FILTER_PR_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_HUC (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_HUC_POS                               RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MAC_FRAME_FILTER_HUC_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_HMC (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_HMC_POS                               RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MAC_FRAME_FILTER_HMC_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_DAIF (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_DAIF_POS                              RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MAC_FRAME_FILTER_DAIF_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_PM (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_PM_POS                                RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MAC_FRAME_FILTER_PM_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_DBF (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_DBF_POS                               RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MAC_FRAME_FILTER_DBF_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_PCF (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_PCF_POS                               RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_MAC_FRAME_FILTER_PCF_LEN                               RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_MAC_FRAME_FILTER_SAIF (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_SAIF_POS                              RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MAC_FRAME_FILTER_SAIF_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_SAF (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_SAF_POS                               RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MAC_FRAME_FILTER_SAF_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_HPF (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_HPF_POS                               RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MAC_FRAME_FILTER_HPF_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_VTFE (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_VTFE_POS                              RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MAC_FRAME_FILTER_VTFE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_IPFE (R) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_IPFE_POS                              RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MAC_FRAME_FILTER_IPFE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_DNTU (R) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_DNTU_POS                              RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MAC_FRAME_FILTER_DNTU_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_FRAME_FILTER_RA (RW) */
#define RBA_REG_ETH_MAC_FRAME_FILTER_RA_POS                                RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_FRAME_FILTER_RA_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HASH_TABLE_HIGH_HTH (RW) */
#define RBA_REG_ETH_HASH_TABLE_HIGH_HTH_POS                                RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_HASH_TABLE_HIGH_HTH_LEN                                RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_HASH_TABLE_LOW_HTL (RW) */
#define RBA_REG_ETH_HASH_TABLE_LOW_HTL_POS                                 RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_HASH_TABLE_LOW_HTL_LEN                                 RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_GMII_ADDRESS_GB (RW) */
#define RBA_REG_ETH_GMII_ADDRESS_GB_POS                                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_GMII_ADDRESS_GB_LEN                                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_GMII_ADDRESS_GW (RW) */
#define RBA_REG_ETH_GMII_ADDRESS_GW_POS                                    RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_GMII_ADDRESS_GW_LEN                                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_GMII_ADDRESS_CR (RW) */
#define RBA_REG_ETH_GMII_ADDRESS_CR_POS                                    RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_GMII_ADDRESS_CR_LEN                                    RBA_REG_ETH_UL(4)

/* RBA_REG_ETH_GMII_ADDRESS_GR (RW) */
#define RBA_REG_ETH_GMII_ADDRESS_GR_POS                                    RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_GMII_ADDRESS_GR_LEN                                    RBA_REG_ETH_UL(5)

/* RBA_REG_ETH_GMII_ADDRESS_PA (RW) */
#define RBA_REG_ETH_GMII_ADDRESS_PA_POS                                    RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_GMII_ADDRESS_PA_LEN                                    RBA_REG_ETH_UL(5)

/* RBA_REG_ETH_GMII_DATA_GD (RW) */
#define RBA_REG_ETH_GMII_DATA_GD_POS                                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_GMII_DATA_GD_LEN                                       RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_FLOW_CONTROL_FCA_BPA (RW) */
#define RBA_REG_ETH_FLOW_CONTROL_FCA_BPA_POS                               RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_FLOW_CONTROL_FCA_BPA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_FLOW_CONTROL_TFE (RW) */
#define RBA_REG_ETH_FLOW_CONTROL_TFE_POS                                   RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_FLOW_CONTROL_TFE_LEN                                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_FLOW_CONTROL_RFE (RW) */
#define RBA_REG_ETH_FLOW_CONTROL_RFE_POS                                   RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_FLOW_CONTROL_RFE_LEN                                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_FLOW_CONTROL_UP (RW) */
#define RBA_REG_ETH_FLOW_CONTROL_UP_POS                                    RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_FLOW_CONTROL_UP_LEN                                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_FLOW_CONTROL_PLT (RW) */
#define RBA_REG_ETH_FLOW_CONTROL_PLT_POS                                   RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_FLOW_CONTROL_PLT_LEN                                   RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_FLOW_CONTROL_DZPQ (RW) */
#define RBA_REG_ETH_FLOW_CONTROL_DZPQ_POS                                  RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_FLOW_CONTROL_DZPQ_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_FLOW_CONTROL_PT (RW) */
#define RBA_REG_ETH_FLOW_CONTROL_PT_POS                                    RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_FLOW_CONTROL_PT_LEN                                    RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_VLAN_TAG_VL (RW) */
#define RBA_REG_ETH_VLAN_TAG_VL_POS                                        RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_VLAN_TAG_VL_LEN                                        RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_VLAN_TAG_ETV (RW) */
#define RBA_REG_ETH_VLAN_TAG_ETV_POS                                       RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_VLAN_TAG_ETV_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_VLAN_TAG_VTIM (RW) */
#define RBA_REG_ETH_VLAN_TAG_VTIM_POS                                      RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_VLAN_TAG_VTIM_LEN                                      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_VLAN_TAG_ESVL (RW) */
#define RBA_REG_ETH_VLAN_TAG_ESVL_POS                                      RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_VLAN_TAG_ESVL_LEN                                      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_VLAN_TAG_VTHM (R) */
#define RBA_REG_ETH_VLAN_TAG_VTHM_POS                                      RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_VLAN_TAG_VTHM_LEN                                      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_VERSION_SNPSVER (R) */
#define RBA_REG_ETH_VERSION_SNPSVER_POS                                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_VERSION_SNPSVER_LEN                                    RBA_REG_ETH_UL(8)

/* RBA_REG_ETH_VERSION_USERVER (R) */
#define RBA_REG_ETH_VERSION_USERVER_POS                                    RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_VERSION_USERVER_LEN                                    RBA_REG_ETH_UL(8)

/* RBA_REG_ETH_DEBUG_RPESTS (R) */
#define RBA_REG_ETH_DEBUG_RPESTS_POS                                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_DEBUG_RPESTS_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_DEBUG_RFCFCSTS (R) */
#define RBA_REG_ETH_DEBUG_RFCFCSTS_POS                                     RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_DEBUG_RFCFCSTS_LEN                                     RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_DEBUG_RWCSTS (R) */
#define RBA_REG_ETH_DEBUG_RWCSTS_POS                                       RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_DEBUG_RWCSTS_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_DEBUG_RRCSTS (R) */
#define RBA_REG_ETH_DEBUG_RRCSTS_POS                                       RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_DEBUG_RRCSTS_LEN                                       RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_DEBUG_RXFSTS (R) */
#define RBA_REG_ETH_DEBUG_RXFSTS_POS                                       RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_DEBUG_RXFSTS_LEN                                       RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_DEBUG_TPESTS (R) */
#define RBA_REG_ETH_DEBUG_TPESTS_POS                                       RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_DEBUG_TPESTS_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_DEBUG_TFCSTS (R) */
#define RBA_REG_ETH_DEBUG_TFCSTS_POS                                       RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_DEBUG_TFCSTS_LEN                                       RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_DEBUG_TXPAUSED (R) */
#define RBA_REG_ETH_DEBUG_TXPAUSED_POS                                     RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_DEBUG_TXPAUSED_LEN                                     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_DEBUG_TRCSTS (R) */
#define RBA_REG_ETH_DEBUG_TRCSTS_POS                                       RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_DEBUG_TRCSTS_LEN                                       RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_DEBUG_TWCSTS (R) */
#define RBA_REG_ETH_DEBUG_TWCSTS_POS                                       RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_DEBUG_TWCSTS_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_DEBUG_TXFSTS (R) */
#define RBA_REG_ETH_DEBUG_TXFSTS_POS                                       RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_DEBUG_TXFSTS_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_DEBUG_TXSTSFSTS (R) */
#define RBA_REG_ETH_DEBUG_TXSTSFSTS_POS                                    RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_DEBUG_TXSTSFSTS_LEN                                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_REMOTE_WAKE_UP_FRAME_FILTER_WKUPFRMFTR (RW) */
#define RBA_REG_ETH_REMOTE_WAKE_UP_FRAME_FILTER_WKUPFRMFTR_POS             RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_REMOTE_WAKE_UP_FRAME_FILTER_WKUPFRMFTR_LEN             RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_PMT_CONTROL_STATUS_PWRDWN (RW) */
#define RBA_REG_ETH_PMT_CONTROL_STATUS_PWRDWN_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_PMT_CONTROL_STATUS_PWRDWN_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_PMT_CONTROL_STATUS_MGKPKTEN (RW) */
#define RBA_REG_ETH_PMT_CONTROL_STATUS_MGKPKTEN_POS                        RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_PMT_CONTROL_STATUS_MGKPKTEN_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_PMT_CONTROL_STATUS_RWKPKTEN (RW) */
#define RBA_REG_ETH_PMT_CONTROL_STATUS_RWKPKTEN_POS                        RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_PMT_CONTROL_STATUS_RWKPKTEN_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_PMT_CONTROL_STATUS_MGKPRCVD (R) */
#define RBA_REG_ETH_PMT_CONTROL_STATUS_MGKPRCVD_POS                        RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_PMT_CONTROL_STATUS_MGKPRCVD_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_PMT_CONTROL_STATUS_RWKPRCVD (R) */
#define RBA_REG_ETH_PMT_CONTROL_STATUS_RWKPRCVD_POS                        RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_PMT_CONTROL_STATUS_RWKPRCVD_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_PMT_CONTROL_STATUS_GLBLUCAST (RW) */
#define RBA_REG_ETH_PMT_CONTROL_STATUS_GLBLUCAST_POS                       RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_PMT_CONTROL_STATUS_GLBLUCAST_LEN                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_PMT_CONTROL_STATUS_RWKFILTRST (RW) */
#define RBA_REG_ETH_PMT_CONTROL_STATUS_RWKFILTRST_POS                      RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_PMT_CONTROL_STATUS_RWKFILTRST_LEN                      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_RGSMIIIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_RGSMIIIS_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_INTERRUPT_STATUS_RGSMIIIS_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_PCSLCHGIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_PCSLCHGIS_POS                         RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_INTERRUPT_STATUS_PCSLCHGIS_LEN                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_PCSANCIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_PCSANCIS_POS                          RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_INTERRUPT_STATUS_PCSANCIS_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_PMTIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_PMTIS_POS                             RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_INTERRUPT_STATUS_PMTIS_LEN                             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_MMCIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCIS_POS                             RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCIS_LEN                             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_MMCRXIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCRXIS_POS                           RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCRXIS_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_MMCTXIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCTXIS_POS                           RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCTXIS_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_MMCRXIPIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCRXIPIS_POS                         RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_INTERRUPT_STATUS_MMCRXIPIS_LEN                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_TSIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_TSIS_POS                              RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_INTERRUPT_STATUS_TSIS_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_STATUS_LPIIS (R) */
#define RBA_REG_ETH_INTERRUPT_STATUS_LPIIS_POS                             RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_INTERRUPT_STATUS_LPIIS_LEN                             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_MASK_RGSMIIIM (R) */
#define RBA_REG_ETH_INTERRUPT_MASK_RGSMIIIM_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_INTERRUPT_MASK_RGSMIIIM_LEN                            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_MASK_PCSLCHGIM (R) */
#define RBA_REG_ETH_INTERRUPT_MASK_PCSLCHGIM_POS                           RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_INTERRUPT_MASK_PCSLCHGIM_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_MASK_PCSANCIM (R) */
#define RBA_REG_ETH_INTERRUPT_MASK_PCSANCIM_POS                            RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_INTERRUPT_MASK_PCSANCIM_LEN                            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_MASK_PMTIM (RW) */
#define RBA_REG_ETH_INTERRUPT_MASK_PMTIM_POS                               RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_INTERRUPT_MASK_PMTIM_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_MASK_TSIM (RW) */
#define RBA_REG_ETH_INTERRUPT_MASK_TSIM_POS                                RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_INTERRUPT_MASK_TSIM_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_MASK_LPIIM (R) */
#define RBA_REG_ETH_INTERRUPT_MASK_LPIIM_POS                               RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_INTERRUPT_MASK_LPIIM_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS0_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS0_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS0_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS0_HIGH_AE (R) */
#define RBA_REG_ETH_MAC_ADDRESS0_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS0_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS0_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS0_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS0_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS1_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS1_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS1_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS1_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS1_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS1_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS1_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS1_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS2_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS2_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS2_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS2_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS2_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS2_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS2_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS2_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS3_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS3_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS3_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS3_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS3_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS3_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS3_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS3_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS4_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS4_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS4_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS4_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS4_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS4_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS4_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS4_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS5_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS5_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS5_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS5_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS5_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS5_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS5_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS5_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS6_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS6_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS6_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS6_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS6_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS6_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS6_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS6_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS7_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS7_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS7_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS7_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS7_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS7_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS7_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS7_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS8_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS8_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS8_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS8_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS8_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS8_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS8_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS8_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS9_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_ADDRHI_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_ADDRHI_LEN                           RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS9_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_MBC_POS                              RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_MBC_LEN                              RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS9_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_SA_POS                               RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_SA_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS9_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_AE_POS                               RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS9_HIGH_AE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS9_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS9_LOW_ADDRLO_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS9_LOW_ADDRLO_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS10_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS10_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS10_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS10_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS10_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS10_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS10_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS10_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS11_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS11_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS11_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS11_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS11_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS11_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS11_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS11_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS12_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS12_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS12_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS12_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS12_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS12_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS12_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS12_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS13_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS13_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS13_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS13_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS13_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS13_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS13_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS13_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS14_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS14_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS14_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS14_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS14_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS14_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS14_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS14_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS15_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS15_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS15_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS15_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS15_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS15_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS15_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS15_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MMC_CONTROL_CNTRST (RW) */
#define RBA_REG_ETH_MMC_CONTROL_CNTRST_POS                                 RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MMC_CONTROL_CNTRST_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_CONTROL_CNTSTOPRO (RW) */
#define RBA_REG_ETH_MMC_CONTROL_CNTSTOPRO_POS                              RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MMC_CONTROL_CNTSTOPRO_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_CONTROL_RSTONRD (RW) */
#define RBA_REG_ETH_MMC_CONTROL_RSTONRD_POS                                RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MMC_CONTROL_RSTONRD_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_CONTROL_CNTFREEZ (RW) */
#define RBA_REG_ETH_MMC_CONTROL_CNTFREEZ_POS                               RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MMC_CONTROL_CNTFREEZ_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_CONTROL_CNTPRST (RW) */
#define RBA_REG_ETH_MMC_CONTROL_CNTPRST_POS                                RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MMC_CONTROL_CNTPRST_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_CONTROL_CNTPRSTLVL (RW) */
#define RBA_REG_ETH_MMC_CONTROL_CNTPRSTLVL_POS                             RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MMC_CONTROL_CNTPRSTLVL_LEN                             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_CONTROL_UCDBC (RW) */
#define RBA_REG_ETH_MMC_CONTROL_UCDBC_POS                                  RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MMC_CONTROL_UCDBC_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGBFRMIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGBFRMIS_POS                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGBFRMIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGBOCTIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGBOCTIS_POS                    RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGBOCTIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGOCTIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGOCTIS_POS                     RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXGOCTIS_LEN                     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXBCGFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXBCGFIS_POS                     RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXBCGFIS_LEN                     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXMCGFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXMCGFIS_POS                     RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXMCGFIS_LEN                     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXCRCERFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXCRCERFIS_POS                   RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXCRCERFIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXALGNERFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXALGNERFIS_POS                  RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXALGNERFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXRUNTFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXRUNTFIS_POS                    RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXRUNTFIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXJABERFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXJABERFIS_POS                   RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXJABERFIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXUSIZEGFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXUSIZEGFIS_POS                  RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXUSIZEGFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXOSIZEGFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXOSIZEGFIS_POS                  RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXOSIZEGFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX64OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX64OCTGBFIS_POS                 RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX64OCTGBFIS_LEN                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX65T127OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX65T127OCTGBFIS_POS             RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX65T127OCTGBFIS_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX128T255OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX128T255OCTGBFIS_POS            RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX128T255OCTGBFIS_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX256T511OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX256T511OCTGBFIS_POS            RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX256T511OCTGBFIS_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX512T1023OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX512T1023OCTGBFIS_POS           RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX512T1023OCTGBFIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX1024TMAXOCTGBFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX1024TMAXOCTGBFIS_POS           RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RX1024TMAXOCTGBFIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXUCGFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXUCGFIS_POS                     RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXUCGFIS_LEN                     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXLENERFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXLENERFIS_POS                   RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXLENERFIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXORANGEFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXORANGEFIS_POS                  RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXORANGEFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXPAUSFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXPAUSFIS_POS                    RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXPAUSFIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXFOVFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXFOVFIS_POS                     RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXFOVFIS_LEN                     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXVLANGBFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXVLANGBFIS_POS                  RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXVLANGBFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXWDOGFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXWDOGFIS_POS                    RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXWDOGFIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXRCVERRFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXRCVERRFIS_POS                  RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXRCVERRFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXCTRLFIS (R) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXCTRLFIS_POS                    RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_RXCTRLFIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGBOCTIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGBOCTIS_POS                   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGBOCTIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGBFRMIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGBFRMIS_POS                   RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGBFRMIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXBCGFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXBCGFIS_POS                    RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXBCGFIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCGFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCGFIS_POS                    RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCGFIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX64OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX64OCTGBFIS_POS                RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX64OCTGBFIS_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX65T127OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX65T127OCTGBFIS_POS            RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX65T127OCTGBFIS_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX128T255OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX128T255OCTGBFIS_POS           RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX128T255OCTGBFIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX256T511OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX256T511OCTGBFIS_POS           RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX256T511OCTGBFIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX512T1023OCTGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX512T1023OCTGBFIS_POS          RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX512T1023OCTGBFIS_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX1024TMAXOCTGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX1024TMAXOCTGBFIS_POS          RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TX1024TMAXOCTGBFIS_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXUCGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXUCGBFIS_POS                   RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXUCGBFIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCGBFIS_POS                   RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCGBFIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXBCGBFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXBCGBFIS_POS                   RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXBCGBFIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXUFLOWERFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXUFLOWERFIS_POS                RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXUFLOWERFIS_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXSCOLGFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXSCOLGFIS_POS                  RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXSCOLGFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCOLGFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCOLGFIS_POS                  RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXMCOLGFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXDEFFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXDEFFIS_POS                    RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXDEFFIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXLATCOLFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXLATCOLFIS_POS                 RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXLATCOLFIS_LEN                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXEXCOLFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXEXCOLFIS_POS                  RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXEXCOLFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXCARERFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXCARERFIS_POS                  RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXCARERFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGOCTIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGOCTIS_POS                    RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGOCTIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGFRMIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGFRMIS_POS                    RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXGFRMIS_LEN                    RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXEXDEFFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXEXDEFFIS_POS                  RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXEXDEFFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXPAUSFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXPAUSFIS_POS                   RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXPAUSFIS_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXVLANGFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXVLANGFIS_POS                  RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXVLANGFIS_LEN                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXOSIZEGFIS (R) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXOSIZEGFIS_POS                 RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_TXOSIZEGFIS_LEN                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGBFRMIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGBFRMIM_POS               RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGBFRMIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGBOCTIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGBOCTIM_POS               RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGBOCTIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGOCTIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGOCTIM_POS                RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXGOCTIM_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXBCGFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXBCGFIM_POS                RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXBCGFIM_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXMCGFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXMCGFIM_POS                RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXMCGFIM_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXCRCERFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXCRCERFIM_POS              RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXCRCERFIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXALGNERFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXALGNERFIM_POS             RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXALGNERFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXRUNTFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXRUNTFIM_POS               RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXRUNTFIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXJABERFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXJABERFIM_POS              RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXJABERFIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXUSIZEGFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXUSIZEGFIM_POS             RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXUSIZEGFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXOSIZEGFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXOSIZEGFIM_POS             RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXOSIZEGFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX64OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX64OCTGBFIM_POS            RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX64OCTGBFIM_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX65T127OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX65T127OCTGBFIM_POS        RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX65T127OCTGBFIM_LEN        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX128T255OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX128T255OCTGBFIM_POS       RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX128T255OCTGBFIM_LEN       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX256T511OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX256T511OCTGBFIM_POS       RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX256T511OCTGBFIM_LEN       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX512T1023OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX512T1023OCTGBFIM_POS      RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX512T1023OCTGBFIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX1024TMAXOCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX1024TMAXOCTGBFIM_POS      RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RX1024TMAXOCTGBFIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXUCGFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXUCGFIM_POS                RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXUCGFIM_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXLENERFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXLENERFIM_POS              RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXLENERFIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXORANGEFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXORANGEFIM_POS             RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXORANGEFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXPAUSFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXPAUSFIM_POS               RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXPAUSFIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXFOVFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXFOVFIM_POS                RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXFOVFIM_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXVLANGBFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXVLANGBFIM_POS             RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXVLANGBFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXWDOGFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXWDOGFIM_POS               RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXWDOGFIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXRCVERRFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXRCVERRFIM_POS             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXRCVERRFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXCTRLFIM (RW) */
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXCTRLFIM_POS               RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_MMC_RECEIVE_INTERRUPT_MASK_RXCTRLFIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGBOCTIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGBOCTIM_POS              RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGBOCTIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGBFRMIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGBFRMIM_POS              RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGBFRMIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXBCGFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXBCGFIM_POS               RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXBCGFIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCGFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCGFIM_POS               RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCGFIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX64OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX64OCTGBFIM_POS           RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX64OCTGBFIM_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX65T127OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX65T127OCTGBFIM_POS       RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX65T127OCTGBFIM_LEN       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX128T255OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX128T255OCTGBFIM_POS      RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX128T255OCTGBFIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX256T511OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX256T511OCTGBFIM_POS      RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX256T511OCTGBFIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX512T1023OCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX512T1023OCTGBFIM_POS     RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX512T1023OCTGBFIM_LEN     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX1024TMAXOCTGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX1024TMAXOCTGBFIM_POS     RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TX1024TMAXOCTGBFIM_LEN     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXUCGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXUCGBFIM_POS              RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXUCGBFIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCGBFIM_POS              RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCGBFIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXBCGBFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXBCGBFIM_POS              RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXBCGBFIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXUFLOWERFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXUFLOWERFIM_POS           RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXUFLOWERFIM_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXSCOLGFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXSCOLGFIM_POS             RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXSCOLGFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCOLGFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCOLGFIM_POS             RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXMCOLGFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXDEFFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXDEFFIM_POS               RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXDEFFIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXLATCOLFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXLATCOLFIM_POS            RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXLATCOLFIM_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXEXCOLFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXEXCOLFIM_POS             RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXEXCOLFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXCARERFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXCARERFIM_POS             RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXCARERFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGOCTIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGOCTIM_POS               RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGOCTIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGFRMIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGFRMIM_POS               RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXGFRMIM_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXEXDEFFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXEXDEFFIM_POS             RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXEXDEFFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXPAUSFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXPAUSFIM_POS              RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXPAUSFIM_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXVLANGFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXVLANGFIM_POS             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXVLANGFIM_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXOSIZEGFIM (RW) */
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXOSIZEGFIM_POS            RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_MMC_TRANSMIT_INTERRUPT_MASK_TXOSIZEGFIM_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TX_OCTET_COUNT_GOOD_BAD_TXOCTGB (R) */
#define RBA_REG_ETH_TX_OCTET_COUNT_GOOD_BAD_TXOCTGB_POS                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_OCTET_COUNT_GOOD_BAD_TXOCTGB_LEN                    RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_FRAME_COUNT_GOOD_BAD_TXFRMGB (R) */
#define RBA_REG_ETH_TX_FRAME_COUNT_GOOD_BAD_TXFRMGB_POS                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_FRAME_COUNT_GOOD_BAD_TXFRMGB_LEN                    RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_BROADCAST_FRAMES_GOOD_TXBCASTG (R) */
#define RBA_REG_ETH_TX_BROADCAST_FRAMES_GOOD_TXBCASTG_POS                  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_BROADCAST_FRAMES_GOOD_TXBCASTG_LEN                  RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_MULTICAST_FRAMES_GOOD_TXMCASTG (R) */
#define RBA_REG_ETH_TX_MULTICAST_FRAMES_GOOD_TXMCASTG_POS                  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_MULTICAST_FRAMES_GOOD_TXMCASTG_LEN                  RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_64OCTETS_FRAMES_GOOD_BAD_TX64OCTGB (R) */
#define RBA_REG_ETH_TX_64OCTETS_FRAMES_GOOD_BAD_TX64OCTGB_POS              RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_64OCTETS_FRAMES_GOOD_BAD_TX64OCTGB_LEN              RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_65TO127OCTETS_FRAMES_GOOD_BAD_TX65_127OCTGB (R) */
#define RBA_REG_ETH_TX_65TO127OCTETS_FRAMES_GOOD_BAD_TX65_127OCTGB_POS     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_65TO127OCTETS_FRAMES_GOOD_BAD_TX65_127OCTGB_LEN     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_128TO255OCTETS_FRAMES_GOOD_BAD_TX128_255OCTGB (R) */
#define RBA_REG_ETH_TX_128TO255OCTETS_FRAMES_GOOD_BAD_TX128_255OCTGB_POS   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_128TO255OCTETS_FRAMES_GOOD_BAD_TX128_255OCTGB_LEN   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_256TO511OCTETS_FRAMES_GOOD_BAD_TX256_511OCTGB (R) */
#define RBA_REG_ETH_TX_256TO511OCTETS_FRAMES_GOOD_BAD_TX256_511OCTGB_POS   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_256TO511OCTETS_FRAMES_GOOD_BAD_TX256_511OCTGB_LEN   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_512TO1023OCTETS_FRAMES_GOOD_BAD_TX512_1023OCTGB (R) */
#define RBA_REG_ETH_TX_512TO1023OCTETS_FRAMES_GOOD_BAD_TX512_1023OCTGB_POS RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_512TO1023OCTETS_FRAMES_GOOD_BAD_TX512_1023OCTGB_LEN RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_1024TOMAXOCTETS_FRAMES_GOOD_BAD_TX1024_MAXOCTGB (R) */
#define RBA_REG_ETH_TX_1024TOMAXOCTETS_FRAMES_GOOD_BAD_TX1024_MAXOCTGB_POS RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_1024TOMAXOCTETS_FRAMES_GOOD_BAD_TX1024_MAXOCTGB_LEN RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_UNICAST_FRAMES_GOOD_BAD_TXUCASTGB (R) */
#define RBA_REG_ETH_TX_UNICAST_FRAMES_GOOD_BAD_TXUCASTGB_POS               RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_UNICAST_FRAMES_GOOD_BAD_TXUCASTGB_LEN               RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_MULTICAST_FRAMES_GOOD_BAD_TXMCASTGB (R) */
#define RBA_REG_ETH_TX_MULTICAST_FRAMES_GOOD_BAD_TXMCASTGB_POS             RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_MULTICAST_FRAMES_GOOD_BAD_TXMCASTGB_LEN             RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_BROADCAST_FRAMES_GOOD_BAD_TXBCASTGB (R) */
#define RBA_REG_ETH_TX_BROADCAST_FRAMES_GOOD_BAD_TXBCASTGB_POS             RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_BROADCAST_FRAMES_GOOD_BAD_TXBCASTGB_LEN             RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_UNDERFLOW_ERROR_FRAMES_TXUNDRFLW (R) */
#define RBA_REG_ETH_TX_UNDERFLOW_ERROR_FRAMES_TXUNDRFLW_POS                RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_UNDERFLOW_ERROR_FRAMES_TXUNDRFLW_LEN                RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_SINGLE_COLLISION_GOOD_FRAMES_TXSNGLCOLG (R) */
#define RBA_REG_ETH_TX_SINGLE_COLLISION_GOOD_FRAMES_TXSNGLCOLG_POS         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_SINGLE_COLLISION_GOOD_FRAMES_TXSNGLCOLG_LEN         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_MULTIPLE_COLLISION_GOOD_FRAMES_TXMULTCOLG (R) */
#define RBA_REG_ETH_TX_MULTIPLE_COLLISION_GOOD_FRAMES_TXMULTCOLG_POS       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_MULTIPLE_COLLISION_GOOD_FRAMES_TXMULTCOLG_LEN       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_DEFERRED_FRAMES_TXDEFRD (R) */
#define RBA_REG_ETH_TX_DEFERRED_FRAMES_TXDEFRD_POS                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_DEFERRED_FRAMES_TXDEFRD_LEN                         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_LATE_COLLISION_FRAMES_TXLATECOL (R) */
#define RBA_REG_ETH_TX_LATE_COLLISION_FRAMES_TXLATECOL_POS                 RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_LATE_COLLISION_FRAMES_TXLATECOL_LEN                 RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_EXCESSIVE_COLLISION_FRAMES_TXEXSCOL (R) */
#define RBA_REG_ETH_TX_EXCESSIVE_COLLISION_FRAMES_TXEXSCOL_POS             RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_EXCESSIVE_COLLISION_FRAMES_TXEXSCOL_LEN             RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_CARRIER_ERROR_FRAMES_TXCARR (R) */
#define RBA_REG_ETH_TX_CARRIER_ERROR_FRAMES_TXCARR_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_CARRIER_ERROR_FRAMES_TXCARR_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_OCTET_COUNT_GOOD_TXOCTG (R) */
#define RBA_REG_ETH_TX_OCTET_COUNT_GOOD_TXOCTG_POS                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_OCTET_COUNT_GOOD_TXOCTG_LEN                         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_FRAME_COUNT_GOOD_TXFRMG (R) */
#define RBA_REG_ETH_TX_FRAME_COUNT_GOOD_TXFRMG_POS                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_FRAME_COUNT_GOOD_TXFRMG_LEN                         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_EXCESSIVE_DEFERRAL_ERROR_TXEXSDEF (R) */
#define RBA_REG_ETH_TX_EXCESSIVE_DEFERRAL_ERROR_TXEXSDEF_POS               RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_EXCESSIVE_DEFERRAL_ERROR_TXEXSDEF_LEN               RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_PAUSE_FRAMES_TXPAUSE (R) */
#define RBA_REG_ETH_TX_PAUSE_FRAMES_TXPAUSE_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_PAUSE_FRAMES_TXPAUSE_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_VLAN_FRAMES_GOOD_TXVLANG (R) */
#define RBA_REG_ETH_TX_VLAN_FRAMES_GOOD_TXVLANG_POS                        RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_VLAN_FRAMES_GOOD_TXVLANG_LEN                        RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TX_OSIZE_FRAMES_GOOD_TXOSIZG (R) */
#define RBA_REG_ETH_TX_OSIZE_FRAMES_GOOD_TXOSIZG_POS                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TX_OSIZE_FRAMES_GOOD_TXOSIZG_LEN                       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_FRAMES_COUNT_GOOD_BAD_RXFRMGB (R) */
#define RBA_REG_ETH_RX_FRAMES_COUNT_GOOD_BAD_RXFRMGB_POS                   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_FRAMES_COUNT_GOOD_BAD_RXFRMGB_LEN                   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_OCTET_COUNT_GOOD_BAD_RXOCTGB (R) */
#define RBA_REG_ETH_RX_OCTET_COUNT_GOOD_BAD_RXOCTGB_POS                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_OCTET_COUNT_GOOD_BAD_RXOCTGB_LEN                    RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_OCTET_COUNT_GOOD_RXOCTG (R) */
#define RBA_REG_ETH_RX_OCTET_COUNT_GOOD_RXOCTG_POS                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_OCTET_COUNT_GOOD_RXOCTG_LEN                         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_BROADCAST_FRAMES_GOOD_RXBCASTG (R) */
#define RBA_REG_ETH_RX_BROADCAST_FRAMES_GOOD_RXBCASTG_POS                  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_BROADCAST_FRAMES_GOOD_RXBCASTG_LEN                  RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_MULTICAST_FRAMES_GOOD_RXMCASTG (R) */
#define RBA_REG_ETH_RX_MULTICAST_FRAMES_GOOD_RXMCASTG_POS                  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_MULTICAST_FRAMES_GOOD_RXMCASTG_LEN                  RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_CRC_ERROR_FRAMES_RXCRCERR (R) */
#define RBA_REG_ETH_RX_CRC_ERROR_FRAMES_RXCRCERR_POS                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_CRC_ERROR_FRAMES_RXCRCERR_LEN                       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_ALIGNMENT_ERROR_FRAMES_RXALGNERR (R) */
#define RBA_REG_ETH_RX_ALIGNMENT_ERROR_FRAMES_RXALGNERR_POS                RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_ALIGNMENT_ERROR_FRAMES_RXALGNERR_LEN                RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_RUNT_ERROR_FRAMES_RXRUNTERR (R) */
#define RBA_REG_ETH_RX_RUNT_ERROR_FRAMES_RXRUNTERR_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_RUNT_ERROR_FRAMES_RXRUNTERR_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_JABBER_ERROR_FRAMES_RXJABERR (R) */
#define RBA_REG_ETH_RX_JABBER_ERROR_FRAMES_RXJABERR_POS                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_JABBER_ERROR_FRAMES_RXJABERR_LEN                    RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_UNDERSIZE_FRAMES_GOOD_RXUNDERSZG (R) */
#define RBA_REG_ETH_RX_UNDERSIZE_FRAMES_GOOD_RXUNDERSZG_POS                RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_UNDERSIZE_FRAMES_GOOD_RXUNDERSZG_LEN                RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_OVERSIZE_FRAMES_GOOD_RXOVERSZG (R) */
#define RBA_REG_ETH_RX_OVERSIZE_FRAMES_GOOD_RXOVERSZG_POS                  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_OVERSIZE_FRAMES_GOOD_RXOVERSZG_LEN                  RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_64OCTETS_FRAMES_GOOD_BAD_RX64OCTGB (R) */
#define RBA_REG_ETH_RX_64OCTETS_FRAMES_GOOD_BAD_RX64OCTGB_POS              RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_64OCTETS_FRAMES_GOOD_BAD_RX64OCTGB_LEN              RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_65TO127OCTETS_FRAMES_GOOD_BAD_RX65_127OCTGB (R) */
#define RBA_REG_ETH_RX_65TO127OCTETS_FRAMES_GOOD_BAD_RX65_127OCTGB_POS     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_65TO127OCTETS_FRAMES_GOOD_BAD_RX65_127OCTGB_LEN     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_128TO255OCTETS_FRAMES_GOOD_BAD_RX128_255OCTGB (R) */
#define RBA_REG_ETH_RX_128TO255OCTETS_FRAMES_GOOD_BAD_RX128_255OCTGB_POS   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_128TO255OCTETS_FRAMES_GOOD_BAD_RX128_255OCTGB_LEN   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_256TO511OCTETS_FRAMES_GOOD_BAD_RX256_511OCTGB (R) */
#define RBA_REG_ETH_RX_256TO511OCTETS_FRAMES_GOOD_BAD_RX256_511OCTGB_POS   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_256TO511OCTETS_FRAMES_GOOD_BAD_RX256_511OCTGB_LEN   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_512TO1023OCTETS_FRAMES_GOOD_BAD_RX512_1023OCTGB (R) */
#define RBA_REG_ETH_RX_512TO1023OCTETS_FRAMES_GOOD_BAD_RX512_1023OCTGB_POS RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_512TO1023OCTETS_FRAMES_GOOD_BAD_RX512_1023OCTGB_LEN RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_1024TOMAXOCTETS_FRAMES_GOOD_BAD_RX1024_MAXOCTGB (R) */
#define RBA_REG_ETH_RX_1024TOMAXOCTETS_FRAMES_GOOD_BAD_RX1024_MAXOCTGB_POS RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_1024TOMAXOCTETS_FRAMES_GOOD_BAD_RX1024_MAXOCTGB_LEN RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_UNICAST_FRAMES_GOOD_RXUCASTG (R) */
#define RBA_REG_ETH_RX_UNICAST_FRAMES_GOOD_RXUCASTG_POS                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_UNICAST_FRAMES_GOOD_RXUCASTG_LEN                    RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_LENGTH_ERROR_FRAMES_RXLENERR (R) */
#define RBA_REG_ETH_RX_LENGTH_ERROR_FRAMES_RXLENERR_POS                    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_LENGTH_ERROR_FRAMES_RXLENERR_LEN                    RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_OUT_OF_RANGE_TYPE_FRAMES_RXOUTOFRNG (R) */
#define RBA_REG_ETH_RX_OUT_OF_RANGE_TYPE_FRAMES_RXOUTOFRNG_POS             RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_OUT_OF_RANGE_TYPE_FRAMES_RXOUTOFRNG_LEN             RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_PAUSE_FRAMES_RXPAUSEFRM (R) */
#define RBA_REG_ETH_RX_PAUSE_FRAMES_RXPAUSEFRM_POS                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_PAUSE_FRAMES_RXPAUSEFRM_LEN                         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_FIFO_OVERFLOW_FRAMES_RXFIFOOVFL (R) */
#define RBA_REG_ETH_RX_FIFO_OVERFLOW_FRAMES_RXFIFOOVFL_POS                 RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_FIFO_OVERFLOW_FRAMES_RXFIFOOVFL_LEN                 RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_VLAN_FRAMES_GOOD_BAD_RXVLANFRGB (R) */
#define RBA_REG_ETH_RX_VLAN_FRAMES_GOOD_BAD_RXVLANFRGB_POS                 RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_VLAN_FRAMES_GOOD_BAD_RXVLANFRGB_LEN                 RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_WATCHDOG_ERROR_FRAMES_RXWDGERR (R) */
#define RBA_REG_ETH_RX_WATCHDOG_ERROR_FRAMES_RXWDGERR_POS                  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_WATCHDOG_ERROR_FRAMES_RXWDGERR_LEN                  RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_RECEIVE_ERROR_FRAMES_RXRCVERR (R) */
#define RBA_REG_ETH_RX_RECEIVE_ERROR_FRAMES_RXRCVERR_POS                   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_RECEIVE_ERROR_FRAMES_RXRCVERR_LEN                   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RX_CONTROL_FRAMES_GOOD_RXCTRLG (R) */
#define RBA_REG_ETH_RX_CONTROL_FRAMES_GOOD_RXCTRLG_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RX_CONTROL_FRAMES_GOOD_RXCTRLG_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4GFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4GFIM_POS          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4GFIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4HERFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4HERFIM_POS        RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4HERFIM_LEN        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4NOPAYFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4NOPAYFIM_POS      RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4NOPAYFIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4FRAGFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4FRAGFIM_POS       RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4FRAGFIM_LEN       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4UDSBLFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4UDSBLFIM_POS      RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4UDSBLFIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6GFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6GFIM_POS          RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6GFIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6HERFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6HERFIM_POS        RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6HERFIM_LEN        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6NOPAYFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6NOPAYFIM_POS      RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6NOPAYFIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPGFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPGFIM_POS           RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPGFIM_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPERFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPERFIM_POS          RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPERFIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPGFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPGFIM_POS           RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPGFIM_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPERFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPERFIM_POS          RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPERFIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPGFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPGFIM_POS          RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPGFIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPERFIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPERFIM_POS         RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPERFIM_LEN         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4GOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4GOIM_POS          RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4GOIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4HEROIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4HEROIM_POS        RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4HEROIM_LEN        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4NOPAYOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4NOPAYOIM_POS      RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4NOPAYOIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4FRAGOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4FRAGOIM_POS       RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4FRAGOIM_LEN       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4UDSBLOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4UDSBLOIM_POS      RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV4UDSBLOIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6GOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6GOIM_POS          RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6GOIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6HEROIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6HEROIM_POS        RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6HEROIM_LEN        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6NOPAYOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6NOPAYOIM_POS      RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXIPV6NOPAYOIM_LEN      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPGOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPGOIM_POS           RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPGOIM_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPEROIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPEROIM_POS          RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXUDPEROIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPGOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPGOIM_POS           RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPGOIM_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPEROIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPEROIM_POS          RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXTCPEROIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPGOIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPGOIM_POS          RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPGOIM_LEN          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPEROIM (RW) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPEROIM_POS         RBA_REG_ETH_UL(29)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_MASK_RXICMPEROIM_LEN         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4GFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4GFIS_POS               RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4GFIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4HERFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4HERFIS_POS             RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4HERFIS_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4NOPAYFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4NOPAYFIS_POS           RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4NOPAYFIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4FRAGFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4FRAGFIS_POS            RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4FRAGFIS_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4UDSBLFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4UDSBLFIS_POS           RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4UDSBLFIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6GFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6GFIS_POS               RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6GFIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6HERFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6HERFIS_POS             RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6HERFIS_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6NOPAYFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6NOPAYFIS_POS           RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6NOPAYFIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPGFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPGFIS_POS                RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPGFIS_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPERFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPERFIS_POS               RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPERFIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPGFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPGFIS_POS                RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPGFIS_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPERFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPERFIS_POS               RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPERFIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPGFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPGFIS_POS               RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPGFIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPERFIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPERFIS_POS              RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPERFIS_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4GOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4GOIS_POS               RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4GOIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4HEROIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4HEROIS_POS             RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4HEROIS_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4NOPAYOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4NOPAYOIS_POS           RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4NOPAYOIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4FRAGOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4FRAGOIS_POS            RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4FRAGOIS_LEN            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4UDSBLOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4UDSBLOIS_POS           RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV4UDSBLOIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6GOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6GOIS_POS               RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6GOIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6HEROIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6HEROIS_POS             RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6HEROIS_LEN             RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6NOPAYOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6NOPAYOIS_POS           RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXIPV6NOPAYOIS_LEN           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPGOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPGOIS_POS                RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPGOIS_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPEROIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPEROIS_POS               RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXUDPEROIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPGOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPGOIS_POS                RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPGOIS_LEN                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPEROIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPEROIS_POS               RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXTCPEROIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPGOIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPGOIS_POS               RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPGOIS_LEN               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPEROIS (R) */
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPEROIS_POS              RBA_REG_ETH_UL(29)
#define RBA_REG_ETH_MMC_IPC_RECEIVE_INTERRUPT_RXICMPEROIS_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_RXIPV4_GOOD_FRAMES_RXIPV4GDFRM (R) */
#define RBA_REG_ETH_RXIPV4_GOOD_FRAMES_RXIPV4GDFRM_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_GOOD_FRAMES_RXIPV4GDFRM_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_HEADER_ERROR_FRAMES_RXIPV4HDRERRFRM (R) */
#define RBA_REG_ETH_RXIPV4_HEADER_ERROR_FRAMES_RXIPV4HDRERRFRM_POS         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_HEADER_ERROR_FRAMES_RXIPV4HDRERRFRM_LEN         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_NO_PAYLOAD_FRAMES_RXIPV4NOPAYFRM (R) */
#define RBA_REG_ETH_RXIPV4_NO_PAYLOAD_FRAMES_RXIPV4NOPAYFRM_POS            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_NO_PAYLOAD_FRAMES_RXIPV4NOPAYFRM_LEN            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_FRAGMENTED_FRAMES_RXIPV4FRAGFRM (R) */
#define RBA_REG_ETH_RXIPV4_FRAGMENTED_FRAMES_RXIPV4FRAGFRM_POS             RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_FRAGMENTED_FRAMES_RXIPV4FRAGFRM_LEN             RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_UDP_CHECKSUM_DISABLED_FRAMES_RXIPV4UDSBLFRM (R) */
#define RBA_REG_ETH_RXIPV4_UDP_CHECKSUM_DISABLED_FRAMES_RXIPV4UDSBLFRM_POS RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_UDP_CHECKSUM_DISABLED_FRAMES_RXIPV4UDSBLFRM_LEN RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV6_GOOD_FRAMES_RXIPV6GDFRM (R) */
#define RBA_REG_ETH_RXIPV6_GOOD_FRAMES_RXIPV6GDFRM_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV6_GOOD_FRAMES_RXIPV6GDFRM_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV6_HEADER_ERROR_FRAMES_RXIPV6HDRERRFRM (R) */
#define RBA_REG_ETH_RXIPV6_HEADER_ERROR_FRAMES_RXIPV6HDRERRFRM_POS         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV6_HEADER_ERROR_FRAMES_RXIPV6HDRERRFRM_LEN         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV6_NO_PAYLOAD_FRAMES_RXIPV6NOPAYFRM (R) */
#define RBA_REG_ETH_RXIPV6_NO_PAYLOAD_FRAMES_RXIPV6NOPAYFRM_POS            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV6_NO_PAYLOAD_FRAMES_RXIPV6NOPAYFRM_LEN            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXUDP_GOOD_FRAMES_RXUDPGDFRM (R) */
#define RBA_REG_ETH_RXUDP_GOOD_FRAMES_RXUDPGDFRM_POS                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXUDP_GOOD_FRAMES_RXUDPGDFRM_LEN                       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXUDP_ERROR_FRAMES_RXUDPERRFRM (R) */
#define RBA_REG_ETH_RXUDP_ERROR_FRAMES_RXUDPERRFRM_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXUDP_ERROR_FRAMES_RXUDPERRFRM_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXTCP_GOOD_FRAMES_RXTCPGDFRM (R) */
#define RBA_REG_ETH_RXTCP_GOOD_FRAMES_RXTCPGDFRM_POS                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXTCP_GOOD_FRAMES_RXTCPGDFRM_LEN                       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXTCP_ERROR_FRAMES_RXTCPERRFRM (R) */
#define RBA_REG_ETH_RXTCP_ERROR_FRAMES_RXTCPERRFRM_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXTCP_ERROR_FRAMES_RXTCPERRFRM_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXICMP_GOOD_FRAMES_RXICMPGDFRM (R) */
#define RBA_REG_ETH_RXICMP_GOOD_FRAMES_RXICMPGDFRM_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXICMP_GOOD_FRAMES_RXICMPGDFRM_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXICMP_ERROR_FRAMES_RXICMPERRFRM (R) */
#define RBA_REG_ETH_RXICMP_ERROR_FRAMES_RXICMPERRFRM_POS                   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXICMP_ERROR_FRAMES_RXICMPERRFRM_LEN                   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_GOOD_OCTETS_RXIPV4GDOCT (R) */
#define RBA_REG_ETH_RXIPV4_GOOD_OCTETS_RXIPV4GDOCT_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_GOOD_OCTETS_RXIPV4GDOCT_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_HEADER_ERROR_OCTETS_RXIPV4HDRERROCT (R) */
#define RBA_REG_ETH_RXIPV4_HEADER_ERROR_OCTETS_RXIPV4HDRERROCT_POS         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_HEADER_ERROR_OCTETS_RXIPV4HDRERROCT_LEN         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_NO_PAYLOAD_OCTETS_RXIPV4NOPAYOCT (R) */
#define RBA_REG_ETH_RXIPV4_NO_PAYLOAD_OCTETS_RXIPV4NOPAYOCT_POS            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_NO_PAYLOAD_OCTETS_RXIPV4NOPAYOCT_LEN            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_FRAGMENTED_OCTETS_RXIPV4FRAGOCT (R) */
#define RBA_REG_ETH_RXIPV4_FRAGMENTED_OCTETS_RXIPV4FRAGOCT_POS             RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_FRAGMENTED_OCTETS_RXIPV4FRAGOCT_LEN             RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV4_UDP_CHECKSUM_DISABLE_OCTETS_RXIPV4UDSBLOCT (R) */
#define RBA_REG_ETH_RXIPV4_UDP_CHECKSUM_DISABLE_OCTETS_RXIPV4UDSBLOCT_POS  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV4_UDP_CHECKSUM_DISABLE_OCTETS_RXIPV4UDSBLOCT_LEN  RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV6_GOOD_OCTETS_RXIPV6GDOCT (R) */
#define RBA_REG_ETH_RXIPV6_GOOD_OCTETS_RXIPV6GDOCT_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV6_GOOD_OCTETS_RXIPV6GDOCT_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV6_HEADER_ERROR_OCTETS_RXIPV6HDRERROCT (R) */
#define RBA_REG_ETH_RXIPV6_HEADER_ERROR_OCTETS_RXIPV6HDRERROCT_POS         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV6_HEADER_ERROR_OCTETS_RXIPV6HDRERROCT_LEN         RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXIPV6_NO_PAYLOAD_OCTETS_RXIPV6NOPAYOCT (R) */
#define RBA_REG_ETH_RXIPV6_NO_PAYLOAD_OCTETS_RXIPV6NOPAYOCT_POS            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXIPV6_NO_PAYLOAD_OCTETS_RXIPV6NOPAYOCT_LEN            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXUDP_GOOD_OCTETS_RXUDPGDOCT (R) */
#define RBA_REG_ETH_RXUDP_GOOD_OCTETS_RXUDPGDOCT_POS                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXUDP_GOOD_OCTETS_RXUDPGDOCT_LEN                       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXUDP_ERROR_OCTETS_RXUDPERROCT (R) */
#define RBA_REG_ETH_RXUDP_ERROR_OCTETS_RXUDPERROCT_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXUDP_ERROR_OCTETS_RXUDPERROCT_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXTCP_GOOD_OCTETS_RXTCPGDOCT (R) */
#define RBA_REG_ETH_RXTCP_GOOD_OCTETS_RXTCPGDOCT_POS                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXTCP_GOOD_OCTETS_RXTCPGDOCT_LEN                       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXTCP_ERROR_OCTETS_RXTCPERROCT (R) */
#define RBA_REG_ETH_RXTCP_ERROR_OCTETS_RXTCPERROCT_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXTCP_ERROR_OCTETS_RXTCPERROCT_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXICMP_GOOD_OCTETS_RXICMPGDOCT (R) */
#define RBA_REG_ETH_RXICMP_GOOD_OCTETS_RXICMPGDOCT_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXICMP_GOOD_OCTETS_RXICMPGDOCT_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RXICMP_ERROR_OCTETS_RXICMPERROCT (R) */
#define RBA_REG_ETH_RXICMP_ERROR_OCTETS_RXICMPERROCT_POS                   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RXICMP_ERROR_OCTETS_RXICMPERROCT_LEN                   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSENA (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSENA_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSENA_LEN                            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSCFUPDT (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSCFUPDT_POS                         RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSCFUPDT_LEN                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSINIT (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSINIT_POS                           RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSINIT_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSUPDT (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSUPDT_POS                           RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSUPDT_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSTRIG (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSTRIG_POS                           RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSTRIG_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSADDREG (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSADDREG_POS                         RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSADDREG_LEN                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSENALL (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSENALL_POS                          RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSENALL_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSCTRLSSR (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSCTRLSSR_POS                        RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSCTRLSSR_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSVER2ENA (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSVER2ENA_POS                        RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSVER2ENA_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPENA (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPENA_POS                          RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPENA_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPV6ENA (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPV6ENA_POS                        RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPV6ENA_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPV4ENA (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPV4ENA_POS                        RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSIPV4ENA_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSEVNTENA (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSEVNTENA_POS                        RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSEVNTENA_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSMSTRENA (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSMSTRENA_POS                        RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSMSTRENA_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_SNAPTYPSEL (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_SNAPTYPSEL_POS                       RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_SNAPTYPSEL_LEN                       RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_TSENMACADDR (RW) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSENMACADDR_POS                      RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_TSENMACADDR_LEN                      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_ATSFC (R) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSFC_POS                            RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSFC_LEN                            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN0 (R) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN0_POS                           RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN0_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN1 (R) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN1_POS                           RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN1_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN2 (R) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN2_POS                           RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN2_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN3 (R) */
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN3_POS                           RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_TIMESTAMP_CONTROL_ATSEN3_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_SUB_SECOND_INCREMENT_SSINC (RW) */
#define RBA_REG_ETH_SUB_SECOND_INCREMENT_SSINC_POS                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_SUB_SECOND_INCREMENT_SSINC_LEN                         RBA_REG_ETH_UL(8)

/* RBA_REG_ETH_SYSTEM_TIME_SECONDS_TSS (R) */
#define RBA_REG_ETH_SYSTEM_TIME_SECONDS_TSS_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_SYSTEM_TIME_SECONDS_TSS_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_TSSS (R) */
#define RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_TSSS_POS                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_TSSS_LEN                       RBA_REG_ETH_UL(31)

/* RBA_REG_ETH_SYSTEM_TIME_SECONDS_UPDATE_TSS (RW) */
#define RBA_REG_ETH_SYSTEM_TIME_SECONDS_UPDATE_TSS_POS                     RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_SYSTEM_TIME_SECONDS_UPDATE_TSS_LEN                     RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_UPDATE_TSSS (RW) */
#define RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_UPDATE_TSSS_POS                RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_UPDATE_TSSS_LEN                RBA_REG_ETH_UL(31)

/* RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_UPDATE_ADDSUB (RW) */
#define RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_UPDATE_ADDSUB_POS              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_SYSTEM_TIME_NANOSECONDS_UPDATE_ADDSUB_LEN              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_ADDEND_TSAR (RW) */
#define RBA_REG_ETH_TIMESTAMP_ADDEND_TSAR_POS                              RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TIMESTAMP_ADDEND_TSAR_LEN                              RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TARGET_TIME_SECONDS_TSTR (RW) */
#define RBA_REG_ETH_TARGET_TIME_SECONDS_TSTR_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TARGET_TIME_SECONDS_TSTR_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_TARGET_TIME_NANOSECONDS_TTSLO (RW) */
#define RBA_REG_ETH_TARGET_TIME_NANOSECONDS_TTSLO_POS                      RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TARGET_TIME_NANOSECONDS_TTSLO_LEN                      RBA_REG_ETH_UL(31)

/* RBA_REG_ETH_TARGET_TIME_NANOSECONDS_TRGTBUSY (R) */
#define RBA_REG_ETH_TARGET_TIME_NANOSECONDS_TRGTBUSY_POS                   RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_TARGET_TIME_NANOSECONDS_TRGTBUSY_LEN                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_SYSTEM_TIME_HIGHER_WORD_SECONDS_TSHWR (RW) */
#define RBA_REG_ETH_SYSTEM_TIME_HIGHER_WORD_SECONDS_TSHWR_POS              RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_SYSTEM_TIME_HIGHER_WORD_SECONDS_TSHWR_LEN              RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSSOVF (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSSOVF_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSSOVF_LEN                            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT_POS                           RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT_LEN                           RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_AUXTSTRIG (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_AUXTSTRIG_POS                         RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_TIMESTAMP_STATUS_AUXTSTRIG_LEN                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR_POS                         RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR_LEN                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT1 (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT1_POS                          RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT1_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR1 (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR1_POS                        RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR1_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT2 (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT2_POS                          RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT2_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR2 (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR2_POS                        RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR2_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT3 (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT3_POS                          RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTARGT3_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR3 (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR3_POS                        RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_TIMESTAMP_STATUS_TSTRGTERR3_LEN                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_ATSSTN (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_ATSSTN_POS                            RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_TIMESTAMP_STATUS_ATSSTN_LEN                            RBA_REG_ETH_UL(4)

/* RBA_REG_ETH_TIMESTAMP_STATUS_ATSSTM (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_ATSSTM_POS                            RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_TIMESTAMP_STATUS_ATSSTM_LEN                            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_TIMESTAMP_STATUS_ATSNS (R) */
#define RBA_REG_ETH_TIMESTAMP_STATUS_ATSNS_POS                             RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_TIMESTAMP_STATUS_ATSNS_LEN                             RBA_REG_ETH_UL(5)

/* RBA_REG_ETH_PPS_CONTROL_PPSCTRL_PPSCMD (RW) */
#define RBA_REG_ETH_PPS_CONTROL_PPSCTRL_PPSCMD_POS                         RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_PPS_CONTROL_PPSCTRL_PPSCMD_LEN                         RBA_REG_ETH_UL(4)

/* RBA_REG_ETH_PPS_CONTROL_PPSEN0 (R) */
#define RBA_REG_ETH_PPS_CONTROL_PPSEN0_POS                                 RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_PPS_CONTROL_PPSEN0_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL0 (R) */
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL0_POS                            RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL0_LEN                            RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_PPS_CONTROL_PPSCMD1 (R) */
#define RBA_REG_ETH_PPS_CONTROL_PPSCMD1_POS                                RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_PPS_CONTROL_PPSCMD1_LEN                                RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL1 (R) */
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL1_POS                            RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL1_LEN                            RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_PPS_CONTROL_PPSCMD2 (R) */
#define RBA_REG_ETH_PPS_CONTROL_PPSCMD2_POS                                RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_PPS_CONTROL_PPSCMD2_LEN                                RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL2 (R) */
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL2_POS                            RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL2_LEN                            RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_PPS_CONTROL_PPSCMD3 (R) */
#define RBA_REG_ETH_PPS_CONTROL_PPSCMD3_POS                                RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_PPS_CONTROL_PPSCMD3_LEN                                RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL3 (R) */
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL3_POS                            RBA_REG_ETH_UL(29)
#define RBA_REG_ETH_PPS_CONTROL_TRGTMODSEL3_LEN                            RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_MAC_ADDRESS16_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS16_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS16_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS16_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS16_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS16_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS16_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS16_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS17_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS17_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS17_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS17_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS17_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS17_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS17_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS17_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS18_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS18_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS18_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS18_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS18_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS18_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS18_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS18_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS19_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS19_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS19_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS19_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS19_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS19_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS19_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS19_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS20_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS20_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS20_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS20_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS20_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS20_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS20_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS20_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS21_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS21_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS21_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS21_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS21_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS21_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS21_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS21_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS22_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS22_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS22_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS22_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS22_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS22_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS22_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS22_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS23_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS23_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS23_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS23_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS23_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS23_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS23_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS23_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS24_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS24_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS24_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS24_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS24_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS24_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS24_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS24_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS25_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS25_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS25_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS25_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS25_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS25_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS25_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS25_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS26_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS26_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS26_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS26_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS26_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS26_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS26_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS26_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS27_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS27_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS27_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS27_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS27_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS27_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS27_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS27_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS28_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS28_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS28_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS28_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS28_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS28_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS28_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS28_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS29_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS29_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS29_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS29_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS29_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS29_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS29_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS29_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS30_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS30_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS30_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS30_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS30_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS30_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS30_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS30_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_MAC_ADDRESS31_HIGH_ADDRHI (RW) */
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_ADDRHI_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_ADDRHI_LEN                          RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MAC_ADDRESS31_HIGH_MBC (RW) */
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_MBC_POS                             RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_MBC_LEN                             RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_MAC_ADDRESS31_HIGH_SA (RW) */
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_SA_POS                              RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_SA_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS31_HIGH_AE (RW) */
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_AE_POS                              RBA_REG_ETH_UL(31)
#define RBA_REG_ETH_MAC_ADDRESS31_HIGH_AE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MAC_ADDRESS31_LOW_ADDRLO (RW) */
#define RBA_REG_ETH_MAC_ADDRESS31_LOW_ADDRLO_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MAC_ADDRESS31_LOW_ADDRLO_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_BUS_MODE_SWR (RW) */
#define RBA_REG_ETH_BUS_MODE_SWR_POS                                       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_BUS_MODE_SWR_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_DA (RW) */
#define RBA_REG_ETH_BUS_MODE_DA_POS                                        RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_BUS_MODE_DA_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_DSL (RW) */
#define RBA_REG_ETH_BUS_MODE_DSL_POS                                       RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_BUS_MODE_DSL_LEN                                       RBA_REG_ETH_UL(5)

/* RBA_REG_ETH_BUS_MODE_ATDS (RW) */
#define RBA_REG_ETH_BUS_MODE_ATDS_POS                                      RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_BUS_MODE_ATDS_LEN                                      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_PBL (RW) */
#define RBA_REG_ETH_BUS_MODE_PBL_POS                                       RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_BUS_MODE_PBL_LEN                                       RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_BUS_MODE_PR (RW) */
#define RBA_REG_ETH_BUS_MODE_PR_POS                                        RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_BUS_MODE_PR_LEN                                        RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_BUS_MODE_FB (RW) */
#define RBA_REG_ETH_BUS_MODE_FB_POS                                        RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_BUS_MODE_FB_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_RPBL (RW) */
#define RBA_REG_ETH_BUS_MODE_RPBL_POS                                      RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_BUS_MODE_RPBL_LEN                                      RBA_REG_ETH_UL(6)

/* RBA_REG_ETH_BUS_MODE_USP (RW) */
#define RBA_REG_ETH_BUS_MODE_USP_POS                                       RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_BUS_MODE_USP_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_PBLX8 (RW) */
#define RBA_REG_ETH_BUS_MODE_PBLX8_POS                                     RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_BUS_MODE_PBLX8_LEN                                     RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_AAL (RW) */
#define RBA_REG_ETH_BUS_MODE_AAL_POS                                       RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_BUS_MODE_AAL_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_MB (RW) */
#define RBA_REG_ETH_BUS_MODE_MB_POS                                        RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_BUS_MODE_MB_LEN                                        RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_TXPR (RW) */
#define RBA_REG_ETH_BUS_MODE_TXPR_POS                                      RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_BUS_MODE_TXPR_LEN                                      RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_BUS_MODE_PRWG (R) */
#define RBA_REG_ETH_BUS_MODE_PRWG_POS                                      RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_BUS_MODE_PRWG_LEN                                      RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_TRANSMIT_POLL_DEMAND_TPD (RW) */
#define RBA_REG_ETH_TRANSMIT_POLL_DEMAND_TPD_POS                           RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_TRANSMIT_POLL_DEMAND_TPD_LEN                           RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RECEIVE_POLL_DEMAND_RPD (RW) */
#define RBA_REG_ETH_RECEIVE_POLL_DEMAND_RPD_POS                            RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RECEIVE_POLL_DEMAND_RPD_LEN                            RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_RECEIVE_DESCRIPTOR_LIST_ADDRESS_RDESLA_32BIT (RW) */
#define RBA_REG_ETH_RECEIVE_DESCRIPTOR_LIST_ADDRESS_RDESLA_32BIT_POS       RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_RECEIVE_DESCRIPTOR_LIST_ADDRESS_RDESLA_32BIT_LEN       RBA_REG_ETH_UL(30)

/* RBA_REG_ETH_TRANSMIT_DESCRIPTOR_LIST_ADDRESS_TDESLA_32BIT (RW) */
#define RBA_REG_ETH_TRANSMIT_DESCRIPTOR_LIST_ADDRESS_TDESLA_32BIT_POS      RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_TRANSMIT_DESCRIPTOR_LIST_ADDRESS_TDESLA_32BIT_LEN      RBA_REG_ETH_UL(30)

/* RBA_REG_ETH_STATUS_TI (RW) */
#define RBA_REG_ETH_STATUS_TI_POS                                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_STATUS_TI_LEN                                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_TPS (RW) */
#define RBA_REG_ETH_STATUS_TPS_POS                                         RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_STATUS_TPS_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_TU (RW) */
#define RBA_REG_ETH_STATUS_TU_POS                                          RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_STATUS_TU_LEN                                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_TJT (RW) */
#define RBA_REG_ETH_STATUS_TJT_POS                                         RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_STATUS_TJT_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_OVF (RW) */
#define RBA_REG_ETH_STATUS_OVF_POS                                         RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_STATUS_OVF_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_UNF (RW) */
#define RBA_REG_ETH_STATUS_UNF_POS                                         RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_STATUS_UNF_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_RI (RW) */
#define RBA_REG_ETH_STATUS_RI_POS                                          RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_STATUS_RI_LEN                                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_RU (RW) */
#define RBA_REG_ETH_STATUS_RU_POS                                          RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_STATUS_RU_LEN                                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_RPS (RW) */
#define RBA_REG_ETH_STATUS_RPS_POS                                         RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_STATUS_RPS_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_RWT (RW) */
#define RBA_REG_ETH_STATUS_RWT_POS                                         RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_STATUS_RWT_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_ETI (RW) */
#define RBA_REG_ETH_STATUS_ETI_POS                                         RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_STATUS_ETI_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_FBI (RW) */
#define RBA_REG_ETH_STATUS_FBI_POS                                         RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_STATUS_FBI_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_ERI (RW) */
#define RBA_REG_ETH_STATUS_ERI_POS                                         RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_STATUS_ERI_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_AIS (RW) */
#define RBA_REG_ETH_STATUS_AIS_POS                                         RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_STATUS_AIS_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_NIS (RW) */
#define RBA_REG_ETH_STATUS_NIS_POS                                         RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_STATUS_NIS_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_RS (R) */
#define RBA_REG_ETH_STATUS_RS_POS                                          RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_STATUS_RS_LEN                                          RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_STATUS_TS (R) */
#define RBA_REG_ETH_STATUS_TS_POS                                          RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_STATUS_TS_LEN                                          RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_STATUS_EB (R) */
#define RBA_REG_ETH_STATUS_EB_POS                                          RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_STATUS_EB_LEN                                          RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_STATUS_GLI (R) */
#define RBA_REG_ETH_STATUS_GLI_POS                                         RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_STATUS_GLI_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_GMI (R) */
#define RBA_REG_ETH_STATUS_GMI_POS                                         RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_STATUS_GMI_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_GPI (R) */
#define RBA_REG_ETH_STATUS_GPI_POS                                         RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_STATUS_GPI_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_TTI (R) */
#define RBA_REG_ETH_STATUS_TTI_POS                                         RBA_REG_ETH_UL(29)
#define RBA_REG_ETH_STATUS_TTI_LEN                                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_STATUS_GLPII (R) */
#define RBA_REG_ETH_STATUS_GLPII_POS                                       RBA_REG_ETH_UL(30)
#define RBA_REG_ETH_STATUS_GLPII_LEN                                       RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_SR (RW) */
#define RBA_REG_ETH_OPERATION_MODE_SR_POS                                  RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_OPERATION_MODE_SR_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_OSF (RW) */
#define RBA_REG_ETH_OPERATION_MODE_OSF_POS                                 RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_OPERATION_MODE_OSF_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_RTC (RW) */
#define RBA_REG_ETH_OPERATION_MODE_RTC_POS                                 RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_OPERATION_MODE_RTC_LEN                                 RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_OPERATION_MODE_FUF (RW) */
#define RBA_REG_ETH_OPERATION_MODE_FUF_POS                                 RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_OPERATION_MODE_FUF_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_FEF (RW) */
#define RBA_REG_ETH_OPERATION_MODE_FEF_POS                                 RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_OPERATION_MODE_FEF_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_EFC (RW) */
#define RBA_REG_ETH_OPERATION_MODE_EFC_POS                                 RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_OPERATION_MODE_EFC_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_RFA (RW) */
#define RBA_REG_ETH_OPERATION_MODE_RFA_POS                                 RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_OPERATION_MODE_RFA_LEN                                 RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_OPERATION_MODE_RFD (RW) */
#define RBA_REG_ETH_OPERATION_MODE_RFD_POS                                 RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_OPERATION_MODE_RFD_LEN                                 RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_OPERATION_MODE_ST (RW) */
#define RBA_REG_ETH_OPERATION_MODE_ST_POS                                  RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_OPERATION_MODE_ST_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_TTC (RW) */
#define RBA_REG_ETH_OPERATION_MODE_TTC_POS                                 RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_OPERATION_MODE_TTC_LEN                                 RBA_REG_ETH_UL(3)

/* RBA_REG_ETH_OPERATION_MODE_FTF (RW) */
#define RBA_REG_ETH_OPERATION_MODE_FTF_POS                                 RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_OPERATION_MODE_FTF_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_TSF (RW) */
#define RBA_REG_ETH_OPERATION_MODE_TSF_POS                                 RBA_REG_ETH_UL(21)
#define RBA_REG_ETH_OPERATION_MODE_TSF_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_RFD2 (R) */
#define RBA_REG_ETH_OPERATION_MODE_RFD2_POS                                RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_OPERATION_MODE_RFD2_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_RFA2 (R) */
#define RBA_REG_ETH_OPERATION_MODE_RFA2_POS                                RBA_REG_ETH_UL(23)
#define RBA_REG_ETH_OPERATION_MODE_RFA2_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_DFF (RW) */
#define RBA_REG_ETH_OPERATION_MODE_DFF_POS                                 RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_OPERATION_MODE_DFF_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_RSF (RW) */
#define RBA_REG_ETH_OPERATION_MODE_RSF_POS                                 RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_OPERATION_MODE_RSF_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_OPERATION_MODE_DT (RW) */
#define RBA_REG_ETH_OPERATION_MODE_DT_POS                                  RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_OPERATION_MODE_DT_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_TIE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_TIE_POS                               RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_INTERRUPT_ENABLE_TIE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_TSE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_TSE_POS                               RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_INTERRUPT_ENABLE_TSE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_TUE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_TUE_POS                               RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_INTERRUPT_ENABLE_TUE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_TJE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_TJE_POS                               RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_INTERRUPT_ENABLE_TJE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_OVE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_OVE_POS                               RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_INTERRUPT_ENABLE_OVE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_UNE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_UNE_POS                               RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_INTERRUPT_ENABLE_UNE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_RIE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_RIE_POS                               RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_INTERRUPT_ENABLE_RIE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_RUE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_RUE_POS                               RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_INTERRUPT_ENABLE_RUE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_RSE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_RSE_POS                               RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_INTERRUPT_ENABLE_RSE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_RWE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_RWE_POS                               RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_INTERRUPT_ENABLE_RWE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_ETE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_ETE_POS                               RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_INTERRUPT_ENABLE_ETE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_FBE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_FBE_POS                               RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_INTERRUPT_ENABLE_FBE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_ERE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_ERE_POS                               RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_INTERRUPT_ENABLE_ERE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_AIE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_AIE_POS                               RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_INTERRUPT_ENABLE_AIE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_INTERRUPT_ENABLE_NIE (RW) */
#define RBA_REG_ETH_INTERRUPT_ENABLE_NIE_POS                               RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_INTERRUPT_ENABLE_NIE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_MISFRMCNT (R) */
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_MISFRMCNT_POS RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_MISFRMCNT_LEN RBA_REG_ETH_UL(16)

/* RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_MISCNTOVF (R) */
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_MISCNTOVF_POS RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_MISCNTOVF_LEN RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_OVFFRMCNT (R) */
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_OVFFRMCNT_POS RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_OVFFRMCNT_LEN RBA_REG_ETH_UL(11)

/* RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_OVFCNTOVF (R) */
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_OVFCNTOVF_POS RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_MISSED_FRAME_AND_BUFFER_OVERFLOW_COUNTER_OVFCNTOVF_LEN RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_RECEIVE_INTERRUPT_WATCHDOG_TIMER_RIWT (RW) */
#define RBA_REG_ETH_RECEIVE_INTERRUPT_WATCHDOG_TIMER_RIWT_POS              RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_RECEIVE_INTERRUPT_WATCHDOG_TIMER_RIWT_LEN              RBA_REG_ETH_UL(8)

/* RBA_REG_ETH_AHB_OR_AXI_STATUS_AXWHSTS (R) */
#define RBA_REG_ETH_AHB_OR_AXI_STATUS_AXWHSTS_POS                          RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_AHB_OR_AXI_STATUS_AXWHSTS_LEN                          RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_AHB_OR_AXI_STATUS_AXIRDSTS (R) */
#define RBA_REG_ETH_AHB_OR_AXI_STATUS_AXIRDSTS_POS                         RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_AHB_OR_AXI_STATUS_AXIRDSTS_LEN                         RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_CURRENT_HOST_TRANSMIT_DESCRIPTOR_CURTDESAPTR (R) */
#define RBA_REG_ETH_CURRENT_HOST_TRANSMIT_DESCRIPTOR_CURTDESAPTR_POS       RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_CURRENT_HOST_TRANSMIT_DESCRIPTOR_CURTDESAPTR_LEN       RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_CURRENT_HOST_RECEIVE_DESCRIPTOR_CURRDESAPTR (R) */
#define RBA_REG_ETH_CURRENT_HOST_RECEIVE_DESCRIPTOR_CURRDESAPTR_POS        RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_CURRENT_HOST_RECEIVE_DESCRIPTOR_CURRDESAPTR_LEN        RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_CURRENT_HOST_TRANSMIT_BUFFER_ADDRESS_CURTBUFAPTR (R) */
#define RBA_REG_ETH_CURRENT_HOST_TRANSMIT_BUFFER_ADDRESS_CURTBUFAPTR_POS   RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_CURRENT_HOST_TRANSMIT_BUFFER_ADDRESS_CURTBUFAPTR_LEN   RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_CURRENT_HOST_RECEIVE_BUFFER_ADDRESS_CURRBUFAPTR (R) */
#define RBA_REG_ETH_CURRENT_HOST_RECEIVE_BUFFER_ADDRESS_CURRBUFAPTR_POS    RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_CURRENT_HOST_RECEIVE_BUFFER_ADDRESS_CURRBUFAPTR_LEN    RBA_REG_ETH_UL(32)

/* RBA_REG_ETH_HW_FEATURE_MIISEL (R) */
#define RBA_REG_ETH_HW_FEATURE_MIISEL_POS                                  RBA_REG_ETH_UL(0)
#define RBA_REG_ETH_HW_FEATURE_MIISEL_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_GMIISEL (R) */
#define RBA_REG_ETH_HW_FEATURE_GMIISEL_POS                                 RBA_REG_ETH_UL(1)
#define RBA_REG_ETH_HW_FEATURE_GMIISEL_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_HDSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_HDSEL_POS                                   RBA_REG_ETH_UL(2)
#define RBA_REG_ETH_HW_FEATURE_HDSEL_LEN                                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_EXTHASHEN (R) */
#define RBA_REG_ETH_HW_FEATURE_EXTHASHEN_POS                               RBA_REG_ETH_UL(3)
#define RBA_REG_ETH_HW_FEATURE_EXTHASHEN_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_HASHSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_HASHSEL_POS                                 RBA_REG_ETH_UL(4)
#define RBA_REG_ETH_HW_FEATURE_HASHSEL_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_ADDMACADRSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_ADDMACADRSEL_POS                            RBA_REG_ETH_UL(5)
#define RBA_REG_ETH_HW_FEATURE_ADDMACADRSEL_LEN                            RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_PCSSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_PCSSEL_POS                                  RBA_REG_ETH_UL(6)
#define RBA_REG_ETH_HW_FEATURE_PCSSEL_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_L3L4FLTREN (R) */
#define RBA_REG_ETH_HW_FEATURE_L3L4FLTREN_POS                              RBA_REG_ETH_UL(7)
#define RBA_REG_ETH_HW_FEATURE_L3L4FLTREN_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_SMASEL (R) */
#define RBA_REG_ETH_HW_FEATURE_SMASEL_POS                                  RBA_REG_ETH_UL(8)
#define RBA_REG_ETH_HW_FEATURE_SMASEL_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_RWKSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_RWKSEL_POS                                  RBA_REG_ETH_UL(9)
#define RBA_REG_ETH_HW_FEATURE_RWKSEL_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_MGKSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_MGKSEL_POS                                  RBA_REG_ETH_UL(10)
#define RBA_REG_ETH_HW_FEATURE_MGKSEL_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_MMCSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_MMCSEL_POS                                  RBA_REG_ETH_UL(11)
#define RBA_REG_ETH_HW_FEATURE_MMCSEL_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_TSVER1SEL (R) */
#define RBA_REG_ETH_HW_FEATURE_TSVER1SEL_POS                               RBA_REG_ETH_UL(12)
#define RBA_REG_ETH_HW_FEATURE_TSVER1SEL_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_TSVER2SEL (R) */
#define RBA_REG_ETH_HW_FEATURE_TSVER2SEL_POS                               RBA_REG_ETH_UL(13)
#define RBA_REG_ETH_HW_FEATURE_TSVER2SEL_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_EEESEL (R) */
#define RBA_REG_ETH_HW_FEATURE_EEESEL_POS                                  RBA_REG_ETH_UL(14)
#define RBA_REG_ETH_HW_FEATURE_EEESEL_LEN                                  RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_AVSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_AVSEL_POS                                   RBA_REG_ETH_UL(15)
#define RBA_REG_ETH_HW_FEATURE_AVSEL_LEN                                   RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_TXCOESEL (R) */
#define RBA_REG_ETH_HW_FEATURE_TXCOESEL_POS                                RBA_REG_ETH_UL(16)
#define RBA_REG_ETH_HW_FEATURE_TXCOESEL_LEN                                RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_RXTYP1COE (R) */
#define RBA_REG_ETH_HW_FEATURE_RXTYP1COE_POS                               RBA_REG_ETH_UL(17)
#define RBA_REG_ETH_HW_FEATURE_RXTYP1COE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_RXTYP2COE (R) */
#define RBA_REG_ETH_HW_FEATURE_RXTYP2COE_POS                               RBA_REG_ETH_UL(18)
#define RBA_REG_ETH_HW_FEATURE_RXTYP2COE_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_RXFIFOSIZE (RW) */
#define RBA_REG_ETH_HW_FEATURE_RXFIFOSIZE_POS                              RBA_REG_ETH_UL(19)
#define RBA_REG_ETH_HW_FEATURE_RXFIFOSIZE_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_RXCHCNT (R) */
#define RBA_REG_ETH_HW_FEATURE_RXCHCNT_POS                                 RBA_REG_ETH_UL(20)
#define RBA_REG_ETH_HW_FEATURE_RXCHCNT_LEN                                 RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_HW_FEATURE_TXCHCNT (R) */
#define RBA_REG_ETH_HW_FEATURE_TXCHCNT_POS                                 RBA_REG_ETH_UL(22)
#define RBA_REG_ETH_HW_FEATURE_TXCHCNT_LEN                                 RBA_REG_ETH_UL(2)

/* RBA_REG_ETH_HW_FEATURE_ENHDESSEL (R) */
#define RBA_REG_ETH_HW_FEATURE_ENHDESSEL_POS                               RBA_REG_ETH_UL(24)
#define RBA_REG_ETH_HW_FEATURE_ENHDESSEL_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_INTTSEN (R) */
#define RBA_REG_ETH_HW_FEATURE_INTTSEN_POS                                 RBA_REG_ETH_UL(25)
#define RBA_REG_ETH_HW_FEATURE_INTTSEN_LEN                                 RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_FLEXIPPSEN (R) */
#define RBA_REG_ETH_HW_FEATURE_FLEXIPPSEN_POS                              RBA_REG_ETH_UL(26)
#define RBA_REG_ETH_HW_FEATURE_FLEXIPPSEN_LEN                              RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_SAVLANINS (R) */
#define RBA_REG_ETH_HW_FEATURE_SAVLANINS_POS                               RBA_REG_ETH_UL(27)
#define RBA_REG_ETH_HW_FEATURE_SAVLANINS_LEN                               RBA_REG_ETH_UL(1)

/* RBA_REG_ETH_HW_FEATURE_ACTPHYIF (R) */
#define RBA_REG_ETH_HW_FEATURE_ACTPHYIF_POS                                RBA_REG_ETH_UL(28)
#define RBA_REG_ETH_HW_FEATURE_ACTPHYIF_LEN                                RBA_REG_ETH_UL(3)

#endif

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
