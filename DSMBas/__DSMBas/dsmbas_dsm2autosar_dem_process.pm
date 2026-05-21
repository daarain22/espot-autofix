#!/tools/perl/5004/bin/perl  -w
#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################



package dsmbas_dsm2autosar_dem_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use strict;

#global variables
my $gen_dumps_target;   # directory for dumps
my $gen_headers_target; # directory for C-Header-Files
my $gen_report_target;	# directory for reports
my $genPaVaStTarget;    # Directory for PaVaSt files.

my $errMsg_s = "";      # store all error messages and print them togehter at end of execution

my %DEM_h;              # hash for the dsm2autosar Dem information
my %XDI_h;              # hash to push information to DSM_XDI module
my %DSM_h;              # hash to push information to DSM module

my @bswEventSymbols=();		# array of bsw events to generate symbol identifiers
my @bswEventDfcMaps=();		# array of bsw events to output generated dfc and legacyDfc info

my %gen_files = (
                 "headers"        =>  [ "dsm2autosar_dem_interrid.h",
                                         "dsm2autosar_dem_auto_pub.h"
                                        ]
                );

my %extdDataRcrd;			# hash for extended data records with record numbers and symbols
my %extdDataSize;			# hash for internal data size used for extended data record

# ASAP2 function names pending for SW feature generation.
my %asap2Functions = ();

################################################################################
# data for input checks
my %DTCKind2MIL_h = (
                    'DEM_DTC_KIND_EMISSION_REL_DTCS'    => 'yes',
                    'DEM_DTC_KIND_ALL_DTCS'             => 'no',
                     );

my %ExtdDataRcrdlen_h = (
					'DEM_OVFLIND'		=> 1,
					'DEM_OCCCTR'		=> 1,
					'DEM_AGINGCTR'		=> 1,
                    'DEM_OCC1'          => 1,
                    'DEM_OCC2'          => 1,
                    'DEM_OCC3'          => 1,
                    'DEM_OCC4'          => 1,
                    'DEM_OCC5'          => 1,
                    'DEM_OCC6'          => 1,
                    'DEM_OCC7'          => 1,
                    'DEM_FDC10'         => 1,
                    'DEM_FDC12'         => 1,
                    'DEM_SI30'          => 1,
                    'DEM_TS20'          => 4,
                    'DEM_TS21'          => 4,
					#'DEM_SIGNIFICANCE'	=> ,		# not supported yet
					#'DEM_DEBUG0' => ,				# not supported yet
					#'DEM_DEBUG1' => ,				# not supported yet
					#'DEM_BFM_OP_CYCLE' => ,		# not supported yet
					#'DEM_BFM_ABS_OP_TIME' => ,		# not supported yet
					#'DEM_BFM_REL_OP_TIME' => ,		# not supported yet
					#'DEM_BFM_TIMESTAMP' => ,		# not supported yet
					#'DEM_BFM_UNIQUE_ID' => ,		# not supported yet
					#'DEM_CURRENT_FDC' => ,			# not supported yet
					#'DEM_MAX_FDC_DURING_CURRENT_CYCLE' => ,		# not supported yet
					#'DEM_MAX_FDC_SINCE_LAST_CLEAR' => ,			# not supported yet
					#'DEM_CYCLES_SINCE_FIRST_FAILED' => ,			# not supported yet
					#'DEM_CYCLES_SINCE_LAST_FAILED' => ,			# not supported yet
					#'DEM_CYCLES_SINCE_LAST_FAILED_EXCLUDING_TNC' => ,		# not supported yet
					#'DEM_FAILED_CYCLES' => ,			# not supported yet
					#'DEM_EVENT_STATUS_BYTE' => ,		# not supported yet
);

my %DemRdyGrp2XdiRdyGrp_h = (
			        'DEM_OBD_RDY_AC'         => 'AC',
			        'DEM_OBD_RDY_BOOSTPR'    => 'BP',
			        'DEM_OBD_RDY_CAT'        => 'Cat',
			        'DEM_OBD_RDY_CMPRCMPT'   => 'ComprCmpnt',
			        'DEM_OBD_RDY_EGSENS'     => 'EGSens',
                    'DEM_OBD_RDY_ERG'        => 'EGR', # Seems like a typo (EGR - ERG) but it is courtesy AR ParamDef
                    'DEM_OBD_RDY_EGR'        => 'EGR',
			        'DEM_OBD_RDY_EVAP'       => 'EvpSys',
			        'DEM_OBD_RDY_FLSYS'      => 'FlSys',
			        'DEM_OBD_RDY_FLSYS_NONCONT'=> 'FlSys_NonCont', # FuelSystemNonContinous is an extension to AUTOSAR
			        'DEM_OBD_RDY_HCCAT'      => 'HCCat',
			        'DEM_OBD_RDY_HTCAT'      => 'HtCat',
			        'DEM_OBD_RDY_MISF'       => 'Misf',
			        'DEM_OBD_RDY_NONE'       => 'None',
			        'DEM_OBD_RDY_NOXCAT'     => 'NOxCat',
			        'DEM_OBD_RDY_O2SENS'     => 'O2Sens',
			        'DEM_OBD_RDY_O2SENSHT'   => 'O2SensHt',
			        'DEM_OBD_RDY_PMFLT'      => 'PMFlt',
			        'DEM_OBD_RDY_SECAIR'     => 'SecAirSys',
);

# ----------------- DemParamDesc -----------------------------
my @Enum_bool = ['true','false'];

# ----- Enum Value Definition with reduced range compared with the autosar -----
my @Enum_DemAgingCycleCounterProc = ['DEM_PROCESS_AGINGCTR_INTERN'];
my @Enum_DemClearBehavior = ['DEM_CLRRESP_NONVOLATILE_TRIGGER'];
my @Enum_DemClearDTCLimitation = ['DEM_ALL_SUPPORTED_DTCS'];
my @Enum_DemSuppressionSupport = ['DEM_NO_SUPPRESSION'];
my @Enum_DemFreezeFrameCapture = ['DEM_TRIGGER_PENDINGDTC'];
my @Enum_DemTypeOfDTCSupported = ['DEM_DTC_TRANSLATION_ISO15031_6'];
my @Enum_DemTypeOfFreezeFrameRecordNumeration = ['DEM_FF_RECNUM_CALCULATED'];
my @Enum_DebounceBehav = ['DEM_DEBOUNCE_RESET'];
my @Enum_EventCombSup = ['DEM_EVCOMB_DISABLED'];
my @Enum_bool_true = ['true'];
my @Enum_bool_false = ['false'];
my @Enum_Int_255 = ['255'];
my @Enum_Int_0 = ['0'];
my @Enum_0P01 = ['0.01'];

# ----- Utility keys -----
my %DemKey_h =
                    (
                        'DemGeneral__KEY'                   => 'DemGeneral',
                        'DemEventParameter__KEY'            => 'event',
                        'DemDTCClass__KEY'                  => 'DemDTCClass',
                    );
# ----------- common Parameter -----
my %DemParamDesc_FileRef = (
                    'nodeName'              => 'FileRef',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'FreeText',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_Module = (
                    'nodeName'              => 'Module',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'FreeText',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDebounceBehavior = (
                    'nodeName'              => 'DemDebounceBehavior',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DebounceBehav,
                    'nameOfUnderStruct'     => ''
);

# ---------- DemGeneral Parameter --
my %DemParamDesc_DemGeneral__KEY = (
                    'nodeName'              => 'DemGeneral__KEY',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'key',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemAgingCycleCounterProcessing = (
                    'nodeName'              => 'DemAgingCycleCounterProcessing',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DemAgingCycleCounterProc,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemClearDTCBehavior = (
                    'nodeName'              => 'DemClearDTCBehavior',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DemClearBehavior,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemClearDTCLimitation = (
                    'nodeName'              => 'DemClearDTCLimitation',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DemClearDTCLimitation,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemSuppressionSupport = (
                    'nodeName'              => 'DemSuppressionSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DemSuppressionSupport,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDebounceCounterBasedSupport = (
                    'nodeName'              => 'DemDebounceCounterBasedSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDebounceTimeBasedSupport = (
                    'nodeName'              => 'DemDebounceTimeBasedSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemEventDisplacementSupport = (
                    'nodeName'              => 'DemEventDisplacementSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDtcStatusAvailabilityMask = (
                    'nodeName'              => 'DemDtcStatusAvailabilityMask',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumInt',
                    'rangeRef'              => @Enum_Int_255,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDTCSuppressionSupport = (
                    'nodeName'              => 'DemDTCSuppressionSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_false,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemEnableConditionSupport = (
                    'nodeName'              => 'DemEnableConditionSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_false,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemEventCombinationSupport = (
                    'nodeName'              => 'DemEventCombinationSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_EventCombSup,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemFreezeFrameCapture = (
                    'nodeName'              => 'DemFreezeFrameCapture',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DemFreezeFrameCapture,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemMaxNumberEventEntryMirror = (
                    'nodeName'              => 'DemMaxNumberEventEntryMirror',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumInt',
                    'rangeRef'              => @Enum_Int_0,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemGeneralRB__KEY = (
                    'nodeName'              => 'DemGeneralRB__KEY',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'key',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemTaskTime = (
                    'nodeName'              => 'DemTaskTime',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumInt',
                    'rangeRef'              => @Enum_0P01,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemOBDSupport = (
                    'nodeName'              => 'DemOBDSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemOperationCycle__KEY = (
                    'nodeName'              => 'DemOperationCycle__KEY',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'key',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemOperationCycleStatusStorage = (
                    'nodeName'              => 'DemOperationCycleStatusStorage',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemResetConfirmedBitOnOverflow = (
                    'nodeName'              => 'DemResetConfirmedBitOnOverflow',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemStatusBitStorageTestFailed = (
                    'nodeName'              => 'DemStatusBitStorageTestFailed',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemStorageConditionSupport = (
                    'nodeName'              => 'DemStorageConditionSupport',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_false,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemTriggerDcmReports = (
                    'nodeName'              => 'DemTriggerDcmReports',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_false,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemTriggerDltReports = (
                    'nodeName'              => 'DemTriggerDltReports',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_false,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemTriggerFiMReports = (
                    'nodeName'              => 'DemTriggerFiMReports',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_false,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemTriggerMonitorInitBeforeClearOk = (
                    'nodeName'              => 'DemTriggerMonitorInitBeforeClearOk',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_true,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemTypeOfDTCSupported = (
                    'nodeName'              => 'DemTypeOfDTCSupported',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DemTypeOfDTCSupported,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemTypeOfFreezeFrameRecordNumeration = (
                    'nodeName'              => 'DemTypeOfFreezeFrameRecordNumeration',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_DemTypeOfFreezeFrameRecordNumeration,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemGeneral = (
                    'nodeName'              => 'DemGeneral',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_FileRef,                     # must be here to offer the file ref for the following elements
                        \%DemParamDesc_Module,                      # must be here to offer the module ref for the following elements
                        \%DemParamDesc_DemGeneral__KEY,             # must be here to offer the key ref for the following elements
                        \%DemParamDesc_DemAgingCycleCounterProcessing,
                        \%DemParamDesc_DemClearDTCBehavior,
                        \%DemParamDesc_DemClearDTCLimitation,
                        \%DemParamDesc_DemDebounceCounterBasedSupport,
                        \%DemParamDesc_DemDebounceTimeBasedSupport,
                        \%DemParamDesc_DemDtcStatusAvailabilityMask,
                        \%DemParamDesc_DemDTCSuppressionSupport,
                        \%DemParamDesc_DemEventDisplacementSupport,
                        \%DemParamDesc_DemEnableConditionSupport,
                        \%DemParamDesc_DemEventCombinationSupport,
                        \%DemParamDesc_DemFreezeFrameCapture,
                        \%DemParamDesc_DemOBDSupport,
                        \%DemParamDesc_DemOperationCycleStatusStorage,
                        \%DemParamDesc_DemMaxNumberEventEntryMirror,
                        \%DemParamDesc_DemResetConfirmedBitOnOverflow,
                        \%DemParamDesc_DemStatusBitStorageTestFailed,
                        \%DemParamDesc_DemStorageConditionSupport,
                        \%DemParamDesc_DemSuppressionSupport,
                        \%DemParamDesc_DemTaskTime,
                        \%DemParamDesc_DemTriggerDcmReports,
                        \%DemParamDesc_DemTriggerDltReports,
                        \%DemParamDesc_DemTriggerFiMReports,
                        \%DemParamDesc_DemTriggerMonitorInitBeforeClearOk,
                        \%DemParamDesc_DemTypeOfDTCSupported,
                        \%DemParamDesc_DemTypeOfFreezeFrameRecordNumeration
                    ],
);

# ------ DemConfigSet Parameter ----
my %DemParamDesc_DemEventClass__KEY = (
                    'nodeName'              => 'DemEventClass__KEY',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'key',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDebounceCounterBased = (
                    'nodeName'              => 'DemDebounceCounterBased',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_DemDebounceBehavior,
                    ],
);

my %DemParamDesc_DemDebounceAlgorithmClass__KEY = (
                    'nodeName'              => 'DemDebounceAlgorithmClass__KEY',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'key',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDebounceTimeBase = (
                    'nodeName'              => 'DemDebounceTimeBase',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_DemDebounceBehavior,
                    ],
);

my %DemParamDesc_DemDebounceAlgorithmClass = (
                    'nodeName'              => 'DemDebounceAlgorithmClass',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_DemDebounceAlgorithmClass__KEY,
                        \%DemParamDesc_DemDebounceCounterBased,
                        \%DemParamDesc_DemDebounceTimeBase
                    ],
                    #'multiplicityOfUnderstruct' => 2,   # One of them is the xy__KEY.
);

my %DemParamDesc_DemEventClass = (
                    'nodeName'              => 'DemEventClass',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_DemEventClass__KEY,
                        \%DemParamDesc_DemDebounceAlgorithmClass,
                    ],
);

my %DemParamDesc_DemEventParameter__KEY = (
                    'nodeName'              => 'DemEventParameter__KEY',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'key',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemEventParameter = (
                    'nodeName'              => 'DemEventParameter',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 65535,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_FileRef,         # must be here to offer the file ref for the following elements
                        \%DemParamDesc_Module,          # must be here to offer the module ref for the following elements
                        \%DemParamDesc_DemEventParameter__KEY,      # must be here to offer the key ref for the following elements
                        \%DemParamDesc_DemEventClass
                    ],
);

my %DemParamDesc_DemDTCClass__KEY = (
                    'nodeName'              => 'DemDTCClass__KEY',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'key',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemImmediateNvStorage = (
                    'nodeName'              => 'DemImmediateNvStorage',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'EnumString',
                    'rangeRef'              => @Enum_bool_false,
                    'nameOfUnderStruct'     => ''
);

my %DemParamDesc_DemDTCClass = (
                    'nodeName'              => 'DemDTCClass',
                    'multiplicityLow'       => 0,
                    'multiplicityHigh'      => 65535,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_FileRef,                     # must be here to offer the file ref for the following elements
                        \%DemParamDesc_Module,                      # must be here to offer the module ref for the following elements
                        \%DemParamDesc_DemDTCClass__KEY,            # must be here to offer the key ref for the following elements
                        \%DemParamDesc_DemImmediateNvStorage,
                    ],
);

my %DemParamDesc_DemConfigSet = (
                    'nodeName'              => 'DemConfigSet',
                    'multiplicityLow'       => 1,
                    'multiplicityHigh'      => 1,
                    'rangeType'             => 'branch',
                    'rangeRef'              => '',
                    'nameOfUnderStruct'     =>
                    [
                        \%DemParamDesc_DemDTCClass,
                        \%DemParamDesc_DemEventParameter,
                    ],
);

# ----------------- DemParamDesc -----------------------------

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "Dem";
}

####################################################################################################
# Register (called by conf_process)
####################################################################################################
sub Register
{
    my $target_path_arr = $_[1];
    my $genfilelists     = $_[3];
    my $flist_arr        = $_[4];
    my @additional_files = ();
    my $file;

    &conf_process::Log("\n# start " . &WhoAmI() . " configuration script!\n");

    $gen_headers_target	= $$target_path_arr[1];
    $gen_dumps_target 	= $$target_path_arr[7];
    $gen_report_target 	= $$target_path_arr[6];
    $genPaVaStTarget    = $$target_path_arr[14];

    if ($genfilelists)
    {
        my $flist_gen_headers;	# List of all generated C-Header-Files

        $flist_gen_headers  = $$flist_arr[1];

        @additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;
    }


    #
    # Push intentions are obsolete in MDG1 because BCT reads the required info from the BAMF file
    #
}

####################################################################################################
# SetGlobals method (called by conf_process)
####################################################################################################
sub SetGlobals
{
}

####################################################################################################
# Forward method (called by conf_process)
####################################################################################################
sub Forward
{

    &conf_process::Log("\n# begin forward phase for " . &WhoAmI() . "\n");

    #######################################################
    # do plausibility checks on AUTOSAR configuration level
    #######################################################
    # e.g. consistency:
    # DemOBDSupport-DemTypeOfDTCSupported-DemDtcStatusAvailabilityMask
    # DemMaxNumberPrestoredFF-"number of events with prestore support"-DemMaxNumberEventEntryPrimary

	# Is any extended data record in DemGeneral configured?
	my %dataElmClsCfgd 	= ();		# configured data element class
	my %revsdDataRcrd 	= ();		# reversed hash of extended data
	my $internalDataCls;			# temp internal data class
	my $internalDataElm;			# temp internal data element
	my $extdDataRcrdRef;			# temp extended data record reference
	my $extdDataRcrdNum;			# temp extended data record number

	if (safeExists(\%DEM_h, ['Dem', 'DemGeneral', 'DemDataElementClass']))
	{
		foreach my $loopPtr_ph (@{$DEM_h{Dem}->{DemGeneral}->{DemDataElementClass}})
		{
			$internalDataCls = $loopPtr_ph->{DemDataElementClass__KEY}->{content};
			if (safeExists ($loopPtr_ph, ['DemInternalDataElementClass', 'DemInternalDataElement'])	)
			{
				$internalDataElm = $loopPtr_ph->{DemInternalDataElementClass}->{DemInternalDataElement}->{content};
				$dataElmClsCfgd{$internalDataCls} = $internalDataElm;

				if (safeExists ($loopPtr_ph, ['DemInternalDataElementClass', 'DemDataElementDataSize']))
				{
					$extdDataSize{$internalDataElm} = $loopPtr_ph->{DemInternalDataElementClass}->{DemDataElementDataSize}->{content};

					# check the existence of the configured data record
					if (safeExists(\%ExtdDataRcrdlen_h, [$internalDataElm]))
					{
						# check the configured size of the data record
						if ($ExtdDataRcrdlen_h{$internalDataElm} != $extdDataSize{$internalDataElm})
						{
							&Error('DSM2AR_ConfNotCorrect',
	            			    	"The configued data size (DemDataElementDataSize) for $internalDataElm is wrong.\n",
	                				$loopPtr_ph->{FileRef},$loopPtr_ph->{Module});
						}
					}
					else
					{
						&Error('DSM2AR_ConfNotCorrect',
            			   	 "The configued data record (DemInternalDataElement) $internalDataElm is not supported.\n",
                				$loopPtr_ph->{FileRef},$loopPtr_ph->{Module});
					}
				}
				else
				{
					# set the DemDataElementDataSize
					$extdDataSize{$internalDataElm}	= $ExtdDataRcrdlen_h{$internalDataElm};
				}
			}
		}
	}

	if (safeExists(\%DEM_h, ['Dem', 'DemGeneral', 'DemExtendedDataRecordClass']))
	{
		foreach my $loopPtr_ph (@{$DEM_h{Dem}->{DemGeneral}->{DemExtendedDataRecordClass}})
		{
			foreach my $curPtr_ph (@{$loopPtr_ph->{DemDataElementClassRef}})
			{
				$extdDataRcrdRef = $curPtr_ph->{content};
				$extdDataRcrdRef = getLastButOnePathElm($extdDataRcrdRef);

				if (safeExists(\%dataElmClsCfgd, [$extdDataRcrdRef]))
				{
					if (safeExists($loopPtr_ph, ['DemExtendedDataRecordNumber', 'content']))
					{
						$extdDataRcrdNum = $loopPtr_ph->{DemExtendedDataRecordNumber}->{content};

						# check uniqueness of the referenced records and the assigned record numbers
						if ((&existKeyError(\%revsdDataRcrd, $dataElmClsCfgd{$extdDataRcrdRef},
							'DSM2AR_ElemDouble', $loopPtr_ph->{FileRef}, $loopPtr_ph->{Module})) &&
							(&existKeyError(\%extdDataRcrd, $extdDataRcrdNum,
							'DSM2AR_ElemDouble', $loopPtr_ph->{FileRef}, $loopPtr_ph->{Module})))
						{
							# %revsdDataRcrd = ('Symbol' => 'Number')
							$revsdDataRcrd{$dataElmClsCfgd{$extdDataRcrdRef}} = $extdDataRcrdNum;

							# %extdDataRcrd = (('Number' => 'Symbol'))
							$extdDataRcrd{$extdDataRcrdNum} = $dataElmClsCfgd{$extdDataRcrdRef};
						}
					}
					else
					{
						&Error('DSM2AR_ConfNotCorrect',
	            		    	"The required data element number for $dataElmClsCfgd{$extdDataRcrdRef} does not exist; no reference is possible.\n",
		                		$curPtr_ph->{FileRef},$curPtr_ph->{Module});
					}
				}
				else
				{
					Warning('DSM2AR_ConfNotCorrect',
							"There is no DemInternalDataElementClass found to be referenced
            				by the configured DemDataElementClass $extdDataRcrdRef;
	            		    Currently only DemInternalDataElementClass is supported for reference of DemDataElementClass. \n",
	                		$curPtr_ph->{FileRef},$curPtr_ph->{Module});
				}
			}
		}
	}


    ############################################
    # push AUTOSAR events as DFC elements to XDI
    &ConvertEvent2DFC;
    ############################################

    # create the dump file of the DEM-Hash
    &conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_dem", &WhoAmI());

    # exit in case of errors
    if ($errMsg_s ne "")
    {
        &conf_process::Exit("Errors in Dem :\n" . $errMsg_s);
    }
}

####################################################################################################
# generate method (called by conf_process)
####################################################################################################
sub Generate
{
    &conf_process::Log("\n# begin generate phase for " . &WhoAmI() . "\n");

	&generateBswEventHeader();
	&generateConfigHeader();
	&generateBswEventMapReport();
	&generateDemPaVaSt();

    # Generate ShiftView PaVaSt file.
    generateShiftViewPaVaSt();

    # exit in case of errors
    if ($errMsg_s ne "")
    {
        &conf_process::Exit("Errors in Dem :\n" . $errMsg_s);
    }
}

####################################################################################################
# validate method (called by conf_process)
####################################################################################################
sub Validate
{
    &conf_process::Log("\n# begin validate phase for " . &WhoAmI() . "\n");

    $DEM_h{Dem} = &conf_process::Pop("Dem"); # the data to pop is specified by AR
    if (defined $DEM_h{Dem})
    {
    }
    else
    {
        return;
    }
    &TrimHash($DEM_h{Dem});
    &validateDemGeneral();
    &validateDemConfigSet();

    # exit in case of errors
    if ($errMsg_s ne "")
    {
        &conf_process::Exit("Errors in Dem :\n" . $errMsg_s);
    }
}

####################################################################################################
# local functions
####################################################################################################

sub Trim
{
    my $i = $_[0];

    $i =~ s/^\s+//; # leading whitespaces deleted
    $i =~ s/\s+$//; # trailing whitespaces deleted
    return $i;
}

#remove all leading and trailing whitespaces in the input hash
#scalar values are only expected in the form 'content' => 'scalar value'
sub TrimHash
{
    #remove all leading and trailing whitespaces in the array
    sub TrimArray
    {
        my $array_pa = $_[0];

        foreach my $element_p (@$array_pa)
        {
            if (ref($element_p) eq 'HASH')
            {
                &TrimHash($element_p);
            }
            elsif (ref($element_p) eq 'ARRAY')
            {
                &TrimArray($element_p);
            }
            else
            {
                #scalar => is not possible in input hash
            }
        }
    }

    my $hash_ph = $_[0];

    foreach my $key_s (keys %$hash_ph)
    {
        if (ref($hash_ph->{$key_s}) eq 'HASH')
        {
            &TrimHash($hash_ph->{$key_s});
        }
        elsif (ref($hash_ph->{$key_s}) eq 'ARRAY')
        {
            &TrimArray($hash_ph->{$key_s});
        }
        else
        {
            #scalar => Trim
            $hash_ph->{$key_s} = &Trim($hash_ph->{$key_s});
        }
    }
}

# stores the error messages
# EXIT will be performed at end of forward phase
sub Error
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    my $err_s = &dsmbas_xdi_ulf_process::Log('FATAL',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);

    # for error handling at end of forward phase
    $errMsg_s .= $err_s;
}

# stores the warning messages
sub Warning
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    &dsmbas_xdi_ulf_process::Log('WARN',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);
}

# stores the info messages
sub Info
{
    my $id_s     = $_[0];
    my $msg_s    = $_[1];
    my $file_s   = $_[2];
    my $module_s = $_[3];

    &dsmbas_xdi_ulf_process::Log('INFO',$id_s, $msg_s, &WhoAmI(), $file_s, $module_s);
}

# dereference an configuration reference to another AUTOSAR element
# usually AUTOSAR references are full qualified pathes like /AUTOSAR/DemRefConfig/DemConfigSet/Monitoring_05
# at DGS we reference just by main, so only the last element (here Monitoring_05) is required
sub DeRefArElement
{
    my $idRef_s     = $_[0];
    my $id_s = $idRef_s;

       if ($id_s =~ m/\/(\w+)$/)
       {
        $id_s = $1;
    }

    return $id_s;
}

# get the last but one object in a path
sub getLastButOnePathElm
{
	my @ret = split(/\//, $_[0]);
	return $ret[-2];
}

sub generateBswEventHeader
{
    my $headerFile =
      "/*********************************************************************************************\n"
    . " *   This is an automatically generated file! D o  n o t   e d i t ! \n"
    . " *   \n"
    . " *   The file is created by the dsm2autosar_dem scripts based on the information given by the\n"
    . " *   ECUC definition files.\n"
    . " *  \n"
    . " *********************************************************************************************/\n\n";

    # Open double-include protection
    $headerFile = $headerFile
      ."#ifndef _DSM2AUTOSAR_DEM_INTERRID_H\n"
      ."#define _DSM2AUTOSAR_DEM_INTERRID_H\n\n\n";

    my $arIdPrefix = "DemConf_DemEventParameter_";

    foreach my $eventSymbol_ph (@bswEventSymbols)
    {
        my $eventName_s	= $eventSymbol_ph->{eventName};
        my $dfcName_s	= $eventSymbol_ph->{dfcName};

        $headerFile = $headerFile
          ."#define $arIdPrefix$eventName_s  $arIdPrefix$dfcName_s \n"
      # symbolic #define of dfcName assumed here must match to output of dsmbas_out_pl.dump -> dsm2autosar_dem_intevtid.h
    }


    # Close double-include protection
    $headerFile = $headerFile . "\n#endif\n\n";

    conf_process::GenerateFile($gen_headers_target . "dsm2autosar_dem_interrid.h",
                                   $headerFile);
}

sub generateConfigHeader
{
    my $res;
    my $headerFile = "";

    #copy all DEM related infos

    $headerFile = $headerFile
        . "/*********************************************************************************************\n"
        . " *   This is an automatically generated file! D o  n o t   e d i t ! \n"
        . " *   \n"
        . " *   The file is created by the dsm2autosar_dem scripts based on the information given by the\n"
        . " *   ECUC definition files.\n"
        . " *  \n"
        . " *********************************************************************************************/\n"
        . "\n"
        . "\n"
        . "#ifndef DSM2AUTOSAR_DEM_AUTO_PUB_H\n"
        . "#define DSM2AUTOSAR_DEM_AUTO_PUB_H\n"
        . "\n"
          ;

    $res = 0;
    if (exists $DEM_h{Dem}->{DemGeneral}->{DemVersionInfoApi})
    {
        # Use string initialized variable to be able to detect wrong entries like "01"
        my $res_s = "";

        $res_s = $DEM_h{Dem}->{DemGeneral}->{DemVersionInfoApi}->{content};

        # Check for valid value of configuration item
        # String comparison also for values 0 and 1 to
        if ((lc($res_s) eq 'true') || ($res_s eq '1'))
        {
            $res = 1;
        }
        elsif ((lc($res_s) eq 'false') || ($res_s eq '0'))
        {
            $res = 0;
        }
        else
        {
            # if not supported value was found raise an error since we can not be sure that error will be detected later
            &Error('DSM_Gen_InvContent',
                   "DemGeneral configuraton element \"DemVersionInfoApi\" has an invalid value.\n".
                   " expected value: 0|1|false|true\n".
                   " found value: >$res_s<\n",
                   '','');
        }

    }
    $headerFile = $headerFile
        . "/* DemGeneral\\DemVersionInfoApi */\n"
        . "#define DSM2AUTOSAR_DEMVERSIONINFOAPI $res" ."u\n"
        . "\n"
        ;

    $headerFile = $headerFile
        . "#define DEM_ENABLECOND_CONF_MAX      0x03" . "u\n"
        . "\n"
        ;

	$headerFile = $headerFile
		. "/* DemGeneral\\DemExtendedDataRecordClass */\n"
		;

    foreach my $extdDataNum (sort keys %extdDataRcrd)
    {
        my $extdDataSymbol = $extdDataRcrd{$extdDataNum};
        $headerFile = $headerFile
        . "#define $extdDataSymbol $extdDataNum". "u\n"
        . "\n"
        ;
    }

    foreach my $extdDataElm (sort keys %extdDataSize)
    {
        my $DataSize = $extdDataSize{$extdDataElm};
        $headerFile = $headerFile
        . "#define $extdDataElm"
        . "_SIZE $DataSize"."u\n"
        . "\n"
        ;
    }

	$res = scalar(keys %extdDataRcrd);
    $headerFile = $headerFile
        ."#define DSM2AUTOSAR_MAXEXTDDATARECORD $res" . "u\n"
        . "\n"
        ;


    $headerFile = $headerFile
        . "#endif\n"
        . "\n"
        ;

    conf_process::GenerateFile($gen_headers_target . "dsm2autosar_dem_auto_pub.h",
                                   $headerFile);
}


sub generateBswEventMapReport
{
    my $file =
      "/*********************************************************************************************\n"
    . " *   This is an automatically generated file! D o  n o t   e d i t ! \n"
    . " *   \n"
    . " *   The file is created by the dsm2autosar_dem scripts based on the information given by the\n"
    . " *   ECUC definition files.\n"
    . " *  \n"
    . " *********************************************************************************************/\n\n";

    foreach my $eventMap_ph (@bswEventDfcMaps)
    {
        my $eventName_s	= $eventMap_ph->{eventName};
        my $dfcName_s	= $eventMap_ph->{dfcName};
        my $dfcLegacyName_s	= $eventMap_ph->{dfcLegacy};

        $file = $file
          ."BswEvent: $eventName_s \t -->GeneratedDfc: $dfcName_s \t -->LegacyDfcHint from Bsw: $dfcLegacyName_s \n"
    }

    conf_process::GenerateFile($gen_report_target . "dsm2autosar_dem_event_map_report.txt",
                                   $file);
}


sub generateDemPaVaSt
{
    my $resBuf = 0 ;
    my $resErr = 0 ;
    my $headFile = "";

	$headFile = $headFile
		."<?xml version=\"1.0\" encoding=\"ISO-8859-1\"?>\n"
		."<!DOCTYPE MSRSW PUBLIC \"-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN\" \"msrsw_v222_rb17.xml.dtd\">\n"
		."<MSRSW>\n"
  		."<CATEGORY>PaVaSt</CATEGORY>\n"
  		."<SW-SYSTEMS>\n"
    		."<SW-SYSTEM>\n"
      		."<SHORT-NAME>MEDC17</SHORT-NAME>\n"
       		."<INTRODUCTION>\n"
          		."<P>-</P>\n"
          		."<NOTE NOTE-TYPE=\"CAUTION\">\n"
             		."<P>Do not edit, automatic generated file may be overwritten by new make change Autosar configuration instead</P>\n"
          		."</NOTE>\n"
          		."<P></P>\n"
      		."</INTRODUCTION>\n"
      		."<SW-DATA-DICTIONARY-SPEC>\n"
          		."<DESC>Elements based on Autosar configuration. </DESC>\n"
          		."<SW-SYSTEMCONSTS>\n"
             		."<SW-SYSTEMCONST>\n"
                		."<SHORT-NAME>DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE</SHORT-NAME>\n"
                		."<DESC>Maximum number of elements in buffer for handling of BSW errors </DESC>\n"
                		."<CATEGORY>STABLE</CATEGORY>\n"
                		."<SW-VALUES-PHYS>\n";
    if (safeExists(\%DEM_h, ['Dem', 'DemGeneral', 'DemBswErrorBufferSize']))
	{
        $resBuf = $DEM_h{Dem}->{DemGeneral}->{DemBswErrorBufferSize}->{content};
	}
    $headFile = $headFile
                          ."<VF>$resBuf</VF>\n"
                		."</SW-VALUES-PHYS>\n"
                		."<SW-DATA-DEF-PROPS>\n"
                 		."<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>\n"
               		."</SW-DATA-DEF-PROPS>\n"
             		."</SW-SYSTEMCONST>\n";
    if (safeExists(\%DEM_h, ['Dem', 'DemGeneral', 'DemDevErrorDetect']))
	{
        $resErr = $DEM_h{Dem}->{DemGeneral}->{DemDevErrorDetect}->{content};
	}
    $headFile = $headFile
             		."<SW-SYSTEMCONST>\n"
                		."<SHORT-NAME>DSM2AUTOSAR_DEV_ERROR_DETECT</SHORT-NAME>\n"
                		."<DESC>Activate/Deactivate the Development Error Detection and Notification </DESC>\n"
                		."<CATEGORY>STABLE</CATEGORY>\n"
                		."<SW-VALUES-PHYS>\n"
                          ."<VF>$resErr</VF>\n"
                		."</SW-VALUES-PHYS>\n"
                		."<SW-DATA-DEF-PROPS>\n"
                 		."<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>\n"
               		."</SW-DATA-DEF-PROPS>\n"
             		."</SW-SYSTEMCONST>\n"
          		."</SW-SYSTEMCONSTS>\n"
       		."</SW-DATA-DICTIONARY-SPEC>\n"
       		."<SW-COMPONENT-SPEC>\n"
          		."<SW-COMPONENTS>\n"
             		."<SW-FEATURE>\n"
                		."<SHORT-NAME>DSM2AUTOSAR</SHORT-NAME>\n"
                		."<CATEGORY>FCT</CATEGORY>\n"
                		."<SW-FEATURE-VARIANT>\n"
                  		."<SHORT-NAME>DSM2AUTOSAR</SHORT-NAME>\n"
                		."</SW-FEATURE-VARIANT>\n"
                		."<SW-FEATURE-OWNED-ELEMENTS>\n"
                   		."<SW-FEATURE-ELEMENTS>\n"
                      		."<SW-SYSTEMCONST-REFS>\n"
                        		."<SW-SYSTEMCONST-REF>DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE</SW-SYSTEMCONST-REF>\n"
                        		."<SW-SYSTEMCONST-REF>DSM2AUTOSAR_DEV_ERROR_DETECT</SW-SYSTEMCONST-REF>\n"
                      		."</SW-SYSTEMCONST-REFS>\n"
                   		."</SW-FEATURE-ELEMENTS>\n"
                		."</SW-FEATURE-OWNED-ELEMENTS>\n"
                		."<SW-FEATURE-INTERFACES>\n"
                   		."<SW-FEATURE-INTERFACE>\n"
                      		."<SHORT-NAME>DSM2AUTOSAR_Ex</SHORT-NAME>\n"
                      		."<CATEGORY>EXPORT</CATEGORY>\n"
                      		."<SW-INTERFACE-EXPORTS>\n"
                         		."<SW-INTERFACE-EXPORT>\n"
                           		."<SW-INTERFACE-EXPORT-SCOPE>\n"
                              		."<SW-INTERFACE-EXPORT-LEVEL>PARENT</SW-INTERFACE-EXPORT-LEVEL>\n"
                           		."</SW-INTERFACE-EXPORT-SCOPE>\n"
                            		."<SW-FEATURE-ELEMENTS>\n"
                              		."<SW-SYSTEMCONST-REFS>\n"
                                   		."<SW-SYSTEMCONST-REF>DSM2AUTOSAR_DEMBSWERRORBUFFERSIZE</SW-SYSTEMCONST-REF>\n"
                                   		."<SW-SYSTEMCONST-REF>DSM2AUTOSAR_DEV_ERROR_DETECT</SW-SYSTEMCONST-REF>\n"
                              		."</SW-SYSTEMCONST-REFS>\n"
                            		."</SW-FEATURE-ELEMENTS>\n"
                         		."</SW-INTERFACE-EXPORT>\n"
                      		."</SW-INTERFACE-EXPORTS>\n"
                   		."</SW-FEATURE-INTERFACE>\n"
                		."</SW-FEATURE-INTERFACES>\n"
             		."</SW-FEATURE>\n"
          		."</SW-COMPONENTS>\n"
       		."</SW-COMPONENT-SPEC>\n"
    		."</SW-SYSTEM>\n"
  		."</SW-SYSTEMS>\n"
		."</MSRSW>\n";

    conf_process::GenerateFile($genPaVaStTarget .
                               "dsm2autosar_dem_auto_pavast.xml",
                               $headFile);
}

# validates the DemGeneral part of the Dem Configuration
sub validateDemGeneral
{
    my ($name, $type);
    ($name, $type) = validateDemParameter(\%DemParamDesc_DemGeneral, 'DemGeneral', 'tag', $DEM_h{Dem}, '', '');
}

# validates the DemConfigSet part of the Dem Configuration
sub validateDemConfigSet
{
    my ($name, $type);
    ($name, $type) = validateDemParameter(\%DemParamDesc_DemConfigSet, 'DemConfigSet', 'tag', $DEM_h{Dem}, '', '');
}

# validates the referenced objects in the Dem configuration
sub validateRef
{
    my $value = $_[0];
    my $pathOfReferenced_h;
    my $desc_h;

    # Get rid of the prefix in the path to the referred to object
    my $keyContent = $value;
    $keyContent =~ s/\/RB\/UBK\/Project\/EcucModuleConfigurationValuess\/Dem\///;

    if ($keyContent =~ m/DemGeneral\//)
    {
        $pathOfReferenced_h = $DEM_h{Dem}{DemGeneral};
        $desc_h = \%DemParamDesc_DemGeneral;
        $keyContent =~ s/DemGeneral\///;
    }
    elsif ($keyContent =~ m/DemConfigSet\//)
    {
        $pathOfReferenced_h = $DEM_h{Dem}{DemConfigSet};
        $desc_h = \%DemParamDesc_DemConfigSet;
        $keyContent =~ s/DemConfigSet\///;
    }
    else
    {
        &Error('DSM2AR_ConfNotCorrect',
               "Wrong root >$keyContent< for the reference search is used.\n",
               '','');
    }

    my @pathPart_arr = split /\//, $keyContent;
    my $foundPath;

    foreach my $pathPart (@pathPart_arr)
    {
        # Generally the next level could consist of more than one understructure and each of them could be array or scalar.
        $foundPath = '';
        foreach my $nextDesc_h (@{$desc_h->{nameOfUnderStruct}})
        {
            if ($nextDesc_h->{multiplicityHigh} > 1)
            {
                foreach my $elem (@{$pathOfReferenced_h->{$nextDesc_h->{nodeName}}})
                {
                    if ($elem->{$nextDesc_h->{nodeName}.'__KEY'}->{content} eq $pathPart)
                    {
                        # The next level is found
                        $foundPath = $nextDesc_h;
                        $pathOfReferenced_h = $elem;
                        $desc_h = $foundPath;

                        last;
                    }
                }
            }
            else
            {
                if ($pathOfReferenced_h->{$nextDesc_h->{nodeName}}->{$nextDesc_h->{nodeName}.'__KEY'}->{content} eq $pathPart)
                {
                    # The next level is found
                    $foundPath = $nextDesc_h;
                    $pathOfReferenced_h = $pathOfReferenced_h->{$nextDesc_h->{nodeName}};
                    $desc_h = $foundPath;
                }
            }
            if ($foundPath ne '')
            {
                last;
            }
        }
    }

    if ($foundPath ne '')
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

# validates a DemParameter and its understructure iteratively.
sub validateDemParameter
{
    my $paramDefed = 0;
    my ($demParam, $demTagName_s, $demTagType_s, $prev_Ptr, $FileRef_s, $Module_s) = @_;

    # validate this Dem Parameter
    my $demParamName = $demParam->{nodeName};
    if ($demParam->{multiplicityHigh} == 0)
    {
        # This parameter is not of interest right now
    }
    else
    {
        if (exists ($prev_Ptr->{$demParamName}))
        {
            my $cur_Ptr = $prev_Ptr->{$demParamName};

            if ('FileRef' eq $demParamName)
            {
                $FileRef_s = $cur_Ptr;
            }
            elsif ('Module' eq $demParamName)
            {
                $Module_s = $cur_Ptr;
            }

            if (exists $DemKey_h{$demParamName})
            {
                if (exists($cur_Ptr->{content}))
                {
                    $demTagName_s = $cur_Ptr->{content};
                    #Info('ValiScriptTest',
                    #           "The tag Name is >$demTagName_s<.\n",
                    #            $FileRef_s,$Module_s);
                }
                else
                {
                    &Error('DSM2AR_ConfNotCorrect',
                            "The DemKey >$DemKey_h{$demParamName}< has no content!!\n",
                            $FileRef_s, $Module_s);
                }
                $demTagType_s = $DemKey_h{$demParamName};
            }
            if (-1 == $demParam->{multiplicityLow})
            {
                # This parameter/container is not supported but has functional effect
                &Error('DSM_Gen_InvContent',
                       "The parameter/container >$demParam->{nodeName}< for the >$demTagType_s< >$demTagName_s< is not supported.\n",
                        $FileRef_s,$Module_s);
            }
            else
            {
                # This referencing parameter is supported.
            if ('EnumString' eq $demParam->{rangeType})
            {
                if (ref($cur_Ptr) eq 'ARRAY')
                {
                    foreach my $element (@$cur_Ptr)
                    {
                        if (exists($element->{content}))
                        {
                                isInStringEnum($element->{content}, $demTagName_s, $demTagType_s, $demParamName, $FileRef_s, $Module_s, $demParam->{rangeRef});
                        }
                        else
                        {
                                &Error('DSM2AR_ConfNotCorrect',
                                        "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                        $FileRef_s, $Module_s);
                        }
                    }
                }
                elsif (ref($cur_Ptr) eq 'HASH')
                {
                    if (exists($cur_Ptr->{content}))
                    {
                            isInStringEnum($cur_Ptr->{content}, $demTagName_s, $demTagType_s, $demParamName, $FileRef_s, $Module_s, $demParam->{rangeRef});
                    }
                    else
                    {
                            &Error('DSM2AR_ConfNotCorrect',
                                    "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                    $FileRef_s, $Module_s);
                    }
                }
                else
                {
                    &Error('DSM2AR_ConfNotCorrect',
                                "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has the type of which is neither ARRAY nor HASH!!\n",
                            $FileRef_s, $Module_s);
                }
            }
            elsif ('MinMax' eq $demParam->{rangeType})
            {
                my %rec_h;
                if (ref($cur_Ptr) eq 'ARRAY')
                {

                    foreach my $element (@$cur_Ptr)
                    {
                        if (exists($element->{content}))
                        {
                                &CheckRangeMinMax($element->{content}, $demParam->{rangeRef}->{MIN}, $demParam->{rangeRef}->{MAX}, $demTagName_s, $demTagType_s, $demParamName, $FileRef_s, $Module_s);

                        if (exists $demParam->{uniquenessCheck})
                        {
                            if (exists $rec_h{$element->{content}})
                            {
                                &Error('DSM_Gen_InvContent',
                                            "The configured value for >$demTagName_s< of the parameter >$demParamName< is not unique and therefore wrong.\n",
                                        $FileRef_s, $Module_s);
                            }
                            else
                            {
                                $rec_h{$element->{content}} = 1;

                                }
                            }
                        }
                        else
                        {
                                &Error('DSM2AR_ConfNotCorrect',
                                        "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                        $FileRef_s, $Module_s);
                        }
                    }
                }
                elsif (ref($cur_Ptr) eq 'HASH')
                {
                    if (exists($cur_Ptr->{content}))
                    {
                            &CheckRangeMinMax($cur_Ptr->{content}, $demParam->{rangeRef}->{MIN}, $demParam->{rangeRef}->{MAX}, $demTagName_s, $demTagType_s, $demParamName, $FileRef_s, $Module_s);


                    if (exists $demParam->{uniquenessCheck})
                    {
                        if (exists $rec_h{$cur_Ptr->{content}})
                        {
                            &Error('DSM_Gen_InvContent',
                                        "The configured value for >$demTagName_s< of the parameter >$demParamName< is not unique and therefore wrong.\n",
                                    $FileRef_s, $Module_s);
                        }
                        else
                        {
                            $rec_h{$cur_Ptr->{content}} = 1;

                            }
                        }
                    }
                    else
                    {
                            &Error('DSM2AR_ConfNotCorrect',
                                    "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                    $FileRef_s, $Module_s);
                    }
                }
                else
                {
                    &Error('DSM2AR_ConfNotCorrect',
                                "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has the type of which is neither ARRAY nor HASH!!\n",
                            $FileRef_s, $Module_s);
                }
            }
            elsif ('ref' eq $demParam->{rangeType})
                {

                my %rec_h;

                # reads the configured value
                if (ref($cur_Ptr) eq 'ARRAY')
                {
                    foreach my $refer (@$cur_Ptr)
                    {

# The referenced parameter is not validated right now
#                        if (0 == validateRef($refer->{content}))
#                        {
#                            &Error('DSM2AR_ConfNotCorrect',
#                                    "For >$demParamName< the reference value >$refer->{content}< is wrong\n",
#                                    '','');
#                        }
######################################################

                        if (exists $demParam->{uniquenessCheck})
                        {
                            if (exists $refer->{content})
                            {
                            if (exists $rec_h{$refer->{content}})
                            {
                                &Error('DSM_Gen_InvContent',
                                        "The configured value for >$demParamName< is not unique and therefore wrong.\n",
                                        '','');
                            }
                            else
                            {
                                $rec_h{$refer->{content}} = 1;
                                }
                            }
                            else
                            {
                                    &Error('DSM2AR_ConfNotCorrect',
                                            "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                            $FileRef_s, $Module_s);
                            }
                        }
                    }
                }
                elsif(ref($cur_Ptr) eq 'HASH')
                {

# The referenced parameter is not validated right now
#                    if (0 == validateRef($cur_Ptr->{content}))
#                    {
#                        &Error('DSM2AR_ConfNotCorrect',
#                                "For >$demParamName< the reference value >$cur_Ptr->{content}< is wrong\n",
#                                '','');
#                    }
#####################################################

                    if (exists $demParam->{uniquenessCheck})
                    {
                        if (exists $cur_Ptr->{content})
                        {
                        if (exists $rec_h{$cur_Ptr->{content}})
                        {
                            &Error('DSM_Gen_InvContent',
                                    "The configured value for >$demParamName< is not unique and therefore wrong.\n",
                                    '','');
                        }
                        else
                        {
                            $rec_h{$cur_Ptr->{content}} = 1;

                            }
                        }
                        else
                        {
                                &Error('DSM2AR_ConfNotCorrect',
                                        "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                        $FileRef_s, $Module_s);
                        }
                    }
                }
                else
                {
                    &Error('DSM2AR_ConfNotCorrect',
                                "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has the type of which is neither ARRAY nor HASH!!\n",
                            $FileRef_s, $Module_s);
                }
            }
            elsif ('EnumInt' eq $demParam->{rangeType})
            {
                # reads the configured value
                if (ref($cur_Ptr) eq 'ARRAY')
                {
                    foreach my $elem (@$cur_Ptr)
                    {
                        if (exists $elem->{content})
                        {
                                isInIntEnum($elem->{content}, $demTagName_s, $demTagType_s, $demParamName, $FileRef_s, $Module_s, $demParam->{rangeRef});
                        }
                        else
                        {
                                &Error('DSM2AR_ConfNotCorrect',
                                        "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                        $FileRef_s, $Module_s);
                        }
                    }
                }
                elsif(ref($cur_Ptr) eq 'HASH')
                {
                    if (exists $cur_Ptr->{content})
                    {
                            isInIntEnum($cur_Ptr->{content}, $demTagName_s, $demTagType_s, $demParamName, $FileRef_s, $Module_s, $demParam->{rangeRef});
                    }
                    else
                    {
                                &Error('DSM2AR_ConfNotCorrect',
                                        "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has no content!!\n",
                                        $FileRef_s, $Module_s);
                    }
                }
                else
                {
                    &Error('DSM2AR_ConfNotCorrect',
                                "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has the type of which is neither ARRAY nor HASH!!\n",
                            '','');
                }
            }
            elsif ('EnumIntPlus' eq $demParam->{rangeType})
            {
                # For this type we have to validate the combination of the key and value in the understructures.
                # The content of the understructure with the refType == EnumKey serves as key and
                # the content of the understructure with the refType == EnumValue serves as value.
                # If the value is not configured, then the dafault value is taken from the hash definition.

                # Get the content of key from the understructure
                my $EnumKey = '';
                my $EnumValue = '';
                my $EnumCnt = 0;
                foreach my $understr (@{$demParam->{nameOfUnderStruct}})
                {
                    if ($understr->{rangeType} eq 'EnumKey')
                    {
                        $EnumKey = $understr->{nodeName};
                        $EnumCnt = $EnumCnt + 1;
                    }
                    elsif ($understr->{rangeType} eq 'EnumValue')
                    {
                        $EnumValue = $understr->{nodeName};
                        $EnumCnt = $EnumCnt + 1;
                    }
                    else
                    {
                        #&Error('DSM_Script_Error',
                        #        "The rangeType of some understructures of a node with type of EnumIntPlus is wrong >$understr->{rangeType}<!!\n",
                        #        '','');
                    }
                }

                if ($EnumCnt != 2)
                {
                    #&Error('DSM_Script_Error',
                    #"The EnumKey and/or EnumValue in the understructure of a node with type of EnumIntPlus are/is missing or over-defined!!\n",
                    #'','');
                }
                else
                {
                    #Info('ValiScriptTest', "The reference of cur_Ptr pointing to >$demParamName< is an array!!\n.", '','');
                }
                if (ref($cur_Ptr) eq 'ARRAY')
                {
                    foreach my $elem (@$cur_Ptr)
                    {
                        #if (exists $elem->{$EnumKey}->{content})
                        if (safeExists($elem, [$EnumKey, 'content']))
                        {
                            if (safeExists($elem, [$EnumValue, 'content']))
                            {
                                # Get the content of value from the understructure
                                isInIntEnumPlus($elem->{$EnumKey}->{content}, $elem->{$EnumValue}->{content}, $demTagName_s, $demParamName, $FileRef_s, $Module_s, $demParam->{rangeRef});
                            }
                            else
                            {
                                # set the value to the default one from the hash definition,
                                # but this is not the task of validation.
                            }
                        }
                        else
                        {
                            &Error('DSM_Gen_ReqTagMis',
                                    "The configuration for >$EnumKey< is missing\n",
                                    $FileRef_s, $Module_s);
                        }
                    }
                }
                elsif(ref($cur_Ptr) eq 'HASH')
                {
                    if (safeExists($cur_Ptr, [$EnumKey, 'content']))
                    {
                        #if (exists $cur_Ptr->{$EnumValue}->{content})
                        if (safeExists($cur_Ptr, [$EnumValue, 'content']))
                        {
                            # Get the content of value from the understructure
                            isInIntEnumPlus($cur_Ptr->{$EnumKey}->{content}, $cur_Ptr->{$EnumValue}->{content}, $demTagName_s, $demTagType_s, $demParamName, $FileRef_s, $Module_s, $demParam->{rangeRef});
                        }
                        else
                        {
                            # set the value to the default one from the hash definition,
                            # but this is not the task of validation.
                        }
                    }
                    else
                    {
                        &Error('DSM_Gen_ReqTagMis',
                                "The configuration for >$EnumKey< is missing\n",
                                $FileRef_s, $Module_s);
                    }
                }
                else
                {
                    &Error('DSM2AR_ConfNotCorrect',
                                "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< has the type of which is neither ARRAY nor HASH!!\n",
                            $FileRef_s, $Module_s);
                }
            }
            elsif ('branch' eq $demParam->{rangeType})
                {
                    # This parameter is only the container of further containers/parameters.
                    # Therefore does not need any checks on its value.
                    #Info('ValiScriptTest',
                    #           "The branch >$demParamName< in the >$demTagType_s< >$demTagName_s< is configured.\n",
                    #            $FileRef_s,$Module_s);

            }
            elsif ('key' eq $demParam->{rangeType})
            {
                # This parameter is a key parameter and therefore does not need any check on its value.
                #Info('ValiScriptTest',
                #           "The key >$demParam->{nodeName}< in the >$demTagType_s< >$demTagName_s< is configured.\n",
                #            $FileRef_s,$Module_s);
            }
            elsif ('FreeText' eq $demParam->{rangeType})
                {
                    # This parameter is a free text parameter and therefore does not need any check on its value.
                    #Info('ValiScriptTest',
                    #           "The FreeText >$demParam->{nodeName}< in the >$demTagType_s< >$demTagName_s< is configured.\n",
                    #        $FileRef_s,$Module_s);

                }
            elsif ('EnumKey' eq $demParam->{rangeType})
            {
                # This parameter is an understructure of the type EnumKey. It should be already completely handled there.
                #Info('ValiScriptTest',
                #           "The EnumKey >$demParam->{nodeName}< in the >$demTagType_s< >$demTagName_s< is configured.\n",
                #            $FileRef_s,$Module_s);
            }
            elsif ('EnumValue' eq $demParam->{rangeType})
            {
                # This parameter is an understructure of the type EnumValue. It should be already completely handled there.
                #Info('ValiScriptTest',
                #           "The EnumValue >$demParam->{nodeName}< in the >$demTagType_s< >$demTagName_s< is configured.\n",
                #            $FileRef_s,$Module_s);
            }
            else
            {
            }

            my $multi_cnt = 0;
            my $NrOfElem = 1;
            if (1 < $demParam->{multiplicityHigh})
            {
                $NrOfElem = @{$prev_Ptr->{$demParamName}};
            }

            while ($multi_cnt < $NrOfElem) {
                # check for the next level

                # go for the next lower level
                if ($demParam->{nameOfUnderStruct} ne '')
                {
                    my @nextDemParam_arr = @{$demParam->{nameOfUnderStruct}};
                    my $paramDefed_lowerLevel;
                        my $loopNr = 0;
                        my $multi = 0;

                        if (exists $demParam->{multiplicityOfUnderstruct})
                    {
                            $loopNr = $demParam->{multiplicityOfUnderstruct};
                                $multi = $demParam->{multiplicityOfUnderstruct} - 1;  # remove that one for the __KEY
                    }

                    if (1 < $demParam->{multiplicityHigh})
                    {
                        $cur_Ptr = ($prev_Ptr->{$demParamName})->[$multi_cnt];
                    }

                        my $nextDemTagName_s = $demTagName_s;
                        my $nextDemTagType_s = $demTagType_s;
                    foreach my $nextDemParam (@nextDemParam_arr)
                    {
                            ($nextDemTagName_s, $nextDemTagType_s, $paramDefed_lowerLevel, $FileRef_s, $Module_s) = validateDemParameter($nextDemParam, $nextDemTagName_s, $nextDemTagType_s, $cur_Ptr, $FileRef_s, $Module_s);

                            if (exists $demParam->{multiplicityOfUnderstruct})
                            {
                                $loopNr = $loopNr - $paramDefed_lowerLevel;
                    }
                        }
                        if (0 < $loopNr)
                    {
                        &Error('DSM2AR_ConfNotCorrect',
                                "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< is less configured than required >$multi<.\n",
                                $FileRef_s, $Module_s);
                    }
                        elsif (0 > $loopNr)
                        {
                            &Error('DSM2AR_ConfNotCorrect',
                                    "The parameter >$demParamName< in the >$demTagType_s< >$demTagName_s< is more configured than required >$multi<.\n",
                                    $FileRef_s, $Module_s);
                }
                    }
                $multi_cnt++;
            }
            $paramDefed = 1;
            }
        }
        else
        {
            if (0 < $demParam->{multiplicityLow})
            {
                &Error('DSM2AR_ConfNotCorrect',
                        "The parameter >$demParamName< for the >$demTagType_s< >$demTagName_s< is mandatory but not configured.\n",
                        $FileRef_s, $Module_s);
            }
            else
            {
                #Info('ValiScriptTest',
                #       "The parameter >$demParamName< for the >$demTagType_s< >$demTagName_s< is optional and not configured.\n",
                #        $FileRef_s, $Module_s);
            }
        }
    }
    #Info('DemValidate', "Leaving the validation.\n", $FileRef_s, $Module_s);
    ($demTagName_s, $demTagType_s, $paramDefed, $FileRef_s, $Module_s);
}

################################################################################################
# converting functions
################################################################################################

# converting DFCs, push rather to XDI hash than to DSM hash in order to get all XDI checks
sub ConvertEvent2DFC
{
       # there are multiple DemConfigSets in an array element, but we process only the first one (as CDG Dem)
       # loop over all DemConfigSets is also possible
    if (safeExists(\%DEM_h, ['Dem', 'DemConfigSet']) &&
        (exists $DEM_h{Dem}->{DemConfigSet}) &&
        (exists $DEM_h{Dem}->{DemConfigSet}->{DemEventParameter}))
    {
        foreach my $curPtr_ph (@{$DEM_h{Dem}->{DemConfigSet}->{DemEventParameter}})
        {
            my %DFC_h = ();
            my $dfcName_s = "";
            my $dfcLegacyName_s = "not available";
            my $eventName_s = "";

            my $demDtcClassRef_s = "";
            my $demDTCClassFound_s = '0';
            my $demDTCClassPtr_ph;

            if (&ExistsRequiredTag($curPtr_ph,'DemEventParameter__KEY',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $eventName_s = $curPtr_ph->{DemEventParameter__KEY}->{content};
            }

            # DemEventParameter\DemDTCClassRef is optional, but points to additional configuration
            if (safeExists($curPtr_ph, ['DemDTCClassRef']))
            {
                $demDtcClassRef_s = $curPtr_ph->{DemDTCClassRef}->{content};

                # search DemDTCClass of event
                # $demDtcClassRef_s contains a full qualified path like /AUTOSAR/DemRefConfig/DemConfigSet/DTC_DrivingCycle
                if (exists $DEM_h{Dem}->{DemConfigSet}->{DemDTCClass})
                {
                    foreach my $loopPtr_ph (@{$DEM_h{Dem}->{DemConfigSet}->{DemDTCClass}})
                    {
                        if (safeExists($loopPtr_ph, ['DemDTCClass__KEY']))
                        {
                            my $demDtcClassShortname_s = $loopPtr_ph->{DemDTCClass__KEY}->{content};

                            if ($demDtcClassRef_s =~ m/\/$demDtcClassShortname_s$/)
                            {
                                $demDTCClassFound_s = '1';
                                $demDTCClassPtr_ph = $loopPtr_ph; # namespace of loopPtr_ph is restricted to foreach
                                last;
                            }
                        }
                    }
                    if ($demDTCClassFound_s eq '0')
                    {
                        &Error('DSM_Gen_ReqTagMis',
                           "$demDtcClassRef_s of event $eventName_s does not exist.\n",
                            $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
            }

            # DSM_XDI_DFC_NAME
            $dfcName_s = &EventName2DfcName($eventName_s);
            $DFC_h{DSM_XDI_DFC_NAME}->{content} = $dfcName_s;
            #&CheckElementNameDef($dfcName_s,'DFC', $curPtr_ph->{FileRef}, $curPtr_ph->{Module});

            if (!isEmpty($curPtr_ph, ['DemEventClassRB', 'DgsDfcName',
                                      'content']))
            {
                $dfcLegacyName_s = $curPtr_ph->{DemEventClassRB}->{DgsDfcName}->{content};
            }

            my %eventMap = (
                                'eventName' => $eventName_s,
                                'dfcName'	=> $dfcName_s,
                                'dfcLegacy'	=> $dfcLegacyName_s
                                );
            push @bswEventDfcMaps, \%eventMap;

            # DSM_XDI_DFC_COUNT, set to 1
            $DFC_h{DSM_XDI_DFC_COUNT}->{content} = 1;

            # DSM_XDI_DFC_READY_GRP
            if (safeExists($curPtr_ph, ['DemEventClass', 'DemEventOBDReadinessGroup']))
            {
            	my $xdiRdyGrp = 'NotXdiTranslatedDemEventOBDReadinessGroup'; # default value will break dsmbas_rdy if it is not translated
            	my $demRdyGrp = $curPtr_ph->{DemEventClass}->{DemEventOBDReadinessGroup}->{content};

            	if (safeExists(\%DemRdyGrp2XdiRdyGrp_h, [$demRdyGrp]))
            	{
                    $xdiRdyGrp = $DemRdyGrp2XdiRdyGrp_h{$demRdyGrp};
            	}
            	$DFC_h{DSM_XDI_DFC_READY_GRP}->{content} = $xdiRdyGrp;
            }
            else
            # no DemEventOBDReadinessGroup
            {
                &Error('DSM_Gen_ReqTagMis',
                "In definition of $eventName_s: DemEventOBDReadinessGroup is missing \n"
                 ,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }

            #Mapping of Autosar debouncing methods to DSM_XDI_DFC_DEB_METHOD
            #DSM_XDI_DFC_DEB_METHOD set to NO_DEBOUNCE, dsmbas-ddrc handles AUTOSAR debouncing methods
            my $debMethod_s = 'NO_DEBOUNCE';
            $DFC_h{DSM_XDI_DFC_DEB_METHOD}->{content} = $debMethod_s;

            # DSM_XDI_DFC_RESET_AT_INI, set to 'no'
            my $resetAtIni_s = 'no';
            # XDI sets ResetAtIni and ResetAtReInit consistent
            $DFC_h{DSM_XDI_DFC_RESET_AT_INI}->{content} = $resetAtIni_s;

            # DSM_XDI_DFC_MIL, derive from DemDTCClass\DemDTCKind
            my $mil_s = 'no';
            if ($demDTCClassFound_s eq '1')
            {
                my $mil_s = $demDTCClassPtr_ph->{DemDTCKind}->{content};
                if (safeExists(\%DTCKind2MIL_h, [$mil_s]))
                {
                    $mil_s = $DTCKind2MIL_h{$mil_s};
                }
                else
                {
                    &Error('DSM_Gen_InvContent',
                           "Value >$mil_s< for DemDTCKind in definition of parameter >$demDtcClassRef_s< belongig to >$eventName_s< is invalid.\n",
                            $curPtr_ph->{FileRef},$curPtr_ph->{Module});
                }
            }
            $DFC_h{DSM_XDI_DFC_MIL}->{content} = $mil_s;
            #    &CheckBool($mil_s,
            #               'DSM_XDI_DFC_MIL',$dfcName_s,
            #               $curPtr_ph->{FileRef},$curPtr_ph->{Module});

            # DSM_XDI_DFC_GRP_RPR set to ''
            $DFC_h{DSM_XDI_DFC_GRP_RPR}->{content} = '';

            # DSM_XDI_DFC_LOC_INHIBIT set to 'no'
            $DFC_h{DSM_XDI_DFC_LOC_INHIBIT}->{content} = 'no';

            # copy FileRef and Module
            $DFC_h{FileRef} = $curPtr_ph->{FileRef};
            $DFC_h{Module} = $curPtr_ph->{Module};

            # Is ShiftView enabled for this Dem event?
            if (safeExists($curPtr_ph, ['DemEventClassRB', 'DemShiftView']))
            {
                # Yes, is the value empty?
                if (isEmpty($curPtr_ph, ['DemEventClassRB', 'DemShiftView',
                                         'content']))
                {
                    # Yes, emit an ULF error that an empty ShiftView
                    # identifier is forbidden.
                    Error('DSM_Gen_InvContent', "In definition of " .
                          "$eventName_s: ShiftView identifier must not be ".
                          "empty", $curPtr_ph->{FileRef},
                          $curPtr_ph->{Module});
                }

                my $shiftView = ($curPtr_ph->{DemEventClassRB}->
                                 {DemShiftView}->{content});

                # Use ShiftView value as module name.
                $DFC_h{Module} = $shiftView;

                # Set a marker that a SW feature needs to be generated for
                # this ASAP2 function.
                $asap2Functions{$shiftView} = 1;
            }

            # add DFC
            push @{$XDI_h{DSM_XDI}->{DSM_XDI_DFC}}, \%DFC_h;

            my %eventSymbol = (
                                'eventName' => $eventName_s,
                                'dfcName'	=> $dfcName_s
                                );
            push @bswEventSymbols, \%eventSymbol;

            # DemEventParameter\DemCallbackInitMForE
            if (safeExists($curPtr_ph, ['DemCallbackInitMForE']))
            {
                # transform to DSM_CALLBACK_INIT_MONITOR_FOR_EVENT
                my %dsmInitEvt_h = ();

                $dsmInitEvt_h{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT_DFC}->{content} = $dfcName_s;
                if (safeExists($curPtr_ph, ['DemCallbackInitMForE', 'DemCallbackInitMForEFnc']))
                {
                    # callback function is given
                    $dsmInitEvt_h{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT_FUNCTION}->{content} = $curPtr_ph->{DemCallbackInitMForE}->{DemCallbackInitMForEFnc}->{content};
                }
                else
                {
                    # callback will be triggered by R-port of Dem
                }

                # copy FileRef and Module
                $dsmInitEvt_h{FileRef} = $curPtr_ph->{FileRef};
                $dsmInitEvt_h{Module} = $curPtr_ph->{Module};

                # add DSM_CALLBACK_INIT_MONITOR_FOR_EVENT
                push @{$DSM_h{DSM}->{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT}}, \%dsmInitEvt_h;
            }

        }
        # push the converted DFC information to the DSM_XDI module
        &conf_process::Push( &WhoAmI(), ["DSM_XDI", "DSM_XDI_DFC"], \@{$XDI_h{DSM_XDI}->{DSM_XDI_DFC}});

        #push the converted DSM_CALLBACK_INIT_MONITOR_FOR_EVENT information to DSM module
        &conf_process::Push( &WhoAmI(), ["DSM", "DSM_CALLBACK_INIT_MONITOR_FOR_EVENT"], \@{$DSM_h{DSM}->{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT}});
    }
}

# create valid DFC name
sub EventName2DfcName
{
    my $input_s       = $_[0]; # AUTOSAR event name

    # add prefix "DFC_"
    return "DFC_".$input_s;
}

# Function to generate the PaVaSt file for ShiftView.
sub generateShiftViewPaVaSt
{
    my $header = <<END;
<?xml version="1.0" encoding="ISO-8859-1"?>
<!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN" "msrsw_v222_rb17.xml.dtd">
<MSRSW>
  <CATEGORY>PaVaSt</CATEGORY>
  <SW-SYSTEMS>
    <SW-SYSTEM>
      <SHORT-NAME>MEDC17</SHORT-NAME>
      <SW-COMPONENT-SPEC>
        <SW-COMPONENTS>
END
    my $swFeatureTemplate = <<END;
          <SW-FEATURE>
            <SHORT-NAME>%0</SHORT-NAME>
            <CATEGORY>FCT</CATEGORY>
          </SW-FEATURE>
END
    my $footer = <<END;
        </SW-COMPONENTS>
      </SW-COMPONENT-SPEC>
    </SW-SYSTEM>
  </SW-SYSTEMS>
</MSRSW>
END
    my $buffer = $header;
    my $swFeature;

    # Iterate over ASAP2 function names.
    foreach my $asap2Function (sort keys %asap2Functions)
    {
        $swFeature = $swFeatureTemplate;
        $swFeature =~ s/%0/$asap2Function/;

        # Add SW feature to XML tree.
        $buffer .= $swFeature;
    }

    $buffer .= $footer;

    # Write the file.
    conf_process::GenerateFile($genPaVaStTarget .
                               "dsm2autosar_dem_shiftview_pavast.xml",
                               $buffer);
}

################################################################################
# functions to check the input
################################################################################

#check if a required tag exists
sub ExistsRequiredTag
{
    my $data_ph       = $_[0];
    my $tag_s         = $_[1];
    my $elementName_s = $_[2]; # empty string, if name not known
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    if (exists $data_ph->{$tag_s})
    {
        return 1;
    }
    else
    {
        my $msg_s = "Required tag $tag_s missing";
        if ($elementName_s ne "")
        {
            $msg_s .= " in definition of $elementName_s";
        }
        Error('DSM_Gen_ReqTagMis', $msg_s, $file_s, $module_s);
        return 0;
    }
}

# check range between min and max(numeric, integer)
sub CheckRangeMinMax
{
    my $input_s       = $_[0]; # value to check
    my $min_s         = $_[1];
    my $max_s         = $_[2];
    my $tag_s         = $_[3]; # tag name
    my $tagType_s     = $_[4];
    my $elementName_s = $_[5]; # element name for which the attribute is given
    my $file_s        = $_[6];
    my $module_s      = $_[7];

    #check for non-digit characters
        if ($input_s eq '')
        {
            &Error('DSM_Gen_InvContent',
               "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has no value.\n"
                  ."Only numbers are allowed.",
                    $file_s,$module_s);
        }
        elsif ($input_s !~ m/^-?[\d]+\.?[\d]*$/)
        {
            &Error('DSM_Gen_InvContent',
               "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has invalid characters in its value.\n"
                  ."Only numbers (positive or negative) are allowed.",
                    $file_s,$module_s);
        }
    elsif ( ($input_s > $max_s) || ($input_s < $min_s) )
        {
            &Error('DSM_Gen_InvContent',
               "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has out-of-range value >$input_s<.\n"
                  ."Only values between $min_s and $max_s are allowed.",
                    $file_s,$module_s);
        }
        else
    {
            #input OK
        #Info('ValiScriptTest',
        #     "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has the valid value >$input_s<.\n",
        #      $file_s,$module_s);

    }
}

# check and limit range between min and max
sub LimitToRange
{
    my $input_s       = $_[0]; # value to check
    my $min_s         = $_[1];
    my $max_s         = $_[2];
    if ($input_s >= $max_s)
    {
    	return $max_s
    }
    elsif ($input_s <= $min_s)
    {
    	return $min_s
    }
    else
    {
    	return $input_s
    }
}

# check bool value
sub CheckBool
{
    my $input_s       = $_[0]; # value to check
    my $tag_s         = $_[1]; # tag name
    my $elementName_s = $_[2]; # element name for which the attribute is given
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    my %bool_h = (
                    'yes'  => 1,
                    'no' => 0
                  );

    my $ret_s = "";

    if (exists $bool_h{$input_s})
    {
        $ret_s = $bool_h{$input_s}
    }
    else
    {
        &Error('DSM_Gen_InvContent',
               "Value >$input_s< for >$tag_s< in definition of >$elementName_s< is invalid.\n"
              ."Only \"yes\" and \"no\" are allowed.",
                $file_s,$module_s);
    }
    return $ret_s;
}

# Function to check if given value is empty.
sub isEmpty
{
    my $current = $_[0];
    my @keys = @{$_[1]};

    foreach my $key (@keys)
    {
        if (!exists $current->{$key})
        {
            return 1;
        }

        $current = $current->{$key};
    }

    return $current eq '';
}

# Function to check if key exists in hash, avoiding autovivification.
sub safeExists
{
    my $current = $_[0];
    my @keys = @{$_[1]};

    foreach my $key (@keys)
    {
        if (!exists $current->{$key})
        {
            return 0;
        }

        $current = $current->{$key};
    }

    return 1;
}

# Function to check if a key in hash exists already
sub existKeyError
{
    my $data_ph       = $_[0];
    my $key_s         = $_[1];
    my $errorName_s   = $_[2];
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    if (exists $data_ph->{$key_s})
    {
        my $msg_s = "$key_s as DemExtendedDataRecord (number/symbol) is applied twice which causes ambiguity in reference.\n";
        Error($errorName_s, $msg_s, $file_s, $module_s);
        return 0;
    }
    else
    {
        return 1;
    }
}

# Function to check if the string is in the defined string enum.
sub isInStringEnum
{
    my $input_s       = $_[0];
    my $tag_s         = $_[1]; # tag name
    my $tagType_s     = $_[2]; # tag type
    my $elementName_s = $_[3]; # element name for which the attribute is given
    my $fileRef_s     = $_[4];
    my $module_s      = $_[5];
    my @enum          = @{$_[6]};

    if (grep {$_ eq $input_s} @enum)
    {
        #Info('ValiScriptTest',

        #        "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has the valid Value >$input_s<.\n",
        #        $fileRef_s,$module_s);
        return 1;
    }
    else
    {
			&Error('DSM_Gen_InvContent',
			   "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has out-of-range value >$input_s<.\n",
				$fileRef_s,$module_s);
    }
}

# Function to check if the value is in the defined numeric enum.
sub isInIntEnum
{
    my $input_s       = $_[0];
    my $tag_s         = $_[1]; # tag name
    my $tagType_s     = $_[2]; # tag type
    my $elementName_s = $_[3]; # element name for which the attribute is given
    my $fileRef_s     = $_[4];
    my $module_s      = $_[5];
    my @enum          = @{$_[6]};

    if (grep {$_ == $input_s} @enum)
    {
        #Info('ValiScriptTest',
        #       "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has the valid Value >$input_s<.\n",
        #        $fileRef_s,$module_s);
    	return 1;
    }
    else
    {
			&Error('DSM_Gen_InvContent',
			   "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has out-of-range value >$input_s<.\n",
				$fileRef_s,$module_s);
    }
}

# Function to check if the key and value is in the defined numeric enum.
sub isInIntEnumPlus
{
    my $key           = $_[0];
    my $value         = $_[1];
    my $tag_s         = $_[2];
    my $tagType_s     = $_[3]; # tag type
    my $elementName_s = $_[4];
    my $fileRef_s     = $_[5];
    my $module_s      = $_[6];
    my $enum          = @{$_[7]};

    if (!exists $enum->{$key})
    {
        &Error('DSM2AR_ConfNotCorrect',
        "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has wrong referencing key >$key<.\n",
        $fileRef_s,$module_s);
    }
    else
    {
        if ($value != $enum->{$key})
        {
            &Error('DSM_Gen_InvContent',
                    "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has wrong value >$value<.\n",
                    $fileRef_s,$module_s);
        }
        #Info('ValiScriptTest',
        #       "The parameter >$elementName_s< in the >$tagType_s< >$tag_s< has the valid pair of >$value< and >$key<.\n",
        #        $fileRef_s,$module_s);
        return 1;
    }
}

# anonymous function
{
  1;
}
