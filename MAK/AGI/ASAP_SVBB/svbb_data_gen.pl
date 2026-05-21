#############################################################################
#
#                      ROBERT BOSCH GMBH
#                          STUTTGART
#
#                     All rights reserved
#
##############################################################################
#
#  Purpose:      generate interface data for ASAP2-file generation derived from
#                CORE-configuration
#
#  History:
#
#  27-04-2009,   DGS-EC/EHS1 Wollny
#                initial version
#
##############################################################################

use strict;
use File::Copy;

# activate if parsing xml files
#
use XML::Simple;
use Data::Dumper;
use Getopt::Long;

############################################################################
#
# Reading arguments
#
############################################################################
my $opt_debug = 0;
#my $opt_debug = 1;
#
# global SWB variables
#
my @swb_argv_callingarguments = @ARGV;

my @swb_all_dcl;
my @swb_all_osp;

my $swb_core_xml_filelist;
my $swb_ecu_type;
my $swb_non_configured_files;
my $swb_adl_file;
my $swb_osp_file;
my $swb_proj_param_file;
my $swb_proj_param_master_file;
my $swb_proj_param_slave_file;
my $swb_addr_map_file;
my $swb_log_file;

my $svbbagi_osp_asapgfm = "";
my $svbbagi_osp_parameter = "";

my %varSVBB;


#
#  handling of options
#
my %options = ('corexml=s'         => \$swb_core_xml_filelist,
               'noncfg=s'          => \$swb_non_configured_files,
               'ecutype=s'         => \$swb_ecu_type,
               'adl=s'             => \$swb_adl_file,
               'osp=s'             => \$swb_osp_file,
               'prjparam=s'        => \$swb_proj_param_file,
               'prjparammaster=s'  => \$swb_proj_param_master_file,
               'prjparamslave=s'   => \$swb_proj_param_slave_file,
               'addrmap=s'         => \$swb_addr_map_file,
               'log=s'             => \$swb_log_file,
               'optionsfile=s'     => \&optionsfile,
               'h!'                => \&help
              );

help()
  unless $ARGV[0];
if (! GetOptions( %options)) {
  die "\n" .
      "*** FAILURE: Error during reading the command options of '$0'\n" .
      "Please use option --h for a description of the options\n" .
      "error status: " . warn();
}

open( LOG_FILE, ">$swb_log_file" ) or mydie( "Can not open: $swb_log_file : $!" );

#
# Save calling arguments in Logfile
#
print LOG_FILE "$0: @swb_argv_callingarguments\n\n";


#
# Retrieve the location path of this running script
#
my $swb_agi_pathname = $0;
$swb_agi_pathname =~ s:/[^/]*$::;


###################################################################################################
########################## Start of AGI part ######################################################
###################################################################################################

#
# Global AGI variables
#


my $SVBB_PROT = "SVBB";
my $EDC17_EPA = "edc17_EpA";


############################################################################
#
#  AGI:  generate or copy svbb_project_param.dcl
#
############################################################################

SWITCH: {
   if( $swb_ecu_type eq "SINGLE" ) {
      write_project_param_file ( $swb_proj_param_file );

      last SWITCH;
   }
   if( $swb_ecu_type eq "MASTER_SLAVE" ) {
      write_project_param_file ( $swb_proj_param_master_file );
      write_project_param_file ( $swb_proj_param_slave_file );

      last SWITCH;
   }
   mydie( "Could not find out ECU type: $swb_ecu_type\n" );
}





############################################################################
#
#  AGI:   read memory layout from Core Config Exporter
#
############################################################################

open(XML_FILELIST, "<$swb_core_xml_filelist" ) || mydie( "Can not open $swb_core_xml_filelist\n");

my $xmlfile;
my @sectionArr;
my $config;
my $found = 0;

while( <XML_FILELIST>) {
    chomp( );
    $xmlfile = $_;
    $config = XMLin( $xmlfile );
    #print Dumper($config);
    if (defined $config->{CFGEXP}->{CFGEXP_SEC}){
        $found = 1;

    }

    if (ref($config->{CFGEXP}->{CFGEXP_INTERFACE}) ne 'ARRAY')
    {
        if (defined $config->{CFGEXP}->{CFGEXP_INTERFACE}->{CFGEXP_RBA_SVBB})
        {
            %varSVBB = %{$config->{CFGEXP}->{CFGEXP_INTERFACE}->{CFGEXP_RBA_SVBB}};
        }
    }
    else
    {
        # access on arry when serveral elements are merged
        foreach my $arrelem (@{$config->{CFGEXP}->{CFGEXP_INTERFACE}})
        {
            if (defined $arrelem->{CFGEXP_RBA_SVBB})
            {
                %varSVBB = %{$arrelem->{CFGEXP_RBA_SVBB}};
            }
        }
    }
}
close(XML_FILELIST);
mydie( "Can not find memory layout description in files of list \"$swb_core_xml_filelist\"\n" ) if( ! $found );

@sectionArr = $config->{CFGEXP}->{CFGEXP_SEC};


############################################################################
#
# AGI:  generate or copy uds_addr_map.dcl
#
############################################################################

open(SVBB_ADDR_MAP, ">$swb_addr_map_file" ) or mydie( "Can not open swb_addr_map_file: $swb_addr_map_file : $!" );

print SVBB_ADDR_MAP << "EOT";
// ----------------------------------------------------------------------------
//
// purpose: definition of SVBB specific address mapping
//
// ----------------------------------------------------------------------------

oeffneEpromAufbau($EDC17_EPA)
kdoOTypCheck(EpA, exit)
EOT

print SVBB_ADDR_MAP << "EOT";
vater()
schliesseEpromAufbau(j)
EOT

close(SVBB_ADDR_MAP);
file_generated( $swb_addr_map_file );

############################################################################
#
#  AGI:  generate or copy svbb.osp
#
############################################################################

write_osp_file( $swb_osp_file );
###################################################################################################
########################## End of AGI part of this script #########################################
###################################################################################################



write_nonconfigured_files( );
close( LOG_FILE );
exit(0);


##################################################################
#
# SWB utilities
#
##################################################################

# ------------------------------------------------------------------------------
# give message to SWB that one or more file's have not been generated but have been copied
# (needed for Code Sharing)
#

#
# write previous collected filelists in perl hash for SWB
#
sub write_nonconfigured_files {
   my $file;
   my $i;
   my $num;

   open( NONCFG_FILE, ">>$swb_non_configured_files" ) or mydie( "Can not open: $swb_non_configured_files : $!" );

   if( @swb_all_osp > 0 || @swb_all_dcl > 0 ) {
      print NONCFG_FILE "\'$0\' =>\n\n\t\{\n";
   }

   if( @swb_all_osp > 0 ) {
      print NONCFG_FILE "\t\'OSP_FILES\' =>\n\t\t\[\n";

      $num = @swb_all_osp;
      $i = 0;
      for $file ( @swb_all_osp ) {
         $i++;
         print NONCFG_FILE "\t\t\'$file\'";
         if( $i < $num) {
            print NONCFG_FILE ",\n";
         }
         else  {
            print NONCFG_FILE "\n\t\t\],\n";
         }
      }
   }
   if( @swb_all_dcl > 0 ) {
      print NONCFG_FILE "\t\'AGI_IMP_DCL_FILES\' =>\n\t\t\[\n";

      $num = @swb_all_dcl;
      $i = 0;
      for $file ( @swb_all_dcl ) {
         $i++;
         print NONCFG_FILE "\t\t\'$file\'";
         if( $i < $num) {
            print NONCFG_FILE ",\n";
         }
         else  {
            print NONCFG_FILE "\n\t\t\],\n";
         }
      }

   }
   if( @swb_all_osp > 0 || @swb_all_dcl > 0 ) {
      print NONCFG_FILE "\t\},\n";
   }
   close( NONCFG_FILE );
}

#
# ------- copy file from CC to SWB tmp if cannot generate it --------
#
sub file_generated {
   my ($tmp_file) = @_;

   print LOG_FILE "generated $tmp_file\n";

}
#
# ------- Write osp file to SWB tmp --------
#

sub write_osp_file
{
    my ($tmp_file) = @_;

    my $osp_infile = '';

    # get the filename
    my @arr = split( "/", $tmp_file );
    my $num = @arr;
    my $filename = $arr[$num-1];

    my $cc_file = $swb_agi_pathname . "/" . $filename;

    my $ctrSrvPt = 0;
    my $ctrTrg = 0;
    my $ctrDaqRange = 0;

    open (OSP_FILE, ">$tmp_file") || mydie( "Can not write $cc_file" );



    # Write head of osp

    print OSP_FILE << "EOT";
:Kommentar
#############################################################################
#
#                      ROBERT BOSCH GMBH
#                          STUTTGART
#
#                     All rights reserved
#
#############################################################################
#
#  Purpose:     ... SVBB ...
#
#  Changings:
#  28.10.2009, DGS-EC/EHS1 Wollny:
#              Initial
#
#############################################################################
#
#  Contents:
#
#   0.          OSp Identification
#
#   1.          AgI objects
#   1.4.        usable with ASAP2 v1.3.1, v1.4    Name=SVBB
#
#############################################################################
;
:Kommentar
#############################################################################
#
#   0.          OSp Identification
#
#############################################################################
;
:OId=0001:Typ=OSp:Name=AgI_SVBB:!:!:!
:OSpId=AGI_SVBB
:Gepackt=0
;
:Kommentar
#############################################################################
#
#   1.          AgI objects
#
#############################################################################
;
:Kommentar
#
#   1.4.        usable with ASAP2 v1.3.1, v1.4
#               matches to AML SBB_2.0.0 (ETAS)
#####################################################################
;
:Kommentar
All of the following parameters may be set at DAMOS++ runtime:
;
:OId=1800:Typ=AgI:Name=SVBB:!:!:!
:Aml="\\
AML is read in at DAMOS++ runtime\\n\\
\\n\\
"
EOT
    #Generate SVBB-entries for A2L file, if svbb is enabled
    if ( $varSVBB{CFGEXP_RBA_SVBB_VERSION} eq 'SBB_V3_1' )
    {
        debug (\%varSVBB,'%varSVBB');
        #####################################
        #### block SERVICES declarations ####
        #####################################
        $svbbagi_osp_parameter .= ":IntPar=(BaseOffsetValue, 	$varSVBB{CFGEXP_RBA_SVBB_BASE_OFFSET_VALUE})\n".
                                  ":IntPar=(NumSrvPts, 			$varSVBB{CFGEXP_RBA_SVBB_NUMBER_OF_SERVICEPOINTS})\n".
                                  ":StrPar=(SrvPtResId,        \"$varSVBB{CFGEXP_RBA_SVBB_SRVPTRESID_NAME}\")\n".
                                  ":StrPar=(SrvPtEnabled,      \"$varSVBB{CFGEXP_RBA_SVBB_SRVPTENABLED_NAME}\")\n".
                                  ":StrPar=(TimeOutPre,        \"$varSVBB{CFGEXP_RBA_SVBB_TIMEOUTPRE_NAME}\")\n".
                                  ":StrPar=(TimeOutPost,       \"$varSVBB{CFGEXP_RBA_SVBB_TIMEOUTPOST_NAME}\")\n".
                                  ":StrPar=(DblBufUsed,        $varSVBB{CFGEXP_RBA_SVBB_BUFFER_METHOD})\n".
                                  ":StrPar=(DisableFctExec,    \"$varSVBB{CFGEXP_RBA_SVBB_DISABLEFCTEXEC_NAME}\")\n".
                                  ":StrPar=(ImplSBBVersion,        $varSVBB{CFGEXP_RBA_SVBB_VERSION})\n";
        if (defined $varSVBB{CFGEXP_RBA_SVBB_RECOURCE_IDS_SERVICE_POINT_NAME})
        {
            $svbbagi_osp_parameter .= ":StrPar=(ResIdSrvPt,        \"$varSVBB{CFGEXP_RBA_SVBB_RECOURCE_IDS_SERVICE_POINT_NAME}\")\n";
        }
         
		##########################################
        #### block SERVICE_POINT declarations ####
        ##########################################
        my @ServicePoints = ();
        if (ref($varSVBB{CFGEXP_RBA_SVBB_SERVICEPOINTS}->{CFGEXP_RBA_SVBB_SERVICEPOINT}) ne 'ARRAY')
        {
            push  @ServicePoints, {CFGEXP_RBA_SVBB_SERVICEPOINT_PRIORITY => $varSVBB{CFGEXP_RBA_SVBB_SERVICEPOINTS}->{CFGEXP_RBA_SVBB_SERVICEPOINT}->{CFGEXP_RBA_SVBB_SERVICEPOINT_PRIORITY}, 
                                CFGEXP_RBA_SVBB_SERVICEPOINT_NUMBER => $varSVBB{CFGEXP_RBA_SVBB_SERVICEPOINTS}->{CFGEXP_RBA_SVBB_SERVICEPOINT}->{CFGEXP_RBA_SVBB_SERVICEPOINT_NUMBER},
                                CFGEXP_RBA_SVBB_SERVICEPOINT_NAME => $varSVBB{CFGEXP_RBA_SVBB_SERVICEPOINTS}->{CFGEXP_RBA_SVBB_SERVICEPOINT}->{CFGEXP_RBA_SVBB_SERVICEPOINT_NAME}
                               };
        }
        else
        {
            @ServicePoints = @{$varSVBB{CFGEXP_RBA_SVBB_SERVICEPOINTS}->{CFGEXP_RBA_SVBB_SERVICEPOINT}};
        }
        debug (\@ServicePoints,'ServicePoints');
        $ctrSrvPt = 0;
        foreach my $servicepoint (@ServicePoints)
        {
            $svbbagi_osp_parameter .= ":IntPar=(".$ctrSrvPt."_SrvPtPrio,    $servicepoint->{CFGEXP_RBA_SVBB_SERVICEPOINT_PRIORITY})\n".
                                      ":IntPar=(".$ctrSrvPt."_SrvPtsNum,    $servicepoint->{CFGEXP_RBA_SVBB_SERVICEPOINT_NUMBER})\n".
                                      ":StrPar=(".$ctrSrvPt."_SrvPtName,    $servicepoint->{CFGEXP_RBA_SVBB_SERVICEPOINT_NAME})\n";									  
            $ctrSrvPt++;
        }

		#########################################################
        #### taggedstruct SBB_DYNAMIC_STRUCTURE declarations ####
        #########################################################
        
        $svbbagi_osp_parameter .=
          ":IntPar=(SBBDynStructVer,           $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}{CFGEXP_RBA_SVBB_DYNSTRUCT_VERSION})\n".
          ":AdrPar=(ResWorkArea,               $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}{CFGEXP_RBA_SVBB_DYNSTRUCT_READ_SYM})\n".
          ":AdrPar=(ResWorkAreaLength,         $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}{CFGEXP_RBA_SVBB_DYNSTRUCT_READ_SIZE})\n".
          ":AdrPar=(EcuWrtblResWorkArea,       $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}{CFGEXP_RBA_SVBB_DYNSTRUCT_WRITE_SYM})\n".
          ":HexPar=(EcuWrtblResWorkAreaLength, $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}{CFGEXP_RBA_SVBB_DYNSTRUCT_WRITE_SIZE})\n";

		###########################################################
        #### block TRIGGER_SEPARATED_FROM_CHANNEL declarations ####
        ###########################################################
        my @Triggers = ();
        if (ref($varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER}) ne 'ARRAY')
        {
            push  @Triggers, {CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERNUMBER => 
                            $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERNUMBER}, 
                           CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERTYPE => 
                            $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERTYPE}                                
                               };
                            
        }
        else
        {
            @Triggers = @{$varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG}->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER}};
        }
        $ctrTrg = 0;
        foreach my $trigger (@Triggers)
        {
            $svbbagi_osp_parameter .= ":IntPar=(".$ctrTrg."_TRG_NBR,    $trigger->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERNUMBER})\n".
                                      ":StrPar=(".$ctrTrg."_TRGTYPE,    $trigger->{CFGEXP_RBA_SVBB_DYNSTRUCT_TRIGGER_CFG_TRIGGER_TRIGGERTYPE})\n";
            $ctrTrg++;
        }

		#############################################
        #### block DATA_ACQUISITION declarations ####
        #############################################
        my @DAQPrioritys = ();
        if (ref($varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE}) ne 'ARRAY')
        {
            push  @DAQPrioritys, {CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MIN => 
                            $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MIN}, 
                           CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MAX => 
                            $varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MAX}                               
                               };
                             
        }
        else
        {
            @DAQPrioritys = @{$varSVBB{CFGEXP_RBA_SVBB_DYNSTRUCT}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION}->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE}};
        }
        debug (\@DAQPrioritys,'DAQPrioritys');
        $ctrDaqRange = 0;
        foreach my $DaqRange (@DAQPrioritys)
        {
            $svbbagi_osp_parameter .= ":IntPar=(".$ctrDaqRange."_DaqRangeMin,    $DaqRange->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MIN})\n".
                                      ":IntPar=(".$ctrDaqRange."_DaqRangeMax,    $DaqRange->{CFGEXP_RBA_SVBB_DYNSTRUCT_DATA_ACQUISITION_RANGE_MAX})\n";
            $ctrDaqRange++;
        }

        ####################################
        #### block SERVICES definitions ####
        ####################################
        $svbbagi_osp_asapgfm .= ":AsapGFm=\"\\\n".
                                "/begin IF_DATA SERVICE_BASED_BYPASS\\n\\\n";
        $svbbagi_osp_asapgfm .= "  /begin SERVICES\\n\\\n";
        $svbbagi_osp_asapgfm .= "     SERVICE_AML_VERSION_3_1_0\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Int(BaseOffsetValue)\\dec> /* BaseOffsetValue */\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Int(NumSrvPts)\\dec> /* NumSrvPts */\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Str(SrvPtResId)\\quote> /* SERVICE_POINTS_RESOURCE_ID */\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Str(SrvPtEnabled)\\quote> /* SrvPtEnabled */\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Str(TimeOutPre)\\quote> /* TimeOutMaxPre*/\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Str(TimeOutPost)\\quote> /* TimeOutMaxPost*/\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Str(DblBufUsed)>\\n\\\n";
        $svbbagi_osp_asapgfm .= "     <Str(DisableFctExec)\\quote> /* DisableFctExec*/\\n\\\n";
        
        $svbbagi_osp_asapgfm .= "     /begin IMPLEMENTED_SBB_VERSIONS\\n\\\n";
        $svbbagi_osp_asapgfm .= "        <Str(ImplSBBVersion)> \\n\\\n";
        $svbbagi_osp_asapgfm .= "     /end IMPLEMENTED_SBB_VERSIONS\\n\\\n";
        
        if (defined $varSVBB{CFGEXP_SVBB_RECOURCE_IDS_SERVICE_POINT_NAME})
        {
            $svbbagi_osp_asapgfm .= "     RESOURCE_IDS_SERVICE_POINT <Str(ResIdSrvPt)\\quote> /* optional ResIdSrvPt */\\n\\\n";
        }
        $svbbagi_osp_asapgfm .= "/* ---------------------------------------- */\\n\\\n";

       	#########################################
        #### block SERVICE_POINT definitions ####
        #########################################
        $ctrSrvPt = 0;
        foreach my $servicepoint (@ServicePoints)
        {
            $svbbagi_osp_asapgfm .= "    /begin SERVICE_POINT\\n\\\n";
            $svbbagi_osp_asapgfm .= "       <Int(".$ctrSrvPt."_SrvPtsNum)\\dec> /* service point number */\\n\\\n";
            $svbbagi_osp_asapgfm .= "       <Str(".$ctrSrvPt."_SrvPtName)\\quote> /* service point name */\\n\\\n";
            $svbbagi_osp_asapgfm .= "       PRIORITY <Int(".$ctrSrvPt."_SrvPtPrio)\\dec> /* service point priority */\\n\\\n";
            if ( $servicepoint->{CFGEXP_RBA_SVBB_SERVICEPOINT_HOOKED} eq 'YES')
            {
            	 $svbbagi_osp_asapgfm .= "       HOOKED\\n\\\n";	
            }
            $svbbagi_osp_asapgfm .= "    /end SERVICE_POINT\\n\\\n";
            $ctrSrvPt++;
        }
		########################################################
        #### taggedstruct SBB_DYNAMIC_STRUCTURE definitions ####
        ########################################################
        $svbbagi_osp_asapgfm .= "     SBB_DYNAMIC_STRUCTURE\\n\\\n";
        $svbbagi_osp_asapgfm .= "       <Int(SBBDynStructVer)\\dec> /* SBBDynStructVer */\\n\\\n";
        $svbbagi_osp_asapgfm .= "       <Adr(ResWorkArea)\\hex\\upp\\\\\\\"0x<>\\\"> /* ResWorkArea: resource working area address,\\n\\\n";
        $svbbagi_osp_asapgfm .= "         where resource blocks and address tables and default value tables are\\n\\\n";
        $svbbagi_osp_asapgfm .= "         allocated. Located e.g. in ETK DATA region for parallel ETK types and ETK\\n\\\n";
        $svbbagi_osp_asapgfm .= "         RAM regions for serial ETK types */\\n\\\n";
        $svbbagi_osp_asapgfm .= "       <Adr(ResWorkAreaLength)\\hex\\upp\\\\\\\"0x<>\\\"> /* ResWorkArea: length of the resource working\\n\\\n";
        $svbbagi_osp_asapgfm .= "         area in bytes */\\n\\\n";
        $svbbagi_osp_asapgfm .= "       <Adr(EcuWrtblResWorkArea)\\hex\\upp\\\\\\\"0x<>\\\"> /* EcuWrtblResWorkArea: where RAM resource blocks\\n\\\n";
        $svbbagi_osp_asapgfm .= "         and data tables are allocated. Located e.g. in ETK RAM for parallel ETKs\\n\\\n";
        $svbbagi_osp_asapgfm .= "         and ECU RAM for serial ETKs */\\n\\\n";
        $svbbagi_osp_asapgfm .= "       <Hex(EcuWrtblResWorkAreaLength)\\hex\\upp\\\\\\\"<>\\\"> /* EcuWrtblResWorkAreaLength: length of the ECU\\n\\\n";
        $svbbagi_osp_asapgfm .= "          writable resource working area in bytes */\\n\\\n";
        $svbbagi_osp_asapgfm .= "               /* ---------------------------------------- */\\n\\\n";

		##########################################################
        #### block TRIGGER_SEPARATED_FROM_CHANNEL definitions ####
        ##########################################################
        $svbbagi_osp_asapgfm .= "    /begin TRIGGER_SEPARATED_FROM_CHANNEL\\n\\\n";
        $svbbagi_osp_asapgfm .= "    	/begin TRIGGER_CFG\\n\\\n";
        $ctrTrg = 0;
        foreach my $trigger (@Triggers)
        {
            $svbbagi_osp_asapgfm .= "          TRIGGER"; 
            $svbbagi_osp_asapgfm .= " <Int(".$ctrTrg."_TRG_NBR)\\dec>";            
            $svbbagi_osp_asapgfm .= " <Str(".$ctrTrg."_TRGTYPE)>\\n\\\n";
            $ctrTrg++;
        }
        $svbbagi_osp_asapgfm .= "          ETK_XETK_REF 1\\n\\\n";
        $svbbagi_osp_asapgfm .= "    	/end TRIGGER_CFG\\n\\\n";
       	#############################################
        #### block DATA_ACQUISITION declarations ####
        #############################################
        $svbbagi_osp_asapgfm .= "    	/begin DATA_ACQUISITION\\n\\\n";
        $ctrDaqRange = 0;
        foreach my $DaqRange (@DAQPrioritys)
        {
            $svbbagi_osp_asapgfm .= "          PRIORITY_RANGE"; 
            $svbbagi_osp_asapgfm .= " <Int(".$ctrDaqRange."_DaqRangeMin)\\dec>";            
            $svbbagi_osp_asapgfm .= " <Int(".$ctrDaqRange."_DaqRangeMax)\\dec>\\n\\\n";
            $ctrTrg++;
        }
        $svbbagi_osp_asapgfm .= "          ETK_XETK_REF 1\\n\\\n";
        $svbbagi_osp_asapgfm .= "    	/end DATA_ACQUISITION\\n\\\n"; 
		$svbbagi_osp_asapgfm .= "    /end TRIGGER_SEPARATED_FROM_CHANNEL\\n\\\n";
        $svbbagi_osp_asapgfm .= "    /* ---------------------------------------- */\\n\\\n";
        $svbbagi_osp_asapgfm .= "  /end SERVICES\\n\\\n";

        $svbbagi_osp_asapgfm .= "/end IF_DATA /*Service_Based_Bypass*/\\n\\\n";
        $svbbagi_osp_asapgfm .= "\"\n";
    }


    #Output to File
    print OSP_FILE $svbbagi_osp_parameter;
    print OSP_FILE $svbbagi_osp_asapgfm;
    print OSP_FILE << "EOT";

:AsapCFm=""
:AsapMFm=""
:AsapMLCFm=""
:AsapMLXFm=""
:AsapMLRFm=""
;
:Kommentar
#############################################################################
#
#   END OF FILE
#
#############################################################################
;
EOT
    close (OSP_FILE);

}

# ------- copy file from AGI environment to SWB tmp if cannot be generated --------
sub copy_file {
   my ($tmp_file) = @_;

   # get the filename
   my @arr = split( "/", $tmp_file );
   my $num = @arr;
   my $filename = $arr[$num-1];

   my $cc_file = $swb_agi_pathname . "/" . $filename;

   #remark !!!:
   #copy( $addr_map_not_generated, $addr_map_file ) || mydie( "Can not copy $addr_map_not_generated to $addr_map_file\n" );
   #$str = "attrib -r " .  $addr_map_file;
   #system( $str ) == 0 || mydie( "Can not change access rights of $addr_map_file.\n$str failed $?\n");

   # copy the file
   open (INFILE, "<$cc_file") || mydie( "Can not read $cc_file" );
   binmode INFILE;
   my $content = join('', <INFILE>);
   close(INFILE);

   open(OUTFILE, ">$tmp_file") || mydie( "Can not write to $tmp_file" );
   binmode OUTFILE;
   print OUTFILE $content;
   close(OUTFILE);

   #
   # Collect all copied files in lists
   #
   #
   SWITCH: {
      if( $filename =~ /\.osp$/ ) {
         push( @swb_all_osp, $tmp_file );
         last SWITCH;
      }
      if( $filename =~ /\.dcl$/ ) {
         push( @swb_all_dcl, $tmp_file );

         last SWITCH;
      }
      mydie( "Could not identify file type \"osp\" or \"damos dcl\" file of file: $filename\n" );
   }


   if( $filename =~ /\.osp$/ ) {

   }

   print LOG_FILE "copied $cc_file to $tmp_file\n";
}

sub write_project_param_file
{
   my @params = @_;
   my $param_file = $params[0];
   chomp($param_file);


   open(PROJ_PARAM_FILE, ">$param_file") || mydie ("Cannot write to \"$param_file\"\n");

   print PROJ_PARAM_FILE << "EOT";
// ----------------------------------------------------------------------------
//
// purpose -> definition of project specific SVBB parameters, overruling
//            default values ot OSP
//
// history ->
// 20.09.2004, DS/ESQ-Aberfeld
//             initial Version
//
// ----------------------------------------------------------------------------

// nothing to do!!!

// back to the calling procedure
// return
EOT
   close(PROJ_PARAM_FILE);

   file_generated( $param_file );
}

sub myprint {
   my( $str ) = @_;
   print "$str";
   print LOG_FILE "$str";
}


sub mydie {
   my( $str ) = @_;
   print STDERR "$0: Error: $str\n";
   print LOG_FILE "$0: Error: $str\n";
   close( LOG_FILE );
   exit( 1 );
}


# ------- Read command line options from a file --------

sub optionsfile {
  my ($optionname, $filename) = @_;

  # Read in command file
  open( OF, "<$filename")
    || die "*** FAILURE: Unable to read command options from file $filename";
  my $content = join('', <OF>);
  close( OF);

  # flatten content into one single line
  $content =~ s/\\\015?\012/ /g;  # join multi-lines
  $content =~ s/\015?\012/ /g;    # replace newlines by blanks

  # Split content of command file into "--option argument" chunks,
  # and push 'em into @ARGV so GetOptions() can handle it
  foreach my $option (split(/--/, $content)) {
    next unless $option =~ /^(\S+)[\s\"\']*(.*?)[\s\"\']*$/;
    push( @ARGV, "--$1");
    push( @ARGV, $2) if $2;
  }
}

#---------------------------------------------------------------------------------------------------
# debug
#
# Parameter: reference to Value, string
#
# This function writes the content of a Value, the date and a position information to $LogFile.
# It is called this way: debug(\%hash,  "DebugPosition_1");
#                        debug(\@array, "DebugPosition_2");
#                        debug(\$scalar,"DebugPosition_3");
#
# the Output is like this:
#  "DebugPosition_3                                    Date Time   "
#  "Content of value                                               "
#  " ....                                                          "
#---------------------------------------------------------------------------------------------------
sub debug
{
    my ( $Value, $Position ) = @_;
    my $LogFile            = 'C:\temp\Debug.log';

    my $Position_MaxLength = 50;

    if ( $opt_debug == 1 )
    {

        $Data::Dumper::Indent = 2;

        ####### Calculate date and time: #############
        my ( $sec, $min, $hour, $mday, $mon, $year, $wday, $ydat, $isdst ) = localtime();
        $mon  = $mon + 1;
        $year = $year + 1900;
        if ( length($mon) == 1 )  { $mon  = "0$mon"; }
        if ( length($mday) == 1 ) { $mday = "0$mday"; }
        if ( length($hour) == 1 ) { $hour = "0$hour"; }
        if ( length($min) == 1 )  { $min  = "0$min"; }
        if ( length($sec) == 1 )  { $sec  = "0$sec"; }
        my $Xdate = $mday . "." . $mon . "." . $year;
        my $Xtime = $hour . ":" . $min . ":" . $sec;

        ####### Calculate caller string: #############
        my $idxCallStack = 1;
        my $CallingStack ='';
        while (defined (caller($idxCallStack)))
        {
            my $subroutine = (caller($idxCallStack))[3];
            my $line       = (caller($idxCallStack))[2];
            $idxCallStack ++;

            $CallingStack = "$subroutine, line:$line --> " . $CallingStack ;
        }
        $CallingStack =~ s/--> $//s;         # remove last '--> '

        $CallingStack = "Called from: " . $CallingStack;

        ####### Write debug-information to logfile: #############
        open( my $LOGFILE, '>>', $LogFile ) or warn "Can't open LogFile: $!\n";

        print $LOGFILE sprintf( "%-*s %s", $Position_MaxLength, $Position, $Xdate . " " . $Xtime );
        print $LOGFILE "\n" . $CallingStack;
        print $LOGFILE "\n" . Dumper($Value);

        close $LOGFILE or warn "Error closing $LogFile: $!";
    }
    return;
}
# ---------------- description of usage ----------------

sub help {
    print <<"EndOfHelp";

Usage : perl $0 {--corexml <file>}
                {--noncfg <file>}
                {--ecutype <SINGLE | MASTER_SLAVE>}
                {--adl <file>}
                {--osp <file>}
                {--prjparam <file>}
                {--prjparammaster <file>}
                {--prjparamslave <file>}
                {--addrmap <file>}
                {--log <file>}
                {--optionsfile <file>}

        perl $0 --h


OPTIONS
    --corecfg  <file>          list of all xml files generated by Core Config Exporter.

    --noncfg   <file>          add those files which have been copied from AGI directory instead
                               of beeing generated

    --ecutype  <SINGLE | MASTER_SLAVE>  switch to indicate the type of ECU

    --adl      <file>          list of all address of symbols

    --osp      <file>          the DAMOS Teil Objekt Speicher osp file which should be generated/copied

    --prjparam <file>          damos Commandline-file (projectparameter) for Single ECU

    --prjparammaster <file>    damos Commandline-file (projectparameter) for Master/Slave ECUs

    --prjparamslave <file>     damos Commandline-file (projectparameter) for Master/Slave ECUs

    --addrmap       <file>     damos Commandline-file (addressmap)

    --log      <file>          logfile

    --optionsfile <file>       Read additional command line options from a file.

    --h                        Display this help and exit.

EndOfHelp
  exit (0);
}
