/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


#include "Dcm.h"

#include "DcmDspUds_Uds_Prot.h"

#include "ComM_Dcm.h"

#include "DcmDspUds_Rc_Prot.h"

#include "DcmDspUds_Dddi_Prot.h"

#include "DcmDspUds_Rdtc_Priv.h"

#include "DcmDspUds_Er_Prot.h"

#include "DcmDspUds_Wmba_Prot.h"

#include "DcmDspUds_Rmba_Prot.h"

#include "DcmDspUds_Cdtcs_Prot.h"


#include "DcmAppl.h"



/**
 ***************************************************************************************************
            Session Control (DSC) Service
 ***************************************************************************************************
*/
/* Initialization of the parameters for the supported sessions */
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST(Dcm_Dsp_Session_t, DCM_CONST) Dcm_Dsp_Session[DCM_CFG_DSP_NUMSESSIONS] =
{

   /* session configuration for DEFAULT_SESSION*/
   {
		50000,				/* P2 Max time in us */
		5000000,				/* P2* Max time in us */
		0x1,				/* Session ID */
		DCM_NO_BOOT			/* Diagnostic session used for jump to Bootloader */
	},

   /* session configuration for PROGRAMMING_SESSION*/
   {
		50000,				/* P2 Max time in us */
		4900000,				/* P2* Max time in us */
		0x2,				/* Session ID */
		DCM_OEM_BOOT			/* Diagnostic session used for jump to Bootloader */
	},

   /* session configuration for EXTENDED_DIAGNOSTIC_SESSION*/
   {
		50000,				/* P2 Max time in us */
		4900000,				/* P2* Max time in us */
		0x3,				/* Session ID */
		DCM_NO_BOOT			/* Diagnostic session used for jump to Bootloader */
	}
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"



/**
 ***************************************************************************************************
            Security Access (SECA) Service
 ***************************************************************************************************
*/
/* Initialization of the parameters for the supported security */
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST(Dcm_Dsp_Security_t, DCM_CONST) Dcm_Dsp_Security[DCM_CFG_DSP_NUMSECURITY] =
{
   /* security configuration for DCM_SEC_LEV_L1*/
   {
		1000,			/* Delay timer on Power On in DcmTaskTime Counts*/

		1000,			/* Delay time after failed security access in DcmTaskTime Counts */
	    0x4uL,    		/* Allowed Session Level for this security Level*/
		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
		(void*)	&DcmAppl_DcmGetSeed, /* Function for the GetSeed Function */
		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
		(void*)	&DcmAppl_DcmCompareKey, /* Function for the Compare Key Function */
		0x1, 		/* Security Level */
		8,			/* Security Seed size */
		8,			/* Security Key size */
		3,			/* Number of failed security access after which delay time is active */
		0,			/* Number of failed security access after which security is locked */
		0,			/* Size of the Access Data Record in Seed Request */
		USE_SYNCH_FNC			/* Type of interface to obtains Data */
	}
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"





/**
 ***************************************************************************************************
            Read DTC Information service (RDTC)
 ***************************************************************************************************
*/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Configuration of Read DTC Information service */
CONST(Dcm_Dsp_RDTCInfoType, DCM_CONST) DcmDspRDTCInfo[DCM_CFG_NUMRDTCSUBFUNC] =
{
	{
		&Dcm_Dsp_ReportNumberOfDTC,/* Service Handler for Subfunction */
		0x1,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportSupportedDTC,/* Service Handler for Subfunction */
		0x2,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportDTCSnapshotRecordIdentification,/* Service Handler for Subfunction */
		0x3,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportDataRecordByDTCNumber,/* Service Handler for Subfunction */
		0x4,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportDataRecordByDTCNumber,/* Service Handler for Subfunction */
		0x6,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportNumberOfDTC,/* Service Handler for Subfunction */
		0x7,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportDTCBySeverityMaskRecord,/* Service Handler for Subfunction */
		0x8,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportSeverityOfDTC,/* Service Handler for Subfunction */
		0x9,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportSupportedDTC,/* Service Handler for Subfunction */
		0xA,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportNumberOfDTC,/* Service Handler for Subfunction */
		0x11,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportNumberOfDTC,/* Service Handler for Subfunction */
		0x12,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportSupportedDTC,/* Service Handler for Subfunction */
		0x13,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportFaultDetectionCounter,/* Service Handler for Subfunction */
		0x14,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	},
	{
		&Dcm_Dsp_ReportSupportedDTC,/* Service Handler for Subfunction */
		0x15,                 		/* Subfunction of RDTC service	*/
		TRUE    /* Is DSP RDTC subfunction or not*/
	}
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"





/**
 ***************************************************************************************************
            Routine control (RC) service - start
 ***************************************************************************************************
 */

#if (DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)

typedef enum
{
    DcmDspRoutineInfo_0305_DcmDspRoutineStopOutSignal_5_StpOut,
    DcmDspRoutineInfo_0305_DcmDspStartRoutineOutSignal_7_StrtOut,
    DcmDspRoutineInfo_0305_DcmDspRoutineRequestResOutSignal_1_ReqRsltOut,
    DcmDspRoutineInfo_0305_DcmDspRoutineRequestResOutSignal_2_ReqRsltOut,
    DCM_RC_SIGOUTUINT32MAX
} Dcm_DspRoutineSigOutUInt32Idx_ten;

#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint32,DCM_VAR)              Dcm_RCSigOut_au32[4];
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

typedef enum
{
    DcmDspRoutineInfo_0305_DcmDspRoutineStopInSignal_4_StpIn,
    DcmDspRoutineInfo_0305_DcmDspStartRoutineInSignal_6_StrtIn,
    DcmDspRoutineInfo_0305_DcmDspRoutineRequestResInSignal_0_ReqRsltIn,
    DCM_RC_SIGINUINT32MAX
} Dcm_DspRoutineSigInUInt32Idx_ten;

#define DCM_START_SEC_VAR_CLEARED_32/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint32,DCM_VAR)              Dcm_RCSigIn_au32[3];
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(uint32,DCM_CODE) Dcm_RCGetSigVal_u32 ( VAR(DcmDspDataType,AUTOMATIC) dataSigType_en, VAR(uint16,AUTOMATIC) idxSignalIndex_u16 )
{
    VAR(uint32,AUTOMATIC)       dataSigVal_u32;

    dataSigVal_u32 = 0;
    /* MR12 RULE VIOLATION: This switch statement contains only a single path - it is redundant.- Switch statement is generated with only default state in case the AR3.2.1/AR3.1.4 RTE is enabled */
    switch (dataSigType_en)
    {
    case DCM_UINT32:
        dataSigVal_u32 = Dcm_RCSigOut_au32[idxSignalIndex_u16];
        break;
/*MR12 RULE 16.6 VIOLATION: This 'switch' statement contains only a single path - it is redundant. MISRA C:2012 Rule-16.6*/
    default:
        (void)idxSignalIndex_u16;
        break;
    }
    return (dataSigVal_u32);
}

FUNC(void,DCM_CODE) Dcm_RCSetSigVal ( VAR(DcmDspDataType,AUTOMATIC) dataSigType_en, VAR(uint16,AUTOMATIC) idxSignalIndex_u16, VAR(uint32,AUTOMATIC) dataSigVal_u32)
{
    /* MR12 RULE VIOLATION: This switch statement contains only a single path - it is redundant.- Switch statement is generated with only default state in case the AR3.2.1/AR3.1.4 RTE is enabled */
    switch (dataSigType_en)
    {
    case DCM_UINT32:
        Dcm_RCSigIn_au32[idxSignalIndex_u16]=dataSigVal_u32;
        break;
/*MR12 RULE 16.6 VIOLATION: This 'switch' statement contains only a single path - it is redundant. MISRA C:2012 Rule-16.6*/
    default:
        (void)dataSigVal_u32;
        (void)idxSignalIndex_u16;
        break;
    }
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

static CONST(Dcm_DspRoutineSignalInfo_tst, DCM_CONST) DcmDspRc_DcmDspRoutineInfo_0305_StpInSig[]=
{
    {
        0,
        32,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DcmDspRoutineInfo_0305_DcmDspRoutineStopInSignal_4_StpIn,
        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_UINT32
    }
};

static CONST(Dcm_DspRoutineSignalInfo_tst, DCM_CONST) DcmDspRc_DcmDspRoutineInfo_0305_StrtInSig[]=
{
    {
        0,
        32,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DcmDspRoutineInfo_0305_DcmDspStartRoutineInSignal_6_StrtIn,
        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_UINT32
    }
};

static CONST(Dcm_DspRoutineSignalInfo_tst, DCM_CONST) DcmDspRc_DcmDspRoutineInfo_0305_ReqRsltInSig[]=
{
    {
        0,
        32,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DcmDspRoutineInfo_0305_DcmDspRoutineRequestResInSignal_0_ReqRsltIn,

        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_UINT32
    }


};


static CONST(Dcm_DspRoutineSignalInfo_tst, DCM_CONST) DcmDspRc_DcmDspRoutineInfo_0305_StrtOutSig[]=
{
    {
        0,
        32,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DcmDspRoutineInfo_0305_DcmDspStartRoutineOutSignal_7_StrtOut,
        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_UINT32
    }
};

static CONST(Dcm_DspRoutineSignalInfo_tst, DCM_CONST) DcmDspRc_DcmDspRoutineInfo_0305_StopOutSig[]=
{
    {
        0,
        32,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DcmDspRoutineInfo_0305_DcmDspRoutineStopOutSignal_5_StpOut,
        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_UINT32
    }
};

static CONST(Dcm_DspRoutineSignalInfo_tst, DCM_CONST) DcmDspRc_DcmDspRoutineInfo_0305_ReqRsltOutSig[]=
{
    {
        0,
        32,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DcmDspRoutineInfo_0305_DcmDspRoutineRequestResOutSignal_1_ReqRsltOut,
        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_UINT32
    }
,
    {
        32,
        32,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DcmDspRoutineInfo_0305_DcmDspRoutineRequestResOutSignal_2_ReqRsltOut,
        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_UINT32
    }
,
    {
        64,
        64,
/*MR12 RULE VIOLATION: The is required for implementation*/
        DCM_RC_INVLDSIGINDEX,       /* Fictious Index as VARIABLE_LENGTH Type signals or signals of Routines when AR3.2.1/AR3.1.4 RTE interface is enabled will be handled directly with Diagnostic Buffer */
        DCM_BIG_ENDIAN,       /* Signal Endianness*/
        DCM_VARIABLE_LENGTH
    }
};


static CONST(Dcm_DspRoutineInfoType_tst, DCM_CONST) DcmDspRc_DcmDspRoutineInfo_0305=
{
    /* Allowed Security Row Bit Mask */
	    0xffffffffuL,
    /* Allowed Session Row Bit Mask */
	    0x4uL,    
     NULL_PTR,       /*  No User defined Mode rule Function configured  */
    /* Reference to In Signal from StartRoutine */
    DcmDspRc_DcmDspRoutineInfo_0305_StrtInSig,
    /* Reference to In Signal from StopRoutine */
    DcmDspRc_DcmDspRoutineInfo_0305_StpInSig,
/* Reference to In Signal from RequestResultRoutine */
    DcmDspRc_DcmDspRoutineInfo_0305_ReqRsltInSig,
    /* Reference to Out Signal from StartRoutine */
    DcmDspRc_DcmDspRoutineInfo_0305_StrtOutSig,
    /* Reference to Out Signal from StopRoutine */
    DcmDspRc_DcmDspRoutineInfo_0305_StopOutSig,
    /* Reference to Out Signal from RequestResultsRoutine */
    DcmDspRc_DcmDspRoutineInfo_0305_ReqRsltOutSig,
    /* (Maximum) Size of Control Option Record i.e. Optional Bytes in Request for Start Routine */
    4,
    /* (Maximum) Size of Control Option Record i.e. Optional Bytes in Request for Stop Routine */
    4,
/* (Maximum) Size of Control Option Record i.e. Optional Bytes in Request for RequestResults Routine */
    4,
    /* (Maximum) Size of Status Option Record i.e. Optional Bytes in Response for Request Start Routine */
    4,
    /* (Maximum) Size of Status Option Record i.e. Optional Bytes in Response for Request Stop Routine */
    4,
    /* (Maximum) Size of Status Option Record i.e. Optional Bytes in Response for RequestResults Routine */
    16,
    /* Minimum Size of Control Option Record i.e. Optional Bytes in Request for Start Routine */
    4,

    /* Minimum Size of Control Option Record i.e. Optional Bytes in Request for Stop Routine */
    4,
    /* Minimum Size of Control Option Record i.e. Optional Bytes in Request for RequestResult Routine */
    4,
    /* Minimum Size of Status Option Record i.e. Optional Bytes in Response for Request Start Routine */
    4,
    /* Minimum Size of Status Option Record i.e. Optional Bytes in Response for Request Stop Routine */
    4,
    /* Minimum Size of Status Option Record i.e. Optional Bytes in Response for Request RequestResults Routine */
    8,
    /* Number of In Signals configured for StartRoutine */
    1,
    /* Number of In Signals configured for StopRoutine */
    1,
/* Number of In Signals configured for ReqResultsRoutine */
    1,
    /* Number of Out Signals configured for StartRoutine */
    1,
    /* Number of Out Signals configured for StopRoutine */
    1,
    /* Number of Out Signals configured for RequestResultsRoutine */
    3
};

#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

static FUNC(Std_ReturnType,DCM_CODE) Dcm_Dsp_RC_DcmDspRoutine_0305_Func ( VAR(uint8, AUTOMATIC) dataSubFunc_u8 )
{
    VAR(Std_ReturnType,AUTOMATIC)                               dataRetVal_u8;
    dataRetVal_u8 = E_NOT_OK;

    switch (dataSubFunc_u8)
    {
    case 1u:
        dataRetVal_u8 = DcmDspUds_Rid_0305_Start
                (
                    Dcm_RCSigIn_au32[DcmDspRoutineInfo_0305_DcmDspStartRoutineInSignal_6_StrtIn],
                    Dcm_RCOpStatus_u8,
                    &(Dcm_RCSigOut_au32[DcmDspRoutineInfo_0305_DcmDspStartRoutineOutSignal_7_StrtOut]),
                    &(Dcm_RCNegResCode_u8)
                );
        break;

    case 2u:
        dataRetVal_u8 = DcmDspUds_Rid_0305_Stop
                (
                    
Dcm_RCSigIn_au32[DcmDspRoutineInfo_0305_DcmDspRoutineStopInSignal_4_StpIn],
                    Dcm_RCOpStatus_u8,
                    &(Dcm_RCSigOut_au32[DcmDspRoutineInfo_0305_DcmDspRoutineStopOutSignal_5_StpOut]),
                    &(Dcm_RCNegResCode_u8)
                );
        break;

    case 3u:
        dataRetVal_u8 = DcmDspUds_Rid_0305_Result
                (
Dcm_RCSigIn_au32[DcmDspRoutineInfo_0305_DcmDspRoutineRequestResInSignal_0_ReqRsltIn],
                    Dcm_RCOpStatus_u8,
                    &(Dcm_RCSigOut_au32[DcmDspRoutineInfo_0305_DcmDspRoutineRequestResOutSignal_1_ReqRsltOut]),
                    &(Dcm_RCSigOut_au32[DcmDspRoutineInfo_0305_DcmDspRoutineRequestResOutSignal_2_ReqRsltOut]),
                    Dcm_RCOutPtr_pu8,
                    &(Dcm_RCCurrDataLength_u16),
                    &(Dcm_RCNegResCode_u8)
                );
                if((dataRetVal_u8==E_OK) && ((Dcm_RCCurrDataLength_u16*8u)>64u))
                {
                    Dcm_RCNegResCode_u8 = DCM_E_GENERALREJECT;
                    dataRetVal_u8 = E_NOT_OK;
                }
        break;

    default:
        Dcm_RCNegResCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
        break;
    }

    return (dataRetVal_u8);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* Array with function pointers configured for RIDs to check if they are supported in the current variant */

CONST(Dcm_DspRoutineType_tst, DCM_CONST) Dcm_DspRoutine_cast[DCM_CFG_RC_NUMRIDS]=
{

    /* DcmDspRoutine_0305 */
    {
        0x305,        /* Routine Identifier */
        FALSE,      /* Fixed length */
        FALSE,      /* UsePort is set to FALSE, call will be to Configured call-back */
        &DcmDspRc_DcmDspRoutineInfo_0305,      /* Reference to Routine Info */
        &Dcm_Dsp_RC_DcmDspRoutine_0305_Func,        /* Reference to Call-out function */
        TRUE,       /* Is Start Routine supported ? */
        TRUE,       /* Is Stop Routine supported ? */
        TRUE,       /* Stop this routine if active on Session change */
        TRUE,       /* Is RequestSequnceError supported for RequestResults subfunction for Routine which is not started ? */
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),      /*Configuration mask indicating the availability of routine in different DCMConfigsets*/
#endif
        TRUE,       /* Is Request Results Routine supported ? */
    }
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Array for storing current status of each RID*/
VAR(Dcm_DspRoutineStatusType_ten, DCM_VAR) Dcm_RoutineStatus_aen[DCM_CFG_RC_NUMRIDS];
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/**
 ***************************************************************************************************
            Routine control (RC) service - end
 ***************************************************************************************************
 */









/**
 ***************************************************************************************************
           DDDI Configuration
 ***************************************************************************************************
*/
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* DDDI Configuration */

static FUNC(Std_ReturnType,DCM_CODE) Dcm_DDDI_ReadDDDI_F300(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data);
static FUNC(Std_ReturnType,DCM_CODE) Dcm_DDDI_ReadDDDI_F300(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Data)
{
  return Dcm_DddiRead_u8(&Dcm_DDDIBaseConfig_cast[0],Data);
}

static FUNC(Std_ReturnType,DCM_CODE) Dcm_DDDI_readCond_F300(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) Nrc);
static FUNC(Std_ReturnType,DCM_CODE) Dcm_DDDI_readCond_F300(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC,DCM_INTERN_DATA) Nrc)
{
  return Dcm_DddiGetCondition_u8(&Dcm_DDDIBaseConfig_cast[0], Nrc);
}

static FUNC(Std_ReturnType,DCM_CODE) Dcm_DDDI_ReadLen_F300(P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) DataLength);
static FUNC(Std_ReturnType,DCM_CODE) Dcm_DDDI_ReadLen_F300(P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) DataLength)
{
  return Dcm_DddiGetLen_u8(&Dcm_DDDIBaseConfig_cast[0], DataLength);
}

/*--------------------------------------------------------------------------------*/

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DddiRecord_tst,    DCM_VAR) ramForId_F300[20];
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DddiIdContext_tst, DCM_VAR) contextDDDIOfId_F300;
static VAR(Dcm_DddiIdContext_tst, DCM_VAR) contextPDIOfIdF300;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* DDDI configuration */
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST(Dcm_DddiMainConfig_tst, DCM_CONST) Dcm_DDDIBaseConfig_cast[]=
{

	{ramForId_F300,	&contextDDDIOfId_F300,	&contextPDIOfIdF300, 0xF300,	20}

};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(uint16,DCM_CODE) Dcm_DddiCalculateTableSize_u16(void)
{
	return((uint16)(sizeof(Dcm_DDDIBaseConfig_cast))/(uint16)(sizeof(Dcm_DddiMainConfig_tst)));
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping */
#include "Dcm_Cfg_MemMap.h"

/* Array for storing the dynamic signal position and signal size*/

VAR(Dcm_DynamicSignalConfig_tst, DCM_VAR) Dcm_DynamicSignalConfig_cast[5]=
{
{0,1 } /* Position in bits and Size in bytes */
,
{8,1 } /* Position in bits and Size in bytes */
,
{16,1 } /* Position in bits and Size in bytes */
,
{24,4 } /* Position in bits and Size in bytes */
,
{56,2 } /* Position in bits and Size in bytes */
};

#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping */
#include "Dcm_Cfg_MemMap.h"














/**
 **********************************************************************************************************************
           DID Signal Substructure Configuration for IOCBI
 **********************************************************************************************************************
**/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST(Dcm_SignalDIDIocbiConfig_tst, DCM_CONST) Dcm_DspIOControlInfo[3]=
{
    {
            NULL_PTR,
            NULL_PTR,
            NULL_PTR,
            NULL_PTR
    },
	/* Index 1   of structure Dcm_DspIOControlInfo */
	{
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
            (void*)&DcmDspUds_DID_MIL_RCTECU,            /* Return Control To Ecu Function */
	    
	        NULL_PTR,           /* Reset To Default Function */
	        NULL_PTR,           /* Freeze Current State Function */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
             (void*)&DcmDspUds_DID_MIL_STA            /* Short Term Adjustment Function */
	    
	}
, 
	/* Index 2   of structure Dcm_DspIOControlInfo */
	{
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
            (void*)&DcmDspUds_DID_EGR_RCTECU,            /* Return Control To Ecu Function */
	    
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
            (void*)&DcmDspUds_DID_EGR_RTDF,         /* Reset To Default Function */
	    
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
            (void*)&DcmDspUds_DID_EGR_FCSF,            /* Freeze Current State Function */
	    
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
             (void*)&DcmDspUds_DID_EGR_STA            /* Short Term Adjustment Function */
	    
	}
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **********************************************************************************************************************
           DID Signal Substructure Configuration for condition check for read and write and read datalength function
 **********************************************************************************************************************
**/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST(Dcm_SignalDIDSubStructConfig_tst, DCM_CONST) Dcm_DspDid_ControlInfo_st[13]=
{
	{
	    NULL_PTR,
	    NULL_PTR,
	    NULL_PTR,
	    0
	    
	},
	/* Index 1 of Dcm_DspDid_ControlInfo*/
	{
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&Dcm_DDDI_readCond_F300,          /* ConditionCheckRead-function          */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&Dcm_DDDI_ReadLen_F300,          /* ReadDataLength-function               */
	        NULL_PTR,           /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 2 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        NULL_PTR,          /* Read Data Length Function */
	        NULL_PTR,           /* Write Data Function */
	            1    /*Index to DcmDspControlInfoStructure*/   /*IOCBI Sub structure address*/
	}
, 
	/* Index 3 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        NULL_PTR,          /* Read Data Length Function */
	        NULL_PTR,           /* Write Data Function */
	            2    /*Index to DcmDspControlInfoStructure*/   /*IOCBI Sub structure address*/
	}
, 
	/* Index 4 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        NULL_PTR,          /* Read Data Length Function */
	            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	    (void*)&DcmDspUds_DID_C100h_Write,         /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 5 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        NULL_PTR,          /* Read Data Length Function */
	            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	    (void*)&DcmDspUds_DID_C101h_Write,         /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 6 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        NULL_PTR,          /* Read Data Length Function */
	            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	    (void*)&DcmDspUds_DID_C102h_Write,         /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 7 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        NULL_PTR,          /* Read Data Length Function */
	            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	    (void*)&DcmDspUds_DID_C103h_Write,         /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 8 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        NULL_PTR,          /* Read Data Length Function */
	            /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	    (void*)&DcmDspUds_DID_VIN_Write,         /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 9 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
		(void*)&DcmDspUds_DID_SSCBIdentification_ReadDataLength,          /* Read Data Length Function */
	        NULL_PTR,           /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 10 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
		(void*)&DcmDspUds_DID_SSBootCtrlIdentification_ReadDataLength,          /* Read Data Length Function */
	        NULL_PTR,           /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 11 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
		(void*)&DcmDspUds_DID_SSInfoBlockTTNumbers_ReadDataLength,          /* Read Data Length Function */
	        NULL_PTR,           /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
, 
	/* Index 12 of Dcm_DspDid_ControlInfo*/
	{
	        NULL_PTR,          /* Condition Check Read Function */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
		(void*)&DcmDspUds_DID_SSInfoBlockTestResults_ReadDataLength,          /* Read Data Length Function */
	        NULL_PTR,           /* Write Data Function */
	        0                                                /*IOCBI Sub structure address*/
	}
};

#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 ***************************************************************************************************
           DID Signal Configuration
 ***************************************************************************************************
**/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST(Dcm_DataInfoConfig_tst, DCM_CONST) Dcm_DspDataInfo_st [42]=
{
	/* Index 0 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1000_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 1 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_MIL_Read,            /* Read Data Function */
            2    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 2 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        32,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1002_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 3 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1002_1_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 4 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1002_2_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 5 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1002_3_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 6 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1003_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 7 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_Cntr20msTask_Read,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 8 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1005_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 9 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1006_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 10 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1006_1_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 11 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1007_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 12 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1008_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 13 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        32,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1008_1_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 14 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1008_2_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 15 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1009_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 16 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1009_1_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 17 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        32,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1009_2_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 18 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0x1009_3_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 19 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_EGR_Read,            /* Read Data Function */
            3    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 20 of Dcm_DspDataInfo_st */
	
	{
	        FALSE,       /*Signal's fixedLength type**/
	        64,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                 /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&Dcm_DDDI_ReadDDDI_F300,      /* Read Function */
            1    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 21 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        56,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_C100h_Read,            /* Read Data Function */
            4    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 22 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        32,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_C101h_Read,            /* Read Data Function */
            5    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 23 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        48,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_C102h_Read,            /* Read Data Function */
            6    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 24 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        56,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_C103h_Read,            /* Read Data Function */
            7    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 25 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        128,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_CALID_Read,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 26 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_ADSDID_Read,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 27 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        136,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_VIN_Read,            /* Read Data Function */
            8    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 28 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        136,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_EROTAN_Read,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 29 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        80,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_RSCOTSN_Read,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 30 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        64,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_PD_Read,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 31 of Dcm_DspDataInfo_st */
	
	{
	        FALSE,       /*Signal's fixedLength type**/
	        400,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_SSCBIdentification_Read,            /* Read Data Function */
            9    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 32 of Dcm_DspDataInfo_st */
	
	{
	        FALSE,       /*Signal's fixedLength type**/
	        400,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_SSBootCtrlIdentification_Read,            /* Read Data Function */
            10    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 33 of Dcm_DspDataInfo_st */
	
	{
	        FALSE,       /*Signal's fixedLength type**/
	        1144,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_SSInfoBlockTTNumbers_Read,            /* Read Data Function */
            11    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 34 of Dcm_DspDataInfo_st */
	
	{
	        FALSE,       /*Signal's fixedLength type**/
	        1352,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUds_DID_SSInfoBlockTestResults_Read,            /* Read Data Function */
            12    /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 35 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        32,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0xf200_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 36 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        32,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0xf201_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 37 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0xf202_0_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 38 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0xf202_1_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 39 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        8,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0xf202_2_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 40 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        32,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0xf202_3_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
,	/* Index 41 of Dcm_DspDataInfo_st */
	
	{
	        TRUE,       /*Signal's fixedLength type**/
	        16,                                                 /*Signal Data Size */
	        DCM_INVALID_NVDBLOCK,                               /*NVM block id for USE_BLOCK_ID*/
	        DCM_UINT8,                                          /* Data Type */
	        USE_DATA_SYNCH_FNC,                    /*DataUsePort */
	        DCM_OPAQUE,                                       /*Signal endianness */
	        /* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
	        (void*)&DcmDspUDS_RDBI_ID_0xf202_4_ReadData,            /* Read Data Function */
	        0                          /*Index to DcmDspControlInfoStructure*/
	}
	
	
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"



/**
 ***************************************************************************************************
           DID Signal Configuration
 ***************************************************************************************************
**/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* DID DcmDspDid_F300 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F300_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        20 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f202 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F202_SigConf[5]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        37 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_1 */
    {
        8,    /* Signal Bit Position */
        38 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_2 */
    {
        16,    /* Signal Bit Position */
        39 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_3 */
    {
        24,    /* Signal Bit Position */
        40 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_4 */
    {
        56,    /* Signal Bit Position */
        41 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f201 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F201_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        36 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f200 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F200_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        35 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1000 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1000_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        0 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1001 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1001_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        1 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1002 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1002_SigConf[4]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        2 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_1 */
    {
        32,    /* Signal Bit Position */
        3 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_2 */
    {
        48,    /* Signal Bit Position */
        4 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_3 */
    {
        64,    /* Signal Bit Position */
        5 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1003 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1003_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        6 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1004 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1004_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        7 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1005 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1005_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        8 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1006 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1006_SigConf[2]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        9 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_1 */
    {
        16,    /* Signal Bit Position */
        10 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1007 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1007_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        11 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1008 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1008_SigConf[3]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        12 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_1 */
    {
        16,    /* Signal Bit Position */
        13 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_2 */
    {
        48,    /* Signal Bit Position */
        14 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1009 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1009_SigConf[4]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        15 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_1 */
    {
        16,    /* Signal Bit Position */
        16 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_2 */
    {
        24,    /* Signal Bit Position */
        17 /* Index to DcmDspData structure */
    }
, 
 /* Signal DcmDspDidSignal_3 */
    {
        56,    /* Signal Bit Position */
        18 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_1010 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_1010_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        19 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_c100 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_C100_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        21 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_c101 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_C101_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        22 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_c102 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_C102_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        23 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_c103 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_C103_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        24 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f182 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F182_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        25 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f186 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F186_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        26 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f190 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F190_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        27 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f196 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F196_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        28 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f198 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F198_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        29 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f199 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F199_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        30 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f1f0 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F1F0_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        31 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f1f1 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F1F1_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        32 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f1f2 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F1F2_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        33 /* Index to DcmDspData structure */
    }
};

/* DID DcmDspDid_f1f3 signal configuration */
static CONST(Dcm_SignalDIDConfig_tst, DCM_CONST) DcmDspDid_F1F3_SigConf[1]=
{
 /* Signal DcmDspDidSignal_0 */
    {
        0,    /* Signal Bit Position */
        34 /* Index to DcmDspData structure */
    }
};

#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"



/**
 ***************************************************************************************************
           DID Extended Configuration
 ***************************************************************************************************
*/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) dynamicalConfig_DcmDspDataInfo_DynamicallyDefined=
{
    
	    0x1uL,     /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
	    0x1uL,     /* Allowed Write Session levels */
	    0xffffffffuL, /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed IO control Session levels */
        0x0uL,          /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        FALSE,          /* If disabled does not the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0x00u
};
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) Did_extendedConfig_DcmDspDidInfo_0=
{
    
	    0x4uL,     /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed Write Session levels */
        0x0uL,           /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed IO control Session levels */
        0x0uL,          /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        FALSE,          /* If disabled does not the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0x00u
};
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) Did_extendedConfig_DcmDspDidInfo_1=
{
    
	    0x5uL,     /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed Write Session levels */
        0x0uL,           /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed IO control Session levels */
        0x0uL,          /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        FALSE,          /* If disabled does not the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0x00u
};
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) Did_extendedConfig_DcmDspDidInfo_2=
{
    
	    0x5uL,     /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed Write Session levels */
        0x0uL,           /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
	    0x4uL,     /* Allowed IO control Session levels */
	    0xffffffffuL, /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        TRUE,            /* If Enabled allows the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0x9
};
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) Did_extendedConfig_DcmDspDidInfo_3=
{
    
	    0x5uL,     /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed Write Session levels */
        0x0uL,           /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
	    0x4uL,     /* Allowed IO control Session levels */
	    0xffffffffuL, /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        TRUE,            /* If Enabled allows the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0xF
};
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) Did_extendedConfig_DcmDspDidInfo_4=
{
    
	    0x5uL,     /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
	    0x4uL,     /* Allowed Write Session levels */
	    0xffffffffuL, /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed IO control Session levels */
        0x0uL,          /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        FALSE,          /* If disabled does not the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0x00u
};
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) Did_extendedConfig_DcmDspDidInfo_5=
{
    
	    0xffffffffuL, /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed Write Session levels */
        0x0uL,           /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed IO control Session levels */
        0x0uL,          /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        FALSE,          /* If disabled does not the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0x00u
};
static CONST(Dcm_ExtendedDIDConfig_tst, DCM_CONST) Did_extendedConfig_DcmDspDidInfo_6=
{
    
	    0xffffffffuL, /* Allowed Read Session levels */
	    0xffffffffuL, /* Allowed Read Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
	    0x4uL,     /* Allowed Write Session levels */
	    0x2uL,     /* Allowed Write Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        0x0uL,          /* Allowed IO control Session levels */
        0x0uL,          /* Allowed IO control Security levels */
        NULL_PTR,       /*  No User defined Mode rule Function configured  */
        FALSE,          /* If disabled does not the IOcontrol(IOCBI DIDS) to be reset on session/security change */
        0x00u
};

#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


/**
 ***************************************************************************************************
           DID Configuration Structure
 ***************************************************************************************************
*/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST (Dcm_DIDConfig_tst, DCM_CONST) Dcm_DIDConfig []=
{

    {
        0x1000,                        /*DID*/
        1,                          /*No of Signals*/
        2,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1000_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1001,                        /*DID*/
        1,                          /*No of Signals*/
        1,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1001_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_2   /*ExtendedConfiguration*/
    }


,
    {
        0x1002,                        /*DID*/
        4,                          /*No of Signals*/
        10,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1002_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1003,                        /*DID*/
        1,                          /*No of Signals*/
        1,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1003_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1004,                        /*DID*/
        1,                          /*No of Signals*/
        2,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1004_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1005,                        /*DID*/
        1,                          /*No of Signals*/
        1,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1005_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1006,                        /*DID*/
        2,                          /*No of Signals*/
        3,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1006_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1007,                        /*DID*/
        1,                          /*No of Signals*/
        2,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1007_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1008,                        /*DID*/
        3,                          /*No of Signals*/
        8,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1008_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1009,                        /*DID*/
        4,                          /*No of Signals*/
        9,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1009_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_1   /*ExtendedConfiguration*/
    }


,
    {
        0x1010,                        /*DID*/
        1,                          /*No of Signals*/
        2,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_1010_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_3   /*ExtendedConfiguration*/
    }


,
    {
        0xC100,                        /*DID*/
        1,                          /*No of Signals*/
        7,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_C100_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_4   /*ExtendedConfiguration*/
    }


,
    {
        0xC101,                        /*DID*/
        1,                          /*No of Signals*/
        4,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_C101_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_4   /*ExtendedConfiguration*/
    }


,
    {
        0xC102,                        /*DID*/
        1,                          /*No of Signals*/
        6,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_C102_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_4   /*ExtendedConfiguration*/
    }


,
    {
        0xC103,                        /*DID*/
        1,                          /*No of Signals*/
        7,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_C103_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_4   /*ExtendedConfiguration*/
    }


,
    {
        0xF182,                        /*DID*/
        1,                          /*No of Signals*/
        16,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F182_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF186,                        /*DID*/
        1,                          /*No of Signals*/
        1,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F186_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF190,                        /*DID*/
        1,                          /*No of Signals*/
        17,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F190_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_6   /*ExtendedConfiguration*/
    }


,
    {
        0xF196,                        /*DID*/
        1,                          /*No of Signals*/
        17,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F196_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF198,                        /*DID*/
        1,                          /*No of Signals*/
        10,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F198_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF199,                        /*DID*/
        1,                          /*No of Signals*/
        8,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F199_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF1F0,                        /*DID*/
        1,                          /*No of Signals*/
        50,                            /*TotalSize*/
        FALSE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F1F0_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF1F1,                        /*DID*/
        1,                          /*No of Signals*/
        50,                            /*TotalSize*/
        FALSE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F1F1_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF1F2,                        /*DID*/
        1,                          /*No of Signals*/
        143,                            /*TotalSize*/
        FALSE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F1F2_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF1F3,                        /*DID*/
        1,                          /*No of Signals*/
        169,                            /*TotalSize*/
        FALSE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F1F3_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_5   /*ExtendedConfiguration*/
    }


,
    {
        0xF200,                        /*DID*/
        1,                          /*No of Signals*/
        4,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F200_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_0   /*ExtendedConfiguration*/
    }


,
    {
        0xF201,                        /*DID*/
        1,                          /*No of Signals*/
        4,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F201_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_0   /*ExtendedConfiguration*/
    }


,
    {
        0xF202,                        /*DID*/
        5,                          /*No of Signals*/
        9,                            /*TotalSize*/
        TRUE,                      /*FixedLength*/
        FALSE,                      /*DynamicallyDefined*/
        DcmDspDid_F202_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &Did_extendedConfig_DcmDspDidInfo_0   /*ExtendedConfiguration*/
    }


,
    {
        0xF300,                        /*DID*/
        1,                          /*No of Signals*/
        8,                            /*TotalSize*/
        FALSE,                      /*FixedLength*/
        TRUE,                      /*DynamicallyDefined*/
        DcmDspDid_F300_SigConf,        /*DidSignalRef*/
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
        ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
         (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)),                          /*DidConfigurationMask indicating availability of DID in different configuration sets*/
#endif
        &dynamicalConfig_DcmDspDataInfo_DynamicallyDefined   /*ExtendedConfiguration*/
    }



};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(uint16,DCM_CODE) Dcm_DIDcalculateTableSize_u16(void)
{
  return ((uint16)(sizeof(Dcm_DIDConfig))/(uint16)(sizeof(Dcm_DIDConfig_tst)));
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"









/**
 ***************************************************************************************************
            Response On Event (ROE) Service
 ***************************************************************************************************
*/
#define DCM_START_SEC_CONST_UNSPECIFIED  /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST(DcmDspRoeConf_t, DCM_CONST) DcmDspRoeEvents[DCM_ROE_MAX_EVENTS] =
{
    {
        DCM_ROE_START,	  /* Event Type */
        0x0,              /* Event Respond To record length */
        0x0               /* Service to Respond To record length */
    },
    {
        DCM_ROE_STOP,	  /* Event Type */
        0x0,              /* Event Respond To record length */
        0x0               /* Service to Respond To record length */
    },
    {
        DCM_ROE_ONCHANGEOFDID,	  /* Event Type */
        0x2,              /* Event Respond To record length */
        0x3               /* Service to Respond To record length */
    },
    {
        DCM_ROE_ONDTCSTATUSCHANGE,	  /* Event Type */
        0x1,              /* Event Respond To record length */
        0x3               /* Service to Respond To record length */
    },
    {
        DCM_ROE_REPORTACTIVEEVENTS,	  /* Event Type */
        0x0,              /* Event Respond To record length */
        0x0               /* Service to Respond To record length */
    }
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"



#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
boolean Dcm_ControlDtcSettingModecheck_b(
/* MR12 RULE 8.13 VIOLATION:The object addressed by the pointer parameter 'NegRespCode_u8' is not modified and so the pointer could be of type 'pointer to const' - Prototype is suggested by Autosar */
P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) NegRespCode_u8)
{
	VAR(Std_ReturnType,AUTOMATIC) retVal_u8;
	VAR(boolean,AUTOMATIC) retVal_b;

	/* Call the DcmAppl API to check if the DTC Setting needs to be re-enabled */
	retVal_u8 =DcmAppl_UserDTCSettingEnableModeRuleService();

	if(retVal_u8!=E_OK)
	{
		(void)NegRespCode_u8;
		retVal_b = FALSE;
	}
	else
	{
		(void)NegRespCode_u8;
		/*MR12 RULE VIOLATION: The is required for implementation*/
		retVal_b = TRUE;
	}
	return (retVal_b);

}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"




/**
 ***************************************************************************************************
            Ecu Reset (ER) Service
 ***************************************************************************************************
*/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Initialization of the parameters for the supported Reset Types */
CONST(Dcm_DspEcuReset_tst, DCM_CONST) Dcm_DspEcuResetType_cast[DCM_CFG_DSP_NUMRESETTYPE] =
{

	{
		0x1,						 		/* ResetType */
		DCM_RESET_NO_BOOT

	},

	{
		0x2,						 		/* ResetType */
		DCM_RESET_NO_BOOT

	},

	{
		0x60,						 		/* ResetType */
		DCM_RESET_NO_BOOT

	}
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"






/**
 ***************************************************************************************************
        Communication Control Service
 ***************************************************************************************************
*/
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
P2FUNC(Std_ReturnType,DCM_APPL_CODE,Dcm_ComMUserReEnableModeRuleRef)(void);// = &DcmAppl_UserCommCtrlReEnableModeRuleService;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Array for storing Special Subnet IDs supported and their corresponding ComM channels */
CONST (Dcm_Dsld_SpecificSubnetInfo, DCM_CONST) Dcm_specific_subnet_table[DCM_CFG_NUM_SPECIFIC_SUBNETS]=
{
	{
		1,
		ComMConf_ComMChannel_ComMChannel_PT_CAN
	}

};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/*Array  stores the channelID info which is to be informed about the communication mode change if the subnet ID is 0  */
CONST(Dcm_Dsld_AllChannelsInfoType, DCM_CONST) Dcm_AllChannels_ForModeInfo[DCM_CFG_NUM_ALLCHANNELS_MODE_INFO]=
{
	{
 		ComMConf_ComMChannel_ComMChannel_PT_CAN
	}
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"




/**
 ***************************************************************************************************
        Clear Diagnostic Information Service (0x14)
 ***************************************************************************************************
*/






/*
****************************************************************************************************
          RMBA Configuration Structure
****************************************************************************************************
*/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST (Dcm_RMBAConfig_tst, DCM_CONST) Dcm_RMBAConfig_cast []=
{
	{
		0x00000000,	/*Lower memory address range allowed for reading*/
		0xFFFFFFFF,		/*High memory address range allowed for reading*/
	    0xffffffffuL, 	/* Allowed Read Security levels */
	    0xffffffffuL, 	/* Allowed Read Session levels */
		NULL_PTR,                                              /* No User specific Mode Rule function configured */
		0		/*Value of Memory Identifier to select the desired memory device*/
	}

};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(uint16,DCM_CODE) Dcm_RmbacalculateTableSize_u16(void)
{
  return ((uint16)(sizeof(Dcm_RMBAConfig_cast))/(uint16)(sizeof(Dcm_RMBAConfig_tst)));
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/*
****************************************************************************************************
          WMBA Configuration Structure
****************************************************************************************************
*/
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
CONST (Dcm_WMBAConfig_tst, DCM_CONST) Dcm_WMBAConfig_cast []=
{
	{
		0x00000000,		/*Lower memory address range allowed for writing*/
		0xFFFFFFFF,         /*Highmemory address range allowed for writing*/
	    0xffffffffuL, 	/* Allowed Write Security levels */
	    0xffffffffuL, 	/* Allowed Write Session levels */
		NULL_PTR,                                              /* No User specific Mode Rule function configured */
		0		/*Value of Memory Identifier to select the desired memory device*/
	}

};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(uint16,DCM_CODE) Dcm_WmbacalculateTableSize_u16(void)
{
  return ((uint16)(sizeof(Dcm_WMBAConfig_cast))/(uint16)(sizeof(Dcm_WMBAConfig_tst)));
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"










