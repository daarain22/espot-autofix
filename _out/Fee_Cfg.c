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
 * $Namespace_:\Comp\Fee$
 * $Class_____:CT$
 * $Name______:Fee_Cfg$
 * $Variant___:AR40.5.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#include "Fee.h"
#include "Fee_Prv.h"



/* Properties of flash sectors */
CONST (Fee_FlashProp_tst, FEE_CONST) Fee_FlashProp_st[FEE_NUM_FLASH_BANKS_AVAILABLE] = {
	{ FEE_PHYS_SEC_START0, FEE_PHYS_SEC_END0, FEE_LOG_SEC_START0, FEE_LOG_SEC_END0 }, /* sector 0 */
	{ FEE_PHYS_SEC_START1, FEE_PHYS_SEC_END1, FEE_LOG_SEC_START1, FEE_LOG_SEC_END1 }, /* sector 1 */
	{ FEE_PHYS_SEC_START2, FEE_PHYS_SEC_END2, FEE_LOG_SEC_START2, FEE_LOG_SEC_END2 }, /* sector 2 */
	{ FEE_PHYS_SEC_START3, FEE_PHYS_SEC_END3, FEE_LOG_SEC_START3, FEE_LOG_SEC_END3 }, /* sector 3 */
	{ FEE_PHYS_SEC_START4, FEE_PHYS_SEC_END4, FEE_LOG_SEC_START4, FEE_LOG_SEC_END4 }, /* sector 4 */
	{ FEE_PHYS_SEC_START5, FEE_PHYS_SEC_END5, FEE_LOG_SEC_START5, FEE_LOG_SEC_END5 }, /* sector 5 */
};

/* Linked functions of the Fee */
CONST (Fee_LinkedFunctions_tst, FEE_CONST) Fee_LinkedFunctions_cst = 
{
    NULL_PTR
};

/* Block properties for all Fee blocks
 *
 * Status Flags:
 * Block flags will help to specify a more detailed block configuration. The low Byte of these block flags is also stored
 * in the flash (status byte inside the block header). This information (in Flash) can be used to read/write the layout
 * without configuration (PAV, CB).
 *
 *
 *                                                 |<----- Block Status Byte in Block Header ----->|
 * |<---------------------------------------- Block Flags ---------------------------------------->|
 *    F     E     D     C     B     A     9     8  |  7     6     5     4     3     2     1     0  |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 * |     |     |     |     |     |Prio-| Job type  |Ign. |No F.| Rob |Surv.|(Inv)| DataFilter| Sec-|
 * |     |     |     |     |     |rity |           |Blk  |back |Attr.|Attr.|     |    Type   | lvl |
 * +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *
 *
 *  0  ... SecurityLevel      => 0...SingleStorage, 1...DoubleStorage
 * 1+2 ... Data Filter Type   => 0...Dynamic:         Anybody can erase this block (e.g. during migration)
 *                               1...Static:          Only certain users (e.g. repair shops) can erase this block
 *                               2...Permanent:       Only very certain users (e.g. OEM) can erase this block
 *                               3...Super Permanent: Block can never be erased
 *  3 .... Invalid            => 0...Block OK, 1...Block is invalid  --> can be changed by function Fee_InvalidateBlock
 *  4 .... Survival Attribute => 0...No survival, 1... Survival (even without being part of the layout)
 *  5 .... Robustness Attribute (Robustness against data modification during write execution)
 *                            => 0...Deactivated:     No additional checksum is used
 *                            => 1...Activated:       Additional checksum is used
 *  6 .... NoFallback         => 0...Deactivated:     Fallback is allowed     (old copies are not touched)
 *                            => 1...Activated:       Fallback is NOT allowed (old copies are destroyed)
 *  7 .... Ignore Block       => 0...Deactivated:     Block is considered
 *                            => 1...Activated:       Block is ignored
 * 8+9 ... TypeOfBlock        => 0...InternalJob, 1...NvmJob, 2...AdapterJob (e.g. Mx17 Eep adapter)
 *  A .... Priority           => Job priority:        0...FEE_NORMAL_PRIO_E --> FeeImmediateData = No
 *                                                    1...FEE_HIGH_PRIO_E   --> FeeImmediateData = Yes
 */
#ifdef FEE_PRV_USE_ROM_TABLE
const Fee_BlockPropertiesType_tst Fee_BlockProperties_st[FEE_NUM_BLOCKS] = {
#else
Fee_BlockPropertiesType_tst Fee_BlockProperties_st[FEE_NUM_BLOCKS] = {
#endif
	         /* FeeRbBlockPersistentId,  StatusFlags,  BlkLength ,  FeeRbCallbackEnd    ,  FeeRbCallbackError  */
	 /*   0 */{         0x002C         ,   0x0100   ,   0x0004   ,NULL_PTR              ,NULL_PTR               } /* rba_IoExtLib_DrvBlk                      */,
	 /*   1 */{         0x0708         ,   0x0100   ,   0x0008   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_ShutdownTime_Blk                 */,
	 /*   2 */{         0x0A3A         ,   0x0100   ,   0x0008   ,NULL_PTR              ,NULL_PTR               } /* rba_MRly_Diag_StkNvMBlk                  */,
	 /*   3 */{         0x0ADD         ,   0x0100   ,   0x0050   ,NULL_PTR              ,NULL_PTR               } /* rba_Reset_ExtHistBuf_Blk                 */,
	 /*   4 */{         0x0B95         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_Runtime_LifeTimeMax_Eep_Core1        */,
	 /*   5 */{         0x0FB3         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* EpmErr_stErrCntrlNvMBlk                  */,
	 /*   6 */{         0x110A         ,   0x0200   ,   0x0024   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* SLmpCtl_Oil                              */,
	 /*   7 */{         0x1532         ,   0x0201   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* GlbDa_Block                              */,
	 /*   8 */{         0x1922         ,   0x0200   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* CrCData                                  */,
	 /*   9 */{         0x19A3         ,   0x0100   ,   0x000A   ,NULL_PTR              ,NULL_PTR               } /* DCM_RSCOTSN                              */,
	 /*  10 */{         0x1A1C         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_Runtime_LifeTimeMax_Eep_Core0        */,
	 /*  11 */{         0x1AA3         ,   0x0200   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* DRVPRGSWT                                */,
	 /*  12 */{         0x390E         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_Runtime_LifeTimeMax_Eep_Core2        */,
	 /*  13 */{         0x3B13         ,   0x0200   ,   0x00C0   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* FactoryData                              */,
	 /*  14 */{         0x3B3C         ,   0x0201   ,   0x000C   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* APP                                      */,
	 /*  15 */{         0x4236         ,   0x0201   ,   0x0030   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* I15031                                   */,
	 /*  16 */{         0x448D         ,   0x0200   ,   0x0010   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* TrbCh_OffsLrn                            */,
	 /*  17 */{         0x4500         ,   0x0201   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* Airbg                                    */,
	 /*  18 */{         0x4913         ,   0x0100   ,   0x0011   ,NULL_PTR              ,NULL_PTR               } /* DCM_VIN                                  */,
	 /*  19 */{         0x4A95         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1 */,
	 /*  20 */{         0x4B14         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0 */,
	 /*  21 */{         0x4D19         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_States_PostDrive_Prolongers_Blk  */,
	 /*  22 */{         0x5012         ,   0x0100   ,   0x0010   ,NULL_PTR              ,NULL_PTR               } /* rba_Reset_HistBuf_Blk                    */,
	 /*  23 */{         0x5395         ,   0x0100   ,   0x0010   ,NULL_PTR              ,NULL_PTR               } /* DCM_CALIBID                              */,
	 /*  24 */{         0x581E         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2 */,
	 /*  25 */{         0x5B24         ,   0x0201   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* CBData2                                  */,
	 /*  26 */{         0x5C39         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_IrrSwOff_Blk                     */,
	 /*  27 */{         0x64AC         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_States_Wait_Prolongers_Blk       */,
	 /*  28 */{         0x693C         ,   0x0200   ,   0x000C   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* DynTst_Dia                               */,
	 /*  29 */{         0x69B1         ,   0x0100   ,   0x0008   ,NULL_PTR              ,NULL_PTR               } /* DCM_PD                                   */,
	 /*  30 */{         0x6D0A         ,   0x0200   ,   0x000C   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* SLmpCtl_OilStatic                        */,
	 /*  31 */{         0x6D12         ,   0x0200   ,   0x0014   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* EnvramState                              */,
	 /*  32 */{         0x6D84         ,   0x0100   ,   0x0007   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_States_TimeoutHistory_Blk        */,
	 /*  33 */{         0x7126         ,   0x0100   ,   0x0008   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_User_PostDriveScope_Prolongers_Blk */,
	 /*  34 */{         0x7624         ,   0x0101   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* NvM_ConfigId                             */,
	 /*  35 */{         0x7706         ,   0x0201   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* RunIn                                    */,
	 /*  36 */{         0x817C         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_ShutdownCounter_Blk              */,
	 /*  37 */{         0x8642         ,   0x0201   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* CLTHAUTOSTRT                             */,
	 /*  38 */{         0x8FE5         ,   0x0100   ,   0x0004   ,NULL_PTR              ,NULL_PTR               } /* rba_IoExtCy327_Blk                       */,
	 /*  39 */{         0x9E4A         ,   0x0200   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* QSCACTREEP                               */,
	 /*  40 */{         0x9FD3         ,   0x0200   ,   0x0040   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* Veh_Swt                                  */,
	 /*  41 */{         0xA2DF         ,   0x0201   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* EngECU                                   */,
	 /*  42 */{         0xA3D4         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_IrrSwOffTrigEngRun_Blk           */,
	 /*  43 */{         0xA4FB         ,   0x0200   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* BRKDD                                    */,
	 /*  44 */{         0xA870         ,   0x0100   ,   0x0004   ,NULL_PTR              ,NULL_PTR               } /* rba_IoExtLib_IniBlk                      */,
	 /*  45 */{         0xABEB         ,   0x0201   ,   0x0020   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* Diag_Data                                */,
	 /*  46 */{         0xAC7E         ,   0x0200   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* FCACTKHEP                                */,
	 /*  47 */{         0xAD60         ,   0x0100   ,   0x0008   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_User_WaitScope_Prolongers_Blk    */,
	 /*  48 */{         0xB069         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_States_PrepareShutdown_Prolongers_Blk */,
	 /*  49 */{         0xB676         ,   0x0200   ,   0x000C   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* BRKVD                                    */,
	 /*  50 */{         0xBDDD         ,   0x0201   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* SSwtSDat                                 */,
	 /*  51 */{         0xC152         ,   0x0100   ,   0x002C   ,NULL_PTR              ,NULL_PTR               } /* rba_OsShell_LifeTimeRespTimeNvMTable     */,
	 /*  52 */{         0xCDFD         ,   0x0200   ,   0x0008   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* UStbyDia                                 */,
	 /*  53 */{         0xCF42         ,   0x0200   ,   0x0014   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* SupplyMem                                */,
	 /*  54 */{         0xD3E1         ,   0x0220   ,   0x2804   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* Envram                                   */,
	 /*  55 */{         0xDE4E         ,   0x0200   ,   0x002C   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* AvsNoPostDrive                           */,
	 /*  56 */{         0xDF60         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2 */,
	 /*  57 */{         0xECED         ,   0x0201   ,   0x0014   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* DFES_Clear                               */,
	 /*  58 */{         0xED7A         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1 */,
	 /*  59 */{         0xEF78         ,   0x0200   ,   0x0018   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* ThrVlv_OffsLrn                           */,
	 /*  60 */{         0xF0E6         ,   0x0100   ,   0x0190   ,NULL_PTR              ,NULL_PTR               } /* EpmErr_stErrInfoNvMBlk                   */,
	 /*  61 */{         0xF2B3         ,   0x0100   ,   0x0040   ,NULL_PTR              ,NULL_PTR               } /* ECUM_CFG_NVM_BLOCK                       */,
	 /*  62 */{         0xF36D         ,   0x0101   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* rba_IoSigRtc_StopCounter_Blk             */,
	 /*  63 */{         0xF56A         ,   0x0200   ,   0x001C   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* BGFETH_FLDEV                             */,
	 /*  64 */{         0xFBC9         ,   0x0201   ,   0x000C   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* CoVeh                                    */,
	 /*  65 */{         0xFCF3         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0 */,
	 /*  66 */{         0xFF22         ,   0x0201   ,   0x0074   ,&EepAdapt_JobFinished ,&EepAdapt_JobError     } /* EEPData2                                 */,
	 /*  67 */{         0xFF4C         ,   0x0100   ,   0x0008   ,NULL_PTR              ,NULL_PTR               } /* rba_SyC_User_GlobalScope_Prolongers_Blk  */,
};


