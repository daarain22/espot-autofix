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

####################################################################################################
# Script used to generate configuration files for CORE DSM module:
#
#
# Author: DS/ESP2 - Schenk
####################################################################################################
package dsmbas_process;
require Exporter;

@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);

use Getopt::Long;

use strict;
use Data::Dumper;
use File::Spec::Functions;

use File::Basename;

# Search paths for the master/slave-specific DSMBas process extension
my @EXTENSION_PATHS =
(
    "/../DSMBas2ECU_Coorr/_conf/",
    "/../DSMBas2ECU_Coorr/"
);

foreach my $extensionPath (@EXTENSION_PATHS)
{
    my $filename = dirname(__FILE__) . $extensionPath . "dsmbas2ecu_coorr.pm";

    # Is the master/slave-specific DSMBas process extension present?
    if (-e $filename)
    {
        # Yes, import the module.
        require $filename;
        import $filename;
        last;
    }
}

####################################################################################################
# Global variables
####################################################################################################

my %DSMHash = ();               # hash containing the DSM configuration
my %DEM_h   = ();               # hash containing the Dem configuration

my %DSMGenHash = ();            # hash which contains generated data by DSM
my %DSMLegacy = ();             # hash which contains the legacy dfps
my $StateCount = 1;             # Number of dfc and dsq elements + 1
my @ctBorder = ();              # Array with the border numbers between groups
my %DSMDebPar = ();             # hash which contains debounce parameters for integrated pre deb.
my %DSMDeb = ();                # hash which contains all debounced parameters and their order number.

my $OutDefines = "dsmbas_out_pl.dump";   # file which contains hash dump with definitions of all output values
my $OutDFCDefines = "dsmbas_dfc_calibration.dump";  # file which contains check specific calibration parameters

my $ListName;
my $KeyName;
my $KeyBuffer;
my $HashBuffer;
my $IndexBuffer;
my @ArrayCopy;

my $isBQ_s;                     # indicates if the project uses BQ- or XDI-process


# mechanism to help finding of "uninitialized values" or other warnings in eval(dump_text)...
# (works by excessive prints - improvents welcome!)
#
#   around $eval_target_count   each   $eval_step_size   the eval data is printed
#   (around =  10 before 10 after target eval count, which doesn't match the error output number)
#   if the stepsize is 0  nothing gets printed
#
my $eval_step_size = 0;           # MUST BE 0 FOR DELIVERY!!  to narrow down warning messages
my $eval_target_count = 31324;    # defines interesting region/count of evals
my $eval_done_count = 0;          # global counter of evals -> cor_eval


####################################################################################################
# Handling of target directories


my $gen_headers_target;
my $gen_csources_target;
my $gen_msr_target;
my $gen_docu_target;
# my $gen_pavast_target;
# my $gen_pacoin_target;
my $gen_export_target;
my $logfiles_target;
my $gen_report_target;
my $gen_dumps_target;
my $self_store_dir;
my $gen_pavastvariant_target;
my $gen_pavala_target;
my $gen_adx_target;
my $gen_del_char_target;
my $gen_arxml_target;

my $flist_gen_csources;
my $flist_gen_headers;
# my $flist_gen_asmsources;
# my $flist_gen_pavast;
# my $flist_gen_pacoin;
my $flist_gen_exports;
my $flist_gen_pavastvariant;
my $flist_gen_pavala;

####################################################################################################
# Handling of DSMAUX RESPONSE ON EVENT
my $RefEvtType;
my $FoundEvtTriggerType;
my $ClbckFunc;
my $clbckname;
my %EVTRes;
my %ClBRes;
my $GENEvtTyp;
my $GENCallBFu;

my %gen_files = (
                  "headers"  => [ "dfp_auto_pub.h",
                                  "dfc_auto_pub.h",
                                  "dsq_auto_pub.h",
                                  "dinh_auto_pub.h",
                                  "dsmaux_auto_pub.h",
                                  "dsmaux_auto_confprot.h",
                                  "dfes_fltcls_cust_auto_pub.h",
                                  "dsmconf_auto_pub.h",
                                  "dsched_auto_confpriv.h",
                                  "dsmaux_auto_confpriv.h",
                                  "dfes_auto_pub.h",
                                  "dsmdur_auto_pub.h",
                                  "diumpr_auto_confprot.h",
                                  "diumpr_auto_pub.h",
                                  "dsmconf_auto_confprot.h",
                                  "dtr_auto_pub.h",
                                  "ddrc_auto_prot.h",
                                  "dsm2autosar_dem_intevtid.h",
                                  "dsm2autosar_fim_cfg.h",
                                  "dsm2autosar_fim_auto_pub.h"
                                ],
                  "csources" => [ "ddrc_auto_conf.c",
                                  "dfes_fltcls_cust_auto_conf.c",
                                  "dsmconf_auto_conf.c",
                                  "dfp_auto_conf.c",
                                  "dfc_auto_conf.c",
                                  "dtr_auto_conf.c",
                                  "dsq_auto_conf.c",
                                  "dinh_auto_conf.c",
                                  "dsmrdy_auto_conf.c",
                                  "dsmaux_auto_conf.c"
                                ],
                  "pavastvariant"  =>  [ "ddrc_auto_pavast.xml",
                                  "ddrc_demdeb_auto_pavast.xml",
                                  "dinh_auto_pavast.xml",
                                  "dsmaux_auto_pavast.xml",
                                  "dfc_auto_pavast.xml",
                                  "dtr_auto_pavast.xml",
                                  "dsmrdy_auto_pavast.xml",
                                  "dfes_auto_pavast.xml",
                                  "dsched_eval_auto_pavast.xml",
                                  "dsched_cal_auto_pavast.xml",
                                  "dsmdur_auto_pavast.xml",
                                  "diumpr_auto_pavast.xml",
                                  "dsmconf_auto_pavast.xml"
                                ],
                  "pavala" =>   [ "dsm_auto_de_pavala.xml",
#                                  "dsm_auto_fr_pavala.xml",
#                                  "dsm_auto_it_pavala.xml",
                                  "dsm_auto_en_pavala.xml"
                                ],
                  "exports"  => [ "dsm_export.xml"
                                ],
                  "adxvariant"=>[ "ddrc_auto.adx",
                                  "dfc_auto.adx",
                                  "dinh_auto.adx",
                                  "diumpr_auto.adx",
                                  "dsched_cal_auto.adx",
                                  "dsched_eval_auto.adx",
                                  "dsmaux_auto.adx",
                                  "dtr_auto.adx",
                                  "dsmrdy_auto.adx"
                                ]
                );

#Unsupported tags
my %unsupportedTags_h = (
               'DSM_DSQ_ELEMENT_NAME'             => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DSQ_DESC'                     => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DSQ_DESC_ENG'                 => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DSQ_MESSAGE'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DSQ_ELEMENT_COUNT'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DSQ_LOC_INHIBIT'              => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_ELEMENT_NAME'             => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_DESC'                     => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_DESC_ENG'                 => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_DEB_METHOD'               => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_DEB_PARAM'                => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_ELEMENT_COUNT'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_MASTER'                   => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_LOC_INHIBIT'              => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_REQ_FID'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_SIMILAR_COND'             => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_MIL'                      => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_FLCTRIG'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_HLCTRIG'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_DCY_Z'                    => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_SHUT_OFF'                 => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_INIT_E0'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_CANC_E0'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_IUMPR_GRP'                => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFC_READY_GRP'                => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_ELEMENT_NAME'             => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_DESC'                     => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_DESC_ENG'                 => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_PROVIDING'                => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_INHIBITED_DFP'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_INHIBITED_DFC'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_INHIBITED_DSQ'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_SCHED_MODE'               => 'DSM_Gen_UnsuportedTagXDD',
               #tag is also allowed in DSM-part (but on different levels)
               #information is only printed in the export file
               #therefore it is not code relevant
               #'DSM_FID_LOCKED'                   => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_SWIFT'                    => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_ENGINE_MODE'              => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_EXCLUSIVE_FID'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_PRIO_TIME_TABLE_ENTRY'    => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_IUMPR_DENOM_PHYRLS'       => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_FID_IUMPR_GROUP'              => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_ELEMENT_NAME'             => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_DESC'                     => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_DESC_ENG'                 => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_MAX'                      => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_MIN'                      => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_SIG'                      => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_NPL'                      => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_MASTER'                   => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_LOC_INHIBIT'              => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_REQ_FID'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_SIMILAR_COND'             => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_MIL'                      => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_FLCTRIG'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_HLCTRIG'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_DCY_Z'                    => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_SHUT_OFF'                 => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_INIT_E0'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_CANC_E0'                  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_IUMPR_GRP'                => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DFP_READY_GRP'                => 'DSM_Gen_UnsuportedTagXDD',
               #is processed by DSM-Skript, so this can be accepted
               #'DSM_DFP_SUM'                      => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTR_ELEMENT_NAME'             => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTR_DESC'                     => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTR_DESC_ENG'                 => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTR_DCHECK'                   => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTR_ELEMENT_COUNT'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTR_DTRM6GS_ARRAY'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTRG_ELEMENT_NAME'            => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTRG_DESC'                    => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_DTRG_DESC_ENG'                => 'DSM_Gen_UnsuportedTagXDD',
               #no file information on this level, will be found on next lower level
               #'XDD_DSM_VIRTUAL_DFC'              => 'DSM_Gen_UnsuportedTagXDD',
               'XDD_DSM_VIRTUAL_DFC_ELEMENT_NAME' => 'DSM_Gen_UnsuportedTagXDD',
               'XDD_DSM_VIRTUAL_DFC_DESC'         => 'DSM_Gen_UnsuportedTagXDD',
               'XDD_DSM_VIRTUAL_DFC_DESC_ENG'     => 'DSM_Gen_UnsuportedTagXDD',
               'XDD_DSM_VIRTUAL_DFC_CONTRIBUTOR'  => 'DSM_Gen_UnsuportedTagXDD',
               'DSM_LOCAL_INHIBITS'               => 'DSM_Gen_OldFeature',
               'DSM_MAXNUM_CYCL_TST'              => 'DSM_Gen_OldFeature',
               'DSM_REQUESTED_FIDS'               => 'DSM_Gen_OldFeature',
               'DSM_ROOT_CAUSE_DFCS'              => 'DSM_Gen_OldFeature',
               'DSM_FID_STOPPED_BY'               => 'DSM_Gen_OldFeature',
               'DSM_CONF_DINH_MONRELS'            => 'DSM_Gen_OldFeature',
               'DSM_CONF_ABORT_COND'              => 'DSM_Gen_OldFeature',
               'DSM_RDY_CONF_LST_PID41_SIZE'      => 'DSM_Gen_OldFeature',
               'DSM_STANDARD_CONFIG_DSMDUR'       => 'DSM_Gen_OldFeature',
               'DSM_SELECTED_TEST'                => 'DSM_Gen_OldFeature',
               'DSM_VALIDATION_MODE'              => 'DSM_Gen_OldFeature',
               'DSM_PLAUSIBILITY_WARNING_LEVEL'   => 'DSM_Gen_OldFeature',
              );

#
# global variable for configuration options
#

# numeric configuration parameter
my %AllConfs = (
                  DSM_CONF_NUM_CLASSES            => { DEFAULT => 20,
                                                       MAX     => 100,
                                                       MIN     => 4,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_DFES_ENTRIES       => { DEFAULT => 10,
                                                       MAX     => 100,
                                                       MIN     => 4,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_PDTC_ENTRIES       => { DEFAULT => 4,
                                                       MAX     => 30,
                                                       MIN     => 4,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_FRFR_SIGNALS       => { DEFAULT => 11,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_FRFR_DID           => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_FRFR_BYTES         => { DEFAULT => 14,
                                                       MAX     => 255,
                                                       MIN     => 1,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_EXFRFR_SIGNALS     => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_EXFRFR_DID         => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_EXFRFR_BYTES       => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_ENV_BLOCKS         => { DEFAULT => 2,
                                                       MAX     => 4,
                                                       MIN     => 1,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_ENV_BLK_SIGNALS    => { DEFAULT => 2,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_ENV_BLK_DID        => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_ENV_BLK_CMN_SIGNALS => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_ENV_BLK_CMN_DID    => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_ENV_BLK_BYTES      => { DEFAULT => 2,
                                                       MAX     => 255,
                                                       MIN     => 1,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_ENV_BLK_CLASSES    => { DEFAULT => 50,
                                                       MAX     => 1000,
                                                       MIN     => 2,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SUP_SUSPECT_FRFR       => { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "N" #not used
                                                     },
                  DSM_CONF_SIZE_DSCHED_FKTTST     => { DEFAULT => 5,
                                                       MAX     => 255,
                                                       MIN     => 1,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SIZE_DSCHED_WTT        => { DEFAULT => 50,
                                                       MAX     => 255,
                                                       MIN     => 2,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SIZE_DSCHED_EXCL_FID   => { DEFAULT => 60,
                                                       MAX     => 60,
                                                       MIN     => 5,
                                                       WARN    => "N"
                                                     },
                  DSM_CONF_POS_DSCHED_EXCL_FID_CUT => { DEFAULT => 8,
                                                       MAX     => 60,
                                                       MIN     => 3,
                                                       WARN    => "N"
                                                     },
                  DSM_CONF_SUP_DSCHED_OPMODE      => { DEFAULT => 1,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "N" #not used since DSCHED restrukt
                                                     },
                  DSM_CONF_SUP_DSCHED_VALPRIO     => { DEFAULT => 1,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "N" #not used since DSCHED restrukt
                                                     },
                  DSM_CONF_SUP_DSCHED_OLDTST      => { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "N" #not used since DSCHED restrukt
                                                     },
                  DSM_CONF_NUM_DSMDUR_DFESCNT     => { DEFAULT => 0,
                                                       MAX     => 3,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_DSMDUR_GLBCNT      => { DEFAULT => 0,
                                                       MAX     => 10,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_DIUMPR_RATIOS      => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_DIUMPR_SIG         => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_DIUMPR_MSGGRP      => { DEFAULT => 0,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SUP_SMALL_DEBOUNCE     => { DEFAULT => 1,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SETZYF_DISBLMSK        => { DEFAULT => 0,
                                                       MAX     => 0,
                                                       MIN     => 0,
                                                       WARN    => "N" #not used since DSM 12
                                                     },
                  DSM_CONF_SETCLB_DISBLMSK        => { DEFAULT => 0,
                                                       MAX     => 0,
                                                       MIN     => 0,
                                                       WARN    => "N" #not used since DSM 12
                                                     },
                  DSM_CONF_MON_ARRAY_SIZE         => { DEFAULT => 2,
                                                       MAX     => 6,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SUP_AGING_COUNTER      => { DEFAULT => 0,
                                                       MAX     => 2,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SIZE_FIDOBSV_RLS       => { DEFAULT => 10,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SIZE_FIDOBSV_INH       => { DEFAULT => 5,
                                                       MAX     => 255,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_NUM_DTC_TABLE          => { DEFAULT => 2,
                                                       MAX     => 12,
                                                       MIN     => 1,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_EVT_ARRAY_SIZE         => { DEFAULT => 0,
                                                       MAX     => 10,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_EVT_ARRAY_USE_ENVRAM   => { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_DTR_FACT_KLINE         => { DEFAULT => 13,
                                                       MAX     => 13,
                                                       MIN     => 5,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_DISRGRD_INITIAL_INHIBITS=> { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SUP_TNPSCPU            => { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_SUP_TNPSDTCC           => { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_MODIFY_FID_MODULE      => { DEFAULT => "",
                                                       MAX     => "text",
                                                       MIN     => "text",
                                                       WARN    => "N"
                  # no warning because no neutral text value exists and "" would cause warning
                                                     },
                  DSM_CONF_DEB_MUL_DRIVING_CYCLES => { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_CONF_DINH_MONRELS           => { DEFAULT => 3,
                                                       MAX     => 3,
                                                       MIN     => 0,
                                                       WARN    => "N" # no warning since not used in MDG1
                                                     },
                  DSM_CONF_SUP_DSQ_VIA_RTE        => { DEFAULT => 0,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "N"
                  # no warning because default value is platform behaviour
                                                     },
                  DSM_CONF_FRZFR_SIGNAL_ASSGN     => { DEFAULT => 0,
                                                       MAX     => 2,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  # DSM_CONF_PID_LIST is a text tag which is not added in this list
                  # This tag will be configured by the projects with a list of PID
                  # numbers. Since the txtOptConfs looks for a defined set of list
                  # DSM_CONF_PID_LIST is not added here!. DSM_CONF_PID_LIST is
                  # processed seperately in the Automatic signal configuration
                  # (DSM_CONF_FRZFR_SIGNAL_ASSGN) section

                  DSM_CONF_INH_NO_SPLIT           => { DEFAULT => 1,
                                                       MAX     => 1,
                                                       MIN     => 0,
                                                       WARN    => "Y"
                                                     },
                  DSM_PLAUSIBILITY_ACTIVATE_DEADLOCK => { DEFAULT => 1,
                                                          MAX     => 1,
                                                          MIN     => 0,
                                                          WARN    => "N"
                                                         }
                                                     # if "," additional line in report
                );
    # textual configuration options (boolean; set option in comma separated text listed)
    # tags as keys
    #       supported values as sub hash keys
    #           chosen option if value != 0 (default is 0!)
    # supported values are compared as upper case only
    my %txtOptConfs = (
                        DSM_CONF_READONLY_LABELS      => { DINH         => 0,
                                                           EXCLU        => 0,
                                                           FLT_CLS      => 0,
                                                           ENV_SET      => 0,
                                                           ASSGNFRZ     => 0,
                                                           DDRC         => 0,
                                                           DIUMPR       => 0,
                                                           DIUMPR_CTGEN => 0,
                                                           WTT          => 0,
                                                           DFCGRP       => 0,
                                                           DSCHED_FCTTST => 0,
                                                           DSMRDYGRP    => 0,
                                                           DSMRDY       => 0,
                                                           DSMAUX       => 0,
                                                           DSMDUR       => 0, #not supported anymore, but still has to be accepted as input
                                                           DFES_SIMCOND => 0,
                                                           DFC_CTLMSK   => 0,
                                                           DFES_NUMPDTC => 0
                                                         },
                        DSM_CONF_BITMASK_LABELS       => { DFC_FLT      => 0,
                                                           DFC_DA       => 0,
                                                           DFC_TST      => 0,
                                                           DFC_LDF      => 0,
                                                           DFC_TSC      => 0,
                                                           # DFC_st.MAXFLT replaces DFC_st.MEM and DFC_st.MAXFLT is visualized by DFC_FLT # DFC_FES      => 0,
                                                           DFC_FSC      => 0,
                                                           FID_PRMS     => 0
                                                         },
                        DSM_CONF_ABORT_COND           => { MISS_INH    => 0,# deprecated see %unsupportedTags_h
                                                           MISS_EXCLU  => 0
                                                         },
                        DSM_CONF_ADD_FILES           =>  { ADD_INFO     => 0,
                                                           VIRTUAL_DFP  => 0,
                                                           INCA_SIGNALS => 0
                                                         },
                        DSM_CONF_SUP_MP              =>  { DINH_XWHY     => 0,
                                                           DINH_STCLCT   => 0,
                                                           DFC_STCLCTFLT => 0,
                                                           DFC_STCLCTTST => 0,
                                                           DFC_STCLCTLDF => 0,
                                                           DSQ_STCLCT    => 0,
                                                           DSMRDY_XWHY   => 0,
                                                           DSMRDY_CT     => 0,
                                                           DFES_STATE    => 0,
                                                           DFES_CTOBDDEF => 0,
                                                           DFC_CTTSTD    => 0,
                                                           DFES_VIS_OBSV            => 0,
                                                           DFC_STUNCFMDTHISKEYONCYC => 0
                                                         },
                        DSM_CONF_GLOBAL_LABEL        =>  { DFES_DBLV     => 0,
                                                           DFC_CTLMSK    => 0,
                                                           DFC_DISBLMSK  => 0,
                                                           DFES_FAULTTYP => 0,
                                                           DFES_ENVREF   => 0,
                                                           DFES_FLTCLS   => 0,
                                                           DFC_DTCGROUP  => 0,
                                                           DFC_DTCFUNCUNIT  => 0,
                                                           DFC_DTCSEVERITY  => 0,
                                                         },
                       );

    # textual configuration options (boolean; set option in comma separated text listed - similar to
    # %txtOptConfs but the configuration tags can be repeated multiple times)
    # tags as keys
    # supported values as sub hash keys
    # chosen option if value != 0 (default is 0!)
    # supported values are compared as upper case only
    my %txtOptArrConfs = (
                              DSM_CONF_SHIFTVIEW     =>  { DDRC          => 0,
                                                           DFC_CTLMSK    => 0,
                                                           DFC_DISBLMSK  => 0,
                                                           DDRC_MEAS     => 0,
                                                           DINH          => 0,
                                                           DIUMPR_CTL    => 0,
                                                           DIUMPR_GRPDFC => 0,
                                                           DIUMPR_IDX    => 0,
                                                           DIUMPR_MEAS   => 0,
                                                           DFES_DTCO     => 0,
                                                           DFES_DTCM     => 0,
                                                           DFES_DTCX     => 0,
                                                           DTR_MEAS      => 0,
                                                           DFES_FLTCLS   => 0,
                                                           DFES_GRPRPR   => 0,
                                                           DSM_STMEAS    => 0,
                                                           DTR_DFC       => 0,
                                                         },
                        );

    # This hash gives a mapping between the labels and the corresponding configuration tags
    # that need to be set for enabling shifting of the labels
    my %ShiftviewConf = (
                            DDRC_ArCounterIsJmpUp   => {
                                                            CONFTAG     => 'DDRC',                  # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_DebArCounter',     # The prefix (structure name) of the label
                                                            SUFFIX      => '/isJmpUpActv_C',        # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',                # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRCArCounterDfcList',  # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC_DemDeb',           # The common name of the function which originally owns the labels
                                                       },
                            DDRC_ArCounterIsJmpDwn  => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/isJmpDwnActv_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArCounterLimPassd  => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/limPassd_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArCounterLimFaild  => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/limFaild_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArCounterStepUp    => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/stepUp_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArCounterStepDwn   => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/stepDwn_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArCounterJmpUpVal  => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/jmpUpVal_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArCounterIsJmpDwnVal   => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/jmpDwnVal_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArCounterLimFdc    => {
                                                            CONFTAG     => 'DDRC',
                                                            PREFIX      => 'DDRC_DebArCounter',
                                                            SUFFIX      => '/limFdc_C',
                                                            TYPE        => 'CALPRM',
                                                            CATEGORY    => 'DDRCArCounterDfcList',
                                                            SRCFUNC     => 'DDRC_DemDeb',
                                                       },
                            DDRC_ArTimeFaild        => {
                                                            CONFTAG     => 'DDRC',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_DebArTime',    # The prefix (structure name) of the label
                                                            SUFFIX      => '/tiLimFaild_C',     # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRCArTimeDfcList', # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC_DemDeb',       # The common name of the function which originally owns the labels
                                                       },
                            DDRC_ArTimePassd        => {
                                                            CONFTAG     => 'DDRC',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_DebArTime',    # The prefix (structure name) of the label
                                                            SUFFIX      => '/tiLimPassd_C',     # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRCArTimeDfcList', # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC_DemDeb',       # The common name of the function which originally owns the labels
                                                       },
                            DDRC_DurDebDef          => {
                                                            CONFTAG     => 'DDRC',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_DurDeb',       # The prefix (structure name) of the label
                                                            SUFFIX      => 'DebDef_C',          # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRCList',          # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC',              # The common name of the function which originally owns the labels
                                                       },
                            DDRC_DurDebOk           => {
                                                            CONFTAG     => 'DDRC',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_DurDeb',       # The prefix (structure name) of the label
                                                            SUFFIX      => 'DebOk_C',           # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRCList',          # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC',              # The common name of the function which originally owns the labels
                                                       },
                            DDRC_RatDeb             => {
                                                            CONFTAG     => 'DDRC',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_RatDeb',       # The prefix (structure name) of the label
                                                            SUFFIX      => 'UDRat_C',           # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRCUDList',        # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC',              # The common name of the function which originally owns the labels
                                                       },
                            DFC_CtlMsk              => {
                                                            CONFTAG     => 'DFC_CTLMSK',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFC_CtlMsk',        # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFC',               # The common name of the function which originally owns the labels
                                                       },
                            DFC_DisblMsk            => {
                                                            CONFTAG     => 'DFC_DISBLMSK',      # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFC_DisblMsk',      # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFC',               # The common name of the function which originally owns the labels
                                                       },
                            DFC_CtlMsk2             => {
                                                            CONFTAG     => 'DFC_CTLMSK',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFC_CtlMsk2',       # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFC',               # The common name of the function which originally owns the labels
                                                       },
                            DFC_DisblMsk2           => {
                                                            CONFTAG     => 'DFC_DISBLMSK',      # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFC_DisblMsk2',     # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFC',               # The common name of the function which originally owns the labels
                                                       },
                            DFC_StaticDisblMsk      => {
                                                            CONFTAG     => 'DFC_DISBLMSK',      # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFC_StaticDisblMsk',# The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFC',               # The common name of the function which originally owns the labels
                                                       },
                            DDRC_St                 => {
                                                            CONFTAG     => 'DDRC_MEAS',         # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_St',           # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRCDFCList',       # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC',              # The common name of the function which originally owns the labels
                                                       },
                            DDRC_ctArDeb            => {
                                                            CONFTAG     => 'DDRC_MEAS',         # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_ctArDebLvl',   # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRC_ArDebDfcList', # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC_DemDeb',              # The common name of the function which originally owns the labels
                                                       },
                            DDRC_stLstArDeb         => {
                                                            CONFTAG     => 'DDRC_MEAS',         # The configuration tag value to enable shifting
                                                            PREFIX      => 'DDRC_stLstRprtEve', # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DDRC_ArDebDfcList', # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DDRC_DemDeb',              # The common name of the function which originally owns the labels
                                                       },
                            DFC_st                  => {
                                                            CONFTAG     => 'DSM_STMEAS',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFC_st',            # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFC',               # The common name of the function which originally owns the labels
                                                       },
                            DSQ_st                  => {
                                                            CONFTAG     => 'DSM_STMEAS',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DSQ_st',            # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DSQList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DSQ',               # The common name of the function which originally owns the labels
                                                       },
                            DINH_stFId              => {
                                                            CONFTAG     => 'DSM_STMEAS',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DINH_stFId',        # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'FIDList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DINH',              # The common name of the function which originally owns the labels
                                                       },
                            DINH_nrActvInhReas     => {
                                                            CONFTAG     => 'DSM_STMEAS',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DINH_nrActvInhReas',# The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'FIDList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DINH',              # The common name of the function which originally owns the labels
                                                       },
                            DFES_Cls                => {
                                                            CONFTAG     => 'DFES_FLTCLS',       # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFES_Cls',          # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFES',              # The common name of the function which originally owns the labels
                                                       },
                            DFES_GrpRpr             => {
                                                            CONFTAG     => 'DFES_GRPRPR',       # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFES_GrpRpr',       # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFES',              # The common name of the function which originally owns the labels
                                                       },
                            DFES_DTCO               => {
                                                            CONFTAG     => 'DFES_DTCO',         # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFES_DTCO',         # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFES',              # The common name of the function which originally owns the labels
                                                       },
                            DFES_DTCM               => {
                                                            CONFTAG     => 'DFES_DTCM',         # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFES_DTCM',         # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFES',              # The common name of the function which originally owns the labels
                                                       },
                            DFES_DTCX               => {
                                                            CONFTAG     => 'DFES_DTCX',         # The configuration tag value to enable shifting
                                                            PREFIX      => 'DFES_DTCX',         # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DFCList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DFES',              # The common name of the function which originally owns the labels
                                                       },
                            DINH_FId                => {
                                                            CONFTAG     => 'DINH',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DINH_FId',          # The prefix (structure name) of the label
                                                            SUFFIX      => '_CA',               # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'INHSRCList',        # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DINH',              # The common name of the function which originally owns the labels
                                                       },
                            DINH_Lim                => {
                                                            CONFTAG     => 'DINH',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DINH_Lim',          # The prefix (structure name) of the label
                                                            SUFFIX      => '_CA',               # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'INHSRCList',        # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DINH',              # The common name of the function which originally owns the labels
                                                       },
                            DINH_FIdEnf             => {
                                                            CONFTAG     => 'DINH',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DINH_FId',          # The prefix (structure name) of the label
                                                            SUFFIX      => '_Enf_CA',           # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'INHSRCEnfList',     # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DINH',              # The common name of the function which originally owns the labels
                                                       },
                            DINH_LimEnf             => {
                                                            CONFTAG     => 'DINH',              # The configuration tag value to enable shifting
                                                            PREFIX      => 'DINH_Lim',          # The prefix (structure name) of the label
                                                            SUFFIX      => '_Enf_CA',           # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'INHSRCEnfList',     # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DINH',              # The common name of the function which originally owns the labels
                                                       },
                            DINH_FIdView            => {
                                                            CONFTAG     => 'DINH',              # The configuration tag value to enable shifting
                                                            LIST        => {},                  # List of elements which has to be shifted, will be filled later
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'FIDList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DINH_FIdView',      # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_Grp              => {
                                                            CONFTAG     => 'DIUMPR_GRPDFC',     # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_Grp',        # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_DFC              => {
                                                            CONFTAG     => 'DIUMPR_GRPDFC',     # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_DFC',        # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_Ctl              => {
                                                            CONFTAG     => 'DIUMPR_CTL',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_Ctl',        # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_idx              => {
                                                            CONFTAG     => 'DIUMPR_IDX',        # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_idx',        # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_Num              => {
                                                            CONFTAG     => 'DIUMPR_MEAS',       # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_Num',        # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_Den              => {
                                                            CONFTAG     => 'DIUMPR_MEAS',       # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_Den',        # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_St               => {
                                                            CONFTAG     => 'DIUMPR_MEAS',       # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_St',         # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                       },
                            DIUMPR_state500MD      => {
                                                            CONFTAG     => 'DIUMPR_MEAS',       # The configuration tag value to enable shifting
                                                            PREFIX      => 'DIUMPR_state500MD', # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'IUMPRFIdList',      # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DIUMPR',            # The common name of the function which originally owns the labels
                                                        },
                            DTR_valTst              => {
                                                            CONFTAG     => 'DTR_MEAS',          # The configuration tag value to enable shifting
                                                            PREFIX      => 'DTR_valTst',        # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DTRList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DTR',               # The common name of the function which originally owns the labels
                                                       },
                            DTR_valUpLim            => {
                                                            CONFTAG     => 'DTR_MEAS',          # The configuration tag value to enable shifting
                                                            PREFIX      => 'DTR_valUpLim',      # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DTRList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DTR',               # The common name of the function which originally owns the labels
                                                       },
                            DTR_valLoLim            => {
                                                            CONFTAG     => 'DTR_MEAS',          # The configuration tag value to enable shifting
                                                            PREFIX      => 'DTR_valLoLim',      # The prefix (structure name) of the label
                                                            SUFFIX      => '',                  # The suffix (_C, _mp etc)
                                                            TYPE        => 'VARIABLE',          # Type (Calibration or measurement)
                                                            CATEGORY    => 'DTRList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DTR',               # The common name of the function which originally owns the labels
                                                       },
                            DTR_DFC                 => {
                                                            CONFTAG     => 'DTR_DFC',           # The configuration tag value to enable shifting
                                                            PREFIX      => 'DTR_DFC',           # The prefix (structure name) of the label
                                                            SUFFIX      => '_C',                # The suffix (_C, _mp etc)
                                                            TYPE        => 'CALPRM',            # Type (Calibration or measurement)
                                                            CATEGORY    => 'DTRList',           # Category (Label available for each DFC ,DSQ, FID etc)
                                                            SRCFUNC     => 'DTR',               # The common name of the function which originally owns the labels
                                                       },
                        );


    # numeric parameter for standard configuration
    my %StandardConfNum = (
# not used anymore
#                  DSM_STANDARD_CONFIG_DSMDUR     => { DEFAULT => 0,
#                                                      MAX     => 1,
#                                                      MIN     => 0
#                                                    },
                  DSM_STANDARD_CONFIG_DSMRDY     => { DEFAULT => 1, # precalibrate also for DS
                                                      MAX     => 1,
                                                      MIN     => 0
                                                    },
                  DSM_STANDARD_CONFIG_DTR        => { DEFAULT => 0,
                                                      MAX     => 1,
                                                      MIN     => 0
                                                    },
                );


    # textual parameter for standard configuration
    my %StandardConfTxt = (
                  DSM_STANDARD_CONFIG_DFESCLS    => { DEFAULT => 'NONE',
                                                      OBDII   => 'OBDII',
                                                      EOBD    => 'EOBD',
                                                      NONE    => 'NONE',
                                                      0       => 'NONE',
                                                      1       => 'OBDII',
                                                    },
                );


    # abort conditions
    # If configured value is out of range, the default value is used.
    # 0: Do not abort
    # 1: Abort on entries of that class
    my %AbortConditions = (
                  DSM_ABORT_COND_DINH_LIMIT    => { DEFAULT  => 0, #Default for GS will be 1 (handled later)
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_Inh_InvLim', 'DSM_MODIFY_FID_InvLim']
                                                  },
                  DSM_ABORT_COND_INFINITE_HEALDEB => { DEFAULT  => 0, #Default for GS will be 1 (handled later)
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_DFC_InfHealDebWOReset']
                                                  },
                  DSM_ABORT_COND_DIFF_RESET_INIT_CANC => { DEFAULT  => 1, #1 for new layout, 0 for old layout of DFC_CtlMsk
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_DFC_ResetInconst']
                                                  },
                  DSM_ABORT_COND_ON_TESTER_DEMAND => { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ["DSM_FId_InvOnTstDemand"]
                                                  },
                  # XDD content in DSM-Conf format
                  DSM_ABORT_COND_DSM_XDD       => { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_Gen_UnsuportedTagXDD']
                                                  },
                  DSM_ABORT_COND_FID_EXCLUSION => { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_FId_ExclSelf']
                                                  },
                 DSM_ABORT_COND_FID_PROVIDING  => { DEFAULT  => 0,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_FId_UnresProv']
                                                  },
                 DSM_ABORT_COND_FID_DECENTRAL_VAL => { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_FId_DecentralValInconsistProv', 'DSM_FId_DecentralValInconsistInh']
                                                  },
                  DSM_ABORT_COND_DSM_SDFP_DFP =>  { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_Repl_SumFaultUnresSingleFault']
                                                  },
                  #compare sum fault path and VirtualDFC
                  #this cannot be changed in input (no correspondig DTD Tag)
                  DSM_ABORT_COND_DSM_SDFP_VDFC => { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_Repl_SumFaultVirtualDFC']
                                                  },
                  DSM_ABORT_COND_DSMTOOL       => { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_Tool_Error']
                                                  },
                 # for VW DSMApl no default values used, explicit configuration required
                 DSM_ABORT_COND_DEFAULT_VALUES => { DEFAULT  => 0,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_Conf_NoValue','DSM_Conf_NoValueDef','DSM_Conf_InvValueDef']
                                                  },
                  # Abort on invalid inhibits in virtual DFC
                  # This cannot be changed in input (no correspondig DTD Tag)
                  DSM_ABORT_COND_DSM_INVCONTR_VDFC => { DEFAULT  => 1,
                                                    MAX      => 1,
                                                    MIN      => 0,
                                                    LOG_TYPE => ['DSM_Repl_InvContrVirtualDFC']
                                                  },
                );


    # textual parameter for standard configuration
    my %LegacyRemove = (
                  DSM_LEGACY_REMOVE_DFPFFR  => {    DEFAULT =>  0,
                                                    MAX      => 1,
                                                    MIN      => 0
                                               },
                );


    # required system conditions must be pushed to core configuration
    my @requiredSyConds_a = (
                            'DFC_CTLDISBLLAYOUT_SY',
                            'DFC_CTLMSKBYTES_SY',
                            'DFC_DISBLMSKBYTES_SY',
                            'IUMPR_SY',
                            'IUMPR_VERS_SY',
                            'DINH_DEF25DEB0DI_SC',
                            'DFES_PDTC_SY',
                            'CMBTYP_SY',
                            'CMBTYP_DS',
                            'CMBTYP_GS',
                            'DSCHED_COEOM_SY',
                            'DSMRDY_ENGSPEC_SY',
                            'DSMRDY_SUPPID41_SY',
                            'DSMRDY_VERS_SC',
                            'DSCHED_PRIODFCSTTST_SY',
                            'DSCHED_PRIODFCSTLDF_SY',
                            'DSCHED_PRIORMPCALC_SY',
                            'DSCHED_PRIOACTVJMP_SY',
                            'DSCHED_PRIOPHYSURGENCY_SY',
                            'DSCHED_RATECALC_SY',
                            'DSCHED_FTI_SY',
                            'DSCHED_WTT_SY',
                            'DIUMPR_EVAPDEN_SY',
                            'DIUMPR_COLDSTARTDEN_SC',
                            'DSCHED_COEOMEXT_SC',
                            'GDI_SY',
                            'DFES_COMMILDEB_SY',
                            'DSM2SG_EXCH_SC',
                            'DSMBAS_VAR_SY',
                            'XDI_SC',
                            'DINH_FID_VIEW_SC',
                            'DSMBAS_CENSUPPDTR_SC',
                            'DFC_CALPRMSTATDISBLMSK_SC',
                            'DSM2AUTOSAR_SC',
                            'DFES_ACTVENHMTSIMCONDPID9F_SC',
							'DFES_ACTVSIMRCDNPID03_SC'
                        );

    # support different IUMPR group sets   IUMPR-update
    # -> VENUS, verbal conversion for export file
    my $IUMPR_Sel = "XXX";      # currently selected set of IUMPR groups
    my %IUMPR_VGrp = (
                        "IUMPR05" => {
                                       "Catalyst_Bank1"       => 0,
                                       "Catalyst_Bank2"       => 1,
                                       "OxygenSensor_Bank1"   => 2,
                                       "OxygenSensor_Bank2"   => 3,
                                       "EGR_VVT"              => 4,
                                       "SecAirSys"            => 5,
                                       "EvpSys"               => 6,
                                       "Private"              => 7,
                                       "Unused"               => 8
                                     },
                        "IUMPR07_GS" => {
                                       "Catalyst_Bank1"       => 0,
                                       "Catalyst_Bank2"       => 1,
                                       "OxygenSensor_Bank1"   => 2,
                                       "OxygenSensor_Bank2"   => 3,
                                       "EGR_VVT"              => 4,
                                       "SecAirSys"            => 5,
                                       "EvpSys"               => 6,
                                       "SecOxySens_Bank1"     => 7,
                                       "SecOxySens_Bank2"     => 8,
                                       "Private"              => 9,
                                       "Unused"               => 10
                                     },
                        "IUMPR07_DS" => {
                                       "NMHCCatalyst"         => 0,
                                       "NOxCatalyst"          => 1,
                                       "NOxAdsorber"          => 2,
                                       "PMFilter"             => 3,
                                       "EGSensor"             => 4,
                                       "EGR_VVT"              => 5,
                                       "BoostPressure"        => 6,
                                       "Private"              => 7,
                                       "Unused"               => 8
                                     },
                        "IUMPR09_DS" => {
                                       "NMHCCatalyst"         => 0,
                                       "NOxCatalyst"          => 1,
                                       "NOxAdsorber"          => 2,
                                       "PMFilter"             => 3,
                                       "EGSensor"             => 4,
                                       "EGR_VVT"              => 5,
                                       "BoostPressure"        => 6,
                                       "FuelSys"              => 7,
                                       "Private"              => 8,
                                       "Unused"               => 9
                                     }
                     );

    # mapping of group names to published #define constant
    # to ensure access at template evaluation this hash gets referenced under ...{Out}->{TabDef}
    my $IUMPR_Defines = {
                            "Catalyst_Bank1"       => "DIUMPR_GRP_CATBNK1_POS",
                            "Catalyst_Bank2"       => "DIUMPR_GRP_CATBNK2_POS",
                            "OxygenSensor_Bank1"   => "DIUMPR_GRP_O2SENSBNK1_POS",
                            "OxygenSensor_Bank2"   => "DIUMPR_GRP_O2SENSBNK2_POS",
                            "EGR_VVT"              => "DIUMPR_GRP_EGRVVT_POS",
                            "SecAirSys"            => "DIUMPR_GRP_SECAIRSYS_POS",
                            "EvpSys"               => "DIUMPR_GRP_EVPSYS_POS",
                            "SecOxySens_Bank1"     => "DIUMPR_GRP_SECOXYSENSBNK1_POS",
                            "SecOxySens_Bank2"     => "DIUMPR_GRP_SECOXYSENSBNK2_POS",
                            "NMHCCatalyst"         => "DIUMPR_GRP_NMHCCATALYST_POS",
                            "NOxCatalyst"          => "DIUMPR_GRP_NOXCATALYST_POS",
                            "NOxAdsorber"          => "DIUMPR_GRP_NOXADSORBER_POS",
                            "PMFilter"             => "DIUMPR_GRP_PMFILTER_POS",
                            "EGSensor"             => "DIUMPR_GRP_EGSENSOR_POS",
                            "BoostPressure"        => "DIUMPR_GRP_BOOSTPRESSURE_POS",
                            "FuelSys"              => "DIUMPR_GRP_FUELSYS_POS",
                            "Private"              => "DIUMPR_GRP_PRIV_POS",
                            "Unused"               => ""
                        };

    #DFC-Types of DFPs in inhibit limits
    my %LegacyTypesInhLim = (
                        'DSM_MAX' => 'Emx',
                        'DSM_MIN' => 'Emn',
                        'DSM_SIG' => 'Esg',
                        'DSM_NPL' => 'Enp'
                     );

    # supported inhibit limits for DFPs in XDI/XDD format
    my %InhLimDFP_XDI_XDD = (
                                'E_All_Existing_Types' => '',
                                'Emx'                  => '',
                                'Emn'                  => '',
                                'Emx|Emn'              => '',
                                'Esg'                  => '',
                                'Emx|Esg'              => '',
                                'Emn|Esg'              => '',
                                'Emx|Emn|Esg'          => '',
                                'Enp'                  => '',
                                'Emx|Enp'              => '',
                                'Emn|Enp'              => '',
                                'Emx|Emn|Enp'          => '',
                                'Esg|Enp'              => '',
                                'Emx|Esg|Enp'          => '',
                                'Emn|Esg|Enp'          => '',
                                'Emx|Emn|Esg|Enp'      => '',
                                'Z&(Emx)'              => '',
                                'Z&(Emn)'              => '',
                                'Z&(Emx|Emn)'          => '',
                                'Z&(Esg)'              => '',
                                'Z&(Emx|Esg)'          => '',
                                'Z&(Emn|Esg)'          => '',
                                'Z&(Emx|Emn|Esg)'      => '',
                                'Z&(Enp)'              => '',
                                'Z&(Emx|Enp)'          => '',
                                'Z&(Emn|Enp)'          => '',
                                'Z&(Emx|Emn|Enp)'      => '',
                                'Z&(Esg|Enp)'          => '',
                                'Z&(Emx|Esg|Enp)'      => '',
                                'Z&(Emn|Esg|Enp)'      => '',
                                'Z&(Emx|Emn|Esg|Enp)'  => '',
                                '!Z'                   => '',
                            );

    #Define default values for Inhibits
    my %DefInhVal = (
                          DFC_InhDefLim       => 8,
                          DFC_InhDebLim       => 15,
                          DSQ_InhLim          => 8,
                         );

    # List all unsupported limits (inhibit attributes)
    #   i.e limits which are not supported in this DSM delivery!
    # the best replacement is listed (warning will be generated)

    my %InhUnSupported = (
                           Df0_Db4                  => "Df0_Db0",
                           Df0_Db8                  => "Df8_Db15",
                           Df0_Db12                 => "Df8_Db15",
                           Df0_Db15                 => "Df8_Db15",
                           Df4_Db4                  => "Df4_Db0",
                           Df4_Db8                  => "Df8_Db15",
                           Df4_Db12                 => "Df8_Db15",
                           Df4_Db15                 => "Df8_Db15",
                           Df8_Db4                  => "Df8_Db0",
                           Df8_Db8                  => "Df8_Db15",
                           Df8_Db12                 => "Df8_Db15",
                           Df12_Db0                 => "Df8_Db0",
                           Df12_Db4                 => "Df8_Db0",
                           Df12_Db8                 => "Df8_Db15",
                           Df12_Db12                => "Df8_Db15",
                           Df12_Db15                => "Df8_Db15",
                           Df15_Db4                 => "Df15_Db0",
                           Df15_Db8                 => "Df15_Db15",
                           Df15_Db12                => "Df15_Db15"         #,
                         );

    # define all allowed inhibit limit combinations as keys of a hash, each key
    # containing the (script-internal) verbal conversion for this as contents.

    # first for all dfcs
    my %InhConditionDFC = (
                           " "                       => "InhLimit_Def_8_Deb_15",  #default value
                           ZYF                       => "InhibitIfTested",
                           NZYF                      => "InhibitIfNotTested",
                           Df0_Db0                   => "InhLimit_Def_0_Deb_0",
                           Df4_Db0                   => "InhLimit_Def_4_Deb_0", # inhibit limit Df4_Db0 is disabled when DINH_DEF25DEB0DI_SC is enabled. This is done later.
                           Df8_Db0                   => "InhLimit_Def_8_Deb_0",
                           Df8_Db15                  => "InhLimit_Def_8_Deb_15",
                           Df15_Db0                  => "InhLimit_Def_15_Deb_0",
                           Df15_Db15                 => "InhLimit_Def_15_Deb_15",
                           "(Tested)"                => "InhibitIfTested",
                           "(TESTED)"                => "InhibitIfTested",
                           "(NotTested)"             => "InhibitIfNotTested",
                           "(NOT_TESTED)"            => "InhibitIfNotTested",
                           "(No_Inhibit)"            => "InhLimit_none",
                           "(Def50_Deb100_Tst)"      => "InhLimit_Def_8_Deb_15_Tst",
                           "(Def100_Deb100_Tst)"     => "InhLimit_Def_15_Deb_15_Tst",
                           "(Def50_Deb100_Tst_Trip)" => "InhLimit_Def_8_Deb_15_Tst_Trip",
                           "(Def100_Deb100_Tst_Trip)"=> "InhLimit_Def_15_Deb_15_Tst_Trip",
                           "(Def50_Deb100_or_NTst)"  => "InhLimit_Def_8_Deb_15_or_NTst",
                           "(Def100_Deb100_or_NTst)" => "InhLimit_Def_15_Deb_15_or_NTst",
                           "(Def0_Deb0)"             => "InhLimit_Def_0_Deb_0",
                           "(Def25_Deb0)"            => "InhLimit_Def_4_Deb_0",
                           "(Def50_Deb0)"            => "InhLimit_Def_8_Deb_0",
                           "(Def100_Deb0)"           => "InhLimit_Def_15_Deb_0",
                           "(Def50_Deb100)"          => "InhLimit_Def_8_Deb_15",
                           "(Def100_Deb100)"         => "InhLimit_Def_15_Deb_15",
                           "(Def50_Deb100_MILOn)"    => "InhLimit_Def_8_Deb_15_MILOn",
                           "(Def50_Deb100_Trip)"     => "InhLimit_Def_8_Deb_15_Trip",
                           "(Def100_Deb100_Trip)"    => "InhLimit_Def_15_Deb_15_Trip",
                          );

    #hash to check for inhibit limit tested
    my %InhConditionTested = (
                            "(Tested)" => "",
                            "(TESTED)" => "",
                            ZYF        => ""
                             );

    #inhibit limits with Tested (internal format)
    my %inhTestedInternal =    (
                                 InhibitIfTested                 => "",
                                 InhLimit_Def_8_Deb_15_Tst       => "",
                                 InhLimit_Def_15_Deb_15_Tst      => "",
                                 InhLimit_Def_8_Deb_15_Tst_Trip  => "",
                                 InhLimit_Def_15_Deb_15_Tst_Trip => "",
                               );

    #inhibit limits with NotTested (internal format)
    my %inhNotTestedInternal = (
                                 InhibitIfNotTested              => "",
                                 InhLimit_Def_8_Deb_15_or_NTst   => "",
                                 InhLimit_Def_15_Deb_15_or_NTst  => "",
                                );

    # and the same for dsqs (which need only a small subset)
    my %InhConditionDSQ = (
                           DQ0                  => "InhLimit_Quality_0",
                           DQ1                  => "InhLimit_Quality_1",
                           DQ2                  => "InhLimit_Quality_2",
                           DQ3                  => "InhLimit_Quality_3",
                           DQ4                  => "InhLimit_Quality_4",
                           DQ5                  => "InhLimit_Quality_5",
                           DQ6                  => "InhLimit_Quality_6",
                           DQ7                  => "InhLimit_Quality_7",
                           DQ8                  => "InhLimit_Quality_8",
                           DQ9                  => "InhLimit_Quality_9",
                           DQ10                 => "InhLimit_Quality_10",
                           DQ11                 => "InhLimit_Quality_11",
                           DQ12                 => "InhLimit_Quality_12",
                           DQ13                 => "InhLimit_Quality_13",
                           DQ14                 => "InhLimit_Quality_14",
                           DQ15                 => "InhLimit_Quality_15",
                           DQ16                 => "No_Inhibit"
                          );


    # Some projects add verbal conversion in the FId inhibits hence support that too
    my %InhConditionDSQVerb  = (
                                DSM_QUAL_0           =>  "0",   # generic definitions
                                DSM_QUAL_1           =>  "1",
                                DSM_QUAL_2           =>  "2",
                                DSM_QUAL_3           =>  "3",
                                DSM_QUAL_4           =>  "4",
                                DSM_QUAL_5           =>  "5",
                                DSM_QUAL_6           =>  "6",
                                DSM_QUAL_7           =>  "7",
                                DSM_QUAL_8           =>  "8",
                                DSM_QUAL_9           =>  "9",
                                DSM_QUAL_10          => "10",
                                DSM_QUAL_11          => "11",
                                DSM_QUAL_12          => "12",
                                DSM_QUAL_13          => "13",
                                DSM_QUAL_14          => "14",
                                DSM_QUAL_15          => "15",
                                DSM_QUAL_ALL_OK      =>  "0",   # definitions for signals
                                DSM_QUAL_MEAS        =>  "2",
                                DSM_QUAL_PREMFROZEN  =>  "3",
                                DSM_QUAL_MODEL       =>  "4",
                                DSM_QUAL_REDUCED     =>  "6",
                                DSM_QUAL_FROZEN      =>  "8",
                                DSM_QUAL_TESTER      => "11",
                                DSM_QUAL_DEFAULT     => "12",
                                DSM_QUAL_INVALID     => "15",
                                DSM_ACTR_NORMAL      =>  "0",   # definitions for actuators
                                DSM_ACTR_RESTRICTED  =>  "8",
                                DSM_ACTR_DISABLED    => "15",
                                DSM_SIGNAL_OK        =>  "0",  # old defn to be removed on long term
                                DSM_SIGNAL_MODEL     =>  "4",
                                DSM_SIGNAL_FROZEN    =>  "8",
                                DSM_SIGNAL_DEFAULT   => "12",
                                DSM_SIGNAL_INVALID   => "15",
                                NO_INHIBIT           => "16",
                                No_Inhibit           => "16"
                               );

    my %InhConditionDFCFaultVerb  = (
                                     DSM_FAULT_PERCENT_00       =>     "0",    # fault level
                                     DSM_FAULT_PERCENT_25       =>     "4",
                                     DSM_FAULT_PERCENT_50       =>     "8",
                                     DSM_FAULT_PERCENT_75       =>     "12",
                                     DSM_FAULT_PERCENT_100      =>     "15",
                                    );

    my %InhConditionDFCDebounceVerb  = (
                                        DSM_DEBOUNCE_PERCENT_00    =>     "0",    # debounce level
                                        DSM_DEBOUNCE_PERCENT_25    =>     "4",
                                        DSM_DEBOUNCE_PERCENT_50    =>     "8",
                                        DSM_DEBOUNCE_PERCENT_75    =>     "12",
                                        DSM_DEBOUNCE_PERCENT_100   =>     "15",
                                       );
    my %inhCategorySupported_h = (
                                    'ENFORCED' => '',
                                    'RECOMMENDED'  => ''
                                 );


#inhibit limits which are allowed in DSMTOOL_MODIFY_INH
    my %dfcInhLimDSMTOOL_h = (
                               Tested                 => '',
                               NotTested              => '',
                               Def50_Deb100_Tst       => '',
                               Def100_Deb100_Tst      => '',
                               Def50_Deb100_Tst_Trip  => '',
                               Def100_Deb100_Tst_Trip => '',
                               Def50_Deb100_or_NTst   => '',
                               Def100_Deb100_or_NTst  => '',
                               Def25_Deb0             => '', # inhibit limit Def25_Deb0 is disabled when DINH_DEF25DEB0DI_SC is enabled. This is done later.
                               Def50_Deb0             => '',
                               Def100_Deb0            => '',
                               Def50_Deb100           => '',
                               Def100_Deb100          => '',
                               No_Inhibit             => '',
                               Def0_Deb0              => '',
                               Def50_Deb100_MILOn     => '',
                               Def50_Deb100_Trip      => '',
                               Def100_Deb100_Trip     => '',
                             );
    my %dsqInhLimDSMTOOL_h = (
                               Qual_AllOk_0      => '0',
                               Qual_1            => '1',
                               Qual_Meas_2       => '2',
                               Qual_PremFrozen_3 => '3',
                               Qual_Model_4      => '4',
                               Qual_5            => '5',
                               Qual_6            => '6',
                               Qual_7            => '7',
                               Qual_Frozen_8     => '8',
                               Qual_9            => '9',
                               Qual_10           => '10',
                               Qual_Tester_11    => '11',
                               Qual_Default_12   => '12',
                               Qual_13           => '13',
                               Qual_14           => '14',
                               Qual_Invalid_15   => '15',
                               No_Inhibit        => '16'
                             );

    #translation of the internal representation to the output representation of inhibit limits
    my %InhTranslate = (
                          InhibitIfTested                 => "Tested"                ,
                          InhibitIfNotTested              => "NotTested"             ,
                          InhLimit_none                   => "No_Inhibit"            ,
                          InhLimit_Def_8_Deb_15_Tst       => "Def50_Deb100_Tst"      ,
                          InhLimit_Def_15_Deb_15_Tst      => "Def100_Deb100_Tst"     ,
                          InhLimit_Def_8_Deb_15_Tst_Trip  => "Def50_Deb100_Tst_Trip" ,
                          InhLimit_Def_15_Deb_15_Tst_Trip => "Def100_Deb100_Tst_Trip",
                          InhLimit_Def_8_Deb_15_or_NTst   => "Def50_Deb100_or_NTst"  ,
                          InhLimit_Def_15_Deb_15_or_NTst  => "Def100_Deb100_or_NTst" ,
                          InhLimit_Def_0_Deb_0            => "Def0_Deb0"             ,
                          InhLimit_Def_4_Deb_0            => "Def25_Deb0"            ,  # inhibit limit InhLimit_Def_4_Deb_0 is disabled when DINH_DEF25DEB0DI_SC is enabled. This is done later.
                          InhLimit_Def_8_Deb_0            => "Def50_Deb0"            ,
                          InhLimit_Def_8_Deb_15           => "Def50_Deb100"          ,
                          InhLimit_Def_15_Deb_0           => "Def100_Deb0"           ,
                          InhLimit_Def_15_Deb_15          => "Def100_Deb100"         ,
                          InhLimit_Def_8_Deb_15_MILOn     => "Def50_Deb100_MILOn"    ,
                          InhLimit_Def_8_Deb_15_Trip      => "Def50_Deb100_Trip"     ,
                          InhLimit_Def_15_Deb_15_Trip     => "Def100_Deb100_Trip"    ,
                          InhLimit_Quality_0              => "Qual_AllOk_0"          ,
                          InhLimit_Quality_1              => "Qual_1"                ,
                          InhLimit_Quality_2              => "Qual_Meas_2"           ,
                          InhLimit_Quality_3              => "Qual_PremFrozen_3"     ,
                          InhLimit_Quality_4              => "Qual_Model_4"          ,
                          InhLimit_Quality_5              => "Qual_5"                ,
                          InhLimit_Quality_6              => "Qual_6"                ,
                          InhLimit_Quality_7              => "Qual_7"                ,
                          InhLimit_Quality_8              => "Qual_Frozen_8"         ,
                          InhLimit_Quality_9              => "Qual_9"                ,
                          InhLimit_Quality_10             => "Qual_10"               ,
                          InhLimit_Quality_11             => "Qual_Tester_11"        ,
                          InhLimit_Quality_12             => "Qual_Default_12"       ,
                          InhLimit_Quality_13             => "Qual_13"               ,
                          InhLimit_Quality_14             => "Qual_14"               ,
                          InhLimit_Quality_15             => "Qual_Invalid_15"       ,
                          No_Inhibit                      => "No_Inhibit"    #  ,
                       );


# engine modes
# the values are used for precalibration of DSCHED_OpModeMsk
# the values have to be consistent to the coding of the return value of
# DSCHED_GetCoOpMode and DSCHED_GetCoTransitionOpMode
    my %fidEngineModes_h = (
                                'ALL'   => 0xFFFF, # this value is changed in case of 32 bits
                                'HOM'   => 0x01,
                                'HMM'   => 0x02,
                                'HOS'   => 0x04,
                                'SCH'   => 0x08,
                                'SKH'   => 0x10,
                                'HSP'   => 0x40,
                                'HKS'   => 0x80,
                                'trans' => 0x20
                            );


#limits for the class parameter
my %classLimits_h = (
                   DSM_CLASS_NUMBER           => { MAX     => 0, #variable
                                                   MIN     => 0
                                                 },
                   DSM_CLASS_PRIO             => { VALUES  => {
                                                               invisible_for_all_Testers   => 'invisible_for_all_Testers',
                                                               ServiceLow                  => 'ServiceLow',
                                                               ServiceHigh                 => 'ServiceHigh',
                                                               OBDLow                      => 'OBDLow',
                                                               OBDHigh                     => 'OBDHigh',
                                                               ServiceHigh_MaxPrio         => 'ServiceHigh_MaxPrio',
                                                               ServiceHigh_OBDLow_MaxPrio  => 'ServiceHigh_OBDLow_MaxPrio',
                                                               ServiceHigh_OBDHigh_MaxPrio => 'ServiceHigh_OBDHigh_MaxPrio'
                                                              },
                                                 },
                   DSM_CLASS_FLT_MIL          => { VALUES => {
                                                              NO_Lamp_Activation               => 'NO_Lamp_Activation',
                                                              Continous_Lamp_Support           => 'Continous_Lamp_Support',
                                                              Blinking_Lamp_Support            => 'Blinking_Lamp_Support',
                                                              Blinking_and_Continous_Lamp_Supp => 'Blinking_and_Continous_Lamp_Supp'
                                                             },
                                                 },
                   DSM_CLASS_FAULT_TRG        => { VALUES => { #variable
                                                             }
                                                 },
                   DSM_CLASS_FAULT_CYCL       => { MAX     => 255,
                                                   MIN     => 0
                                                 },
                   DSM_CLASS_HEAL_TRG         => { VALUES => { #variable
                                                             }
                                                 },
                   DSM_CLASS_HEAL_CYCL        => { MAX     => 255,
                                                   MIN     => 0
                                                 },
                   DSM_CLASS_FLT_SVS          => { VALUES => {
                                                              NO_Lamp_Activation               => 'NO_Lamp_Activation',
                                                              Continous_Lamp_Support           => 'Continous_Lamp_Support',
                                                              Blinking_Lamp_Support            => 'Blinking_Lamp_Support',
                                                              Blinking_and_Continous_Lamp_Supp => 'Blinking_and_Continous_Lamp_Supp',
                                                              Continuous_SVS_Support_LDF       => 'Continuous_SVS_Support_LDF',
                                                              Continuous_SVS_Support_LDF_FLC   => 'Continuous_SVS_Support_LDF_FLC'
                                                             },
                                                 },
                   DSM_CLASS_SVS_FAULT_TRG    => { VALUES => { #variable
                                                             }
                                                 },
                   DSM_CLASS_SVS_FAULT_CYCL   => { MAX     => 255,
                                                   MIN     => 0
                                                 },
                   DSM_CLASS_SVS_HEAL_TRG     => { VALUES => { #variable
                                                             }
                                                 },
                   DSM_CLASS_SVS_HEAL_CYCL    => { MAX     => 255,
                                                   MIN     => 0
                                                 },
                   DSM_CLASS_SVC_DLT_TRG      => { VALUES => { #variable
                                                             }
                                                 },
                   DSM_CLASS_SVC_DLT_CYCL     => { MAX     => 255,
                                                   MIN     => 0
                                                 },
                   DSM_CLASS_PND_DLT_TRG      => { VALUES => { #variable
                                                             }
                                                 },
                   DSM_CLASS_PND_DLT_CYCL     => { MAX     => 255,
                                                   MIN     => 0
                                                 },
                   DSM_CLASS_DLT_TRG          => { VALUES => { #variable
                                                             }
                                                 },
                   DSM_CLASS_DLT_CYCLE        => { MAX     => 255,
                                                   MIN     => 0
                                                 },
                   DESC                       => {DEFAULT => ''},
                   FileRef                    => {},
                   Module                     => {}
                  );

#defaults for the class parameter
my %classDefaults_h = (
                   DSM_CLASS_NUMBER           => { DEFAULT      => 0
                                                 },
                   DSM_CLASS_PRIO             => { DEFAULT      => 'OBDHigh',
                                                   PARAMETER    => 'DFES_xClsPrio_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_FLT_MIL          => { DEFAULT      => 'Continous_Lamp_Support',
                                                   PARAMETER    => 'DFES_xClsFltMIL_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_FAULT_TRG        => { DEFAULT      => 'DTRG_DrivingCycleFLC',
                                                   PARAMETER    => 'DFES_xClsFaultTrg_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_FAULT_CYCL       => { DEFAULT      => 2.0,
                                                   PARAMETER    => 'DFES_numClsFaultCycl_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VF><SW-SYSTEMCONST-PHYS-REF>',
                                                   POST_TEXT    => '</SW-SYSTEMCONST-PHYS-REF></VF>'
                                                 },
                   DSM_CLASS_HEAL_TRG         => { DEFAULT      => 'DTRG_DrivingCycleHLC',
                                                   PARAMETER    => 'DFES_xClsHealTrg_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_HEAL_CYCL        => { DEFAULT      => 3.0,
                                                   PARAMETER    => 'DFES_numClsHealCycl_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VF><SW-SYSTEMCONST-PHYS-REF>',
                                                   POST_TEXT    => '</SW-SYSTEMCONST-PHYS-REF></VF>'
                                                 },
                   DSM_CLASS_FLT_SVS          => { DEFAULT      => 'Continous_Lamp_Support',
                                                   PARAMETER    => 'DFES_xClsFltSVS_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_SVS_FAULT_TRG    => { DEFAULT      => 'DTRG_DrivingCycleFLC',
                                                   PARAMETER    => 'DFES_xClsSVSFaultTrg_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_SVS_FAULT_CYCL   => { DEFAULT      => 0.0,
                                                   PARAMETER    => 'DFES_numClsSVSFaultCycl_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VF><SW-SYSTEMCONST-PHYS-REF>',
                                                   POST_TEXT    => '</SW-SYSTEMCONST-PHYS-REF></VF>'
                                                 },
                   DSM_CLASS_SVS_HEAL_TRG     => { DEFAULT      => 'DTRG_DrivingCycleFLC',
                                                   PARAMETER    => 'DFES_xClsSVSHealTrg_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_SVS_HEAL_CYCL    => { DEFAULT      => 0.0,
                                                   PARAMETER    => 'DFES_numClsSVSHealCycl_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VF><SW-SYSTEMCONST-PHYS-REF>',
                                                   POST_TEXT    => '</SW-SYSTEMCONST-PHYS-REF></VF>'
                                                 },
                   DSM_CLASS_SVC_DLT_TRG      => { DEFAULT      => 'DTRG_WarmUpCycle',
                                                   PARAMETER    => 'DFES_xClsSvcDltTrg_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_SVC_DLT_CYCL     => { DEFAULT      => 40.0,
                                                   PARAMETER    => 'DFES_numClsSvcDlt_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VF><SW-SYSTEMCONST-PHYS-REF>',
                                                   POST_TEXT    => '</SW-SYSTEMCONST-PHYS-REF></VF>'
                                                 },
                   DSM_CLASS_PND_DLT_TRG      => { DEFAULT      => 'DTRG_DrivingCycleHLC',
                                                   PARAMETER    => 'DFES_xClsPndDltTrg_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_PND_DLT_CYCL     => { DEFAULT      => 80.0,
                                                   PARAMETER    => 'DFES_numClsPndDlt_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VF><SW-SYSTEMCONST-PHYS-REF>',
                                                   POST_TEXT    => '</SW-SYSTEMCONST-PHYS-REF></VF>'
                                                 },
                   DSM_CLASS_DLT_TRG          => { DEFAULT      => 'DTRG_WarmUpCycle',
                                                   PARAMETER    => 'DFES_xClsDltTrg_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VT>',
                                                   POST_TEXT    => '</VT>'
                                                 },
                   DSM_CLASS_DLT_CYCLE        => { DEFAULT      => 40.0,
                                                   PARAMETER    => 'DFES_numClsDlt_CA',
                                                   PRE_NUMERIC  => '<V>',
                                                   POST_NUMERIC => '</V>',
                                                   PRE_TEXT     => '<VF><SW-SYSTEMCONST-PHYS-REF>',
                                                   POST_TEXT    => '</SW-SYSTEMCONST-PHYS-REF></VF>'
                                                 },
                   DESC                       => { DEFAULT      => 'default class'
                                                 },
                   FileRef                    => { DEFAULT      => 'dsmbas_process.pm'
                                                 },
                   Module                     => { DEFAULT      => 'DSM'
                                                 }
                  );

my %checkSelection_h = (
                        'DemBool' =>
                        {
                                'false'     => '',
                                'true'  => '',
                        },
                       );

my %checkRange_h = (
                    'DemDebounceCounterDecrementStepSize' =>
                    {
                        #according to AR 4.1.2 -> avoids some problems with "division by zero"
                                'MIN' => 1,
                                'MAX' => 32768
                    },
                    'DemDebounceCounterFailedThreshold' =>
                    {
                                'MIN' => 1,
                                'MAX' => 32767
                    },
                    'DemDebounceCounterIncrementStepSize' =>
                    {
                                'MIN' => 1,
                                'MAX' => 32767
                    },
                    'DemDebounceCounterJumpDownValue' =>
                    {
                                'MIN' => -32768,
                                'MAX' => 32767
                    },
                    'DemDebounceCounterJumpUpValue' =>
                    {
                                'MIN' => -32768,
                                'MAX' => 32767
                    },
                    'DemDebounceCounterPassedThreshold' =>
                    {
                                'MIN' => -32768,
                                'MAX' => -1
                    },
                    'DemDebounceTimeFailedThreshold' =>
                    {
                    # pavast precalibration is in ms
                                'MIN' => 10,
                                'MAX' => 327670
                    },
                    'DemDebounceTimePassedThreshold' =>
                    {
                    # pavast precalibration is in ms
                                'MIN' => -327680,
                                'MAX' => -10
                    },
                   );

    # No handling of multiple definition is done. This would require to define all
    # configuration elements as list1 elements and check for each list if it contains more
    # than one entry.

my $spareFIdName_s = "FId_Spare"; # Name for Spare Inhibits

####################################################################################################
# WhoAmI
####################################################################################################
sub WhoAmI
{
    return "DSM";
}

####################################################################################################
# Register
####################################################################################################
sub Register
{
    #   $_[0] is self;
    my $target_path_arr = $_[1];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];
    my $fileCont;
    my $file_fullpath;

    conf_process::Log("\n# start " . WhoAmI() . " configuration script!\n");

    my @additional_files = ();
    my $file    ;
#    my $docu_out;
#    my $header_out;
#    my $outfile;
#    my $name;
#    my $fullPathOutDefines;
#    my @FilesToGen ;             # prototype for array to load with eval


    #
    # The generation of the 'old' pavast files and the usage of the 'old' pavast list
    # is not allowed with interface version == 1.
    #
    if ((conf_process::GetInterfaceVersion() == 1) && (exists $gen_files{"pavast"}))
    {
        conf_process::Exit("This package requires interface version >= 2. " .
                           "Please check version of CORE_ENV");
    }


    $self_store_dir  = $_[2];

    $gen_csources_target      = $$target_path_arr[0];
    $gen_headers_target       = $$target_path_arr[1];
#    $gen_asmsources_target    = $$target_path_arr[2];
    $gen_docu_target          = $$target_path_arr[3];
#    $gen_pavast_target        = $$target_path_arr[4];
    $logfiles_target          = $$target_path_arr[5];
    $gen_report_target        = $$target_path_arr[6];
    $gen_dumps_target         = $$target_path_arr[7];
#    $gen_pacoin_target        = $$target_path_arr[8];
    $gen_export_target        = $$target_path_arr[10];
    $gen_pavastvariant_target = $$target_path_arr[14];
    $gen_pavala_target        = $$target_path_arr[15];

    if (defined $$target_path_arr[16])
    {
        $gen_arxml_target     = $$target_path_arr[16];
    }
    else
    {
        # old version of core_env, which doesn't support arxml-files
        # use logfiles target for adx files
        $gen_arxml_target = $logfiles_target;
    }

    if (defined $$target_path_arr[23])
    {
        $gen_adx_target     = $$target_path_arr[23];
    }
    else
    {
        # old version of core_env, which doesn't support adx-files
        # use logfiles target for adx files
        $gen_adx_target = $logfiles_target;
    }
    if (defined $$target_path_arr[25])
    {
        $gen_del_char_target = $$target_path_arr[25];
    }
    else
    {
        # old version of core_env, which doesn't support cal_del_characteristics-files
        # use source files target instead
        # BCT expects dsm_auto_cal_del_characteristics.txt in out folder, but parameter Number 25 not yet supplied by bct_conf_process
        # Therefore (temporarily) explicitly assigning to csources target.
        $gen_del_char_target = $gen_csources_target;
    }

    if ($genfilelists)
    {
        $flist_gen_csources = $$flist_arr[0];
        $flist_gen_headers  = $$flist_arr[1];
#        $flist_gen_asmsources      = $$flist_arr[2];
#        $flist_gen_pavast   = $$flist_arr[3];
#        $flist_gen_pacoin   = $$flist_arr[4];
        $flist_gen_exports  = $$flist_arr[6];
       $flist_gen_pavastvariant = $$flist_arr[10];
       $flist_gen_pavala = $$flist_arr[11];

        @additional_files = @{$gen_files{"csources"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_csources_target$1/;
        }
        push @{$flist_gen_csources}, @additional_files;

        @additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;

        @additional_files = @{$gen_files{"exports"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_export_target$1/;
        }
        push @{$flist_gen_exports}, @additional_files;

        @additional_files = @{$gen_files{"pavala"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavala_target$1/;
        }
        push @{$flist_gen_pavala}, @additional_files;

        @additional_files = @{$gen_files{"pavastvariant"}};


        ########
        # generate all dfc specific calibration data files into list
        my %DFCCalibration = ();  # create hash which will contain the configuration data

        $file_fullpath = catfile($self_store_dir, $OutDFCDefines);
        $fileCont = conf_process::GetFileContent(WhoAmI(), $file_fullpath);
        eval $fileCont;

        conf_process::Exit("can't create output information from template file: $@") if $@;

        my $outfile;
        my $outfilename;
        foreach  $outfile (@{$DFCCalibration{PARAMETERS}})
        {
           # open the configurated file:
           $outfilename =  ${$outfile}{"FILENAME"};
           # push only to pavast if it is pavast file
           if($outfilename =~ m/.*?(pavast)/sg)
           {
               push @additional_files, $outfilename;
           }
        }

        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavastvariant_target$1/;
        }
        push @{$flist_gen_pavastvariant}, @additional_files;

        undef %DFCCalibration;
    }

    #
    # Push intentions are obsolete in MDG1 because BCT reads the required info from the BAMF file
    #
}



sub Forward
{

    my $file_fullpath;
    my $fileCont;
    local $/;

    conf_process::Log("\n# begin forward phase for " . WhoAmI() . "\n");


    ################################################################################################
    # Take DSM relevant data part of all parsed data
    ################################################################################################
    $DSMHash{DSM} = conf_process::Pop("DSM");

    # Forward master/slave-specific configuration to DSM.
    if (defined &dsmbas2ecu_coorr::Forward)
    {
        dsmbas2ecu_coorr::Forward(\%DSMHash);
    }

    # read the Dem configuration
    $DEM_h{Dem} = &conf_process::Pop("Dem"); # the data to pop is specified by AR
    #remove all leading and trailing whitespaces in the hash
    &TrimHash($DEM_h{Dem});


    &normalizeDTD;          # push "old" DTD tags/entries to current position in hash
                            # pushed to internal subroutine

    &CheckUnsuportedTags(\%DSMHash); # checks for unsupported tags

    &checkDoubles;          # find all double defines Elements (and exit if any found)

    # Handle the configuration constants and prepare them for output
    &processDSMConfigurations(
                        \%DSMHash,     # Hash which contains all definitions after analyse call
                       );
    ##################################
    # if no signals data is forwarded, generate dummy array to
    if(!(exists $DSMHash{DSM}->{SIGNALS}))
    {
        # an empty signals array must be created
        $DSMHash{DSM}->{SIGNALS} = [];

    }


    ###########################################################################
    # process the definitions
    ###########################################################################

    &processDSMDefinitions(
                        \%DSMHash,     # Hash which contains all definitions after analyse call
                        \%DSMLegacy,   # hash which contains the legacy dfps
                        \$StateCount,  # Number of dfc and dsq elements + 1
                        \@ctBorder,    # Array with the border numbers between groups
                        \%DSMDebPar,   # hash which contains debounce parameters for integrated pre deb.
                        \%DSMDeb,      # hash which contains all debounced parameters and their order number
                        \%DEM_h
                       );


    #process the class configuration for standard configuration
    &ProcessClasses(\%DSMHash);


    $file_fullpath = catfile($self_store_dir, "dsmbas_dtr.pm");
    $fileCont = conf_process::GetFileContent(WhoAmI(), $file_fullpath);
    eval $fileCont;
    conf_process::Exit("can't evaluate file dsmbas_dtr.pm : $@") if $@;


    $file_fullpath = catfile($self_store_dir, "dsmbas_rdy.pm");
    $fileCont = conf_process::GetFileContent(WhoAmI(), $file_fullpath);
    eval $fileCont;
    conf_process::Exit("can't evaluate file dsmbas_rdy.pm : $@") if $@;

    $fileCont = "";

    ProcessDTRDefinitions(
                             \%DSMHash,  # Hash which contains all definitions after analyse call
                             \@ctBorder, # Array with the border numbers between groups
                         );

    ProcessRdyDefinitions(
                             \%DSMHash,  # Hash which contains all definitions after analyse call
                             \@ctBorder, # Array with the border numbers between groups
                         );


    # creates the information to generate the xcs file, if requested
    &GenerateXCSInformation (\%DSMHash);


    # If requested print all used configuration parameters as additional documentation
    &reportDSMConfigurations(
                        \%DSMHash,     # Hash which contains all definitions after analyse call
                       );




    ###########################################################################
    # generate the output files from the processing results
    ###########################################################################


    &Process_DSMGen (
                        \%DSMHash,
                        \%DSMGenHash,
                     );

    #Push the processed hash DSMGenHash into the global DSM Hash
    conf_process::Push( WhoAmI(), ["DSM"], \%DSMGenHash);

    # add the processed data to the global DSM Hash
    # BCT does not support to push unspecified data structures
    # conf_process::Push( WhoAmI(), ["DSM", "GENERATED"], $DSMHash{Out});
    # conf_process::Push( WhoAmI(), ["DSM", "GENERATED"], \%DSMDebPar);
    # conf_process::Push( WhoAmI(), ["DSM", "GENERATED"], \%DSMDeb);
    # place the formerly pushed GENERATED data subtree, into the $DSMHash{Out} subtree

    # add %DSMDebPar data to $DSMHash{Out}->{DSMDebPar}
    $DSMHash{Out}->{DSMDebPar} = \%DSMDebPar;
    # add %DSMDeb data to $DSMHash{Out}->{DSMDeb}
    $DSMHash{Out}->{DSMDeb} = \%DSMDeb;

    # dump the DSM part
    conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_dsm", WhoAmI());

    # dump the DSM part with modified $DSMHash{Out} data
    conf_process::CreateDumpFileLocalHash("$gen_dumps_target/parse.txt_dsmOut", \%DSMHash, 'hashNodeDSM');

    # plausibility check of the DSM configuration, if XDI- or BQ-process is used
    if ($isBQ_s)
    {
        if ($DSMHash{DSM}->{DSM_CONF}->{DSM_PLAUSIBILITY_ACTIVATE_DEADLOCK}->{content} == 1)
        {
            &Deadlock();
        }
    }
    #call plausibility script always because at least the dsm_plausibility_dump.txt has to be generated
    require $self_store_dir . "dsmbas_core_plausibility.pm";
    # plausibility check requires access to GENERATED data, placed at $DSMHash{Out}
    &dsmbas_core_plausibility::checkPlausibility(\%DSMHash, $gen_dumps_target);

    &handleAbortConditions();
}


sub SetGlobals
{
}


sub processDSMDefinitions
  {

    # parameter passing:
    my $PtHash       =  $_[0];   # Hash which contains all definitions after analyse call
    my $PtLegacy     =  $_[1];   # hash which contains the legacy dfps
    my $CtElements   =  $_[2];   # number of dsq and dfc elements
    my $ctBorder     =  $_[3];   # array with border numbers between groups
    my $PtDebPar     =  $_[4];   # hash which contains debounce parameters for integrated pre deb.
    my $PtDeb        =  $_[5];   # hash which contains debounce parameters for integrated pre deb.
    my $PtDemHash    =  $_[6];   # hash containing the Dem configuration


    my %DSMDebTi = ();              # hash which contains the time debounced faults
    my %DSMDebEv = ();              # hash which contains the event debounced faults
    my %DSMDebTiUD = ();            # hash which contains the time up/down debounced faults
    my %DSMDebEvUD = ();            # hash which contains the event up/down debounced faults
    my %DSMDebTiUDSm = ();          # hash which contains the time up/down small debounced faults
    my %DSMDebEvUDSm = ();          # hash which contains the even up/downt small debounced faults
    my %DSMDebTiSm = ();            # hash which contains the time in row small debounced faults
    my %DSMDebEvSm = ();            # hash which contains the event in row small debounced faults
    my %DSMNoDeb = ();              # hash which contains the undebounced faults
    my %DSMArTime = ();             # hash containing dfcs using CDG Dem debounce method ArTime
    my %DSMArCounter = ();          # hash containing dfcs using CDG Dem debounce method ArCounter
    my %DSMArCtrBaseClass = ();     # hash containing dfcs using CDG Dem debounce method ArCtrBaseClass
    my %DSMArMonInternal =();       # hash containing dfcs using CDG Dem debounce method MonInternal
    my %DSMNative = ();             # hash which contains the faults with native interface only
    # because the above hashes are now local and have been formerly function parameters
    # the former pointer must be recreated to avoid changes overall the code
    my $PtDebTi      =  \%DSMDebTi;
    my $PtDebEv      =  \%DSMDebEv;
    my $PtDebTiUD    =  \%DSMDebTiUD;
    my $PtDebEvUD    =  \%DSMDebEvUD;
    my $PtDebTiUDSm  =  \%DSMDebTiUDSm;
    my $PtDebEvUDSm  =  \%DSMDebEvUDSm;
    my $PtDebTiSm    =  \%DSMDebTiSm;
    my $PtDebEvSm    =  \%DSMDebEvSm;
    my $PtNoDeb      =  \%DSMNoDeb;
    my $PtArTime     =  \%DSMArTime;
    my $PtArCounter  =  \%DSMArCounter;
    my $PtArCtrBaseClass    = \%DSMArCtrBaseClass;
    my $PtArMonInternal     = \%DSMArMonInternal;

    my $PtNative     =  \%DSMNative;     # hash which contains the faults with native interface only



    my @HashBuf;                  # array with hashes
    # varibles for local use
    my $name;                     # loop varible for different purposes
    my $buffer;                   # buffer for text manipulation
    my $buffer2;
    my $buffer3;
    my $buffer4;
    my $buffer5;
    my $buffer6;
    my $buffer7;
    my $buffer8;
    my $buffer9;
    my $buffer11;

    my $ElemName;
    my $DebParName;
    my $DebMethName;
    my $name2;
    my $name3;
    my $group;
    my $Count;
    my $ctElem;
    my $loop;
    my @ListBuf;
    my @ListBuf1;
    my %InhBuffer = ();
    my %uniqueInhSrc = ();     # hash to determine unique inhibit sources
    my $SearchBuf = "";
    my $PatternBuf;
    my $TestVal;               # Buffer for testvalues
    my $TestOkVal;
    my $TestDefVal;
    my $TestRatioVal;
    my $LimitBuffer;
    my $IsDSQ;                 # status variable which indicates the actual element is a DSQ
    my $CtRef;
    my $DisIni = 0;
    my $elemCnt = 1;
    my $moduleName;
    my $dfc_shortname;

    ###### Added for DSM tool modification section #########
    my $ModFId = "";
    my $eleCnt = "";
    my $eleName = "";
    my $SubAddName = "";
    my @ListBuffer;
    my @ListBuffer2;
    my $def_add;
    my $Count_base;
    my $buffer10;
    my $appInh = "";    #  To modify Approved inhibits after dsm tool modifications
    my $appLim = "";    #  To modify Approved inhibit limits after dsm tool modifications
    my $inhDFC;         #  Approved DFCs before DSM tool changes
    my $arrIdx = "";    #  Used for array index to modify Approved inhibit limits
    my $dltInh = 0;     #  To remove inhibit only once from approved list for every modify tag
    my @newAppInh = (); #  New Approved inhibits with DSM tool changes

    ###############################################################
    ####### Added for debouncing over multiple driving cycles #####
    ###############################################################

    my $deb_type = "";
    my $mul_sup = "";
    my $MulDeb = "";
    my $ct_MulDeb = 0;
    my $ct_MulDebLarge = 0;
    my $ct_MulDebSmall = 0;
    my $deb_name = "";
    # tables which make life easier
    my %AllKeys = (
                   TIME_IN_ROW          =>   $PtDebTi,
                   EVENT_IN_ROW         =>   $PtDebEv,
                   TIME_UP_DOWN         =>   $PtDebTiUD,
                   EVENT_UP_DOWN        =>   $PtDebEvUD,
                   TIME_UP_DOWN_SMALL   =>   $PtDebTiUDSm,
                   EVENT_UP_DOWN_SMALL  =>   $PtDebEvUDSm,
                   TIME_IN_ROW_SMALL    =>   $PtDebTiSm,
                   EVENT_IN_ROW_SMALL   =>   $PtDebEvSm,
                   NO_DEBOUNCE          =>   $PtNoDeb,
                   NATIVE               =>   $PtNative,
                  );

    # replace table for debounce methods if small varaints are not supported
    my %ReplScaling = (
                      TIME_IN_ROW          => "TIME_IN_ROW",
                      EVENT_IN_ROW         => "EVENT_IN_ROW",
                      TIME_UP_DOWN         => "TIME_UP_DOWN",
                      EVENT_UP_DOWN        => "EVENT_UP_DOWN",
                      TIME_UP_DOWN_SMALL   => "TIME_UP_DOWN",
                      EVENT_UP_DOWN_SMALL  => "EVENT_UP_DOWN",
                      TIME_IN_ROW_SMALL    => "TIME_IN_ROW",
                      EVENT_IN_ROW_SMALL   => "EVENT_IN_ROW",
                      NO_DEBOUNCE          => "NO_DEBOUNCE",
                      NATIVE               => "NATIVE",
                     );

    # The existence of the keys is used for verification whether a debounce method is supported.
    # The numbers are used for sorting the assigned application parameters (necessary for
    # unsymmetric up down debouncing
    my %DebKeys = (
                   TIME_IN_ROW_SMALL    => 6,
                   EVENT_IN_ROW_SMALL   => 7,
                   TIME_IN_ROW          => 4,
                   EVENT_IN_ROW         => 5,
                   TIME_UP_DOWN         => 0,
                   EVENT_UP_DOWN        => 1,
                   TIME_UP_DOWN_SMALL   => 2,
                   EVENT_UP_DOWN_SMALL  => 3,
                  );


    #    Careful : The following keys are used for the multiple debouncing
    #    Native and No_Debounce must always be at the end for the following keys
    #    Native value was later changed from 9 to 8 because this value was used to generate
    #    the debounce value Dem adapter event ids. This key was only used to disable the multiple
    #    debouncing for no debounce methods hence a value of 8 will be sufficient
    #### Vorsicht! This debounce value in hash DebMul is in accordance with ddrc_prot.h.
    #### New debounce methods updated in ddrc_prot.h should be updated here also
    #### Since the limits are hardcoded in the script change the limits in the script too
    #### if new debounce methods are used
    my %DebMul = (
                   TIME_IN_ROW          => 0,   # Careful limit 0 used for large debounce method lim
                   EVENT_IN_ROW         => 1,
                   TIME_UP_DOWN         => 2,
                   EVENT_UP_DOWN        => 3,
                   TIME_UP_DOWN_SMALL   => 4,   # Careful limit 4 used for small debounce method lim
                   EVENT_UP_DOWN_SMALL  => 5,
                   TIME_IN_ROW_SMALL    => 6,
                   EVENT_IN_ROW_SMALL   => 7,
                   NO_DEBOUNCE          => 8,   # Careful, this limit 8 is used in the later
                   NATIVE               => 8,   # part of the script to check for deb modes limit
                  );


    # assignment of scaling parameters of the data specification tool to the different
    # debounce methods
    my %DebScaling = (
                      TIME_IN_ROW          => "DDRCTime_ms",
                      EVENT_IN_ROW         => "OneToOne",
                      TIME_UP_DOWN         => "DDRCTime_ms",
                      EVENT_UP_DOWN        => "OneToOne",
                      TIME_UP_DOWN_SMALL   => "DDRCTime_ms",
                      EVENT_UP_DOWN_SMALL  => "OneToOne",
                      TIME_IN_ROW_SMALL    => "DDRCTime_ms",
                      EVENT_IN_ROW_SMALL   => "OneToOne",
                     );

    # assignment of constraint references of the data specification tool to the different
    # debounce methods
    my %DebConstrRef = (
                      TIME_IN_ROW          => "DDRC_TimeInRowLim",
                      EVENT_IN_ROW         => "DDRC_EventInRowLim",
                      TIME_UP_DOWN         => "DDRC_TimeUpDownLim",
                      EVENT_UP_DOWN        => "DDRC_EventUpDownLim",
                      TIME_UP_DOWN_SMALL   => "DDRC_TimeUpDownSmallLim",
                      EVENT_UP_DOWN_SMALL  => "DDRC_EventUpDownSmallLim",
                      TIME_IN_ROW_SMALL    => "DDRC_TimeInRowSmallLim",
                      EVENT_IN_ROW_SMALL   => "DDRC_EventInRowSmallLim",
                     );

    my %DebScaleFactor = (
                          TIME_IN_ROW          => 10,
                          EVENT_IN_ROW         => 1,
                          TIME_UP_DOWN         => 10,
                          EVENT_UP_DOWN        => 1,
                          TIME_UP_DOWN_SMALL   => 10,
                          EVENT_UP_DOWN_SMALL  => 1,
                          TIME_IN_ROW_SMALL    => 10,
                          EVENT_IN_ROW_SMALL   => 1,
                         );

# Define a hash which assigns to each predebouncing the maximum debounce value. This is used
# for limiting the default values
    my %DebRangeLimit = (
                          TIME_IN_ROW          => 655350,
                          EVENT_IN_ROW         => 65535,
                          TIME_UP_DOWN         => 655350,
                          EVENT_UP_DOWN        => 65535,
                          TIME_UP_DOWN_SMALL   => 2000,
                          EVENT_UP_DOWN_SMALL  => 2000,
                          TIME_IN_ROW_SMALL    => 8000,
                          EVENT_IN_ROW_SMALL   => 8000,

                         );
#Define for infinite debounce range when given in decimal only!!!
    my %DebInfLimit = (
                          TIME_IN_ROW          => 655350,
                          EVENT_IN_ROW         => 65535,
                          TIME_UP_DOWN         => 655350,
                          EVENT_UP_DOWN        => 65535,
                          TIME_UP_DOWN_SMALL   => 655350,
                          EVENT_UP_DOWN_SMALL  => 65535,
                          TIME_IN_ROW_SMALL    => 655350,
                          EVENT_IN_ROW_SMALL   => 65535,

                         );



#Define default values for Parameters
    my %DefParmVal = (
                          DFES_Cls         => 1,
                          DFES_DTCM        => 1,
                          DFES_DTCO        => 0,
                          DFES_DTCX        => 0,
                          DFES_DbLv        => 15,
                          DFC_CtlMsk       => 0,
                          DFC_DisblMsk     => 0,
                          DFES_EnvRef      => "xSet2",
                          DFES_FaultTyp    => 0,
                          DFC_DtcGroup     => "DEM_DTC_GROUP_NONE",
                          DFC_DtcFuncUnit  => 0,
                          DFC_DtcSeverity  => "DEM_SEVERITY_NO_SEVERITY",
                          DDRC_RatDeb      => 3,

                         );



    my @NumberingSequence = (            # order in which the groups must be numbered
                             $PtDebTi,
                             $PtDebEv,
                             $PtDebTiUD,
                             $PtDebEvUD,
                             $PtDebTiUDSm,
                             $PtDebEvUDSm,
                             $PtDebTiSm,
                             $PtDebEvSm,
                             $PtNoDeb,
                             $PtArTime,
                             $PtArCounter,
                             $PtArCtrBaseClass,
                             $PtArMonInternal,
                             $PtNative,
                            );

    # all fault type keywords and order of them for legacy fault paths
    my @LegacyTypes = ("DSM_MAX", "DSM_MIN", "DSM_SIG", "DSM_NPL");


    # tables to check if the given event types is defined
    my %EventTypes = (
                        DSM_EVT_TYP_NEW_ENTRY               => 1,
                        DSM_EVT_TYP_TSTFLAG_ERR             => 2,
                        DSM_EVT_TYP_TSTFLAG_OK              => 3,
                        DSM_EVT_TYP_STCHNG_OK2ERR           => 4,
                        DSM_EVT_TYP_STCHNG_ERR2OK           => 5,
                        DSM_EVT_TYP_STCHNG_HEAL2DLT         => 6,
                        DSM_EVT_TYP_RESTORE_PDTC            => 7,
                        DSM_EVT_TYP_STENTRY_CONFIRMED       => 8,
                        DSM_EVT_TYP_FRZTAKE                 => 9,
                        DSM_EVT_TYP_ENVTAKE                 => 10,
                        DSM_EVT_TYP_STCHK_OK                => 11,
                        DSM_EVT_TYP_STCHK_ERR               => 12,
                        DSM_EVT_TYP_STCHK_OKHEALED_2_ERRDEB => 13,
                        DSM_EVT_TYP_STCHK_ERRDEB            => 14,
                        DSM_EVT_TYP_STCHK_OKHEALED          => 15,
                        DSM_EVT_TYP_IMDTDETN_ERR            => 16,
                        DSM_EVT_TYP_STCHNG_ERR2OK_ACT       => 17,
                        DSM_EVT_TYP_SHADOW_LIMIT            => 18,
                        DSM_EVT_TYP_NEW_CYCLE_KEYON         => 19,
                        DSM_EVT_TYP_NEW_CYCLE_OBD           => 20,
                        DSM_EVT_TYP_CLEAR_ENTRY             => 21,
                        DSM_EVT_TYP_PASSED_REPORT           => 22,
                        DSM_EVT_TYP_FAILED_REPORT           => 23,
                        DSM_EVT_TYP_CLEAR_ENTRY_DFC         => 24
                        );

    # Structure name of project specific applicaton parameter can be only one of the DSM module name
    my %DsmSubModules = (
                            DDRC    =>  "DDRC",
                            DFC     =>  "DFC",
                            DFES    =>  "DFES",
                            DFP     =>  "DFP",
                            DINH    =>  "DINH",
                            DIUMPR  =>  "DIUMPR",
                            DSCHED  =>  "DSCHED",
                            DSMAux  =>  "DSMAux",
                            DSMDur  =>  "DSMDur",
                            DSMRdy  =>  "DSMRdy",
                            DSQ     =>  "DSQ",
                            DTR     =>  "DTR",
                        );

    conf_process::Log("# begin of processing ");


    ######################################################
    ## Final processing of default values for parameters #
    ######################################################

    ###         Create a default value hash table             ####
    ### This table may get modifed based on the configuration ####
    ##############################################################

    $buffer = "";
    $buffer2 = "";
    $buffer3 = "";
    $buffer4 = "";
    foreach $buffer (keys (%DefParmVal))
    {
      $buffer2 = $DefParmVal{$buffer};
      $buffer2 =~ s/\s|\n|\r//sg;

      if ($buffer2 eq "")
      {
          $buffer2 = "0";                             ## If none configured - default value 0##
      }

      ## Write into hash buffer ##
      $$PtHash{Out}->{DEF_PARAMETER_VALUE}->{$buffer}->{Def_Value} = $buffer2;
    }

    ##############################################################################
    ## Now look for configuration of default values for any of the Parameters ####
    ##############################################################################

    if (exists ($$PtHash{DSM}->{DSM_LABEL_DEFAULT_VALUES}))
    {
      foreach  $buffer (@{$$PtHash{DSM}->{DSM_LABEL_DEFAULT_VALUES}})
      {
          $buffer2 =  $buffer->{DSM_LABEL_NAME}->{content};
          $buffer2 =~ s/\s|\n|\r//sg;    ## Remove white spaces, carriage return, new line##
          if ($buffer2 ne "")
          {
              if (exists  ($DefParmVal{$buffer2}))
              {

                  $buffer3 = $buffer->{DSM_LABEL_DEF_VAL}->{content};
                  $buffer3 =~ s/\s|\n|\r//sg; ## Remove whitespaces, new line and carriage return ##
                  if ($buffer3 ne "")
                  {
                      $$PtHash{Out}->{DEF_PARAMETER_VALUE}->{$buffer2}->{Def_Value} = $buffer3;
                  }
                  else
                  {
                      &processLog("No value is configured for label $buffer2"
                                  ,$buffer->{FileRef}, $buffer->{Module}, 'DSM_Conf_NoValue');
                  }
              }
              else
              {
                  &processLog("Configured label $buffer2 does not exist."
                              ,$buffer->{FileRef}, $buffer->{Module}, 'DSM_Gen_InvContent');
              }
          }
      }
    }
    ## End of processing default values for the DSM labels ##

    ################################################################################################
    # assign all fault check definitions to groups, do some plausibility checks
    # and generate attributed hash which contains all calibration parameters
    ################################################################################################


    ################################################################################################
    # evaluate existing classes for DemDebounceClassCounterBased
    if (safeExists(\%DEM_h, ['Dem', 'DemGeneral', 'DemGeneralRB', 'DemDebounceCounterBasedClass']))
    {
        my $cnt = 0;
        foreach my $curPtr_ph (@{$DEM_h{Dem}->{DemGeneral}->{DemGeneralRB}->{DemDebounceCounterBasedClass}})
        {
            my %class_h = ();
            my $className_s = '';

            if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterBasedClass__KEY',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $className_s = $curPtr_ph->{DemDebounceCounterBasedClass__KEY}->{content};
                $class_h{idxNum} = $cnt;
                $cnt++;
            }

            if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterIncrementStepSize',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $class_h{DemDebounceCounterIncrementStepSize} = $curPtr_ph->{DemDebounceCounterIncrementStepSize}->{content};
                &CheckRangeSigned($class_h{DemDebounceCounterIncrementStepSize},'DemDebounceCounterIncrementStepSize',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }

            if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterDecrementStepSize',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $class_h{DemDebounceCounterDecrementStepSize} = $curPtr_ph->{DemDebounceCounterDecrementStepSize}->{content};
                &CheckRangeSigned($class_h{DemDebounceCounterDecrementStepSize},'DemDebounceCounterDecrementStepSize',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }

            if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterFailedThreshold',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $class_h{DemDebounceCounterFailedThreshold} = $curPtr_ph->{DemDebounceCounterFailedThreshold}->{content};
                &CheckRangeSigned($class_h{DemDebounceCounterFailedThreshold},'DemDebounceCounterFailedThreshold',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }

            if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterPassedThreshold',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $class_h{DemDebounceCounterPassedThreshold} = $curPtr_ph->{DemDebounceCounterPassedThreshold}->{content};
                &CheckRangeSigned($class_h{DemDebounceCounterPassedThreshold},'DemDebounceCounterPassedThreshold',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
            }

            if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterJumpUp',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $class_h{DemDebounceCounterJumpUp} = $curPtr_ph->{DemDebounceCounterJumpUp}->{content};

                &CheckSelection($class_h{DemDebounceCounterJumpUp}, 'DemBool',
                                $className_s,$curPtr_ph->{FileRef}, $curPtr_ph->{Module});

                if ($class_h{DemDebounceCounterJumpUp} eq 'true')
                {
                    $class_h{DemDebounceCounterJumpUp} = 1;
                    if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterJumpUpValue',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $class_h{DemDebounceCounterJumpUpValue} = $curPtr_ph->{DemDebounceCounterJumpUpValue}->{content};
                        &CheckRangeSigned($class_h{DemDebounceCounterJumpUpValue},'DemDebounceCounterJumpUpValue',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
                else
                {
                    $class_h{DemDebounceCounterJumpUp} = 0;
                    $class_h{DemDebounceCounterJumpUpValue} = 0;
                }
            }

            if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterJumpDown',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $class_h{DemDebounceCounterJumpDown} = $curPtr_ph->{DemDebounceCounterJumpDown}->{content};

                &CheckSelection($class_h{DemDebounceCounterJumpDown}, 'DemBool',
                                $className_s,$curPtr_ph->{FileRef}, $curPtr_ph->{Module});

                if ($class_h{DemDebounceCounterJumpDown} eq 'true')
                {
                    $class_h{DemDebounceCounterJumpDown} = 1;
                    if (&ExistsRequiredTag($curPtr_ph,'DemDebounceCounterJumpDownValue',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $class_h{DemDebounceCounterJumpDownValue} = $curPtr_ph->{DemDebounceCounterJumpDownValue}->{content};
                        &CheckRangeSigned($class_h{DemDebounceCounterJumpDownValue},'DemDebounceCounterJumpDownValue',$className_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
                else
                {
                    $class_h{DemDebounceCounterJumpDown} = 0;
                    $class_h{DemDebounceCounterJumpDownValue} = 0;
                }
            }
            $$PtHash{Out}->{DSM_ARCTRBASECLASSES}->{$className_s} = \%class_h;
        }
    }


    ################################################################################################
    # evaluate Dem event configuration to support AR debounce methods
    my %nativeDfc2DemArDebounce_h = ();
    my %nativeDfc2DemArCtrClass_h = ();

    # there are multiple DemConfigSets in an array element, but we process only the first one (as CDG Dem)
    # loop over all DemConfigSets is also possible
    if (safeExists($PtDemHash, ['Dem', 'DemConfigSet']) &&
        (exists $$PtDemHash{Dem}->{DemConfigSet}) &&
        (exists $$PtDemHash{Dem}->{DemConfigSet}->{DemEventParameter}))
    {
        foreach my $curPtr_ph (@{$$PtDemHash{Dem}->{DemConfigSet}->{DemEventParameter}})
        {
            my $eventName_s = "";
            my $dfcName_s   = "";
            my $eventDesc_s = "";

            if (&ExistsRequiredTag($curPtr_ph,'DemEventParameter__KEY',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
            {
                $eventName_s = $curPtr_ph->{DemEventParameter__KEY}->{content};
                # dfc naming rule must match to conversion event --> dfc in dsm2autosar
                $dfcName_s = "DFC_".$eventName_s;
            }

            if (safeExists($curPtr_ph, ['DemEventDescription']))
            {
                $eventDesc_s = $curPtr_ph->{DemEventDescription}->{content};
            }

            # add to DfcFromDemEvent data structure
            $$PtHash{Out}->{DfcFromDemEvent}->{$dfcName_s}->{EventName} = $eventName_s;
            $$PtHash{Out}->{DfcFromDemEvent}->{$dfcName_s}->{EventDesc} = $eventDesc_s;

            if (safeExists($curPtr_ph, ['DemEventClass', 'DemDebounceAlgorithmClass']))
            {
                my $debMethodDem_s = '';

                if (safeExists($curPtr_ph, ['DemEventClass', 'DemDebounceAlgorithmClass','DemDebounceCounterBased']))
                {
                    $debMethodDem_s = 'DemDebounceCounterBased';

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                    'DemDebounceCounterIncrementStepSize',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterIncrementStepSize} =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterIncrementStepSize}->{content};

                        &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterIncrementStepSize},'DemDebounceCounterIncrementStepSize',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                    'DemDebounceCounterDecrementStepSize',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterDecrementStepSize} =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterDecrementStepSize}->{content};

                        &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterDecrementStepSize},'DemDebounceCounterDecrementStepSize',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                    'DemDebounceCounterFailedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterFailedThreshold} =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterFailedThreshold}->{content};

                        &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterFailedThreshold},'DemDebounceCounterFailedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                    'DemDebounceCounterPassedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterPassedThreshold} =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterPassedThreshold}->{content};

                        &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterPassedThreshold},'DemDebounceCounterPassedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                    'DemDebounceCounterJumpUp',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUp} =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterJumpUp}->{content};

                        &CheckSelection($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUp}, 'DemBool',
                                        $eventName_s,$curPtr_ph->{FileRef}, $curPtr_ph->{Module});

                        if ( $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUp} eq 'true')
                        {
                            $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUp} = 1;
                            if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                            'DemDebounceCounterJumpUpValue',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                            {
                                $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUpValue} =
                                    $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterJumpUpValue}->{content};

                                &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUpValue},'DemDebounceCounterJumpUpValue',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                        else
                        {
                            $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUp} = 0;
                            $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpUpValue} = 0;
                        }
                    }

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                    'DemDebounceCounterJumpDown',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDown} =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterJumpDown}->{content};

                        &CheckSelection($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDown}, 'DemBool',
                                        $eventName_s,$curPtr_ph->{FileRef}, $curPtr_ph->{Module});

                        if ( $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDown} eq 'true')
                        {
                            $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDown} = 1;
                            if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased},
                            'DemDebounceCounterJumpDownValue',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                            {
                                $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDownValue} =
                                    $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceCounterBased}->{DemDebounceCounterJumpDownValue}->{content};

                                &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDownValue},'DemDebounceCounterJumpDownValue',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                            }
                        }
                        else
                        {
                            $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDown} = 0;
                            $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceCounterJumpDownValue} = 0;
                        }
                    }
                }
                elsif (safeExists($curPtr_ph, ['DemEventClass', 'DemDebounceAlgorithmClass','DemDebounceTimeBase']))
                {
                    $debMethodDem_s = 'DemDebounceTimeBase';

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceTimeBase},
                    'DemDebounceTimeFailedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        my $time;
                        $time =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceTimeBase}->{DemDebounceTimeFailedThreshold}->{content};

                        if  ($time < 0.01)
                        {
                            &errorLog(
                            "In definition of $eventName_s: DemDebounceTimeFailedThreshold is smaller than 10ms \n"
                            ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                            'DSM_Gen_InvContent');
                        }
                        elsif  ($time > 327.67)
                        {
                            &errorLog(
                            "In definition of $eventName_s: DemDebounceTimeFailedThreshold is bigger than 327,67s \n"
                            ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                            'DSM_Gen_InvContent');
                        }
                        else
                        {
                            # check 10ms resolution, which means
                            # one or more digits
                            # optional decimal point
                            # optional max 2 more digits
                            if ($time !~ m/\A\d+?[.]?\d{0,2}\z/s)
                            {
                                &errorLog(
                                "In definition of $eventName_s: DemDebounceTimeFailedThreshold resolution is smaller than 10ms \n"
                                ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                                'DSM_Gen_InvContent');
                            }
                            else
                            {
                                # convert to usable calibration value
                                # pavast precalibration is in ms
                                $time *= 1000;
                                $time = int($time + 0.5);
                            }
                        }
                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceTimeFailedThreshold} = $time;
                        &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceTimeFailedThreshold},'DemDebounceTimeFailedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceTimeBase},
                    'DemDebounceTimePassedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        my $time;
                        $time =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceTimeBase}->{DemDebounceTimePassedThreshold}->{content};

                        if  ($time < 0.01)
                        {
                            &errorLog(
                            "In definition of $eventName_s: DemDebounceTimePassedThreshold is smaller than 10ms \n"
                            ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                            'DSM_Gen_InvContent');
                        }
                        elsif  ($time > 327.68)
                        {
                            &errorLog(
                            "In definition of $eventName_s: DemDebounceTimePassedThreshold is bigger than 327,68s \n"
                            ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                            'DSM_Gen_InvContent');
                        }
                        else
                        {
                            # check 10ms resolution, which means
                            # one or more digits
                            # optional decimal point
                            # optional max 2 more digits
                            if ($time !~ m/\A\d+?[.]?\d{0,2}\z/s)
                            {
                                &errorLog(
                                "In definition of $eventName_s: DemDebounceTimePassedThreshold resolution is smaller than 10ms \n"
                                ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                                'DSM_Gen_InvContent');
                            }
                            else
                            {
                                # convert to usable calibration value
                                # pavast precalibration is in ms
                                $time *= 1000;
                                $time = int($time + 0.5);
                                $time = -$time;
                            }
                        }

                        $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceTimePassedThreshold} = $time;
                        &CheckRangeSigned($$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemDebounceTimePassedThreshold},'DemDebounceTimePassedThreshold',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module});
                    }
                }
                elsif (safeExists($curPtr_ph, ['DemEventClass', 'DemDebounceAlgorithmClass','DemDebounceMonitorInternal']))
                {
                    my $useGeneralCallBack_s = 'false';
                    $debMethodDem_s = 'DemDebounceMonitorInternal';

                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceMonitorInternal}->{DemCallbackGetFDC},
                    'DemGeneralCallbackGetFDCFncUsed',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        $useGeneralCallBack_s =
                            $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceMonitorInternal}->{DemCallbackGetFDC}->{DemGeneralCallbackGetFDCFncUsed}->{content};

                        if ($useGeneralCallBack_s eq 'true')
                        {
                            # rb specific dem feature
                            $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemCallbackGetFDCFnc} = 'NULL_PTR';
                        }
                        else
                        {
                            if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceMonitorInternal}->{DemCallbackGetFDC},
                            'DemCallbackGetFDCFnc',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                            {
                                $$PtHash{Out}->{DemDeb}->{$dfcName_s}->{DemCallbackGetFDCFnc} =
                                    $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceMonitorInternal}->{DemCallbackGetFDC}->{DemCallbackGetFDCFnc}->{content};
                            }
                        }
                    }
                }
                elsif (safeExists($curPtr_ph, ['DemEventClass', 'DemDebounceAlgorithmClass','DemDebounceClassCounterBased']))
                # Non-AR extension
                {
                    my $debCtrClass_s = '';

                    $debMethodDem_s = 'DemDebounceClassCounterBased';
                    $debCtrClass_s = 'Todo';
                    if (&ExistsRequiredTag($curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceClassCounterBased},'DemDebounceCounterBasedClassRef',$eventName_s,$curPtr_ph->{FileRef},$curPtr_ph->{Module}))
                    {
                        my $debCtrClassRef_s;
                        my $ctrClassName_s = "Unknown";
                        my $debCtrClassFound_s = '0';

                        $debCtrClassRef_s = $curPtr_ph->{DemEventClass}->{DemDebounceAlgorithmClass}->{DemDebounceClassCounterBased}->{DemDebounceCounterBasedClassRef}->{content};

                        # check if reference target exists
                        foreach $ctrClassName_s (keys %{$$PtHash{Out}->{DSM_ARCTRBASECLASSES}})
                        {
                            if ($debCtrClassRef_s =~ m/\/$ctrClassName_s$/)
                            {
                                $debCtrClassFound_s = '1';
                                $debCtrClass_s = $ctrClassName_s;
                                last;
                            }
                        }

                        if ($debCtrClassFound_s eq '0')
                        {
                            &errorLog("$debCtrClassRef_s of event $eventName_s does not exist.\n",
                            $curPtr_ph->{FileRef},
                            $curPtr_ph->{Module},
                            'DSM_Gen_ReqTagMis');
                        }
                    }
                    $nativeDfc2DemArCtrClass_h{$dfcName_s} = $debCtrClass_s;
                }
                # CDG does not support DemDebounceFixLimit any longer, so we do not support it at DGS, too?
                #elsif (safeExists($curPtr_ph, ['DemEventClass', 'DemDebounceAlgorithmClass','DemDebounceFixLimit']))
                ## Non-AR extension, old name of DemDebounceClassCounterBased
                #{
                #    $debMethodDem_s = 'DemDebounceClassCounterBased';
                #}
                else
                # no or a non-valid debouncing method configured
                {
                    &errorLog(
                        "In definition of $eventName_s: DemDebounceAlgorithmClass is missing or not valid\n"
                        ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                        'DSM_Gen_ReqTagMis');
                }
                $nativeDfc2DemArDebounce_h{$dfcName_s} = $debMethodDem_s;
            }
            else
            {
                &errorLog("In definition of $eventName_s: DemDebounceAlgorithmClass is missing\n"
                    ,$curPtr_ph->{FileRef},$curPtr_ph->{Module},
                    'DSM_Gen_ReqTagMis',);
            }
        }
    }


    @HashBuf = @{$$PtHash{DSM}->{DSM_DFC}};  # extract the DFC Definitions

    foreach $name (@HashBuf )
      {
        #############################
        # check the name of the fault check definition
        if (!(exists $name->{ELEMENT_NAME}->{content}))
          {
            &errorLog("DFC definition without dfc name found",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
          }
        # remove eventuel blanks, new lines or carriage returns
        $name->{ELEMENT_NAME}->{content} =~ s/\s|\n|\r//sg;
        # copy into local var for easy access
        $ElemName = $name->{ELEMENT_NAME}->{content};
        # check the naming convention
        if(!($ElemName =~ m/^DFC_/))
          {
            &processLog("DFC definition contains element name  \"" . $ElemName ."\"  \n"
                       ."this name is incorrect. It does not start with DFC_."
                        ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_Name');
          }


        ###################################################
        # Handle debounce method
        # Check if necessary key exists
        if (!(exists $name->{DSM_DEB_METHOD} ->{content}))
          {
            &errorLog("DFC definition ".  $ElemName . " does not contain definition of debounce method",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
          }

        $buffer = $name->{DSM_DEB_METHOD} ->{content};   # get debounce method
        $buffer =~ s/\s*//sg;                        # remove whitespaces

        # check whether the debounce method is a valid name:
        if (!(exists $AllKeys{$buffer}))
          {
            &errorLog("DFC definition ".  $ElemName
                    . " does contain the debounce method $buffer which is not supported",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
          }

        # check whether the small debounce methods are supported:
        if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SUP_SMALL_DEBOUNCE}->{content} == 0)
          {
            $buffer = $ReplScaling{$buffer};
            $name->{DSM_DEB_METHOD} ->{content} = $buffer;
          }

        # check whether after the replacement the debounce method is still a valid name:
        if (!(exists $AllKeys{$buffer}))
          {
            &errorLog("DFC definition ".  $ElemName
                     ." does contain the debounce method $buffer which is not supported, after replacement",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
          }

        # check if element is defined twice
        if(exists $AllKeys{$buffer}->{$ElemName})
          {
            # element already defined, break with error message
            &errorLog("DFC definition ".  $ElemName . " is defined twice\n"
                     ."first definition in File $AllKeys{$buffer}->{$ElemName}->{FileRef}",
                     $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
          }


        # create now an entry in the associated group hash
        # shift CDG debounce methods from native group to CDG deb method group
        if (safeExists(\%nativeDfc2DemArDebounce_h, [$ElemName]))
        {
            my $debMethodDem_s = $nativeDfc2DemArDebounce_h{$ElemName};

            if ($debMethodDem_s eq 'DemDebounceCounterBased')
            {
                $DSMArCounter{$ElemName} = $name;
            }
            elsif ($debMethodDem_s eq 'DemDebounceTimeBase')
            {
                $DSMArTime{$ElemName} = $name;
            }
            elsif ($debMethodDem_s eq 'DemDebounceMonitorInternal')
            {
                $DSMArMonInternal{$ElemName} = $name;
            }
            elsif ($debMethodDem_s eq 'DemDebounceClassCounterBased')
            {
                $DSMArCtrBaseClass{$ElemName} = $name;
            }
        }
        else
        {
            $AllKeys{$buffer}->{$ElemName} = $name;
        }

        #######################################################################
        # Add debounce parameters to parameter Hash if check has predebouncing
        if (exists $DebKeys{$buffer}) # Debouncing in list of
          # of predebounced types
          {
            # check if debounce parameters are existing and not empty
            if( (!(exists $name ->{DSM_CAL_PAR})) ||
                (!(exists $name ->{DSM_CAL_PAR} ->{content})) ||
                (($name ->{DSM_CAL_PAR} ->{content}) eq ""))
              {
                &errorLog("DFC definition ".  $ElemName . " is with predebouncing but does not "
                        . "contain definition of debounce parameters",
                          $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
              }
            # Add debounce parameter to the hash with debounce parameters
            # check if debounce parameter is already existing. If already existing
            # check whether the debounce method is the same (only for same debounce methods
            # common debounce parameters are allowed). Add also the debounce type as sub hash

            # buffer the calibration parameter name and the debounce method
            $DebParName = $name->{DSM_CAL_PAR}->{content};
            # remove all white spaces
            $DebParName =~ s/\s//sg;

            # test if calibration parameter contains test values
            $TestVal = ""; # set test value to default
            $TestDefVal = ""; # set test value to default
            $TestOkVal = ""; # set test value to default
            $TestRatioVal = ""; # set test value to default

            if($DebParName =~ m/.*?\((.*?)\)/sg)
              {
                $TestVal = $1;
                if($TestVal =~ m/(\w+?),(\w+)/sg)
                  {
                    $TestDefVal = $1;
                    $TestOkVal  = $2;
                    # check if the option ratio is given
                    if($TestVal =~ m/,(\w+)/sg)
                    {
                        $TestRatioVal = $1;
                    }
                  }
                else
                  {
                    &errorLog("Debounce parameter $DebParName contains incorrect test value definition $TestVal",
                              $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                  }
              }

            # remove the test values (remove all behind opening brace including brace)
            $DebParName =~ s/\(.*//sg;

            # check if a valid parameter name remains
            if ($DebParName eq "")
            {
                &errorLog("DFC definition ".  $ElemName . " is with predebouncing but debounce parameter"
                        . "has no valid name",
                          $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
            }

            # write pure debounce parameter name back to the hash
            $name->{DSM_CAL_PAR}->{content} =  $DebParName;

            $DebMethName =  $buffer;
            # check if already existing:
            if (exists $$PtDebPar{$DebParName})
              { # debounce parameter exists already; check if same debounce method

                if(($$PtDebPar{$DebParName}->{DebMeth}) ne ($DebMethName))
                  {
                    &errorLog("DFC definition ".  $ElemName
                      ." contains calibration parameter " . $DebParName
                        . " for debounce method " . $DebMethName . ". This calibration parameter is"
                          . "used for a different debounce method in another definition. This is not allowed",
                            $name->{FileRef}, $name->{Module},'DSM_Gen_ElemDouble');
                  }
              }
            #####################################
            # handle conversion of decimal parameters and keep hexadecimal valus

            # Handle the Ok limit
            # first convert string to lower case letters (this makes search for x easier and oct needs lower case
            $TestOkVal = lc $TestOkVal;
            $TestOkVal =~ s/\s//sg;  #remove whitespace
            if($TestOkVal =~ m/(0x)/sg) # if value is in C-Hex Format, keep it without change
              {
                $TestOkVal =  oct $TestOkVal;
                $TestOkVal =  $TestOkVal * $DebScaleFactor{$DebMethName}; # correct with resolution
              }
            elsif ($TestOkVal =~ m/0*?(\d+)/sg ) # a decimal value found, remove leading 0 (octal) and convert it internal format
              {
                $TestOkVal = int ( $1 ); # number is already in physical resolution
                # physical value should be limited (infinte must be predefined with hex number!)
                if($TestOkVal > $DebRangeLimit{$DebMethName})
                  {
                    ## If the infinite debouncing is calibrated in decimal handle it
                    ## Check for infinite, if it is not infinite then limit it to maximum
                    ## debounce range else use the infinite as the default value
                    if ($TestOkVal != $DebInfLimit{$DebMethName})
                    {
                        $TestOkVal = $DebRangeLimit{$DebMethName};
                    }
                  }
              }
            else
              {
                $TestOkVal = "";
              }

            # Handle the Def limit
            # first convert string to lower case letters (this makes search for x easier and oct needs lower case
            $TestDefVal = lc $TestDefVal;
            $TestDefVal =~ s/\s//sg; #remove whitespace
            if($TestDefVal =~ m/(0x)/sg) # if value is in C-Hex Format, keep it without change
              {
                $TestDefVal =  oct $TestDefVal;
                $TestDefVal =  $TestDefVal * $DebScaleFactor{$DebMethName}; # correct with resolution
              }
            elsif ($TestDefVal =~ m/0*?(\d+)/sg ) # a decimal value found, remove leading 0 (octal) and convert it internal format
              {
                $TestDefVal = int ( $1 ); # number is already in physical resolution
                # pysical value should be limited (infinte must be predefined with hex number!)
                if($TestDefVal > $DebRangeLimit{$DebMethName})
                  {
                    ## If the infinite debouncing is calibrated in decimal handle it
                    ## Check for infinite, if it is not infinite then limit it to maximum
                    ## debounce range else use the infinite as the default value
                    if ($TestDefVal != $DebInfLimit{$DebMethName})
                    {
                        $TestDefVal = $DebRangeLimit{$DebMethName};
                    }
                  }
              }
            else
              {
                $TestDefVal = "";
              }

            #####################################
            # handle ratio
            if ($TestRatioVal ne "")
            {
                # check debounce method (must be UpDown)
                if ($DebKeys{$DebMethName} > 3)
                {
                    &errorLog("DFC definition ".  $ElemName
                      ." contains calibration parameter " . $DebParName
                        ." with reatio definition"
                          . " for debounce method " . $DebMethName
                            . " This debounce method is no Up-Down method and therefore no ratio is allowed.",
                               $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                }
                # check value (1 - 4)
                if (!$TestRatioVal =~ m/^[1234]$/)
                {
                    &errorLog("DFC definition ".  $ElemName
                      ." contains calibration parameter " . $DebParName
                        ." with invalid reatio value \"" . $TestRatioVal
                          . "\". Only values between 1 - 4 are allowed.",
                              $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                }
            }

            $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{DebMeth}= $DebMethName; # add Debounce method
            # if several dfcs contain the same debounce parameters with test values, the first found
            # containing a value will be used for the parameter
            # add test value if it not exists already  and if it is not empty
            if(!(exists $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestOkVal}))
              {
                # add only testvalues which have contents
                if($TestOkVal ne "")
                  {
                    $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestOkVal}= $TestOkVal; # add Test value if available
                  }
              }
            if(!(exists $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestDefVal}))
              {
                # add only testvalues which have contents
                if($TestDefVal ne "")
                  {
                    $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestDefVal}= $TestDefVal; # add Test value if available
                  }
              }
            # if UpDown debounce method
            if ($DebKeys{$DebMethName} < 4)
            {
                if(!(exists $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestRatioVal}))
                {
                    # add only testvalues which have contents
                    if($TestRatioVal ne "")
                    {
                        $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestRatioVal}= $TestRatioVal; # add Test value if available
                    }
                }
            }


            # add to debounce parameters the scaling definition for data specification
            $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{Scale}= $DebScaling{$DebMethName};

            # add to debounce parameters the constraint reference for data specification
            $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{CONSTR_REF}= $DebConstrRef{$DebMethName};

            # add to debounce parameters the module name
            $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{MODULE}= $name->{Module};

            # add to debounce parameters the file reference
            $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{FileRef}= $name->{FileRef};

            # add to debounce parameters the dfc name
            $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{DFC_NAME}= $name->{ELEMENT_NAME}->{content};

            # Add to list of debounced parameters, init with empty string; numbering is done later
            $$PtDeb{overview}->{$ElemName} = "";
          }
        else # debounce method not listed in DebKeys, check for senseless debounce parameter
          {
            # check if debounce parameters are existing
            if (exists $name ->{DSM_CAL_PAR} ->{content})
              {
                # clear useless debounce parameter
                $name ->{DSM_CAL_PAR} ->{content} = "";
              }
          }

        #############################################
        # check optional parameters and description

        # Default description
        if (!(exists $name->{DESC}))
        {
            $name->{DESC}->{content} = '';
        }
        # XDI creates DFC from DemEvent with empty DESC
        if (safeExists($PtHash, ['Out', 'DfcFromDemEvent', $ElemName]))
        {
            # DFC is generated from DemEvent
            my $eventDescTxt = $$PtHash{Out}->{DfcFromDemEvent}->{$ElemName}->{EventDesc};
            if ($eventDescTxt eq "")
            {
                $eventDescTxt = 'DFC generated from DemEvent '."$$PtHash{Out}->{DfcFromDemEvent}->{$ElemName}->{EventName}";
            }
            else
            {
                $eventDescTxt = 'DFC generated from DemEvent '."$$PtHash{Out}->{DfcFromDemEvent}->{$ElemName}->{EventName}".": $eventDescTxt";
            }
            $name->{DESC}->{content} = $eventDescTxt;
        }

        # MIL (optional)
        if (exists $name ->{DSM_MIL} ->{content}) # check contents only if exists
          {
            if(!($name ->{DSM_MIL} ->{content} =~ m/\A\s*[01]\s*\z/s))
              {
                &processLog("DFC definition " . $ElemName
                          . " contains incorrect MIL Attribute.  \n"
                           ."Only 0 or 1 are allowed as contents. One of this numbers must be contained.\n"
                           ."Found value: " . $name ->{DSM_MIL} ->{content} . " !"
                           ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
              }
          }

        # SAME_TEST_COND (optional)
        if (exists $name ->{DSM_SAME_TEST_COND} ->{content})
        {
            #trigger name expected, only trim for output in export file
            $name ->{DSM_SAME_TEST_COND} ->{content} = &trim($name ->{DSM_SAME_TEST_COND} ->{content});
        }

        my $resetAtInit_s='';
        my $resetAtCanc_s='';

        # RESET_AT_INIT (optional)
        if (exists $name ->{DSM_RESET_AT_INIT} ->{content}) # check contents only if exists
          {
            if(!($name ->{DSM_RESET_AT_INIT} ->{content} =~ m/\A\s*[01]\s*\z/s))
              {
                &processLog("DFC definition " . $ElemName
                          . " contains incorrect DSM_RESET_AT_INIT Attribute.  \n"
                           ."Only 0 or 1 are allowed as contents. One of this numbers must be contained. \n"
                           ."Found value: " . $name ->{DSM_RESET_AT_INIT} ->{content} . " !"
                           ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
              }
            else
              {
                $resetAtInit_s = $name ->{DSM_RESET_AT_INIT} ->{content};
              }
          }

        # RESET_AT_CANC_AFTERR (optional)
        if (exists $name ->{DSM_RESET_AT_CANC_AFTERR} ->{content}) # check contents only if exists
          {
            if(!($name ->{DSM_RESET_AT_CANC_AFTERR} ->{content} =~ m/\A\s*[01]\s*\z/s))
              {
                &processLog("DFC definition " . $ElemName
                          . " contains incorrect DSM_RESET_AT_CANC_AFTERR Attribute.  \n"
                           ."Only 0 or 1 are allowed as contents. One of this numbers must be contained. \n"
                           ."Found value: " . $name ->{DSM_RESET_AT_CANC_AFTERR} ->{content} . " !"
                           ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
              }
            else
              {
                $resetAtCanc_s = $name ->{DSM_RESET_AT_CANC_AFTERR} ->{content};
              }
          }

        ########################################################################
        # check reset at ini value against reset at cancel postdrive value
        ########################################################################
        if ($resetAtInit_s ne '')
        {
            if ($resetAtCanc_s ne '')
            {
                #both configured
                if ($resetAtInit_s != $resetAtCanc_s)
                {
                    #different values not supported
                    &processLog("DFC definition " . $ElemName
                              . " contains different values for DSM_RESET_AT_INIT and RESET_AT_CANC_AFTERR attribute.\n"
                               ,$name->{FileRef}, $name->{Module}, 'DSM_DFC_ResetInconst');
                }
            }
            else
            {
                #only reset at ini given
            }
        }
        else
        {
            if ($resetAtCanc_s ne '')
            {
                #only reset at cancel given
            }
            else
            {
                #both not given --> ok default 0 for both
            }
        }
        ########################################################################
        # check infinite heal debounce against reset at init/cancel postdrive value
        ########################################################################
        my $debouncing;
        $debouncing = $name->{DSM_DEB_METHOD} ->{content};  # get debounce method
        $debouncing =~ s/\s*//sg;                           # remove whitespaces

        if (exists $DebKeys{$debouncing})# valid debounce method ?
        {
            if (exists $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestOkVal})
            {
                $TestOkVal = $$PtDebPar{($name->{DSM_CAL_PAR}->{content})}->{TestOkVal};
                # $TestOkVal is already converted to dez
                if($TestOkVal == $DebInfLimit{$debouncing})
                {
                    #infinite heal debounce

                    # no value given default is 0
                    if ($resetAtInit_s eq "")
                    {
                        $resetAtInit_s = 0;
                    }
                    if ($resetAtCanc_s eq "")
                    {
                        $resetAtCanc_s = 0;
                    }

                    if (!( ($resetAtInit_s == 1) || ($resetAtCanc_s == 1 ) ))
                    {
                        &processLog("DFC definition " . $ElemName
                                  . " contains infinite heal debounce but no DSM_RESET_AT_INIT or RESET_AT_CANC_AFTERR attribute.\n"
                                   ,$name->{FileRef}, $name->{Module}, 'DSM_DFC_InfHealDebWOReset');
                    }
                }
            }
        }

        # ENG_SHUT_OFF (optional)
        if (exists $name ->{DSM_ENG_SHUT_OFF} ->{content}) # check contents only if exists
          {
            if(!($name ->{DSM_ENG_SHUT_OFF} ->{content} =~ m/\A\s*[01]\s*\z/s))
              {
                &processLog("DFC definition " . $ElemName
                           ." contains incorrect DSM_ENG_SHUT_OFF Attribute.\n"
                           ."Only 0 or 1 are allowed as contents. One of this numbers must be contained.\n"
                           ."Found value: " . $name ->{DSM_ENG_SHUT_OFF} ->{content} . " !"
                           ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
              }
          }

        # DSM_DEB_MULCYCL (optional)
        if (exists $name ->{DSM_DEB_MULCYCL} ->{content}) # check contents only if exists
          {
            if(!($name ->{DSM_DEB_MULCYCL} ->{content} =~ m/\A\s*[01]\s*\z/s))
              {
                &processLog("DFC definition " . $ElemName
                           ." contains incorrect DSM_DEB_MULCYCL Attribute.\n"
                           ."Only 0 or 1 are allowed as contents. One of this numbers must be contained.\n"
                           ."Found value: " . $name ->{DSM_DEB_MULCYCL} ->{content} . " !"
                           ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                ## By default zero is used
                $name ->{DSM_DEB_MULCYCL} ->{content} = 0;
              }
          }
      }

    ##############################################
    # assign numbers to debounce parameters
    # The paramters must be sorted by debounce methods. The up/down methods at the beginning
    # because they have an additional parameter for symmetrie which is not available
    # for the in a row methods
    # The methods with up/down must be also added to a list for effective
    # generating this parameters
    ##############################################
    $Count = 0;   # init with first number
    @$PtDeb{UpDwnParam} = ();
    @$PtDeb{AllDebParam} = ();

    # sort debounce parameters using the Perl programming idiom
    # "Schwartzian Transform" (e.g. http://en.wikipedia.org/wiki/Schwartzian_transform)
    # hierarchical sort after
    #     1. debounce method (sorting order is defined in %DebKeys)
    #     2. parameter name (key of the hash)
    foreach $name (map { $_->[0] }
                   sort { $a->[1] <=> $b->[1] || $a->[0] cmp $b->[0] }
                   map { [$_,$DebKeys{$PtDebPar->{$_}->{DebMeth}}] } keys  %$PtDebPar)
    {
      $$PtDebPar{$name}->{NUM} = $Count;
      $Count ++;
      #push to the list of all paramters, to keep sorting for later loops
      push @{$$PtDeb{AllDebParam}}, $name;

      # PROCOL SHIFTVIEW for DDRC_DurDeb
      my $tmpMod = &trim($$PtDebPar{$name}->{MODULE});  # name of the module which should own the label
      $$PtHash{Out}->{ProCol}->{DDRCList}->{$tmpMod}->{$name} = $$PtDebPar{$name}->{FileRef};

      if (($DebKeys{ $$PtDebPar{$name}->{DebMeth}}) < 4)
        {
          # Add to list of debounced parameters, init with empty string; numbering is done later
          push @{$$PtDeb{UpDwnParam}}, $name;

          # PROCOL SHIFTVIEW for DDRC_RatDeb
          $$PtHash{Out}->{ProCol}->{DDRCUDList}->{$tmpMod}->{$name} = $$PtDebPar{$name}->{FileRef};
        }

      undef $tmpMod;  # no more required

      if(!(exists $$PtDebPar{$name}->{TestDefVal}))
        {
          # add default testvalues
          $$PtDebPar{$name}->{TestDefVal}= "50"; # add default Test value
        }

      if(!(exists $$PtDebPar{$name}->{TestOkVal}))
        {
          # add default testvalues
          $$PtDebPar{$name}->{TestOkVal}= "50"; # add default Test value
        }
      # if UpDown debounce method
      if (($DebKeys{ $$PtDebPar{$name}->{DebMeth}}) < 4)
      {
          if(!(exists $$PtDebPar{$name}->{TestRatioVal}))
          {
              # add default testvalues
              $$PtDebPar{$name}->{TestRatioVal}= $$PtHash{Out}->{DEF_PARAMETER_VALUE}->{DDRC_RatDeb}->{Def_Value}; # add thevalue processed from the default tag
          }
      }
    }

    # check for unused feature up-down debouncing
    if (not defined (@$PtDeb{UpDwnParam}) )
      {
        # param 'Unused' added, to ensure that at least one RatDeb-Parameter exists
        # DebOk and DefDef parameters will not be created for this element
        push @{$$PtDeb{UpDwnParam}}, 'Unused';

        # add default testvalues, only Ratio value will be used
        $$PtDebPar{'Unused'}->{TestRatioVal}= $$PtHash{Out}->{DEF_PARAMETER_VALUE}->{DDRC_RatDeb}->{Def_Value}; # add thevalue processed from the default tag
      }


##############################################
# do the numbering with respect to the group assignment
##############################################
# Numbering sequence is defined by the order of hashes in the list for the first loop

# init list
$$PtDeb{List_Param}= ();

# sorted lists AR debounced DFCs to map the corresponding param sets
@{$$PtHash{Out}->{DSM_ARTIME_MAP_PARAMSET}} =();
@{$$PtHash{Out}->{DSM_ARCOUNTER_MAP_PARAMSET}} =();
@{$$PtHash{Out}->{DSM_ARCTRBASECLASS_MAP_PARAMSET}} =();
@{$$PtHash{Out}->{DSM_ARMONINTERNAL_MAP_PARAMSET}} =();

# sorted lists CTRBASECLASS DFCs to map the corresponding class
@{$$PtHash{Out}->{DSM_ARCTRBASECLASS_MAP_CTRCLASS}} =();
@{$$PtHash{Out}->{DSM_ARCTRBASECLASS_MAP_CTRCLASSNAME}} =();

foreach  $group (@NumberingSequence)
{
    # order numbers within each group by alphabetical order
    foreach $name (sort keys %{$group} )
    {
        # Assign the number from the counter to this instance into the global hash
        # first get element name of global hash
        $name2 = $$group{$name};
        # test only: conf_process::Log(  $name2);
        $name2->{OrderNumber} = $$CtElements;


        ##################################################################
        # check existence of the element count, if existing test correct contents
        if (exists  $name2 ->{DSM_ELEMENT_COUNT}->{content})
        {

            #Even though the function is passed with the error text,the error is genrated only in the case of invalid input
            &ValidateIntIp("In the DFC definition of ".$name2 ->{ELEMENT_NAME}->{content}.",the configuration tag DSM_ELEMENT_COUNT \n"
                           ."which expects integer value is configured with a non integer value : ".$name2 ->{DSM_ELEMENT_COUNT}->{content}.".\n"
                           ,\$name2 ->{DSM_ELEMENT_COUNT}->{content},$name2 ->{'FileRef'},$name2 ->{'Module'});


            # check whether the element count is a valid number
            if($name2 ->{DSM_ELEMENT_COUNT}->{content} =~ m/\A\s*[1-9][0-9]??\s*\z/s)
            {
                # element count is valid number
                # buffer the defined number of elements
                $Count = $name2 ->{DSM_ELEMENT_COUNT}->{content};
            }
            else
            {
                &processLog("DFC definition " . $name2->{ELEMENT_NAME}->{content}
                           ." contains incorrect DSM_ELEMENT_COUNT definition. \n"
                           ."Only values between 1 and 99 without leading 0 are allowed. \n"
                           ."If definition is present a number must be provided. \n"
                           ."Found value: " . $name2 ->{DSM_ELEMENT_COUNT} ->{content}
                           ." default set to 1!"
                           ,$name2->{FileRef}, $name2->{Module}, 'DSM_Gen_InvContent');

                # if no element count is defined set default to 1
                $name2->{DSM_ELEMENT_COUNT}->{content} = 1;
            }
        }
        else
        {
            # if no element count is defined set default to 1
            $name2->{DSM_ELEMENT_COUNT}->{content} = 1;
        }

        # ensure minimum size of one element
        $Count = $name2->{DSM_ELEMENT_COUNT}->{content};
        if( $Count < 1)
        {
            $Count = 1;
        }
        # buffer name of related element (better overview):
        $buffer = $name2->{ELEMENT_NAME}->{content};


        # check if checkname is defined twice
        if(exists $$PtHash{Out}->{DFCbyName}->{$buffer} )
        {
            &errorLog("DSM_DFC definition defines DFC $buffer twice\n"
                    . "first definition in File  "
                    . "$$PtHash{Out}->{DFCbyName}->{$buffer}->{ElemRef}->{FileRef}",
                      $name2->{FileRef}, $name2->{Module}, 'DSM_Gen_ElemDouble');
        }

        # Add an hash branch with reference by name
        $$PtHash{Out}->{DFCbyName}->{$buffer}->{DSM_ELEMENT_COUNT}=  $$CtElements;
        $$PtHash{Out}->{DFCbyName}->{$buffer}->{ElemRef}=  $name2;

        # Add also to a branch with a element for all inhibit sources
        $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_ELEMENT_COUNT}=  $$CtElements;
        $$PtHash{Out}->{InhSources}->{$buffer}->{ElemCnt}=  $Count;
        @$PtHash{Out}->{InhSources}->{$buffer}->{DSM_FID} = ();
        @{$$PtHash{Out}->{InhSources}->{$buffer}->{DSM_FID_DSMTOOL}} = ();
        @{$$PtHash{Out}->{InhSources}->{$buffer}->{DSM_FID}} = ();
        $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_TYP} = "DFC";
        $$PtHash{Out}->{InhSources}->{$buffer}->{MODUL}=  $name2->{Module};
        $$PtHash{Out}->{InhSources}->{$buffer}->{FILE_NAME}=  $name2->{FileRef};

        $deb_type = $name2->{DSM_DEB_METHOD}->{content};
        $deb_type =~ s/\s*//sg;                        # remove whitespaces
        $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_DEB_METHOD}= $deb_type;

        $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_DEB_METHOD_VALUE} = $DebMul{$deb_type};
        if (exists $name2 ->{DSM_DEB_MULCYCL}->{content})
        {
            $mul_sup = $name2->{DSM_DEB_MULCYCL}->{content};
            $mul_sup =~ s/\s*//sg;                        # remove whitespaces
            $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_DEB_MULCYCL} = $mul_sup;
        }
        else
        {
            $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_DEB_MULCYCL} = 0;
        }

        # add elements to debounce list if element name exists in debounced list
        if(exists $$PtDeb{overview}->{$buffer})
        {
            for ($loop = 0; $loop < $Count; $loop ++)
            {
                # Add reference number of Debounce parameter to list
                # Get debounce parameter name
                $buffer2= $name2->{DSM_CAL_PAR}->{content};
                # Get number of this parameter
                $buffer2 =((        $$PtDebPar{$buffer2}->{NUM} ));
                push @{$$PtDeb{List_Param}}, $buffer2 . " /* assigned check $buffer */";
            }
        }

        # calculate number of next element
        $$CtElements += $Count;
        #test:  conf_process::Log($name .  " nummer: $$CtElements  inkrement: $Count \n");         # Testausgabe

        # insert AR debounced Dfcs into appropriate mapping table
        my $paramSetSymbol = $buffer;
        $paramSetSymbol =~ s/^\DFC_//; # delete leading 'DFC_'
        $paramSetSymbol = uc('DEM_DEBPARAM_IDX_'.$paramSetSymbol);

        if (safeExists(\%DSMArTime, [$buffer]))
        {
            push (@{$$PtHash{Out}->{DSM_ARTIME_MAP_PARAMSET}}, $paramSetSymbol);
        }
        elsif (safeExists(\%DSMArCounter, [$buffer]))
        {
            push (@{$$PtHash{Out}->{DSM_ARCOUNTER_MAP_PARAMSET}}, $paramSetSymbol);
        }
        elsif (safeExists(\%DSMArCtrBaseClass, [$buffer]))
        {
            push (@{$$PtHash{Out}->{DSM_ARCTRBASECLASS_MAP_PARAMSET}}, $paramSetSymbol);
            # add mapping entry for class mechanism
            push (@{$$PtHash{Out}->{DSM_ARCTRBASECLASS_MAP_CTRCLASS}},  $$PtHash{Out}->{DSM_ARCTRBASECLASSES}->{($nativeDfc2DemArCtrClass_h{$buffer})}->{idxNum} );
            push (@{$$PtHash{Out}->{DSM_ARCTRBASECLASS_MAP_CTRCLASSNAME}}, $nativeDfc2DemArCtrClass_h{$buffer});
        }
        elsif (safeExists(\%DSMArMonInternal, [$buffer]))
        {
            push (@{$$PtHash{Out}->{DSM_ARMONINTERNAL_MAP_PARAMSET}}, $paramSetSymbol);
        }

    }
    push @$ctBorder,  $$CtElements;  # add border count to list
}

# add dfc maximum +1 to hash
$$PtHash{Out}->{counters}->{ALL_DFC} = $$CtElements;

# Abort make if more than 4095(excluding DFC_Unused which is ID 0) elements are configured since the
# current version does not support more than 4095. (Only lower 12 bits of DFC ID used for sequencing
# and the upper bits used for debounce method encoding. So, maximum ID that can be assigned is 4095.
# Considering that $$PtHash{Out}->{counters}->{ALL_DFC} corresponds to 1 more than the last ID of the
# DFC, the check is done by comparing against 4096.)

if($$PtHash{Out}->{counters}->{ALL_DFC} > 4096)
{
    &errorLog("Currently configured number of DFC elements in the project is " .
              ($$PtHash{Out}->{counters}->{ALL_DFC} - 1) . ". However more than 4095 DFCs "
              . "are not supported by the DSM." ,"","","DSM_Gen_FeatureNotSupported");
}


##############################################
# Add numbers of signal qualities
##############################################
# loop sorted by the element names

if (defined($$PtHash{DSM}->{DSM_DSQ}))
{

   foreach $name (sort {${a}->{ELEMENT_NAME}->{content}
                  cmp
                  ${b}->{ELEMENT_NAME}->{content}}
                @{$$PtHash{DSM}->{DSM_DSQ}} )
   {

     #############################
     # check the name of the signal quality definition
     if (!(exists $name->{ELEMENT_NAME}->{content}))
       {
         &errorLog("DSQ definition without dsq name found",
                   $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
       }
     # remove eventuel blanks
     $name->{ELEMENT_NAME}->{content} =~ s/ //sg;
     # copy into local var for easy access
     $ElemName = $name->{ELEMENT_NAME}->{content};
     # check the naming convention
     if(!($ElemName =~ m/^DSQ_/))
       {
         &processLog("DSQ definition contains element name  \"" . $ElemName ."\"  \n"
                    ."this name is incorrect. It does not start with DSQ_."
                    ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_Name');
       }

     # write number into the global hash
     $name ->{OrderNumber} = $$CtElements;

     # check existence of the element count
     if (exists  $name ->{DSM_ELEMENT_COUNT}->{content})
       {

        #Even though the function is passed with the error text,the error is genrated only in the case of invalid input
        &ValidateIntIp("In the DSQ definition of ".$name->{'ELEMENT_NAME'}->{content}.",the configuration tag DSM_ELEMENT_COUNT \n"
                        ."which expects integer value is configured with a non integer value : ".$name->{DSM_ELEMENT_COUNT}->{'content'}.".\n"
                        ,\$name->{DSM_ELEMENT_COUNT}->{content},$name->{'FileRef'},$name->{'Module'});


         # check whether the element count is a valid number
         if($name ->{DSM_ELEMENT_COUNT} ->{content} =~ m/\A\s*[1-9][0-9]??\s*\z/s)
           { # element count is valid number
             # buffer the defined number of elements
             $Count = $name ->{DSM_ELEMENT_COUNT}->{content};
           }
         else
           {

             &processLog("DSQ definition " . $ElemName
                       . " contains incorrect DSM_ELEMENT_COUNT definition. \n"
                        ."Only values between 1 and 99 without leading 0 are allowed. \n"
                        ."If definition is present a number must be provided \n"
                        ."Found value: " . $name ->{DSM_ELEMENT_COUNT} ->{content}
                        ." default set to 1!"
                        ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
             $Count = 1;;
           }

       }
     else
       {
         # if no element count is defined set default to 1
         $Count = 1;;
       }

     # ensure a minimum count of 1
     if( $Count < 1)
       {
         $Count = 1;
       }

     # Add also to a branch with a element for all inhibit sources
     $buffer = $name ->{ELEMENT_NAME}->{content};

     # check if signal quality is defined twice
     if(exists $$PtHash{Out}->{InhSources}->{$buffer} )
     {
         &errorLog("DSM_DSQ definition defines DSQ $buffer twice",
                   $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
     }



     $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_ELEMENT_COUNT}=  $$CtElements;
     $$PtHash{Out}->{InhSources}->{$buffer}->{ElemCnt}=  $Count;
     @$PtHash{Out}->{InhSources}->{$buffer}->{DSM_FID} = ();
     @{$$PtHash{Out}->{InhSources}->{$buffer}->{DSM_FID_DSMTOOL}} = ();
     @{$$PtHash{Out}->{InhSources}->{$buffer}->{DSM_FID}} = ();
     $$PtHash{Out}->{InhSources}->{$buffer}->{DSM_TYP} = "DSQ";
     $$PtHash{Out}->{InhSources}->{$buffer}->{MODUL}=  $name ->{Module};
     $$PtHash{Out}->{InhSources}->{$buffer}->{FILE_NAME}=  $name->{FileRef};


      # Add an hash branch with reference by name
      $$PtHash{Out}->{DSQbyName}->{$buffer}->{ElemRef}=  $name;

     $$CtElements += $Count;
   }
}
# add dsq maximum +1 to hash
$$PtHash{Out}->{counters}->{ALL_DSQ} = $$CtElements;

####################################################################################################
# creation of elements data strucutre
####################################################################################################
foreach my $element (keys %{$$PtHash{Out}->{InhSources}})
{
    my $elemCnt   = $$PtHash{Out}->{InhSources}->{$element}->{ElemCnt};
    my $file_Name = $$PtHash{Out}->{InhSources}->{$element}->{FILE_NAME};
    my $mod_Name  = $$PtHash{Out}->{InhSources}->{$element}->{MODUL};

    if ($elemCnt > 1)
    {
        my $nameList;
        for (my $i = 0; $i < $elemCnt; $i++)
        {
          my $elemName = $element . "_" . $i;
          if(exists $$PtHash{Out}->{Elements}->{$elemName})
           {
             # element already defined, break with error message
             &errorLog("DFC definition of array ".  $element .  " is doubly defined "
                . "or an element of name $elemName is already defined",
                $file_Name, $mod_Name, 'DSM_Gen_ElemDouble');
           }

          #add name to the hash of existing elements
          $$PtHash{Out}->{Elements}->{$elemName}->{ElemCnt} = $elemCnt;
          $$PtHash{Out}->{Elements}->{$elemName}->{ProvidedBy} = [];
          $$PtHash{Out}->{Elements}->{$elemName}->{DSM_TYP} = $$PtHash{Out}->{InhSources}->{$element}->{DSM_TYP};
          $nameList .= "," . $elemName;
        }
        $nameList =~ s/^,//s; # remove first comma
        $$PtHash{Out}->{Subs}->{Arrays}->{$element} = $nameList;
    }
    else
    {
        # check if element is defined twice
        if(exists $$PtHash{Out}->{Elements}->{$element})
          {
            # element already defined, break with error message
            &errorLog("DFC definition ".  $element .  " is doubly defined "
               . "or an array of same name without index is already defined",
               $file_Name, $mod_Name, 'DSM_Gen_ElemDouble');
          }

        #add name to the hash of existing elements
        $$PtHash{Out}->{Elements}->{$element}->{ElemCnt} = $elemCnt;
        $$PtHash{Out}->{Elements}->{$element}->{ProvidedBy} = [];
        $$PtHash{Out}->{Elements}->{$element}->{DSM_TYP} = $$PtHash{Out}->{InhSources}->{$element}->{DSM_TYP};
        # map references to the first element of an array to the real existing one
        $$PtHash{Out}->{Subs}->{Arrays}->{$element."_0"} = $element;
    }
 }


######################################################################################################
# Numbering of legacy fault paths, checking the reference to
# fault checks and assign the fault check numbers
#######################################################################################################
# set numbering reference to 0
$Count = 0;

foreach $name (sort
               {
                 uc(${a}->{ELEMENT_NAME}->{content})
               cmp
                 uc(${b}->{ELEMENT_NAME}->{content})
                }
                @{$$PtHash{DSM}->{DSM_DFP}} )
    {

      #############################
      # check the name of the DFP definition
      if (!(exists $name->{ELEMENT_NAME}->{content}))
        {
          &errorLog("DFP definition without DFP name found",
                    $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
        }
      # remove blanks, new lines or carriage returns
      $name->{ELEMENT_NAME}->{content} =~ s/\s|\n|\r//sg;
      # copy into local var for easy access
      $ElemName = $name->{ELEMENT_NAME}->{content};
      # check the naming convention and name length
      if(!($ElemName =~ m/^DFP_/))
        {
          &processLog("Legacy DFP definition contains element name  \""
                     . $ElemName ."\"  \n"
                     ."this name is incorrect. It does not start with DFP_."
                     ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_Name');
        }

      #  create hash sub element which will contain the lists of dfcs (indexes) belonging to this DFP
      $name->{RefList} = "";


      ############## check for double definition ############################################
      # Add also to a branch with a element for all inhibit sources
      $buffer = $name ->{ELEMENT_NAME}->{content};

      # check if dfp is defined twice
      if(exists $$PtHash{Out}->{ALL_DFP}->{$buffer} )
      {
          &errorLog("DSM_DFP definition defines DFP $buffer twice",
                    $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
      }
      $$PtHash{Out}->{ALL_DFP}->{$buffer} =  {}; # add to a hash with name as key
      $$PtHash{Out}->{ALL_DFP}->{$buffer}->{FileRef} = $name->{FileRef};
      $$PtHash{Out}->{ALL_DFP}->{$buffer}->{Module} = $name->{Module};


      my $dfpName = &trim($name ->{ELEMENT_NAME}->{content});
      ####################### patch to allow dfp s as inhibit source also ##################
      @$PtHash{Out}->{Subs}->{DFPbyDFC}->{$dfpName} = "";

      # Assign number to legacy fault path
      $name->{LegNum} = $Count;
      $Count ++;

      foreach $name2  (@LegacyTypes)
        {
          if (exists   $name ->{$name2})
            {
              # For this fault type a reference is existing
              # get the assigned dfc name
              $buffer = $name ->{$name2}->{content};

              #add the DFC to ALL_DFP
              $$PtHash{Out}->{ALL_DFP}->{$name->{ELEMENT_NAME}->{content}}->{$name2} = $buffer;

              if ($buffer =~ m/(\w*)\[(\w*)\]/sg)
                {
                    $buffer3 = $1;              # dfc name
                    $buffer4 = $2;              # element index
                }
              else
                {
                    $buffer3 = $buffer;         # dfc name
                    $buffer4 = 0;               # default value for element index
                }
              # check where this data is used !!!
              @$PtHash{Out}->{Subs}->{DFPbyDFC}->{$name->{ELEMENT_NAME}->{content}} .= ("," .$buffer);

              # check if this refered dfc exists otherwise break with fault message
              if (! (exists  $$PtHash{Out}->{DFCbyName}->{$buffer3} ))
                {
                  &errorLog("Fault check $buffer not declared, used within definition of legacy path " . $name ->{ELEMENT_NAME}->{content},
                            $name->{FileRef}, $name->{Module}, 'DSM_DFP_DFC');
                };
              # check whether element count within defined range
              if ($buffer4+1 > $$PtHash{Out}->{DFCbyName}->{$buffer3}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content})
                {
                  &errorLog("Index $buffer4 exceeds range of fault checks in $buffer3, used within definition of legacy path " . $name ->{ELEMENT_NAME}->{content},
                            $name->{FileRef}, $name->{Module}, 'DSM_DFP_DFC');
                }
              # after existence is checked simply add the number from the hash
              $name->{RefList} .=
                $$PtHash{Out}->{DFCbyName}->{$buffer3}->{DSM_ELEMENT_COUNT} + $buffer4 . ", " ;
            }
          else
            {
              # no reference is existing, add "null index"
              $name->{RefList} .=  "0 ," ;
            }
          @$PtHash{Out}->{Subs}->{DFPbyDFC}->{$name->{ELEMENT_NAME}->{content}} =~ s/^,//s; # remove first comma
        }

      ####################### process sum fault paths ######################################
      if (exists $name->{DSM_DFP_SUM})
      {
          my @singleDFPs;
          foreach my $dsmDFPSum (@{$name->{DSM_DFP_SUM}})
          {
            my $dfp = &trim($dsmDFPSum->{content});
            if (   $dfp ne ''
                && $dfp ne "DFP_AAA"
                && $dfp ne "DFP_ZZZ"
                && $dfp ne $dfpName
               )
            {
                push @singleDFPs, $dfp;
            }
          }
          if (@singleDFPs > 0)
          {
              @$PtHash{Out}->{Subs}->{SumFaultPathDFP}->{$dfpName} = \@singleDFPs;
          }
      }
      #reference to a VDFC
      #if a VDFC is given, it will be checked if the VDFC contains the same DFCs than the sum fault paths
      if (exists $name->{DSM_DFP_SUM_VDFC_REF})
      {
          $$PtHash{Out}->{ALL_DFP}->{$name->{ELEMENT_NAME}->{content}}->{CorrespondingVDFC} =
                &trim($name->{DSM_DFP_SUM_VDFC_REF}->{content});
      }
    }
# add dfp maximum +1 to hash
$$PtHash{Out}->{counters}->{ALL_DFP} = $Count;

################################################################################
# Check if a DFC is assigned to more than one DFP(-Type)
################################################################################
#collect DFC->DFP relation
my %dfcDfp_h = ();
foreach my $dfp_s (sort keys %{$$PtHash{Out}->{ALL_DFP}})
{
    foreach my $type_s (@LegacyTypes)
    {
        if (exists $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{$type_s})
        {
            my %dfp_h = ('DFP'  => $dfp_s,
                         'TYPE' => $type_s);
            push @{$dfcDfp_h{$$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{$type_s}}}, \%dfp_h;
        }
    }
}
#check if a DFC is assigned to more than one DFP(-Type)
foreach my $dfc_s (sort keys %dfcDfp_h)
{
    if (@{$dfcDfp_h{$dfc_s}} > 1)
    {
        my $log_s = "$dfc_s is assigned to the following DFPs:\n";
        foreach my $dfp_ph (@{$dfcDfp_h{$dfc_s}})
        {
            my $dfp_s = $dfp_ph->{DFP};
            $log_s .= "   DFP: $dfp_s   Type: $dfp_ph->{TYPE}   Module: $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{Module}   FileRef: $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{FileRef}\n";
        }
        $log_s .= "It is critical to assign a DFC to more than one DFP if the diagnosis result is reported via the DFP interface, because both DFPs will write to the same DFC.";
        &processLog($log_s,
                    $$PtHash{Out}->{ALL_DFP}->{$dfcDfp_h{$dfc_s}->[0]->{DFP}}->{FileRef},
                    $$PtHash{Out}->{ALL_DFP}->{$dfcDfp_h{$dfc_s}->[0]->{DFP}}->{Module},
                    'DSM_DFP_DFCMulti');
    }
}

################################################################################
# Process sum fault paths
# - resolve hierarchic sum fault paths
# - create DFC based replacement rules
################################################################################

#check if single faults exists
foreach my $sumDFP (keys %{$$PtHash{Out}->{Subs}->{SumFaultPathDFP}})
{
    $$PtHash{Out}->{Subs}->{ApprovedSumFaultPathDFP}->{$sumDFP} = ();
    foreach my $singleDFP (@{$$PtHash{Out}->{Subs}->{SumFaultPathDFP}->{$sumDFP}})
    {
        if (exists $$PtHash{Out}->{ALL_DFP}->{$singleDFP})
        {
            push @{$$PtHash{Out}->{Subs}->{ApprovedSumFaultPathDFP}->{$sumDFP}}, $singleDFP;
        }
        else
        {
            &processLog("Single fault " . $singleDFP . " of sum fault path " . $sumDFP . " does not exists.\n"
                      . "It will be ignored in the inhibit relations."
                       ,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_Repl_SumFaultUnresSingleFault');
        }
    }
}

$$PtHash{Out}->{Subs}->{SumFaultPathDFC} = {};
foreach my $sumDFP (keys %{$$PtHash{Out}->{Subs}->{ApprovedSumFaultPathDFP}})
{
    #resolve hierarchic sum fault paths
    my @sumDFP_a = ($sumDFP);
    my @replaceDFP = expandRecursive(\@sumDFP_a, $$PtHash{Out}->{Subs}->{ApprovedSumFaultPathDFP});

    #create DFC based replacement list
    my @replaceDFC_a;
    foreach my $dfp (@replaceDFP)
    {
        my $dfcs = &replaceDFP($dfp);
        my @dfc_a = split /,/, $dfcs;
        @replaceDFC_a = (@replaceDFC_a, @dfc_a);
    }

    #MAX-DFC of the sum DFP will be replaced in inhibit relations by the single DFCs
    if (exists $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_MAX})
    {
        my $dfcMax_s = $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_MAX};
        $$PtHash{Out}->{Subs}->{SumFaultPathDFC}->{$dfcMax_s} = \@replaceDFC_a;
        #check for array index, which is not supported
        if ($dfcMax_s =~ m/\[.*?\]/)
        {
            &errorLog("Sum fault path $sumDFP has assinged Max-DFC $dfcMax_s with array index.\n"
                    . "Array Index for sum faults are not supported!"
                     ,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_DFP_DFCArray');
        }
    }
    else
    {
        &processLog("Sum fault path " . $sumDFP . " has no assinged Max-DFC.\n"
                  . "No error can be reported for this sum fault path!"
                   ,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_Repl_SumFaultDFC');
    }

    #MIN-,SIG-,NPL-DFC of the sum DFP will be removed in inhibit relations (replacement with "")
    if (exists $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_MIN})
    {
        $$PtHash{Out}->{Subs}->{SumFaultPathDFC}->{$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_MIN}} = [];
        &processLog("Sum fault path " . $sumDFP . " has an assinged Min-DFC " . $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_MIN} . ".\n"
                  . "This is not necessary, because faults will be only reported for the Max-DFC."
                   ,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_Repl_SumFaultDFC');
    }
    if (exists $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_SIG})
    {
        $$PtHash{Out}->{Subs}->{SumFaultPathDFC}->{$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_SIG}} = [];
        &processLog("Sum fault path " . $sumDFP . " has an assinged Sig-DFC " . $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_SIG} . ".\n"
                  . "This is not necessary, because faults will be only reported for the Max-DFC."
                   ,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_Repl_SumFaultDFC');
    }
    if (exists $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_NPL})
    {
        $$PtHash{Out}->{Subs}->{SumFaultPathDFC}->{$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_NPL}} = [];
        &processLog("Sum fault path " . $sumDFP . " has an assinged Npl-DFC " . $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_NPL} . ".\n"
                  . "This is not necessary, because faults will be only reported for the Max-DFC."
                   ,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_Repl_SumFaultDFC');
    }
}

################################################################################
# Handle spare inhibits definitions
# Add the number of spares to each inhibit source
################################################################################
my $glbSpare_s = 2; # init global value with a default value of 2
if (exists  $$PtHash{DSM}->{DSM_SPARE_FID})
{
    foreach $name (@{$$PtHash{DSM}->{DSM_SPARE_FID}} )
    {
        #############################
        # check the FID name
        if (!(exists $name->{ELEMENT_NAME}->{content}))
        {

            &errorLog("DSM_SPARE_FID definition without ELEMENT_NAME name found",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
        }
        # remove eventuel blanks
        $name->{ELEMENT_NAME}->{content} = &trim($name->{ELEMENT_NAME}->{content});
        # copy into local var for easy access
        $ElemName = $name->{ELEMENT_NAME}->{content};
        my $split_name = $ElemName ;
        my $Index;
        my $spare_count;
        $split_name =~/^(\w+)(.*)/;
        $split_name  = $1;
        my $split_index = $2;
        $split_index = &trim($split_index);
        # check if refered DFC or DSQ name exists or global definition is found
        if((!(exists   $$PtHash{Out}->{InhSources}->{$split_name})) && ($split_name ne "GLOBAL") )
        {
            &processLog("DSM_SPARE_FID definition contains element name  \"" . $ElemName ."\"  \n"
            ."This name is incorrect. Only existing DSQ or DFC definitions or GLOBAL may be referred."
            ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
        }
        else
        {   # check if the proper reference to the array index is given for DFC or DSQ array
            if( ($split_index !~ /^\[\s*(\d+)\s*\]$/) && ($split_index ne '') )
            {
                &processLog("DSM_SPARE_FID definition for the element  \"" . $ElemName ."\"  \n"
                ."contains the array index as $split_index which is invalid."
                ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
            }
            else
            {
                if($split_index ne '')
                {
                    $Index = $1;
                }

                if(($split_index ne '') && ($Index >= $$PtHash{Out}->{InhSources}->{$split_name}->{ElemCnt}))
                {
                    &processLog("In the DSM_SPARE_FID definition for the inhibit source  \"" . $ElemName ."\"  \n"
                    ."the referred array index is invalid."
                    ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                }
                else
                {
                    if (exists  $name ->{DSM_SPARE_COUNT}->{content})
                    {
                        # fetch spare count into buffer
                        $spare_count =  $name ->{DSM_SPARE_COUNT}->{content};
                        $spare_count = &trim($spare_count);
                        # check whether $buffer contains number in the allowed range
                        if( ($spare_count !~/\D/) && ($spare_count <= 255) && ($spare_count >= 0) )
                        {
                            if($split_name eq "GLOBAL")
                            {
                                $glbSpare_s = $spare_count;  # rememeber the global value
                            }
                            else
                            { # not a global number
                                # spare count is valid number, add it to inhibit sources
                                # check if there is a request to add spare count for the perticular element of the DFC/DSQ array
                                if($split_index ne '')
                                {
                                    # add spare count to the perticular element of the DFC/DSQ array
                                    $$PtHash{Out}->{Spare_Array}->{$split_name."_".$Index}->{NumSpare} = $spare_count;
                                }
                                else
                                {
                                    # check whether given DFC/DSQ name is an DFC/DSQ array or single element
                                    if($$PtHash{Out}->{InhSources}->{$split_name}->{ElemCnt} == 1)
                                    {
                                        $$PtHash{Out}->{Spare_Array}->{$split_name}->{NumSpare} = $spare_count;
                                    }
                                    else
                                    {
                                        for (my $Elem_Count1=0; $Elem_Count1 < $$PtHash{Out}->{InhSources}->{$split_name}->{ElemCnt}; $Elem_Count1++)
                                        {
                                            #if spare count already assigned for ay perticular element of DFC/DSQ array then do not reassign it
                                            if(!(exists   $$PtHash{Out}->{Spare_Array}->{$split_name."_".$Elem_Count1}->{NumSpare}))
                                            {
                                                $$PtHash{Out}->{Spare_Array}->{$split_name."_".$Elem_Count1}->{NumSpare} = $spare_count;
                                            }
                                        }
                                    }
                                 }
                            }
                        }
                        else
                        {
                            &errorLog("DSM_SPARE_FID definition with incorrect DSM_SPARE_COUNT found,\n"
                            ."only values from 0 to 255 are allowed",
                            $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                        }
                    }
                    else
                    {
                        &errorLog("DSM_SPARE_FID definition without DSM_SPARE_COUNT found",
                        $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
                    }
                }
            }
        }
        # end for all spare definitions
    }
}
# now init all not existing spare definitions with the global value
$$PtHash{Out}->{Spare_Array}->{GLOBAL}->{NumSpare} = $glbSpare_s;

################################################################################
# Handle common DFC definitions (add them to the subs list)
################################################################################

if (exists  $$PtHash{DSM}->{DSM_COMMONDFC})
  {
    foreach $name (@{$$PtHash{DSM}->{DSM_COMMONDFC}} )
      {
        #############################
        # check the name of the common dfc definition
        if (!(exists $name->{ELEMENT_NAME}->{content}))
          {
            &errorLog("DSM_CommonDFC definition without ELEMENT_NAME name found",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
          }
        # remove eventuel blanks
        $name->{ELEMENT_NAME}->{content} =~ s/ //sg;
        # copy into local var for easy access
        $ElemName = $name->{ELEMENT_NAME}->{content};
        # check the naming convention (naming can bee according DSQ or DFC or DFP conventions)
        if (   (!($ElemName =~ m/^DSQ_/))
            && (!($ElemName =~ m/^DFC_/))
            && (!($ElemName =~ m/^DFP_/))
           )
          {
            &processLog("DSM_CommonDFC definition contains element name  \"" . $ElemName ."\"  \n"
                       ."this name is incorrect. It does not start with DSQ_ or DFC_ or DFP_."
                       ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_Name');
          }
        # check existence of alias information
        if (exists  $name ->{DSM_REPRESENTS}->{content})
          {
            # fetch alias information into buffer
            $buffer =  $name ->{DSM_REPRESENTS}->{content};
            $buffer =~ s/\s//sg;  #remove whitespace
            # prepare split of list by replacing the comma within the options by different separator
            $buffer = &prepareInhibitLim($buffer, $ElemName, $name->{FileRef}, $name->{Module}); #replace comma within () by ::
            $buffer =~ s/\s//sg;  #remove whitespace again (maybe generated by line above)

            # split list and check list elements it they are existing DSQ, DFC definitions
            @ListBuf = split /,/, $buffer;
            $buffer2 = "";
            foreach $name2 (@ListBuf)
              {
                # isolate the name part (for check of existence the attributes are disturbing)
                my $repName_s;
                my $index_s;
                my $limit_s;
                my $category_s;
                &splitInhibit($name2,\$repName_s,\$index_s,\$limit_s,\$category_s);
                # check existence of replacement value
                if($repName_s ne "") # handle only if not empty
                  {
                    if(exists  $$PtHash{Out}->{InhSources}->{$repName_s})
                    {
                        #category not allowed in input
                        if ($category_s ne '')
                        {
                            &errorLog("DSM_CommonDFC definition \"" . $ElemName ."\"  \n"
                                   ."contains replacment value $name2 with category $category_s.\n"
                                   ."A category is not allowed in DSM_CommonDFC.\n",
                                   $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                        }
                        #add to replace list (including the attributes)
                        $buffer2 = $buffer2 . "," . $name2;
                    }
                    else
                    {
                        $ElemName =~ s/::/,/sg; # replace :: with comma for correct processLog
                        &processLog("DSM_CommonDFC definition \"" . $ElemName ."\"  \n"
                                   ."contains replacment value $name2 which is not existing."
                                   ,$name->{FileRef}, $name->{Module}, 'DSM_Repl_UnresContr');
                    }
                  }
              } # end foreeach

            $buffer2 =~ s/^,//s; # remove first comma
            # create entry in alias list (if string empty it will simply clear
            # the common name (the :: in attributes may be keept because of the next processing steps)
            $$PtHash{Out}->{Subs}->{CommonDFC}->{$ElemName} = $buffer2;
          }
      }
  }

################################################################################
# Process VirtualDFCs
# - read input, check for arrays, mark self containt VirtualDFCs
# - resolve recursive VirtualDFCs
# - check existance of the DFCs
################################################################################

#hash for Module and FileRef for ErrorMessages
%{$$PtHash{Out}->{VirtualDFC}} = ();

if (exists $$PtHash{DSM}->{DSM_VIRTUALDFC})
{
    foreach my $virtualDFC_ph (@{$$PtHash{DSM}->{DSM_VIRTUALDFC}})
    {
        if (!(exists $virtualDFC_ph->{ELEMENT_NAME}->{content}))
        {
            &errorLog("VirtualDFC definition without name found",
                      $virtualDFC_ph->{FileRef}, $virtualDFC_ph->{Module}, 'DSM_Gen_ReqTagMis');
        }
        my $elemName = &trim($virtualDFC_ph->{ELEMENT_NAME}->{content});

        if (exists $$PtHash{Out}->{Subs}->{VirtualDFC}->{$elemName})
        {
            # element already defined, break with error message
            &errorLog("VirtualDFC $elemName is defined twice.\n"
               . "first definition in file $$PtHash{Out}->{VirtualDFC}->{$elemName}->{FileRef} "
               . "belonging to module $$PtHash{Out}->{VirtualDFC}->{$elemName}->{Module}",
               $virtualDFC_ph->{FileRef}, $virtualDFC_ph->{Module}, 'DSM_Gen_ElemDouble');
        }

        # check the naming convention
        if(!($elemName =~ m/^DFC_/))
        {
            &processLog("VirtualDFC definition contains element name  \"" . $elemName ."\"  \n"
                       ."This name is incorrect. It does not start with DFC_."
                       ,$virtualDFC_ph->{FileRef}, $virtualDFC_ph->{Module}, 'DSM_Gen_Name');
        }

        @{$$PtHash{Out}->{Subs}->{VirtualDFC}->{$elemName}} = ();
        $$PtHash{Out}->{VirtualDFC}->{$elemName}->{FileRef} = $$virtualDFC_ph{FileRef};
        $$PtHash{Out}->{VirtualDFC}->{$elemName}->{Module} = $$virtualDFC_ph{Module};

        #copy the contributors
        foreach my $contributor (@{$$virtualDFC_ph{DSM_VIRTUALDFC_CONTRIBUTORS}->{DSM_VIRTUALDFC_CONTRIBUTOR}})
        {
            my $contrName = &trim($contributor->{content});
            #check for self containt VirtualDFC
            if ($contrName eq $elemName)
            {
                #mark contributor to prevent recursive replacment
                $contrName = "*" . $contrName;
            }
            push @{$$PtHash{Out}->{Subs}->{VirtualDFC}->{$elemName}}, $contrName;
        }
    }
}

$$PtHash{Out}->{Subs}->{ApprovedVirtualDFC} = {};
#resolve recursive VirtualDFCs
foreach my $virtualDFC (keys %{$$PtHash{Out}->{Subs}->{VirtualDFC}})
{
    # Initialize virtual DFC element:
    $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$virtualDFC} = [];
    # Resolve hierarchic sum fault paths
    my @virtualDFCContributor_a = ($virtualDFC);
    @virtualDFCContributor_a = expandRecursive(\@virtualDFCContributor_a, $DSMHash{Out}->{Subs}->{VirtualDFC});

    # Remove marker for self contained VirtualDFCs
    for (my $i = 0; $i < @virtualDFCContributor_a; $i++)
    {
        $virtualDFCContributor_a[$i] =~ s/\*//;
    }

    # Check validity of elements in VirtualDFCs:
    my $invalidInhibits = '';   # Invalid inhibits causing make abort (usage of DFP/DSQ)
    my $missingInhibits = '';   # Missing inhibits causing coreproc warning in log file
    my $comDfcAInhibits = '';   # Inhibits referencing array element of common DFC => make abort
    foreach my $inh (@virtualDFCContributor_a)
    {
        my $inhBase = $inh;
        my $inhArray = $inh;
        my $index = '';
        my $hasNoIndex = 1;
        # Calculate base name and array name, if it is an array:
        if ($inh =~ m/\[(.*)\]/)
        {
            $index = $1;
            $inhBase =~ s/\[(.*)\]//;
            $inhArray = $inhBase . '_' . $index;
            $hasNoIndex = 0;
        }
        # Check, whether inhibit is DFP:
        if (exists($$PtHash{Out}->{ALL_DFP}->{$inhBase}))
        {
            $invalidInhibits .= ', ' . $inh;
        }
        # Check, whether inhibit is DSQ:
        elsif (exists($$PtHash{Out}->{DSQbyName}->{$inhBase}))
        {
            $invalidInhibits .= ', ' . $inh;
        }
        # Check, whether inhibit is DFC and - if it's an array - index matches:
        elsif   (
                    (exists $$PtHash{Out}->{DFCbyName}->{$inhBase})     # Element is DFC
                &&                                                      # and
                    (
                        ($hasNoIndex)                                   #   no index is given
                    ||                                                  #   or
                        (exists $$PtHash{Out}->{Elements}->{$inhArray}) #   index matches
                    )
                )
        {
            # Add inhibit to list
            push @{$$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$virtualDFC}}, $inh;
        }
        # Check, whether inhibit is common DFC:
        elsif (exists $$PtHash{Out}->{Subs}->{CommonDFC}->{$inhBase})   # It's a common DFC
        {
            if($hasNoIndex)                                             # It's not an array element
            {
                # Add inhibit to list:
                push @{$$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$virtualDFC}}, $inh;
            }
            else
            {
                # Add source to commonDFC array list:
                $comDfcAInhibits .= ', ' . $inh;
            }
        }
        # Inhibit is missing:
        else
        {
            $missingInhibits .= ', ' . $inh; # Add source name to missing list
        }
    }
    $invalidInhibits =~ s/^, //s; # remove leading comma
    $missingInhibits =~ s/^, //s; # remove leading comma
    $comDfcAInhibits =~ s/^, //s; # remove leading comma
    if($invalidInhibits ne '')
    {
        # Make abort is configured for following log entry type
        &processLog("VirtualDFC definition $virtualDFC does contain the following invalid \n" .
                  "elements (VirtualDFCs must not contain DFPs or DSQs): \n" . $invalidInhibits,
                    $$PtHash{Out}->{VirtualDFC}->{$virtualDFC}->{FileRef},
                    $$PtHash{Out}->{VirtualDFC}->{$virtualDFC}->{Module},
                    'DSM_Repl_InvContrVirtualDFC');
    }
    if($missingInhibits ne '')
    {
        &processLog("VirtualDFC definition $virtualDFC does contain the following missing elements: \n" . $missingInhibits,
                    $$PtHash{Out}->{VirtualDFC}->{$virtualDFC}->{FileRef},
                    $$PtHash{Out}->{VirtualDFC}->{$virtualDFC}->{Module},
                    'DSM_Repl_UnresContr');
    }
    if($comDfcAInhibits ne '')
    {
        &processLog("VirtualDFC definition $virtualDFC does contain following array elements \n" .
                    "of CommonDFCs (arrays of CommonDFCs are not supported): \n" . $comDfcAInhibits,
                    $$PtHash{Out}->{VirtualDFC}->{$virtualDFC}->{FileRef},
                    $$PtHash{Out}->{VirtualDFC}->{$virtualDFC}->{Module},
                    'DSM_Repl_InvContrVirtualDFC');
    }
}

##########################################################################
# compare SumFaultPathes and VirtualDFCs
##########################################################################

foreach my $dfp_s (keys %{$$PtHash{Out}->{ALL_DFP}})
{
    #only if a corresponding VirtualDFC is given
    if (exists $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{CorrespondingVDFC})
    {
        my $vdfc_s = $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{CorrespondingVDFC};

        #check if the dfp is a sum fault path
        if (exists $$PtHash{Out}->{Subs}->{ApprovedSumFaultPathDFP}->{$dfp_s})
        {
            #check if the DFC is existing and is a VirtualDFC
            if (exists $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$vdfc_s})
            {
                #get the max-DFC of the sum fault path
                if (exists $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{DSM_MAX})
                {
                    my $maxDFC_s = $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{DSM_MAX};

                    #get the single DFCs for the sum fault path and the VirtualDFC
                    my @sumDFPSingleDFCs_a  = @{$$PtHash{Out}->{Subs}->{SumFaultPathDFC}->{$maxDFC_s}};
                    my @virtDFCSingleDFCs_a = @{$$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$vdfc_s}};

                    # compare the two sets of DFCs
                    @sumDFPSingleDFCs_a  = sort @sumDFPSingleDFCs_a;
                    @virtDFCSingleDFCs_a = sort @virtDFCSingleDFCs_a;
                    my $i = 0;
                    my $j = 0;
                    while (($i < @sumDFPSingleDFCs_a) || ($j < @virtDFCSingleDFCs_a))
                    {
                        if ($i >= @sumDFPSingleDFCs_a)
                        {
                            my $singleDFC_s = $virtDFCSingleDFCs_a[$j];
                            processLog( "For the sum fault path $dfp_s a correspoinding VirtualDFC $vdfc_s is given.\n"
                                       ."The DFC $singleDFC_s is only contained in $vdfc_s and not in $dfp_s",
                                        $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{FileRef},$$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{Module},"DSM_Repl_SumFaultVirtualDFC");
                            $j++;
                        }
                        elsif ($j >= @virtDFCSingleDFCs_a)
                        {
                            my $singleDFC_s = $sumDFPSingleDFCs_a[$i];
                            processLog( "For the sum fault path $dfp_s a correspoinding VirtualDFC $vdfc_s is given.\n"
                                       ."The DFC $singleDFC_s is only contained in $dfp_s and not in $vdfc_s",
                                        $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{FileRef},$$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{Module},"DSM_Repl_SumFaultVirtualDFC");
                            $i++;
                        }
                        elsif ($sumDFPSingleDFCs_a[$i] eq $virtDFCSingleDFCs_a[$j])
                        {
                            $i++;
                            $j++;
                        }
                        else
                        {
                            if ($sumDFPSingleDFCs_a[$i] lt $virtDFCSingleDFCs_a[$j])
                            {
                                my $singleDFC_s = $sumDFPSingleDFCs_a[$i];
                                processLog( "For the sum fault path $dfp_s a correspoinding VirtualDFC $vdfc_s is given.\n"
                                           ."The DFC $singleDFC_s is only contained in $dfp_s and not in $vdfc_s",
                                            $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{FileRef},$$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{Module},"DSM_Repl_SumFaultVirtualDFC");
                                $i++;
                            }
                            else
                            {
                                my $singleDFC_s = $virtDFCSingleDFCs_a[$j];
                                processLog( "For the sum fault path $dfp_s a correspoinding VirtualDFC $vdfc_s is given.\n"
                                           ."The DFC $singleDFC_s is only contained in $vdfc_s and not in $dfp_s",
                                            $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{FileRef},$$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{Module},"DSM_Repl_SumFaultVirtualDFC");
                                $j++;
                            }
                        }
                    }
                }
                else
                {
                    #already reported before
                }
            }
            else
            {
                processLog( "For the sum fault path $dfp_s a correspoinding VirtualDFC $vdfc_s is given.\n"
                           ."This DFC does not exists or is not a VirtualDFC.",
                            $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{FileRef},$$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{Module},"DSM_Repl_SumFaultVirtualDFC");
            }
        }
        else
        {
            processLog( "The $dfp_s is not a sum fault path.\n"
                       ."Therefore no consistency check between $dfp_s and VirtualDFC $vdfc_s can be performed.",
                       $$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{FileRef},$$PtHash{Out}->{ALL_DFP}->{$dfp_s}->{Module},"DSM_Repl_SumFaultVirtualDFC");
        }
    }
}

##########################################################################
# check Fid name, generating quick access to Fid´s,
##########################################################################
foreach $name (@{$$PtHash{DSM}->{DSM_FID}} )
  {
    #############################
    # check the name of the FId definition
    if (!(exists $name->{ELEMENT_NAME}->{content}))
      {
        &errorLog("FId definition without FId name found",
                  $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
      }
    # remove eventuel blanks
    $name->{ELEMENT_NAME}->{content} =~ s/ //sg;
    # copy into local var for easy access
    $ElemName = $name->{ELEMENT_NAME}->{content};
    # check the naming convention
    if(!($ElemName =~ m/^FI[D|d]_/))
      {
        &processLog("FId definition contains element name  \"" . $ElemName ."\"  \n"
                   ."this name is incorrect. It does not start with FId_ or FID_."
                   ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_Name');
      }



    # check if fid is not defined twice
    if(exists $$PtHash{Out}->{FIDS}->{$ElemName} )
    {
        &errorLog("DSM_FID definition defines FId $ElemName twice\n"
          . "first definition in File  "
          . " $$PtHash{Out}->{FIDS}->{$ElemName}->{FileRef}",
          $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
    }

    ## default description
    if (!(exists $name->{DESC}))
    {
        $name->{DESC}->{content} = '';
    }

    # search for <DSM_IS_INHIBITED_BY> and <DSM_INHIBITED_BY>
    # normalize the content and create a new hash element
    $buffer = '';

    ## Disregard intial inhibits(DSM_INHIBITED_BY and DSM_IS_INHIBITED_BY) if configured as 1 ##
    if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_DISRGRD_INITIAL_INHIBITS}->{content} == 0)
    {
        # search for <DSM_IS_INHIBITED_BY>
        if (exists $name->{DSM_IS_INHIBITED_BY}->{content})
          {

            $buffer = &normalizeInhLst($name->{DSM_IS_INHIBITED_BY}->{content},
                         $name->{ELEMENT_NAME}->{content},
                         $name->{FileRef},
                         $name->{Module});

            #XDD and XDI modules push the DFPs in the inhibit list of an FID using the DSM_IS_INHIBITED_BY tag.
            # The inhibit limits in this case are in the XDI format and they need to be converted based on the
            # DFC-DFP mapping first.
            $buffer = &TransformInhibitDFP($buffer,
                         $name->{ELEMENT_NAME}->{content},
                         $name->{FileRef},
                         $name->{Module});
            # split string to list
            @ListBuf = split /,/, $buffer;
            $buffer = '';
            foreach $name2 (@ListBuf)
            {
                my $source = '';
                my $index = '';
                my $limit = '';
                my $category = '';
                my $warnhndlr;
                $warnhndlr = 0;
               &translateInhibitLimitToInternal($name2,\$source,\$index,\$limit,\$category,
               $name->{'ELEMENT_NAME'}->{'content'},$name->{FileRef}, $name->{Module},$warnhndlr);
               if($index ne '')
               {
                    $buffer = $buffer. "," . $source . '[' . $index . ']' . '(' . $limit . ')' . '{' . $category . '}';
               }
               else
               {
                    $buffer = $buffer . "," . $source . $index . '(' . $limit . ')' . '{' . $category . '}';
               }
            }
            # remove commas in the beginning
            $buffer =~ s/^,//;
          }

        # Check for <DSM_INHIBITED_BY>
        foreach $name2(@{$name->{DSM_INHIBITED_BY}})
        {
            if (exists $name2->{content})
            {
                my $temp = &normalizeInhLst($name2->{content},
                                   $name->{ELEMENT_NAME}->{content},
                                   $name->{FileRef},
                                   $name->{Module});

                # Though XDI/XDD scripts don't push using the tag DSM_INHIBITED_BY, the XDI/XDD limits are still handled
                # to ensure that the same behaviour is guaranteed for both DSM_IS_INHIBITED_BY and DSM_INHIBITED_BY tags.
                $buffer11 =  &TransformInhibitDFP($temp,
                             $name->{ELEMENT_NAME}->{content},
                             $name->{FileRef},
                             $name->{Module});
                # split string to list
                @ListBuf = split /,/, $buffer11;
                $buffer11 = '';
                foreach $name3 (@ListBuf)
                {
                    my $source = '';
                    my $index = '';
                    my $limit = '';
                    my $category = '';
                    my $warnhndlr;
                    $warnhndlr = 0;
                    &translateInhibitLimitToInternal($name3,\$source,\$index,\$limit,\$category,
                    $name->{'ELEMENT_NAME'}->{'content'},$name->{FileRef}, $name->{Module},$warnhndlr);
                    if($index ne '')
                    {
                        $buffer11 = $buffer11 . "," . $source . '[' . $index . ']' . '(' . $limit . ')' . '{' . $category . '}';
                    }
                    else
                    {
                        $buffer11 = $buffer11 . "," . $source . $index . '(' . $limit . ')' . '{' . $category . '}';
                    }
                }
                # remove commas in the beginning
                $buffer11 =~ s/^,//;
                $buffer .= "," . $buffer11;
            }
        } # end foreach
        # remove commas in the beginning
        $buffer =~ s/^,//;

    } # end if
    else

    {
        $buffer = '';
        # Create log only once
        if ($DisIni == 0)
        {
            &infoLog('All original inhibits will be disregarded','','','DSM_Inh_DisregardIni');
            $DisIni = 1;
        }
    }

    # write collected and normalized inhibit sources into new hash element
    $name->{DSM_IS_INHIBITED_BY_NORM} = $buffer;

    #############
    # add to quick access hash (hash with FId names as key
    $$PtHash{Out}->{FIDS}->{$ElemName} = $name;

    # Add to the list of FIDs for use by ProCol shiftview feature
    my $tmpMod = &trim($name->{Module});
    $$PtHash{Out}->{ProCol}->{FIDList}->{$tmpMod}->{$ElemName} = $name->{FileRef};
  }

#####################################################################
# Modify Fid definitions
##############################################
if (exists  $$PtHash{DSM}->{DSM_MODIFY_FID})  # handle only if modify definitions are found
  {
    # first scan, evaluate all additional inhibit sources
    foreach $name (@{$$PtHash{DSM}->{DSM_MODIFY_FID}} )
      {

        #############################
        # check the name of the the selected FID
        if (!(exists $name->{ELEMENT_NAME}->{content}))
          {
            &errorLog("DSM_MODIFY_FID definition without ELEMENT_NAME name found",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
          }
        # remove eventuel blanks, new lines or carriage returns
        $name->{ELEMENT_NAME}->{content} =~ s/\s|\n|\r//sg;
        # copy into local var for easy access
        $ElemName = $name->{ELEMENT_NAME}->{content};

        # check whether the defined name is existing
        if ((exists  $$PtHash{Out}->{FIDS}->{$ElemName}))
          {

              # check the existance of the assigned elements and add only the
              # existing ones to the FID
              ################################################################
              $buffer2 = "";
              # for unconditional assignments:
              if (exists  $name->{DSM_FID_ADD})
              {
                  foreach $buffer (@{$name->{DSM_FID_ADD}})
                  {
                      if (exists $buffer->{content})
                      {

                          ###########################################################################################
                          # Special requirement to read DSM_MODIFY_FID definitions from a single file.              #
                          # To read from a single file the respective module name has to be given in                #
                          # dsm configuration. If this configuration is empty or not present then all               #
                          # configurations from all the files are read                                              #
                          ###########################################################################################

                          if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content} eq "")
                          {
                              $moduleName = $buffer->{Module};
                          }
                          else
                          {
                              $moduleName = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content};
                          }

                          ########################################################################################
                          #  End of Special requirement to read DSM_MODIFY_FID definitions from a single file.   #
                          ########################################################################################

                          if(($buffer->{Module} eq $moduleName))   # special requirement change

                          {


                              # normalize list of inhibits
                              $buffer3 = &prepareInhibitLim($buffer->{content},$ElemName,$buffer->{FileRef},$buffer->{Module});
                              # now do the split
                              @ListBuf = split /,/, $buffer3;
                              $buffer11 = '';
                              foreach $name2 (@ListBuf)
                              {
                                  # isolate the name part (for check of existence the attributes are disturbing)
                                  my $inhName_s;
                                  my $index_s;
                                  my $limit_s;
                                  my $category_s;
                                  &splitInhibit($name2,\$inhName_s,\$index_s,\$limit_s,\$category_s);

                                  #category not allowed in input
                                  if ($category_s ne '')
                                  {
                                      &errorLog("DSM_MODIFY_FID definition \"" . $ElemName ."\"  \n"
                                             ."contains DSM_FID_ADD $name2 with category $category_s.\n"
                                             ."A category is not allowed in DSM_MODIFY_FID.",
                                             $buffer->{FileRef}, $buffer->{Module}, 'DSM_Gen_InvContent');
                                  }

                                  # check existence of replacement value
                                  if($inhName_s ne "") # handle only if not empty
                                  {
                                      # check if inhibit source is valid
                                      if(  ( exists  $$PtHash{Out}->{InhSources}->{$inhName_s}) ||
                                           ( exists  $$PtHash{Out}->{Subs}->{DFPbyDFC}->{$inhName_s}) ||
                                           ( exists  $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$inhName_s}) ||
                                           ( exists  $$PtHash{Out}->{Subs}->{CommonDFC}->{$inhName_s}) )
                                      {
                                          #check if index is valid
                                          if ($index_s ne "")
                                          {
                                              # remove []
                                              $index_s =~ s/\[(\d*)\]/$1/;

                                              # No array index is allowed for CommonDFC or DFP. These elements are not in $$PtHash{Out}->{InhSources}.
                                              # Therefore check if $inhName_s can have an array index and if the index is too high.
                                              if (!exists $$PtHash{Out}->{InhSources}->{$inhName_s} || $index_s >= $$PtHash{Out}->{InhSources}->{$inhName_s}->{ElemCnt})
                                              {
                                                  my $inhPrint_s = &InhLimPrint($name2);
                                                  &processLog("DSM_MODIFY_FID definition \"" . $ElemName ."\"  \n"
                                                             ."contains replacement value $inhPrint_s with array index $index_s.\n"
                                                             ."$inhName_s is either not an array or has less than $index_s elements."
                                                              ,$buffer->{FileRef}, $buffer->{Module}, 'DSM_ModFId_UnresInh');
                                                  next;
                                              }
                                          }

                                          #add to add list
                                          $buffer11 = $buffer11 . "," . &normalizeInhLst($name2); # add with extension, add default values
                                      }
                                      else
                                      {
                                          my $inhPrint_s = &InhLimPrint($name2);
                                          &processLog("DSM_MODIFY_FID definition \"" . $ElemName ."\"  \n"
                                                     ."contains replacement value $inhPrint_s which is not existing!"
                                                      ,$buffer->{FileRef}, $buffer->{Module}, 'DSM_ModFId_UnresInh');
                                      }
                                  }
                              } # end foreach
                              # remove commas in the beginning
                              $buffer11 =~ s/^,//;
                              # split string to list
                              @ListBuf1 = split /,/, $buffer11;
                              $buffer11 = '';
                              foreach $name3 (@ListBuf1)
                              {
                                  my $source = '';
                                  my $index = '';
                                  my $limit = '';
                                  my $category = '';
                                  my $warnhndlr;
                                  $warnhndlr = 1;
                                  &translateInhibitLimitToInternal($name3,\$source,\$index,\$limit,\$category,
                                  $name->{'ELEMENT_NAME'}->{'content'},$name->{FileRef}, $name->{Module},$warnhndlr);
                                  if($index ne '')
                                  {
                                      $buffer11 = $buffer11 . "," . $source . '[' . $index . ']' . '(' . $limit . ')' . '{' . $category . '}';
                                  }
                                  else
                                  {
                                      $buffer11 = $buffer11 . "," . $source . $index . '(' . $limit . ')' . '{' . $category . '}';
                                  }
                              }
                              # remove commas in the beginning
                              $buffer11 =~ s/^,//;
                              $buffer2 .= "," . $buffer11;
                          }
                          else
                          {

                                &processLog("DSM_MODIFY_FID definition of configured module "
                                            .$moduleName." alone will be considered. \n"
                                            . $ElemName." containing DSM_FID_ADD defined in module ".$buffer->{Module}.
                                            " will not be considered",$buffer->{FileRef}, $buffer->{Module}, 'DSM_ModFId_Ignore');

                          }
                      }
                  }
              }
              ################################################################
              # for conditional assignments (generate no warnings if not existing references are used):
              if (exists  $name->{DSM_FID_COND_ADD})
              {
                  foreach $buffer (@{$name->{DSM_FID_COND_ADD}})
                  {
                      if (exists $buffer->{content})
                      {


                          ###########################################################################################
                          # Special requirement to read DSM_MODIFY_FID definitions from a single file.              #
                          # To read from a single file the respective module name has to be given in                #
                          # dsm configuration. If this configuration is empty or not present then all               #
                          # configurations from all the files are read                                              #
                          ###########################################################################################

                          if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content} eq "")
                          {
                              $moduleName = $buffer->{Module};
                          }
                          else
                          {
                              $moduleName = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content};
                          }
                          ########################################################################################
                          #  End of Special requirement to read DSM_MODIFY_FID definitions from a single file.   #
                          ########################################################################################


                          if(($buffer->{Module} eq $moduleName))   # special requirement change

                          {


                              # normalize list of inhibits
                              $buffer3 = &prepareInhibitLim($buffer->{content},$ElemName,$buffer->{FileRef},$buffer->{Module});
                              # now do the split
                              @ListBuf = split /,/, $buffer3;
                              $buffer11 = '';
                              foreach $name2 (@ListBuf)
                              {
                                  # isolate the name part (for check of existence the attributes are disturbing)
                                  my $inhName_s;
                                  my $index_s;
                                  my $limit_s;
                                  my $category_s;
                                  &splitInhibit($name2,\$inhName_s,\$index_s,\$limit_s,\$category_s);

                                  #category not allowed in input
                                  if ($category_s ne '')
                                  {
                                      &errorLog("DSM_MODIFY_FID definition \"" . $ElemName ."\"  \n"
                                             ."contains DSM_FID_COND_ADD $name2 with category $category_s.\n"
                                             ."A category is not allowed in DSM_MODIFY_FID.",
                                             $buffer->{FileRef}, $buffer->{Module}, 'DSM_Gen_InvContent');
                                  }

                                  # check existence of replacement value
                                  if($inhName_s ne "") # handle only if not empty
                                  {
                                      # check if inhibit source is valid
                                      if(  ( exists  $$PtHash{Out}->{InhSources}->{$inhName_s}) ||
                                           ( exists  $$PtHash{Out}->{Subs}->{DFPbyDFC}->{$inhName_s}) ||
                                           ( exists  $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$inhName_s}) ||
                                           ( exists  $$PtHash{Out}->{Subs}->{CommonDFC}->{$inhName_s}) )
                                      {
                                          # check if inhibit source not already inserted
                                          # disabled, because identical elements are used to create spare elements
                                          # if ($$PtHash{Out}->{FIDS}->{$ElemName}->{DSM_IS_INHIBITED_BY_NORM} !~ m/(,|\A)$buffer4(,|\Z)/)
                                          {
                                              #add to add list
                                              $buffer11 = $buffer11 . "," . &normalizeInhLst($name2); # add with extension, add default values
                                          }
                                      }
                                  }
                              } # end foreach
                              # remove commas in the beginning
                              $buffer11 =~ s/^,//;
                              # split string to list
                              @ListBuf1 = split /,/, $buffer11;
                              $buffer11 = '';
                              foreach $name3 (@ListBuf1)
                              {
                                  my $source = '';
                                  my $index = '';
                                  my $limit = '';
                                  my $category = '';
                                  my $warnhndlr;
                                  $warnhndlr = 1;
                                  &translateInhibitLimitToInternal($name3,\$source,\$index,\$limit,\$category,
                                  $name->{'ELEMENT_NAME'}->{'content'},$name->{FileRef}, $name->{Module},$warnhndlr);
                                  if($index ne '')
                                  {
                                      $buffer11 = $buffer11 . "," . $source . '[' . $index . ']' . '(' . $limit . ')' . '{' . $category . '}';
                                  }
                                  else
                                  {
                                      $buffer11 = $buffer11 . "," . $source . $index . '(' . $limit . ')' . '{' . $category . '}';
                                  }
                              }
                              # remove commas in the beginning
                              $buffer11 =~ s/^,//;
                              $buffer2 .= "," . $buffer11;
                          }
                          else
                          {

                                &processLog("DSM_MODIFY_FID definition of configured module "
                                            .$moduleName." alone will be considered. \n"
                                            . $ElemName." containing DSM_FID_COND_ADD defined in module ".$buffer->{Module}.
                                            " will not be considered",$buffer->{FileRef}, $buffer->{Module}, 'DSM_ModFId_Ignore');

                          }

                      }
                  } # end foreach DSM_FID_COND_ADD

              } # end if exists

              # now add this to the FID (the :: in attributes may be keept because of the next processing steps)
              $$PtHash{Out}->{FIDS}->{$ElemName}->{DSM_IS_INHIBITED_BY_NORM} .= $buffer2;
          }
        else
          {
            # generate warning only if unconditional assignments are made
            if(exists  $name->{DSM_FID_ADD})
              {
                my $inhPrint_s = &InhLimPrint($ElemName);
                &processLog("DSM_MODIFY_FID definition contains element name  \""
                        . $inhPrint_s ."\"  \n"
                        ."this is not the name of a defined FId, so it is not possible to modify it."
                        ,$name->{FileRef}, $name->{Module}, 'DSM_ModFId_FIdNotExist');
              }
          }
      }

    # second scan, evaluate all inhibit sources to be removed
    foreach $name (@{$$PtHash{DSM}->{DSM_MODIFY_FID}} )
      {
        #############################
        # check the name of the the selected FID
        if (!(exists $name->{ELEMENT_NAME}->{content}))
          {
            &errorLog("DSM_MODIFY_FID definition without ELEMENT_NAME name found",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
          }
        # remove possible blanks, new lines or carriage returns
        $name->{ELEMENT_NAME}->{content} =~ s/\s|\n|\r//sg;
        # copy into local var for easy access
        $ElemName = $name->{ELEMENT_NAME}->{content};


        # check whether the defined name is existing
        if (  (exists  $$PtHash{Out}->{FIDS}->{$ElemName}))
          {

              # check the existance of the assigned elements and remove only the
              # existing ones from the FID
              ################################################################
              # copy list with inhibit sources to local buffer
              $buffer2 = $$PtHash{Out}->{FIDS}->{$ElemName}->{DSM_IS_INHIBITED_BY_NORM};
              # for unconditional removements:
              if (exists  $name->{DSM_FID_SUB})
              {
                  # foreach <DSM_FID_SUB> in <DSM_MODIFY_FID>
                  foreach $buffer (@{$name->{DSM_FID_SUB}})
                  {
                      if (exists $buffer->{content})
                      {

                          ###########################################################################################
                          # Special requirement to read DSM_MODIFY_FID definitions from a single file.              #
                          # To read from a single file the respective module name has to be given in                #
                          # dsm configuration. If this configuration is empty or not present then all               #
                          # configurations from all the files are read                                              #
                          ###########################################################################################

                          if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content} eq "")
                          {
                              $moduleName = $buffer->{Module};
                          }
                          else
                          {
                              $moduleName = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content};
                          }
                          ########################################################################################
                          #  End of Special requirement to read DSM_MODIFY_FID definitions from a single file.   #
                          ########################################################################################

                          if(($buffer->{Module} eq $moduleName))   # special requirement change

                          {

                              # normalize list of inhibits
                              $buffer3 = &prepareInhibitLim($buffer->{content},$ElemName,$buffer->{FileRef},$buffer->{Module});
                              # now do the split
                              @ListBuf = split /,/, $buffer3;
                              foreach $name2 (@ListBuf)
                              {
                                  # handle only if not empty
                                  if($name2 ne "")
                                  {
                                      #add default limit, if no limit is given
                                      my $inhName_s;
                                      my $index_s;
                                      my $limit_s;
                                      my $category_s;
                                      &splitInhibit($name2,\$inhName_s,\$index_s,\$limit_s,\$category_s);

                                      #category not allowed in input
                                      if ($category_s ne '')
                                      {
                                          &errorLog("DSM_MODIFY_FID definition \"" . $ElemName ."\"  \n"
                                                 ."contains DSM_FID_SUB $name2 with category $category_s.\n"
                                                 ."A category is not allowed in DSM_MODIFY_FID.",
                                                 $buffer->{FileRef}, $buffer->{Module}, 'DSM_Gen_InvContent');
                                      }

                                      #create search pattern
                                      my $removePattern_s = &normalizeInhLst($name2); # add default limit, if no limit is given
                                        my $source = '';
                                        my $index = '';
                                        my $limit = '';
                                        my $category = '';
                                        my $warnhndlr;
                                        $warnhndlr = 1;
                                        &translateInhibitLimitToInternal($removePattern_s,\$source,\$index,\$limit,\$category,
                                        $name->{'ELEMENT_NAME'}->{'content'},$name->{FileRef}, $name->{Module},$warnhndlr);
                                        if($index ne '')
                                        {
                                            $removePattern_s = $source . '[' . $index . ']' . '(' . $limit . ')' . '{' . $category . '}';
                                        }
                                        else
                                        {
                                            $removePattern_s = $source . $index . '(' . $limit . ')' . '{' . $category . '}';
                                        }
                                      $removePattern_s = quotemeta $removePattern_s;

                                      #remove independed of category
                                      #  in $removePattern_s:
                                      #  replace category (e.g. \{ENFORCED\}) by search pattern \{.*?\}
                                      #
                                      #
                                      #  search pattern and replacement value, items separated by spaces
                                      #
                                      #                                        \  { ENFORCED  \  }
                                      #  search pattern (reqular expression): \\ \{    .*?   \\ \}
                                      #
                                      #                                        \ { .*?  \ }
                                      #  replacement (double-quoted string):  \\ { .*? \\ }
                                      $removePattern_s =~ s/\\\{.*?\\\}/\\{.*?\\}/;

                                      # remove inhibit source from list
                                      $buffer4 = 0;
                                      while ($buffer2 =~ s/(,|\A)$removePattern_s(,|\Z)/,/) {$buffer4 = 1;}
                                      # check result of substitution
                                      if ($buffer4 == 0)
                                      {
                                          my $inhPrint_s = &InhLimPrint($name2);
                                          &processLog("DSM_MODIFY_FID definition \"" . $ElemName ."\"  \n"
                                           ."contains \"$inhPrint_s\" to remove, which is not part of the actual inhibit list!"
                                           ,$buffer->{FileRef}, $buffer->{Module}, 'DSM_ModFId_InhNotExist');
                                      }
                                      # remove preceding or closing commas which are unnecessary and disturbing
                                      $buffer2 =~ s/(\A,|,\Z)//g;
                                  }
                              } # end foreach splitted list

                          }
                          else
                          {

                                  &processLog("DSM_MODIFY_FID definition of configured module "
                                              .$moduleName." alone will be considered. \n"
                                              . $ElemName." containing DSM_FID_SUB defined in module ".$buffer->{Module}.
                                              " will not be considered",$buffer->{FileRef}, $buffer->{Module}, 'DSM_ModFId_Ignore');

                          }

                      }
                  } # end foreach DSM_FID_SUB
              }
              ################################################################
              # for conditional removements (generate no warnings if inhibit source does not exits.
              if (exists  $name->{DSM_FID_COND_SUB})
              {
                  # foreach <DSM_FID_COND_SUB> in <DSM_MODIFY_FID>
                  foreach $buffer (@{$name->{DSM_FID_COND_SUB}})
                  {
                      if (exists $buffer->{content})
                      {

                          ###########################################################################################
                          # Special requirement to read DSM_MODIFY_FID definitions from a single file.              #
                          # To read from a single file the respective module name has to be given in                #
                          # dsm configuration. If this configuration is empty or not present then all               #
                          # configurations from all the files are read                                              #
                          ###########################################################################################

                          if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content} eq "")
                          {
                              $moduleName = $buffer->{Module};
                          }
                          else
                          {
                              $moduleName = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_MODIFY_FID_MODULE}->{content};
                          }
                          ########################################################################################
                          #  End of Special requirement to read DSM_MODIFY_FID definitions from a single file.   #
                          ########################################################################################

                          if(($buffer->{Module} eq $moduleName))   # special requirement change

                          {

                              # normalize list of inhibits
                              $buffer3 = &prepareInhibitLim($buffer->{content},$ElemName,$buffer->{FileRef},$buffer->{Module});
                              # now do the split
                              @ListBuf = split /,/, $buffer3;
                              foreach $name2 (@ListBuf)
                              {
                                  # handle only if not empty
                                  if($name2 ne "")
                                  {
                                      #add default limit, if no limit is given
                                      my $inhName_s;
                                      my $index_s;
                                      my $limit_s;
                                      my $category_s;
                                      &splitInhibit($name2,\$inhName_s,\$index_s,\$limit_s,\$category_s);

                                      #category not allowed in input
                                      if ($category_s ne '')
                                      {
                                          &errorLog("DSM_MODIFY_FID definition \"" . $ElemName ."\"  \n"
                                                 ."contains DSM_FID_COND_SUB $name2 with category $category_s.\n"
                                                 ."A category is not allowed in DSM_MODIFY_FID.",
                                                 $buffer->{FileRef}, $buffer->{Module}, 'DSM_Gen_InvContent');
                                      }

                                      #create search pattern
                                      my $removePattern_s = &normalizeInhLst($name2); # add default limit, if no limit is given
                                      my $source = '';
                                      my $index = '';
                                      my $limit = '';
                                      my $category = '';
                                      my $warnhndlr;
                                      $warnhndlr = 1;
                                      &translateInhibitLimitToInternal($removePattern_s,\$source,\$index,\$limit,\$category,
                                      $name->{'ELEMENT_NAME'}->{'content'},$name->{FileRef}, $name->{Module},$warnhndlr);
                                                if($index ne '')
                                      {
                                          $removePattern_s = $source . '[' . $index . ']' . '(' . $limit . ')' . '{' . $category . '}';
                                      }
                                      else
                                      {
                                          $removePattern_s = $source . $index . '(' . $limit . ')' . '{' . $category . '}';
                                      }
                                      $removePattern_s = quotemeta $removePattern_s;

                                      #remove independed of category
                                      #  in $removePattern_s:
                                      #  replace category (e.g. \{ENFORCED\}) by search pattern \{.*?\}
                                      #
                                      #
                                      #  search pattern and replacement value, items separated by spaces
                                      #
                                      #                                        \  { ENFORCED  \  }
                                      #  search pattern (reqular expression): \\ \{    .*?   \\ \}
                                      #
                                      #                                        \ { .*?  \ }
                                      #  replacement (double-quoted string):  \\ { .*? \\ }
                                      $removePattern_s =~ s/\\\{.*?\\\}/\\{.*?\\}/;

                                      # remove inhibit source from list
                                      while ($buffer2 =~ s/(,|\A)$removePattern_s(,|\Z)/,/) {}
                                      # remove preceding or closing commas which are unnecessary and disturbing
                                      $buffer2 =~ s/(\A,|,\Z)//g;
                                  }
                              } # end foreach splitted list

                          }
                          else
                          {
                                 &processLog("DSM_MODIFY_FID definition of configured module "
                                             .$moduleName." alone will be considered. \n"
                                             . $ElemName." containing DSM_FID_COND_SUB defined in module ".$buffer->{Module}.
                                             " will not be considered",$buffer->{FileRef}, $buffer->{Module}, 'DSM_ModFId_Ignore');

                          }

                      }
                  } # end foreach DSM_FID_COND_SUB
              } # end if exists
              # write modified buffer back into global Hash
              $$PtHash{Out}->{FIDS}->{$ElemName}->{DSM_IS_INHIBITED_BY_NORM} = $buffer2;

          }
        else
          {
            # generate warning only if unconditonal assignments are made
            if(exists  $name->{DSM_FID_SUB})
              {

                my $inhPrint_s = &InhLimPrint($ElemName);
                &processLog("DSM_MODIFY_FID definition contains element name  \""
                        . $inhPrint_s ."\"  \n"
                        ."this is not the name of a defined FId, so it is not possible to modify it."
                        ,$name->{FileRef}, $name->{Module}, 'DSM_ModFId_FIdNotExist');
              }
          }
      }
}



##############################################
# Numbering of Fid (with scheduled ones on the first positions
##############################################

# Numbering is done in 3 steps. first the FId with acknowledge then the FId without acknowledge
# and at the end the inhibit only FIds. At the same time lists for the scheduled FId are
# generated.
#
$Count = 1;

# Scheduled with acknowlege
# create an empty list
@$PtHash{Out}->{DSCHED}->{SCHED_ACKN}   = ();
@$PtHash{Out}->{DSCHED}->{SCHED_WO_ACKN}= ();
@$PtHash{Out}->{DSCHED}->{SCHED}        = ();




foreach $name (sort
               {
                 ${a}->{ELEMENT_NAME}->{content}
               cmp
               ${b}->{ELEMENT_NAME}->{content}
              }
              @{$$PtHash{DSM}->{DSM_FID}} )
{
  # copy element name into local var for easy access
  $ElemName = $name->{ELEMENT_NAME}->{content};

  # if scheduling tag exists and mode is with acknowledge
  if(exists $name->{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content})
  {

      # remove whitespace for all existing definitions
      $name->{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content} =~ s/\s*//sg;

      if($name->{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content} eq "SCHED_W_ACK"   )
       {
           # assign number and increment to next number
           $name ->{FidNum} = $Count;
           $Count ++;

           push   @{$$PtHash{Out}->{DSCHED}->{SCHED_ACKN}} , $ElemName;
           push   @{$$PtHash{Out}->{DSCHED}->{SCHED}} , $ElemName;

       }
  }

}
# memorize the number of scheduled FId with acknowledge (highest number + 1!)
$$PtHash{Out}->{DSCHED}->{MAX_SCHED_ACKN} = $Count;


foreach $name (sort
               {
                 ${a}->{ELEMENT_NAME}->{content}
               cmp
               ${b}->{ELEMENT_NAME}->{content}
               }
              @{$$PtHash{DSM}->{DSM_FID}} )
{
  # copy element name into local var for easy access
  $ElemName = $name->{ELEMENT_NAME}->{content};


  # if scheduling tag exists and mode is with acknowledge
  if((exists $name->{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content})
    &&($name->{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content} eq "SCHED_WO_ACK"   ))
  {
      # assign number and increment to next number
      $name ->{FidNum} = $Count;
      $Count ++;

      push   @{$$PtHash{Out}->{DSCHED}->{SCHED_WO_ACKN}} , $ElemName;
      push   @{$$PtHash{Out}->{DSCHED}->{SCHED}} , $ElemName;
  }
}
# memorize the number of scheduled FId without acknowledge (highest number + 1!)
$$PtHash{Out}->{DSCHED}->{MAX_SCHED_WO_ACKN} = $Count;




foreach $name (sort
               {
                 ${a}->{ELEMENT_NAME}->{content}
               cmp
               ${b}->{ELEMENT_NAME}->{content}
              }
              @{$$PtHash{DSM}->{DSM_FID}} )
{
  # copy element name into local var for easy access
  $ElemName = $name->{ELEMENT_NAME}->{content};

  unless(exists $name ->{FidNum})
  {
      # check if mode definition is available and if available that it is INHIBIT_ONLY
      if((exists $name->{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content})
        &&($name->{DSM_FID_SCHEDULING}->{DSM_SCHEDULING_MODE}->{content} ne "INHIBIT_ONLY"   ))
      {
          &errorLog("DSM_FID definition contains invalid DSM_SCHEDULING_MODE",
                    $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
      }

      $name ->{FidNum} = $Count;
      $Count ++;
  }
}



push @$ctBorder,  $Count;  # add border count to list
# add FId maximum +1 to hash
$$PtHash{Out}->{counters}->{ALL_FID} = $Count;


##############################################
# handle window time table (WTT) information
##############################################


my $idxWTT;

@{$$PtHash{Out}->{DSCHED}->{SCHED_WTT}}    = ();

# process all scheduled FId
foreach $name (@{$$PtHash{Out}->{DSCHED}->{SCHED}})
{

    # check if WTT information is available for this FID
    if(exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}
                            ->{DSM_PRIO_TIME_TABLE_ENTRY}->[0]->{DSM_PRIO_RAISE_START}->{content})
    {
        foreach $idxWTT (@{$$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}
                            ->{DSM_PRIO_TIME_TABLE_ENTRY}})
        {
            if((exists $idxWTT->{DSM_PRIO_RAISE_START}->{content})
               && (exists $idxWTT->{DSM_PRIO_RAISE_END}->{content}))
            {
                # add the found values to array
                #########################################################################
                # Handle start

                # copy into local var for easy access
                $buffer = $idxWTT->{DSM_PRIO_RAISE_START}->{content};
                # remove eventual blanks
                $buffer =~ s/ //sg;
                # check whether it is a value:
                # one ore more digits
                # optional decimal point
                # optional more digits
                unless($buffer =~ m/\A[0-9]+?[.]?[0-9]*\z/s)
                {
                    &errorLog("DSM_PRIO_RAISE_START definition contains "
                            . "incorrect value \"$buffer\", must \n"
                             ."be number or floating point number without exponent.",
                              $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module}, 'DSM_Gen_InvContent');
                }
                else
                {
                     push  @{$$PtHash{Out}->{DSCHED}->{SCHED_WTT}} ,  [ $buffer, $name . "_Activate" ];
                }


                #########################################################################
                # Handle stop

                # copy into local var for easy access
                $buffer = $idxWTT->{DSM_PRIO_RAISE_END}->{content};
                # remove eventual blanks
                $buffer =~ s/ //sg;
                # check whether it is a value:
                # one ore more digits
                # optional decimal point
                # optional more digits
                unless($buffer =~ m/\A[0-9]+?[.]?[0-9]*\z/s)
                {
                    &errorLog("DSM_PRIO_RAISE_END definition contains "
                             ."incorrect value \"$buffer\", must \n"
                             ."be number or floating point number without exponent.",
                              $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module}, 'DSM_Gen_InvContent');
                }
                else
                {
                     push  @{$$PtHash{Out}->{DSCHED}->{SCHED_WTT}} ,  [ $buffer, $name . "_Reset" ];
                }

            }
            else
            {
                &errorLog("DSM_FID definition contains invalid Prio Time Table \n"
                        . "entry definition. Start and end must be always provided together in File",
                          $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
            }

        }
    }
}

# sort the WTT events
@{$$PtHash{Out}->{DSCHED}->{SCHED_WTT_SORT}}    = ();
if (exists $$PtHash{Out}{DSCHED} &&
      exists $$PtHash{Out}->{DSCHED}->{SCHED_WTT})
{
    foreach $idxWTT (sort {${a}->[0] <=> ${b}->[0]}   @{$$PtHash{Out}->{DSCHED}->{SCHED_WTT}} )
    {
        push  @{$$PtHash{Out}->{DSCHED}->{SCHED_WTT_SORT}} ,  $idxWTT;
    }
}
@{$$PtHash{Out}->{DSCHED}->{SCHED_WTT}}    = ();


for($idxWTT = scalar (@{$$PtHash{Out}->{DSCHED}->{SCHED_WTT_SORT}});
    $idxWTT < $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_DSCHED_WTT}->{content};
    $idxWTT++ )
{
    push  @{$$PtHash{Out}->{DSCHED}->{SCHED_WTT_SORT}} ,  [0, "FId_Unused"];
}




##############################################
# handle swift test
##############################################

# making sure array exists
@{$$PtHash{Out}->{DSCHED}->{FCT_TST_FID}} = ();


# process all scheduled FId
foreach $name (@{$$PtHash{Out}->{DSCHED}->{SCHED}})
{
    if(exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND})
    {
        if(&trim($$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND}->{content}) eq 0)
        {
            # store checked value
            $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND_CHECKED}->{content} = '0';
        }

        elsif(&trim($$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND}->{content}) eq 1)
        {
            # store checked value
            $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND_CHECKED}->{content} = '1';

            # store number of FId in array FCT_TST_FID
            push  @{$$PtHash{Out}->{DSCHED}->{FCT_TST_FID}}, $$PtHash{Out}->{FIDS}->{$name}->{ELEMENT_NAME}->{content};
        }

        else # if value is neither 0 nor 1
        {
            # store standard value
            $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ON_TESTER_DEMAND_CHECKED}->{content} = '0';

            # warning:
            &processLog("The value of DSM_ON_TESTER_DEMAND for FId \"$name\" is not valid. It indicates "
                       ."whether this FId gets a priority offset while swift test is active. "
                       ."As a result of the invalid value DSCHED_xFctTst_CA can not be set up."
                       ,$$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module}, 'DSM_FId_InvOnTstDemand');
        }
    }
}


# Checking whether calibrated number of DSCHED_xFctTstFId_CA elements is greater than really existing ones.
# This is only relevant if DSCHED_xFctTstFId_CA is set to READ-WRITE
my $ref = $$PtHash{DSM}->{DSM_CONF}->{OPTIONS};

# if READ-WRITE is set
if (!$$ref{DSM_CONF_READONLY_LABELS}{DSCHED_FCTTST})
{
    # calibrated number of elements greater than existing number of elements
    if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_DSCHED_FKTTST}->{content} > @{$$PtHash{Out}->{DSCHED}->{FCT_TST_FID}})
    {
        # filling up additional elements at the end of DSCHED_xFctTstFId_CA with "FId_Unused"
        for (   my $iFctTst = @{$$PtHash{Out}->{DSCHED}->{FCT_TST_FID}};
                $iFctTst < $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_DSCHED_FKTTST}->{content};
                $iFctTst++ )
        {
            # store 'FId_Unused' in array FCT_TST_FID
            push  @{$$PtHash{Out}->{DSCHED}->{FCT_TST_FID}}, 'FId_Unused';
        }
    }
}

# ensure that DSM_CONF_SIZE_DSCHED_FKTTST == size of array DSCHED_xFctTstFId_CA
$$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_DSCHED_FKTTST}->{content} = @{$$PtHash{Out}->{DSCHED}->{FCT_TST_FID}};



##############################################
# handle exclusions
##############################################


my $fidNamePosCut = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_POS_DSCHED_EXCL_FID_CUT}->{content};
my $fidNameAllowedLength = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_DSCHED_EXCL_FID}->{content};

# check whether cut position makes sense
if ($fidNamePosCut >= $fidNameAllowedLength)
{
    &errorLog("Shortening the fid names to set up the labels of DSCHED_Excl caused an error. "
             ."The cutting position DSM_CONF_POS_DSCHED_EXCL_FID_CUT has to be smaller than the \n"
             ."length of the fid names defined in DSM_CONF_SIZE_DSCHED_EXCL_FID. "
             ."Please check and change the configuration of these parameters.",
             '','','DSM_Conf_Inconsist');
}


## shorten FId names
# making sure array exists
@{$$PtHash{Out}->{DSCHED}->{SCHED_SHORTENED_FID}} = ();

foreach $name (@{$$PtHash{Out}->{DSCHED}->{SCHED}})
{
    # cut off "FId_"
    my $fidNameShortened_s = $name;
    $fidNameShortened_s =~ s/^FI[D|d]_//;


    # shorten FId name in case it is too long and insert an underline at the position where the name is shortened
    if (length($fidNameShortened_s) > $fidNameAllowedLength)
    {
        my $fidNameShortenedPart1 = substr($fidNameShortened_s, 0, $fidNamePosCut);
        my $fidNameShortenedPart2 = substr($fidNameShortened_s, length($fidNameShortened_s) - ($fidNameAllowedLength - $fidNamePosCut - 1) );
        $fidNameShortened_s = $fidNameShortenedPart1."_".$fidNameShortenedPart2;
    }

    # checking whether shortened FId names are still unique
    if (exists $$PtHash{Out}->{DSCHED}->{SCHED_SHORTENED_FID_CHECK}->{$fidNameShortened_s})
    {
        &errorLog("The shortened labels of DSCHED_Excl are not unique any more "
                 ."(e.g. FId original: $name, FId shortened: $fidNameShortened_s)\n"
                 ."Please check and change the configuration parameters "
                 ."DSM_CONF_SIZE_DSCHED_EXCL_FID and DSM_CONF_POS_DSCHED_EXCL_FID_CUT.",
                 '','','DSM_FId_ExclNotUnique');
    }
    else
    {
        $$PtHash{Out}->{DSCHED}->{SCHED_SHORTENED_FID_CHECK}->{$fidNameShortened_s} = 1;
    }


    push  @{$$PtHash{Out}->{DSCHED}->{SCHED_SHORTENED_FID}}, $fidNameShortened_s;
}



# create triangular matrix to store exclusions
my $idxExclTriangMatrix_s = 0;

# making sure array exists
@{$$PtHash{Out}->{DSCHED}->{EXCLUSIVE_FIDS}} = ();

for (my $idxFId1_s=0; $idxFId1_s < ($$PtHash{Out}->{DSCHED}->{MAX_SCHED_WO_ACKN}) - 1; $idxFId1_s++)
{
    my $fidNameShortened1_s = $$PtHash{Out}->{DSCHED}->{SCHED_SHORTENED_FID}->[$idxFId1_s];
    for (my $idxFId2_s = $idxFId1_s + 1; $idxFId2_s < ($$PtHash{Out}->{DSCHED}->{MAX_SCHED_WO_ACKN}) - 1; $idxFId2_s++)
    {
        my $fidNameShortened2_s = $$PtHash{Out}->{DSCHED}->{SCHED_SHORTENED_FID}->[$idxFId2_s];

        # create hash
        # store name of relationship between both fids
        $$PtHash{Out}->{DSCHED}->{EXCLUSIVE_FIDS}->[$idxExclTriangMatrix_s]->{RELATION} = $fidNameShortened1_s."_".$fidNameShortened2_s;
        # set all relationships to 0 (= not exclusive)
        $$PtHash{Out}->{DSCHED}->{EXCLUSIVE_FIDS}->[$idxExclTriangMatrix_s]->{EXCLUSIVE} = 0;
        # store both fid names
        $$PtHash{Out}->{DSCHED}->{EXCLUSIVE_FIDS}->[$idxExclTriangMatrix_s]->{FID_A} = $$PtHash{Out}->{DSCHED}->{SCHED}[$idxFId1_s];
        $$PtHash{Out}->{DSCHED}->{EXCLUSIVE_FIDS}->[$idxExclTriangMatrix_s]->{FID_B} = $$PtHash{Out}->{DSCHED}->{SCHED}[$idxFId2_s];

        $idxExclTriangMatrix_s++;
    }
}

# entering all found exlusions into triangular matrix
foreach $name (@{$$PtHash{Out}->{DSCHED}->{SCHED}})
{
    my $fidNameNum_s;
    my $fidExclNum_s;


    # if exclusion information exists
    if(exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}
                            ->{DSM_EXCLUSIV_FIDS})
    {
        foreach my $idxEx (@{$$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}
                            ->{DSM_EXCLUSIV_FIDS}})
        {
            if(exists $idxEx->{DSM_EXCLUSIV_FID})
            {
                # copy into local var for easy access and remove eventual blanks
                my $exclFid_s = &trim($idxEx->{DSM_EXCLUSIV_FID}->{content});


                # check whether FID exists and is a scheduled
                if (exists $$PtHash{Out}->{FIDS}->{$exclFid_s})
                {
                    if($$PtHash{Out}->{FIDS}->{$exclFid_s}->{FidNum}
                                  >= $$PtHash{Out}->{DSCHED}->{MAX_SCHED_WO_ACKN} )
                    {
                        &errorLog("DSM_EXCLUSIV_FID definition contains "
                                . "incorrect value $exclFid_s. The value has to be a scheduled FId.",
                                  $$PtHash{Out}->{FIDS}->{$exclFid_s}->{FileRef},
                                  $$PtHash{Out}->{FIDS}->{$exclFid_s}->{Module},
                                  'DSM_FId_ExclNotSched');
                    }
                    else
                    {
                        # calculating position in triangular exclusion matrix
                        $fidNameNum_s = $$PtHash{Out}->{FIDS}->{$name}->{FidNum};
                        $fidExclNum_s = $$PtHash{Out}->{FIDS}->{$exclFid_s}->{FidNum};

                        # abort if FIds are identical
                        if ($fidExclNum_s == $fidNameNum_s)
                        {
                            # warning:
                            &processLog("The FId \"$name\" is defined to be exclusive to itself. This behaviour makes no sense and is therefore not supported."
                                       ,$$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module}, 'DSM_FId_ExclSelf');
                        }

                        # normal case: set FId couple in triangular matrix as exclusive
                        else
                        {
                            if ($fidExclNum_s > $fidNameNum_s)
                            {
                                $idxExclTriangMatrix_s = 0.5*( ($fidNameNum_s - 1)*(2*($$PtHash{Out}->{DSCHED}->{MAX_SCHED_WO_ACKN} - 1) - $fidNameNum_s) ) + $fidExclNum_s - $fidNameNum_s - 1;
                            }
                            if ($fidExclNum_s < $fidNameNum_s)
                            {
                                $idxExclTriangMatrix_s = 0.5*( ($fidExclNum_s - 1)*(2*($$PtHash{Out}->{DSCHED}->{MAX_SCHED_WO_ACKN} - 1) - $fidExclNum_s) ) + $fidNameNum_s - $fidExclNum_s - 1;
                            }

                            # entering exclusion
                            $$PtHash{Out}->{DSCHED}->{EXCLUSIVE_FIDS}->[$idxExclTriangMatrix_s]->{EXCLUSIVE} = 1;
                        }
                    }
                }
                else
                {
                    &infoLog("The FId $exclFid_s does not exist, which is supposed to be exclusive to FId $name.",
                             $$PtHash{Out}->{FIDS}->{$name}->{FileRef},
                             $$PtHash{Out}->{FIDS}->{$name}->{Module},
                             'DSM_FId_UnresExcl');
                }
            }
        }
   }
}



##############################################
# handle engine mode
##############################################

if (($$PtHash{Out}->{SYSCONST}->{DSCHED_COEOM_SY} == 0)
    &&($$PtHash{Out}->{SYSCONST}->{DSCHED_COEOMEXT_SC} !=0))
{
    &errorLog("the combination of system constants "
            . "DSCHED_COEOM_SY == 0 and DSCHED_COEOMEXT_SC != 0 is not supported",'','','DSM_Conf_Inconsist');
}

elsif(($$PtHash{Out}->{SYSCONST}->{CMBTYP_SY} == $$PtHash{Out}->{SYSCONST}->{CMBTYP_DS})
    &&($$PtHash{Out}->{SYSCONST}->{DSCHED_COEOMEXT_SC} !=0))
{
    $fidEngineModes_h{'ALL'} = 0xFFFFFFFF;      # value redefined for extended operation mode
}
elsif (($$PtHash{Out}->{SYSCONST}->{CMBTYP_SY} == $$PtHash{Out}->{SYSCONST}->{CMBTYP_GS})
    &&($$PtHash{Out}->{SYSCONST}->{DSCHED_COEOMEXT_SC} !=0))
{
    &errorLog("the combination of system constants "
            . "CMBTYP_SY == CMBTYP_GS and DSCHED_COEOMEXT_SC != 0 is not supported",'','','DSM_Conf_Inconsist');
}


# process all scheduled FId
foreach $name (@{$$PtHash{Out}->{DSCHED}->{SCHED}})
{
    my $opModeMsk_s = 0; # value for DSCHED_OpModeMsk
    $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{APPROVED_ENGINE_MODES} = [];
    if (($$PtHash{Out}->{SYSCONST}->{CMBTYP_SY} == $$PtHash{Out}->{SYSCONST}->{CMBTYP_GS}) && ($$PtHash{Out}->{SYSCONST}->{GDI_SY} !=0)
        && (exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ENGINE_MODES}))
        # pre-calibrated value only for gasoline system with direct injection
    {
        foreach my $engMode_ph (@{$$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{DSM_ENGINE_MODES}})
        {
            my $engMode_s = &trim($engMode_ph->{DSM_ENGINE_MODE}->{content});
            # legacy: '' (standard in DSM and XDD) is mapped to 'ALL'
            if ($engMode_s eq '')
            {
                $engMode_s = 'ALL';
            }
            # check if the input is valid
            if (exists $fidEngineModes_h{$engMode_s})
            {
                # add engine mode to approved list
                push @{$$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{APPROVED_ENGINE_MODES}},$engMode_s;
                # add engine mode to opModeMsk_s
                $opModeMsk_s |= $fidEngineModes_h{$engMode_s};
            }
            else
            {
                &processLog("The Engine Mode $engMode_s for FId \"$name\" does not exist and will be ignored."
                           ,$$PtHash{Out}->{FIDS}->{$name}->{FileRef}
                           ,$$PtHash{Out}->{FIDS}->{$name}->{Module}
                           ,'DSM_Gen_InvContent');
            }
        }
    }
    else
    {
        # no engine mode given, it is assumed, that the FId can run in every mode
        push @{$$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{APPROVED_ENGINE_MODES}},'ALL';
        $opModeMsk_s = $fidEngineModes_h{'ALL'};
    }
    #store the OpModeMsk
    $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_SCHEDULING}->{OpModeMsk} = $opModeMsk_s;
}


##############################################
# handle inhibit information
##############################################

# for first version discard the scheduled ones; this will be added later
# set numbering reference to 1 because 0 will be identifier of unused fids
$Count = 1;

foreach $name (sort
               {
                 ${a}->{ELEMENT_NAME}->{content}
               cmp
               ${b}->{ELEMENT_NAME}->{content}
}
@{$$PtHash{DSM}->{DSM_FID}} )
{
  # copy element name into local var for easy access
  $ElemName = $name->{ELEMENT_NAME}->{content};

  # create array for approved inhibit sources
  $$PtHash{Out}->{FIDS}->{$ElemName}->{APPROVED_INHIBITED_BY} = [];

  # now take the inhibited by values and generate a list from them

  if(exists ($name ->{DSM_IS_INHIBITED_BY_NORM}))
    {
      $buffer = $name ->{DSM_IS_INHIBITED_BY_NORM};
    }
  else
    {
      $buffer = "";
    }
  # remove the white spaces within the list
  $buffer =~ s/\s*//sg;

  # remove commas in the beginning if any
  $buffer =~ s/^,//;

  #############################################################################
  # substitutions
  # the commas in the brackets should already replaced by :: to enable split into list
  # without beeing disturbed by the optional values in brackets
  # and remove empty entries from the inhibit list

  # replace DFPs
  $buffer = &replaceDFP($buffer);
  # replace sum fault pathes
  $buffer = &replaceDFC($buffer, $$PtHash{Out}->{Subs}->{SumFaultPathDFC},
                        "Replacement of SumFaultPathes in the inhibit definition of $ElemName",
                        $$PtHash{Out}->{FIDS}->{$ElemName}->{FileRef},
                        $$PtHash{Out}->{FIDS}->{$ElemName}->{Module});
  # replace Virtual DFCs
  $buffer = &replaceDFC($buffer, $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC},
                        "Replacement of Virtual DFCs in the inhibit definition of $ElemName",
                        $$PtHash{Out}->{FIDS}->{$ElemName}->{FileRef},
                        $$PtHash{Out}->{FIDS}->{$ElemName}->{Module});
  # apply CommonDFCs
  $buffer = &replaceCommonDFC($buffer);
  # remove empty entries
  $buffer = &RemoveEmptyElements($buffer);
  # remove trailing , which is unnecessary and disturbing
  $buffer =~ s/\A,//;
  # give default inhibit limits for DFCs corresponding to a DFP configured without any inhibit limit
  $buffer = &normalizeInhLst($buffer,$ElemName,
              $$PtHash{Out}->{FIDS}->{$ElemName}->{FileRef},
              $$PtHash{Out}->{FIDS}->{$ElemName}->{Module});


  if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1)
  {
      # enforced inhibits are not supported => shift all enforced inhibits to recommended
      $buffer =~ s/\{ENFORCED\}/\{RECOMMENDED\}/g;
  }


  $name ->{DSM_IS_INHIBITED_BY_NORM} = $buffer; # write information back to hash



  ###########################################################################################
  # Assign the Fid to all Inhibit sources listed in inhibited by
  # check again whether source is existing (only commonDFC and modifyFId are checked
  # up to now. Move also the attributes to the souces


  # the commas in the brackets should be already be replaced by :: by the previous processing
  # split string to list
  @ListBuf = split /,/, $buffer;
  %uniqueInhSrc = ();        # Hash to remove duplicate/redundant inhibit sources
  foreach $name2 (@ListBuf)
    {
      my $source;
      my $index;
      my $limit;
      my $category;
      my $warnhndlr;
      $warnhndlr = 0;
      &translateInhibitLimitToInternal($name2,\$source,\$index,\$limit,\$category,
             $name->{'ELEMENT_NAME'}->{'content'},$name->{FileRef}, $name->{Module},$warnhndlr);

      # check whether the source exists, if existing, add to its list.
      if(!(exists $$PtHash{Out}->{InhSources}->{$source}))
      {
          $source =~ s/::/,/sg; # replace :: with comma for correct processLog
          &processLog("Definition of Fid: " . $name ->{ELEMENT_NAME}->{content}
                      . " is incorrect.\nInhibit source $source does not exist!"
                      ,$name->{FileRef}, $name->{Module}, 'DSM_Inh_Unres');
      }
      else
      {

          ##################################################################################
          # add fid and inhibit limit - For arrays add them as an array instead of empty []#
          # This is done to handle DSM tool changes with respect to single element in array#
          ##################################################################################

          my %temp1 = ();   # Temporary hash to avoid duplicate entries in the array DSM_FID_DSMTOOL
          my %temp2 = ();   # Temporary hash to avoid duplicate entries in the array DSM_FID
          if ($$PtHash{Out}->{InhSources}->{$source}->{ElemCnt} == 1)
          {
              # only single elements or zeroth element is written
              # warning for elements greater than zero will be created in APPROVED_INHIBITED_BY check
              if (($index eq "") || ($index eq "0"))
              {
                  # index not reqd for single element
                  $buffer9 = $name -> {ELEMENT_NAME}->{content} . ":::" . $limit . ":::[]:::" . $category;

                  # Push if not already present, to avoid duplicates
                  @temp1{@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID_DSMTOOL}}} = ();
                  push (@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID_DSMTOOL}}, $buffer9)
                                                        if (!exists $temp1{$buffer9});

                  @temp2{@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID}}} = ();
                  push (@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID}}, $buffer9)
                                                        if (!exists $temp2{$buffer9});
              }
          }
          else
          {
              if ($index eq "")
              {
                  for ($loop = 0; $loop < $$PtHash{Out}->{InhSources}->{$source}->{ElemCnt}; $loop++)
                  {
                      $buffer9 = $name ->{ELEMENT_NAME}->{content} . ":::" . $limit . ":::[" . $loop . "]:::" . $category;

                      # Push if not already present, to avoid duplicates
                      @temp1{@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID_DSMTOOL}}} = ();
                      push (@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID_DSMTOOL}}, $buffer9)
                                                       if (!exists $temp1{$buffer9});

                      @temp2{@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID}}} = ();
                      push (@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID}}, $buffer9)
                                                       if (!exists $temp2{$buffer9});

                  }
              }
              else
              {
                  # Write only if index is less than element count
                  # for index not supported warning will be created in APPROVED_INHIBITED_BY check
                  if ($index < $$PtHash{Out}->{InhSources}->{$source}->{ElemCnt})
                  {
                      $buffer9 = $name ->{ELEMENT_NAME}->{content}. ":::" . $limit . ":::[" . $index . "]:::" . $category;

                      # Push if not already present, to avoid duplicates
                      @temp1{@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID_DSMTOOL}}} = ();
                      push (@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID_DSMTOOL}}, $buffer9)
                                                       if (!exists $temp1{$buffer9});

                      @temp2{@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID}}} = ();
                      push (@{$$PtHash{Out}->{InhSources}->{$source}->{DSM_FID}}, $buffer9)
                                                       if (!exists $temp2{$buffer9});

                  }

              }

          }
          # add approved inhibit source into list of FIDS
          if ($index eq "")
            {
              $buffer9 = $source;
            }
          else
            {
              $buffer9 = $source . "_" . $index;
            }

          #replacement of arrays
          my $elements = &replaceArray($buffer9);

          # check if element exists (needed to remove elements with array index higher
          # than number of elements in the array
          my @elements_a = split /,/, $elements;
          foreach my $inhibitSource (@elements_a)
          {
            if (&doesElementExist($inhibitSource))
            {
                my $key = $inhibitSource . $limit . $category;
                if(!exists $uniqueInhSrc{$key})
                {
                    # add to the hash which is used to remove duplicate Inh sources
                    $uniqueInhSrc{$key} = ();

                    # append inhibit limit and category
                    $inhibitSource .= "," . $limit . "," . $category;
                    push @{$$PtHash{Out}->{FIDS}->{$ElemName}->{APPROVED_INHIBITED_BY}},$inhibitSource;
                }
                else
                {
                    my $temp = $name2;     # temporary buffer
                    # to change _ to [] for index; for eg : DFC_TestArray_3 to DFC_TestArray[3]
                    $inhibitSource =~ s/_$index$/[$index]/sg;
                    $temp =~ s/::/,/sg;    # replace :: with comma for correct processLog
                    $temp =~ m/\(.*?\)/sg; # Pattern match the inhibit condition(round brackets with limits)

                    $inhibitSource .= $&;  # Append the previous match to the source for proper log

                    &infoLog("Redundant inhibit source $inhibitSource defined for FId "
                                . "$ElemName is ignored." , $name->{FileRef} , $name->{Module}, 'DSM_Inh_Double');
                }
            }
            else
            {
                $inhibitSource =~ s/::/,/sg; # replace :: with comma for correct processLog
                &processLog("Definition of Fid: " . $name ->{ELEMENT_NAME}->{content}
                             . " is incorrect.\nInhibit source $inhibitSource does not exist!"
                             ,$name->{FileRef}, $name->{Module}, 'DSM_Inh_Unres');
            }
          }
      }
    }
  }

############################################################################
# DSMTOOL_MODIFY_INH
# new format for DSMTOOL modifications, introduce for XDI
#
# DSMTOOL should not define more than one modification rule for one element,
# therefore no sequence dependencies of the modifications

########################
# DSMTOOL_MODIFY_INH_DFC
    if (exists $$PtHash{DSM}->{DSMTOOL_MODIFY_INH_DFC})
    {
        foreach my $modDFC_ph (@{$$PtHash{DSM}->{DSMTOOL_MODIFY_INH_DFC}})
        {
            # get the DFC name
            if (!exists $modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_NAME})
            {
                &processLog("In DSMTOOL_MODIFY_INH_DFC required tag DSMTOOL_MODIFY_INH_DFC_NAME missing."
                            ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                next;
            }
            my $dfcName_s = &trim($modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_NAME}->{content});

            #check if element exists
            if (!exists $$PtHash{Out}->{Elements}->{$dfcName_s})
            {
                &processLog("$dfcName_s refered in DSMTOOL_MODIFY_INH_DFC_NAME does not exists.\n"
                           ."DSMTOOL_MODIFY_INH_DFC modifications will be ignored."
                            ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_UnresInh');
                next;
            }

            #determine base name (needed for arrays)
            my $dfcNameBase_s = $dfcName_s;
            my $arrayIndex_s = "";
            if ($$PtHash{Out}->{Elements}->{$dfcName_s}->{ElemCnt} > 1)
            {
                #remove array index
                $dfcNameBase_s =~ s/_(\d+)$//;
                $arrayIndex_s = $1;
            }

            #check if the element is a DFC
            if (!exists $$PtHash{Out}->{DFCbyName}->{$dfcNameBase_s})
            {
                &processLog("$dfcName_s refered in DSMTOOL_MODIFY_INH_DFC_NAME is not a DFC."
                            ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                next;
            }

            #DSMTOOL_MODIFY_INH_DFC_ADD
            if (exists $modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_ADD})
            {
                foreach my $modFID_ph (@{$modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_ADD}})
                {
                    #get FID name
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_ADD_FID})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_ADD for $dfcName_s required tag DSMTOOL_MODIFY_INH_DFC_ADD_FID is missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $fidName_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_ADD_FID}->{content});

                    #check if FID exists
                    if (!exists $$PtHash{Out}->{FIDS}->{$fidName_s})
                    {
                        &processLog("$fidName_s refered in DSMTOOL_MODIFY_INH_DFC_ADD_FID for modify inhibit data of $dfcName_s does not exist.\n"
                                   ."DSMTOOL_MODIFY_INH_DFC_ADD modification will be ignored."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_FIdNotExist');
                        next;
                    }

                    #inhibit limit
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_ADD_LIMIT})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_ADD required tag DSMTOOL_MODIFY_INH_DFC_ADD_LIMIT for modify inhibit data between $dfcName_s and $fidName_s is missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhLim_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_ADD_LIMIT}->{content});
                    #check for valid limit
                    if (!exists $dfcInhLimDSMTOOL_h{$inhLim_s})
                    {
                        &processLog("Value $inhLim_s for DSMTOOL_MODIFY_INH_DFC_ADD_LIMIT for modify inhibit data between $dfcName_s and $fidName_s is invalid."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    #transfer inhibit limit to internal format
                    my $inhLimInt_s = $InhConditionDFC{'('.$inhLim_s.')'};

                    #category
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_ADD_CATEGORY})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_ADD required tag DSMTOOL_MODIFY_INH_DFC_ADD_CATEGORY for modify inhibit data between $dfcName_s and $fidName_s is missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhCat_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_ADD_CATEGORY}->{content});
                    if (($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1) && ($inhCat_s eq 'ENFORCED'))
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_ADD_CATEGORY value 'ENFORCED' is used for modify inhibit data between $dfcName_s and $fidName_s.\n"
                                   ."ENFORCED not supported by DSM configuration."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        $inhCat_s = 'RECOMMENDED';
                    }
                    #check for valid category
                    if (!exists $inhCategorySupported_h{$inhCat_s})
                    {
                        &processLog("Value $inhCat_s for DSMTOOL_MODIFY_INH_DFC_ADD_CATEGORY for modify inhibit data between $dfcName_s and $fidName_s is invalid."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #add the inhibit relation
                    my $approvedInhibit_s = $dfcName_s . ',' . $inhLimInt_s . ',' . $inhCat_s;
                    push @{$$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY}}, $approvedInhibit_s;

                    my $inhSources_s = $fidName_s . ':::' . $inhLimInt_s . ':::[' . $arrayIndex_s . ']:::' . $inhCat_s;
                    push @{$$PtHash{Out}->{InhSources}->{$dfcNameBase_s}->{DSM_FID_DSMTOOL}}, $inhSources_s;
                }
            }

            #DSMTOOL_MODIFY_INH_DFC_SUB
            if (exists $modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_SUB})
            {
                foreach my $modFID_ph (@{$modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_SUB}})
                {
                    #get FID name
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_SUB_FID})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_SUB for $dfcName_s required tag DSMTOOL_MODIFY_INH_DFC_SUB_FID missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $fidName_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_SUB_FID}->{content});

                    #check if FID exists
                    if (!exists $$PtHash{Out}->{FIDS}->{$fidName_s})
                    {
                        &processLog("$fidName_s refered in DSMTOOL_MODIFY_INH_DFC_SUB_FID for modify inhibit data of $dfcName_s does not exist.\n"
                                   ."DSMTOOL_MODIFY_INH_DFC_SUB modification will be ignored."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_FIdNotExist');
                        next;
                    }

                    #inhibit limit
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_SUB_LIMIT})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_SUB required tag DSMTOOL_MODIFY_INH_DFC_SUB_LIMIT for modify inhibit data between $dfcName_s and $fidName_s missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhLim_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_SUB_LIMIT}->{content});
                    #check for valid limit
                    if (!exists $dfcInhLimDSMTOOL_h{$inhLim_s})
                    {
                        &processLog("Value $inhLim_s for DSMTOOL_MODIFY_INH_DFC_SUB_LIMIT for modify inhibit data between $dfcName_s and $fidName_s is invalid."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    #transfer inhibit limit to internal format
                    my $inhLimInt_s = $InhConditionDFC{'('.$inhLim_s.')'};

                    #category
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_SUB_CATEGORY})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_SUB required tag DSMTOOL_MODIFY_INH_DFC_SUB_CATEGORY for modify inhibit data between $dfcName_s and $fidName_s missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhCat_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_SUB_CATEGORY}->{content});
                    if (($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1) && ($inhCat_s eq 'ENFORCED'))
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_SUB_CATEGORY value 'ENFORCED' is used for modify inhibit data between $dfcName_s and $fidName_s.\n"
                                   ."ENFORCED not supported by DSM configuration."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        $inhCat_s = 'RECOMMENDED';
                    }
                    #check for valid category
                    if (!exists $inhCategorySupported_h{$inhCat_s})
                    {
                        &processLog("Value $inhCat_s for DSMTOOL_MODIFY_INH_DFC_SUB_CATEGORY for modify inhibit data between $dfcName_s and $fidName_s is invalid."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #remove the inhibit relation
                    my $approvedInhibit_s = $dfcName_s . ',' . $inhLimInt_s . ',' . $inhCat_s;
                    #search if the inhibit relation is existing
                    my $found_s = 0;
                    my $approvedInhibitedBy_pa = $$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY};
                    for (my $i = 0; $i < @$approvedInhibitedBy_pa; $i++)
                    {
                        if (@$approvedInhibitedBy_pa[$i] eq $approvedInhibit_s)
                        {
                            $found_s = 1;
                            #remove inhibit
                            splice (@$approvedInhibitedBy_pa, $i, 1);
                            last;
                        }
                    }
                    #remove inhibit in InhSources
                    my $inhSources_s = $fidName_s . ':::' . $inhLimInt_s . ':::[' . $arrayIndex_s . ']:::' . $inhCat_s;
                    my $found2_s = 0;
                    my $inhSourcesDSMTOOL_pa = $$PtHash{Out}->{InhSources}->{$dfcNameBase_s}->{DSM_FID_DSMTOOL};
                    for (my $j = 0; $j < @$inhSourcesDSMTOOL_pa; $j++)
                    {
                        if (@$inhSourcesDSMTOOL_pa[$j] eq $inhSources_s)
                        {
                            $found2_s = 1;
                            splice (@$inhSourcesDSMTOOL_pa, $j, 1);
                            last;
                        }
                    }
                    if ($found_s != $found2_s)
                    {
                        &processLog("Internal Error in DSM configuration, APPROVED_INHIBITED_BY and DSM_FID_DSMTOOL are not consistent",,,'DSM_Tool_Error');
                    }
                    if (!$found_s)
                    {
                        &processLog("The in DSMTOOL_MODIFY_INH_DFC_SUB defined inhibit cannot be removed from $dfcName_s, because it does not exist.\n"
                                   ."    FID:      $fidName_s\n"
                                   ."    Limit:    $inhLim_s\n"
                                   ."    Category: $inhCat_s"
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_InhNotExist');
                    }
                }
            }

            #DSMTOOL_MODIFY_INH_DFC_MOVE
            if (exists $modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE})
            {
                foreach my $modFID_ph (@{$modDFC_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE}})
                {
                    #get FID name
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE_FID})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_MOVE for $dfcName_s required tag DSMTOOL_MODIFY_INH_DFC_MOVE_FID missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $fidName_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE_FID}->{content});

                    #check if FID exists
                    if (!exists $$PtHash{Out}->{FIDS}->{$fidName_s})
                    {
                        &processLog("$fidName_s refered in DSMTOOL_MODIFY_INH_DFC_MOVE_FID for modify inhibit data of $dfcName_s does not exist.\n"
                                   ."DSMTOOL_MODIFY_INH_DFC_MOVE modification will be ignored."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_FIdNotExist');
                        next;
                    }

                    #check if enforced inhibits are supported
                    if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1)
                    {
                        &processLog("Feature DSMTOOL_MODIFY_INH_DFC_MOVE is used for modify inhibit data between $dfcName_s and $fidName_s.\n"
                                   ."Split of inhibits in ENFORCED and RECOMMENDED is not supported by DSM configuration."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #inhibit limit
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE_LIMIT})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_MOVE required tag DSMTOOL_MODIFY_INH_DFC_MOVE_LIMIT for modify inhibit data between $dfcName_s and $fidName_s missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhLim_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE_LIMIT}->{content});
                    #check for valid limit
                    if (!exists $dfcInhLimDSMTOOL_h{$inhLim_s})
                    {
                        &processLog("Value $inhLim_s for DSMTOOL_MODIFY_INH_DFC_MOVE_LIMIT for modify inhibit data between $dfcName_s and $fidName_s is invalid."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    #transfer inhibit limit to internal format
                    my $inhLimInt_s = $InhConditionDFC{'('.$inhLim_s.')'};

                    #category
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE_CATEGORY})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DFC_MOVE required tag DSMTOOL_MODIFY_INH_DFC_MOVE_CATEGORY for modify inhibit data between $dfcName_s and $fidName_s missing."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhCat_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DFC_MOVE_CATEGORY}->{content});
                    #check for valid category
                    if (!exists $inhCategorySupported_h{$inhCat_s})
                    {
                        &processLog("Value $inhCat_s for DSMTOOL_MODIFY_INH_DFC_MOVE_CATEGORY for modify inhibit data between $dfcName_s and $fidName_s is invalid."
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #change the category of the inhibit relation
                    my $approvedInhibit_s = $dfcName_s . ',' . $inhLimInt_s . ',' . $inhCat_s;
                    #search if the inhibit relation is existing
                    my $found_s = 0;
                    my $approvedInhibitedBy_pa = $$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY};
                    for (my $i = 0; $i < @$approvedInhibitedBy_pa; $i++)
                    {
                        if (@$approvedInhibitedBy_pa[$i] eq $approvedInhibit_s)
                        {
                            $found_s = 1;
                            #change category
                            if ($inhCat_s eq 'ENFORCED')
                            {
                                @$approvedInhibitedBy_pa[$i] =~ s/ENFORCED$/RECOMMENDED/;
                            }
                            else
                            {
                                @$approvedInhibitedBy_pa[$i] =~ s/RECOMMENDED$/ENFORCED/;
                            }
                            last;
                        }
                    }
                    my $inhSources_s = $fidName_s . ':::' . $inhLimInt_s . ':::[' . $arrayIndex_s . ']:::' . $inhCat_s;
                    my $found2_s = 0;
                    my $inhSourcesDSMTOOL_pa = $$PtHash{Out}->{InhSources}->{$dfcNameBase_s}->{DSM_FID_DSMTOOL};
                    for (my $j = 0; $j < @$inhSourcesDSMTOOL_pa; $j++)
                    {
                        if (@$inhSourcesDSMTOOL_pa[$j] eq $inhSources_s)
                        {
                            $found2_s = 1;
                            #change category
                            if ($inhCat_s eq 'ENFORCED')
                            {
                                @$inhSourcesDSMTOOL_pa[$j] =~ s/ENFORCED$/RECOMMENDED/;
                            }
                            else
                            {
                                @$inhSourcesDSMTOOL_pa[$j] =~ s/RECOMMENDED$/ENFORCED/;
                            }
                            last;
                        }
                    }
                    if ($found_s != $found2_s)
                    {
                        &processLog("Internal Error in DSM configuration, APPROVED_INHIBITED_BY and DSM_FID_DSMTOOL are not consistent",,,'DSM_Tool_Error');
                    }
                    if (!$found_s)
                    {
                        &processLog("The category for the in DSMTOOL_MODIFY_INH_DFC_MOVE defined inhibit cannot be changed for $dfcName_s, because it does not exist.\n"
                                   ."    FID:      $fidName_s\n"
                                   ."    Limit:    $inhLim_s\n"
                                   ."    Category: $inhCat_s"
                                    ,$modDFC_ph->{FileRef}, $modDFC_ph->{Module}, 'DSM_Tool_InhNotExist');
                    }
                }
            }
        }
    }

########################
# DSMTOOL_MODIFY_INH_DSQ
    if (exists $$PtHash{DSM}->{DSMTOOL_MODIFY_INH_DSQ})
    {
        foreach my $modDSQ_ph (@{$$PtHash{DSM}->{DSMTOOL_MODIFY_INH_DSQ}})
        {
            # get the DSQ name
            if (!exists $modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_NAME})
            {
                &processLog("In DSMTOOL_MODIFY_INH_DSQ required tag DSMTOOL_MODIFY_INH_DSQ_NAME missing."
                            ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                next;
            }
            my $dsqName_s = &trim($modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_NAME}->{content});

            #check if element exists
            if (!exists $$PtHash{Out}->{Elements}->{$dsqName_s})
            {
                &processLog("$dsqName_s refered in DSMTOOL_MODIFY_INH_DSQ_NAME does not exists.\n"
                           ."DSMTOOL_MODIFY_INH_DSQ modifications will be ignored."
                            ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_UnresInh');
                next;
            }

            #determine base name (needed for arrays)
            my $dsqNameBase_s = $dsqName_s;
            my $arrayIndex_s = "";
            if ($$PtHash{Out}->{Elements}->{$dsqName_s}->{ElemCnt} > 1)
            {
                #remove array index
                $dsqNameBase_s =~ s/_(\d+)$//;
                $arrayIndex_s = $1;
            }

            #check if the element is a DSQ
            if (!exists $$PtHash{Out}->{DSQbyName}->{$dsqNameBase_s})
            {
                &processLog("$dsqName_s refered in DSMTOOL_MODIFY_INH_DSQ_NAME is not a DSQ."
                            ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                next;
            }

            #DSMTOOL_MODIFY_INH_DSQ_ADD
            if (exists $modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD})
            {
                foreach my $modFID_ph (@{$modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD}})
                {
                    #get FID name
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD_FID})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_ADD for $dsqName_s required tag DSMTOOL_MODIFY_INH_DSQ_ADD_FID missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $fidName_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD_FID}->{content});

                    #check if FID exists
                    if (!exists $$PtHash{Out}->{FIDS}->{$fidName_s})
                    {
                        &processLog("$fidName_s refered in DSMTOOL_MODIFY_INH_DSQ_ADD_FID for modify inhibit data of $dsqName_s does not exist.\n"
                                   ."DSMTOOL_MODIFY_INH_DSQ_ADD modification will be ignored."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_FIdNotExist');
                        next;
                    }

                    #inhibit limit
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD_LIMIT})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_ADD required tag DSMTOOL_MODIFY_INH_DSQ_ADD_LIMIT for modify inhibit data between $dsqName_s and $fidName_s missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhLim_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD_LIMIT}->{content});
                    #check for valid limit
                    if (!exists $dsqInhLimDSMTOOL_h{$inhLim_s})
                    {
                        &processLog("Value $inhLim_s for DSMTOOL_MODIFY_INH_DSQ_ADD_LIMIT for modify inhibit data between $dsqName_s and $fidName_s is invalid."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    #transfer inhibit limit to internal format (internal verbal state 'DQ16' necessary to support "No_Inhibit")
                    my $inhLimInt_s = $InhConditionDSQ{'DQ'.$dsqInhLimDSMTOOL_h{$inhLim_s}};

                    #category
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD_CATEGORY})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_ADD required tag DSMTOOL_MODIFY_INH_DSQ_ADD_CATEGORY for modify inhibit data between $dsqName_s and $fidName_s missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhCat_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_ADD_CATEGORY}->{content});
                    if (($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1) && ($inhCat_s eq 'ENFORCED'))
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_ADD_CATEGORY value 'ENFORCED' is used for modify inhibit data between $dsqName_s and $fidName_s.\n"
                                   ."ENFORCED not supported by DSM configuration."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        $inhCat_s = 'RECOMMENDED';
                    }
                    #check for valid category
                    if (!exists $inhCategorySupported_h{$inhCat_s})
                    {
                        &processLog("Value $inhCat_s for DSMTOOL_MODIFY_INH_DSQ_ADD_CATEGORY for modify inhibit data between $dsqName_s and $fidName_s is invalid."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #add the inhibit relation
                    my $approvedInhibit_s = $dsqName_s . ',' . $inhLimInt_s . ',' . $inhCat_s;
                    push @{$$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY}}, $approvedInhibit_s;

                    my $inhSources_s = $fidName_s . ':::' . $inhLimInt_s . ':::[' . $arrayIndex_s . ']:::' . $inhCat_s;
                    push @{$$PtHash{Out}->{InhSources}->{$dsqNameBase_s}->{DSM_FID_DSMTOOL}}, $inhSources_s;
                }
            }

            #DSMTOOL_MODIFY_INH_DSQ_SUB
            if (exists $modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB})
            {
                foreach my $modFID_ph (@{$modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB}})
                {
                    #get FID name
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB_FID})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_SUB for $dsqName_s required tag DSMTOOL_MODIFY_INH_DSQ_SUB_FID missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $fidName_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB_FID}->{content});

                    #check if FID exists
                    if (!exists $$PtHash{Out}->{FIDS}->{$fidName_s})
                    {
                        &processLog("$fidName_s refered in DSMTOOL_MODIFY_INH_DSQ_SUB_FID for modify inhibit data of $dsqName_s does not exist.\n"
                                   ."DSMTOOL_MODIFY_INH_DSQ_SUB modification will be ignored."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_FIdNotExist');
                        next;
                    }

                    #inhibit limit
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB_LIMIT})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_SUB required tag DSMTOOL_MODIFY_INH_DSQ_SUB_LIMIT for modify inhibit data between $dsqName_s and $fidName_s missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhLim_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB_LIMIT}->{content});
                    #check for valid limit
                    if (!exists $dsqInhLimDSMTOOL_h{$inhLim_s})
                    {
                        &processLog("Value $inhLim_s for DSMTOOL_MODIFY_INH_DSQ_SUB_LIMIT for modify inhibit data between $dsqName_s and $fidName_s is invalid."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    #transfer inhibit limit to internal format (internal verbal state 'DQ16' necessary to support "No_Inhibit")
                    my $inhLimInt_s = $InhConditionDSQ{'DQ'.$dsqInhLimDSMTOOL_h{$inhLim_s}};

                    #category
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB_CATEGORY})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_SUB required tag DSMTOOL_MODIFY_INH_DSQ_SUB_CATEGORY for modify inhibit data between $dsqName_s and $fidName_s missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhCat_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_SUB_CATEGORY}->{content});
                    if (($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1) && ($inhCat_s eq 'ENFORCED'))
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_SUB_CATEGORY value 'ENFORCED' is used for modify inhibit data between $dsqName_s and $fidName_s.\n"
                                   ."ENFORCED not supported by DSM configuration."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        $inhCat_s = 'RECOMMENDED';
                    }
                    #check for valid category
                    if (!exists $inhCategorySupported_h{$inhCat_s})
                    {
                        &processLog("Value $inhCat_s for DSMTOOL_MODIFY_INH_DSQ_SUB_CATEGORY for modify inhibit data between $dsqName_s and $fidName_s is invalid."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #remove the inhibit relation
                    my $approvedInhibit_s = $dsqName_s . ',' . $inhLimInt_s . ',' . $inhCat_s;
                    #search if the inhibit relation is existing
                    my $found_s = 0;
                    my $approvedInhibitedBy_pa = $$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY};
                    for (my $i = 0; $i < @$approvedInhibitedBy_pa; $i++)
                    {
                        if (@$approvedInhibitedBy_pa[$i] eq $approvedInhibit_s)
                        {
                            $found_s = 1;
                            #remove inhibit
                            splice (@$approvedInhibitedBy_pa, $i, 1);
                            last;
                        }
                    }
                    #remove inhibit in InhSources
                    my $inhSources_s = $fidName_s . ':::' . $inhLimInt_s . ':::[' . $arrayIndex_s . ']:::' . $inhCat_s;
                    my $found2_s = 0;
                    my $inhSourcesDSMTOOL_pa = $$PtHash{Out}->{InhSources}->{$dsqNameBase_s}->{DSM_FID_DSMTOOL};
                    for (my $j = 0; $j < @$inhSourcesDSMTOOL_pa; $j++)
                    {
                        if (@$inhSourcesDSMTOOL_pa[$j] eq $inhSources_s)
                        {
                            $found2_s = 1;
                            splice (@$inhSourcesDSMTOOL_pa, $j, 1);
                            last;
                        }
                    }
                    if ($found_s != $found2_s)
                    {
                        &processLog("Internal Error in DSM configuration, APPROVED_INHIBITED_BY and DSM_FID_DSMTOOL are not consistent",,,'DSM_Tool_Error');
                    }
                    if (!$found_s)
                    {
                        &processLog("The in DSMTOOL_MODIFY_INH_DSQ_SUB defined inhibit cannot be removed from $dsqName_s, because it does not exist.\n"
                                   ."    FID:      $fidName_s\n"
                                   ."    Limit:    $inhLim_s\n"
                                   ."    Category: $inhCat_s"
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_InhNotExist');
                    }
                }
            }

            #DSMTOOL_MODIFY_INH_DSQ_MOVE
            if (exists $modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE})
            {
                foreach my $modFID_ph (@{$modDSQ_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE}})
                {
                    #get FID name
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE_FID})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_MOVE for $dsqName_s required tag DSMTOOL_MODIFY_INH_DSQ_MOVE_FID missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $fidName_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE_FID}->{content});

                    #check if FID exists
                    if (!exists $$PtHash{Out}->{FIDS}->{$fidName_s})
                    {
                        &processLog("$fidName_s refered in DSMTOOL_MODIFY_INH_DSQ_MOVE_FID for modify inhibit data of $dsqName_s does not exist.\n"
                                   ."DSMTOOL_MODIFY_INH_DSQ_MOVE modification will be ignored."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_FIdNotExist');
                        next;
                    }

                    #check if recommended inhibits are supported
                    if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1)
                    {
                        &processLog("Feature DSMTOOL_MODIFY_INH_DSQ_MOVE is used for modify inhibit data between $dsqName_s and $fidName_s.\n"
                                   ."RECOMMENDED not supported by DSM configuration."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #inhibit limit
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE_LIMIT})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_MOVE required tag DSMTOOL_MODIFY_INH_DSQ_MOVE_LIMIT for modify inhibit data between $dsqName_s and $fidName_s missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhLim_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE_LIMIT}->{content});
                    #check for valid limit
                    if (!exists $dsqInhLimDSMTOOL_h{$inhLim_s})
                    {
                        &processLog("Value $inhLim_s for DSMTOOL_MODIFY_INH_DSQ_MOVE_LIMIT for modify inhibit data between $dsqName_s and $fidName_s is invalid."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    #transfer inhibit limit to internal format  (internal verbal state 'DQ16' necessary to support "No_Inhibit")
                    my $inhLimInt_s = $InhConditionDSQ{'DQ'.$dsqInhLimDSMTOOL_h{$inhLim_s}};

                    #category
                    if (!exists $modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE_CATEGORY})
                    {
                        &processLog("In DSMTOOL_MODIFY_INH_DSQ_MOVE required tag DSMTOOL_MODIFY_INH_DSQ_MOVE_CATEGORY for modify inhibit data between $dsqName_s and $fidName_s missing."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }
                    my $inhCat_s = &trim($modFID_ph->{DSMTOOL_MODIFY_INH_DSQ_MOVE_CATEGORY}->{content});
                    #check for valid category
                    if (!exists $inhCategorySupported_h{$inhCat_s})
                    {
                        &processLog("Value $inhCat_s for DSMTOOL_MODIFY_INH_DSQ_MOVE_CATEGORY for modify inhibit data between $dsqName_s and $fidName_s is invalid."
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_Error');
                        next;
                    }

                    #change the category of the inhibit relation
                    my $approvedInhibit_s = $dsqName_s . ',' . $inhLimInt_s . ',' . $inhCat_s;
                    #search if the inhibit relation is existing
                    my $found_s = 0;
                    my $approvedInhibitedBy_pa = $$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY};
                    for (my $i = 0; $i < @$approvedInhibitedBy_pa; $i++)
                    {
                        if (@$approvedInhibitedBy_pa[$i] eq $approvedInhibit_s)
                        {
                            $found_s = 1;
                            #change category
                            if ($inhCat_s eq 'ENFORCED')
                            {
                                @$approvedInhibitedBy_pa[$i] =~ s/ENFORCED$/RECOMMENDED/;
                            }
                            else
                            {
                                @$approvedInhibitedBy_pa[$i] =~ s/RECOMMENDED$/ENFORCED/;
                            }
                            last;
                        }
                    }
                    my $inhSources_s = $fidName_s . ':::' . $inhLimInt_s . ':::[' . $arrayIndex_s . ']:::' . $inhCat_s;
                    my $found2_s = 0;
                    my $inhSourcesDSMTOOL_pa = $$PtHash{Out}->{InhSources}->{$dsqNameBase_s}->{DSM_FID_DSMTOOL};
                    for (my $j = 0; $j < @$inhSourcesDSMTOOL_pa; $j++)
                    {
                        if (@$inhSourcesDSMTOOL_pa[$j] eq $inhSources_s)
                        {
                            $found2_s = 1;
                            #change category
                            if ($inhCat_s eq 'ENFORCED')
                            {
                                @$inhSourcesDSMTOOL_pa[$j] =~ s/ENFORCED$/RECOMMENDED/;
                            }
                            else
                            {
                                @$inhSourcesDSMTOOL_pa[$j] =~ s/RECOMMENDED$/ENFORCED/;
                            }
                            last;
                        }
                    }
                    if ($found_s != $found2_s)
                    {
                        &processLog("Internal Error in DSM configuration, APPROVED_INHIBITED_BY and DSM_FID_DSMTOOL are not consistent",,,'DSM_Tool_Error');
                    }
                    if (!$found_s)
                    {
                        &processLog("The category for the in DSMTOOL_MODIFY_INH_DSQ_MOVE defined inhibit cannot be changed for $dsqName_s, because it does not exist.\n"
                                   ."    FID:      $fidName_s\n"
                                   ."    Limit:    $inhLim_s\n"
                                   ."    Category: $inhCat_s"
                                    ,$modDSQ_ph->{FileRef}, $modDSQ_ph->{Module}, 'DSM_Tool_InhNotExist');
                    }
                }
            }
        }
    }


##########################
# Now create the complete Inhibit matrix with with pointers
# init ihibit pointer counter with starting value

    #sort the inhibit data, that the inhibit parameters are filled sorted
    foreach my $dfcName_s (keys %{$$PtHash{Out}->{InhSources}})
    {
        # sort @{$$PtHash{Out}->{InhSources}->{$dfcName_s}->{DSM_FID/DSM_FID_DSMTOOL}}
        #     using the Perl programming idiom "Schwartzian Transform" (e.g. http://en.wikipedia.org/wiki/Schwartzian_transform)
        # hierarchical sort after
        #     1. name
        #     2. inhibit limit
        #     3. array index (alphabetical, because the array index is in brackets [2],
        #                     is OK because sorting of array index is not directly relevant,
        #                     because the inhibits are distributed to the different array elements)
        #     4. inhibit category

        @{$$PtHash{Out}->{InhSources}->{$dfcName_s}->{DSM_FID}} =
            map { $_->[0] }
            sort { $a->[1] cmp $b->[1] || $a->[2] cmp $b->[2] || $a->[3] cmp $b->[3] || $a->[4] cmp $b->[4] }
            map { [$_,(split (/:::/,$_))[0,1,2,3]] } @{$$PtHash{Out}->{InhSources}->{$dfcName_s}->{DSM_FID}};

        @{$$PtHash{Out}->{InhSources}->{$dfcName_s}->{DSM_FID_DSMTOOL}} =
            map { $_->[0] }
            sort { $a->[1] cmp $b->[1] || $a->[2] cmp $b->[2] || $a->[3] cmp $b->[3] || $a->[4] cmp $b->[4] }
            map { [$_,(split (/:::/,$_))[0,1,2,3]] } @{$$PtHash{Out}->{InhSources}->{$dfcName_s}->{DSM_FID_DSMTOOL}};

    }

    foreach my $fidName_s (keys %{$$PtHash{Out}->{FIDS}})
    {
        # sort @{$$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY}}
        #     using the Perl programming idiom "Schwartzian Transform" (e.g. http://en.wikipedia.org/wiki/Schwartzian_transform)
        # hierarchical sort after
        #     1. name
        #     2. inhibit limit
        #     4. inhibit category
        @{$$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY}} =
            map { $_->[0] }
            sort { $a->[1] cmp $b->[1] || $a->[2] cmp $b->[2] || $a->[3] cmp $b->[3]}
            map { [$_,(split (/,/,$_))[0,1,2]] } @{$$PtHash{Out}->{FIDS}->{$fidName_s}->{APPROVED_INHIBITED_BY}};
    }

$Count = 0;
$Count_base = 0;
$CtRef = 1;

# create empty lists to enable following push operation
@$PtHash{Out}->{InhMatrix}= ();
# create empty list for DFC and DSQ names
@$PtHash{Out}->{DFC_FULL_LIST}= ();
@$PtHash{Out}->{DSQ_FULL_LIST}= ();


# a loop over all inhibit sources sorted by the order number
foreach $name   (sort {$$PtHash{Out}->{InhSources}->{${a}}->{DSM_ELEMENT_COUNT}
                     <=>
                       $$PtHash{Out}->{InhSources}->{${b}}->{DSM_ELEMENT_COUNT}}
                 keys %{$$PtHash{Out}->{InhSources}} )
{
  # if Element number is first DSQ number, store number links
  if($$PtHash{Out}->{InhSources}->{$name}->{DSM_ELEMENT_COUNT}
     == $$PtHash{Out}->{counters}->{ALL_DFC} )
    {
      $$PtHash{Out}->{counters}->{ALL_DFC_INHIBITS} = $Count;
    }

  # Number of array elements for current dfc or dsq
  $ctElem = $$PtHash{Out}->{InhSources}->{$name}->{ElemCnt};
  for($buffer = 0;
      $buffer < $ctElem ;
      $buffer ++)
    {
      $name2 = $name;
      # if Array, then add array element number to name
      if($ctElem > 1)
        {
          $name2 .= "_" . $buffer;
        }
      $InhBuffer{Name} = $name2;
      $InhBuffer{Inh}  =[];
      $InhBuffer{BaseInh}  =[];
      $InhBuffer{Limit}  =[];
      $InhBuffer{BaseLimit}  =[];
      $InhBuffer{Category}  =[];
      $InhBuffer{BaseCategory}  =[];
      $InhBuffer{DefLvl}  =[];
      $InhBuffer{TstLvl}  =[];

      # add reference number of element (necessary for verbal conversion)
      $InhBuffer{RefNumber}  = $CtRef;
      $CtRef ++;  # increment the number for next cycle


      # add all assigned Fids to this part
      foreach $buffer2 (@{$$PtHash{Out}->{InhSources}->{$name}->{DSM_FID_DSMTOOL}})
      {
          $buffer7 = $buffer2; #make copy of loop variable because it seems
          # that the list is changed if multiple runs
          # are necessary. The third value can be eighter
          # the keyword or the -

          # separate Name, fault limit, debounce limit, Array Element
          $buffer2 =~ s/\s*//sg; # remove spaces
          @ListBuf = split /:::/, $buffer2;

          # add inhibit condition only if there is no element number
          # specified or the elementnumber is equal to the acutal number
          $buffer6 =  $ListBuf[2];
          $buffer6 =~ s/\[//sg;
          $buffer6 =~ s/\]//sg;
          if(($buffer6 eq "")
             ||($buffer6 == $buffer))
          {
              push @{$InhBuffer{Inh}},   $ListBuf[0];
              push @{$InhBuffer{Limit}}, $ListBuf[1];
              push @{$InhBuffer{Category}}, $ListBuf[3];
              $Count ++;  # increment pointer to array elements
          }
      }
      # add all assigned base Fids to this part
      foreach $buffer2 (@{$$PtHash{Out}->{InhSources}->{$name}->{DSM_FID}})
      {
          $buffer7 = $buffer2; #make copy of loop variable because it seems
          # that the list is changed if multiple runs
          # are necessary. The third value can be eighter
          # the keyword or the -

          # separate Name, fault limit, debounce limit, Array Element
          $buffer2 =~ s/\s*//sg; # remove spaces
          @ListBuf = split /:::/, $buffer2;

          # add inhibit condition only if there is no element number
          # specified or the elementnumber is equal to the acutal number
          $buffer6 =  $ListBuf[2];
          $buffer6 =~ s/\[//sg;
          $buffer6 =~ s/\]//sg;
          if(($buffer6 eq "")
             ||($buffer6 == $buffer))
          {
              push @{$InhBuffer{BaseInh}},   $ListBuf[0];
              push @{$InhBuffer{BaseLimit}}, $ListBuf[1];
              push @{$InhBuffer{BaseCategory}}, $ListBuf[3];
              $Count_base ++;  # increment pointer to array elements
          }
        }


        # Add some empty spaces at the end (make this later configuration controlled

        # if inhibit source is DFC
        if($$PtHash{Out}->{InhSources}->{$name}->{DSM_ELEMENT_COUNT}
           < $$PtHash{Out}->{counters}->{ALL_DFC} )
        {
            $LimitBuffer = $InhConditionDFC{"Df".$DefInhVal{DFC_InhDefLim}."_Db".$DefInhVal{DFC_InhDebLim}};

            # Add to array, correct index by 2, because element 0 not used and next
            # increment already happened
            $$PtHash{Out}->{DFC_FULL_LIST}->[($CtRef -2)]->{name}     = $name2;
            $$PtHash{Out}->{DFC_FULL_LIST}->[($CtRef -2)]->{num}      = $CtRef - 1;
            $$PtHash{Out}->{DFC_FULL_LIST}->[($CtRef -2)]->{name_raw} = $name;

            my $tmpMod = &trim($$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module});
            my $FileRef = $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef};

            # Push to the list of DFCs
            $$PtHash{Out}->{ProCol}->{DFCList}->{$tmpMod}->{$name2} = $FileRef;
            # push to the list of DDRC DFCs.
            if(($CtRef - 1)< ${$ctBorder}[7])
            {
                $$PtHash{Out}->{ProCol}->{DDRCDFCList}->{$tmpMod}->{$name2} = $FileRef;
            }
            elsif( (($CtRef - 1) >= ${$ctBorder}[8]) && (($CtRef - 1) < ${$ctBorder}[9]) )
            {
                $$PtHash{Out}->{ProCol}->{DDRCArTimeDfcList}->{$tmpMod}->{$name2} = $FileRef;
                $$PtHash{Out}->{ProCol}->{DDRC_ArDebDfcList}->{$tmpMod}->{$name2} = $FileRef;
            }
            elsif( (($CtRef - 1) >= ${$ctBorder}[8]) && (($CtRef - 1) < ${$ctBorder}[10]) )
            {
                $$PtHash{Out}->{ProCol}->{DDRCArCounterDfcList}->{$tmpMod}->{$name2} = $FileRef;
                $$PtHash{Out}->{ProCol}->{DDRC_ArDebDfcList}->{$tmpMod}->{$name2} = $FileRef;
            }
            elsif( (($CtRef - 1) >= ${$ctBorder}[8]) && (($CtRef - 1) < ${$ctBorder}[11]) )
            {
                $$PtHash{Out}->{ProCol}->{DDRC_ArDebDfcList}->{$tmpMod}->{$name2} = $FileRef;
            }

            # check the naming convention and removal of the DFC_ in the beginning
            # The shortend name is used for the purpose of generating bit structures
            $dfc_shortname = $name2 ;
            $dfc_shortname =~ s/\bDFC_//o;
            $$PtHash{Out}->{DFC_FULL_LIST}->[($CtRef -2)]->{name_short} = $dfc_shortname;
        }
        else   # if inhibit source is DSQ
        {
            $LimitBuffer = $InhConditionDSQ{"DQ".$DefInhVal{DSQ_InhLim}};


            # Add to array of DSQ, correct index by offset of maximum DFC number and correct already
            # happened increment
            $$PtHash{Out}->{DSQ_FULL_LIST}->[
                             ($CtRef - $$PtHash{Out}->{counters}->{ALL_DFC} - 1)]->{name}
                 = $name2;
            $$PtHash{Out}->{DSQ_FULL_LIST}->[
                             ($CtRef - $$PtHash{Out}->{counters}->{ALL_DFC} - 1)]->{num}
                 = ($CtRef -1 );
            $$PtHash{Out}->{DSQ_FULL_LIST}->[
                             ($CtRef - $$PtHash{Out}->{counters}->{ALL_DFC} - 1)]->{name_raw}
                 = $name;

            my $tmpMod = &trim($$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{Module});
            my $FileRef = $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{FileRef};

            # Push to the list of DSQs
            $$PtHash{Out}->{ProCol}->{DSQList}->{$tmpMod}->{$name2} = $FileRef;
        }

        #make sure that at least one inhibit element exists (then a recommended inhibit will be created)
        my $numberOfInhibits = @{$InhBuffer{Inh}};
        my $numSpare_s; # number of spares
        my $minSpare_s; # indicates if a spare is created that at least one inhibit exists
        if(!(exists $$PtHash{Out}->{Spare_Array}->{$name2}->{NumSpare}))
        {
            if( ($$PtHash{Out}->{Spare_Array}->{GLOBAL}->{NumSpare} == 0) && ($numberOfInhibits == 0) )
            {
                $numSpare_s = 1;   # Ensure atleast one inhibit link exists
                $minSpare_s = 1;   # mark spare element only for software structure reasons
            }
            else
            {
                $numSpare_s = $$PtHash{Out}->{Spare_Array}->{GLOBAL}->{NumSpare};
                $minSpare_s = 0;
            }
        }
        else
        {
            if ( ($$PtHash{Out}->{Spare_Array}->{$name2}->{NumSpare} == 0) && ($numberOfInhibits == 0) )
            {
                $numSpare_s = 1;   # Ensure atleast one inhibit link exists
                $minSpare_s = 1;   # mark spare element only for software structure reasons
            }
            else
            {
                $numSpare_s = $$PtHash{Out}->{Spare_Array}->{$name2}->{NumSpare};
                $minSpare_s = 0;
            }
        }

        $$PtHash{Out}->{Spare_Array}->{$name2}->{NumSpare} = $numSpare_s;
        $$PtHash{Out}->{Spare_Array}->{$name2}->{MinSpare} = $minSpare_s;

        for($loop = 0;
            $loop < $numSpare_s ;  # get number of spares from configuration
            $loop ++)
          {
            push @{$InhBuffer{Inh}}, "FId_Unused";
            push @{$InhBuffer{BaseInh}}, "FId_Unused";
            push @{$InhBuffer{Limit}}, $LimitBuffer;
            push @{$InhBuffer{BaseLimit}}, $LimitBuffer;
            push @{$InhBuffer{Category}}, 'RECOMMENDED';
            push @{$InhBuffer{BaseCategory}}, 'RECOMMENDED';
            $Count ++;  # increment pointer to array elements
            $Count_base ++;  # increment pointer to array elements
          }
        $InhBuffer{Point} = $Count; # Add pointer index to hash
        $InhBuffer{Point_Base} = $Count_base; # Add base pointer index to hash

        # Add source type to the inhibit array (move from inhibit source list)
        $InhBuffer{SourceTyp} =  $$PtHash{Out}->{InhSources}->{$name}->{DSM_TYP};
        # Add hash to the inhbit data list
        push   @{$$PtHash{Out}->{InhMatrix}}
          , {%InhBuffer};
        }
    }
# add total amount of inhibit links to hash
$$PtHash{Out}->{counters}->{ALL_Inhibits} = $Count;

# update the procol list for enabling shifting of DINH labels
foreach my $src(@{$$PtHash{Out}->{InhMatrix}})
{
    my $tmpMod = "";
    my $tmpFileRef = "";
    if($src->{SourceTyp} eq "DFC")
    {
        my $DFCRawName = $$PtHash{Out}->{DFC_FULL_LIST}->[$src->{RefNumber} - 1]->{name_raw};
        $tmpMod = &trim($$PtHash{Out}->{DFCbyName}->{$DFCRawName}->{ElemRef}->{Module});
        $tmpFileRef = $$PtHash{Out}->{DFCbyName}->{$DFCRawName}->{ElemRef}->{FileRef};
    }
    else
    {
        my $DSQRawName = $$PtHash{Out}->{DSQ_FULL_LIST}->[$src->{RefNumber} - $$PtHash{Out}->{counters}->{ALL_DFC}]->{name_raw};
        $tmpMod = &trim($$PtHash{Out}->{DSQbyName}->{$DSQRawName}->{ElemRef}->{Module});
        $tmpFileRef = $$PtHash{Out}->{DSQbyName}->{$DSQRawName}->{ElemRef}->{FileRef};
    }

    my $stEnf = 0;
    my $stRcm = 0;
    foreach my $category_s (@{$src->{Category}})
    {
       if ($category_s eq "ENFORCED")
       {
           $stEnf = 1;
       }
       else
       {
           $stRcm = 1;
       }
    }

    if($stRcm > 0)
    {
        $$PtHash{Out}->{ProCol}->{INHSRCList}->{$tmpMod}->{$src->{Name}} = $tmpFileRef;
    }
    if($stEnf > 0)
    {
        $$PtHash{Out}->{ProCol}->{INHSRCEnfList}->{$tmpMod}->{$src->{Name}} = $tmpFileRef;
    }
}
# add total amount of base inhibit links to hash
$$PtHash{Out}->{counters}->{ALL_Inhibits_BASE} = $Count_base;
## convert :: back to the , to avoid problems during output generation
foreach $name (@{$$PtHash{DSM}->{DSM_FID}} )
{
    $name->{DSM_IS_INHIBITED_BY_NORM} =~ s/::/:/sg;
    $name->{DSM_IS_INHIBITED_BY_NORM} =~ s/,+/,/sg;
}

################################################################
# create the FId-View for the inhibit matrix
################################################################
if ($$PtHash{Out}->{SYSCONST}->{DINH_FID_VIEW_SC} > 0)
{
    &CreateFIdView;
}

################################################################
###### Processing done for support for multiple debouncing #####
################################################################

foreach $MulDeb (@{$$PtHash{Out}->{DFC_FULL_LIST}})
{
    #Check if the multiple debounce tag exists
    if (exists $$PtHash{Out}->{InhSources}->{$MulDeb->{name_raw}}->{DSM_DEB_METHOD})
    {
        $deb_name = "";

        $deb_name = $$PtHash{Out}->{InhSources}->{$MulDeb->{name_raw}}->{DSM_DEB_METHOD};

        #No multiple debouncing support for No debounce and Native debounce
        if ($DebMul{$deb_name} >= 8)
        {
            $deb_name = "";
            $$PtHash{Out}->{InhSources}->{$MulDeb->{name_raw}}->{DSM_DEB_MULCYCL} = 0;
        }
        else
        {
            if ($$PtHash{Out}->{InhSources}->{$MulDeb->{name_raw}}->{DSM_DEB_MULCYCL} == 1)
            {
                # Look for large debounce methods
                if (($DebMul{$deb_name} >= 0) && ($DebMul{$deb_name} < 4))
                {
                    $MulDeb->{ENVRAM_INDEX} = $ct_MulDebLarge;
                    $ct_MulDebLarge = $ct_MulDebLarge + 1;
                    $ct_MulDeb = $ct_MulDeb + 1;
                }
                # Look for small debounce methods
                elsif(($DebMul{$deb_name} >= 4 ) && ($DebMul{$deb_name} < 8))
                {
                    $MulDeb->{ENVRAM_INDEX} = $ct_MulDebSmall;
                    $ct_MulDebSmall = $ct_MulDebSmall + 1;
                    $ct_MulDeb = $ct_MulDeb + 1;
                }
                else
                {
                    $deb_name = "";
                }
            }
        }
    }

}

$$PtHash{Out}->{counters}->{DSM_MUL_DEB_CYCLES}->{TOTAL_CONFIGURED} = $ct_MulDeb;
$$PtHash{Out}->{counters}->{DSM_MUL_DEB_CYCLES}->{TOTAL_LARGE_CONFIGURED} = $ct_MulDebLarge;
$$PtHash{Out}->{counters}->{DSM_MUL_DEB_CYCLES}->{TOTAL_SMALL_CONFIGURED} = $ct_MulDebSmall;

# If no DFCs are configured for mulitple debouncing but still the project has asked for support
# No use of having the interface functions as no call can be made
if (($ct_MulDeb == 0) &&
    ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_DEB_MUL_DRIVING_CYCLES}->{content} > 0))
{
    &processLog("DSM Configuration: Support for multiple debouncing is enabled in DSM configuration \n"
       . "but no DFCs are using this feature! "
       ,'','','DSM_DFC_MulDebNotUsed');
}elsif (($ct_MulDeb > 0) &&
       ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_DEB_MUL_DRIVING_CYCLES}->{content} == 0))
{
    &errorLog("Some DFCs have requested for multiple debouncing support "
            . "but the project is not configured for multiple debouncing. "
            . "Either disable multiple debounce support in all DFCs or "
            . "enable support for multiple debounce through DSM configuration",
            '','','DSM_DFC_MulDebNotSup');
}
else
{
    ;
}

################################################################
###### End of processing for multiple debouncing support #######
################################################################


##################################################################################
# check consistency of signal vs DID environment data configuration
##################################################################################

if (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_SIGNALS}->{content} > 0)
    &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_DID}->{content} > 0)
    )
{
    &errorLog("DSM Configuration: You must choose either Signals OR DIDs for freezeframe data,"
             ."currently DSM_CONF_NUM_FRFR_SIGNALS and DSM_CONF_NUM_FRFR_DID are >0 !",'','','DSM_Conf_Inconsist');
}

if (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_EXFRFR_SIGNALS}->{content} > 0)
    &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_EXFRFR_DID}->{content} > 0)
    )
{
    &errorLog("DSM Configuration: You must choose either Signals OR DIDs for extended freezeframe data,"
             ."currently DSM_CONF_NUM_EXFRFR_SIGNALS and DSM_CONF_NUM_EXFRFR_DID are >0 !",'','','DSM_Conf_Inconsist');
}

if (   (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_SIGNALS}->{content} > 0)
        &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_EXFRFR_DID}->{content} > 0)
        )
    ||
       (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_DID}->{content} > 0)
        &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_EXFRFR_SIGNALS}->{content} > 0)
        )
   )
{
    &errorLog("DSM Configuration: Freezeframe and extended freezeframe must be of the same type,"
             ."currently one uses Signals and one uses DIDs!",'','','DSM_Conf_Inconsist');
}


if (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_SIGNALS}->{content} > 0)
    &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_DID}->{content} > 0)
    )
{
    &errorLog("DSM Configuration: You must choose either Signals OR DIDs for dfc specific environment data,"
             ."currently DSM_CONF_NUM_ENV_BLK_SIGNALS and DSM_CONF_NUM_ENV_BLK_DID are >0 !",'','','DSM_Conf_Inconsist');
}

if (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_SIGNALS}->{content} == 0)
    &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_DID}->{content} == 0)
    )
{
    &errorLog("DSM Configuration: You must choose atleast one from Signals OR DIDs for dfc specific environment data,"
             ."currently DSM_CONF_NUM_ENV_BLK_SIGNALS and DSM_CONF_NUM_ENV_BLK_DID are =0 !",'','','DSM_Conf_Inconsist');
}

if (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_CMN_SIGNALS}->{content} > 0)
    &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_CMN_DID}->{content} > 0)
    )
{
    &errorLog("DSM Configuration: You must choose either Signals OR DIDs for common environment data,"
             ."currently DSM_CONF_NUM_ENV_BLK_CMN_SIGNALS and DSM_CONF_NUM_ENV_BLK_CMN_DID are >0 !",'','','DSM_Conf_Inconsist');
}

if (   (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_SIGNALS}->{content} > 0)
        &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_CMN_DID}->{content} > 0)
        )
    ||
       (  ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_DID}->{content} > 0)
        &&($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_CMN_SIGNALS}->{content} > 0)
        )
   )
{
    &errorLog("DSM Configuration: Common and specific environment data must be of the same type,"
             ."currently one uses Signals and one uses DIDs!",'','','DSM_Conf_Inconsist');
}

##################################################################################
###### Processing for automatic signal assignment for Freeze frames #########
##################################################################################

my $byte_limit = 0;
my $exit_message_byte = "";
my $exit_message_sig = "";
my $exit_message_did = "";
my $numdefSig = 0;       # Number of signals in the configured PID list present in the current
                         # software configuration
my $numdefSigLimit = 0;  # This holds the number of signals which should be generated as
                         # SIGNALS_Signals_Default to avoid last valid signal repetition in pacoin
my $numOfSig =0;         # Number of configured signals
my $numOfSigLoop = 0;    # Loop counter for the number of configured signals
my $numOfFrByt =0;       # Used for automatic calculation of the number of freeze frame bytes reqd
my $numOfBytesPerPID = 0;# Number of bytes per PID
my $numOfSigPerPID  = 0; # Number of signals per PID
my $pidNumber = "";      # PID number configured in Signals
my $pidSeqFixed = 1;     # The configured PID list are arranged with this sequence number in the
                         # order of their configuration in DSM_CONF_PID_LIST
my $sigBytLen = 0;       # No of bytes in freeze frame for each signal. Signals are byte adjusted
                         # Hence even a 1 bit signal will use up 1 byte in freeze frame
my $sig_limit = 0;
my $sigConfLen = 0;      # configure Signal length in bits
my $totSigConf = 0;      # Total number of signals configured in software this is used to generate
                         # warning for similar condition. If the number of signals configured is
                         # less than 3, then a warning is generated because atleast three signals
                         # (load, temp and engine speed) has configured to get correct similar cond.
my $warningSimcond = 0;  # Used for generating the similar condition warning only once

my @pidList = ();        # This will contain the list of PIDs already processed

my $numOfSimContPID = 0; # This will contain the number of PIDs required for similar plus 1
my $simContMsg = "";     # This is used to form warning messages

my $useDid = 0;          # Usage of DIDs instead of signals

my $numPid = 0;          # number of PID configuration for similar Condition
# The following sequence will be the order in which the signal assignement is done
# in DFES_xAsgnFrz_CA for the similar condition related signals. The left key indicates
# the pid number and the right key indicates number of bytes for the respective pid

my %DsmPIDSimSeq = (
                        "4"   =>  {
                                   BYTE => 1,    # Signal number in 1st position must be PID 4  hex
                                   POS  => 1,
                                  },
                        "5"   =>  {
                                   BYTE => 1,    # Signal number in 2nd position must be PID 5  hex
                                   POS  => 2,
                                  },
                        "12"  =>  {
                                   BYTE => 2,    # Signal number in 3rd position must be PID 0C hex
                                   POS  => 3
                                  }
                   );

my %DsmPIDseq = (); # This will have the PID list configured and their respective sequence number
#Consider PID9F, if the system constant is enabled.
if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVENHMTSIMCONDPID9F_SC} > 0)
{
    $DsmPIDSimSeq{"159"} = {
                           BYTE => 9,    # Signal number in 4th position must be PID 9F hex
                           POS  => 5
                          };

}
#Consider PID03 Byte A and Byte B, if the system constant is enabled.
if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVSIMRCDNPID03_SC} > 0)
{
    $DsmPIDSimSeq{"3"} = {
                           BYTE => 2,    # Signal number in 4th position must be PID 03 Byte A hex
                           POS  => 4
                          };
}

# The signals are provided in an array of hashes
$numOfSig = scalar (@{$$PtHash{DSM}->{SIGNALS}});

     ### Scan 1 : All configured PIDs are checked for their correctness

if ((exists $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_PID_LIST}->{content}) &&
    ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} > 0))
{
    $pidNumber = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_PID_LIST}->{content};
    # remove eventuel blanks, new lines or carriage returns
    $pidNumber =~ s/\s|\n|\r//sg;

    if ($pidNumber ne "")
    {
        # split list and check list elements it they are existing DSQ, DFC definitions
        @pidList = split /,/, $pidNumber;

        foreach $pidNumber (@pidList)
        {
            if($pidNumber ne "")
            {
                ### Check for valditiy of a Pid number
                ### handle PID numbers both in decimal and hexa decimal format only
                if ($pidNumber =~ /^\d+$|^0[xX][\da-fA-F]+$/)
                {
                    ## If the input number is a hexadecimal number then convert to decimal
                    if ($pidNumber =~ /^0[xX][\da-fA-F]+$/)
                    {
                        # Remove 0x or 0X before conversion from hex to decimal
                        $pidNumber =~ s/^0[xX]//;
                        # Remove leading zeros if any
                        $pidNumber =~ s/^0+//;
                        $pidNumber =~ s/^$/0/; ## if all are zeros then have atleast one zero
                        $pidNumber = hex($pidNumber);
                    }

                    # Remove leading zeros if any this will not be removed for decimal numbers
                    $pidNumber =~ s/^0+//;
                    $pidNumber =~ s/^$/0/; ## if all are zeros then have atleast one zero

                    if (!(exists $DsmPIDseq{"$pidNumber"}))
                    {
                        # This is the sequence of configuration in the project
                        $DsmPIDseq{$pidNumber}{SIG_SEQUENCE_NUMBER} = $pidSeqFixed;
                        $DsmPIDseq{$pidNumber}{PID_BYTES} = 0;
                        $DsmPIDseq{$pidNumber}{SIG_NAME} = [];
                        $pidSeqFixed = $pidSeqFixed + 1;
                    }
                    else
                    {
                        &processLog("DSM Configuration: PID number $pidNumber (decimal) configured "
                               . "in DSM_CONF_PID_LIST is configured more than once \n"
                               . "hence all multiple occurences of this PID number will be ignored!"
                               ,'','','DSM_Conf_FrzFrAutoConf');
                    }
                }
                else
                {
                    &processLog("DSM Configuration: PID number $pidNumber configured in "
                              . "DSM_CONF_PID_LIST is not valid hence this PID number will \n"
                              . "be ignored!"
                              ,'','','DSM_Conf_FrzFrAutoConf');
                }
            }
        }
    }

    ## Add a Sequence Number (SIG_SEQUENCE_NUMBER), This Sequence number will be used to
    ## arrange the Signals in the reqd order
    @pidList = ();
    $pidNumber = "";

         ## Scan 2 : The Signals are written in the hash of their respective PID number
         ##          More than one signal could form a single pid i.e same pid number
         ##          but different index number

    for ($numOfSigLoop = 0; $numOfSigLoop < $numOfSig ; $numOfSigLoop++)
    {
        $pidNumber = $$PtHash{DSM}->{SIGNALS}[$numOfSigLoop]{SIG_PID}->{content};
        $pidNumber =~ s/\s*//sg; # Remove white spaces if any

        # Remove leading zeros if any this will not be removed for decimal numbers. Signals has not
        # taken care of this
        $pidNumber =~ s/^0+//;

        $pidNumber =~ s/^$/0/; ## if all are zeros then have atleast one zero


        ## Only diagnostic length of the signal is calculated for the calculating the number of
        ## freeze frame bytes.
        $sigConfLen = $$PtHash{DSM}->{SIGNALS}[$numOfSigLoop]{SIG_LENGTH_DIA}->{content};
        $sigConfLen =~ s/\s*//sg; # Remove white spaces if any

        # Do further processing only if PID number and the configured signal length are valid
        # This condition is required since the Signals script could push even signals with
        # emtpy PID number and Signal length. This may be corrected later but this condition
        # should be removed as the dsm script could be used with an old version of Signals
        if (($pidNumber ne "") && ($sigConfLen ne ""))
        {
            ############################################################################
            # Signals are pushed to DSM in the increasing order of their Index number
            ############################################################################

            # Check if the PID number is in sequence list configured by the project
            if (exists $DsmPIDseq{$pidNumber})
            {
                $sigBytLen = 0;

                ## Freeze frame bytes required to accomodate the signal is calculated here
                if (($sigConfLen % 8) == 0)
                {
                    $sigBytLen = int($sigConfLen / 8);
                }
                else
                {
                    ## Number of bytes + 1 Additional byte for the excess bits
                    $sigBytLen = (int($sigConfLen / 8) + 1);
                }

                $DsmPIDseq{$pidNumber}{PID_BYTES} = $sigBytLen + $DsmPIDseq{$pidNumber}{PID_BYTES};
                push @{$DsmPIDseq{$pidNumber}{SIG_NAME}},
                           $$PtHash{DSM}->{SIGNALS}[$numOfSigLoop]{SIG_VERBAL}->{content};
                $totSigConf = $totSigConf + 1;         # count the number of signals in the pid list
                                                       # in the project configuration
            }
        }
    }
}

#########################################################################################
### Handle the special case if no Signals are configured or if the Signal configuration #
### is not available to DSM. This will generate a Default Signal in the pacoin file.    #
### Otherwise the build can fail in the Damos stage as the Calib prm will be emtpy      #

if (($numOfSig == 0) && ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} > 0))
{
    $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} = 0;
    &processLog("DSM Configuration: Configuration of DSM_CONF_FRZFR_SIGNAL_ASSGN "
              . "is forced to a value of 0 because no configured signal information \n"
              . "is available for DSM "
              ,'','','DSM_Conf_FrzFrAutoConf');
}

$numOfSig  = 0;  # Reinitialise this variable
$pidSeqFixed = 0;# Reinitialise this variable
$pidNumber = 0;  # Reinitialise this variable
$numdefSig = 0;  # Reinitialise this variable
@pidList = ();   # reinitialise this array



     ## Scan : 3 Pacoin Generation only if the Signal can be accomodated in the available
     ##          freeze frame bytes and within the number of allowed signals
     ##          Also check for Similar condition PIDs and their respective bytes

if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} > 0)
{
    if($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_DID}->{content} > 0)
    {
        $useDid = 1;
    }
    # In this mode the signal number and the number of freeze frame bytes are taken
    # from the configuration. Only the Signal order is maintained automatically
    if (($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} == 1))
    {
        if($useDid == 0)
        {
            $sig_limit = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_SIGNALS}->{content};
            $exit_message_sig = "DSM Configuration: The number of signals formed by PIDs in "
                              . "DSM_CONF_PID_LIST is more than the number of signals "
                              . "configured in DSM_CONF_NUM_FRFR_SIGNALS!";
        }
        else
        {
            # no PID support for  DIDs possible (and necessary!) - abort
            $exit_message_did = "DSM Configuration: in case of DID freezeframes (DSM_CONF_NUM_FRFR_DID > 0) "
                              . "no support of PID list selection possible (DSM_CONF_FRZFR_SIGNAL_ASSGN > 0) "
                              . "but DSM_CONF_NUM_FRFR_SIGNALS is $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content}! ";
            &errorLog($exit_message_did,'','','DSM_Conf_Inconsist');
        }
        $byte_limit = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_BYTES}->{content};

        $exit_message_byte = "DSM Configuration: The number of freeze frame "
                           . "bytes formed by PIDs in DSM_CONF_PID_LIST "
                           . "is more than the number of bytes configured in "
                           . "DSM_CONF_NUM_FRFR_BYTES!";

    }
    # In Mode 2 both the number of freeze frame bytes and the number of Signals has
    # to be calculated automatically. During the automatic calculation it is made
    # sure that the Min and Max limit for the number of Signals and the Freeze
    # frame bytes are not exceeded.
    elsif(($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} == 2))
    {
        if($useDid == 0)
        {
            $sig_limit = $AllConfs{DSM_CONF_NUM_FRFR_SIGNALS}->{MAX};
            $exit_message_sig = "DSM Configuration: Automatic calculation for number of "
                              . "signals formed by PIDs in DSM_CONF_PID_LIST is more than "
                              . "maximum number of $AllConfs{DSM_CONF_NUM_FRFR_SIGNALS}->{MAX} "
                              . "signals possible!";
        }
        else
        {
            # no PID support for  DIDs possible (and necessary!) - abort
            $exit_message_did = "DSM Configuration: in case of DID freezeframes (DSM_CONF_NUM_FRFR_DID > 0) "
                              . "no support of PID list selection possible (DSM_CONF_FRZFR_SIGNAL_ASSGN > 0) "
                              . "but DSM_CONF_NUM_FRFR_SIGNALS is $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content}! ";

            &errorLog($exit_message_did,'','','DSM_Conf_Inconsist');
        }
        $byte_limit = $AllConfs{DSM_CONF_NUM_FRFR_BYTES}->{MAX};

        $exit_message_byte = "DSM Configuration: Automatic calculation for number of "
                           . "freeze frame bytes formed by PIDs in DSM_CONF_PID_LIST "
                           . "is more than the maximum number of "
                           . "$AllConfs{DSM_CONF_NUM_FRFR_BYTES}->{MAX} bytes possible!";

    }
    else
    {
        ; # This can never be reached
    }

    # a loop over all signals sorted by the sequence number
    foreach $name   (sort {$DsmPIDseq{${a}}->{SIG_SEQUENCE_NUMBER}
                           <=>
                           $DsmPIDseq{${b}}->{SIG_SEQUENCE_NUMBER}}
                     keys (%DsmPIDseq) )
    {
        $numOfSigPerPID = scalar(@{$DsmPIDseq{$name}{SIG_NAME}});
        $numOfBytesPerPID = $DsmPIDseq{$name}{PID_BYTES};

        # Check if this PID number can be accomodated. A PID can be formed by more than
        # one signal
        if (   ($numOfSig + $numOfSigPerPID)
                          <=
                $sig_limit)
        {
            if (  ($numOfFrByt + $numOfBytesPerPID)
                               <=
                   $byte_limit)
            {
                ## The signal can be allowed to be in the list only if the number of
                ## freeze frame bytes allow it to be in the list

                if(($numOfSigPerPID > 0) && ($numOfBytesPerPID > 0))
                {
                    $numOfFrByt = $numOfFrByt + $numOfBytesPerPID;
                    $numOfSig   = $numOfSig   + $numOfSigPerPID;
                    $pidNumber  = $pidNumber  + 1;
                    $numdefSig = 0;
                    push @pidList,$name;
                    while (($numdefSig < $numOfSigPerPID) &&
                           ($DsmPIDseq{$name}{SIG_NAME}[$numdefSig] ne ""))
                    {
                        $$PtHash{Out}->{DSM_SIGNAL}->{$DsmPIDseq{$name}{SIG_NAME}[$numdefSig]}
                                                             ->{SIG_SEQ} = $pidSeqFixed;
                        $pidSeqFixed = $pidSeqFixed + 1;
                        $numdefSig   = $numdefSig + 1;
                    }
                }
                elsif ($numOfSigPerPID <= 0 )
                {
                    &infoLog("DSM Configuration: PID number $name (decimal) configured in \n"
                    . "DSM_CONF_PID_LIST is not present in current software configuration \n"
                    . "hence this PID number will be ignored! "
                    ,'','','DSM_Conf_FrzFrPID');
                }
                else
                {
                    &processLog("DSM Configuration: Number of bytes for PID number \n"
                    . "$name (decimal) configured in DSM_CONF_PID_LIST is zero in current \n"
                    . "software configuration hence this PID number will be ignored! "
                    ,'','','DSM_Conf_FrzFrPID');
                }
            }
            else
            {
                &errorLog($exit_message_byte,'','','DSM_Conf_Inconsist');
            }
        }
        else
        {
            &errorLog($exit_message_sig,'','','DSM_Conf_Inconsist');
        }

        ## This section handles the generation of the warning if the any of the three signals
        ## are not in current configuration. it also generates a warning if the number of
        ## fixed signals in the configuration are less than pids required for similar condition
        ## calculation
        $numOfSimContPID = keys(%DsmPIDSimSeq);

	    # minimum number of Pid configuration for similar condition
		if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVSIMRCDNPID03_SC} > 0)
		{
		    $numPid = 5 ;
		}
		else
		{
		    $numPid = 3 ;
		}

        if (($pidNumber > 0) && ($pidNumber < ($numOfSimContPID + 1)) && ($warningSimcond == 0) )
        {
            if (
                  (exists $DsmPIDSimSeq{$name}) &&
                  ($totSigConf >= $numPid)
               )
            {
                if($DsmPIDSimSeq{$name}->{POS} != $pidNumber)
                {
                    $warningSimcond = 1; ## Prevent multiple warnings

                    $simContMsg =  "DSM Configuration: Similar condition recognition may not work \n"
                            . "correctly as one or more of required first $numOfSimContPID "
                            . " fixed PIDs 4, 5, \n 12 (decimal)";
                    if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVENHMTSIMCONDPID9F_SC} > 0)
                    {
                        $simContMsg = $simContMsg . ", 159(decimal) ";
                    }
					if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVSIMRCDNPID03_SC} > 0)
                    {
                        $simContMsg = $simContMsg . ", 3(decimal) ";
                    }

                    $simContMsg = $simContMsg . "is missing in current software configuration or not \n"
                            . "configured as the first $numOfSimContPID PIDs in DSM_CONF_PID_LIST! ";

                    &processLog($simContMsg,'','','DSM_Conf_FrzFrSimCond');
                }
                elsif($DsmPIDSimSeq{$name}->{BYTE} != $numOfBytesPerPID)
                {
                    $warningSimcond = 1; ## Prevent multiple warnings
                    &processLog("DSM Configuration: Number of bytes of PID $name (decimal) in \n"
                              . "current software configuration is $numOfBytesPerPID but expected\n"
                              . "number of bytes for this PID is $DsmPIDSimSeq{$name}->{BYTE}. \n "
                              . "Hence Similar condition recognition may not work correctly!"
                              ,'','','DSM_Conf_FrzFrSimCond');
                }
                else
                {
                    ;
                }
            }
            else
            {
                $warningSimcond = 1; ## Prevent multiple warnings
                $simContMsg = "DSM Configuration: Similar condition recognition may not work \n"
                          . "correctly as one or more of required first $numOfSimContPID "
                          . " fixed PIDs 4, 5, \n 12 (decimal)";
                    if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVENHMTSIMCONDPID9F_SC} > 0)
                    {
                        $simContMsg = $simContMsg . ", 159(decimal) ";
                    }
				    if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVSIMRCDNPID03_SC} > 0)
                    {
                        $simContMsg = $simContMsg . ", 3(decimal) ";
                    }


                    $simContMsg = $simContMsg . "is missing in current software configuration or not \n"
                            . "configured as the first $numOfSimContPID PIDs in DSM_CONF_PID_LIST! ";
                &processLog($simContMsg,'','','DSM_Conf_FrzFrSimCond');
            }
        }
    }
    ## Generation of warning for similar condition if no signals in the PID list
    ## are present in current configuration.
    if (($pidNumber == 0) && ($warningSimcond == 0) )
    {
        $warningSimcond = 1; ## Prevent multiple warnings
        $simContMsg = "DSM Configuration: Similar condition recognition may not work \n"
                          . "correctly as one or more of required first $numOfSimContPID "
                          . " fixed PIDs 4, 5, \n 12 (decimal)";
                    if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVENHMTSIMCONDPID9F_SC} > 0)
                    {
                        $simContMsg = $simContMsg . ", 159(decimal) ";
                    }
					if($$PtHash{Out}->{SYSCONST}->{DFES_ACTVSIMRCDNPID03_SC} > 0)
                    {
                        $simContMsg = $simContMsg . ", 3(decimal) ";
                    }
                    $simContMsg = $simContMsg . "is missing in current software configuration or not \n"
                            . "configured as the first $numOfSimContPID PIDs in DSM_CONF_PID_LIST! ";
        &processLog($simContMsg,'','','DSM_Conf_FrzFrSimCond');
    }

    $numdefSig = $numOfSig;   # Copy the number of Signals present

    ## fill the hash with default values such that the extra signals are always SIGNALS_Signals_Default
    ## otherwise Damos fills the extra signals slots with the last value in the pacoin
    if($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} == 1)
    {
        if($useDid == 0)
        {
            $numdefSigLimit = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_SIGNALS}->{content};
        }
        else
        {
            # never used since already aborted in this case - should be removed see comment above:
            # no PID support for  DIDs possible (and necessary!) - abort
            $numdefSigLimit = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_DID}->{content};
        }
    }

    # Automatic configuration of the Signal and the Freeze frame bytes are selected.
    # Hence write the calculated value into the Configuration information
    # during writing check for minimum limit. No need to check for maximum here as
    # it is already checked
    if($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} == 2)
    {
        if($useDid == 0)
        {
            if ($numOfSig < $AllConfs{DSM_CONF_NUM_FRFR_SIGNALS}->{MIN})
            {
                $numOfSig  = $AllConfs{DSM_CONF_NUM_FRFR_SIGNALS}->{MIN};
                &infoLog("DSM Configuration: Automatic calculation for the number of \n"
                          . "signals formed by PIDs in DSM_CONF_PID_LIST is lower than minimum \n"
                          . "limit hence the limit DSM_CONF_NUM_FRFR_SIGNALS is set to \n"
                          . "minimum limit of $numOfSig ! "
                          ,'','','DSM_Conf_FrzFrLimAdap');
            }
        }
        else
        {
            # never used since already aborted in this case - should be removed see comment above:
            # no PID support for  DIDs possible (and necessary!) - abort
            if ($numOfSig < $AllConfs{DSM_CONF_NUM_FRFR_DID}->{MIN})
            {
                $numOfSig  = $AllConfs{DSM_CONF_NUM_FRFR_DID}->{MIN};
                &infoLog("DSM Configuration: Automatic calculation for the number of \n"
                          . "DIDs formed by PIDs in DSM_CONF_PID_LIST is lower than minimum \n"
                          . "limit hence the limit DSM_CONF_NUM_FRFR_DID is set to \n"
                          . "minimum limit of $numOfSig ! "
                          ,'','','DSM_Conf_FrzFrLimAdap');
            }
        }
        if ($numOfFrByt < $AllConfs{DSM_CONF_NUM_FRFR_BYTES}->{MIN})
        {
            $numOfFrByt  = $AllConfs{DSM_CONF_NUM_FRFR_BYTES}->{MIN};
            &infoLog("DSM Configuration: Automatic calculation for the number of \n"
                      . "bytes formed by PIDs in DSM_CONF_PID_LIST is lower than minimum \n"
                      . "limit hence the limit DSM_CONF_NUM_FRFR_BYTES is set to \n"
                      . "minimum limit of $numOfFrByt ! "
                      ,'','','DSM_Conf_FrzFrLimAdap');
        }
        # Modify the original configuration here
        $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_BYTES}->{content}   =  $numOfFrByt;
        if($useDid == 0)
        {
            $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_SIGNALS}->{content} =  $numOfSig;
        }
        else
        {
            $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_FRFR_DID}->{content} =  $numOfSig;
        }

        ## Take modified value as the limit
        $numdefSigLimit = $numOfSig;
    }

    ## the last hash with default so that the extra signals are always SIGNALS_Signals_Default
    ## If this is not done then Damos fills the extra signals will the last value in the pacoin
    if ($numdefSig < $numdefSigLimit)
    {
        $$PtHash{Out}->{DSM_SIGNAL}->{SIGNALS_Signals_Default}->{SIG_SEQ}
                                                     = $pidSeqFixed + 1;
    }

    ## Array @pidList contains all the PIDs finally used in the pacoin file generation
    $pidNumber = "";  # Reinitialise this variable
    $numOfSig = 0;    # Reinitialise this variable
    $numOfSig = scalar(@pidList);
    if ($numOfSig > 0)
    {
        $pidNumber = join (", ",@pidList);
    }

    ## write the final list into the report file for dsm_conf_report.txt file
    $AllConfs{'DSM_CONF_PID_LIST'} = $pidNumber;
    ## Original configuration is rewritten here and this is ok as the original
    ## configuration is not required anymore after the processing
    $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_PID_LIST}->{content} = $pidNumber;
}
else
{
    ## Original configuration is rewritten here and this is ok as the original
    ## configuration is not required anymore after the processing

    # DSM_CONF_FRZFR_SIGNAL_ASSGN is 0 => no PIDs are precalibrated
    $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_PID_LIST}->{content} = "";
}
#####################################################################################
######### End of processing for automatic signal assignment for Freeze frames #######
#####################################################################################

##############################################
# Providing DFC and DSQ definitions
##############################################
#
$Count = 0; # init with first number
foreach $name (sort
               {
                 ${a}->{FidNum}
               <=>
               ${b}->{FidNum}
}
@{$$PtHash{DSM}->{DSM_FID}} )
  {
    # copy into local var for easy access
    $ElemName = $name->{ELEMENT_NAME}->{content};
    $$PtHash{Out}->{FIDS}->{$ElemName}->{PROV_DSQS} = [];
    $$PtHash{Out}->{FIDS}->{$ElemName}->{PROV_DSM_OK} = [];
    #############################
    # check the providing info of the FId definition
    if (exists $name->{DSM_PROVIDING}->{content})
      {

        # fetch providing information into buffer
        my $provBuffer =  $name ->{DSM_PROVIDING}->{content};
        $provBuffer =~ s/\s//sg;  #remove whitespace

        # replace DFPs
        $provBuffer = &replaceDFP($provBuffer);

        # change format of array names
        my @ProvBuf = split /,/, $provBuffer;

        my $tempProviding = "";

        foreach my $provElem (@ProvBuf)
        {
            my $elem;
            # isolate the name part and the index
            if ($provElem =~ /
                       ([^\[]*) #element name (all characters except '['
                       \[(.*)\] #array index
                      /x  )
            {
                my $elementName = $1;
                my $index = $2;

                $elem = $elementName . "_" . $index;
            }
            else
            {
                $elem = $provElem;
            }
            #replace arrays
            $tempProviding .= "," . &replaceArray($elem);
        }
        $tempProviding =~ s/^,//s; # remove first comma;;

        #check if the element exists and add it to PROV_DSM_OK
        my @tempProvBuf = split /,/, $tempProviding;
        my $provExists = 0;
        foreach my $provElem (sort @tempProvBuf)
        {
            if (&doesElementExist($provElem))
            {
                push @{$$PtHash{Out}->{FIDS}->{$ElemName}->{PROV_DSM_OK}},$provElem;
                push @{$$PtHash{Out}->{Elements}->{$provElem}->{ProvidedBy}}, $ElemName;
                $provExists = 1;
            }
            # ignore element "none", this element indicates the correctness of a empty list
            elsif((lc $provElem) eq "none")
            {
                $provExists = 1;
            }
            else
            {

                $provElem =~ s/::/,/sg; # replace :: with comma for correct processLog
                $ElemName =~ s/::/,/sg; # replace :: with comma for correct processLog
                &processLog( "DSM_PROVIDING element $provElem in definition of $ElemName does not exist."
                             ,$name->{FileRef}, $name->{Module}, 'DSM_FId_UnresProv');
            }
        }

        #check for empty providing information
        if ($provExists == 0)
        {
            &processLog( "DSM_PROVIDING information of $ElemName does not contain a valid element.\n"
                        ."Use \"none\" at least to confirm missing influence on DFCs or DSQs."
                         ,$name->{FileRef}, $name->{Module}, 'DSM_FId_ProvMis');
        }

        # fetch providing information into buffer
        $buffer =  $name ->{DSM_PROVIDING}->{content};
        $buffer =~ s/\s//sg;  #remove whitespace

        # split list and check list elements if they are existing DSQ, DFC definitions
        @ListBuf = split /,/, $buffer;
        $buffer2 = "";

        # content of {PROV_DSQS} should be sorted, therefore @ListBuf has to be traversed sorted
        foreach $name2 (sort @ListBuf)
          {
            # isolate the name part (for check of existence the attributes are disturbing)
            $buffer3 = $name2; # work with copy
            $buffer3 =~ s/\[(.*?)\]//sg; #remove array index []
            $ctElem = $1; # explicit index requirement

            # check provided element within list of inhibit sources (all DSQs and DFCs)
            if(exists $$PtHash{Out}->{InhSources}->{$buffer3} )
              {

                # only DSQs required
                if ($$PtHash{Out}->{InhSources}->{$buffer3}->{DSM_TYP} eq "DSQ")
                  {
                    # check for DSQ arrays
                    if ($buffer3 eq $name2)
                      {
                        #no explicit use of DSQ indices
                        for ($loop = 0; $loop < $$PtHash{Out}->{InhSources}->{$buffer3}->{ElemCnt}; $loop ++)
                          {
                            # add internal DSQ number to array with provided DSQs
                            push @{$$PtHash{Out}->{FIDS}->{$ElemName}->{PROV_DSQS}},
                                 $$PtHash{Out}->{InhSources}->{$buffer3}->{DSM_ELEMENT_COUNT} + $loop;
                            $Count++;
                          }
                      }
                    else
                      {
                        # explicit declaration of array index
                        if ($ctElem < $$PtHash{Out}->{InhSources}->{$buffer3}->{ElemCnt})
                          {
                            # add internal DSQ number to array with provided DSQs
                            push @{$$PtHash{Out}->{FIDS}->{$ElemName}->{PROV_DSQS}},
                                 $$PtHash{Out}->{InhSources}->{$buffer3}->{DSM_ELEMENT_COUNT} + $ctElem;
                            $Count++;
                          }
                        else
                          {
                            $name2 =~ s/::/,/sg; # replace :: with comma for correct processLog
                            $ElemName =~ s/::/,/sg; # replace :: with comma for correct processLog
                            &processLog( "Array index of DSM_PROVIDING element $name2 \n"
                                       . "exceed size of array definition in definition of $ElemName"
                                       ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_ArrayInd');
                          }
                      }
                  }
              }
          }
      }
    else
    {
        #providing information is missing
        #no warning, because it might be missing due to system constant
        #&processLog( "DSM_PROVIDING information of $ElemName is missing."
        #             ,$name->{FileRef}, $name->{Module}, 'DSM_FId_ProvMis');
    }
    $$PtHash{Out}->{FIDS}->{$ElemName}->{PROV_DSQS_IDX_START} = $Count;
  }

#####################################################################
# decentral validation
##############################################
if (exists $$PtHash{Out}->{FIDS})
{
    foreach my $fid_s (keys %{$$PtHash{Out}->{FIDS}})
    {
        my $fid_ph = $$PtHash{Out}->{FIDS}->{$fid_s};

        my $decentralVal_s = 0;
        if (exists $fid_ph->{DSM_FID_DECENTRAL_VAL})
        {
            $decentralVal_s = &trim ($fid_ph->{DSM_FID_DECENTRAL_VAL}->{content});
            #write back trimmed value
            $fid_ph->{DSM_FID_DECENTRAL_VAL}->{content} = $decentralVal_s;
            #only 0 and 1 are allowed
            if ($decentralVal_s =~ m/^[^01]$/)
            {
                &errorLog("Invalid value $decentralVal_s for DSM_FID_DECENTRAL_VAL in definition of $fid_s.\n"
                         ."Only 0 and 1 are allowed.",
                          $fid_ph->{FileRef}, $fid_ph->{Module}, 'DSM_Gen_InvContent');
            }
        }
        else
        {
            #FID is not a report FID for decentral validation
            $fid_ph->{DSM_FID_DECENTRAL_VAL}->{content} = 0;
        }
        #check consistency between DSM_FID_DECENTRAL_VAL and DSM_FID_DECENTRAL_KERNEL_FID
        if ($decentralVal_s && !exists $fid_ph->{DSM_FID_DECENTRAL_KERNEL_FID})
        {
                &errorLog("Error in definition of $fid_s: DSM_FID_DECENTRAL_VAL is set but no DSM_FID_DECENTRAL_KERNEL_FID given.",
                          $fid_ph->{FileRef}, $fid_ph->{Module}, 'DSM_Gen_ReqTagMis');
        }
        if (!$decentralVal_s && exists $fid_ph->{DSM_FID_DECENTRAL_KERNEL_FID})
        {
                &errorLog("Error in definition of $fid_s: DSM_FID_DECENTRAL_VAL is not set but DSM_FID_DECENTRAL_KERNEL_FID given.",
                          $fid_ph->{FileRef}, $fid_ph->{Module}, 'DSM_Gen_TagNotSup');
        }

        #check if the kernel FID exists
        if (exists $fid_ph->{DSM_FID_DECENTRAL_KERNEL_FID})
        {
            # collection of all provided DFCs from all kernel FIds
            my %provKernelFIds_h = ();
            my @kernelFIds_a = ();
            foreach my $kernelFID_ph (@{$fid_ph->{DSM_FID_DECENTRAL_KERNEL_FID}})
            {
                my $kernelFID_s = &trim ($kernelFID_ph->{content});
                push @kernelFIds_a, $kernelFID_s;
                #write back trimmed value
                $kernelFID_ph->{content} = $kernelFID_s;
                if (!exists $$PtHash{Out}->{FIDS}->{$kernelFID_s})
                {
                    &errorLog("Error in definition of $fid_s: The $kernelFID_s set in DSM_FID_DECENTRAL_KERNEL_FID does not exist.",
                              $fid_ph->{FileRef}, $fid_ph->{Module}, 'DSM_FId_UnresKern');
                }

                #collect the provided DFCs from all kernel FIds
                foreach my $provKernelFId_s (@{$PtHash->{Out}->{FIDS}->{$kernelFID_s}->{PROV_DSM_OK}})
                {
                    $provKernelFIds_h{$provKernelFId_s} = '';
                }

                #check if the inhibits of the Reporting-FID are also contained in the Kernel-FID (independend off inhibit limits)
                my %inhFID_h = ();
                #collect the DFCs
                foreach my $inh_s (@{$fid_ph->{APPROVED_INHIBITED_BY}})
                {
                    #extract the DFC
                    $inh_s =~ m/(.*?),/;
                    my $inhDFC_s = $1;
                    #enter the DFC in the hash
                    $inhFID_h{$inhDFC_s} = "";
                }
                my %inhKernelFID_h = ();
                #collect the DFCs
                foreach my $inh_s (@{$PtHash->{Out}->{FIDS}->{$kernelFID_s}->{APPROVED_INHIBITED_BY}})
                {
                    #extract the DFC
                    $inh_s =~ m/(.*?),/;
                    my $inhDFC_s = $1;
                    #enter the DFC in the hash
                    $inhKernelFID_h{$inhDFC_s} = "";
                }

                foreach my $dfc_s (keys %inhFID_h)
                {
                    if (!exists $inhKernelFID_h{$dfc_s})
                    {
                        my @inhFID_a = sort keys %inhFID_h;
                        my @inhKernelFID_a = sort keys %inhKernelFID_h;
                        &processLog("$fid_s is defined as Reporting-FId with corresponding Kernel-FId $kernelFID_s, but\n"
                                   ."not all DFCs which inhibit $fid_s are inhibiting the Kernel-FId $kernelFID_s.\n"
                                   ."Inhibit of $fid_s: " . join (', ',@inhFID_a) . "\n"
                                   ."Inhibit of $kernelFID_s: " . join (', ',@inhKernelFID_a),
                                   $fid_ph->{FileRef}, $fid_ph->{Module}, 'DSM_FId_DecentralValInconsistInh');
                        last;
                    }
                }
            }

            #check for each provided DFC if it also provided at least from one kernel FId
            foreach my $provReportFId_s (@{$fid_ph->{PROV_DSM_OK}})
            {
                if (!exists $provKernelFIds_h{$provReportFId_s})
                {
                    &processLog("$fid_s is defined as Reporting-FId.\n"
                               ."The DFC $provReportFId_s is provided by the Reporting-FId $fid_s but not by one of the Kernel-FIds:\n"
                               ."   " . join (', ', @kernelFIds_a),
                               $fid_ph->{FileRef}, $fid_ph->{Module}, 'DSM_FId_DecentralValInconsistProv');
                }
            }
        }
    }
}


##############################################
# IUMPR definitions, using providing information
##############################################
#

# create arry for DIUMPR records
$$PtHash{Out}->{DIUMPR}->{DIUMPR_FID_SORT} = [];

# set number of IUMPR records to zero
$$PtHash{Out}->{counters}->{ALL_IUMPR} = 0;

foreach $name  (sort {$$PtHash{Out}->{FIDS}->{${a}}->{FidNum}
                      <=>
                      $$PtHash{Out}->{FIDS}->{${b}}->{FidNum}}
keys %{$$PtHash{Out}->{FIDS}} )
  {
        # IUMPR (optional)
        if (exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_IUMPR}) # check contents only if exists
          {
            if(!(exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_IUMPR}->{DSM_NUM_RELEASE}->{content}))
              {
                &errorLog("DSM_FID definition " . $name
                        . " includes IUMPR definition without DSM_NUM_RELEASE parameter",
                          $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                          'DSM_Gen_ReqTagMis');

              }

            # copy into local var for easy access
            $buffer2 = $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_IUMPR}->{DSM_NUM_RELEASE}->{content};
            # remove blanks, new lines or carriage returns
            $buffer2 =~ s/\s|\n|\r//sg;

            #remove array index []
            if ($buffer2 =~ s/\[(.*?)\]//sg)
              {
                $ctElem = $1; # explicit index requirement
              }
              else
              {
                $ctElem = -1;
              }

            # check the content
            if ($buffer2 eq "API")
              {
                  # numerator increment by method, set bit 0 in controlbyte
                  $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_CTL} = 1;

                  # add DFC
                  # get DFC from providing relation of FID
                  $buffer3 = "DFC_Unused";
                  foreach my $provElement (@{$$PtHash{Out}->{FIDS}->{$name}->{PROV_DSM_OK}})
                  {
                    if(exists $$PtHash{Out}->{InhSources}->{$provElement} )
                    {
                        if ($$PtHash{Out}->{InhSources}->{$provElement}->{DSM_TYP} eq "DFC")
                        {
                            $buffer3 = $provElement;
                            last;
                        }
                    }
                  }
                  $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_DFC} = $buffer3;
              }
            elsif(exists $$PtHash{Out}->{DFCbyName}->{$buffer2})
              {
                  # numerator increment by cycle flag of DFC (bit 0 not set in controlbyte
                  $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_CTL} = 0;

                  # check if DFC is implementated as array
                  if ($$PtHash{Out}->{DFCbyName}->{$buffer2}->{ElemRef}->{DSM_ELEMENT_COUNT}->{content} > 1)
                    {
                      if ($ctElem == -1)
                        {
                          &processLog("DSM_FID definition " . $name ."\n"
                                    . "DFC array $buffer2 used as single DFC in <DSM_NUM_RELEASE>"
                                      ,$$PtHash{Out}->{FIDS}->{$name}->{FileRef}
                                      ,$$PtHash{Out}->{FIDS}->{$name}->{Module}, 'DSM_Gen_ArrayInd');

                          $buffer2 .= '_0';
                        }
                        elsif ($ctElem >= $$PtHash{Out}->{DFCbyName}->{$buffer2}
                                          ->{ElemRef}->{DSM_ELEMENT_COUNT}->{content})
                        {
                            &errorLog("DSM_FID definition " . $name ."\n"
                                    . "DFC array index im DSM_NUM_RELEASE out of range",
                                      $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                                      'DSM_Gen_ArrayInd');
                        }
                        else
                        {
                          $buffer2 .= '_' . $ctElem;
                        }
                    }

                  # add DFC
                  $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_DFC} = $buffer2;
              }
            else
              {
                &errorLog("DSM_FID definition " . $name
                        . " in IUMPR definition DSM_NUM_RELEASE only \"DFC_xxx\" and \"API\" valid",
                          $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                          'DSM_Gen_InvContent');
              }



            if(!(exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_IUMPR}->{DSM_DENOM_PHYRLS}->{content}))
              {
                &errorLog("DSM_FID definition " . $name
                        . " includes IUMPR definition without DSM_DENOM_PHYRLS parameter",
                          $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                          'DSM_Gen_ReqTagMis');

              }

            # copy into local var for easy access
            $buffer2 = $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_IUMPR}->{DSM_DENOM_PHYRLS}->{content};
            # remove blanks, new lines or carriage returns
            $buffer2 =~ s/\s|\n|\r//sg;

            # check the content
            if($buffer2 == 0)
              {
                  # physical release of denominator not required
                  # bit 2 not set in controlbyte
              }
            elsif ($buffer2 == 1)
              {
                  # physical release of denominator required by API, set bit 2 in controlbyte
                  $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_CTL} |= 4;
              }
            elsif ($buffer2 == 2)
              {
                  # Evap Denominator condition required, set bit 3 in controlbyte
                  $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_CTL} |= 8;

                  if((($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) &&
                    (($DSMHash{Out}->{SYSCONST}->{"DIUMPR_EVAPDEN_SY"} + 0) == 0))
                  {
                      # Evap Denominator configured but disabled by system constant => Error
                      &errorLog("DSM_FID definition " . $name
                        . " configured for Evap Denominator, but Evap Denominator disabled by system constant"
                        . " DIUMPR_EVAPDEN_SY.",
                          $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                          'DSM_Gen_InvContent');
                  }
              }
            elsif ($buffer2 == 3)
              {
                  # ColdStart Denominator condition required, set bit 4 in controlbyte
                  $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_CTL} |= 16;

                  if((($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) &&
                     (($DSMHash{Out}->{SYSCONST}->{"DIUMPR_COLDSTARTDEN_SC"} + 0) == 0))
                  {
                      # ColdStart Denominator configured but disabled by system constant => Error
                      &errorLog("DSM_FID definition " . $name
                        . " configured for ColdStart Denominator, but ColdStart Denominator disabled by system constant"
                        . " DIUMPR_COLDSTARTDEN_SC.",
                          $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                          'DSM_Gen_InvContent');
                  }
              }
            else
              {
                &errorLog("DSM_FID definition " . $name
                        . " in IUMPR definition: DSM_DENOM_PHYRLS only \"0\", \"1\", \"2\" and \"3\"  are valid but"
                        . " value >$buffer2< found in configuration file.",
                          $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                          'DSM_Gen_InvContent');
              }

            if(exists $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_IUMPR} ->{DSM_IUMPR_GROUP}->{content})
              {
                # copy into local var for easy access
                $buffer2 = $$PtHash{Out}->{FIDS}->{$name}->{DSM_FID_IUMPR} ->{DSM_IUMPR_GROUP}->{content};
                # remove blanks, new lines or carriage returns
                $buffer2 =~ s/\s|\n|\r//sg;

                # IUMPR-update: check depends on supported OBD version and engine type

                if(($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) {
                    if (! exists($IUMPR_VGrp{$IUMPR_Sel}->{$buffer2}))
                    {
                        &errorLog("DSM_FID definition " . $name ."\n"
                                . "IUMPR component group " . $buffer2 . " is not valid.",
                                  $$PtHash{Out}->{FIDS}->{$name}->{FileRef}, $$PtHash{Out}->{FIDS}->{$name}->{Module},
                                'DSM_Gen_InvContent');
                    }
                }

                # copy group in DIUMPR record array
                $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_GROUP} = $buffer2 ;
              }

            # add DFC name to array in ascending order
            push   @{$$PtHash{Out}->{DIUMPR}->{DIUMPR_FID_SORT}} , $name;

            # Also add the IUMPR relevent FID to the ProCol shiftview list
            my $tmpMod = &trim($$PtHash{Out}->{FIDS}->{$name}->{Module});
            $$PtHash{Out}->{ProCol}->{IUMPRFIdList}->{$tmpMod}->{$name} = $$PtHash{Out}->{FIDS}->{$name}->{FileRef};


            # add array index in DFC specific hash
            $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_ELEMENT_COUNT}
                = $$PtHash{Out}->{counters}->{ALL_IUMPR};

            # increment number of configured IUMPR records
            $$PtHash{Out}->{counters}->{ALL_IUMPR}++;

            # add number of FID into hash
            $$PtHash{Out}->{DIUMPR}->{RatioByFID}->{$name}->{DSM_IUMPR_FID_NUM}
                = $$PtHash{Out}->{FIDS}->{$name}->{FidNum};

          }
  }
# check absolute number of ratios configured and calibrated (8bit + 1 value to encode "unused" => 254)
#
if ( ($$PtHash{Out}->{counters}->{ALL_IUMPR}) + ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DIUMPR_RATIOS}->{content}) > 254 )
{
    &errorLog("More than 254 DIUMPR records are not supported \n"
            . "Number of configurated ratios: " . $$PtHash{Out}->{counters}->{ALL_IUMPR} . "\n"
            . "Number of calibrate ratios:  " . $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DIUMPR_RATIOS}->{content},
              '','','DSM_FId_NumIUMPR');
}


##############################################
# local inhibit definitions in DSQ definitions
##############################################
#
foreach $name (keys %{$$PtHash{Out}->{DSQbyName}})
  {
    #calculate approved local inhibit information, needed for further analyses (e.g. plausibility check)
    @{$$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{APPROVED_LOCAL_INHIBIT}} = ();

    #############################
    # check the local inhibit info of the DSQ definition
    if (exists $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{DSM_LOCAL_INHIBIT}->{content})
      {
        # fetch providing information into buffer
        $buffer =$$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{DSM_LOCAL_INHIBIT}->{content};
        $buffer =~ s/\s//sg;  #remove whitespace

        # remove inhibit limits
        $buffer = &RemoveInhibitLim($buffer, $name,
                    $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{FileRef},
                    $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{Module});

        # replace DFPs
        $buffer = &replaceDFP($buffer);
        # replace sum fault pathes
        $buffer = &replaceDFC($buffer, $$PtHash{Out}->{Subs}->{SumFaultPathDFC},
                              "Replacement of SumFaultPathes in the inhibit definition of $name",
                              $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{FileRef},
                              $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{Module});

#no replacement of Virtual DFCs, because no local inhibit with Virtual DFCs is possible (status of the Virtual DFC cannot be requested)
        # replace Virtual DFCs
#       $buffer = &replaceDFC($buffer, $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC},
#                             "Replacement of Virtual DFCs in the inhibit definition of $name",
#                             $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{FileRef},
#                             $$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{Module});

#        # apply CommonDFCs
#        $buffer = &replaceCommonDFC($buffer);
        # remove empty entries
        $buffer = &RemoveEmptyElements($buffer);
        # remove trailing , which is unnecessary and disturbing
        $buffer =~ s/\A,//;

        my @locInhBuf = split /,/, $buffer;
        foreach my $locInhElem (@locInhBuf)
        {
            my $elem;
            my $index;
            my $limit;
            my $category;
            #limit and category will be ignored, they are already removed
            &splitInhibit($locInhElem,\$elem,\$index,\$limit,\$category);

            #remove the brackets for the index (as done in translateInhibitLimitToInternal)
            $index =~ s/\[|\]//g;

            # check provided element within list of inhibit sources (all DSQs and DFCs)
            if (exists $$PtHash{Out}->{InhSources}->{$elem})
              {
                if ($$PtHash{Out}->{InhSources}->{$elem}->{DSM_TYP} eq "DSQ")
                  {
                    if(!(exists $$PtHash{Out}->{InhSources}->{$elem}->{LOCAL_INHIBIT_FOR}))
                      {
                        $$PtHash{Out}->{InhSources}->{$elem}->{LOCAL_INHIBIT_FOR} = [];
                      }

                    #extend DSQ arrays
                    for ($loop = 0; $loop < $$PtHash{Out}->{InhSources}->{$name}->{ElemCnt}; $loop ++)
                      {
                        # add internal DSQ number to array with provided DSQs
                        push @{$$PtHash{Out}->{InhSources}->{$elem}->{LOCAL_INHIBIT_FOR}},
                               $$PtHash{Out}->{InhSources}->{$name}->{DSM_ELEMENT_COUNT} + $loop;
                      }
                  }
              }
            else
              {
                &processLog("Unknown DSM_LOCAL_INHIBIT element $elem \n"
                          . "in definition of $name"
                          ,$$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{FileRef}
                          ,$$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{Module}, 'DSM_Inh_UnresLoc');
              }


            # change the format for indexes
            if ($index ne "")
            {
                $elem .= "_" . $index;
            }
            #replace arrays
            my $tempLocInh = &replaceArray($elem);
            my @tempLocInhBuf = split /,/, $tempLocInh;

            #check if the element exists and add it to APPROVED_LOCAL_INHIBIT
            foreach my $tempLocInhElem (@tempLocInhBuf)
            {
                if (&doesElementExist($tempLocInhElem))
                {
                    push @{$$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{APPROVED_LOCAL_INHIBIT}}, $tempLocInhElem;
                    if(!(exists $$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_BY}))
                    {
                        $$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_BY} = [];
                    }

                    #add approved local inhibit for DSQ in array LOCAL_INHIBIT_BY
                    push @{$$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_BY}}, $tempLocInhElem;
                }
                else
                {
                    $tempLocInhElem =~ s/::/,/sg; # replace :: with comma for correct processLog
                    &processLog("Unknown DSM_LOCAL_INHIBIT element $tempLocInhElem \n"
                          . "in definition of $name"
                          ,$$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{FileRef}
                          ,$$PtHash{Out}->{DSQbyName}->{$name}->{ElemRef}->{Module}, 'DSM_Inh_UnresLoc');
                }
            }
        }
      }
  }


##############################################
# local inhibit definitions in DFC definitions
##############################################
#
foreach $name (keys %{$$PtHash{Out}->{DFCbyName}})
  {
    #calculate approved local inhibit information, needed for further analyses (e.g. plausibility check)
    @{$$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{APPROVED_LOCAL_INHIBIT}} = ();

    #############################
    # check the local inhibit info of the DFC definition
    if (exists $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{DSM_LOCAL_INHIBIT}->{content})
      {
        # fetch providing information into buffer
        $buffer =$$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{DSM_LOCAL_INHIBIT}->{content};
        $buffer =~ s/\s//sg;  #remove whitespace


        # remove inhibit limits
        $buffer = &RemoveInhibitLim($buffer, $name,
                    $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef},
                    $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module});

        # replace DFPs
        $buffer = &replaceDFP($buffer);
        # replace sum fault pathes
        $buffer = &replaceDFC($buffer, $$PtHash{Out}->{Subs}->{SumFaultPathDFC},
                              "Replacement of SumFaultPathes in the inhibit definition of $name",
                              $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef},
                              $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module});

#no replacement of Virtual DFCs, because no local inhibit with Virtual DFCs is possible (status of the Virtual DFC cannot be requested)
        # replace Virtual DFCs
#       $buffer = &replaceDFC($buffer, $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC},
#                              "Replacement of Virtual DFCs in the inhibit definition of $name",
#                              $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef},
#                              $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module});

#        # apply CommonDFCs
#        $buffer = &replaceCommonDFC($buffer);
        # remove empty entries
        $buffer = &RemoveEmptyElements($buffer);
        # remove trailing , which is unnecessary and disturbing
        $buffer =~ s/\A,//;

        my @locInhBuf = split /,/, $buffer;
        foreach my $locInhElem (@locInhBuf)
        {
            my $elem;
            my $index;
            my $limit;
            my $category;
            #limit and category will be ignored, they are already removed
            &splitInhibit($locInhElem,\$elem,\$index,\$limit,\$category);

            #remove the brackets for the index (as done in translateInhibitLimitToInternal)
            $index =~ s/\[|\]//g;


            # change the format for indexes
            if ($index ne "")
            {
                $elem .= "_" . $index;
            }
            #replace arrays
            my $tempLocInh = &replaceArray($elem);
            my @tempLocInhBuf = split /,/, $tempLocInh;

            #check if the element exists and add it to APPROVED_LOCAL_INHIBIT
            foreach my $tempLocInhElem (@tempLocInhBuf)
            {
                if (&doesElementExist($tempLocInhElem))
                {
                    push @{$$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{APPROVED_LOCAL_INHIBIT}}, $tempLocInhElem;
                    if(!(exists $$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_BY}))
                    {
                        $$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_BY} = [];
                    }

                    #add approved local inhibit for DFC in array LOCAL_INHIBIT_BY
                    push @{$$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_BY}}, $tempLocInhElem;
                }
                else
                {
                    $tempLocInhElem =~ s/::/,/sg; # replace :: with comma for correct processLog
                    &processLog("Unknown DSM_LOCAL_INHIBIT element $tempLocInhElem \n"
                        . "in definition of $name"
                        ,$$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef}
                        ,$$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module}, 'DSM_Inh_UnresLoc');
                }
            }
        }
      }
  }


#calculate index table for fast access
$Count = 0; # init with first number

foreach $name    (sort
                     { $$PtHash{Out}->{InhSources}->{${a}}->{DSM_ELEMENT_COUNT}
                       <=>
                       $$PtHash{Out}->{InhSources}->{${b}}->{DSM_ELEMENT_COUNT}
                     }
                     keys %{$$PtHash{Out}->{InhSources}})
  {
    if(exists $$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_FOR})
      {
        #sort {LOCAL_INHIBIT_FOR} numerical, that the data structure DSQ_numDSQLclInh is filled sorted
        @{$$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_FOR}}
            = sort {$a <=> $b} @{$$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_FOR}};
        # get number of local inhibit sources to calculate next index offset
        $Count += (scalar  @{$$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_FOR}})
                  * $$PtHash{Out}->{InhSources}->{$name}->{ElemCnt};
      }


    # add calculated start index to all DSQs elements
    if ($$PtHash{Out}->{InhSources}->{$name}->{DSM_TYP} eq "DSQ")
      {
        $$PtHash{Out}->{InhSources}->{$name}->{LOCAL_INHIBIT_IDX_START} = $Count;
      }
  }



##############################################################
# checks for sum fault pathes
# necessary input: Local-Inhibit
# therefore must be executed after evaluation of Local-Inihbit
##############################################################
foreach my $sumDFP (keys %{$$PtHash{Out}->{Subs}->{ApprovedSumFaultPathDFP}})
{
    if (exists $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_MAX})
    {
        my $dfcMax_s = $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{DSM_MAX};
        #check for inhibit relation (Local-Inhibit, Providing) which is not allowed
        if (@{$$PtHash{Out}->{DFCbyName}->{$dfcMax_s}->{ElemRef}->{APPROVED_LOCAL_INHIBIT}} > 0)
        {
            my $log_s = "Sum fault path $sumDFP has assinged Max-DFC $dfcMax_s which is Local-Inhibited by the DFCs:\n";
            foreach my $dfc_s (sort @{$$PtHash{Out}->{DFCbyName}->{$dfcMax_s}->{ElemRef}->{APPROVED_LOCAL_INHIBIT}})
            {
                $log_s .= $dfc_s . ', ';
            }
            #remove last ,
            $log_s =~ s/, $//;
            $log_s .= "\nSum fault pathes must be calculated always, therefore inhibiting of sum fault pathes is not allowed.";
            &processLog ($log_s,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_DFP_SumLocInh');
        }
        if (@{$$PtHash{Out}->{Elements}->{$dfcMax_s}->{ProvidedBy}} > 0)
        {
            my $log_s = "Sum fault path $sumDFP has assinged Max-DFC $dfcMax_s which is provided by the FIds:\n";
            foreach my $fid_s (sort @{$$PtHash{Out}->{Elements}->{$dfcMax_s}->{ProvidedBy}})
            {
                $log_s .= $fid_s . ', ';
            }
            #remove last ,
            $log_s =~ s/, $//;
            $log_s .= "\nSum fault pathes must be calculated always, therefore inhibiting of sum fault pathes by FIds is not allowed.";
            &processLog ($log_s,$$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{FileRef}, $$PtHash{Out}->{ALL_DFP}->{$sumDFP}->{Module}, 'DSM_DFP_SumPov');
        }
    }
}

################################################
# evaluation of groups for common MIL debouncing
################################################
#
foreach $name (keys %{$$PtHash{Out}->{DFCbyName}})
  {
    my $i;

    #############################
    # check the local inhibit info of the DFC definition
    if (exists $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{DSM_DFC_GRP_RPR}->{content})
      {
        # fetch providing information into buffer
        $buffer =$$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{DSM_DFC_GRP_RPR}->{content};
        # remove blanks, new lines or carriage returns
        $buffer =~ s/\s|\n|\r//sg;

        $buffer2 = $buffer;
        $buffer2 =~ s/\[.*?\]//sg; #remove array index [] and store DFC raw name in $buffer2

        # look for representative in DFC list
        if (exists $$PtHash{Out}->{InhSources}->{$buffer2})
          {
            # isolate also the element number, if no element number is given default = []
            $buffer3 = $buffer;
            if( $buffer3 =~ m/.*?\[(.+?)\]/sg)
              {
                $buffer3 = $1;
              }
            else
              {
                $buffer3 = ""; # empty means all elements

                # declaration of index relations is necessary if representative is an array
                if ($$PtHash{Out}->{InhSources}->{$buffer2}->{ElemCnt} > 1)
                  {
                    &errorLog("DSM_DFC definition: " . $name ."\n"
                      . "Group representative for common MIL debouncing " . $buffer2 . " is defined as an array.\n"
                      . "Therefore the definiton of index relations is required.",
                      $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef},
                      $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module},
                      'DSM_Gen_ArrayInd');
                  }
              }

            for ($i = 0; $i < $$PtHash{Out}->{InhSources}->{$name}->{ElemCnt}; $i ++)
              {
                # store DFC raw name of representative in full DFC list
                $buffer5 = $buffer2;

                # check if array handling is required
                if  ($buffer3 ne "")
                  {
                    # eval content of brackets
                    $buffer4 = eval($buffer3);
                    &cor_eval( \$buffer4, $@,  "in <DSM_DFC_GRP_RPR> of DSM_DFC $name:\n$buffer3", \"");
                    # check for valid index
                    if ($buffer4 >= $$PtHash{Out}->{InhSources}->{$buffer2}->{ElemCnt})
                      {
                        &errorLog("DSM_DFC definition: " . $name ."\n"
                          . "Evaluation of [" . $buffer3 . "] in <DSM_DFC_GRP_RPR> results in "
                          . $buffer4 . ' for $i = ' . $i . ".\n"
                          . "This value exceeds the array size of: " . $buffer2,
                          $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef},
                          $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module},
                          'DSM_Gen_ArrayInd');
                      }

                    # add index extension to desired representative
                    $buffer5 .= "_" . $buffer4;
                  }
                else
                  {
                    $buffer4 = 0;
                  }


                # check if DFC is not already selected as representative
                if ( (exists $$PtHash{Out}->{DFC_FULL_LIST}->[($$PtHash{Out}->{InhSources}->{$name}
                                                            ->{DSM_ELEMENT_COUNT} + $i - 1)]->{GroupRepr})
                      &&
                     ($$PtHash{Out}->{DFC_FULL_LIST}->[($$PtHash{Out}->{InhSources}->{$name}
                                                       ->{DSM_ELEMENT_COUNT} + $i - 1)]->{GroupRepr} ne $buffer5))
                  {
                    &errorLog("DSM_DFC definition: " . $name ."\n"
                      . "This fault check is already used as representative, hierarchical structure is not allowed.\n"
                      . "Select the same representative for all group members.",
                      $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef},
                      $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module},
                      'DSM_DFC_GrpRprUsed');
                  }

                # fill DFC_FULL_LIST with group representative of the DFC
                $$PtHash{Out}->{DFC_FULL_LIST}->[($$PtHash{Out}->{InhSources}->{$name}
                                                 ->{DSM_ELEMENT_COUNT} + $i - 1)]->{GroupRepr} = $buffer5;

                # add the group representative also to the group representative itself
                $$PtHash{Out}->{DFC_FULL_LIST}->[($$PtHash{Out}->{InhSources}->{$buffer2}
                                                 ->{DSM_ELEMENT_COUNT} + $buffer4 - 1)]->{GroupRepr} = $buffer5;
              }
          }
        elsif ($buffer2 eq '')
        {
            #no element defined => ignore
        }
        else
        {
            &errorLog("DSM_DFC definition: " . $name ."\n"
              . "Group representative for common MIL debouncing " . $buffer2 . " does not exist.",
              $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{FileRef},
              $$PtHash{Out}->{DFCbyName}->{$name}->{ElemRef}->{Module},
              'DSM_DFC_UnresGrpRpr');
        }
      }
  }


##############################################
# Response On Event Type definitions
##############################################
$$PtHash{Out}->{OutEVTVerb} = {};   # empty hash to store the verbal conversion  of Event Types

#---------------------------------------------------------------------
# Fill verbal conversion of event types with the corresponding events
#---------------------------------------------------------------------
my $RefEvtTypeVal;
foreach $RefEvtType (keys %EventTypes)
{
  $RefEvtTypeVal= $EventTypes{$RefEvtType};
  $$PtHash{Out}->{OutEVTVerbVal}->{$RefEvtType} = $RefEvtTypeVal;

  # generate output Hash, to generate internal system constants
  $$PtHash{Out}->{OutEvtTypSYS}->{$RefEvtType}->{content} = 0;
}
  $$PtHash{Out}->{OutEVTVerbVal}->{"none"} = 0;


#---------------------------------------------------------------------
# Collect defined events and appropriated call back functions
# Recognize none defined events
# Mark DSMAUX_FillEvtBuf with 00AA_ in front...
#---------------------------------------------------------------------

if (exists  $$PtHash{DSM}->{DSM_EVT_TYP})  # handle only if event type definitions are found
  {
    # scan all additional event types
    foreach $name (@{$$PtHash{DSM}->{DSM_EVT_TYP}} )
    {
      # scan all event types for existence.
      # if not existent abort script.

      $FoundEvtTriggerType = $name->{DSM_EVT_TRIGGER}->{content};
      # check whether the event trigger is a valid name:
      if (!(exists $EventTypes{$FoundEvtTriggerType}))
        {
          &errorLog("RESPONSE ON EVENT trigger type definition"
             ." does contain the event trigger type $FoundEvtTriggerType which is not supported",
             $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
        }

      # check if event type exist
      foreach $RefEvtType (keys %EventTypes)
      {
        if ($FoundEvtTriggerType eq $RefEvtType)
          {
            # scan all additional call back functions types
            foreach $clbckname (@{$name->{DSM_EVT_CALLBACKS}->{DSM_EVT_CALLBACK}} )
            {
              $ClbckFunc = $clbckname->{content};
              # replace DSMAUX_FillEvtBuf wit special char to sort first (remove it later...)
              $ClbckFunc =~s/DSMAUX_FillEvtBuf/00AA_DSMAUX_FillEvtBuf/;
              # write event type and corresponding call back functions back into local Hash
              $EVTRes{$FoundEvtTriggerType}{$ClbckFunc} +=1;
              # write all found call back functions back into local Hash
              $ClBRes{ALL_ClBckFnc}{$ClbckFunc} +=1;
            }
            # generate output Hash, to define internal system constants
            $$PtHash{Out}->{OutEvtTypSYS}->{$RefEvtType}->{content} = 1;
          }
      }
    }
  }

#------------------------------------------------------------------------------
# generate output Hash, for call back functions dependent of event trigger type
#------------------------------------------------------------------------------
foreach $GENEvtTyp (sort keys %EVTRes)
  {
    for $GENCallBFu (sort keys %{$EVTRes{$GENEvtTyp}})
      {
        $GENCallBFu =~s/00AA_DSMAUX_FillEvtBuf/DSMAUX_FillEvtBuf/;
        push @{$$PtHash{Out}->{RespOnEvent}->{$GENEvtTyp}}, [$GENCallBFu];
      }
  }

#---------------------------------------------------------------------
# generate output Hash, for all used call back functions
#---------------------------------------------------------------------
for $GENCallBFu (sort keys %{$ClBRes{ALL_ClBckFnc}})
  {
    $GENCallBFu =~s/00AA_DSMAUX_FillEvtBuf/DSMAUX_FillEvtBuf/;
    push @{$$PtHash{Out}->{ALL_ClBckFnc}}, [$GENCallBFu];
  }


##############################################
# Dem InitMonitorForEventCallbacks
##############################################
@{$$PtHash{Out}->{DSM_INIT_MONITORS}} =();
%{$$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}} =();
%{$$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS}} =();
@{$$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS_ARRAY}} =();
%{$$PtHash{Out}->{DSM_INIT_MONITORS_PORTS}} =();
if (exists  $$PtHash{DSM}->{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT})
{
    # parse configuration input
    foreach my $curPtr_ph (@{$$PtHash{DSM}->{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT}} )
    {
        my $dfc;
        my $dfcCallback = "0";
        my $dfcPort = "0";
        my $dfcExists = 0;

        $dfc  = $curPtr_ph->{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT_DFC}->{content};

        # callback function XOR RTE port at input
        if (exists  $curPtr_ph->{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT_FUNCTION}->{content} )
        {
            $dfcCallback    = $curPtr_ph->{DSM_CALLBACK_INIT_MONITOR_FOR_EVENT_FUNCTION}->{content};
        }
        else
        {
            # store dfc name as port symbol
            $dfcPort   = $dfc;
        }

        # look if DFC exists in DFC_FULL_LIST
        foreach my $ListedDfc (@{$$PtHash{Out}->{DFC_FULL_LIST}})
        {
            # Check if current DFC is the one used for this mapping
            if ($ListedDfc->{name} eq $dfc)
            {
                # DFC found
                $dfcExists = 1;
                last;
            }
        }

        if ($dfcExists > 0)
        {
            # hash transformation of input
            my %initCallback_h = ();

            $initCallback_h{DFC}->{content} = $dfc;
            $initCallback_h{FUNCTION}->{content} = $dfcCallback;
            $initCallback_h{PORT}->{content} = $dfcPort;

            push @{$$PtHash{Out}->{DSM_INIT_MONITORS}}, \%initCallback_h;

            # callback function per dfc
            if (exists $$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}->{$dfc})
            {
                &errorLog("$dfc has more than one DSM_CALLBACK_INIT_MONITOR_FOR_EVENT_FUNCTION \n"
                          ,$curPtr_ph->{FileRef}, $curPtr_ph->{Module}, 'DSM2AR_InitMonitorForEventDef_MultiCallBacks');
            }
            else
            {
               # callback function and RTE port are exclusive at configuration
               if ($dfcCallback ne "0")
               {
                  $$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}->{$dfc}->{FUNCTION} = $dfcCallback;
               }
               else
               {
                   if ($dfcPort ne "0")
                   {
                        $$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}->{$dfc}->{PORT} = $dfcPort;

                        # create a callback for ports to trigger RTE later
                        my $symbolName = $dfc;
                        $symbolName =~ s/DFC_//i;
                        $dfcCallback = "Rte_Call_Dem_R_CBInitEvt_".$symbolName."_InitMonitorForEvent";

                        $$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}->{$dfc}->{FUNCTION} = $dfcCallback;
                   }
               }
            }
        }
        else
        {
            &processLog("DSM_CALLBACK_INIT_MONITOR_FOR_EVENT_DFC references to dfc element  \""
            . $dfc ."\"  \n"
            . "which does not exist in project \n"
            ,$curPtr_ph->{FileRef}, $curPtr_ph->{Module}, 'DSM2AR_InitMonitorForEventDef_MissDfc');
        }
    }

    # create the mapping from DFC --> callback --> index in callback array
    my $idxNum = 0;
    foreach my $dfcKey (sort (keys %{$$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}}))
    {
        my $dfcCallback = $$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}->{$dfcKey}->{FUNCTION};
        # add callback to callback array and store array index
        if (exists $$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS}->{$dfcCallback} )
        {
            # callback is already in hash and array nothing to do
        }
        else
        {
            # add to hash of C callbacks with index number in callback array
            $$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS}->{$dfcCallback}->{ARRAY_INDEX} = $idxNum;
            $idxNum++;
            # add callback to array
            push @{$$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS_ARRAY}}, $dfcCallback;

            if (exists $$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}->{$dfcKey}->{PORT})
            {
                my $dfcPort= $$PtHash{Out}->{DSM_INIT_MONITORS_BY_DFC}->{$dfcKey}->{PORT};
                # add to hash of RTE ports
                $$PtHash{Out}->{DSM_INIT_MONITORS_PORTS}->{$dfcPort} = 1;
                $$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS}->{$dfcCallback}->{PROTOTYPE} = 0;
            }
            else
            {
                # create extern declaration if callback function is not an RTE port
                $$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS}->{$dfcCallback}->{PROTOTYPE} = 1;
            }

        }
    }
}
$$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTION_NR} = keys(%{$$PtHash{Out}->{DSM_INIT_MONITORS_FUNCTIONS}});
$$PtHash{Out}->{DSM_INIT_MONITORS_PORTS_NR} = keys(%{$$PtHash{Out}->{DSM_INIT_MONITORS_PORTS}});


################################################################################
# Handle Trigger definitions
################################################################################

if (exists  $$PtHash{DSM}->{DSM_DTRG})
  {
    foreach $name (@{$$PtHash{DSM}->{DSM_DTRG}} )
      {
        #############################
        # check the name of the Trigger definition
        if (!(exists $name->{ELEMENT_NAME}->{content}))
          {
            &errorLog("DSM_DTRG definition without ELEMENT_NAME name found",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
          }
        # remove eventuel blanks
        $name->{ELEMENT_NAME}->{content} =~ s/ //sg;
        # copy into local var for easy access
        $ElemName = $name->{ELEMENT_NAME}->{content};

        #Check for duplicate definition
        if(exists $$PtHash{Out}->{DTRG}->{$ElemName})
        {
            &errorLog("DSM_DTRG definition defines $ElemName, twice. \n"
                    . "Original definition in $$PtHash{Out}->{DTRG}->{$ElemName}->{FileRef}.",
                      $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
        }

        # check the naming convention
        if (!($ElemName =~ m/^DTRG_/))
          {
            #special case for legacy triggers
            #they have a different naming convention: \w_17
            if (!($ElemName =~ m/_17$/))
            {
                &processLog("DSM_DTRG definition contains element name  \""
                          . $ElemName ."\"  \n"
                          . "this name is incorrect. It does not start with DTRG_."
                          ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_Name');
            }
          }
        #handle description
        if (exists $name->{DESC_GERMAN}->{content})
          {
            # add description
            $$PtHash{Out}->{DTRG}->{$ElemName}->{DESC_GERMAN} = $name->{DESC_GERMAN}->{content};
          }

        #default description
        if (!exists $name->{DESC})
        {
            $name->{DESC}->{content} = '';
        }
        # add description
        $$PtHash{Out}->{DTRG}->{$ElemName}->{DESC} = $name->{DESC}->{content};

        # handle file ref
        if (exists $name->{FileRef})
        {
            $$PtHash{Out}->{DTRG}->{$ElemName}->{FileRef} = $name->{FileRef};
        }
        # handle module
        if (exists $name->{Module})
        {
            $$PtHash{Out}->{DTRG}->{$ElemName}->{Module} = $name->{Module};
        }

        # handle the optional trigger type
        my $trg_type = "DRIVING_CYCLE";   # default value if not provided in configuration
        if(exists $name->{DSM_DTRG_TYPE}->{content})
        {
            $trg_type =  $name->{DSM_DTRG_TYPE}->{content};
            $trg_type =~ s/\s*//gs;        # Remove white space characters

            ## if tag is empty or not valid then use default and create a log

            if(
                ($trg_type ne "TIME")               &&
                ($trg_type ne "DRIVING_CYCLE")      &&
                ($trg_type ne "KEYON_CYCLE")
              )
            {
                &processLog("DSM_DTRG definition $ElemName contains invalid DSM_DTRG_TYPE configuration."
                            . " Only TIME or DRIVING_CYCLE or KEYON_CYCLE or NONE are the allowed values."
                            . " Default value of DRIVING_CYCLE is used."
                           ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
                $trg_type = "DRIVING_CYCLE";
            }
        }
        $$PtHash{Out}->{DTRG}->{$ElemName}->{TriggerType} = $trg_type;
      }


#### Processing of the triggers is done here

    my @ListTime = ();         ## array for time trigger
    my @ListDC = ();           ## array for driving cycle trigger
    my @ListKC = ();           ## array for key-on cycle trigger
    my $num_triggers;
    my $trig_loop;

    #### Place the triggers inside the local array according to the trigger type

    foreach $name(keys %{$$PtHash{Out}->{DTRG}})
    {
        if($$PtHash{Out}->{DTRG}->{$name}->{TriggerType} eq "TIME")
        {
               push (@ListTime, $name);   # Time based triggers
        }
        elsif($$PtHash{Out}->{DTRG}->{$name}->{TriggerType} eq "KEYON_CYCLE")### KEYON cycle trigger
        {
                push (@ListKC, $name);   # Triggers based on key-on cycle
        }
        else   #### Default all triggers will be in DRIVING CYCLE behaviour
        {
                push (@ListDC, $name);   # Triggers based on driving cycle
        }

    }

    $Count = 0;
    $num_triggers = scalar(@ListTime);

   ###########################################################################################
   ### All the triggers are arranged in a specific order
   ### CAREFUL : Do change the order has this is used in the code to check for boundaries
   ### Any change in the order done here has to be in accordance with the code

   ########################################################################
   ####  Position 1 : All time triggers (including project specific)   ####
   ########################################################################

    for ($trig_loop = 0; $trig_loop < $num_triggers; $trig_loop++)
    {
        $name = $ListTime[$trig_loop];
        $$PtHash{Out}->{DTRG}->{$name}->{Number} = $Count;      ## Trigger id number
        $Count++;
    }
    $$PtHash{Out}->{counters}->{TOTAL_DTRG_TIME} = $Count;      ## Write TIME limit

   ####################################################################################
   ####  Position 2 : All driving cycle (including project specific)                ####
   ####################################################################################
    $num_triggers = scalar(@ListDC);
    for ($trig_loop = 0; $trig_loop < $num_triggers; $trig_loop++)
    {
        $name = $ListDC[$trig_loop];
        $$PtHash{Out}->{DTRG}->{$name}->{Number} = $Count;      ## Trigger id number
        $Count++;
    }
    $$PtHash{Out}->{counters}->{TOTAL_DTRG_DC} = $Count;        ## Write DC limit

   ####################################################################################
   ####  Position 3 : Key-on cycle trigger   ####
   ####################################################################################
    $num_triggers = scalar(@ListKC);
    for ($trig_loop = 0; $trig_loop < $num_triggers; $trig_loop++)
    {
        $name = $ListKC[$trig_loop];
        $$PtHash{Out}->{DTRG}->{$name}->{Number} = $Count;      ## Trigger id number
        $Count++;
    }
    $$PtHash{Out}->{counters}->{TOTAL_DTRG_KC} = $Count;        ## Write KC limit


##### Trigger processing ends here
#    # Add the limit value to the Borders Array
    push @$ctBorder,  $Count;  # add border count to list
    $$PtHash{Out}->{counters}->{ALL_DTRG} = $Count;
  }


  ##################################################
  # create crc signature for defined elements and their numbers to
  # enable control of documentation versions against sw
  ##################################################


  # generate string which contains all element names (sorted) and all assigned numbers
  my $SignStr = "";        # empty start string
  my @SignStrAr;           # array which contains string as integer array


  # DFC elements
  if (defined $$PtHash{Out}->{DFCbyName})
  {
      foreach $name (sort {$$PtHash{Out}->{DFCbyName}->{${a}}->{DSM_ELEMENT_COUNT}
                          <=>
                           $$PtHash{Out}->{DFCbyName}->{${b}}->{DSM_ELEMENT_COUNT}}
                              keys %{$$PtHash{Out}->{DFCbyName}} )
      {
          $SignStr = $SignStr . $name
                              . $$PtHash{Out}->{InhSources}->{$name}->{DSM_ELEMENT_COUNT};
      }
  }

  # DSQ elements
  if (defined $$PtHash{DSM}->{DSM_DSQ})
  {
      foreach $name (sort { ${a}->{OrderNumber}
                             cmp
                            ${b}->{OrderNumber}}
                              @{$$PtHash{DSM}->{DSM_DSQ}} )
      {
          $SignStr = $SignStr . $name->{ELEMENT_NAME}->{content}
                              . $name->{OrderNumber};
      }
  }




  # FId elements
  if (defined $$PtHash{DSM}->{DSM_FID})
  {
      foreach $name (sort {${a}->{FidNum}
                                <=>
                          ${b}->{FidNum}}
                            @{$$PtHash{DSM}->{DSM_FID}} )
      {
          $SignStr = $SignStr . $name->{ELEMENT_NAME}->{content}
                              . $name->{FidNum};
      }
  }



  # convert string into array of integer values of the string characters
  @SignStrAr = unpack('U*', $SignStr);

  # Table for quick crc16 calculation
  my @CrcTab = (
    0x0000,0xC0C1,0xC181,0x0140,0xC301,0x03C0,0x0280,0xC241,0xC601,0x06C0,0x0780,
    0xC741,0x0500,0xC5C1,0xC481,0x0440,0xCC01,0x0CC0,0x0D80,0xCD41,0x0F00,0xCFC1,
    0xCE81,0x0E40,0x0A00,0xCAC1,0xCB81,0x0B40,0xC901,0x09C0,0x0880,0xC841,0xD801,
    0x18C0,0x1980,0xD941,0x1B00,0xDBC1,0xDA81,0x1A40,0x1E00,0xDEC1,0xDF81,0x1F40,
    0xDD01,0x1DC0,0x1C80,0xDC41,0x1400,0xD4C1,0xD581,0x1540,0xD701,0x17C0,0x1680,
    0xD641,0xD201,0x12C0,0x1380,0xD341,0x1100,0xD1C1,0xD081,0x1040,0xF001,0x30C0,
    0x3180,0xF141,0x3300,0xF3C1,0xF281,0x3240,0x3600,0xF6C1,0xF781,0x3740,0xF501,
    0x35C0,0x3480,0xF441,0x3C00,0xFCC1,0xFD81,0x3D40,0xFF01,0x3FC0,0x3E80,0xFE41,
    0xFA01,0x3AC0,0x3B80,0xFB41,0x3900,0xF9C1,0xF881,0x3840,0x2800,0xE8C1,0xE981,
    0x2940,0xEB01,0x2BC0,0x2A80,0xEA41,0xEE01,0x2EC0,0x2F80,0xEF41,0x2D00,0xEDC1,
    0xEC81,0x2C40,0xE401,0x24C0,0x2580,0xE541,0x2700,0xE7C1,0xE681,0x2640,0x2200,
    0xE2C1,0xE381,0x2340,0xE101,0x21C0,0x2080,0xE041,0xA001,0x60C0,0x6180,0xA141,
    0x6300,0xA3C1,0xA281,0x6240,0x6600,0xA6C1,0xA781,0x6740,0xA501,0x65C0,0x6480,
    0xA441,0x6C00,0xACC1,0xAD81,0x6D40,0xAF01,0x6FC0,0x6E80,0xAE41,0xAA01,0x6AC0,
    0x6B80,0xAB41,0x6900,0xA9C1,0xA881,0x6840,0x7800,0xB8C1,0xB981,0x7940,0xBB01,
    0x7BC0,0x7A80,0xBA41,0xBE01,0x7EC0,0x7F80,0xBF41,0x7D00,0xBDC1,0xBC81,0x7C40,
    0xB401,0x74C0,0x7580,0xB541,0x7700,0xB7C1,0xB681,0x7640,0x7200,0xB2C1,0xB381,
    0x7340,0xB101,0x71C0,0x7080,0xB041,0x5000,0x90C1,0x9181,0x5140,0x9301,0x53C0,
    0x5280,0x9241,0x9601,0x56C0,0x5780,0x9741,0x5500,0x95C1,0x9481,0x5440,0x9C01,
    0x5CC0,0x5D80,0x9D41,0x5F00,0x9FC1,0x9E81,0x5E40,0x5A00,0x9AC1,0x9B81,0x5B40,
    0x9901,0x59C0,0x5880,0x9841,0x8801,0x48C0,0x4980,0x8941,0x4B00,0x8BC1,0x8A81,
    0x4A40,0x4E00,0x8EC1,0x8F81,0x4F40,0x8D01,0x4DC0,0x4C80,0x8C41,0x4400,0x84C1,
    0x8581,0x4540,0x8701,0x47C0,0x4680,0x8641,0x8201,0x42C0,0x4380,0x8341,0x4100,
    0x81C1,0x8081,0x4040,
    );

  # now finally the real crc calculation
  my $CRCReg = 0;  # init CRC Register with 0
  my $idx;         # index for table access

  foreach $name (@SignStrAr)   # for all character of input string
  {
    $idx = 0xFF & ($CRCReg ^ $name);  # exclusive or input byte and low byte crc to get table index
    $CRCReg = $CRCReg >> 8;         # shift 8 bits right
    $CRCReg = $CRCReg ^ $CrcTab[$idx]; # exclusive or table value with CRC Register
  }
  # write result to hash
  $$PtHash{CRC} =  $CRCReg ;

  # kill temporary strings
  @SignStrAr = ();
  $SignStr   = "";

  #############################################################################################
  ############ Customer specific faul class parameter - Checks ################################
  #############################################################################################

  $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED} = {};
  if (exists  $$PtHash{DSM}->{DSM_FLT_CLASS_PARAMETER})
  {
      my %CheckDouble2 = ();   # hash for checking of double definitions
      my $flt_prm;
      my $rec_type;
      my $def_val;
      foreach $flt_prm (@{$$PtHash{DSM}->{DSM_FLT_CLASS_PARAMETER}})
      {
         $def_val = 0;

         # Remove blank spaces
         $flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content} =~ s/\s*\t*//g;
         $flt_prm->{DSM_FLT_CLASS_PARAMETER_TYPE}->{content} =~ s/\s*\t*//g;
         $flt_prm->{DSM_FLT_CLASS_PARAMETER_CONV}->{content} =~ s/\s*\t*//g;

         # Check for double implementation
         if (exists  $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}})
         {
            &errorLog("DSM_FLT_CLASS_PARAMETER_NAME definition contains"
            ." $flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content} which is defined double.\n"
            ."previous definition in file "
            . "$$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}->{FILE_REF} "
            ."belonging to module "
            . "$$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}->{MODULE_REF}",
            $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ElemDouble');
         }

         # Check for default value
         if (exists  $flt_prm->{DSM_FLT_CLASS_PARAMETER_DEF_VAL}->{content})
         {
             $flt_prm->{DSM_FLT_CLASS_PARAMETER_DEF_VAL}->{content} =~ s/\s*\t*//g;

             if($flt_prm->{DSM_FLT_CLASS_PARAMETER_DEF_VAL}->{content} ne "")
             {
                 $def_val = $flt_prm->{DSM_FLT_CLASS_PARAMETER_DEF_VAL}->{content};
             }

             #### Check for numeric data and tag has to be attached accordingly ####
             if ($def_val =~ /\D/)
             {
                 $def_val = "<VT>".$def_val."</VT>";
             }
             else
             {
                 $def_val = "<V>".$def_val."</V>";
             }
         }
         else
         {
             $def_val = "<V>".$def_val."</V>";
         }

         # Empty fault parameter tag abort build process
         if ($flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content} eq "")
         {
              &errorLog("Emtpy Tag DSM_FID_FLT_PARAMETER or"
                      ." DSM_FLT_CLASS_PARAMETER_NAME present."
                      ." Please give a fault parameter name or remove the empty tags completely.",
                      $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_InvContent');
         }

         # Empty fault parameter name tag abort build process
         if (exists  $flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content})
         {

             if (!(exists  $flt_prm->{DSM_FLT_CLASS_PARAMETER_TYPE}->{content}) ||
                  ($flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content} eq ""))
             {
                &errorLog("DSM_FLT_CLASS_PARAMETER_TYPE not defined for "
                        . "$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}",
                          $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ReqTagMis');
             }

             if (!(exists  $flt_prm->{DSM_FLT_CLASS_PARAMETER_CONV}->{content})  ||
                  ($flt_prm->{DSM_FLT_CLASS_PARAMETER_CONV}->{content} eq ""))
             {
                &errorLog("DSM_FLT_CLASS_PARAMETER_CONV not defined for "
                        . "$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}",
                          $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ReqTagMis');
             }
         }

         if ($flt_prm->{DSM_FLT_CLASS_PARAMETER_TYPE}->{content} eq "uint8")
         {
             $rec_type = "ValA_Wu8";
         }
         elsif ($flt_prm->{DSM_FLT_CLASS_PARAMETER_TYPE}->{content} eq "uint16")
         {
             $rec_type = "ValA_Wu16";
         }
         else
         {
             &errorLog ("Only uint8 or uint16 is allowed."
                       ." $flt_prm->{DSM_FLT_CLASS_PARAMETER_TYPE}->{content} defined for"
                       ." $flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content} is not allowed",
                       '','','DSM_Gen_InvContent');
         }

         # Write into the hash table
         $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}
                      ->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}
                      ->{PARAMETER_TYPE} = $flt_prm->{DSM_FLT_CLASS_PARAMETER_TYPE}->{content};

         $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}
                      ->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}
                      ->{PARAMETER_CONV} = $flt_prm->{DSM_FLT_CLASS_PARAMETER_CONV}->{content};

         $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}
                      ->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}
                      ->{DATA_TYPE} = $flt_prm->{DSM_FLT_CLASS_PARAMETER_TYPE}->{content};


         $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}
                      ->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}
                      ->{REC_TYPE} = $rec_type;

         $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}
                      ->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}
                      ->{DEFAULT_VAL} = $def_val;

         $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}
                      ->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}
                      ->{FILE_REF} = $flt_prm->{FileRef};

         $$PtHash{Out}->{DSM_FLT_CLASS_PARAMETER_CHECKED}
                      ->{$flt_prm->{DSM_FLT_CLASS_PARAMETER_NAME}->{content}}
                      ->{MODULE_REF} = $flt_prm->{Module};


      }
  }

  #############################################################################################
  ############ Project specific application data for DSM elements #############################
  #############################################################################################

  if (exists  $$PtHash{DSM}->{DSM_PROJ_SPEC_APPL})
  {
      my $def_structname = "DFES";
      my $flt_prm = "";
      my $rec_type = "";
      my $def_val = 0;
      my $dup_check = "";
      my $address_counter = 1;

      ### Generate a list of DFCs which can be used in pavast and pacion file #####

      foreach $flt_prm (@{$$PtHash{DSM}->{DSM_PROJ_SPEC_APPL}})
      {
         $def_val = 0;    ## Default value is set to zero

         $def_structname = "DFES";  ## Default value is set to DFES

         # Remove blank spaces
         $flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content}   =~ s/\s*\t*//g;
         $flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content}   =~ s/\s*\t*//g;
         $flt_prm->{DSM_PROJSPEC_APPLDATA_CONV}->{content}   =~ s/\s*\t*//g;
         $flt_prm->{DSM_PROJSPEC_APPLDATA_TARGET}->{content} =~ s/\s*\t*//g;

         # Empty fault parameter name tag abort build process
         if (!(exists  $flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content}) ||
              ($flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content} eq ""))
         {
             &errorLog("Emtpy Tag DSM_PROJ_SPEC_APPL or"
                      ." DSM_PROJSPEC_APPLDATA_NAME present. Please give a name .",
                       $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ReqTagMis');
         }

         # Empty fault parameter type tag abort build process
         if (!(exists  $flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content}) ||
              ($flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content} eq ""))
         {
             &errorLog("DSM_PROJSPEC_APPLDATA_TYPE not defined for "
                     . "$flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content}",
                       $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ReqTagMis');
         }

         # Empty fault parameter conversion tag abort build process
         if (!(exists  $flt_prm->{DSM_PROJSPEC_APPLDATA_CONV}->{content})  ||
              ($flt_prm->{DSM_PROJSPEC_APPLDATA_CONV}->{content} eq ""))
         {
             &errorLog("DSM_PROJSPEC_APPLDATA_CONV not defined for "
                     . "$flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content}",
                       $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ReqTagMis');
         }

         # Empty fault parameter target tag abort build process
         if (!(exists  $flt_prm->{DSM_PROJSPEC_APPLDATA_TARGET}->{content})  ||
              ($flt_prm->{DSM_PROJSPEC_APPLDATA_TARGET}->{content} eq ""))
         {
             &errorLog("DSM_PROJSPEC_APPLDATA_TARGET not"
                     . " defined for application parameter"
                     . " $flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content}",
                       $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ReqTagMis');
         }
         else
         {
             if ( ($flt_prm->{DSM_PROJSPEC_APPLDATA_TARGET}->{content} ne "DFC")  &&
                  ($flt_prm->{DSM_PROJSPEC_APPLDATA_TARGET}->{content} ne "DSQ")    )
             {
                 &errorLog("Only DFC or DSQ is allowed."
                          ." $flt_prm->{DSM_PROJSPEC_APPLDATA_TARGET}->{content} defined for"
                          ." $flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content} is not allowed",
                           $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_InvContent');
             }
         }

         # Check for structure name. By default "DFES" will be used
         if (exists  $flt_prm->{DSM_PROJSPEC_APPLDATA_STRUCTNAME}->{content})
         {
             $flt_prm->{DSM_PROJSPEC_APPLDATA_STRUCTNAME}->{content} =~ s/\s*\t*//g;
             $def_structname = $flt_prm->{DSM_PROJSPEC_APPLDATA_STRUCTNAME}->{content};

             if (exists $DsmSubModules{$def_structname})
             {
                 # Replace default DFES with the new name requested by the configuration
                 $def_structname = $DsmSubModules{$def_structname};
             }
             else
             {
                 &errorLog("DSM_PROJSPEC_APPLDATA_STRUCTNAME definition contains"
                          ." $flt_prm->{DSM_PROJSPEC_APPLDATA_STRUCTNAME}->{content}"
                          ." which is not allowed."
                          ." Only one of the following DSM sub module name has to be used : "
                          ."DDRC, DFC, DFP, DINH, DIUMPR, DSCHED, DSMAux, DSMDur, DSMRdy, DSQ, DTR, DFES",
                          $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_InvContent');
             }
         }

         # Check for double implementation

         $dup_check = "$def_structname" . "_" . "$flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content}";

         if (exists  $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}{$dup_check})
         {
             &errorLog("DSM_PROJSPEC_APPLDATA_NAME definition contains"
             . " \"$flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content}\" "
             . "with structure name \"$def_structname\" is defined double."
             . " Previous definition in file "
             . "$$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}->{$dup_check}->{FILE_REF} "
             . "belonging to module "
             . "$$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}->{$dup_check}->{MODULE_REF}",
             $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_ElemDouble');
         }

         # Check for default value
         if (exists  $flt_prm->{DSM_PROJSPEC_APPLDATA_DEFVAL}->{content})
         {
             $flt_prm->{DSM_PROJSPEC_APPLDATA_DEFVAL}->{content} =~ s/\s*\t*//g;

             if ($flt_prm->{DSM_PROJSPEC_APPLDATA_DEFVAL}->{content} ne "")
             {
                 $def_val = $flt_prm->{DSM_PROJSPEC_APPLDATA_DEFVAL}->{content};
             }

             #### Check for numeric data and tag has to be attached accordingly ####
             if ($def_val =~ /\D/)
             {
                 $def_val = "<VT>".$def_val."</VT>";
             }
             else
             {
                 $def_val = "<V>".$def_val."</V>";
             }
         }
         else
         {
             $def_val = "<V>".$def_val."</V>";
         }

         if ($flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content} eq "uint8")
         {
             $rec_type = "Val_Wu8";
         }
         elsif ($flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content} eq "uint16")
         {
             $rec_type = "Val_Wu16";
         }
         elsif ($flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content} eq "uint32")
         {
             $rec_type = "Val_Wu32";
         }
         else
         {
             &errorLog("Only uint8 or uint16 or uint32 is allowed."
                      ." $flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content}"
                      ." for $flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content} is not allowed",
                       $flt_prm->{FileRef}, $flt_prm->{Module}, 'DSM_Gen_InvContent');
         }

         # Write into the hash table


         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{APPL_NAME} = $flt_prm->{DSM_PROJSPEC_APPLDATA_NAME}->{content};


         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{DATA_CONV} = $flt_prm->{DSM_PROJSPEC_APPLDATA_CONV}->{content};

         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{DATA_TYPE} = $flt_prm->{DSM_PROJSPEC_APPLDATA_TYPE}->{content};


         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{REC_TYPE} = $rec_type;

         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{TARGET_TYPE} = $flt_prm->{DSM_PROJSPEC_APPLDATA_TARGET}->{content};


         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{DEFAULT_VAL} = $def_val;

         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{FILE_REF} = $flt_prm->{FileRef};

         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{MODULE_REF} = $flt_prm->{Module};


         $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                      ->{$dup_check}
                      ->{STRUCT_NAME} = $def_structname;

         if ($address_counter < 10)
         {
             $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                          ->{$dup_check}
                          ->{ADDR_METHOD} = "ADS_PTA_0"."$address_counter";
         }
         else
         {
             $$PtHash{Out}->{DSM_PROJSPEC_APPLDATA_CHECKED}
                          ->{$dup_check}
                          ->{ADDR_METHOD} = "ADS_PTA_". "$address_counter";
         }

         # The last possible Address method is ADS_PTA_20 hence limit it at 20
         if ($address_counter < 20)
         {
             $address_counter = $address_counter + 1;
         }

      }
  }

  #############################################################################################
  ##  End ### Project specific application data for DSM elements ###################  End   ###
  #############################################################################################


  #############################################################################################
  ############# Write the EEP Block information              ##################################
  ####  EEP Block was static all this time but since the PDTC needed a dynamic element  #######
  ####  the elements in EEP Block are sorted by size to avoid gap bytes                 #######
  #############################################################################################


        my $EEP_PushElement =   {
                                    'EEP_BLOCK_NAME'    =>  {
                                                                'content' => 'DFES_Clear',
                                                            },
                                    'EEP_BLOCK_ELEMENT' =>  [],
                                };

################################################################################################
# Prepare Element Information for PUSH
################################################################################################
        my @array_dsm;
        my $blkElem_count;
        my $hashEEPblock_prop = ();
        my $hashEEP_elem;
        my $pdtc_blk_size;

        my @Block_Element =(
                            (
                              {
                                    'EEP_ARRAY_COLUMN' => '1',
                                    'EEP_REPLACE_LIST' => '0',
                                    'EEP_ELEMENT_NAME' => 'ChkSumPrgEvt',
                                    'EEP_ELEMENT_DESC' => 'Checksum to detect programming event',
                                    'EEP_ARRAY_ROW'    => '1',
                                    'EEP_DATA_TYPE'    => 'UINT64',

                              },


                              {
                                    'EEP_ARRAY_COLUMN' => '1',
                                    'EEP_REPLACE_LIST' => '0',
                                    'EEP_ELEMENT_NAME' => 'LstVisibleClsMsk',
                                    'EEP_ELEMENT_DESC' => 'Last Visibility Class Mask',
                                    'EEP_ARRAY_ROW'    => '1',
                                    'EEP_DATA_TYPE'    => 'UINT16',

                              },
                              {
                                    'EEP_ARRAY_COLUMN' => '1',
                                    'EEP_REPLACE_LIST' => '0',
                                    'EEP_ELEMENT_NAME' => 'LstVisibleStMsk',
                                    'EEP_ELEMENT_DESC' => 'Last Visibility state Mask',
                                    'EEP_ARRAY_ROW'    => '1',
                                    'EEP_DATA_TYPE'    => 'UINT16',

                              }
                            )
                          );

        ###### PDTC Block element processing starts here #######
        # If PDTC is enabled, then create a new block element for the PDTC

        if ($$PtHash{Out}->{SYSCONST}->{DFES_PDTC_SY} == 1)
        {
            if(exists $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_PDTC_ENTRIES}->{content})
            {
                ### This will prevent the configuration of a zero value block element
                if($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_PDTC_ENTRIES}->{content} > 0)
                {
                    $pdtc_blk_size = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_PDTC_ENTRIES}->{content};
                }
                else
                {
                    &errorLog("Zero is not allowed for DSM_CONF_NUM_PDTC_ENTRIES!"
                            . " Please configure a value greater than or equal to 4",'','','DSM_Gen_InvContent');
                }
            }
            else
            {
                $pdtc_blk_size = 4;
            }

            #### Do not remove the comma in EEP_REPLACE_LIST, this is required for an array
            $hashEEP_elem =   {
                                    'EEP_ARRAY_COLUMN' => $pdtc_blk_size,
                                    'EEP_REPLACE_LIST' => '0,',
                                    'EEP_ELEMENT_NAME' => 'pdtcNum',
                                    'EEP_ELEMENT_DESC' => 'List of stored PDTC',
                                    'EEP_ARRAY_ROW'    => '1',
                                    'EEP_DATA_TYPE'    => 'UINT16',

                              };
            push @Block_Element,$hashEEP_elem;
        }
        ###### PDTC Block element processing ends here #######

        @Block_Element = (@Block_Element,
                            (
                              {
                                    'EEP_ARRAY_COLUMN' => '1',
                                    'EEP_REPLACE_LIST' => '0',
                                    'EEP_ELEMENT_NAME' => 'LstClrOrdEEPDltCnt',
                                    'EEP_ELEMENT_DESC' => 'Delete Counter to check if last erase demand was valid',
                                    'EEP_ARRAY_ROW'    => '1',
                                    'EEP_DATA_TYPE'    => 'UINT8',

                              }
                            )
                          );

        if ($$PtHash{Out}->{SYSCONST}->{DSM2SG_EXCH_SC} != 0)
        {
        @Block_Element = (@Block_Element,
                            (
                              {
                                    'EEP_ARRAY_COLUMN' => '1',
                                    'EEP_REPLACE_LIST' => '0',
                                    'EEP_ELEMENT_NAME' => 'EcuId',
                                    'EEP_ELEMENT_DESC' => '2ECU concepts distinct master/slave ECU, here to detect ECU exchange',
                                    'EEP_ARRAY_ROW'    => '1',
                                    'EEP_DATA_TYPE'    => 'UINT8',

                              }
                            )
                          );
        }


        @Block_Element = (@Block_Element,
                            (
                              {
                                    'EEP_ARRAY_COLUMN' => '1',
                                    'EEP_REPLACE_LIST' => '0',
                                    'EEP_ELEMENT_NAME' => 'stClearDTCOriginMskOrder',
                                    'EEP_ELEMENT_DESC' => '(primary/secondary) clear requests to repeat',
                                    'EEP_ARRAY_ROW'    => '1',
                                    'EEP_DATA_TYPE'    => 'UINT8',

                              }
                            )
                          );


        my $numOfBlkElem = @Block_Element;

        for($blkElem_count = 0; $blkElem_count < $numOfBlkElem; $blkElem_count++)
        {

########   Prepare Element Information for PUSH  ###################################################
            $hashEEP_elem = {};
            $hashEEP_elem   =   {
                                 'EEP_ARRAY_COLUMN' => {
                                                         'content' => $Block_Element[$blkElem_count]->{EEP_ARRAY_COLUMN},
                                                       },
                                 'EEP_REPLACE_LIST' => {
                                                         'content' => $Block_Element[$blkElem_count]->{EEP_REPLACE_LIST},
                                                       },
                                 'EEP_ELEMENT_NAME' => {
                                                         'content' => $Block_Element[$blkElem_count]->{EEP_ELEMENT_NAME},
                                                       },
                                 'EEP_ELEMENT_DESC' => {
                                                         'content' => $Block_Element[$blkElem_count]->{EEP_ELEMENT_DESC},
                                                       },
                                 'EEP_ARRAY_ROW' =>    {
                                                         'content' => $Block_Element[$blkElem_count]->{EEP_ARRAY_ROW},
                                                       },
                                 'EEP_DATA_TYPE' =>    {
                                                         'content' => $Block_Element[$blkElem_count]->{EEP_DATA_TYPE},
                                                       },

                                 };
            push @{$EEP_PushElement->{EEP_BLOCK_ELEMENT}}, $hashEEP_elem;

        }

################################################################################################
# Pushing to EEP_BLOCK_PROPERTIES
################################################################################################

        $hashEEPblock_prop = {};
        $hashEEPblock_prop = {

                              'EEP_BLOCK_NAME'       => {
                                                            'content' => 'DFES_Clear'
                                                        },
                              'EEP_BLOCK_DESC'       => {
                                                            'content' => 'EEP block for DFES clear check'
                                                        },
                              'EEP_MEM_NAME'         => {
                                                            'content' => 'Emulation'
                                                        },
                              'EEP_SECURITY_LEVEL'   => {
                                                            'content' => '2'
                                                        },
                              'EEP_READ_PERMISSION'  => {
                                                            'content' => 'NO'
                                                        },
                              'EEP_WRITE_PERMISSION' => {
                                                            'content' => 'NO'
                                                        },
                              'EEP_ERROR_HEALING' =>  {
                                                            'content' => 'YES'
                                                        },
                              'EEP_RAM'             =>  {
                                                            'EEP_BLOCK_IN_RAM'     => {
                                                                                        'content' => 'NO'
                                                                                      },
                                                            'EEP_WRITEBACK_MOMENT' => {
                                                                                        'content' => 'NEVER'
                                                                                      },
                                                            'EEP_CHECKSUM'         => {
                                                                                        'content' => 'NO'
                                                                                      },
                                                        },
                              'EEP_INITS'            => {
                                                            'EEP_MIGRATION_VALUES' => {
                                                                                            'content' => 'REPLACEVALUES'
                                                                                         },
                                                            'EEP_MIGRATION'        => {
                                                                                            'content' => 'YES'
                                                                                         },
                                                            'EEP_CALLBACK_FUNC'       => {
                                                                                            'content' => ''
                                                                                         },
                                                            'EEP_HISTORY'             => {
                                                                                            'content' => 'YES'
                                                                                         },
                                                            'EEP_FIRSTINIT_VALUES'    => {
                                                                                            'content' => 'REPLACEVALUES'
                                                                                          }
                                                        }
                             };


        pop @array_dsm ;
        push @array_dsm, $hashEEPblock_prop ;

################################################################################################
# Push elements of DSM to Eep
################################################################################################
        # WORKAROUND for BCT returning always false for IsModuleExistent("EEP")
        #if (conf_process::IsModuleExistent("EEP"))
        {
            conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_PROPERTIES" ], \@array_dsm );
            conf_process::Push( WhoAmI(), ["EEP", "EEP_BLOCK_CONTENTS" ], [$EEP_PushElement] );
        }


  ################## End of EEP configuration writing #########################################


##################################################
# All processings done
conf_process::Log(" ...done.\n");



#############################
# still to do:
# - check local inhibits: all listed inhibit sources must exist!
# - ?



} # End of processing



#      &generateOutput(
#                      \%DSMHash,     # Hash which contains all definitions after analyse call
#                      \%DSMLegacy,   # hash which contains the legacy dfps
#                      \$StateCount,  # Number of dfc and dsq elements + 1
#                      \@ctBorder,    # Array with the border numbers between groups
#                      \%DSMDebPar,    # hash which contains debounce parameters for integrated pre deb.
#                      \%DSMDeb,      # hash which contains all debounced parameters and their order number
#                      $gen_headers_target,
#                      $gen_csources_target,
#                      $gen_report_target,
#                      \($self_store_dir . "/" . $OutDefines),  # file reference with output definitions
#                     );


##############################################
# Creates the new data structures for the official export of DSM generated
# hash/data , which is required by other modules e.g : DFCOBSVR
##############################################
sub Process_DSMGen
{
    my $PtDSM = $_[0];                    # hash which contains all definitions after analyse call
    my $PtDSMGen = $_[1];                 # hash to be filled with the DSM generated/modified data

    # A new data structure according to the confrules
    $$PtDSMGen{'DSMGEN'} = {};
    $$PtDSMGen{'DSMGEN'}{'DSM_GEN_DFC'} = [];


    foreach my $dfc(keys %{$$PtDSM{Out}->{DFCbyName}})
    {
        my %dfc_h = ();

        #Extract the necessary infomration related to the dfc
        $dfc_h{'DSM_GEN_DFC_NAME'}->{'content'} = $dfc;
        $dfc_h{'DSM_GEN_DFC_ID'}->{'content'} = $$PtDSM{Out}->{InhSources}->{$dfc}->{DSM_ELEMENT_COUNT};
        $dfc_h{'DSM_GEN_DFC_SIZE'}->{'content'} = $$PtDSM{Out}->{DFCbyName}->{$dfc}->{'ElemRef'}->{'DSM_ELEMENT_COUNT'}->{'content'};
        $dfc_h{'Module'} = $$PtDSM{Out}->{DFCbyName}->{$dfc}->{'ElemRef'}->{'Module'};
        $dfc_h{'FileRef'} = $$PtDSM{Out}->{DFCbyName}->{$dfc}->{'ElemRef'}->{'FileRef'};


        #Push the required dfc information into the standard format as in confrules
        push @{$$PtDSMGen{'DSMGEN'}{'DSM_GEN_DFC'}},\%dfc_h;

   }

}



sub generateOutput
  {
    local $/;
    # parameter passing:
    my $PtHash       =  $_[0];   # Hash which contains all definitions after analyse call
    my $PtLegacy     =  $_[1];   # hash which contains the legacy dfps
    my $CtElements   =  $_[2];   # number of dsq and dfc elements
    my $ctBorder     =  $_[3];   # array with border numbers between groups
    my $PtDebPar     =  $_[4];   # hash which contains debounce parameters for integrated pre deb.
    my $PtDeb        =  $_[5];   # hash which contains debounce parameters for integrated pre deb.
    my $header_out   =  $_[6];   # Include path for generated files
    my $source_out   =  $_[7];   # path for generated source files
    my $docu_out     =  $_[8];   # path for logging/documentation files
    my $pavast_out   =  $_[9];   # path for pavast files
    my $PtOutDefines =  $_[10];  # hash which contains definition of output processing
    my $PtOutDFCDefines = $_[11]; # templates for DFC calibration paramters
    my $export_out   =  $_[12];  # path for export files
    my $pavala_out   =  $_[13];  # path for pavala files
    my $adx_out      =  $_[14];  # path for adx files
    my $arxml_out    =  $_[15];  # path for arxml files
    my $del_char_out =  $_[16];  # path for cal_del_characteristics-files, if not yet supported by conf_process path is the report file path

    my @FilesToGen ;             # prototype for array to load with eval

    my %additionalPaVaLaEntries = readPaVaLaEntries();

    # private loop variables and buffers
    my $outfile;
    my $outfilename;
    my $outfileBasename;
    my $outfilecontent = "";
    my $loopPt;
    my $name2;
    my $buffer;
    my $buffer2;
    my $LOOP;
    my $EvRes;
    my $IdCount = 1000;
    my $fileCont;

    my $SWCalAccess;    # stores current calibration access at file generation
    my $SWCalAccessEnf; # stores current calibration access at file generation (enforced inhibits)
    my $SWCalAccessRcm; # stores current calibration access at file generation (recommended inhibits)
    my $adxLoopIdx;     # stores element index at file generation
    my $dump_id;        # identifies the loops during eval of dump file

    #copy of global variabels, because they are not visible in the template files
    my $isBQDump_s = $isBQ_s;
    my %InhTranslateDump = %InhTranslate;
    my $spareFIdNameDump_s = $spareFIdName_s;

    $fileCont = conf_process::GetFileContent(WhoAmI(), $$PtOutDefines);
    eval $fileCont;


    conf_process::Exit("can't create output information from template file: $@") if $@;

    ##############################################
    # define generated syntax by hash containing all, this can be later
    # read from a file by eval and allowes then flexible changes and configurations
    ##############################################
    # fixed text strings which will be used always at the top of the files
    # for C context:
    my $CHead        =
      "/*********************************************************************************************\n"
    . " *   This is an automatically generated file! D o  n o t   e d i t ! \n"
    . " *   \n"
    . " *   The file is created by the DSM scripts based on the information given by the\n"
    . " *   MSR modul definition files.\n"
    . " *  \n"
    . " *********************************************************************************************/\n";



    ##############################################
    # Generate the files defined by configuration hash
    ##############################################
    # for all files to generate
    GENERATE_LOOP: foreach  $outfile (@FilesToGen)
    {
        # check for conditional execution
        #my $loc_var = $$outfile{"FILE"};
        #print "\n aktuell File '$loc_var' bearbeitet";
        if (exists ${$outfile}{"CHECK"})
        {
            $EvRes = eval(${$outfile}{"CHECK"});
            &cor_eval(\$EvRes, $@, " generate condition of ". $$outfile{"FILE"} . "\n" .  ${$outfile}{"CHECK"}, \"");
            # continue with next file, if conditional execution FALSE
            unless ($EvRes) { next GENERATE_LOOP; }
        }

        # open the configurated file:
        $outfilename = ${$outfile}{"FILE"};
        $outfilecontent = "";


        # write header with auto generated statement and fixed part
        # but write the general header not for xml files, because in xml it is not interpreted as
        # comment
        if(!($outfilename =~ m/.*?\.xml/sg))
        {
            if(!($outfilename =~ m/.*?\.arxml/sg)) # AUTOSAR XML
            {
                if(!($outfilename =~ m/.*?\.adx/sg)) # address calculator
                {
                    if(!($outfilename =~ m/.*?\.xcs/sg))
                    {
                        $outfilecontent .= $CHead;
                    }
                }
            }
        }

        $buffer = ${$outfile}{"FIX"};
        # evaluate within a loop all expressions in :: :: and insert result
        # instead of the expression
        while ($buffer =~ m/::(.*?)::/s)
        {
            # evaluate result
            $EvRes = eval ($1);
            &cor_eval(\$EvRes, $@, " $outfilename  FIX : \n$1", \"");
            # and insert it
            $buffer =~ s/::.*?::/$EvRes/s;
        }
        $buffer =~ s/\\:\\:\\:\\:/::/gm;
        $outfilecontent .= $buffer;

        # generate all loops specified for this file
        foreach $loopPt (@{@{$outfile}{"LOOPS"}})
        {
            $dump_id = ${$loopPt}{LOOP_ID};

            if (exists ${$loopPt}{LOOP_COND})
            {
                $EvRes = eval(${$loopPt}{LOOP_COND});
                &cor_eval(\$EvRes, $@, "condition of loop $dump_id". $$outfile{"FILE"} . "\n" .  ${$loopPt}{LOOP_COND}, \"");
                # continue with next loop, if conditional execution FALSE
                if (!$EvRes)
                {
                    next;
                }
            }

            $buffer = ${$loopPt}{ LOOPHEAD};
            # evaluate within a loop all expressions in :: :: and insert result
            # instead of the expression
            while ($buffer =~ m/::(.*?)::/s)
            {
                # evaluate result
                $EvRes = eval ($1);
                &cor_eval( \$EvRes, $@, " $outfilename ($dump_id) LOOPS: \n$1 ", \"");
                # and insert it
                $buffer =~ s/::.*?::/$EvRes/s;
            }

            $buffer =~ s/\\:\\:\\:\\:/::/gm;
            $outfilecontent .= $buffer;

            # foreach element within loop
            my @mrange = eval (${$loopPt}{LOOPCONTROL});
            &cor_eval( \@mrange,  $@, " $outfilename  ($dump_id) LOOPCONTROL: \n${$loopPt}{LOOPCONTROL}", []);
            foreach $LOOP (@mrange)
            {
                $IdCount ++; # increment id counter to generate a unique id for this loop
                             # (this is only necessary for xml files)

                $buffer = ${$loopPt}{LOOPBODY};  # get loop text from configuration hash
                # evaluate within a loop all expressions in :: :: and insert result
                # instead of the expression

                # avoid recursive subsitution (i.e. allow :: as text)
                while ($buffer =~ m/::(.*?)::.*/s)
                {
                    # evaluate result
                    $EvRes = eval ($1);
                    &cor_eval(\$EvRes, $@, " $outfilename ($dump_id) LOOPBODY \n$1", \"");
                    # and insert it
                    $buffer =~ s/::.*?::/$EvRes/s;
                }

                $buffer =~ s/\\:\\:\\:\\:/::/gm;
                $outfilecontent .= $buffer;
            }

            $buffer = ${$loopPt}{ LOOPFOOTER};
            # evaluate within a loop all expressions in :: :: and insert result
            # instead of the expression
            while ($buffer =~ m/::(.*?)::/s)
            {
                # evaluate result
                $EvRes = eval ($1);
                &cor_eval(\$EvRes, $@, " $outfilename ($dump_id) FOOTER: \n$1 ", \"");
                # and insert it
                $buffer =~ s/::.*?::/$EvRes/s;
            }

            $buffer =~ s/\\:\\:\\:\\:/::/gm;
            $outfilecontent .= $buffer;
        }

        conf_process::Log("Generating File $outfilename \n");
        conf_process::GenerateFile($outfilename,
                                   $outfilecontent);
    }

    undef @FilesToGen;  # template no longer needed



####################################################################################################
# generate the DFC calibration parameters from own template file to reduce overhead
####################################################################################################

    my $DFC;
    my %DFCCalibration = ();  # create hash which will contain the configuration data

    $fileCont = conf_process::GetFileContent(WhoAmI(), $$PtOutDFCDefines);
    eval $fileCont;
    conf_process::Exit("can't create output information from template file: $@") if $@;

    foreach  $outfile (@{$DFCCalibration{PARAMETERS}})
    {
       # open the configurated file:
       $outfileBasename = ${$outfile}{"FILENAME"};

       # the following line assumes that only pavast files are in the template. If any other files
       # are introduced in the template,then it should be handled appropriately by appending the
       # correct path to $outfileBasename
       $outfilename = $pavast_out . $outfileBasename;

       $outfilecontent = "";

       ##########################################
       # generate the fixed header part of the file
       $buffer = $DFCCalibration{TEMPLATES}->{ ${$outfile}{TEMPLATE} }->{HEAD_FIX};

       # replace within a loop all variable names given in the paramter definition
       # (the unnecessary Filename and Template reference are not treated separate, because
       # they cause no problem
       $buffer =~ s/\$/:::/sg;    # replace $ by ::: to make it possible to search for

       foreach $LOOP (keys %{$outfile})
       {
           $buffer2 = ':::' . $LOOP;
           $EvRes = ${$outfile}{$LOOP};
           $buffer =~ s/$buffer2/$EvRes/sg;
       }
       # evaluate within a loop all expressions in :: :: and insert result
       # instead of the expression
       while ($buffer =~ m/::(.*?)::/s)
       {
           # evaluate result
           $EvRes = eval ($1);
            &cor_eval(\$EvRes, $@, " $OutDFCDefines  \n$1", \"");

           # and insert it
           $buffer =~ s/::.*?::/$EvRes/s;
       }
       $outfilecontent .= $buffer;




       ###########################################
       # loop over all DFC (including array elements!) to generate Pavast section,
       # Output loop string one time for each DFC and replace the variables

       $buffer = $DFCCalibration{TEMPLATES}->{ ${$outfile}{TEMPLATE} }->{LOOP1};
       $buffer =~ s/\$/:::/sg;    # replace $ by ::: to make it possible to search for
       # replace the variables only one time (runtime)
       foreach $LOOP (keys %{$outfile})
       {
           $buffer2 = ':::' . $LOOP;
           $EvRes = ${$outfile}{$LOOP};
           $buffer =~ s/$buffer2/$EvRes/sg;
       }
       # now the loop for each DFC:
       foreach $DFC (@{$$PtHash{Out}->{DFC_FULL_LIST}})
       {
           $buffer2 =   $buffer;     # work on copy
           # evaluate within a loop all expressions in :: :: and insert result
           # instead of the expression
           while ($buffer2 =~ m/::(.*?)::/s)
           {
               # evaluate result
               $EvRes = eval ($1);
               &cor_eval( \$EvRes, $@, " $OutDFCDefines \n$1", \"");

               # and insert it
               $buffer2 =~ s/::.*?::/$EvRes/s;
           }
           $outfilecontent .= $buffer2;
       }

       ##########################################
       # generate the fixed middle part of the file
       $buffer = $DFCCalibration{TEMPLATES}->{ ${$outfile}{TEMPLATE} }->{FIXED};

       # replace within a loop all variable names given in the paramter definition
       # (the unnecessary Filename and Template reference are not treated separate, because
       # they cause no problem
       $buffer =~ s/\$/:::/sg;    # replace $ by ::: to make it possible to search for

       foreach $LOOP (keys %{$outfile})
       {
           $buffer2 = ':::' . $LOOP;
           $EvRes = ${$outfile}{$LOOP};
           $buffer =~ s/$buffer2/$EvRes/sg;
       }
       # evaluate within a loop all expressions in :: :: and insert result
       # instead of the expression
       while ($buffer =~ m/::(.*?)::/s)
       {
           # evaluate result
           $EvRes = eval ($1);
            &cor_eval(\$EvRes, $@, " $OutDFCDefines  \n$1", \"");

           # and insert it
           $buffer =~ s/::.*?::/$EvRes/s;
       }
       $outfilecontent .= $buffer;

       ###########################################
       # loop over all DFC (including array elements!) to generate Pacoin sections,
       # Output loop string one time for each DFC and replace the variables

       $buffer = $DFCCalibration{TEMPLATES}->{ ${$outfile}{TEMPLATE} }->{LOOP2};
       $buffer =~ s/\$/:::/sg;    # replace $ by ::: to make it possible to search for
       # replace the variables only one time (runtime)
       foreach $LOOP (keys %{$outfile})
       {
           $buffer2 = ':::' . $LOOP;
           $EvRes = ${$outfile}{$LOOP};
           $buffer =~ s/$buffer2/$EvRes/sg;
       }
       # now the loop for each DFC:
       foreach $DFC (@{$$PtHash{Out}->{DFC_FULL_LIST}})
       {
           $buffer2 =   $buffer;     # work on copy
           # evaluate within a loop all expressions in :: :: and insert result
           # instead of the expression
           while ($buffer2 =~ m/::(.*?)::/s)
           {
               # evaluate result
               $EvRes = eval ($1);
               &cor_eval( \$EvRes, $@, " $OutDFCDefines \n$1", \"");

               # and insert it
               $buffer2 =~ s/::.*?::/$EvRes/s;
           }
           $outfilecontent .= $buffer2;
       }

       ##########################################
       # generate the fixed bottom part of the file
       $buffer = $DFCCalibration{TEMPLATES}->{ ${$outfile}{TEMPLATE} }->{FOOT};

       # replace within a loop all variable names given in the paramter definition
       # (the unnecessary Filename and Template reference are not treated separate, because
       # they cause no problem
       $buffer =~ s/\$/:::/sg;    # replace $ by ::: to make it possible to search for

       foreach $LOOP (keys %{$outfile})
       {
           $buffer2 = ':::' . $LOOP;
           $EvRes = ${$outfile}{$LOOP};
           $buffer =~ s/$buffer2/$EvRes/sg;
       }
       # evaluate within a loop all expressions in :: :: and insert result
       # instead of the expression
       while ($buffer =~ m/::(.*?)::/s)
       {
           # evaluate result
           $EvRes = eval ($1);
           &cor_eval( \$EvRes, $@, "$OutDFCDefines \n$1", \"");

           # and insert it
           $buffer =~ s/::.*?::/$EvRes/s;
       }
       $outfilecontent .= $buffer;


        conf_process::Log("Generating File $outfilename \n");
        conf_process::GenerateFile($outfilename,
                                   $outfilecontent);

    }

    undef %DFCCalibration;   # template no longer necessary

 }

####################################################################################################
# generate method
####################################################################################################
sub Generate
{

    conf_process::Log("\n# begin generate phase for " . WhoAmI() . "\n");

    # Generate master/slave-specific files.
    if (defined &dsmbas2ecu_coorr::Generate)
    {
        dsmbas2ecu_coorr::Generate($gen_csources_target);
    }

    ###########################################################################
    # register dynamically created artifacts
    ###########################################################################

    if ($DSMHash{Out}->{SYSCONST}->{DINH_FID_VIEW_SC} > 0)
    {
        #register files for FId-View
        if (exists &conf_process::RegisterDynamicArtifact)
        {
            conf_process::RegisterDynamicArtifact('dinh_fidview_auto.adx');
            conf_process::RegisterDynamicArtifact('dinh_fidview_auto_pavast.xml');
            conf_process::RegisterDynamicArtifact('dsm_auto_cal_del_characteristics.txt');
        }
        else
        {
            &errorLog("FId-View is activated (DINH_FID_VIEW_SC). For the FId-View the feature RegisterDynamicArtifact is required but not supported by ConfProcess in current PVER.\n"
                    . "Please update ConfProcess to PTC : ConfProcess / 1.16.1; 0.",
                      '','', 'DSM_Gen_FeatureNotSupported');
        }
    }

    ###########################################################################
    # generate the output files from the processing results
    ###########################################################################

    conf_process::Log("# begin writing configuration files  ");

     &generateOutput(
                     \%DSMHash,     # Hash which contains all definitions after analyse call
                     \%DSMLegacy,   # hash which contains the legacy dfps
                     \$StateCount,  # Number of dfc and dsq elements + 1
                     \@ctBorder,    # Array with the border numbers between groups
                     \%DSMDebPar,    # hash which contains debounce parameters for integrated pre deb.
                     \%DSMDeb,      # hash which contains all debounced parameters and their order number
                     $gen_headers_target,
                     $gen_csources_target,
                     $gen_report_target,
                     $gen_pavastvariant_target,
                     \($self_store_dir . "/" . $OutDefines),  # file reference with output definitions
                     \($self_store_dir . "/" . $OutDFCDefines),  # file reference with DFC calibration paramters
                     $gen_export_target,
                     $gen_pavala_target,
                     $gen_adx_target,
                     $gen_arxml_target,
                     $gen_del_char_target
                    );

    generateDTROutput(
                        \%DSMHash,            # Hash which contains all definitions after analyse call
                        $gen_headers_target,  # Include path for generated files
                        $gen_csources_target, # path for generated source files
                        $gen_report_target,   # path for generated source files
                        $gen_pavastvariant_target,   # path for pavast files
                        \($self_store_dir . "/dsmbas_dtr_out_pl.dump" ),  # file reference with output definitions
                        $gen_adx_target
                     );

    generateRdyOutput(
                        \%DSMHash,            # Hash which contains all definitions after analyse call
                        $gen_headers_target,  # Include path for generated files
                        $gen_csources_target, # path for generated source files
                        $gen_report_target,   # path for generated source files
                        $gen_pavastvariant_target,   # path for pavast files
                        \($self_store_dir . "/dsmbas_rdy.dump" ),  # file reference with output definitions
                        $gen_adx_target
                     );

    #print dsm_instances.csv
    &print_instances();



#    conf_process::Log(" ...done.\n");
}


sub processDSMConfigurations
  {

    # parameter passing:
    my $PtHash       =  $_[0];    # Hash which contains all definitions after analyse call

    my $Parm;                     # parameter for loop
    my $Param;                    # parameter for loop
    my $Param2;                   # parameter for 2nd (inner) loop
    my $buffer;                   # working buffer
    my @optArray;                 # array for options
    my $sysconstName;             # name of system constant
    my $sysconstValue;            # value of system constant

    # scan all textual [boolean] options:
    #   generate warning if option unknown
    #   set value for each found option
    # after this loop all option values exist and are stored in hash %txtOptConfs
    foreach $Parm (keys %txtOptConfs)
    {
        if(exists $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content})
        {
            # parameter was defined, check it now
            conf_process::Log("$Parm found in configuration\n");

            # convert comma separated values to an array (and change to upper case)
            # remove whitespaces characters
            $buffer = $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content};
            $buffer =~ s/\s*//sg;
            @optArray = split(",", uc($buffer));

            foreach $Param2 (@optArray)
            {
                if (exists $txtOptConfs{$Parm}{$Param2})
                {
                    $txtOptConfs{$Parm}{$Param2} = 1;
                }
                else
                {
                    &processLog("DSM Configuration: warning: option $Param2 unknown - ignored.\n"
                              . "$Param2 no option within tag <$Parm>"
                                ,'','','DSM_Gen_InvContent');
                }
            }
         }
    }
    # LEGACY
    # VIRTUAL_DFP is not supported anymore, functionality moved to switch INCA_SIGNALS
    if (($txtOptConfs{DSM_CONF_ADD_FILES}->{VIRTUAL_DFP} > 0) && ($txtOptConfs{DSM_CONF_ADD_FILES}->{INCA_SIGNALS} == 0))
    {
        $txtOptConfs{DSM_CONF_ADD_FILES}->{INCA_SIGNALS} = 1;
        &infoLog("DSM_CONF_ADD_FILES option INCA_SIGNALS activated because VIRTUAL_DFP is activated.",'','','DSM_Conf_InconsistAdap');
    }
    if ($txtOptConfs{DSM_CONF_ADD_FILES}->{INCA_SIGNALS} > 0)
    {
        #activate the DSM_CONF_BITMASK_LABELS LDF and TST
        if ($txtOptConfs{DSM_CONF_BITMASK_LABELS}->{DFC_LDF} == 0)
        {
            $txtOptConfs{DSM_CONF_BITMASK_LABELS}->{DFC_LDF} = 1;
            &infoLog("DSM_CONF_BITMASK_LABELS option DFC_LDF activated because DSM_CONF_ADD_FILES option INCA_SIGNALS is activated.",'','','DSM_Conf_InconsistAdap');
        }
        if ($txtOptConfs{DSM_CONF_BITMASK_LABELS}->{DFC_TST} == 0)
        {
            $txtOptConfs{DSM_CONF_BITMASK_LABELS}->{DFC_TST} = 1;
            &infoLog("DSM_CONF_BITMASK_LABELS option DFC_TST activated because DSM_CONF_ADD_FILES option INCA_SIGNALS is activated.",'','','DSM_Conf_InconsistAdap');
        }
    }

    # storing these checked options in the global hash tree for easy access
    $$PtHash{DSM}->{DSM_CONF}->{OPTIONS} = \%txtOptConfs;
    # store those options also in Out hash to have access in dsm_core_plaus
    $$PtHash{Out}->{DSM_CONF}->{OPTIONS} = \%txtOptConfs;

    # scan all textual [boolean] options that can be repeated multiple times:
    #   generate warning if option unknown
    #   set value for each found option
    # after this loop all option values exist and are stored in hash %txtOptArrConfs
    foreach $Parm (keys %txtOptArrConfs)
    {
        if(exists $$PtHash{DSM}->{DSM_CONF}->{$Parm})
        {
            # parameter was defined, check it now
            conf_process::Log("$Parm found in configuration\n");
            $buffer = "";
            foreach $Param (@{$$PtHash{DSM}->{DSM_CONF}->{$Parm}})
            {
                # Combine multiple configuration lists into a single,large comma separated list
                $buffer .= $Param->{'content'} . ",";
            }
            # now remove the trailing comma
            $buffer =~ s/,$//;
            # Now convert comma separated values to an array (and change to upper case)
            # remove whitespaces characters
            $buffer =~ s/\s*//sg;
            @optArray = split(",", uc($buffer));

            foreach $Param2 (@optArray)
            {
                if (exists $txtOptArrConfs{$Parm}{$Param2})
                {
                    $txtOptArrConfs{$Parm}{$Param2} = 1;
                }
                else
                {
                    #TODO: Check what happens if a tag ends with a comma or multiple commas exist sequentially
                    &errorLog("DSM Configuration: option $Param2 unknown.\n"
                              . "$Param2 is not an option within tag <$Parm>"
                                ,'','','DSM_Gen_InvContent');
                }
            }
         }
    }
    foreach $Param(keys %txtOptArrConfs)
    {
        # storing these checked options in the global hash tree for easy access
        $$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{$Param} =  $txtOptArrConfs{$Param};
        # store those options also in Out hash to have access in dsm_core_plaus
        $$PtHash{Out}->{DSM_CONF}->{OPTIONS}->{$Param} =  $txtOptArrConfs{$Param};
    }

    # parse and check system conditions pushed to DSM_PROCESS via confdata files
    foreach $Parm (@{$$PtHash{DSM}->{DSM_SYSCONST_INPUT}})
    {

        $sysconstName = &trim($$Parm{DSM_SYSCONST_NAME}->{content});
        $sysconstValue = &trim($$Parm{DSM_SYSCONST_VALUE}->{content});
        # check for valid value of system constant(+/- integer)
        if($sysconstValue =~/^[+-]?\d+$/)
        {
            if (exists $$PtHash{Out}->{SYSCONST}->{$sysconstName})
            {
                &processLog("DSM Configuration: warning: $sysconstName pushed twice to DSM_CONF.",'','','DSM_Conf_SysDouble');

                if ($$PtHash{Out}->{SYSCONST}->{$sysconstName} != $sysconstValue)
                {
                    &errorLog("DSM Configuration: $sysconstName pushed twice with different values to dsmbas_process",'','','DSM_Conf_SysDouble');
                }
            }
            else
            {
                $$PtHash{Out}->{SYSCONST}->{$sysconstName} =  $sysconstValue;
            }
        }
        else
        {
            conf_process::Exit("System constant ".$sysconstName." required by dsmbas_process is not assigned with any value.");
        }
    }
    # check if all required system conditions are set
    $buffer = "";   # collect all missing system constants to one error message
    foreach $Parm (@requiredSyConds_a)
    {
        if (!exists($$PtHash{Out}->{SYSCONST}->{$Parm}))
        {
            $buffer .= ", " . $Parm;
        }
    }
    if ($buffer ne "")
    {
        $buffer = substr $buffer, 2;
        &errorLog("DSM Configuration: no value for $buffer pushed to dsmbas_process",'','','DSM_Conf_SysMis');
    }

    # Remove inhibit limit Def25_Deb0 from all hash
    if($$PtHash{Out}->{SYSCONST}->{DINH_DEF25DEB0DI_SC} == 1)
    {
       delete $InhConditionDFC{'Df4_Db0'} ;
       delete $dfcInhLimDSMTOOL_h{'Def25_Deb0'} ;
       delete $InhTranslate{'InhLimit_Def_4_Deb_0'} ;
    }
    #determine if project uses BQ- or XDI-Process based on system constants
    if (   ($$PtHash{Out}->{SYSCONST}->{CMBTYP_SY} == $$PtHash{Out}->{SYSCONST}->{CMBTYP_GS}) #GS project (must use BQ- or XDI-process)
        || ($$PtHash{Out}->{SYSCONST}->{XDI_SC} > 0))                                        #XDI activated
    {
        $isBQ_s = 1;
    }
    else
    {
        $isBQ_s = 0;
    }

    ### process the configuration of read-only exceptions

    # create an empty hash for easier dump processing
    $PtHash->{Out}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTL_FIDS} = {};
    $PtHash->{Out}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN} = {};

    # Set the force readwrite status to 0 by default
    $PtHash->{Out}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN}->{IUMPR_CTGEN_TIFUENGOPMIN_READWRITE} = 0;

    if ((exists $PtHash->{DSM})&&
        (exists $PtHash->{DSM}->{DSM_CONF})&&
        (exists $PtHash->{DSM}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTIONS}))
    {
        foreach my $exCatInput_ph (@{$PtHash->{DSM}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTIONS}})
        {
            # looping all exception categories but currently only one is supported
            if ((exists $exCatInput_ph->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTL_FIDS})&&
                (exists $exCatInput_ph->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTL_FIDS}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTL_FID}))
            {
                foreach my $exFidInput_ph (@{$exCatInput_ph->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTL_FIDS}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTL_FID}})
                {
                    $PtHash->{Out}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTL_FIDS}->{&trim($exFidInput_ph->{content})} = 1;
                }
            }

            if (exists $exCatInput_ph->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN})
            {
                foreach my $exctGenInput_ph (@{$exCatInput_ph->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN}})
                {

                    $buffer = &trim($exctGenInput_ph->{content});

                    if ($buffer =~ m/tiFuEngOpMin_C/s)
                    {
                        $PtHash->{Out}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN}->{IUMPR_CTGEN_TIFUENGOPMIN_READWRITE} = 1;
                    }
                    else
                    {
                        # print warning if specified value is not empty
                        if($buffer ne "")
                        {
                            # Unsupported lablel configured
                            # generate warning and ignore
                            &processLog("DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN: unsupported value $exctGenInput_ph->{content} \n"
                                  . "Only tiFuEngOpMin_C is supported"
                                    ,'','','DSM_Conf_InvValueDef');
                        }
                    }
                }
            }
        }

        # Check whether force readonly is condfigured without configuring Read only for DIUMPR_CTGEN
        if(($PtHash->{Out}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN}->{IUMPR_CTGEN_TIFUENGOPMIN_READWRITE} == 1) &&
           ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DIUMPR_CTGEN} == 0))
        {
                &processLog("DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN: configuration for \n"
                          . "force readonly present, but DIUMPR_CTGEN not in DSM_CONF_READONLY_LABELS"
                            ,'','','DSM_Conf_Inconsist');
        }
    }


    # if DIUMPR_CTGEN is not configured, then tiFuEngOpMin_C should be read write
    if($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DIUMPR_CTGEN} == 0)
    {
          $PtHash->{Out}->{DSM_CONF}->{DSM_CONF_READONLY_EXCEPTION_DIUMPRCTGEN}->{IUMPR_CTGEN_TIFUENGOPMIN_READWRITE} = 1;
    }

    # if DDRC is configured as READONLY label, then generate a warning in the Log Entry.
    if($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DDRC} > 0)
    {
      &processLog("DSM Configuration: DSM_CONF_READONLY_LABELS = DDRC is no longer supported as an option under DSM_CONF_READONLY_LABEL."
                   ,'','','DSM_Gen_OldFeature');
    }

    # parse and check standard configuration
    # (plausibility filter before first usage)
    # Handle parameters for standard configuration

    foreach $Parm (keys %StandardConfNum)
    {
        if(exists $$PtHash{DSM}->{DSM_STANDARD_CONFIG}->{$Parm}->{content})
        {
            # parameter was defined, check it now
            conf_process::Log("$Parm found in configuration\n");

            # remove whitespaces and non digit characters
            $buffer = $$PtHash{DSM}->{DSM_STANDARD_CONFIG}->{$Parm}->{content};
            $buffer =~ s/\s*//sg;

            $buffer =~ s/\D*//sg;

            # check if at least one number is given
            unless($buffer =~ m/\d+/s)
            {
                # no number given
                # generate warning and use default
                &infoLog("DSM standard configuration: $Parm supplied but contains\n"
                          . "no valid number. Default value $StandardConfNum{$Parm}->{DEFAULT} used."
                            ,'','','DSM_Conf_StdDef');

                $buffer = $StandardConfNum{$Parm}->{DEFAULT};
            }

            $buffer = int $buffer;

            # if not in alowed range give warning and use default
            unless(   ($buffer >= $StandardConfNum{$Parm}->{MIN})
                    &&($buffer <= $StandardConfNum{$Parm}->{MAX}))
            {
                &infoLog("DSM standard configuration: $Parm supplied but value"
                   . " \"$$PtHash{DSM}->{DSM_STANDARD_CONFIG}->{$Parm}->{content}\"\n"
                   . "outside allowed range from $StandardConfNum{$Parm}->{MIN} to $StandardConfNum{$Parm}->{MAX}\n"
                   . "Default value $StandardConfNum{$Parm}->{DEFAULT} used."
                   ,'','','DSM_Conf_StdDef');

                $buffer = $StandardConfNum{$Parm}->{DEFAULT};
            }

            # write value back to hash
            $$PtHash{Out}->{StandardConfig}->{$Parm} = $buffer;
        }
        else
        {
            # parameter missing, create it with default
            $$PtHash{Out}->{StandardConfig}->{$Parm} = $StandardConfNum{$Parm}->{DEFAULT};
            &infoLog("DSM standard configuration: $Parm not supplied,\n"
                      . "Default value $StandardConfNum{$Parm}->{DEFAULT} used."
                      ,'','','DSM_Conf_StdDef');
        }
    }

    foreach $Parm (keys %StandardConfTxt)
    {
        if(exists $$PtHash{DSM}->{DSM_STANDARD_CONFIG}->{$Parm}->{content})
        {
            # parameter was defined, check it now
            conf_process::Log("$Parm found in configuration \n");

            # remove whitespaces
            $buffer = &trim($$PtHash{DSM}->{DSM_STANDARD_CONFIG}->{$Parm}->{content});

            # check if a valid value is given
            if (exists $StandardConfTxt{$Parm}->{$buffer})
            {
                # use corresponding value
                $$PtHash{Out}->{StandardConfig}->{$Parm} = $StandardConfTxt{$Parm}->{$buffer};
            }
            else
            {
                #invalid value
                &errorLog("DSM standard configuration: Invalid value $buffer for $Parm given.",
                          '','','DSM_Gen_InvContent');
            }
        }
        else
        {
            # parameter missing, create it with default
            $$PtHash{Out}->{StandardConfig}->{$Parm} = $StandardConfTxt{$Parm}->{DEFAULT};
            &infoLog("DSM standard configuration: $Parm not supplied,\n"
                      . "Default value $StandardConfTxt{$Parm}->{DEFAULT} used."
                      ,'','','DSM_Conf_StdDef');
        }
    }


    # change configuration for BQ-Process
    if ($isBQ_s)
    {
        # change defaults of abort conditions for BQ-Process
        $AbortConditions{DSM_ABORT_COND_DINH_LIMIT}->{DEFAULT} = 1;
        $AbortConditions{DSM_ABORT_COND_INFINITE_HEALDEB}->{DEFAULT} = 1;
    }
    else
    {
        #deactivate plausibility checks for projects without BQ-Process
        $PtHash->{DSM}->{DSM_CONF}->{DSM_PLAUSIBILITY_ACTIVATE_CHECK}->{content} = 0;
    }
    #change default if old layout of DFC_CtlMsk is used
    if ($$PtHash{Out}->{SYSCONST}->{DFC_CTLDISBLLAYOUT_SY} == 0)
    {
        $AbortConditions{DSM_ABORT_COND_DIFF_RESET_INIT_CANC}->{DEFAULT} = 0;
    }
    ### DSM_ABORT_COND configuration element parsing ###
    # parse and check abort conditions
    foreach $Parm (keys %AbortConditions)
    {
        if(exists $$PtHash{DSM}->{DSM_ABORT_COND}->{$Parm}->{content})
        {
            # parameter was defined, check it now
            conf_process::Log("$Parm found in configuration \n");

            # remove whitespaces and non digit characters
            $buffer = $$PtHash{DSM}->{DSM_ABORT_COND}->{$Parm}->{content};
            $buffer =~ s/\s*//sg;

            $buffer =~ s/\D*//sg;

            # check if at least one number is given
            unless($buffer =~ m/\d+/s)
            {
                # no number given
                # generate warning and use default
                &processLog("DSM_ABORT_COND: $Parm supplied but contains\n"
                          . "no valid number. Default value $AbortConditions{$Parm}->{DEFAULT} used."
                            ,'','','DSM_Conf_InvValueDef');

                $buffer = $AbortConditions{$Parm}->{DEFAULT};
            }

            $buffer = int $buffer;

            # if not in alowed range give warning and use default
            unless(   ($buffer >= $AbortConditions{$Parm}->{MIN})
                    &&($buffer <= $AbortConditions{$Parm}->{MAX}))
            {
                &processLog("DSM_ABORT_COND: $Parm supplied but value"
                   . " \"$$PtHash{DSM}->{DSM_ABORT_COND}->{$Parm}->{content}\"\n"
                   . "outside allowed range from $AbortConditions{$Parm}->{MIN} to $AbortConditions{$Parm}->{MAX}\n"
                   . "Default value $AbortConditions{$Parm}->{DEFAULT} used."
                   ,'','','DSM_Conf_InvValueDef');

                $buffer = $AbortConditions{$Parm}->{DEFAULT};
            }

            # write value back to hash
            $$PtHash{Out}->{AbortConditions}->{$Parm} = $buffer;
        }
        else
        {
            # parameter missing, create it with default
            $$PtHash{Out}->{AbortConditions}->{$Parm} = $AbortConditions{$Parm}->{DEFAULT};
            # suppress warning because default value is recommended
            #&processLog("DSM_ABORT_COND: $Parm not supplied,\n"
            #          . "Default value $AbortConditions{$Parm}->{DEFAULT} used."
            #          ,'','','DSM_Conf_NoValueDef');
        }
    }


    ### DSM_LEGACY_REMOVE configuration element parsing ###
    # parse and check leagacy remove
    foreach $Parm (keys %LegacyRemove)
    {
        if(exists $$PtHash{DSM}->{DSM_LEGACY_REMOVE}->{$Parm}->{content})
        {
            # parameter was defined, check it now
            conf_process::Log("$Parm found in configuration \n");

            # remove whitespaces and non digit characters
            $buffer = $$PtHash{DSM}->{DSM_LEGACY_REMOVE}->{$Parm}->{content};
            $buffer =~ s/\s*//sg;

            $buffer =~ s/\D*//sg;

            # check if at least one number is given
            unless($buffer =~ m/\d+/s)
            {
                # no number given
                # generate warning and use default
                &processLog("DSM_LEGACY_REMOVE: $Parm supplied but contains\n"
                          . "no valid number. Default value $LegacyRemove{$Parm}->{DEFAULT} used."
                            ,'','','DSM_Conf_InvValueDef');

                $buffer = $LegacyRemove{$Parm}->{DEFAULT};
            }

            $buffer = int $buffer;

            # if not in alowed range give warning and use default
            unless(   ($buffer >= $LegacyRemove{$Parm}->{MIN})
                    &&($buffer <= $LegacyRemove{$Parm}->{MAX}))
            {
                &processLog("DSM_LEGACY_REMOVE: $Parm supplied but value"
                   . " \"$$PtHash{DSM}->{DSM_LEGACY_REMOVE}->{$Parm}->{content}\"\n"
                   . "outside allowed range from $LegacyRemove{$Parm}->{MIN} to $LegacyRemove{$Parm}->{MAX}\n"
                   . "Default value $LegacyRemove{$Parm}->{DEFAULT} used."
                   ,'','','DSM_Conf_InvValueDef');

                $buffer = $LegacyRemove{$Parm}->{DEFAULT};
            }

            # write value back to hash
            $$PtHash{Out}->{LegacyRemove}->{$Parm} = $buffer;
        }
        else
        {
            # parameter missing, create it with default
            $$PtHash{Out}->{LegacyRemove}->{$Parm} = $LegacyRemove{$Parm}->{DEFAULT};
            # suppress warning because default value is recommended
            #&processLog("DSM_LEGACY_REMOVE: $Parm not supplied,\n"
            #          . "Default value $LegacyRemove{$Parm}->{DEFAULT} used."
            #          ,'','','DSM_Conf_NoValueDef');
        }
    }


    # maximal number of permanent DTCs must not be larger than number of available DFES entries
    if (exists $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DFES_ENTRIES}->{content})
    {
        {
              $AllConfs{DSM_CONF_NUM_PDTC_ENTRIES}->{MAX} =
              $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DFES_ENTRIES}->{content};
        }
    }
    else
    {
        # use the resulting DFES entry number after checking against %AllConfs
        $AllConfs{DSM_CONF_NUM_PDTC_ENTRIES}->{MAX} =
           $AllConfs{DSM_CONF_NUM_DFES_ENTRIES}->{DEFAULT};
    }

    ## Check if the support for PDTC is enabled, only then read only configuration for
    ## PDTC is allowed
    if ($$PtHash{Out}->{SYSCONST}->{DFES_PDTC_SY} == 0)
    {

        ### Since PDTC is disabled, suppress all further warnings for this feature

        $AllConfs{DSM_CONF_NUM_PDTC_ENTRIES}->{WARN} = "N";

        if ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DFES_NUMPDTC} > 0)
        {
            &errorLog("DSM Configuration: DFES_PDTC_SY=0 and read only of DFES_NUMPDTC not allowed",'','','DSM_Conf_Inconsist');
        }
    }

    # checks on DFC_CTLDISBLLAYOUT_SY, DFC_CTLMSKBYTES_SY, DFC_DISBLMSKBYTES_SY
    if ($$PtHash{Out}->{SYSCONST}->{DFC_CTLDISBLLAYOUT_SY} > 1)
    {
        &errorLog("DSM Configuration: DFC_CTLDISBLLAYOUT_SY must be 0 or 1",'','','DSM_Gen_InvContent');
    }
    if (($$PtHash{Out}->{SYSCONST}->{DFC_CTLMSKBYTES_SY} == 0)||($$PtHash{Out}->{SYSCONST}->{DFC_CTLMSKBYTES_SY} > 2))
    {
        &errorLog("DSM Configuration: DFC_CTLMSKBYTES_SY must be 1 or 2",'','','DSM_Gen_InvContent');
    }
    if (($$PtHash{Out}->{SYSCONST}->{DFC_DISBLMSKBYTES_SY} == 0)||($$PtHash{Out}->{SYSCONST}->{DFC_DISBLMSKBYTES_SY} == 3)||($$PtHash{Out}->{SYSCONST}->{DFC_DISBLMSKBYTES_SY} > 4))
    {
        &errorLog("DSM Configuration: DFC_DISBLMSKBYTES_SY must be 1 or 2 or 4",'','','DSM_Gen_InvContent');
    }
    if ($$PtHash{Out}->{SYSCONST}->{DFC_CTLDISBLLAYOUT_SY} == 0)
    {
        # one byte control and one or four bytes disable masks are only allowed for new layout
        if ($$PtHash{Out}->{SYSCONST}->{DFC_CTLMSKBYTES_SY} == 1)
        {
            &errorLog("DSM Configuration: DFC_CTLDISBLLAYOUT_SY=0 DFC_CTLMSKBYTES_SY=1 not supported",'','','DSM_Conf_Inconsist');
        }
        if ($$PtHash{Out}->{SYSCONST}->{DFC_DISBLMSKBYTES_SY} == 1)
        {
            &errorLog("DSM Configuration: DFC_CTLDISBLLAYOUT_SY=0 and DFC_DISBLMSKBYTES_SY=1 not supported",'','','DSM_Conf_Inconsist');
        }
        if ($$PtHash{Out}->{SYSCONST}->{DFC_DISBLMSKBYTES_SY} == 4)
        {
            &errorLog("DSM Configuration: DFC_CTLDISBLLAYOUT_SY=0 and DFC_DISBLMSKBYTES_SY=4 not supported",'','','DSM_Conf_Inconsist');
        }
        if ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DFC_CTLMSK} > 0)
        {
            &errorLog("DSM Configuration: DFC_CTLDISBLLAYOUT_SY=0 and read only of DFC_CtlMsk not allowed",'','','DSM_Conf_Inconsist');
        }
        if ($$PtHash{Out}->{SYSCONST}->{DFC_CALPRMSTATDISBLMSK_SC} > 0)
        {
            &errorLog("DSM Configuration: DFC_CTLDISBLLAYOUT_SY=0 and DFC_CALPRMSTATDISBLMSK not allowed to be enabled",'','','DSM_Conf_Inconsist');
        }
    }

    # control mask as global label and pre calibration (~read only) makes no sense
    if (  ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_GLOBAL_LABEL}->{DFC_CTLMSK} > 0)
        &&($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DFC_CTLMSK} > 0))
    {
        &errorLog("DSM Configuration: DFC control mask as global label "
        ."and read only is not supported",'','','DSM_Conf_Inconsist');
    }
    #if DFC_CtlMsk is set to read only force consistency of ResetAtIni and ResetAtCancAfterr
    if (   ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DFC_CTLMSK} > 0)
        && ($$PtHash{Out}->{AbortConditions}->{DSM_ABORT_COND_DIFF_RESET_INIT_CANC} == 0))
    {
        $$PtHash{Out}->{AbortConditions}->{DSM_ABORT_COND_DIFF_RESET_INIT_CANC} = 1;
        processLog("ReadOnly for DFC_CtlMsk is activated (DFC_CTLMSK set in DSM_CONF_READONLY_LABELS)\n".
                   "but AbortCondition for consistency check between ResetAtIni and ResetAtCancAfterr is deactivated (DSM_ABORT_COND_DIFF_RESET_INIT_CANC).\n".
                   "Because the inconsistency cannot be changed by calibration the AbortCondition is forced to be activated.",'','','DSM_Conf_InconsistAdap');
    }
    #No Warnings because of Standard Configuration
    if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DFESCLS} ne 'NONE')
    {
        $AllConfs{DSM_CONF_NUM_CLASSES}->{WARN} = "N";
    }

    #No Warnings for freeze frame configuration if automatic configuration is activated
    if (exists $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN} && $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FRZFR_SIGNAL_ASSGN}->{content} == 2)
    {
        $AllConfs{DSM_CONF_NUM_FRFR_SIGNALS}->{WARN} = "N";
        $AllConfs{DSM_CONF_NUM_FRFR_BYTES}->{WARN} = "N";
    }

    # scan all possible numeric tags for existence. If existent check value range
    # if not existent create with default value. After this function has run,
    # all other functions (the output-dumps) can rely on the existence of each key.
    foreach $Parm (keys %AllConfs)
    {
        if(exists $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content})
        {
            # parameter was defined, check it now
            conf_process::Log("$Parm found in configuration\n");

            # remove whitespaces and non digit characters
            $buffer = $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content};
            $buffer =~ s/\s*//sg;

            if (   ($AllConfs{$Parm}->{MIN} ne "text")
                || ($AllConfs{$Parm}->{MAX} ne "text"))
            {


            #Even though the function is passed with the error text,the error is genrated only in the case of invalid input
            #This function call should always happen before the transformation "s/\D*//sg" since "s/\D*//sg" will convert values
            #like 1.5 to 15 wherein 1.5 is not an integer and the build should be aborted,but 15 is still a valid integer.
            &ValidateIntIp("In Standard DSM Configuration, ".$Parm
                           ." which expects integer value is configured with a non integer value : ".$buffer.".\n"
                           ,\$buffer,'','');

            $buffer =~ s/\D*//sg;

            # check if at least one number is given
            unless($buffer =~ m/\d+/s)
            {
                # no number given
                # generate warning and use default
                if ($AllConfs{$Parm}->{WARN} eq "Y")
                {
                    &processLog("DSM Configuration: $Parm supplied but contains no valid\n"
                              . "number. Default value $AllConfs{$Parm}->{DEFAULT} used."
                                ,'','','DSM_Conf_InvValueDef');
                }
                $buffer = $AllConfs{$Parm}->{DEFAULT};
            }

            $buffer = int $buffer;

            # if not in alowed range give warning and use default
            unless(   ($buffer >= $AllConfs{$Parm}->{MIN})
                    &&($buffer <= $AllConfs{$Parm}->{MAX}))
            {
                if ($AllConfs{$Parm}->{WARN} eq "Y")
                {
                    &processLog("DSM Configuration: $Parm supplied but value"
                       . " \" $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content} \" outside allowed range\n"
                       . "range from $AllConfs{$Parm}->{MIN} to $AllConfs{$Parm}->{MAX}\n"
                       . "Default value $AllConfs{$Parm}->{DEFAULT} used."
                       ,'','','DSM_Conf_InvValueDef');
                }
                $buffer = $AllConfs{$Parm}->{DEFAULT};
            }

            }
            else
            {
                if ($buffer eq "" )
                {
                   $buffer = $AllConfs{$Parm}->{DEFAULT};
                   if ($AllConfs{$Parm}->{WARN} eq "Y")
                   {
                       &processLog("DSM Configuration: $Parm supplied but contains no valid\n"
                                 . "text value. Default $AllConfs{$Parm}->{DEFAULT} used."
                                   ,'','','DSM_Conf_InvValueDef');
                   }
                }

            }
            # write value back to hash
            $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content} = $buffer;
        }
        else
        {
            # parameter missing, create it with default
            $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content} =
               $AllConfs{$Parm}->{DEFAULT};
            if ($AllConfs{$Parm}->{WARN} eq "Y")
            {
                &infoLog("DSM Configuration: $Parm not supplied,\n"
                       . "default value: $AllConfs{$Parm}->{DEFAULT} used."
                        ,'','','DSM_Conf_NoValueDef');
            }
        }
    }

    # 2. check for dependent configuration parameters (already checked ...)
    # IUMPR: allocate no more activation observer than (calibration) ratios
    if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DIUMPR_RATIOS}->{content} <
        $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DIUMPR_SIG}->{content} )
    {
        # originally the the number was lowered to ...RATIOS
        # in order make DSM more transparent (no invisible transformations ...)
        # this case leads to a make abort

        &processLog("DSM Configuration: number of requested IUMPR activation observer (DSM_CONF_NUM_DIUMPR_SIG)\n"
                              . "exceeds number of allocated IUMPR ratios (DSM_CONF_NUM_DIUMPR_RATIOS)!\n"
                              . "Please allocate only minimal ressources \n"
                              . "(signal observer only for IUMPR records which use missing physical activity to stop denominator)"
                                ,'','','DSM_Conf_Inconsist');

        &errorLog("DSM Configuration faulty:\n"
                . "number of requested IUMPR activation observer (DSM_CONF_NUM_DIUMPR_SIG)\n"
                . "exceed number of calibratable IUMPR records.\n"
                . "Decrease content of tag <DSM_CONF_NUM_DIUMPR_SIG>\n",
                '','','DSM_Conf_Inconsist');

        #$$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DIUMPR_SIG}->{content} =
        #  $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DIUMPR_RATIOS}->{content};
    }


    #### Special handling of DSM Configuration data of DSM_CONF_DTC_TABLE ####

    # Create table with default values (New additions has to be added here!) #
    $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCOTABLE} = 1; ## DTCO Not used ##
    $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCMTABLE} = 0; ## DTCM  ##
    $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCXTABLE} = 0; ## DTCX  ##

    if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DTC_TABLE}->{content} == 1)
    {
        # Set as default. This has been added only for readability. Only DTCO enabled
        $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCOTABLE} = 1;  ## DTCO Enabled ##
    }
    elsif ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DTC_TABLE}->{content} == 2)
    {
        # DTCO & DTCM enabled
        $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCMTABLE} = 1;  ## DTCM  Enabled ##
    }
    elsif ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DTC_TABLE}->{content} == 3)
    {
        # DTCO, DTCM & DTCX enabled
        $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCMTABLE} = 1;  ## DTCM  Enabled ##
        $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCXTABLE} = 1;  ## DTCX  Enabled ##
    }
    elsif ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DTC_TABLE}->{content} == 12)
    {
        # DTCO & DTCX enabled
        $$PtHash{Out}->{DSM_CONF_DTC_TABLE}->{DSMCONF_NUMDTCXTABLE} = 1;  ## DTCX  Enabled ##
    }
    else
    {
        &processLog("DSM Configuration: DSM_CONF_NUM_DTC_TABLE supplied but value"
                  . " \" $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_DTC_TABLE}->{content} \""
                  . " is not supported DTC. \nOnly values 1, 2, 3 or 12 are supported. \n"
                  . "Only one table DTCO used."
                  ,'','','DSM_Conf_InvValueDef');
    }



    ######################## Special handling ends here ######################
    #
    # if simple default value not enough - check value consistency:
    # plausibility checks of configuration parameter
    #
    # size of FID observation arrays
    if ( ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_FIDOBSV_RLS}->{content} == 0) ||
         ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_FIDOBSV_INH}->{content} == 0)  )
    {
        $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_FIDOBSV_RLS}->{content} = 0;
        $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_SIZE_FIDOBSV_INH}->{content} = 0;
        $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FIDOBSV} = 0;
    }
    else
    {
        $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_FIDOBSV} = 1;
    }

    #
    # code snippet by chance here (usage of configuration parameter)
    #
    # generate a list of environment classes (necessary for output generation)
    my $i;    # loop index

    for($i = 1;
        $i <= $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_CLASSES}->{content};
        $i ++)
    {
        # to ensure the same number of letters (correct sequence in INCA window) this code may be used
        # currently not active since changes in DCM-File must be coordinated ...
        #
        # my $j;
        # if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_ENV_BLK_CLASSES}->{content} > 99)
        # {
        #   $$PtHash{DSM}->{DSM_CONF}->{ENV_CLASS_LIST}->[$i - 1] = sprintf ("xSet%3d", $i);
        # }
        # else
        # {
        #   $$PtHash{DSM}->{DSM_CONF}->{ENV_CLASS_LIST}->[$i - 1] = sprintf ("xSet%2d", $i);
        # }
        #
        $$PtHash{DSM}->{DSM_CONF}->{ENV_CLASS_LIST}->[$i - 1] = "xSet" . $i;
    }

    # generate infos derived from configuration (currently just generate data for IUMPR_GroupVerb conversion
    &prepare_generate1;
  }

sub reportDSMConfigurations
  {

    # parameter passing:
    my $PtHash       =  $_[0];    # Hash which contains all definitions after analyse call

    my $Parm;                     # parameter for loop
    my $Param;                    # parameter for loop
    my $Param2;                   # parameter for 2nd (inner) loop

    my $hsPtrTxtConf = $$PtHash{DSM}->{DSM_CONF}->{OPTIONS};
    if ($$hsPtrTxtConf{DSM_CONF_ADD_FILES}{ADD_INFO})
    {
        # write log-file with all choosen configuration values
        my @options;
        my $add_info = "\n\n Configuration parameters \n\n Values:\n";
        foreach $Parm (sort (keys %AllConfs))
        {
            $add_info .= "   $Parm \t = " . $$PtHash{DSM}->{DSM_CONF}->{$Parm}->{content} . "\n";
        }
        # add relevant system constants
        $add_info .= &print_sysconst;

        $add_info .= "\n Options:\n";
        foreach $Parm (sort (keys %txtOptConfs))
        {
            @options = sort ( keys %{$txtOptConfs{$Parm}} );
            $add_info .= "   $Parm: \n";
            foreach $Param2 (@options)
            {
                if ($$hsPtrTxtConf{$Parm}{$Param2})
                {
                    $add_info .= "         " . $Param2 . "\t - yes \n";
                }
                else
                {
                    $add_info .= "        [" . $Param2 . "\t - no] \n";
                }
            }
        }

        #
        # additional documentation of some "non-conf" parameters
        #
        $add_info .= "\n parameters (DTR):\n";
        $add_info .= "         CAN DTR Elements:   \t " . $$PtHash{Out}->{DTR_SIZE}->{SIZE_CAN} . "\n";
        $add_info .= "         K-Line DTR Elements:\t " . $$PtHash{Out}->{DTR_SIZE}->{SIZE_K} . "\n";


        $add_info .= "\n parameters (readiness):\n";
        my $rdy_ref = $$PtHash{Out}->{RDY_LST};
        @options = keys( %$rdy_ref);
        foreach $Param (@options)
        {
            $add_info .= "         " . $Param                 . " \t  = " .
                         $$rdy_ref{$Param}->{SIZE} . "\n";
            $add_info .= "         " . $Param                 . " \t  = " .
                         $$rdy_ref{$Param}->{SIZE_PID41} . " (PID41 specific)" . "\n";
        }

        #standard configuration

        $add_info .= "\n\n Standard configuration parameters \n\n Values:\n";
        foreach $Parm (sort (keys %{$$PtHash{Out}->{StandardConfig}}))
        {
            $add_info .= "   $Parm \t = " . $$PtHash{Out}->{StandardConfig}->{$Parm} . "\n";
        }

        conf_process::RegisterDynamicArtifact('dsm_conf_report.txt');

        conf_process::GenerateFile($gen_report_target . "dsm_conf_report.txt",
                                           $add_info);
    }
  }

#
# normalize hash (adapt to current DTD)
#
sub normalizeDTD {

    ###########################################################################
    # convert the old definition Tags to the new tags and remove old branches
    ###########################################################################
    my %TranslateKeys = (
                           MESSAGE          => ""
                         , ELEMENT_COUNT    => ""
                         , LOCAL_INHIBIT    => ""
                         , DEB_METHOD       => ""
                         , CAL_PAR          => ""
                         , SAME_TEST_COND   => ""
                         , MIL              => ""
                         , ENG_SHUG_OFF     => ""   # misspelling of first version, eliminate later
                         , ENG_SHUT_OFF     => ""
                         , RESET_AT_INIT    => ""
                         , IS_INHIBITED_BY  => ""
                         , PROVIDING        => ""
                         , MIN              => ""
                         , MAX              => ""
                         , SIG              => ""
                         , NPL              => ""
                        );


    # process all DFC (old tagname changed to new tag name)
    if(exists  $DSMHash{DSM}->{DFC})
      {
        @ArrayCopy =  @{$DSMHash{DSM}->{DFC}};
        foreach $ListName (@ArrayCopy)
          {
            # evaluate the size of the array
            $IndexBuffer  = scalar  @{$DSMHash{DSM}->{DSM_DFC}};
            foreach  $KeyName (keys %{$ListName})
              {
                $KeyBuffer = $KeyName ;
                # remove whitespace
                $KeyBuffer =~ s/\s//sg;
                # insert DSM_ in front of Keyword if key is in translate list
                if(exists $TranslateKeys{$KeyBuffer})
                  {
                    $KeyBuffer = "DSM_" . $KeyBuffer;
                  }
                $HashBuffer = $ListName->{$KeyName};
                # insert now the renamed element and its sub elements into destination
                $DSMHash{DSM}->{DSM_DFC}->[$IndexBuffer]->{$KeyBuffer}=  $HashBuffer;
              }
          }
        $DSMHash{DSM}->{DFC} = ();
      }



    # process all DSQ (old tagname changed to new tag name)
    if(exists  $DSMHash{DSM}->{DSQ})
      {
        @ArrayCopy =  @{$DSMHash{DSM}->{DSQ}};
        foreach $ListName (@ArrayCopy)
          {
            # evaluate the size of the array
            $IndexBuffer  = scalar  @{$DSMHash{DSM}->{DSM_DSQ}};
            foreach  $KeyName (keys %{$ListName})
              {
                $KeyBuffer = $KeyName ;
                # remove whitespace
                $KeyBuffer =~ s/\s//sg;
                # insert DSM_ in front of Keyword if key is in translate list
                if(exists $TranslateKeys{$KeyBuffer})
                  {
                    $KeyBuffer = "DSM_" . $KeyBuffer;
                  }
                $HashBuffer = $ListName->{$KeyName};
                # insert now the renamed element and its sub elements into destination
                $DSMHash{DSM}->{DSM_DSQ}->[$IndexBuffer]->{$KeyBuffer}=  $HashBuffer;
              }
          }
        $DSMHash{DSM}->{DSQ} = ();
      }


    # process all FID (old tagname changed to new tag name)
    if(exists  $DSMHash{DSM}->{FID})
      {
        @ArrayCopy =  @{$DSMHash{DSM}->{FID}};
        foreach $ListName (@ArrayCopy)
          {
            # evaluate the size of the array
            $IndexBuffer  = scalar  @{$DSMHash{DSM}->{DSM_FID}};
            foreach  $KeyName (keys %{$ListName})
              {
                $KeyBuffer = $KeyName ;
                # remove whitespace
                $KeyBuffer =~ s/\s//sg;
                # insert DSM_ in front of Keyword if key is in translate list
                if(exists $TranslateKeys{$KeyBuffer})
                  {
                    $KeyBuffer = "DSM_" . $KeyBuffer;
                  }
                $HashBuffer = $ListName->{$KeyName};
                # insert now the renamed element and its sub elements into destination
                $DSMHash{DSM}->{DSM_FID}->[$IndexBuffer]->{$KeyBuffer}=  $HashBuffer;
              }
          }
        $DSMHash{DSM}->{FID} = ();
      }

    # process all DFP (old tagname changed to new tag name)
    if(exists  $DSMHash{DSM}->{DFP})
      {
        @ArrayCopy =  @{$DSMHash{DSM}->{DFP}};
        foreach $ListName (@ArrayCopy)
          {
            # evaluate the size of the array
            $IndexBuffer  = scalar  @{$DSMHash{DSM}->{DSM_DFP}};
            foreach  $KeyName (keys %{$ListName})
              {
                $KeyBuffer = $KeyName ;
                # remove whitespace
                $KeyBuffer =~ s/\s//sg;
                # insert DSM_ in front of Keyword if key is in translate list
                if(exists $TranslateKeys{$KeyBuffer})
                  {
                    $KeyBuffer = "DSM_" . $KeyBuffer;
                  }
                $HashBuffer = $ListName->{$KeyName};
                # insert now the renamed element and its sub elements into destination
                $DSMHash{DSM}->{DSM_DFP}->[$IndexBuffer]->{$KeyBuffer}=  $HashBuffer;
              }
          }
        $DSMHash{DSM}->{DFP} = ();
      }


}

# Check the DSM-Hash for unsuported tags.
# These tags will not be processed by DSM-Skript and therefore should not be used.
sub CheckUnsuportedTags
{
    my $data = $_[0];

    if (ref($data) eq 'HASH')
    {
        foreach my $key (keys %$data)
        {
            if (exists $unsupportedTags_h{$key})
            {
                my $file = "";
                my $module = "";
                if (exists $data->{FileRef})
                {
                    $file = $data->{FileRef};
                }
                if (exists $data->{Module})
                {
                    $module = $data->{Module};
                }
                    &processLog("Unsupported Tag \"$key\" found in DSM section."
                                ,$file,$module,$unsupportedTags_h{$key});
            }
            &CheckUnsuportedTags($data->{$key});
        }
    }
    elsif (ref($data) eq 'ARRAY')
    {
        foreach my $elem (@$data)
        {
            &CheckUnsuportedTags($elem);
        }
    }
    else
    {
        # scalar => no XDD-Tag
    }
}

#
# checks for all double entries
#    all double defined elements are found and dump printed in report directory
#    should be called after DTD normalization (DFP -> DSM_DFP tag)
#    $gen_report_target used - must be set (set during Register)
#
sub checkDoubles
{
    #######################################################################################
    #  check double entries (xdd related introduced, but hopefully of general interest )
    #######################################################################################


    # support to find all double defined elements
    my @DSMElements = ("DSM_DFP", "DSM_DFC", "DSM_DSQ", "DSM_FID", "DSM_DTR", "DSM_DTRG", "DSM_VIRTUALDFC");
    my %AllSym = ();
    my %AllDbl = ();
    my $ElemType;

    my %Frst_done = ();
    my $out_file;
    my $out_file_name;
    my $dbl_list = "";
    my $curPtr;
    my $i;
    my $txt;
    my $dumper;


    # to support integration: check double declaration and report summary of all these errors
    foreach $ElemType (@DSMElements)
    {
        my @DblDef = ();
        my %AllDef = ();                    # mimic anonymous hash reference
        $AllSym{$ElemType} = \%AllDef;
        if (exists $DSMHash{DSM}->{$ElemType})
        {
            #?ß print "     $ElemType werden auf Doppel untersucht \n";         #?ß
            foreach $curPtr (@{$DSMHash{DSM}->{$ElemType}})
            {
                if (exists $$curPtr{ELEMENT_NAME})
                {
                    my $Ptr = $curPtr;
                    $i = uc( &trim($$curPtr{ELEMENT_NAME}->{'content'}));
                    #?ß print " $ElemType: $i\n";                               #?ß
                    if (exists $AllSym{$ElemType}->{$i})
                    {
                        push @DblDef, [$i, $Ptr];
                    }
                    else
                    {
                        $AllSym{$ElemType}->{$i} = $Ptr;
                    }
                }
                else
                {
                    #?ß print " illegal - ELEMENT_NAME missing \n";             #?ß
                }
            }
        }
        $AllDbl{$ElemType} = \@DblDef;
    }

    foreach $ElemType (@DSMElements)
    {
        if (scalar @{$AllDbl{$ElemType}})       # if double entry existing
        {
            $dbl_list = $dbl_list . "\n $ElemType: \n";
            $i = 0;
            foreach $curPtr (@{$AllDbl{$ElemType}})
            {
                $i++;                                           # at least 1 during loop!
                $txt = $$curPtr[0];
                $out_file_name = $gen_report_target . $txt . ".dmp";  # unique names !!
                $dumper = Data::Dumper->new([$$curPtr[1]]);
                $dumper->Sortkeys(1);
                $dumper->Indent(3);
                $out_file = $dumper->Dump;

                #?ß print " \n\n File (double): >$out_file_name< \n\n";         #?ß
                conf_process::Log("Generating File $out_file_name - $txt double defined \n");
                conf_process::GenerateFile($out_file_name ,
                                           $out_file );
                #$txt = $$curPtr[1]->{'FileRef'};
                $dbl_list = $dbl_list . "\n    " . $txt . " \t File " . $$curPtr[1]->{'FileRef'} . "\n";

                if( not exists($Frst_done{$txt}))       # even if defined 3 times - rint original only once
                {
                    $Frst_done{$txt} = 1;
                    $out_file_name = $gen_csources_target . $txt . ".dmp";      # unique names !!
                    $dumper = Data::Dumper->new([$AllSym{$ElemType}->{$txt}]);
                    $dumper->Sortkeys(1);
                    $dumper->Indent(3);
                    $out_file = $dumper->Dump;
                    #?ß print " \n\n File(double): >$out_file_name< \n\n";      #?ß

                    conf_process::Log("Generating File $out_file_name - $txt double defined \n");
                    conf_process::GenerateFile($out_file_name ,
                                               $out_file );
                    $dbl_list = $dbl_list . "\n    " . $txt . " \t File " . $AllSym{$ElemType}->{$txt}->{'FileRef'} . "\n";
                }
            }
        }
        else
        {
            #?ß print " $ElemType: keine doppelten Einträge \n";                #?ß
        }
    }

    if ($dbl_list ne "")
    {
        $out_file_name = $gen_report_target .  "All_doubleDefs.txt";

        conf_process::Log("Generating File $out_file_name - summary of all double defined DSM elements \n");
        conf_process::GenerateFile($out_file_name , $dbl_list );
    }
}



#
# returns string without leading or trailing whitespaces (copied from Perl Cookbook)
#
sub trim
{
    my $i = $_[0];

    $i =~ s/^\s+//; # leading whitespaces deleted
    $i =~ s/\s+$//; # trailing whitespaces deleted
    return $i;
}

#
# general warnings and error handler
#
sub processLog
{
    my $log_text = $_[0];
    my $log_fileref = $_[1];
    my $log_moduleref = $_[2];
    my $log_type = $_[3];

    my $warning_s = &dsmbas_xdi_ulf_process::Log('WARN', $log_type, $log_text,
                                                 &WhoAmI(), $log_fileref, $log_moduleref);

    if(!(exists $DSMHash{Out}->{Warnings}->{$log_type}))
    {
      $DSMHash{Out}->{Warnings}->{$log_type} = [];
    }

    push  @{$DSMHash{Out}->{Warnings}->{$log_type}}, $warning_s;
}

#
# optional abort depending on warning classes
#
sub handleAbortConditions
{
    my $abort = 0;
    my $msg = "";

    foreach my $Parm (keys %AbortConditions)
    {
        if ($DSMHash{Out}->{AbortConditions}->{$Parm} == 1)
        {
            foreach my $logType_s (@{$AbortConditions{$Parm}->{LOG_TYPE}})
            {
                if (exists $DSMHash{Out}->{Warnings}->{$logType_s})
                {
                    $abort = 1;
                    foreach my $warning_s (@{$DSMHash{Out}->{Warnings}->{$logType_s}})
                    {
                        $msg .= $warning_s . "\n";
                    }
                }
                if (exists $DSMHash{Out}->{Infos}->{$logType_s})
                {
                    $abort = 1;
                    foreach my $info_s (@{$DSMHash{Out}->{Infos}->{$logType_s}})
                    {
                        $msg .= $info_s . "\n";
                    }
                }
            }
        }
    }

    if ($abort)
    {
        conf_process::Exit("Exit because of the following warnings and infos:\n\n" . $msg);
    }
}

#
# general info handler
#
sub infoLog
{
    my $log_text = $_[0];
    my $log_fileref = $_[1];
    my $log_moduleref = $_[2];
    my $log_type = $_[3];

    my $info_s = &dsmbas_xdi_ulf_process::Log('INFO', $log_type, $log_text,
                                                 &WhoAmI(), $log_fileref, $log_moduleref);

    if(!(exists $DSMHash{Out}->{Infos}->{$log_type}))
    {
      $DSMHash{Out}->{Infos}->{$log_type} = [];
    }

    push  @{$DSMHash{Out}->{Infos}->{$log_type}}, $info_s;
}

#
# general error handler, SWB will break
#
sub errorLog
{
    my $log_text = $_[0];
    my $log_fileref = $_[1];
    my $log_moduleref = $_[2];
    my $log_type = $_[3];

    my $msg_s = &dsmbas_xdi_ulf_process::Log('FATAL', $log_type, $log_text,
                                             &WhoAmI(), $log_fileref, $log_moduleref);
    &conf_process::Exit($msg_s);
}

#
# general error handler, SWB will not break
#
sub errorLogNoExit
{
    my $log_text = $_[0];
    my $log_fileref = $_[1];
    my $log_moduleref = $_[2];
    my $log_type = $_[3];

    my $msg_s = &dsmbas_xdi_ulf_process::Log('ERROR', $log_type, $log_text,
                                             &WhoAmI(), $log_fileref, $log_moduleref);
}

#
#   internal representation is changed to input representation
#           (mainly used for error messages)
#

sub InhLimPrint
{
    my $buf = $_[0];
    $buf =~ s/::/,/sg; # replace :: with comma for correct processLog
    return $buf;
}


#changes the format of inhibit limits to allow split of the inhibit list
sub prepareInhibitLim
{
    my $buffer =      $_[0];
    my $elementName = $_[1];
    my $fileRef =     $_[2];
    my $module =      $_[3];

    # remove the white spaces within the list
    $buffer =~ s/\s*//sg;
    # replace the commas in the brackets by :: to enable split into list
    $buffer =~ s/(\([^,\)]*),([^\)]*\))/$1::$2/sg;

    # check for more than one "," (i.e. at least one "," still exists) in the inhibit limit
    if ($buffer =~ m/\([^,\)]*,[^\)]*\)/)
    {
        #restore original buffer
        my $printBuffer = &InhLimPrint($buffer);
        processLog("Invalid inhibit limit (more than one \",\") is given\n"
                  ."       in definition of element $elementName:\n"
                  ."       $printBuffer",
                   $fileRef,$module,'DSM_Inh_InvLim');

        #remove the invalid inhibit limit, default inhibit limit will be added later
        $buffer =~ s/\([^,\)]*,[^\)]*\)//sg;
    }
    return $buffer;
}

#removes inhibit limits
#used for local inhibits, there inhibit limits will be ignored
sub RemoveInhibitLim
{
    my $inhibits_s    = $_[0];
    my $elementName_s = $_[1];
    my $fileRef_s     = $_[2];
    my $module_s      = $_[3];

    my $ret_s = "";

    #perpare split
    $inhibits_s = &prepareInhibitLim($inhibits_s,$elementName_s,$fileRef_s,$module_s);

    my @inhibits_a = split /,/, $inhibits_s;

    foreach my $inh_s (@inhibits_a)
    {
        #check for inhibit limits
        my $name_s;
        my $index_s;
        my $limit_s;
        my $category_s;
        splitInhibit($inh_s,\$name_s,\$index_s,\$limit_s,\$category_s);
        if ($limit_s ne '' || $category_s ne '')
        {
            #restore original buffer
            processLog("Local-Inhibit with Inhibit-Limit or Category in definition of $elementName_s.\n"
                      ."Inhibit-Limit and Category will be ignored\n"
                      ."Inhibit-Definition: $inh_s",
                       $fileRef_s,$module_s,'DSM_Gen_InvContent');

            #remove inhibit limit and category
            $ret_s .= ',' . $name_s. $index_s;
        }
        else
        {
            $ret_s .= ',' . $inh_s;
        }
    }

    #remove first ,
    $ret_s =~ s/^,//;

    return $ret_s;
}


#
#   normalizeInhLst changes the input representation for easier processing
#                   default values for empty entries are inserted
#                   -> for error messages the input representation must be reconstructed
#                      &InhLimPrint( $internal_repres)
#

sub normalizeInhLst
{
    my $buffer =      $_[0];
    my $elementName = $_[1];
    my $fileRef =     $_[2];
    my $module =      $_[3];

    $buffer = &prepareInhibitLim($buffer,$elementName,$fileRef,$module);

    # now do the split
    my @ListBuffer = split /,/, $buffer;
    my @TrgtBuffer = ();

    ##############################################################################
    ############# Here the DFC inhibit limit is set to Default value of 8,15 #####
    ############# Here the DSQ inhibit limit is set to Default value of 8    #####
    ##############################################################################

    foreach my $InhSrc (@ListBuffer)
    {
        my $name_s;
        my $index_s;
        my $limit_s;
        my $category_s;
        &splitInhibit($InhSrc,\$name_s,\$index_s,\$limit_s,\$category_s);

        if ($limit_s eq '')
        {
            if (( exists ($DSMHash{Out}->{InhSources}->{$name_s}) ) ||
                ( exists ($DSMHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$name_s}) ) ||
                ( exists  $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$name_s} ) ||
                ( exists ($DSMHash{Out}->{Subs}->{CommonDFC}->{$name_s})) )
            {
                if (($DSMHash{Out}->{InhSources}->{$name_s}->{DSM_TYP} eq "DFC") ||
                    ( exists ($DSMHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$name_s} )) ||
                    ( exists  $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$name_s} ) ||
                    ( exists ($DSMHash{Out}->{Subs}->{CommonDFC}->{$name_s} )))
                {
                    # add default limit for DFCs
                    $limit_s = "($DefInhVal{DFC_InhDefLim}::$DefInhVal{DFC_InhDebLim})";
                }
                elsif ($DSMHash{Out}->{InhSources}->{$name_s}->{DSM_TYP} eq "DSQ")
                {
                    # add default limit for DSQs
                    $limit_s = "($DefInhVal{DSQ_InhLim})";
                }
            }
        }
        #default for category: ENFORCED, only if inhibit source exist
        if ($category_s eq '')
        {
            if ((exists ($DSMHash{Out}->{InhSources}->{$name_s})) ||
                ( exists ($DSMHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$name_s} )) ||
                ( exists  $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$name_s} ) ||
                ( exists ($DSMHash{Out}->{Subs}->{CommonDFC}->{$name_s})) )
            {
                $category_s = '{ENFORCED}';
            }
        }

        # add normalized inhibit source to target buffer
        my $inh_s = $name_s . $index_s . $limit_s . $category_s;
        push (@TrgtBuffer,$inh_s);
    }
    return(join (",",@TrgtBuffer));
}

# checks if the element exists, considered elements: DFC, DFP, DSQ
# returns 1 if the element exists, 0 otherwise
# function has two modes:
#   FINAL (default): returns 1 only, if the element is a real existing one
#   SUBS:            returns 1 if it is a existing element, or it can be replaced by an entry in the Subs-Hash
#
sub doesElementExist
{
    my $element_name = $_[0];
    my $mode = $_[1];

    if (exists $DSMHash{Out}->{Elements}->{$element_name})
    {
        return 1;
    }

    if ((defined $mode) && (uc $mode eq 'SUBS'))
    {
        #check if the element could be replaced
        if (exists $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$element_name})
        {
            return 1;
        }
        if (exists $DSMHash{Out}->{Subs}->{CommonDFC}->{$element_name})
        {
            return 1;
        }
        if (exists $DSMHash{Out}->{Subs}->{Arrays}->{$element_name})
        {
            return 1;
        }
#       not necessary, element is also listed in DFPbyDFC
#       if (exists $DSMHash{Out}->{Subs}->{SumFaultPathDFP}->{$element_name})
#       {
#           return 1;
#       }
    }
    return 0;
}

# isolate the element name (DFC, DSQ), the array index, the inhibit limit and the category
#
# Example
#
# Input: DFC_hugo[2](Def50_Deb100){ENFORCED}
#
# Output:
#   name     = DFC_hugo
#   index    = [2]
#   limit    = (Def50_Deb100)
#   category = {ENFORCED}
sub splitInhibit
{
    my $element_s   = $_[0];
    my $name_ps     = $_[1];
    my $index_ps    = $_[2];
    my $limit_ps    = $_[3];
    my $category_ps = $_[4];

    # format: name[index](inhibit_limit){category}
    if ($element_s =~ /^
                       (.+?)      #element name (all characters non greedy)
                       (\[.*\])?  #array index (optional)
                       (\(.*\))?  #inhibit limit (optional)
                       (\{.*\})?  #category (optional)
                      $/x  )
    {
        $$name_ps = $1;
        if (defined $2) {$$index_ps = $2;}    else {$$index_ps = "";}
        if (defined $3) {$$limit_ps = $3;}    else {$$limit_ps = "";}
        if (defined $4) {$$category_ps = $4;} else {$$category_ps = "";}
    }
    else
    {
        #$element_s has wrong format, the original value is returned
        $$name_ps = $element_s;
        $$index_ps = "";         # avoid uninitialized values
        $$limit_ps = "";         # avoid uninitialized values
        $$category_ps = "";      # avoid uninitialized values
    }
}

# translates the inhibit limit from the input format to the internal format for DFCs and DSQs
# the "," inside of the inhibit limits have to be replaced by :: before!
# returns 0 if the limit couldn't be replaced, the returned inhibit limit is set to default
# Example: (8::15) is translated to InhLimit_Def_8_Deb_15
#          (TESTED) is translated to InhibitIfTested
#          (1) is translated to InhLimit_Quality_1
#          also can translate verbal conversions into inhibit limits
# If the inhibit limit are already in the internal format, it will be unaltered
sub translateInhibitLimitToInternal
{
    my $inhibit_s     = $_[0];  #inhibit definition (input),        e.g. DFC_hugo[2](8::15){ENFORCED}
    my $name_ps       = $_[1];  #name of the element (output),      e.g. DFC_hugo
    my $index_ps      = $_[2];  #element number (output),           e.g. 2
    my $limit_ps      = $_[3];  #translated inhibit limit (output), e.g. InhLimit_Def_8_Deb_15
    my $category_ps   = $_[4];  #category,                          e.g. ENFORCED
    #for error messages
    my $elementName_s = $_[5];  #element name for which the inhibit relation with e.g. DFC_hugo is defined
    my $fileRef_s     = $_[6];  #file in which the inhibit relation is defined
    my $module_s      = $_[7];  #module in which the inhibit relation is defined
    my $modifyfidwr_s  = $_[8];  #indication to handle warnings for MODIFY_FID (input)

    my $limit;
    my $limittemp;
    my $limFltVerb;
    my $limDebVerb;


    #remove all whitespaces
    $inhibit_s =~ s/\s*//sg;

    &splitInhibit($inhibit_s,$name_ps,$index_ps,\$limit,$category_ps);

    #remove the brackets for the index
    $$index_ps =~ s/\[|\]//g;
    #remove the brackets for the category
    $$category_ps =~ s/\{|\}//g;
    #remove the brackets for the limits
    $limittemp = $limit;
    $limittemp =~ s/\(|\)//g;

    if ((exists $DSMHash{Out}->{InhSources}->{$$name_ps})||
       (exists $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$$name_ps})||
       (exists $DSMHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$$name_ps})||
       (exists $DSMHash{Out}->{Subs}->{CommonDFC}->{$$name_ps}))
    {

        if (($DSMHash{Out}->{InhSources}->{$$name_ps}->{DSM_TYP} eq "DFC")||
            (exists $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$$name_ps})||
            (exists $DSMHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$$name_ps})||
            (exists $DSMHash{Out}->{Subs}->{CommonDFC}->{$$name_ps}))
        {
            if (exists $InhTranslate{$limittemp})
            {
                #don't do anything since limits are already in the translated form
                $$limit_ps = $limittemp;
            }
            else
            {
                if ($limit =~ m/\((\w.*)::(\w.*)\)/)
                {
                    $limFltVerb = $1;        # copy fault level for verbal conversion
                    $limDebVerb = $2;        # copy debounce level for verbal conversion

                    my $defLim;
                    my $debLim;
                    #extract defect and debounce level
                    if ($limit =~ m/\((\d{1,2})::(\d{1,2})\)/)
                    {
                        $defLim = $1;
                        $debLim = $2;
                    }
                    elsif ((exists($InhConditionDFCFaultVerb{$limFltVerb})) &&
                           (exists($InhConditionDFCDebounceVerb{$limDebVerb})))
                    {
                        $defLim = $InhConditionDFCFaultVerb{$limFltVerb};
                        $debLim = $InhConditionDFCDebounceVerb{$limDebVerb};
                    }
                    else
                    {
                        # wrong format => default values
                        $defLim = $DefInhVal{DFC_InhDefLim};
                        $debLim = $DefInhVal{DFC_InhDebLim};
                        my $inhibitPrint_s = &InhLimPrint($inhibit_s);
                        if($modifyfidwr_s != 1)
                        {
                            &processLog("Definition of: " . $elementName_s
                                    . " is incorrect.\nInvalid inhibit limit in $inhibitPrint_s\n"
                                    . "Default limit ($defLim,$debLim) used",
                                    $fileRef_s, $module_s, 'DSM_Inh_InvLim');
                        }
                        else
                        {
                            &processLog("$elementName_s . in MODIFY_FID definition contains "
                                            . "\nInvalid inhibit limit in $inhibitPrint_s\n"
                                            . "Default limit ($defLim,$debLim) used",
                                            $fileRef_s, $module_s, 'DSM_MODIFY_FID_InvLim');
                        }
                    }
                        #check whether the values are in the allowed range
                    if ($defLim > 15)
                    {
                        $defLim = $DefInhVal{DFC_InhDefLim};
                        my $inhibitPrint_s = &InhLimPrint($inhibit_s);
                        if($modifyfidwr_s != 1)
                        {
                            &processLog("Definition of: " . $elementName_s
                                    . " is incorrect.\nInvalid inhibit limit in $inhibitPrint_s.\n"
                                    . "Defect-Limit greater than 15, default $defLim used instead",
                                    $fileRef_s, $module_s, 'DSM_Inh_InvLim');
                        }
                        else
                        {
                            &processLog(" $elementName_s . in MODIFY_FID definition contains "
                                    . "\nInvalid inhibit limit in $inhibitPrint_s.\n"
                                    . "Defect-Limit greater than 15, default $defLim used instead",
                                    $fileRef_s, $module_s, 'DSM_MODIFY_FID_InvLim');
                        }
                    }
                    if ($debLim > 15)
                    {
                        $debLim = $DefInhVal{DFC_InhDebLim};
                        my $inhibitPrint_s = &InhLimPrint($inhibit_s);
                        if($modifyfidwr_s != 1)
                        {
                            &processLog("Definition of: " . $elementName_s
                                    . " is incorrect.\nInvalid inhibit limit in $inhibitPrint_s.\n"
                                    . "Debounce-Limit greater than 15, default $debLim used instead",
                                    $fileRef_s, $module_s, 'DSM_Inh_InvLim');
                        }
                        else
                        {
                            &processLog("$elementName_s . in MODIFY_FID definition contains "
                                    . "\nInvalid inhibit limit in $inhibitPrint_s.\n"
                                    . "Debounce-Limit greater than 15, default $debLim used instead",
                                    $fileRef_s, $module_s, 'DSM_MODIFY_FID_InvLim');
                        }

                    }
                    #do quantization if value is not 15 (map to nearest feasible value)
                    if ($defLim !=15)
                    {
                        if (($defLim % 4) != 0)
                        {
                            my $orgLim = $defLim;
                            $defLim = (int($defLim / 4)) * 4;
                            my $inhibitPrint_s = &InhLimPrint($inhibit_s);
                            if($modifyfidwr_s != 1)
                            {
                                &processLog("Definition of: " . $elementName_s . "\n"
                                            . "In inhibit $inhibitPrint_s"
                                            . " quantization of defect limit adjusted $orgLim -> $defLim",
                                            $fileRef_s, $module_s, 'DSM_Inh_QntLim');
                            }
                            else
                            {
                                &processLog("$elementName_s . in MODIFY_FID definition " . "\n"
                                            . "In inhibit $inhibitPrint_s"
                                            . " quantization of defect limit adjusted $orgLim -> $defLim",
                                            $fileRef_s, $module_s, 'DSM_MODIFY_FID_QntLim');
                            }
                        }
                    }
                    if ($debLim !=15)
                    {
                        if (($debLim % 4) != 0)
                        {
                            my $orgLim = $debLim;
                            $debLim = (int($debLim / 4)) * 4;
                            my $inhibitPrint_s = &InhLimPrint($inhibit_s);
                                if($modifyfidwr_s != 1)
                                {
                                    &processLog("Definition of: " . $elementName_s . "\n"
                                            . "In inhibit $inhibitPrint_s"
                                            . " quantization of debounce limit adjusted $orgLim -> $debLim",
                                            $fileRef_s, $module_s, 'DSM_Inh_QntLim');
                                }
                                else
                                {
                                    &processLog("$elementName_s . in MODIFY_FID definition " . "\n"
                                                . "In inhibit $inhibitPrint_s"
                                                . " quantization of defect limit adjusted $orgLim -> $defLim",
                                                $fileRef_s, $module_s, 'DSM_MODIFY_FID_QntLim');
                                }
                        }
                    }
                    $limit = "Df" . $defLim . "_Db" . $debLim;
                }

                if (exists $InhUnSupported{$limit})
                {
                    $limit = $InhUnSupported{$limit};
                    my $inhibitPrint_s = &InhLimPrint($inhibit_s);
                    #extract defect and debounce limit
                    $limit =~ m/Df(\d+)_Db(\d+)/;
                        if($modifyfidwr_s != 1)
                        {
                            &processLog("Definition of: " . $elementName_s . "\n"
                                    . "Inhibit limit in $inhibitPrint_s not supported - ($1,$2) used instead",
                                    $fileRef_s, $module_s, 'DSM_Inh_OldLim');
                        }
                        else
                        {
                            &processLog("$elementName_s . in MODIFY_FID definition " . "\n"
                                    . "Inhibit limit in $inhibitPrint_s not supported - ($1,$2) used instead",
                                    $fileRef_s, $module_s, 'DSM_MODIFY_FID_OldLim');
                        }
                }

                if (exists $InhConditionDFC{$limit})
                {
                    $$limit_ps = $InhConditionDFC{$limit};
                }
                else
                {
                    $$limit_ps = $InhConditionDFC{"Df".$DefInhVal{DFC_InhDefLim}."_Db".$DefInhVal{DFC_InhDebLim}};
                    my $inhibitPrint_s = &InhLimPrint($inhibit_s);
                    if($modifyfidwr_s != 1)
                    {
                        &processLog("Definition of: " . $elementName_s
                             . " is incorrect.\nInvalid inhibit limit in $inhibitPrint_s.\n"
                             . "Default limit $$limit_ps is used",
                             $fileRef_s, $module_s, 'DSM_Inh_InvLim');
                    }
                    else
                    {
                        &processLog("$elementName_s . in MODIFY_FID definition "
                        . " is incorrect.\nInvalid inhibit limit in $inhibitPrint_s.\n"
                        . "Default limit $$limit_ps is used",
                             $fileRef_s, $module_s, 'DSM_MODIFY_FID_InvLim');
                    }
                }
            }
            #Abort build when Def25_Deb0 is selected by XDI
            #Done here as SysCo handling is not possible in dsmbas_xdi_process.pm
            if(($DSMHash{Out}->{SYSCONST}->{XDI_SC} == 1) &&($DSMHash{Out}->{SYSCONST}->{DINH_DEF25DEB0DI_SC} == 1))
            {
                if($$limit_ps eq "InhLimit_Def_4_Deb_0")
                {
                    my $msg;  # error message when Def25_Deb0 is disabled
                    my $inhibitPrint_s = &InhLimPrint($inhibit_s);

                    $msg = "Definition of: " . $elementName_s
                         . " is incorrect.\nInvalid inhibit limit $inhibitPrint_s is used.\nFile: $fileRef_s.\nModule: $module_s.\n";

                    conf_process::Exit($msg);
                }
            }
        }
        elsif ($DSMHash{Out}->{InhSources}->{$$name_ps}->{DSM_TYP} eq "DSQ")
        {
            if (exists $InhTranslate{$limittemp})
            {
                #don't do anything since limits are already translated
                $$limit_ps = $limittemp;
            }
            else
            {
                #limit for DSQ
                my $dqLim;
                my $limVerb;
                $limVerb = $limit;                 # copy limit contents. Will be used if numeric conv fails

                if ($limVerb =~ m/\((\w.*)\)/)     # remove only the () but retain the contents
                {
                    $limVerb = $1;
                }

                if ($limit =~ /\((\d{1,2})\)/)
                {
                    $dqLim = $1;
                    #check whether the values are in the allowed range (16 not regarded as valid!)
                        if ($dqLim > 15)
                        {
                            $dqLim = $DefInhVal{DSQ_InhLim};
                            if($modifyfidwr_s != 1)
                            {
                                &processLog("Definition of: " . $elementName_s
                                        . " is incorrect.\nInvalid inhibit limit in $inhibit_s.\n"
                                        . "Limit greater than 15, default $dqLim used instead",
                                        $fileRef_s, $module_s, 'DSM_Inh_InvLim');
                            }
                            else
                            {
                                &processLog("$elementName_s . in MODIFY_FID Definition"
                                        . " is incorrect.\nInvalid inhibit limit in $inhibit_s.\n"
                                        . "Limit greater than 15, default $dqLim used instead",
                                        $fileRef_s, $module_s, 'DSM_MODIFY_FID_InvLim');
                            }
                        }
                }
                elsif (exists ($InhConditionDSQVerb{$limVerb}))   # do verbal conversion here - including "No_Inhibit|NO_INHIBIT"
                {
                    $dqLim = $InhConditionDSQVerb{$limVerb};
                }
                else
                {
                    $dqLim = $DefInhVal{DSQ_InhLim};
                    if($modifyfidwr_s != 1)
                    {
                        &processLog("Definition of: " . $elementName_s
                                . " is incorrect.\nInvalid inhibit limit in $inhibit_s\n"
                                . "Default limit ($dqLim) used",
                                  $fileRef_s, $module_s, 'DSM_Inh_InvLim');
                    }
                    else
                    {
                        &processLog("$elementName_s . in MODIFY_FID Definition "
                                . " is incorrect.\nInvalid inhibit limit in $inhibit_s\n"
                                . "Default limit ($dqLim) used",
                                  $fileRef_s, $module_s, 'DSM_MODIFY_FID_InvLim');
                    }

                }
                my $limitDummy = "DQ" . $dqLim;
                $$limit_ps = $InhConditionDSQ{$limitDummy};
            }
        }
        else
        {
            #Unknown element, will be handled later
            $$limit_ps = "";
        }

        #check category
        if (!exists $inhCategorySupported_h{$$category_ps})
        {
            &errorLog("Definition of: " . $elementName_s . " is incorrect.\n"
                     ."Invalid inhibit category $$category_ps in $inhibit_s",
                      $fileRef_s, $module_s, 'DSM_Inh_InvCat');
        }
    }
}


# expand rescursive data structure (e.g. sum fault pathes, virtual DFCs)
sub expandRecursive
{
    my $elementList_pa = $_[0];
    my $dataBase_ph    = $_[1];

    my @ret;

    my $lastElement = $$elementList_pa[@$elementList_pa - 1];
    if (!exists $$dataBase_ph{$lastElement})
    {
        @ret = ($lastElement);
    }
    else
    {
        foreach my $elem (@{$$dataBase_ph{$lastElement}})
        {
            #check if element is already in the elementList => cyclic relation
            foreach my $elem2 (@$elementList_pa)
            {
                if ($elem eq $elem2)
                {
                    &errorLog("Cyclic relation found for $$elementList_pa[0]\n"
                             ."Recursive data structure cannot be expanded.",
                             '','','DSM_Repl_CyclDef');
                }
            }
            my @newList = (@$elementList_pa, $elem);
            @ret = (@ret, &expandRecursive(\@newList, $dataBase_ph));
        }
    }
    return @ret;
}

# takes a comma separated list of inhibit elements and replaces DFCs
# expects the format name[index](inhibit_limit)
# return: replaced list
sub replaceDFC
{
    my $elements       = $_[0];
    my $dataBase_ph    = $_[1];
    my $errMsg         = $_[2];
    my $file_s         = $_[3];
    my $module_s       = $_[4];

    my $res = "";

    my @ListBuf = split /,/, $elements;

    foreach my $element (@ListBuf)
    {
        my $name;
        my $index;
        my $limit;
        my $category;
        &splitInhibit($element,\$name,\$index,\$limit,\$category);
        if (exists $dataBase_ph->{$name})
        {
            #support checks
            if (exists $InhConditionTested{$limit})
            {
                &errorLog("Inhibit limit Tested, used in $element, cannot be expanded.\n" . $errMsg, $file_s, $module_s,'DSM_Repl_NotSup');
            }
            if ($index ne "")
            {
                &errorLog("$element cannot be replaced, because replacement of array elements is not supported.\n" . $errMsg, $file_s, $module_s,'DSM_Repl_NotSup');
            }
            #replacement
            foreach my $element2 (@{$dataBase_ph->{$name}})
            {
                $res .= "," . $element2 . $limit . $category;
            }
        }
        else
        {
            $res .= ",$element";
        }
    }
    $res =~ s/^,//s; # remove first comma
    return $res;
}

# takes a comma separated list of Elements and replaces fault pathes by the corresponding DFCs
# expects the format name[index](inhibit_limit), e.g. DFC_HUGO[2](TESTED)
# return: replaced list
sub replaceDFP
{
    my $elements = $_[0];

    my $res = "";

    my @ListBuf = split /,/, $elements;

    foreach my $element (@ListBuf)
    {
        my $name;
        my $index;
        my $limit;
        my $category;
        &splitInhibit($element,\$name,\$index,\$limit,\$category);
        if (exists $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$name})
        {
            my @ListBuf2 = split /,/, $DSMHash{Out}->{Subs}->{DFPbyDFC}->{$name};
            foreach my $element2 (@ListBuf2)
            {
                #DFPs cannot have indexes => they are removed
                $res .= "," . $element2 . $limit. $category;
            }
        }
        else
        {
            $res .= ",$element";
        }
    }
    $res =~ s/^,//s; # remove first comma
    return $res;
}

# takes a comma separated list of Elements and replaces DFCs with CommonDFC rules
# inhibit limits and indexes for the replaced elements are removed
# expects the format name[index](inhibit_limit), e.g. DFC_HUGO[2](TESTED)
# return: replaced list
sub replaceCommonDFC
{
    my $elements = $_[0];

    my $res = "";

    my @ListBuf = split /,/, $elements;

    foreach my $element (@ListBuf)
    {
        my $name;
        my $index;
        my $limit;
        my $category;
        &splitInhibit($element,\$name,\$index,\$limit,\$category);
        if (exists $DSMHash{Out}->{Subs}->{CommonDFC}->{$name})
        {
            my @ListBuf2 = split /,/, $DSMHash{Out}->{Subs}->{CommonDFC}->{$name};
            foreach my $element2 (@ListBuf2)
            {
                #original inhibit attributes index and limits will be replaced by
                #new attributs from CommonDFC (if defined)
                $res .= "," . $element2 . '{RECOMMENDED}';
            }
        }
        else
        {
            $res .= ",$element";
        }
    }
    $res =~ s/^,//s; # remove first comma
    return $res;
}

# takes a DFC / DSQ and replaces it by its array elements
# if the DFC / DSQ has only one element, the first element of the array is replaced by the base name
# return: comma separated list of the array elements; the original element, if the element is no array
sub replaceArray
{
    my $element = $_[0];

    my $res;

    if (exists $DSMHash{Out}->{Subs}->{Arrays}->{$element})
    {
        $res = "$DSMHash{Out}->{Subs}->{Arrays}->{$element}";
    }
    else
    {
        $res = $element;
    }
    return $res;
}

##############################################
# create the FId-View for the inhibit matrix
##############################################
sub CreateFIdView
{
    # create empty lists to enable following push operation
    @{$DSMHash{Out}->{InhMatrixFIdView}} =();

    my %shiftFIdView_h = ();   # collects shiftview information

    # calibration access logic must match to classic inhibit matrix
    my $calAccessEnf_s = "READ-WRITE";
    my $calAccessRcm_s = "READ-WRITE";

    if ($DSMHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DINH})
    {
        # set $calAccessEnf_s independed of DSM_CONF_INH_NO_SPLIT to ReadOnly
        # (in case of DSM_CONF_INH_NO_SPLIT = 1, no Enforced Inhibits exist)
        $calAccessEnf_s = "READ-ONLY";
        if ($DSMHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1)
        {
            $calAccessRcm_s = "READ-ONLY";
        }
    }


    # check if no FId with element name FId_Spare is configured
    # (FId_Spare is reserved for Spare elements)
    if(exists $DSMHash{Out}->{FIDS}->{$spareFIdName_s} )
    {
        &errorLog("A FId with element name $spareFIdName_s is configured. This element name is reserved for spare elements and therefore cannot be used.\n",
                  $DSMHash{Out}->{FIDS}->{$spareFIdName_s}->{FileRef},
                  $DSMHash{Out}->{FIDS}->{$spareFIdName_s}->{Module},
                  'DSM_Gen_Name');
    }

    # loop classic inhibit matrix (DFC-View)
    foreach my $src_pa (@{$DSMHash{Out}->{InhMatrix}})
    {
        my $srcName_s          = $src_pa->{Name};
        my $numberOfInhibits_s = @{$src_pa->{Inh}};
        my $spareCount_s       = $DSMHash{Out}->{Spare_Array}->{$srcName_s}->{NumSpare};

        # collection arrays of FId-View labels of inhibit source.
        # Enforced and Recommended inhibits must be collected separately
        my @inhEnf_a = ();
        my @inhRcm_a = ();
        # final array of FId-View of inhibit source. The element order is enforced, recommended, spare.
        my @inh_a = ();

        # select compu method
        my $compuMethod_s = "error";
        if ($src_pa->{SourceTyp} eq "DFC")
        {
            $compuMethod_s = "DINH_LimDFCVerb";
        }
        elsif ($src_pa->{SourceTyp} eq "DSQ")
        {
            $compuMethod_s = "DINH_LimDSQVerb";
        }

        #collect the inhibits for the inhibit source - FId combination
        my @limFIdEnf_a = ();
        my @limFIdRcm_a = ();
        my $nameFIdOld_s = $src_pa->{Inh}->[0];

        # the configured spares are always placed at the end of @{$src_pa->{Inh}} array,
        # there is no need to loop them
        $numberOfInhibits_s -= $spareCount_s;

        for (my $i = 0; $i < $numberOfInhibits_s; $i++)
        {
            # parse each inhibit source - FId combination
            # the Inh array is already sorted by FId names

            my $nameFIdCurr_s = $src_pa->{Inh}->[$i];

            if ($nameFIdCurr_s ne $nameFIdOld_s)
            {
                # create FId-View for $nameFIdOld_s
                # enforced labels are placed before recommended ones later
                if (@limFIdEnf_a > 0)
                {
                    my %inh_h = ();
                    $inh_h{FIdName}           = $nameFIdOld_s;
                    @{$inh_h{InhLimits}}      = @limFIdEnf_a;
                    $inh_h{valueBlockSize}    = @limFIdEnf_a;
                    $inh_h{calAccessLimLabel} = $calAccessEnf_s;
                    $inh_h{calAccessFIdLabel} = "NOT-ACCESSIBLE";
                    push @inhEnf_a, \%inh_h;
                }
                if (@limFIdRcm_a > 0)
                {
                    my %inh_h = ();
                    $inh_h{FIdName}           = $nameFIdOld_s;
                    @{$inh_h{InhLimits}}      = @limFIdRcm_a;
                    $inh_h{valueBlockSize}    = @limFIdRcm_a;
                    $inh_h{calAccessLimLabel} = $calAccessRcm_s;
                    $inh_h{calAccessFIdLabel} = "NOT-ACCESSIBLE";
                    push @inhRcm_a, \%inh_h;
                }

                # goto the next FId
                # reset the buffers for the inhibit source - FId combination
                $nameFIdOld_s = $nameFIdCurr_s;
                @limFIdEnf_a = ();
                @limFIdRcm_a = ()
            }

            # collect the inhibit limits of DFC_A.FId1 / DSQ_A.FId1
            if ($src_pa->{Category}->[$i] eq "ENFORCED")
            {
                push @limFIdEnf_a, $src_pa->{Limit}->[$i];
            }
            else
            {
                push @limFIdRcm_a, $src_pa->{Limit}->[$i];
            }
        }

        # create FId-View labels for last FId and add spare elements
        if (@limFIdEnf_a > 0)
        {
            my %inh_h = ();
            $inh_h{FIdName}           = $nameFIdOld_s;
            @{$inh_h{InhLimits}}      = @limFIdEnf_a;
            $inh_h{valueBlockSize}    = @limFIdEnf_a;
            $inh_h{calAccessLimLabel} = $calAccessEnf_s;
            $inh_h{calAccessFIdLabel} = "NOT-ACCESSIBLE";
            push @inhEnf_a, \%inh_h;
        }

        if (@limFIdRcm_a > 0)
        {
            my %inh_h = ();
            $inh_h{FIdName}           = $nameFIdOld_s;
            @{$inh_h{InhLimits}}      = @limFIdRcm_a;
            $inh_h{valueBlockSize}    = @limFIdRcm_a;
            $inh_h{calAccessLimLabel} = $calAccessRcm_s;
            $inh_h{calAccessFIdLabel} = "NOT-ACCESSIBLE";
            push @inhRcm_a, \%inh_h;
        }

        if ($spareCount_s > 0)
        {
            my $inhLimit_s = "error";
            if ($src_pa->{SourceTyp} eq "DFC")
            {
                $inhLimit_s = $InhConditionDFC{"Df".$DefInhVal{DFC_InhDefLim}."_Db".$DefInhVal{DFC_InhDebLim}};
            }
            elsif ($src_pa->{SourceTyp} eq "DSQ")
            {
                $inhLimit_s = $InhConditionDSQ{"DQ".$DefInhVal{DSQ_InhLim}};
            }
            my @limFIdSpare_a = ();
            for (my $i = 0; $i < $spareCount_s; $i++)
            {
                push @limFIdSpare_a, $inhLimit_s;
            }

            my $calAccess_s = "READ-WRITE";
            if ($DSMHash{Out}->{Spare_Array}->{$srcName_s}->{MinSpare} == 1)
            {
                # do not show the single spare element created only for SW structure
                $calAccess_s = "NOT-ACCESSIBLE";
            }

            my %inh_h = ();
            $inh_h{FIdName}           = $spareFIdName_s;
            @{$inh_h{InhLimits}}      = @limFIdSpare_a;
            $inh_h{valueBlockSize}    = @limFIdSpare_a;
            $inh_h{calAccessLimLabel} = $calAccess_s;
            $inh_h{calAccessFIdLabel} = $calAccess_s;
            push @inhRcm_a, \%inh_h;
        }

        ############################################################
        # loop the FId-View arrays of enf, rcm
        # add calibration suffix, shiftview information and adx data
        #
        # loop the enf
        my $adxInhSrcIndex_s = 0;
        for (my $i = 0; $i < @inhEnf_a; $i++)
        {
            my $inh_ph = $inhEnf_a[$i];

            # calibration suffix
            my $fidName_s = $inh_ph->{FIdName};
            $inh_ph->{labelInh} = $fidName_s ."_Enf_CA";

            # build up shiftview hash
            push @{$ShiftviewConf{DINH_FIdView}->{LIST}->{$fidName_s}},
                            "DINH_FIdView/$srcName_s/$inh_ph->{labelInh}";
            push @{$ShiftviewConf{DINH_FIdView}->{LIST}->{$fidName_s}},
                            "DINH_LimView/$srcName_s/$inh_ph->{labelInh}";

            # calculate element mapping and adxOffset
            $inh_ph->{adxInhSrcIndex} = $adxInhSrcIndex_s;
            $inh_ph->{adxInhSrcLabel} = $srcName_s . "_Enf_CA";

            $adxInhSrcIndex_s += $inh_ph->{valueBlockSize};
        }
        # loop the rcm
        $adxInhSrcIndex_s = 0; # this index is per inhibit source array enf/rcm of classic view
        for (my $i = 0; $i < @inhRcm_a; $i++)
        {
            my $inh_ph = $inhRcm_a[$i];

            # calibration suffix
            my $fidName_s = $inh_ph->{FIdName};
            $inh_ph->{labelInh} = $fidName_s . "_CA";

            # build up shiftview hash
            push @{$ShiftviewConf{DINH_FIdView}->{LIST}->{$fidName_s}},
                            "DINH_FIdView/$srcName_s/$inh_ph->{labelInh}";
            push @{$ShiftviewConf{DINH_FIdView}->{LIST}->{$fidName_s}},
                            "DINH_LimView/$srcName_s/$inh_ph->{labelInh}";

            # calculate element mapping and adxOffset
            $inh_ph->{adxInhSrcIndex} = $adxInhSrcIndex_s;
            $inh_ph->{adxInhSrcLabel} = $srcName_s . "_CA";

            $adxInhSrcIndex_s += $inh_ph->{valueBlockSize};
        }

        # assemble array of FId-View elements, respecting the Enf / Rcm / Spare order
        @inh_a = (@inhEnf_a, @inhRcm_a);

        # push to InhMatrix FId-View
        my %inhSrcClass_h;
        $inhSrcClass_h{inhSrc} = $srcName_s;
        $inhSrcClass_h{limitCompuMeth} = $compuMethod_s;
        $inhSrcClass_h{Inh} = \@inh_a;

        push   @{$DSMHash{Out}->{InhMatrixFIdView}}, \%inhSrcClass_h;
    }

    # add shift view information to Out-Hash to include in the DSM-dump
    $DSMHash{Out}->{ProColFIdView} = $ShiftviewConf{DINH_FIdView}->{LIST};
}


# process the configuration of the DFC classes
# part of the standard configuration
sub ProcessClasses
{
    my $PtHash = $_[0];

    # Standard Configuration
    # check which class set should be used
    my $standardClasses_pa = [];

    if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DFESCLS} eq 'OBDII')
    {
        # standard classes for OBDII will be used
        if (exists $PtHash->{DSM}->{DSM_CLASS_OBDII})
        {
            $standardClasses_pa = $PtHash->{DSM}->{DSM_CLASS_OBDII};
        }
        else
        {
            &errorLog("Standard configuration: Standard classes for $$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DFESCLS} are requested, but classes are not defined.",'','','DSM_Conf_StdClsNotDef');
        }
    }
    elsif ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DFESCLS} eq 'EOBD')
    {
        # standard classes for EOBD will be used
        if (exists $PtHash->{DSM}->{DSM_CLASS_EOBD})
        {
            $standardClasses_pa = $PtHash->{DSM}->{DSM_CLASS_EOBD};
        }
        else
        {
            &errorLog("Standard configuration: Standard classes for $$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DFESCLS} are requested, but classes are not defined.",'','','DSM_Conf_StdClsNotDef');
        }
    }

    # number of classes = max (number of standard classes, number of requested classes)
    # if standard configuration is not activated, standardClasses_pa will be empty
    my $numberStandardClasses = @{$standardClasses_pa};
    if ($$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_CLASSES}->{content} < $numberStandardClasses)
    {
        $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_CLASSES}->{content} = $numberStandardClasses;
        &infoLog("DSM_CONF_NUM_CLASSES too small for standard configuration, changed to $numberStandardClasses"
                 ,'','','DSM_Conf_InconsistAdap');
    }

    # determin the variable limits

    #maximum class number
    $classLimits_h{DSM_CLASS_NUMBER}->{MAX} = $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_CLASSES}->{content} - 1;

    #valid triggers
    my %trigger_h;
    foreach my $trigger_s (keys %{$$PtHash{Out}->{DTRG}})
    {
        $trigger_h{$trigger_s} = $trigger_s;
    }
    # renamed to get rid of warnings ("... masks earlier declaration ...)
    my %dummy_h = %trigger_h;
    $classLimits_h{DSM_CLASS_FAULT_TRG}->{VALUES}     = \%dummy_h;
    my %dummy_h1 = %trigger_h;
    $classLimits_h{DSM_CLASS_HEAL_TRG}->{VALUES}      = \%dummy_h1;
    my %dummy_h2 = %trigger_h;
    $classLimits_h{DSM_CLASS_SVS_FAULT_TRG}->{VALUES} = \%dummy_h2;
    my %dummy_h3 = %trigger_h;
    $classLimits_h{DSM_CLASS_SVS_HEAL_TRG}->{VALUES}  = \%dummy_h3;
    my %dummy_h4 = %trigger_h;
    $classLimits_h{DSM_CLASS_SVC_DLT_TRG}->{VALUES}   = \%dummy_h4;
    my %dummy_h5 = %trigger_h;
    $classLimits_h{DSM_CLASS_PND_DLT_TRG}->{VALUES}   = \%dummy_h5;
    my %dummy_h6 = %trigger_h;
    $classLimits_h{DSM_CLASS_DLT_TRG}->{VALUES}       = \%dummy_h6;

    my %classes_h; #hash for the classes

    #process the selected standard classes
    foreach my $confClass_ph (@{$standardClasses_pa})
    {
        my %class_h;
        my $classNum = "";

        # get the class number for error messages
        if (exists $$confClass_ph{DSM_CLASS_NUMBER} && &trim($$confClass_ph{DSM_CLASS_NUMBER}) ne '')
        {
            $classNum = &trim($$confClass_ph{DSM_CLASS_NUMBER}->{content});
        }

        #check the class parameter
        foreach my $param_s (keys %classLimits_h)
        {
            $class_h{$param_s} = &LimitParameter($param_s, \%classLimits_h, $confClass_ph,
                                  "Standard Class for $$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DFESCLS} $classNum",
                                  $$confClass_ph{FileRef},$$confClass_ph{Module});
        }

        #check for double defined classes
        if (exists $classes_h{$class_h{DSM_CLASS_NUMBER}})
        {
            &errorLog("Class $class_h{DSM_CLASS_NUMBER} is double defined.\n"
                     ."   first definition:  defined in file $classes_h{$class_h{DSM_CLASS_NUMBER}}->{FileRef}\n"
                     ."                      belonging to module $classes_h{$class_h{DSM_CLASS_NUMBER}}->{Module}\n",
                     $class_h{FileRef}, $class_h{Module}, 'DSM_Gen_ElemDouble');
        }

        #store the class
        $classes_h{$class_h{DSM_CLASS_NUMBER}} = \%class_h;
    }

    #process the project specific classes
    if (exists $PtHash->{DSM}->{DSM_CLASS})
    {
        foreach my $confClass_ph (@{$PtHash->{DSM}->{DSM_CLASS}})
        {
            my %class_h;
            my $classNum = "";

            # get the class number for error messages
            if (exists $$confClass_ph{DSM_CLASS_NUMBER} && &trim($$confClass_ph{DSM_CLASS_NUMBER}) ne '')
            {
                $classNum = &trim($$confClass_ph{DSM_CLASS_NUMBER}->{content});
            }

            #check the class parameter
            foreach my $param_s (keys %classLimits_h)
            {
                $class_h{$param_s} = &LimitParameter($param_s, \%classLimits_h, $confClass_ph,
                                      "Class $classNum",$$confClass_ph{FileRef},$$confClass_ph{Module});
            }

            #check for double defined classes
            if (exists $classes_h{$class_h{DSM_CLASS_NUMBER}})
            {
                &errorLog("Error: Class $class_h{DSM_CLASS_NUMBER} is double defined.\n"
                         ."   first definition:  defined in file $classes_h{$class_h{DSM_CLASS_NUMBER}}->{FileRef}\n"
                         ."                      belonging to module $classes_h{$class_h{DSM_CLASS_NUMBER}}->{Module}\n",
                          $class_h{FileRef}, $class_h{Module}, 'DSM_Gen_ElemDouble');
            }

            #store the class
            $classes_h{$class_h{DSM_CLASS_NUMBER}} = \%class_h;
        }
    }

    #create default class
    my %defaultClass_h;
    foreach my $param_s (keys %classLimits_h)
    {
        if ($param_s ne 'FileRef' && $param_s ne 'Module')
        {
            $defaultClass_h{$param_s}->{content} = $classDefaults_h{$param_s}->{DEFAULT};
        }
        else
        {
            # FileRef and Module is stored without {content} in the input format
            $defaultClass_h{$param_s} = $classDefaults_h{$param_s}->{DEFAULT};
        }
    }

    #fill the missing classes with default class
    for (my $i = 0; $i < $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_CLASSES}->{content}; $i++)
    {
        if (!exists $classes_h{$i})
        {
            #adap the class number
            $defaultClass_h{DSM_CLASS_NUMBER}->{content} = $i;

            my %class_h;
            foreach my $param_s (keys %classLimits_h)
            {
                $class_h{$param_s} = &LimitParameter($param_s, \%classLimits_h, \%defaultClass_h, "Default Class",
                                                     $defaultClass_h{FileRef}, $defaultClass_h{Module});
            }
            $classes_h{$class_h{DSM_CLASS_NUMBER}} = \%class_h;
        }
    }

    $PtHash->{Out}->{Classes} = \%classes_h;

    #create the values for the class parameters, which will be written into the pacoin file
    my %classesOut_h;
    foreach my $param_s (keys %classDefaults_h)
    {
        if (exists $classDefaults_h{$param_s}->{PARAMETER})
        {
            my $value = "";
            for (my $classNum = 0; $classNum < $$PtHash{DSM}->{DSM_CONF}->{DSM_CONF_NUM_CLASSES}->{content}; $classNum++)
            {
                if ($classes_h{$classNum}->{$param_s} =~ m/[^0-9.]/)
                {
                    $value .= "\n                                  " . $classDefaults_h{$param_s}->{PRE_TEXT} . $classes_h{$classNum}->{$param_s} . $classDefaults_h{$param_s}->{POST_TEXT};
                }
                else
                {
                    $value .= "\n                                  " . $classDefaults_h{$param_s}->{PRE_NUMERIC} . $classes_h{$classNum}->{$param_s} . $classDefaults_h{$param_s}->{POST_NUMERIC};
                }
            }
            $classesOut_h{$classDefaults_h{$param_s}->{PARAMETER}} = $value;
        }
    }

    $PtHash->{Out}->{ClassesInitValues} = \%classesOut_h;
}

sub LimitParameter
{
    my $param_s     = $_[0];
    my $limit_ph    = $_[1];
    my $param_ph    = $_[2];
    my $prefixLog_s = $_[3];
    my $file_s      = $_[4];
    my $module_s    = $_[5];

    if ($param_s eq 'FileRef' || $param_s eq 'Module')
    {
        #no limitation of FileRef and Module and special handling needed,
        #because they have no {content} element
        if (exists $param_ph->{$param_s})
        {
            return &trim($param_ph->{$param_s});
        }
        else
        {
            &processLog("$prefixLog_s:\n$param_s not found.",$file_s,$module_s,'DSM_Conf_NoValue');
        }
    }

    if (!exists $param_ph->{$param_s} || &trim($param_ph->{$param_s}->{content} eq ""))
    {
        if (exists $limit_ph->{$param_s}->{DEFAULT})
        {
            &infoLog("$prefixLog_s:\nParameter $param_s not defined, default $limit_ph->{$param_s}->{DEFAULT} used.",$file_s,$module_s,'DSM_Conf_NoValueDef');
            return $limit_ph->{$param_s}->{DEFAULT};
        }
        else
        {
            &errorLog("$prefixLog_s:\nParameter $param_s not defined and no default exists.", $file_s, $module_s, 'DSM_Conf_NoValue');
        }
    }
    else
    {
        my $value_s = &trim($param_ph->{$param_s}->{content});

        if ((exists $limit_ph->{$param_s}->{MIN}) && ($value_s < $limit_ph->{$param_s}->{MIN}))
        {
            &errorLog("$prefixLog_s:\nValue for Parameter $param_s too small. Min-Value: $limit_ph->{$param_s}->{MIN}", $file_s, $module_s, 'DSM_Gen_InvContent');
        }
        if ((exists $limit_ph->{$param_s}->{MAX}) && ($value_s > $limit_ph->{$param_s}->{MAX}))
        {
            &errorLog("$prefixLog_s:\nValue for Parameter $param_s too high. Max-Value: $limit_ph->{$param_s}->{MAX}", $file_s, $module_s, 'DSM_Gen_InvContent');
        }
        if (exists $limit_ph->{$param_s}->{VALUES})
        {
            if (defined $limit_ph->{$param_s}->{VALUES}->{$value_s})
            {
                return $limit_ph->{$param_s}->{VALUES}->{$value_s};
            }
            if (exists $limit_ph->{$param_s}->{DEFAULT})
            {
                &processLog("$prefixLog_s:\nValue $value_s of parameter $param_s not allowed, default used.",$file_s,$module_s,'DSM_Conf_InvValueDef');
                return $limit_ph->{$param_s}->{DEFAULT};
            }
            else
            {
                &errorLog("$prefixLog_s:\nValue $value_s of parameter $param_s not allowed.", $file_s, $module_s, 'DSM_Gen_InvContent');
            }
        }
        return $value_s;
    }
}


# creates the information to generate the xcs file
# this file provides definitions of calculated signals in INCA
sub GenerateXCSInformation
{
    my $PtHash = $_[0];    #reference to the DSM hash

    # only if XCS-File is requested
    if ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_ADD_FILES}->{INCA_SIGNALS} > 0)
    {
        # Initialize
        @{$$PtHash{Out}->{XCS}->{BOOL_SIGNALS}} = ();

        #INCA-Signals for DFPs
        foreach my $dfp (keys %{$$PtHash{Out}->{Subs}->{DFPbyDFC}})
        {
            #get the DFCs of the DFP
            my @dfc_a = split /,/, $$PtHash{Out}->{Subs}->{DFPbyDFC}->{$dfp};
            #change format of array elements
            for (my $i = 0; $i < @dfc_a; $i++)
            {
                if ($dfc_a[$i] =~ m/(\w*)\[(\w*)\]/)
                {
                    $dfc_a[$i] = "$1_$2";
                }
            }

            if (@dfc_a > 0)
            {
                my $dfp_base = $dfp;
                #remove DFP_
                $dfp_base =~ s/^DFP_//i;

                #E-Flag
                my @e_signals_a;
                my %E_signal = ();
                $E_signal{NAME}    = 'E_' . $dfp_base;
                $E_signal{DESC}    = "E-Flag of $dfp";
                $E_signal{CALC}    = &GetXCSCalcLDF(\@dfc_a, \@e_signals_a);
                $E_signal{SIGNALS} = \@e_signals_a;
                push @{$$PtHash{Out}->{XCS}->{BOOL_SIGNALS}}, \%E_signal;

                #Z-Flag
                my @z_signals_a;
                my %Z_signal = ();
                $Z_signal{NAME}    = 'Z_' . $dfp_base;
                $Z_signal{DESC}    = "Z-Flag of $dfp";
                $Z_signal{CALC}    = &GetXCSCalcTST(\@dfc_a, \@z_signals_a);
                $Z_signal{SIGNALS} = \@z_signals_a;
                push @{$$PtHash{Out}->{XCS}->{BOOL_SIGNALS}}, \%Z_signal;
            }
        }

        #INCA-Signals for VirtualDFCs
        foreach my $vdfc (keys %{$$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}})
        {
            #get the DFCs of the VirtualDFC
            my $dfc_pa = $$PtHash{Out}->{Subs}->{ApprovedVirtualDFC}->{$vdfc};
            my @singleDFC_a = ();
            #change format of array elements
            for (my $i = 0; $i < @{$dfc_pa}; $i++)
            {
                if ($$dfc_pa[$i] =~ m/(\w*)\[(\w*)\]/)
                {
                    $$dfc_pa[$i] = "$1_$2";
                }
                #replace arrays
                my $dfcs = &replaceArray($$dfc_pa[$i]);
                @singleDFC_a = (@singleDFC_a, split /,/, $dfcs);
            }

            if (@singleDFC_a > 0)
            {
                my $dfc_base = $vdfc;
                #remove DFC_
                $dfc_base =~ s/^DFC_//i;

                #LDF-Flag
                my @ldf_signals_a;
                my %ldf_signal = ();
                $ldf_signal{NAME}    = 'VDFC_b.LDF_' . $dfc_base;
                $ldf_signal{DESC}    = "LDF-Flag of the VirtualDFC $vdfc";
                $ldf_signal{CALC}    = &GetXCSCalcLDF(\@singleDFC_a, \@ldf_signals_a);
                $ldf_signal{SIGNALS} = \@ldf_signals_a;
                push @{$$PtHash{Out}->{XCS}->{BOOL_SIGNALS}}, \%ldf_signal;

                #TST-Flag
                my @tst_signals_a;
                my %tst_signal = ();
                $tst_signal{NAME}    = 'VDFC_b.TST_' . $dfc_base;
                $tst_signal{DESC}    = "TST-Flag of the VirtualDFC $vdfc";
                $tst_signal{CALC}    = &GetXCSCalcTST(\@singleDFC_a, \@tst_signals_a);
                $tst_signal{SIGNALS} = \@tst_signals_a;
                push @{$$PtHash{Out}->{XCS}->{BOOL_SIGNALS}}, \%tst_signal;
            }
        }
    }
}

#returns the short name of a DFC
sub GetDFCShort
{
    my $dfc = $_[0];
    foreach my $dfc_ph (@{$DSMHash{Out}->{DFC_FULL_LIST}})
    {
        if ($dfc_ph->{name} eq $dfc)
        {
            return $dfc_ph->{name_short};
        }
    }
    #DFC not found
    conf_process::Exit("Error: DFC $dfc does not exists.");
}

#returns the raw name of a DFC
sub GetDFCRaw
{
    my $dfc = $_[0];
    foreach my $dfc_ph (@{$DSMHash{Out}->{DFC_FULL_LIST}})
    {
        if ($dfc_ph->{name} eq $dfc)
        {
            return $dfc_ph->{name_raw};
        }
    }
    #DFC not found
    conf_process::Exit("Error: DFC $dfc does not exists.");
}

# generates the calculation rule of the LDF-Flag of several DFCs
sub GetXCSCalcLDF
{
    my $dfc_pa     = $_[0]; #DFC list
    my $signals_pa = $_[1]; #return value: signals list

    @{$signals_pa} = ();

    my $ret = '(';
    foreach my $dfc (@{$dfc_pa})
    {
        my $LDF_Flag = 'DFC_b.LDF_' . &GetDFCShort($dfc) . '\CCP:1';
        push @{$signals_pa}, $LDF_Flag;
        $ret .= '(${\'' . $LDF_Flag . '\'} &gt; 0) + '
    }
    $ret =~ s/ \+ $/ &gt; 0)/;

    return $ret;
}

# generates the calculation rule of the TST-Flag of several DFCs
sub GetXCSCalcTST
{
    my $dfc_pa     = $_[0]; #DFC list
    my $signals_pa = $_[1]; #return value: signals list

    @{$signals_pa} = ();

    my $ret = '(((';

    # TST is set if all single TST are set:
    foreach my $dfc (@{$dfc_pa})
    {
        my $TST_Flag = 'DFC_b.TST_' . &GetDFCShort($dfc) . '\CCP:1';
        #will be done later
        #push @{$signals_pa}, $TST_Flag;
        $ret .= '(${\'' . $TST_Flag . '\'} &gt; 0) * '
    }
    $ret =~ s/ \* $/)/;

    #of if one DFC has LDF and TST set
    foreach my $dfc (@{$dfc_pa})
    {
        my $TST_Flag = 'DFC_b.TST_' . &GetDFCShort($dfc) . '\CCP:1';
        my $LDF_Flag = 'DFC_b.LDF_' . &GetDFCShort($dfc) . '\CCP:1';
        push @{$signals_pa}, $TST_Flag;
        push @{$signals_pa}, $LDF_Flag;
        $ret .= ' + ((${\'' . $TST_Flag . '\'} &gt; 0) * (${\'' . $LDF_Flag . '\'} &gt; 0))'
    }

    $ret .= ') &gt; 0)';

    return $ret;
}

#
# check systematical result of evaluation
# usage:
#       &cor_eval(\$EvRes, $@, " $outfilename ($dump_id) LOOPBODY: $1", \"");
#   parameters
#       1. reference to Result of evaluation
#       2. eval-code-fault code
#       3. additional hint to trace problematic call
#       4. default value (if result \$EvRes undefined)

sub cor_eval{
    my $resultPtr = $_[0];     # reference to result
    my $evalCodeF = $_[1];     # failed eval code
    my $addInfo   = $_[2];     # additional hint
    my $defaultPtr = $_[3];    # reference to default result (if undefined)
    my $err_text;
#
# additional code to find usage of "unitialized value"s / warning by excessive printing
    if ($eval_step_size > 0)
    {
        $eval_done_count++;
        my $i = abs ($eval_done_count - $eval_target_count);
        if (($i < (10 * $eval_step_size)) and (($i % $eval_step_size) == 0))
        {
            print " $eval_done_count:  $addInfo\n";
            print "         $evalCodeF \n";
        }
    }
# end of additional code

    if (ref($defaultPtr) eq "SCALAR")
    {
        if ($evalCodeF)
        {
            my @call_info = caller;
            my $eval_line_nr = $call_info[2]-1; # place call directly under eval()
            $err_text = "Error in eval (line $eval_line_nr): \n$addInfo\n $evalCodeF";
            # for diagnostic/debugging purpose comment Exit ...
            &errorLog($err_text,'','','DSM_Gen_PerlInp');
            #print "\n $err_text";
            #$$resultPtr = $$defaultPtr;
        }
        if (not defined $$resultPtr)
        {
            $$resultPtr = $$defaultPtr;
            # comment following lines unless debugging of script
            #my @call_info = caller;
            #my $eval_line_nr = $call_info[2]-1; # place call directly under eval()
            #$err_text = "\n undefined result in eval (line $eval_line_nr): \n$addInfo\n $evalCodeF \n";
            #print "\n $err_text";
        }
    }
    elsif (ref($defaultPtr) eq "ARRAY")
    {
        if ($evalCodeF)
        {
            my @call_info = caller;
            my $eval_line_nr = $call_info[2]-1; # place call directly under eval()
            $err_text = "Error in eval (line $eval_line_nr): \n$addInfo\n $evalCodeF";
            # for diagnostic/debugging purpose comment Exit ...
            &errorLog($err_text,'','','DSM_Gen_PerlInp');
            #print "\n $err_text";
            #@$resultPtr = @$defaultPtr;
        }
        if (not defined @$resultPtr)
        {
            @$resultPtr = @$defaultPtr;
            # comment following lines unless debugging of script
            #my @call_info = caller;
            #my $eval_line_nr = $call_info[2]-1; # place call directly under eval()
            #$err_text = "\n undefined result in eval (line $eval_line_nr): \n$addInfo\n $evalCodeF \n";
            #print "\n $err_text";
        }
    }
    else
    {
        my @call_info = caller;
        my $eval_line_nr = $call_info[2];
        &errorLog("in perl function cor_eval only SCALAR and ARRAY supported (line $eval_line_nr)",'','','DSM_Gen_PerlInp');
    }
}

sub print_sysconst
{
   my %exp_sys;
   my $it;
   my $txt = "";

   foreach $it (@requiredSyConds_a)
   {
       $exp_sys{$it} = 1;
   }

   $txt .=  "\n entered system constants (* required):\n";
   foreach $it (sort(keys(%{$DSMHash{Out}->{SYSCONST}})))
   {
      if (exists ($exp_sys{$it}))
      {
         $txt .= "     * ";
      }
      else
      {
         $txt .= "       ";
      }
      $txt .=  " $it \t=  $DSMHash{Out}->{SYSCONST}->{$it}\n";
   }
   $txt .=  "\n";
   return $txt;
}

#
# after reading of configuration data  internal data can be generated/derived
#  (called at the end of processDSMDefinitions)
#  must run before collecting configured elements to check available IUMPR groups
#  purpose:
#     generates IUMPR verbal conversion
#     generate number of supported IUMPR groups
#
sub prepare_generate1
{
    my $IUMPR_Grps;         # number of supported IUMPR groups (including "private")
    my @DIUMPR_GroupVerb;   # current verbal conversion for IUMPR groups
    my $i;
    my $j;

    # existence of system constants has been checked already
    # IUMPR-update: select version based on system constants
    $i = $DSMHash{Out}->{SYSCONST}->{"IUMPR_VERS_SY"} + 0;  # as cast to int
    if ($i == 0) # IUMPR 2005
    {
        $j = $DSMHash{Out}->{SYSCONST}->{"CMBTYP_SY"} + 0;
        if ($j == 0) # DS
        {
            # In DS projects this is not a valid DIUMPR configuration. => Error (only if IUMPR is active)
            if (($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) {
                &errorLog(
                    'Invalid IUMPR configuration. CMBTYP_SY == 0 (DS) and IUMPR_VERS_SY == 0 not allowed.',
                    '',
                    'DIUMPR',
                    'DSM_Conf_Inconsist');
            }
        }
        elsif ($j == 1) # GS
        {
            $IUMPR_Sel = "IUMPR05";
        }
        else
        {
            # This value of CMBTYP_SY is not supported by current IUMPR implementation
            # => Error (only if IUMPR is active)
            if (($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) {
                &errorLog(
                    'The value of CMBTYP_SY is not supported by this IUMPR implementation.',
                    '',
                    'DIUMPR',
                    'DSM_Conf_Inconsist');
            }
        }
    }
    elsif ($i == 1) # IUMPR 2007
    {
        $j = $DSMHash{Out}->{SYSCONST}->{"CMBTYP_SY"} + 0;  # as cast to int
        if ($j == 0) # DS
        {
            $IUMPR_Sel = "IUMPR07_DS";
        }
        elsif ($j == 1) # GS
        {
            $IUMPR_Sel = "IUMPR07_GS";
        }
        else
        {
            # This value of CMBTYP_SY is not supported by current IUMPR implementation
            # => Error (only if IUMPR is active)
            if (($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) {
                &errorLog(
                    'The value of CMBTYP_SY is not supported by this IUMPR implementation.',
                    '',
                    'DIUMPR',
                    'DSM_Conf_Inconsist');
            }
        }
    }
    elsif ($i == 2) # IUMPR 2009
    {
        $j = $DSMHash{Out}->{SYSCONST}->{"CMBTYP_SY"} + 0;  # as cast to int
        if ($j == 0) # DS
        {
            $IUMPR_Sel = "IUMPR09_DS";
        }
        elsif ($j == 1) # GS
        {
            # In GS projects this is not a valid DIUMPR configuration. => Error (only if IUMPR is active)
            if (($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) {
                &errorLog(
                    'Invalid IUMPR configuration. CMBTYP_SY == 1 (GS) and IUMPR_VERS_SY == 2 not allowed.',
                    '',
                    'DIUMPR',
                    'DSM_Conf_Inconsist');
            }
        }
        else
        {
            # This value of CMBTYP_SY is not supported by current IUMPR implementation
            # => Error (only if IUMPR is active)
            if (($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) {
                &errorLog(
                    'The value of CMBTYP_SY is not supported by this IUMPR implementation.',
                    '',
                    'DIUMPR',
                    'DSM_Conf_Inconsist');
            }
        }
    } # currently only three IUMPR version supported
    else {
        # The value of IUMPR_VERS_SY is not supported by current IUMPR implementation
        # => Error (only if IUMPR is active)
        if (($DSMHash{Out}->{SYSCONST}->{"IUMPR_SY"} + 0) > 0) {
            &errorLog(
                'Invalid IUMPR configuration. IUMPR_VERS_SY has a not supported value.',
                '',
                'DIUMPR',
                'DSM_Conf_Inconsist');
        }
    }

    # prepare selected verbal conversion  DIUMPR_GroupVerb
    # and system constant DIUMPR_NUM_GROUPS_SY
    # generate list with tuples (numeric, verbal); compute number of groups
    $IUMPR_Grps = 0;
    foreach $i (sort
                {$IUMPR_VGrp{$IUMPR_Sel}{${a}} <=> $IUMPR_VGrp{$IUMPR_Sel}{${b}}}
                keys(%{$IUMPR_VGrp{$IUMPR_Sel}}))
    {
        push @DIUMPR_GroupVerb, [$IUMPR_VGrp{$IUMPR_Sel}{$i}, $i];
        $IUMPR_Grps++;
    }
    # unused not regarded (private counted for compensation general denominator & ignition cycle counter)
    $IUMPR_Grps--;
    # link data to ensure visibility for *.dump evaluation during generating phase
    $DSMHash{Out}->{TabVerb}->{'DIUMPR_GroupVerb'} = \@DIUMPR_GroupVerb;
    $DSMHash{Out}->{TabVerb}->{'DIUMPR_GroupDefs'} = $IUMPR_Defines;
    $DSMHash{Out}->{GenConst}->{'DIUMPR_NUM_GROUPS_SY'} = $IUMPR_Grps;
}
sub processProCol()
{
    my $label = $_[0];     # Identifier of the label that needs to be shifted, should be a key of %ShiftviewConf
    my $retstr = '';
    my $PtHash = \%DSMHash;

    if(exists $ShiftviewConf{$label})
    {
        my $type   = $ShiftviewConf{$label}{TYPE};

        # only if the shifting of the label is enabled via configuration
        if($$PtHash{Out}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_SHIFTVIEW}->{$ShiftviewConf{$label}->{CONFTAG}} > 0)
        {
            if(exists $$PtHash{Out}->{ProCol}->{$ShiftviewConf{$label}{CATEGORY}})
            {
                my $PtProCol = $$PtHash{Out}->{ProCol}->{$ShiftviewConf{$label}{CATEGORY}};
                foreach my $dest(keys %{$PtProCol})
                {
                    # SW-Feature-Ref is not blank and is sensible
                    if((length($dest) > 0) && ($dest !~ /\W/))
                    {
                        # source and destination function names are not the same
                        if($dest ne $ShiftviewConf{$label}{SRCFUNC})
                        {
                            $retstr .=   "\n          <SW-COLLECTION>"
                                       . "\n            <SHORT-NAME>" . $label . "_" . $dest . "_Shiftview</SHORT-NAME>"
                                       . "\n            <CATEGORY>PROCOL_SHIFTVIEW</CATEGORY>"
                                       . "\n            <SW-COLLECTION-CONT>"
                                       . "\n              <SW-FEATURE-REFS>"
                                       . "\n                <SW-FEATURE-REF>" . $dest . "</SW-FEATURE-REF>"
                                       . "\n              </SW-FEATURE-REFS>"
                                       . "\n              <SW-" . $type . "-REFS>";

                            foreach my $elem(keys %{$PtProCol->{$dest}})
                            {
                                if (!exists $ShiftviewConf{$label}{LIST})
                                {
                                    $retstr.= "\n                <SW-" . $type . "-REF>" . $ShiftviewConf{$label}{PREFIX} . "/" . $elem . $ShiftviewConf{$label}{SUFFIX} . "</SW-" . $type . "-REF>";
                                }
                                else
                                {
                                    foreach my $entry_s (@{$ShiftviewConf{$label}->{LIST}->{$elem}})
                                    {
                                        $retstr.= "\n                <SW-" . $type . "-REF>" . $entry_s . "</SW-" . $type . "-REF>";
                                    }
                                }
                            }

                            $retstr.=    "\n              </SW-" . $type . "-REFS>"
                                       . "\n            </SW-COLLECTION-CONT>"
                                       . "\n          </SW-COLLECTION>";

                        }
                    }
                    else
                    {
                       foreach my $elem(keys %{$PtProCol->{$dest}})
                       {
                            &processLog(  "\nThe module name is either empty or contains illegal characters "
                                       . "in the file $PtProCol->{$dest}->{$elem}. The module name can only contain "
                                       . "alphabets, digits and underscores. Unless the module name is corrected, the "
                                       . "label " . $ShiftviewConf{$label}{PREFIX} . "." . $elem . $ShiftviewConf{$label}{SUFFIX} . " will not be shifted to this module",
                                         $PtProCol->{$dest}->{$elem}, $dest, 'DSM_Gen_ShiftView');
                       }
                    }
                }
            }
        }
    }
    else
    {
        # Trying to shift a label that is not yet supported. An update in %ShiftviewConf is required at the minimum
    }

    return ("$retstr\n");
}



# generates a comma separated list from any array
sub getComSepList
{
    my $array_pa     = $_[0]; # pointer to any array

    my $retVal = "";
    foreach my $element (@{$array_pa})
    {
        $retVal = $retVal.', ' . $element;
    }
    $retVal =~ s/^, //s; # remove first comma

    return $retVal;
}

sub print_instances
{
    my $i;
    my $curPtr;
    my $cur_name;
    my $pathnm;
    my $filenm;
    my $module;
    my $line;
    my $line2;
    my $multipl;
#    my $table = "Type; Name; Path; Filename; Modul; subtype; Attrib1; Attrib2; Attrib3; Attrib4 ";
    #             0     1     2     3         4      5        6        7        8        9
    my $table = "Type;"                                                     # element type
                . "Name; "                                                  # ID, Instance name
                . "Path; "                                                  # path of allocation file
                . "Filename; "                                              # allocation file name
                . "Modul; "                                                 # module name
                . "subtype [DFC:DebMode|FID:SchedMode]; "                   # subtype (if usefull)
                . "Attrib1[DFC:DebParam|DFP:Max|DTR:~DFC|FID:DIUMPR]; "     # attribute
                . "Attrib2[DFP:Min|DTR:Gs-Arr]; "                           # attribute
                . "Attrib3[DFP:Sig]; "                                      # attribute
                . "Attrib4[DFP:Npl]; "                                      # attribute
                . "Description;" ;                                          # description



    # get a new copy of the DSM-Hash, because the local data structure might be changed
    my %DSM_h ;
    $DSM_h{DSM} = &conf_process::Pop("DSM");


    if (exists $DSM_h{DSM}->{DSM_DFP})
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DSM_DFP}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DFP;";
                # DSM/DSM_DFP/ELEMENT_NAME::         << DSM_DFP_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line = $line . "$cur_name; $pathnm; $filenm; $module; - ;";
                    # DSM/DSM_DFP/DSM_MAX                 ::         << DSM_DFP_MAX
                    $i = "";
                    if (exists $$curPtr{DSM_MAX})
                    {
                        $i = &trim($$curPtr{DSM_MAX}->{'content'});
                    }
                    $line = $line . $i . " ;";
                    # DSM/DSM_DFP/DSM_MIN                 ::         << DSM_DFP_MIN
                    $i = "";
                    if (exists $$curPtr{DSM_MIN})
                    {
                        $i = &trim($$curPtr{DSM_MIN}->{'content'});
                    }
                    $line = $line . $i . " ;"; ;
                    # DSM/DSM_DFP/DSM_SIG                 ::         << DSM_DFP_SIG
                    $i = "";
                    if (exists $$curPtr{DSM_SIG})
                    {
                        #ß print "     DSM_DFP_SIG stored \n";
                        $i = &trim($$curPtr{DSM_SIG}->{'content'});
                    }
                    $line = $line . $i . " ;"; ;
                    # DSM/DSM_DFP/DSM_NPL                 ::         << DSM_DFP_NPL
                    $i = "";
                    if (exists $$curPtr{DSM_NPL})
                    {
                        #ß print "     DSM_DFP_NPL stored \n";
                        $i = &trim($$curPtr{DSM_NPL}->{'content'});
                    }
                    $line = $line . $i . " ;"; ;
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line = $line . $i . " ;";
                    $table = $table . "\n" . $line;
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DFP})            # hopefully unnecessary - old syntax/DTD
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DFP}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DFP;";
                # DSM/DSM_DFP/ELEMENT_NAME::         << DSM_DFP_ELEMENT_NAME
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line = $line . "$cur_name; $pathnm; $filenm; $module; - ;";
                    # DSM/DSM_DFP/DSM_MAX                 ::         << DSM_DFP_MAX
                    $i = "";
                    if (exists $$curPtr{MAX})
                    {
                        $i = &trim($$curPtr{MAX}->{'content'});
                    }
                    $line = $line . $i . " ;"; ;
                    # DSM/DSM_DFP/DSM_MIN                 ::         << DSM_DFP_MIN
                    $i = "";
                    if (exists $$curPtr{MIN})
                    {
                        $i = &trim($$curPtr{MIN}->{'content'});
                    }
                    $line = $line . $i . " ;"; ;
                    # DSM/DSM_DFP/DSM_SIG                 ::         << DSM_DFP_SIG
                    $i = "";
                    if (exists $$curPtr{SIG})
                    {
                        #ß print "     DSM_DFP_SIG stored \n";
                        $i = &trim($$curPtr{SIG}->{'content'});
                    }
                    $line = $line . $i . " ;"; ;
                    # DSM/DSM_DFP/DSM_NPL                 ::         << DSM_DFP_NPL
                    $i = "";
                    if (exists $$curPtr{NPL})
                    {
                        #ß print "     DSM_DFP_NPL stored \n";
                        $i = &trim($$curPtr{NPL}->{'content'});
                    }
                    $line = $line . $i . " ;";
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line = $line . $i . " ;";
                    $table = $table . "\n" . $line;
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DFC})            # hopefully unnecessary - old syntax/DTD
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DFC}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DFC;";
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line2 = "; $pathnm; $filenm; $module; ";
                    $i = "";
                    if (exists $$curPtr{'ELEMENT_COUNT'})
                    {
                        $multipl = &trim($$curPtr{'ELEMENT_COUNT'}->{'content'}) + 0; # as cast
                    }
                    else
                    {
                        $multipl = 1;
                    }
                    $i = "";
                    if (exists $$curPtr{'DEB_METHOD'})
                    {
                        $i = &trim($$curPtr{'DEB_METHOD'}->{'content'});
                    }
                    $line2 = $line2 . $i . " ;"; ;
                    $i = "";
                    if (exists $$curPtr{'CAL_PAR'})
                    {
                        $i = &getCalParName($$curPtr{'CAL_PAR'}->{'content'});
                    }
                    $line2 = $line2 . $i . " ;";
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line2 = $line2 . ";;;" . $i . " ;";
                    if ($multipl == 1)
                    {
                        $table = $table . "\n" . $line . " " . $cur_name . $line2;
                    }
                    else
                    {
                        foreach $i (1 .. $multipl)
                        {
                            $table = $table . "\n" . $line . " " . $cur_name . "_" . $i . $line2;
                        }
                    }
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DSM_DFC})
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DSM_DFC}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DFC;";
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line2 = "; $pathnm; $filenm; $module; ";
                    $i = "";
                    if (exists $$curPtr{'ELEMENT_COUNT'})
                    {
                        $multipl = &trim($$curPtr{'ELEMENT_COUNT'}->{'content'}) + 0; # as cast
                    }
                    else
                    {
                        $multipl = 1;
                    }
                    $i = "";
                    if (exists $$curPtr{'DSM_DEB_METHOD'})
                    {
                        $i = &trim($$curPtr{'DSM_DEB_METHOD'}->{'content'});
                    }
                    $line2 = $line2 . $i . " ;"; ;
                    $i = "";
                    if (exists $$curPtr{'DSM_CAL_PAR'})
                    {
                        $i = &getCalParName($$curPtr{'DSM_CAL_PAR'}->{'content'});
                    }
                    $line2 = $line2 . $i . " ;";
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line2 = $line2 . ";;;" . $i . " ;";
                    if ($multipl == 1)
                    {
                        $table = $table . "\n" . $line . " " . $cur_name . $line2;
                    }
                    else
                    {
                        foreach $i (1 .. $multipl)
                        {
                            $table = $table . "\n" . $line . " " . $cur_name . "_" . $i . $line2;
                        }
                    }
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DSQ})            # hopefully unnecessary - old syntax/DTD
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DSQ}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DSQ;";
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line2 = "; $pathnm; $filenm; $module; ";
                    $i = "";
                    if (exists $$curPtr{'ELEMENT_COUNT'})
                    {
                        $multipl = &trim($$curPtr{'ELEMENT_COUNT'}->{'content'}) + 0; # as cast
                    }
                    else
                    {
                        $multipl = 1;
                    }
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line2 = $line2 . ";;;;;" . $i . " ;";
                    if ($multipl == 1)
                    {
                        $table = $table . "\n" . $line . " " . $cur_name . $line2;
                    }
                    else
                    {
                        foreach $i (1 .. $multipl)
                        {
                            $table = $table . "\n" . $line . " " . $cur_name . "_" . $i . $line2;
                        }
                    }
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DSM_DSQ})
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DSM_DSQ}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DSQ;";
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line2 = "; $pathnm; $filenm; $module; ";
                    $i = "";
                    if (exists $$curPtr{'ELEMENT_COUNT'})
                    {
                        $multipl = &trim($$curPtr{'ELEMENT_COUNT'}->{'content'}) + 0; # as cast
                    }
                    else
                    {
                        $multipl = 1;
                    }
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line2 = $line2 . ";;;;;" . $i . " ;";
                    if ($multipl == 1)
                    {
                        $table = $table . "\n" . $line . " " . $cur_name . $line2;
                    }
                    else
                    {
                        foreach $i (1 .. $multipl)
                        {
                            $table = $table . "\n" . $line . " " . $cur_name . "_" . $i . $line2;
                        }
                    }
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DSM_DTR})                    # no old syntax!
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DSM_DTR}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DTR;";
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line2 = "; $pathnm; $filenm; $module; ;";      # empty subtype
                    $i = "";
                    if (exists $$curPtr{'ELEMENT_COUNT'})
                    {
                        $multipl = &trim($$curPtr{'ELEMENT_COUNT'}->{'content'}) + 0; # as cast
                    }
                    else
                    {
                        $multipl = 1;
                    }
                    $i = "";
                    if (exists $$curPtr{'DSM_DTR_CHECK'})
                    {
                        $i = &trim($$curPtr{'DSM_DTR_CHECK'}->{'content'});
                    }
                    $line2 = $line2 . $i . " ;"; ;
                    $i = "";
                    if (exists $$curPtr{'DSM_DTRM6GS_ARRAY'})
                    {
                        $i = &trim($$curPtr{'DSM_DTRM6GS_ARRAY'}->{'content'});
                    }
                    $line2 = $line2 . $i . " ;"; ;
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line2 = $line2 . ";;" . $i . " ;";
                    if ($multipl == 1)
                    {
                        $table = $table . "\n" . $line . " " . $cur_name . $line2;
                    }
                    else
                    {
                        foreach $i (1 .. $multipl)
                        {
                            $table = $table . "\n" . $line . " " . $cur_name . "_" . $i . $line2;
                        }
                    }
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{FID})            # hopefully unnecessary - old syntax/DTD
    {
        foreach $curPtr (@{$DSM_h{DSM}->{FID}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " FID;";
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    $filenm = "Not Available";
                    $pathnm = "Not Available";
                    # pushed elements might not provide the FileRef, the File-Function will break the script
                    if (exists $$curPtr{'FileRef'})
                    {
                        ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    }
                    $module = &pack_desc($$curPtr{'Module'});
                    $line = $line . $cur_name . "; $pathnm; $filenm; $module; ";
                    $i = "INHIBIT_ONLY";
                    if (exists $$curPtr{'DSM_FID_SCHEDULING'})
                    {
                        $i = &trim($$curPtr{'DSM_FID_SCHEDULING'}->{'DSM_SCHEDULING_MODE'}->{'content'});
                    }
                    $line = $line . $i . " ;";
                    $i = "";
                    if (exists $$curPtr{'DSM_FID_IUMPR'})
                    {
                        $i = &trim($$curPtr{'DSM_FID_IUMPR'}->{'DSM_NUM_RELEASE'}->{'content'});
                    }
                    $line = $line . $i . " ;";
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line = $line . ";;;" . $i . " ;";
                    $table = $table . "\n". $line;
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DSM_FID})
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DSM_FID}})
        {
            if (exists $$curPtr{'ELEMENT_NAME'})
            {
                $line = " FID;";
                $cur_name = &trim( $$curPtr{'ELEMENT_NAME'}->{'content'} );
                if ($cur_name ne "")
                {
                    ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    $module = &pack_desc($$curPtr{'Module'});
                    $line = $line . $cur_name . "; $pathnm; $filenm; $module; ";
                    $i = "INHIBIT_ONLY";
                    if (exists $$curPtr{'DSM_FID_SCHEDULING'})
                    {
                        $i = &trim($$curPtr{'DSM_FID_SCHEDULING'}->{'DSM_SCHEDULING_MODE'}->{'content'});
                    }
                    $line = $line . $i . " ;";
                    $i = "";
                    if (exists $$curPtr{'DSM_FID_IUMPR'})
                    {
                        $i = &trim($$curPtr{'DSM_FID_IUMPR'}->{'DSM_NUM_RELEASE'}->{'content'});
                    }
                    $line = $line . $i . " ;";
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line = $line . ";;;" . $i . " ;";
                    $table = $table . "\n". $line;
                }
            }
        }
    }
    if (exists $DSM_h{DSM}->{DSM_DTRG})
    {
        foreach $curPtr (@{$DSM_h{DSM}->{DSM_DTRG}})
        {
            if (exists $$curPtr{ELEMENT_NAME})
            {
                $line = " DTRG; ";
                $cur_name = &trim( $$curPtr{ELEMENT_NAME}->{'content'} );
                if ($cur_name ne "")
                {
                    ($filenm ,$pathnm ,$i) = File::Basename::fileparse($$curPtr{'FileRef'},qr{\.xml});
                    $module = &pack_desc($$curPtr{'Module'});
                    $line = $line . $cur_name . "; $pathnm; $filenm; $module; ";
                    $i = "\"\"";
                    if (exists $$curPtr{'DESC'})
                    {
                        $i = "\"" . &pack_desc($$curPtr{'DESC'}->{'content'}) . "\"";
                    }
                    $line = $line . ";;;;;" . $i . " ;";
                    $table = $table . "\n". $line;
                }
            }
        }
    }

    &conf_process::GenerateFile( $gen_dumps_target . "dsm_instances.csv", $table );

}

sub pack_desc
{
    # should delete linefeeds, cr, ..; used for description and modul name!
    my $txt = $_[0];
    $txt = &trim($txt);
    return $txt
}

sub getCalParName
{
    # returns name of debounce calibration - delets initial values
    my $txt = $_[0];
    $txt = &trim($txt);
    if ($txt =~ /(\w*)\(.*/  )
    {
        $txt = $1;
    }
    return $txt
}

#takes a comma separated list and removes empty entries
#returns the new comma separated list
sub RemoveEmptyElements
{
    my $list_s = $_[0];

    my @list_a = split /,/, $list_s;

    my @list2_a = ();
    foreach my $elem_s (@list_a)
    {
        if ($elem_s ne '')
        {
            push @list2_a, $elem_s;
        }
    }
    return join (",",@list2_a)
}

#---------------------------------------------------------------------------------------------------
# Compares two arrays, independend of the sequnece of the elements (string comparison)
#---------------------------------------------------------------------------------------------------
sub ArrayCompare
{
    my $array1_pa = $_[0];
    my $array2_pa = $_[1];

    my @array1_a = sort @$array1_pa;
    my @array2_a = sort @$array2_pa;

    if (@array1_a != @array2_a)
    {
        return 0;
    }

    for (my $i = 0; $i < @array1_a; $i++)
    {
        if ($array1_a[$i] ne $array2_a[$i])
        {
            return 0;
        }
    }

    return 1;
}

####################################################################################################
# plausibility checks
####################################################################################################

#---------------------------------------------------------------------------------------------------
# check for inhibit deadlocks
# example of a deadlock:
# DFC_1 (inhibit) FID_1 (provide) DFC_2 (inhibit) FID_2 (provide) DFC_1
#---------------------------------------------------------------------------------------------------
sub Deadlock
{
    if ($DSMHash{DSM}->{DSM_CONF}->{DSM_PLAUSIBILITY_ACTIVATE_DEADLOCK}->{content} == 0)
    {
        return;
    }

    # data for deadlock search
    my %graph_h;
    my %matrix_h;
    my %deadlocks_h;
    my @nodes_a;
    my %multipleProvidingDFC_h; #contains for every DFC, if it is provided by more than one FID

    &DeadlockCreateGraph(\%graph_h);
    &DeadlockCreateMultipleProvidingDFC(\%multipleProvidingDFC_h);
    &DeadlockCreateFloydMatrix(\%graph_h,\%multipleProvidingDFC_h,\%matrix_h,\@nodes_a,);
    &DeadlockSearchShortestPathes(\%matrix_h,\@nodes_a);
    &DeadlockDetermine(\%graph_h,\%matrix_h,\%deadlocks_h);
    &DeadlockPrint(\%graph_h,\%deadlocks_h);
}

#---------------------------------------------------------------------------------------------------
# compares two inhibit limits
# returns 1 when first limit has a higher priority than the second
# returns 0 otherwise
#
# priority of the Limits: NotTested > Defect > Tested
#---------------------------------------------------------------------------------------------------
sub DeadlockInhLimGreater
{
    my $lim1_s = $_[0];
    my $lim2_s = $_[1];
    if (exists $inhNotTestedInternal{$lim1_s})
    {
        if (exists $inhNotTestedInternal{lim2_s})
        {
            # limits are equal
            return 0;
        }
        else
        {
            # lim1 > lim2
            return 1;
        }
    }
    if (exists $inhTestedInternal{$lim1_s})
    {
        # limits are equal or lim1 < lim2
        return 0;
    }
    # lim1 is defect limit
    if (exists $inhTestedInternal{$lim2_s})
    {
        #lim1 > lim2
        return 1;
    }
    # limits are equal or lim1 < lim2
    return 0;
}

#---------------------------------------------------------------------------------------------------
# create inhibit graph
# every inhibit edge will be entered in the graph
# format: graph{StartNode}{EndNode} = Edge
#---------------------------------------------------------------------------------------------------
sub DeadlockCreateGraph
{
    my $graph_ph = $_[0];
    # with the following algorithm only nodes with edges will be entered in the graph
    # this is sufficient for the deadlock search

    # insert inhibits with FIDs
    foreach my $fid_s (keys %{$DSMHash{Out}->{FIDS}})
    {
        my $fid_ph = $DSMHash{Out}->{FIDS}->{$fid_s};

        foreach my $inhibit_s (@{$fid_ph->{APPROVED_INHIBITED_BY}})
        {
            my $startNode_s;
            my $inhibitLimit_s;
            my $inhibitCategory_s;
            ($startNode_s, $inhibitLimit_s, $inhibitCategory_s) = split(/,/, $inhibit_s);

            #consider only read only inhibits
            if (   $DSMHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DINH}
                && (   ($DSMHash{DSM}->{DSM_CONF}->{DSM_CONF_INH_NO_SPLIT}->{content} == 1)
                    || ($inhibitCategory_s eq 'ENFORCED')))
            {
                #check if $startNode_s is a DFC
                if ($DSMHash{Out}->{Elements}->{$startNode_s}->{DSM_TYP} eq 'DFC')
                {
                    foreach my $endNode_s (@{$fid_ph->{PROV_DSM_OK}})
                    {
                        #check if $endNode_s is a DFC
                        if ($DSMHash{Out}->{Elements}->{$endNode_s}->{DSM_TYP} eq 'DFC')
                        {
                            # insert edge
                            # startNode_s -(inhibitLimit_s)-> fid_s -(providing)-> endNode_s
                            # in graph
                            my %edgeInfo_h;
                            $edgeInfo_h{InhibitLimit} = $inhibitLimit_s;
                            $edgeInfo_h{FID} = $fid_s;

                            # check if already an edge between the 2 nodes exists
                            if (exists $graph_ph->{$startNode_s}->{$endNode_s})
                            {
                                if (&DeadlockInhLimGreater($inhibitLimit_s, $graph_ph->{$startNode_s}->{$endNode_s}->{InhibitLimit}))
                                {
                                    # overwrite, because inhibit limit has a higher priority
                                    $graph_ph->{$startNode_s}->{$endNode_s} = \%edgeInfo_h;
                                }
                            }
                            else
                            {
                                $graph_ph->{$startNode_s}->{$endNode_s} = \%edgeInfo_h;
                            }
                        }
                    }
                }
            }
        }
    }
}

#---------------------------------------------------------------------------------------------------
# creates the multiple providing hash
# stores for every DFC, if it is provided by more than one DFC
#---------------------------------------------------------------------------------------------------
sub DeadlockCreateMultipleProvidingDFC
{
    my $multipleProviding_ph = $_[0];

    # process every DFC
    foreach my $dfc_ph (@{$DSMHash{Out}->{DFC_FULL_LIST}})
    {
        my $multipleProviding_s = 0;
        my $ctProviding_s = 0;

        foreach my $fid_s (@{$DSMHash{Out}->{Elements}->{$dfc_ph->{name}}->{ProvidedBy}})
        {
            #don't consider Reporting-FIDs (decentral validation)
            if ($DSMHash{Out}->{FIDS}->{$fid_s}->{DSM_FID_DECENTRAL_VAL}->{content} == 0)
            {
                # no Reporting FID
                $ctProviding_s++;
            }
        }

        if ($ctProviding_s > 1)
        {
            $multipleProviding_s = 1;
        }

        #insert into hash
        $multipleProviding_ph->{$dfc_ph->{name}} = $multipleProviding_s;
    }
}

#---------------------------------------------------------------------------------------------------
# gets the transition class (NONE | TEMPORARY | POTENTIAL | HARD
# the transition class depends on the start node attributes and the inhibit limit
#---------------------------------------------------------------------------------------------------
sub DeadlockGetTransitionClass
{
    my $startNode_s             = $_[0];
    my $inhibitLimit_s          = $_[1];
    my $multipleProvidingDFC_ph = $_[2];


# TransitionClass | edge + node attributes
# ==============================================
# NONE            | Defect
# ----------------------------------------------
# TEMPORARY       | Tested
#                 | Defect + ResetAtIni
#                 | Defect + ResetAtIni + MultipleProviding
#                 | Tested + MultipleProviding
# ----------------------------------------------
# POTENTIAL       | Defect + MultipleProviding
#                 | NotTested + MultipleProviding
# ----------------------------------------------
# HARD            | NotTested


    # determin the node attributes

    # ResetAtInit: In case of difference between ResetAtInit and ResetAtCanc
    # use the same logic (or-logic of both values) than in dsm-Sript
    my $resetAtIni_s = 0;
    my $startNodeRaw_s = &GetDFCRaw($startNode_s);
    # ResetAtInit not always exists, there check first if exists
    if (   (exists $DSMHash{Out}->{DFCbyName}->{$startNodeRaw_s}->{ElemRef}->{DSM_RESET_AT_INIT})
        && (exists $DSMHash{Out}->{DFCbyName}->{$startNodeRaw_s}->{ElemRef}->{DSM_RESET_AT_INIT}->{content})
        && ($DSMHash{Out}->{DFCbyName}->{$startNodeRaw_s}->{ElemRef}->{DSM_RESET_AT_INIT}->{content} > 0)  )
    {
        $resetAtIni_s = 1;
    }
    if (   (exists $DSMHash{Out}->{DFCbyName}->{$startNodeRaw_s}->{ElemRef}->{DSM_RESET_AT_CANC_AFTERR})
        && (exists $DSMHash{Out}->{DFCbyName}->{$startNodeRaw_s}->{ElemRef}->{DSM_RESET_AT_CANC_AFTERR}->{content})
        && ($DSMHash{Out}->{DFCbyName}->{$startNodeRaw_s}->{ElemRef}->{DSM_RESET_AT_CANC_AFTERR}->{content} > 0)  )
    {
        $resetAtIni_s = 1;
    }

    # multiple providing
    my $multipleProviding_s = 0;
    if ($multipleProvidingDFC_ph->{$startNode_s} == 1)
    {
        # more than 1 FID provides the DFC
        $multipleProviding_s = 1;
    }

    if (exists $inhNotTestedInternal{$inhibitLimit_s})
    {
        if ($multipleProviding_s == 0)
        {
            return "HARD";
        }
        else
        {
            return "POTENTIAL";
        }
    }
    elsif (exists $inhTestedInternal{$inhibitLimit_s})
    {
        return "TEMPORARY";
    }
    else
    {
        # defect edge
        if ($resetAtIni_s == 1)
        {
            return "TEMPORARY";
        }
        elsif ($multipleProviding_s == 1)
        {
            return "POTENTIAL";
        }
        else
        {
            return "NONE";
        }
    }
}

#---------------------------------------------------------------------------------------------------
# creates the matrix for the floyd algorithm
# the edges of the graph will be inserted in the matrix, the tupels for the nodes are created
#---------------------------------------------------------------------------------------------------
sub DeadlockCreateFloydMatrix
{
    my $graph_ph                = $_[0];
    my $multipleProvidingDFC_ph = $_[1];
    my $matrix_ph               = $_[2];
    my $nodes_pa                = $_[3];

    my %nodes_h;

# State machine for the tupel element transitions
# ===============================================
#
#   --------                                    ------
#   |Simple| ----------- Hard ----------------> |Hard|
#   --------                                    ------
#      |   |                                      |  |
#      |   |                                      |  |
#      |   ---------- Temporary ----------------  |  |
#      |                                       |  |  |
#  Potential                                   |  | Temporary
#      |                                       |  |  |
#      | ------------ Potential ----------------- |  |
#      | |                                     |     |
#      | |                                     |     |
#      | |                                     |     |
#      v v                                     v     v
#  -----------                                 -----------------
#  |Potential| --------- Temporary ----------> |SimpleTemporary|
#  -----------                                 -----------------

    foreach my $startNode_s (keys %{$graph_ph})
    {
        foreach my $endNode_s (keys %{$graph_ph->{$startNode_s}})
        {
            # add nodes to nodes hash
            # if the node is already inserted, it will be overwritten (no check of existenz)
            $nodes_h{$startNode_s . "_S"} = "";
            $nodes_h{$startNode_s . "_H"} = "";
            $nodes_h{$startNode_s . "_P"} = "";
            $nodes_h{$startNode_s . "_T"} = "";
            $nodes_h{$endNode_s . "_S"} = "";
            $nodes_h{$endNode_s . "_H"} = "";
            $nodes_h{$endNode_s . "_P"} = "";
            $nodes_h{$endNode_s . "_T"} = "";

            # enter the edge in the matrix
            my $transitionClass_s = &DeadlockGetTransitionClass($startNode_s,
                                         $graph_ph->{$startNode_s}->{$endNode_s}->{InhibitLimit},
                                         $multipleProvidingDFC_ph);

            if ($transitionClass_s eq "HARD")
            {
                $matrix_ph->{$startNode_s . "_S"}->{$endNode_s ."_H"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_H"}->{$endNode_s ."_H"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_P"}->{$endNode_s ."_P"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_T"}->{$endNode_s ."_T"}->{Length} = 1;
            }
            elsif ($transitionClass_s eq "POTENTIAL")
            {
                $matrix_ph->{$startNode_s . "_S"}->{$endNode_s ."_P"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_H"}->{$endNode_s ."_P"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_P"}->{$endNode_s ."_P"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_T"}->{$endNode_s ."_T"}->{Length} = 1;
            }
            elsif ($transitionClass_s eq "TEMPORARY")
            {
                $matrix_ph->{$startNode_s . "_S"}->{$endNode_s ."_T"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_H"}->{$endNode_s ."_T"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_P"}->{$endNode_s ."_T"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_T"}->{$endNode_s ."_T"}->{Length} = 1;
            }
            elsif ($transitionClass_s eq "NONE")
            {
                $matrix_ph->{$startNode_s . "_S"}->{$endNode_s ."_S"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_H"}->{$endNode_s ."_H"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_P"}->{$endNode_s ."_P"}->{Length} = 1;
                $matrix_ph->{$startNode_s . "_T"}->{$endNode_s ."_T"}->{Length} = 1;
            }
        }
    }

    @{$nodes_pa} = sort keys %nodes_h;
}


#---------------------------------------------------------------------------------------------------
# execute the floyd algorithm
#---------------------------------------------------------------------------------------------------
sub DeadlockSearchShortestPathes
{
    my $matrix_ph = $_[0]; # floyd matrix
    my $nodes_pa  = $_[1]; # hash of all nodes


    foreach my $k (@$nodes_pa)
    {
        if (exists $matrix_ph->{$k})
        {
            foreach my $i (@$nodes_pa)
            {
                if ((exists $matrix_ph->{$i}) && (exists $matrix_ph->{$i}->{$k}))
                {
                    foreach my $j (sort keys %{$matrix_ph->{$k}})
                    {
                        # keys %{$matrix_ph->{$k}} is sufficient, because only in this case
                        # a path from $i to $j via $k can exists

                        # $matrix_ph->{$i}->{$k} exists, because of check above
                        # $matrix_ph->{$k}->{$j} exists, because of calculation of $j
                        my $length = $matrix_ph->{$i}->{$k}->{Length} + $matrix_ph->{$k}->{$j}->{Length};
                        if ((!exists $matrix_ph->{$i}->{$j}) || ($matrix_ph->{$i}->{$j}->{Length} > $length))
                        {
                            $matrix_ph->{$i}->{$j}->{Length} = $length;
                            $matrix_ph->{$i}->{$j}->{IntermediateNode} = $k;
                        }
                    }
                }
            }
        }
    }
}


#---------------------------------------------------------------------------------------------------
# creates the path from the start node to the end node
#---------------------------------------------------------------------------------------------------
sub DeadlockCreatePath
{
    my $matrix_ph   = $_[0];
    my $startNode_s = $_[1];
    my $endNode_s   = $_[2];

    if ($matrix_ph->{$startNode_s}->{$endNode_s}->{Length} == 1)
    {
        # remove tupel info
        $startNode_s =~ s/_\w$//;
        return [$startNode_s];
    }
    else
    {
        # search recursive the the path from startNode -> intermediateNode and intermediateNode -> endNode
        my $path1_pa = &DeadlockCreatePath ($matrix_ph, $startNode_s, $matrix_ph->{$startNode_s}->{$endNode_s}->{IntermediateNode});
        my $path2_pa = &DeadlockCreatePath ($matrix_ph, $matrix_ph->{$startNode_s}->{$endNode_s}->{IntermediateNode}, $endNode_s);
        return [@$path1_pa, @$path2_pa];
    }
}


#---------------------------------------------------------------------------------------------------
# compares two normalized deadlocks
#---------------------------------------------------------------------------------------------------
sub DeadlockCompare
{
    my $dead1_pa = $_[0];
    my $dead2_pa = $_[1];

    if (@$dead1_pa != @$dead2_pa)
    {
        # number of elements differ
        return 0;
    }
    else
    {
        for (my $i = 0; $i < @$dead1_pa; $i++)
        {
            if ($$dead1_pa[$i] ne $$dead2_pa[$i])
            {
                # at least one node differs
                return 0;
            }
        }
        # deadlocks are equal
        return 1;
    }
}

#---------------------------------------------------------------------------------------------------
# normalize the deadlock representation and removes multiple found deadlocks
#---------------------------------------------------------------------------------------------------
sub DeadlockInsert
{
    my $deadlocks_ph = $_[0];
    my $deadlock_pa  = $_[1];
    my $class_s      = $_[2];

    # eliminate 8-cycles
    # a cycle is a 8-cycle if the cycle contains one node twice
    my @checkDoubles_a = sort @$deadlock_pa;

    # check for double nodes
    for (my $i = 0; $i < @checkDoubles_a - 1; $i++)
    {
        if ($checkDoubles_a[$i] eq $checkDoubles_a[$i+1])
        {
            # cycle is a 8-cycle => ignore cycle
            return;
        }
    }

    # normalize deadlock representation
    # the first node will be the lexical smallest node

    # find the smallest node and reorganize the array
    my $smallestNode_s = $$deadlock_pa[0];
    my @part1_a = ();
    my @part2_a = ();
    for (my $i = 1; $i < @$deadlock_pa; $i++)
    {
        if ($$deadlock_pa[$i] lt $smallestNode_s)
        {
            push @part1_a, $smallestNode_s;
            $smallestNode_s = $$deadlock_pa[$i];
            @part1_a = (@part1_a, @part2_a);
            @part2_a = ();
        }
        else
        {
            push @part2_a, $$deadlock_pa[$i];
        }
    }
    my @normDeadlock_a = ($smallestNode_s, @part2_a, @part1_a);

    if (!exists $deadlocks_ph->{$normDeadlock_a[0]})
    {
        my %dummy_h;
        $dummy_h{Nodes} = \@normDeadlock_a;
        $dummy_h{DeadlockClass} = $class_s;
        push @{$deadlocks_ph->{$normDeadlock_a[0]}}, \%dummy_h;
    }
    else
    {
        # check if deadlock is already inserted
        foreach my $existingDeadlock_ph (@{$deadlocks_ph->{$normDeadlock_a[0]}})
        {
            my $existingDeadlockNodes_pa = $existingDeadlock_ph->{Nodes};
            # compare the two deadlocks
            if (&DeadlockCompare ($existingDeadlockNodes_pa, \@normDeadlock_a) == 1)
            {
                # deadlock already exists => return
                return;
            }
        }
        # deadlock does not exist until now => insert
        my %dummy_h;
        $dummy_h{Nodes} = \@normDeadlock_a;
        $dummy_h{DeadlockClass} = $class_s;
        push @{$deadlocks_ph->{$normDeadlock_a[0]}}, \%dummy_h;
    }
}

#---------------------------------------------------------------------------------------------------
# determines the deadlocks
# input: result of the floyd algorithm
#---------------------------------------------------------------------------------------------------
sub DeadlockDetermine
{
    my $graph_ph     = $_[0];
    my $matrix_ph    = $_[1];
    my $deadlocks_ph = $_[2];

    # deadlocks can only exists for nodes, which are entered as start node of an edge in the graph
    foreach my $node_s (keys %{$graph_ph})
    {
        my $nodeSimple_s    = $node_s . "_S";
        my $nodeHard_s      = $node_s . "_H";
        my $nodePotential_s = $node_s . "_P";

        if (exists $matrix_ph->{$nodeSimple_s})
        {
            #hard deadlock with length 1
            if (exists $matrix_ph->{$nodeSimple_s}->{$nodeSimple_s})
            {
                if ($matrix_ph->{$nodeSimple_s}->{$nodeSimple_s}->{Length} == 1)
                {
                    my @deadlock_a = ($node_s);
                    &DeadlockInsert ($deadlocks_ph, \@deadlock_a, "Hard");
                }
            }

            #hard deadlock
            if (exists $matrix_ph->{$nodeSimple_s}->{$nodeHard_s})
            {
                my $deadlock_pa = &DeadlockCreatePath($matrix_ph, $nodeSimple_s, $nodeHard_s);
                &DeadlockInsert ($deadlocks_ph, $deadlock_pa, "Hard");
            }

            #potential deadlock
            if (exists $matrix_ph->{$nodeSimple_s}->{$nodePotential_s})
            {
                my $deadlock_pa = &DeadlockCreatePath($matrix_ph, $nodeSimple_s, $nodePotential_s);
                &DeadlockInsert ($deadlocks_ph, $deadlock_pa, "Potential");
            }
        }
    }
}

#---------------------------------------------------------------------------------------------------
# output of the deadlocks to the plausibility result file
#---------------------------------------------------------------------------------------------------
sub DeadlockPrint
{
    my $graph_ph     = $_[0];
    my $deadlocks_ph = $_[1];

    # for each "smallest" node
    foreach my $keys_s (sort keys %$deadlocks_ph)
    {
        # for each deadlock of the "smallest" node
        foreach my $deadlock_ph (@{$deadlocks_ph->{$keys_s}})
        {
            my $outString_s = "$deadlock_ph->{DeadlockClass}-Deadlock found:\n";

            my @externalFIDs = ();
            my $nodes_pa = $deadlock_ph->{Nodes};
            for (my $i = 0; $i < (@$nodes_pa); $i++)
            {
                # to map the last i+1 to 0
                my $j = ($i+1) % @$nodes_pa;

                # determine inhibit limit
                my $inhibitLimit_s = $graph_ph->{$$nodes_pa[$i]}->{$$nodes_pa[$j]}->{InhibitLimit};
                $inhibitLimit_s = $InhTranslate{$inhibitLimit_s};

                $outString_s .= "$$nodes_pa[$i] --($inhibitLimit_s,$graph_ph->{$$nodes_pa[$i]}->{$$nodes_pa[$j]}->{FID})--> ";

                # get external FIDs
                if (@{$DSMHash{Out}->{Elements}->{$$nodes_pa[$j]}->{ProvidedBy}} > 1)
                {
                    # DFC is provided by more than 1 FID => external FIDs exist
                    foreach my $fid_s (@{$DSMHash{Out}->{Elements}->{$$nodes_pa[$j]}->{ProvidedBy}})
                    {
                        if ($fid_s ne $graph_ph->{$$nodes_pa[$i]}->{$$nodes_pa[$j]}->{FID})
                        {
                            # FID is not the predecessor of the DFC
                            push @externalFIDs, $fid_s;
                        }
                    }
                }
            }
            $outString_s .= "$$nodes_pa[0]";

            if ($deadlock_ph->{DeadlockClass} eq "Hard")
            {
                # hard deadlock
                &errorLogNoExit($outString_s,'','','DSM_Inh_DeadlockHard');
            }
            else
            {
                # potential deadlock

                # add external FIDs to the output string
                $outString_s .= "\nThis deadlock might be created / resolved by ";
                foreach my $fid_s (sort @externalFIDs)
                {
                    $outString_s .= "$fid_s, ";
                }
                # remove last ","
                $outString_s =~ s/, $//;
                &processLog($outString_s,'','','DSM_Inh_DeadlockPotential');
            }
        }
    }
}

#---------------------------------------------------------------------------------------------------
# input checks
#---------------------------------------------------------------------------------------------------

# check range (numeric, signed integer)
sub CheckRangeSigned
{
    my $input_s       = $_[0]; # value to check
    my $tag_s         = $_[1]; # tag name
    my $elementName_s = $_[2]; # element name for which the attribute is given
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    &CheckRangeSignedMinMax($input_s,
                      $checkRange_h{$tag_s}->{MIN},
                      $checkRange_h{$tag_s}->{MAX},
                      $tag_s,
                      $elementName_s,
                      $file_s,
                      $module_s);
}

# check range between min and max(numeric, integer)
sub CheckRangeMinMax
{
    my $input_s       = $_[0]; # value to check
    my $min_s         = $_[1];
    my $max_s         = $_[2];
    my $tag_s         = $_[3]; # tag name
    my $elementName_s = $_[4]; # element name for which the attribute is given
    my $file_s        = $_[5];
    my $module_s      = $_[6];

    #check for non-digit characters
    if ($input_s eq '')
    {
        &errorLog("Value for $tag_s in definition of $elementName_s is empty\n"
              ."Only numbers are allowed.",
                $file_s,$module_s,'DSM_Gen_InvContent');
    }
    elsif ($input_s =~ m/\D/)
    {
        &errorLog("Value >$input_s< for $tag_s in definition of $elementName_s contains invalid characters\n"
              ."Only numbers are allowed.",
                $file_s,$module_s,'DSM_Gen_InvContent');
    }
    elsif (   ($input_s > $max_s)
            || ($input_s < $min_s) )
    {
        &errorLog("Value >$input_s< for $tag_s in definition of $elementName_s is out of range.\n"
              ."Only values between $min_s and $max_s are allowed.",
                $file_s,$module_s,'DSM_Gen_InvContent');
    }
    else
    {
        #input OK
    }
}

sub CheckRangeSignedMinMax
{
    my $input_s       = $_[0]; # value to check
    my $min_s         = $_[1];
    my $max_s         = $_[2];
    my $tag_s         = $_[3]; # tag name
    my $elementName_s = $_[4]; # element name for which the attribute is given
    my $file_s        = $_[5];
    my $module_s      = $_[6];

    #check for non-digit characters
    if ($input_s eq '')
    {
        &errorLog("Value for $tag_s in definition of $elementName_s is empty\n"
              ."Only numbers are allowed.",
                $file_s,$module_s,'DSM_Gen_InvContent');
    }
    elsif (!($input_s =~ m/-?\d+/)) # allow signed values
    {
        &errorLog("Value >$input_s< for $tag_s in definition of $elementName_s contains invalid characters\n"
              ."Only numbers are allowed.",
                $file_s,$module_s,'DSM_Gen_InvContent');
    }
    elsif (   ($input_s > $max_s)
            || ($input_s < $min_s) )
    {
        &errorLog("Value >$input_s< for $tag_s in definition of $elementName_s is out of range.\n"
              ."Only values between $min_s and $max_s are allowed.",
                $file_s,$module_s,'DSM_Gen_InvContent');
    }
    else
    {
        #input OK
    }
}

# check selection for valid input
sub CheckSelection
{
    my $input_s       = $_[0]; # value to check
    my $selection_s   = $_[1]; # tag name
    my $elementName_s = $_[2]; # element name for which the attribute is given
    my $file_s        = $_[3];
    my $module_s      = $_[4];

    if (!(exists $checkSelection_h{$selection_s}->{$input_s}))
    {
        #generate the list of supported values:
        my $supValues_s = "";
        foreach my $value_s (sort keys %{$checkSelection_h{$selection_s}})
        {
            $supValues_s .= "\n    $value_s";
        }
        &Error('DSM_Gen_InvContent',
               "Value >$input_s< for $selection_s in definition of $elementName_s is not allowed\n"
              ."Supported values:$supValues_s",
                $file_s,$module_s);
    }
}


# This function takes a comma separated inhibit source list (with inhibit limits and category as optional) as input.
# The output will then contain the list in the same format but with all DFPs replaced by the corresponding DFCs based
# on the inhibit limit specified.
sub TransformInhibitDFP
{
    my $Inh_str        = $_[0];   #inhibit string, comma separated list of multiple inhibit relations
    my $element_s      = $_[1];
    my $file_s         = $_[2];
    my $module_s       = $_[3];
    my $retVal = "";

    # now do the split into individual inhibit relations
    my @ListBuffer = split /,/, $Inh_str;

    foreach my $InhSrc (@ListBuffer)
    {
        my $name_s;
        my $index_s;
        my $inhLimit_s;
        my $inhCat_s;
        &splitInhibit($InhSrc,\$name_s,\$index_s,\$inhLimit_s,\$inhCat_s);

        $inhLimit_s =~ s/\s//sg;  # get rid of white spaces
        $inhLimit_s =~ s/^\((.*)\)$/$1/sg;  # get rid of the surrounding braces

        #check if DFP exists in the program version
        if (exists $DSMHash{Out}->{ALL_DFP}->{$name_s})
        {
            # if XDI/XDD limit
            if(exists $InhLimDFP_XDI_XDD{$inhLimit_s})
            {
                my $inhibitString_s = ""; #return value

                # inhibit with !Z
                if ($inhLimit_s eq '!Z')
                {
                    # !Z will be expanded for all DFCs of the DFP that really exist
                    foreach my $typ_s (keys %LegacyTypesInhLim)
                    {
                        if(exists $DSMHash{Out}->{ALL_DFP}->{$name_s}->{$typ_s})
                        {
                            $inhibitString_s .= ',' . $DSMHash{Out}->{ALL_DFP}->{$name_s}->{$typ_s} . '(NotTested)' . $inhCat_s ;
                        }
                    }
                }
                else
                {
                    foreach my $typ_s (keys %LegacyTypesInhLim)
                    {
                        #check if the type is in the Limit, e.g. Emx
                        if (($inhLimit_s =~ m/$LegacyTypesInhLim{$typ_s}/) || ($inhLimit_s eq 'E_All_Existing_Types'))
                        {
                            #check if the DFC for this type exists, e.g. MAX-DFC
                            if (exists $DSMHash{Out}->{ALL_DFP}->{$name_s}->{$typ_s})
                            {
                                #add the DFC to the inhibit list
                                $inhibitString_s .= ',' . $DSMHash{Out}->{ALL_DFP}->{$name_s}->{$typ_s};
                                #if inhibit with Z, add the Tested-Limit
                                if ($inhLimit_s =~ m/Z&/)
                                {
                                    $inhibitString_s .= '(Def50_Deb100_Tst)';
                                }
                                else
                                {
                                    #default limit will be used
                                    $inhibitString_s .= '(Def50_Deb100)';
                                }
                                #add category
                                $inhibitString_s .= $inhCat_s;
                            }
                            else
                            {
                                # no warning in case of E_All_Existing_Types
                                if ($inhLimit_s ne 'E_All_Existing_Types')
                                {
                                    &processLog("inhibit element " . $typ_s . "-DFC of >" . $name_s . "< does not exist - ignored"
                                           . "\nElement: >" . $element_s . "<", $file_s, $module_s, 'DSM_Inh_Unres');
                                }
                            }
                        }
                    }
                }

                $retVal .= $inhibitString_s;
            }
            else
            {
                # not a valid XDI/XDD inhibit limit, keep the inhibit as it is. Perhaps, a DFC inhibit
                # limit like Def50_Deb100 is used for a DFP in confdata format. This will be processed
                # afterwards. In case of a really invalid inhibit limit also, handling will be done later
                $retVal .= "," . $InhSrc;
            }
        }
        else
        {

            # the inhibit source is either a DFC or DSQ or a non-existing DFP. In any case, it will
            # be handled later, so keep it as it is
            $retVal .= "," . $InhSrc;
        }
    }

    #remove first ','
    $retVal =~ s/^,//;

    return $retVal;
}



#The function ValidateIntIp is used to Validate whether the configured input value
#is a valid integer or not.It also transforms configured inputs such as x.0 to x.
#In case of invalid inputs the build is aborted and suitable error message is displayed.
sub ValidateIntIp
{


    my $Error_text = $_[0];         #Error text to be displayed in case of invalid integer input
    my $PtVal = $_[1];              #Pointer to the Configured input value
    my $File_Ref = $_[2];
    my $Module_ref = $_[3];


    # Validation to detect whether the input is a valid integer
    if(($$PtVal =~ m/^[0-9]+\.?[0]*$/))
    {
        #Transformation of inputs like x.0 to x
        $$PtVal =~ s/\.(.*)//;
    }
    else
    {
        #Generate error in case of invalid integer input
        &errorLog($Error_text,$File_Ref,$Module_ref,'DSM_Gen_InvContent');
    }


}

# Function to read additional PaVaLa entries from the
# tab-separated dsmbas_auto_pavala.rt file.
sub readPaVaLaEntries
{
    my $buffer;
    my @lines;
    my @fieldNames;
    my %result = ();

    {
        {
            # start new lexical block to keep the scope of local $/ minimal
            local $/;

            # Read dsmbas_auto_pavala.rt file.
            open(my $fh, $self_store_dir . 'dsmbas_auto_pavala.rt') or
                return %result;
            $buffer = <$fh>;
            close($fh);
        }

        foreach (split(/\n|\r\n/, $buffer))
        {
            # Skip empty lines and comments starting with #.
            if (!(/^\t*$/ || /^#/))
            {
                push @lines, $_;
            }
        }

        # First line contains the field names.
        @fieldNames = split("\t", $lines[0]);
        shift @fieldNames;
        shift @lines;

        # Iterate over entries.
        foreach my $line (@lines)
        {
            my @values = split("\t", $line);
            my $type = $values[0];
            my %entry = ();

            shift @values;

            for (my $i = 0; $i < scalar(@values); $i++)
            {
                chomp($values[$i]);

                # Remove quotation marks.
                $values[$i] =~ s/^"//;
                $values[$i] =~ s/"$//;
                $values[$i] =~ s/""/"/g;

                if ('' ne $values[$i])
                {
                    $entry{$fieldNames[$i]} = $values[$i];
                }
            }

            push @{$result{$type . 's'}}, \%entry;
        }
    }

    return %result;
}

# Function to convert the xml special characters to the corresponding
# html character codes.
sub encodeXmlSpecialChars {
    my $desc = shift;

    if(defined $desc)
    {
        $desc =~ s/&/&amp\;/gs; # Replace '&' symbol
        $desc =~ s/</&lt\;/gs;  # Replace '<' symbol
        $desc =~ s/>/&gt\;/gs;  # Replace '>' symbol
    }
    else
    {
        $desc = '';
    }

    return $desc;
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
        &errorLog($msg_s, $file_s, $module_s, 'DSM_Gen_ReqTagMis');
        return 0;
    }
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
            $hash_ph->{$key_s} = &trim($hash_ph->{$key_s});
        }
    }
}


# anonymous function
{
  1;
}
