/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Xcp$
* $Class_____:H$
* $Name______:XcpOnFr_Types$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _XCPONFR_TYPES_H
#define _XCPONFR_TYPES_H

/***************************************************************************************************
* Includes
***************************************************************************************************/


/***************************************************************************************************
* Defines/Macros
***************************************************************************************************/
/* Data alignment for FlexRay */
#define XCP_FR_PACKET_ALIGNMENT_UNKNOWN       0u
#define XCP_FR_PACKET_ALIGNMENT_8             1u
#define XCP_FR_PACKET_ALIGNMENT_16            2u
#define XCP_FR_PACKET_ALIGNMENT_32            3u

/* Command codes for FlexRay TransportLayer */
#define XCP_FR_TLCMD_FLX_ASSIGN               0xFFu
#define XCP_FR_TLCMD_FLX_ACTIVATE             0xFEu
#define XCP_FR_TLCMD_FLX_DEACTIVATE           0xFDu
#define XCP_FR_TLCMD_GET_DAQ_FLX_BUF          0xFCu
#define XCP_FR_TLCMD_SET_DAQ_FLX_BUF          0xFBu


/***************************************************************************************************
* Type definitions
***************************************************************************************************/
/*--------------------------------------------------------------------------------------------------
  FR TransportLayer commands structures
--------------------------------------------------------------------------------------------------*/
/* FLX_ASSIGN */

#define XCP_CMD_FR_ASSIGN_LENGTH                  12u
typedef struct
{
  uint8   CommandCode_u8;                         /**< 0xF2 */
  uint8   TLCommandCode_u8;                       /**< 0xFF */
  uint8   FlxBuf_u8;                              /**< FlexRay Buffer Id */
  uint8   PacketType_u8;                          /**< Type of the packet assigned to the buffer */
  uint16  FlxSlotId_u16;                          /**< FlexRay slot Id */
  uint8   Offset_u8;                              /**< Offset */
  uint8   CycleRepetition_u8;                     /**< Cycle repetition */
  uint8   FlxChannel_u8;                          /**< 0 - channel A, 1 - channel B */
  uint8   MaxFlxLenBuf_u8;                        /**< Maximum length of the buffer */
  uint16  HeaderCrc_u16;                          /**< Header CRC */
}Xcp_CmdFrAssign_t;


/* FLX_ACTIVATE */

#define XCP_CMD_FR_ACTIVATE_LENGTH                3u
typedef struct
{
  uint8   CommandCode_u8;                         /**< 0xF2 */
  uint8   TLCommandCode_u8;                       /**< 0xFE */
  uint8   FlxBuf_u8;                              /**< FlexRay Buffer Id */
}Xcp_CmdFrActivate_t;


/* FLX_DEACTIVATE */

#define XCP_CMD_FR_DEACTIVATE_LENGTH              3u
typedef struct
{
  uint8   CommandCode_u8;                         /**< 0xF2 */
  uint8   TLCommandCode_u8;                       /**< 0xFD */
  uint8   FlxBuf_u8;                              /**< FlexRay Buffer Id */
}Xcp_CmdFrDeactivate_t;


/* GET_DAQ_FLX_BUF */

#define XCP_CMD_FR_GET_DAQ_FLX_BUF_LENGTH         4u
typedef struct
{
  uint8   CommandCode_u8;                         /**< 0xF2 */
  uint8   TLCommandCode_u8;                       /**< 0xFC */
  uint16  DaqListNum_u16;                         /**< DAQ list number */
}Xcp_CmdFrGetDaqFlxBuf_t;

#define XCP_RES_FR_GET_DAQ_FLX_BUF_LENGTH         XCP_LENGTH_UNDEFINED
#define XCP_RES_FR_GET_DAQ_FLX_BUF_LENGTH_MIN     3u
typedef struct
{
  uint8   PacketId_u8;                            /**< 0xFF */
  uint8   FlxBufFixed_u8;                         /**< 0 - Buffer can be configured, 1 - buffer is fixed */
  uint8   MaxBuf_u8;                              /**< Maximum number of buffers */
  uint8   FlxBuf_au8[XCP_MAX_CTO-3u];             /**< FlexRay buffer which is assigned to this DAQ List */
}Xcp_ResFrGetDaqFlxBuf_t;


/* SET_DAQ_FLX_BUF */

#define XCP_CMD_FR_SET_DAQ_FLX_BUF_LENGTH         XCP_LENGTH_UNDEFINED
#define XCP_CMD_FR_SET_DAQ_FLX_BUF_LENGTH_MIN     4u
typedef struct
{
  uint8   CommandCode_u8;                         /**< 0xF2 */
  uint8   TLCommandCode_u8;                       /**< 0xFB */
  uint16  DaqListNum_u16;                         /**< DAQ list number */
  uint8   NumOfBuf_u8;                            /**< Number of buffers to be assigned */
  uint8   FlxBuf_au8[XCP_MAX_CTO-5u];             /**< FlexRay buffer which shall be assigned to this DAQ List */
}Xcp_CmdFrSetDaqFlxBuf_t;


/***************************************************************************************************
* Variables
***************************************************************************************************/


/***************************************************************************************************
* Function prototypes
***************************************************************************************************/


#endif   /* #ifndef _XCPONFR_TYPES_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874878;CSCRM00847320;CSCRM00798071;CSCRM00845865;CSCRM00792375;CSCRM0
*   0868191;CSCRM00836960;CSCRM00847319
* 
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00642435;CSCRM00656399;CSCRM00774556;CSCRM00787368;CSCRM00790704;CSCRM0
*   0791627;CSCRM00791628;CSCRM00792217;CSCRM00792218;CSCRM00792220;CSCRM0079222
*   1;CSCRM00792315;CSCRM00792316;CSCRM00792325;CSCRM00;92326;CSCRM00792327;CSCR
*   M00792381;CSCRM00792541;CSCRM00792542;CSCRM00792586;CSCRM00796541;CSCRM00796
*   542;CSCRM00798129;CSCRM00811572;CSCRM00826907;CSCRM00828094;CSCRM00774569;CS
*   CRM00797886;CSCRM00813329;CSCRM00835835
* 
* AR40.15.2.0; 0     01.12.2014 BSH4KOR
*   CSCRM00660595	[XCP] Command: WRITE_DAQ and WRITE_DAQ_MULTIPLE
*   CSCRM00741591	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
*    - test task
*   CSCRM00719480	[XCP] test, testplan, review Command: WRITE_DAQ and 
*   WRITE_DAQ_MULTIPLE
*   CSCRM00739650	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands
*   CSCRM00748177	[XCP] Doxygen shall be done for Xcp
*   CSCRM00747404	[XCP] XCPonFlexRay: necessary bugfixes
*   CSCRM00742177	[XCP] Bugfix Bits in Connect Command
*   CSCRM00751990	[XCP] test & review APIs Xcp_Sendxxx shall be called with 
*   pointer to global variable
*   CSCRM00737687	[XCP] XCPonFlexRay: Add validation checks
*   CSCRM00742178	[XCP] review and test: Bugfix Bits in Connect Command
*   CSCRM00740432	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP
*   CSCRM00745959	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP - Review, 
*   Test
*   CSCRM00751968	[XCP] APIs Xcp_Sendxxx shall be called with pointer to global 
*   variable
*   CSCRM00739653	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands - test
*    task
*   CSCRM00743983	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h
*   CSCRM00743871	[XCP] DAQ commands: commands sequence updated
*   CSCRM00745558	[XCP] Command types shall not use enum
*   CSCRM00740304	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*    - test  task
*   CSCRM00743872	[XCP] DAQ commands: commands sequence updated - test task
*   CSCRM00740302	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*   CSCRM00743986	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h - Review 
*   + Test
*   CSCRM00741587	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
* 
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00729716	[XCP] XCPonFlexRay - Frame concatenation
*   CSCRM00732881	[XCP] XCPonFlexRay - Basic Hardware Testing for updated code
*   CSCRM00737294	XCPonFlexRay - TL commands
*   CSCRM00733591	[XCP] Commands ALLOC_ODT and ALLOC_ODT_ENTRY reworked
*   CSCRM00733593	[XCP] Commands: ALLOC_ODT and ALLOC_ODT_ENTRY rework - review 
*   and test task
*   CSCRM00730030	[ComPtc-Xcp][DGS] ReadProtection in BuildChecksum command
*   CSCRM00718388	[XCP] testplan, test and review: DET check for else paths
*   CSCRM00718387	[XCP] DET check for else paths
*   CSCRM00729564	[XCP]test, review: stim shall store data, if daq is not 
*   running
*   CSCRM00729563	[XCP] stim shall store data, if daq is not running
*   CSCRM00729672	[XCP] Rework FREE_DAQ and ALLOC_DAQ commands
*   CSCRM00729674	[XCP] Rework FREE_DAQ and ALLOC_DAQ commands - review and test
*    task
*   CSCRM00735050	[XCP] Bugfix Alignment of DAQ Buffers
*   CSCRM00735051	[XCP] Review Bugfix Alignment of DAQ Buffers
* 
* AR40.15.0.0; 0     16.10.2014 BSH4KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:XcpOnFr_Types$
**********************************************************************************************************************
</BASDKey>*/
