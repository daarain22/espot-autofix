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
#  DEVICE ENCAPSULATION
#
####################################################################################################
####################################################################################################
# Script to generate ArComp information, query docu file paths, etc.
# Everything that is needed by all Lib parts (except subfunctions to be called)
# should be placed here.
#
#
# Author : RBOS/DGS-EC/ESH2 Christian Kuehmayer
# Version: 0.0.1
###################################################################################################
####################################################################################################
# Global settings
####################################################################################################
package delib_glbscripts_process;
require Exporter;
require conf_process;
@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);
use strict;
use Data::Dumper;
use File::Find;

my $whoami = "DELib_GlbScripts";
my $enable = 0;

my @pushIntentions = ();

my @elecactrfcs = ();
my @stdactrfcs  = ();
my @stdsensfcs  = ();
my @stepactrfcs = ();
my $gen_report_target;
my $self_store_dir;
my $gen_fs_target;
my $gen_arcomp_target;
my $gen_tdoc_target;
my @processfiles;
my $tempaltefile;
my $pver_root;
my $temp_out = "";

my %globals = ( 'debug' => 0 );

####################################################################################################
# WhoAmI - Routine returns name of this module.
#
# \return  String  "DELIB_GLBSCRIPTS"
####################################################################################################
sub WhoAmI {
    return uc $whoami;
}

####################################################################################################
# Routine registers module, used by "conf_process".
#
# \return  none
####################################################################################################
sub Register {
    my $target_path_arr = $_[1];
    $self_store_dir = $_[2];

    $gen_report_target = $$target_path_arr[6];
    $gen_fs_target     = $$target_path_arr[22];

    $gen_arcomp_target = $$target_path_arr[28];
    $gen_tdoc_target   = $$target_path_arr[27];

    #check if softwarsharing and fix path
    getPverRoot( $target_path_arr->[0] );
    softwareSharingFix();
    require $globals{'supportpm'};

    # Add the start of configuration for TSens to the conf process log file
    conf_process::Log( "# start " . WhoAmI() . " configuration script!\n" );

    ################################################################################################
    # Record PUSH intentions to other COREPROC modules
    ################################################################################################
    @elecactrfcs = (
        "DELib_ElecActr",              "DELib_ElecActrCoorr",
        "DELib_ElecActrCoorrLib",      "DELib_ElecactrDdSnsrRead",
        "DELib_ElecactrDdSnsrReadLib", "DELib_ElecActrGovrLib",
        "DELib_ElecActrInin",          "DELib_ElecActrTest",
        "DELib_ElecActrVdMon",         "DELib_ElecActrVdMonLib",
        "DELib_ElecActrVdPosnGovr",    "DELib_ElecActrVdPosnGovrLib",
        "DELib_ElecActrVdPosnGovrInp", "DELib_ElecActrVdPosnGovrInpLib",
        "DELib_ElecActrVdSnsr",        "DELib_ElecActrVdSnsrLib",
    );
    @stdactrfcs = (
        "DELib_StdActr",          "DELib_StdActrLib", "DELib_StdActrInin",  "DELib_StdActrCoorr",
        "DELib_StdActrCoorrLib",  "DELib_StdActrDd",  "DELib_StdActrDdLib", "DELib_StdActrSnsrDd",
        "DELib_StdActrSnsrDdLib", "DELib_StdActrVd",  "DELib_StdActrVdLib", "DELib_StdActrVdMon",
        "DELib_StdActrVdMonLib"
    );
    @stdsensfcs = (
        "DELib_StdSens",          "DELib_StdSensDd",      "DELib_StdSensDdLib",      "DELib_StdSensDdRead",
        "DELib_StdSensDdReadLib", "DELib_StdSensExtDiag", "DELib_StdSensExtDiagLib", "DELib_StdSensInin",
        "DELib_StdSensVd",        "DELib_StdSensVdLib",   "DELib_StdSensVdMon",      "DELib_StdSensVdMonLib"
    );

    @stepactrfcs = (
        "DELib_StepActr",          "DELib_StepActrCtrl", "DELib_StepActrCtrlLib", "DELib_StepActrDesVal",
        "DELib_StepActrDesValLib", "DELib_StepActrDiag", "DELib_StepActrDiagLib", "DELib_StepActrInin"
    );
    @pushIntentions = ( @elecactrfcs, @stdactrfcs, @stdsensfcs, @stepactrfcs );
    foreach my $pushIntention (@pushIntentions) {
        conf_process::PushIntention( WhoAmI(), uc $pushIntention )
          if conf_process::IsModuleExistent( uc $pushIntention ) eq 1;
    }
}
####################################################################################################
# "Forward" Routine.
#
# \return  none
####################################################################################################
sub Forward {
    conf_process::Log( "# executing " . WhoAmI() . " forward phase!\n" );

    ###get MDG1Syscond
    my $hashNode = conf_process::Pop("DELIB_ELECACTR");
    my $ECU_GEN  = 0;

    foreach my $node (@$hashNode) {
        my %tempHash = %{$node};
        if ( exists $tempHash{DELIB_ELECACTR_IMPORTED_SYSCOND} ) {
            $ECU_GEN =
              $tempHash{DELIB_ELECACTR_IMPORTED_SYSCOND}->[0]->{DELIB_ELECACTR_IMPORTED_ECU_GENR_SY}->{content};
        }
    }
    if ( $ECU_GEN eq 0 ) {
        print "WARGNING: ECU_GENR_SY not found! I assume 0\n";
    }

    ## process.pm generierung und report file erstellen
    genProcAndReport();

    # This is for generating the BAMF files
    genBamfAndReport();

    #check delib_glbscripts_support.pm for whitespaces at dyn art reg
    if ( $enable eq "0" ) {
        $enable = 1;
        my @filecontent =
          split( /\n/, delib_glbscripts_support::readFile( $globals{'supportpm'} ) );
        foreach my $line (@filecontent) {
            whitespaceChecker($line);
        }
    }

    ## hier geschieht ein wunder

    ## arcomp erstellen (und davor config files parsen)
    my $refName = getDevNames();
    print "gen dyn cont\n\n";
    genDynContainer( $refName, $ECU_GEN );

    if ( $gen_fs_target ne "" ) {
        ## docu file info aus db holen u an lib parts pushen
        queryDocuFilesAndPush();
    }
}

sub Generate {

}
####################################################################################################
# Routine sets data for global use.
#
# \return  none
####################################################################################################
sub SetGlobals {
}

sub genDynContainer {
    my $refdevNames = shift;
    my $ECU_GEN     = shift;

    my @devNames = @$refdevNames;

    my $subcomponents = "";
    my $swfeatdef     = "";

    #arcomp file name
    my $arcompfilename = "delib_delibdev_auto_arcomp";

    #arcomp file path
    if ( $ECU_GEN >= 6 ) {
        $gen_arcomp_target = $gen_fs_target;
    }
    $gen_tdoc_target = $gen_fs_target;

    my $path = $gen_arcomp_target . $arcompfilename . ".xml";

    foreach my $cont (@devNames) {
        my @temp_arr = split( "::", $cont );
        my $par      = $temp_arr[1];
        my $cont     = $temp_arr[0];
        conf_process::RegisterDynamicContainer( "DELib_" . $cont, "GC", "DELibDev", "MC" );

        #create dynamic container depending on configured devices

        my @fcs = ();

        if ( $par =~ /ElecActr/ ) {
            @fcs = @elecactrfcs;
        }
        elsif ( $par =~ /StdActr/ ) {
            @fcs = @stdactrfcs;
        }
        elsif ( $par =~ /StdSens/ ) {
            @fcs = @stdsensfcs;
        }
        elsif ( $par =~ /StepActr/ ) {
            @fcs = @stepactrfcs;
        }
        else {
            print "No suitable Parent found for $cont at glbscripts_prozess.pm\n";
            conf_process::Log("No suitable Parent found for $cont at glbscripts_process.pm\n");
        }

        if ( $gen_arcomp_target ne "" ) {

            $swfeatdef .= "
			 <SW-FEATURE>
				<SHORT-NAME>DELib_" . $cont . "</SHORT-NAME>
				<CATEGORY>STC</CATEGORY>
				<SW-FEATURE-VARIANT>
				  <SHORT-NAME>DELib_" . $cont . "_1.0.0</SHORT-NAME></SW-FEATURE-VARIANT>
				<SW-FEATURE-DEF>
				  <CHAPTER SI=\"ARCH-DESC\">
					 <LONG-NAME>Architecture specification (static view)</LONG-NAME>
					 <SHORT-NAME>arch-desc</SHORT-NAME>
					 <TOPIC-1 SI=\"ARCH-DATA\" VIEW=\"INTERNAL\">
						<LONG-NAME>Meta data of the architecture</LONG-NAME>
						<TABLE SI=\"ARCH-ATT\">
						  <TABLE-CAPTION>
							 <LONG-NAME>Meta data of the structural SW-component</LONG-NAME></TABLE-CAPTION>
						  <TGROUP COLS=\"2\">
							 <COLSPEC COLNUM=\"1\" COLNAME=\"col1\" COLWIDTH=\"1.50*\"/>
							 <COLSPEC COLNUM=\"2\" COLNAME=\"col2\" COLWIDTH=\"1.50*\"/>
							 <THEAD>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>Attributes</P></ENTRY>
								  <ENTRY COLNAME=\"col2\">
									 <P>Values</P></ENTRY></ROW></THEAD>
							 <TBODY>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>Summary Package</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SUMMARY-PACKAGE\">
									 <P></P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>Package</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"PACKAGE\">
									 <P></P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Package</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-PACKAGE\">
									 <P>GC</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Class</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-CLASS\">
									 <P>GC</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Element</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-ELEMENT\">
									 <P>DELib_" . $cont . "</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Variant</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-VARIANT\">
									 <P>1.0.0</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Revision</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-REVISION\">
									 <P>0</P></ENTRY></ROW></TBODY></TGROUP>
						</TABLE>
					 </TOPIC-1>
				  </CHAPTER>
				</SW-FEATURE-DEF>
			 </SW-FEATURE>";
        }

        foreach my $fc (@fcs) {
            $fc =~ s/DELib_//;
            conf_process::RegisterDynamicContainer( "DELib_" . $cont . "_" . $fc, "FC", "DELib_" . $cont, "GC" );
            if ( $gen_arcomp_target ne "" ) {
                $subcomponents .= "				  <SW-SUBCOMPONENT>
			 <SW-FEATURE-REF>DELib_" . $cont . "_" . $fc . "</SW-FEATURE-REF>
			 <SW-FEATURE-VARIANT-REF>DELib_" . $cont . "_" . $fc . "_1.0.0</SW-FEATURE-VARIANT-REF>
		  </SW-SUBCOMPONENT>\n";
            }

            #create TDOC file with content depending on configured devices
            #print "TDOC target $gen_tdoc_target\n";
            if ( $gen_tdoc_target ne "" ) {
                conf_process::RegisterDynamicContainer( "DELib_" . $cont . "_" . $fc,
                    "SPEC", "DELib_" . $cont . "_" . $fc, "FC" );
            }

        }
    }
    if ( $gen_arcomp_target ne "" ) {

        my $content = "";

        $content = "<?xml version=\"1.0\" encoding=\"iso-8859-1\"?>
<!DOCTYPE MSRSW PUBLIC \"-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN\" \"msrsw_v222_rb17.xml.dtd\">
<MSRSW>
  <CATEGORY>ArComp</CATEGORY>
  <ADMIN-DATA>
	 <DOC-REVISIONS>
		<DOC-REVISION>
		  <STATE>Generated</STATE>
		  <ISSUED-BY></ISSUED-BY>
		  <DATE></DATE>
		</DOC-REVISION>
	 </DOC-REVISIONS>
  </ADMIN-DATA>
  <SW-SYSTEMS>
	 <SW-SYSTEM>
		<LONG-NAME>EDC/ME(D)17</LONG-NAME>
		<SHORT-NAME>MEDC17</SHORT-NAME>
		<SW-COMPONENT-SPEC>
		  <SW-COMPONENTS>
			 <SW-FEATURE>
				<SHORT-NAME>DELibDev</SHORT-NAME>
				<CATEGORY>STC</CATEGORY>
				<SW-FEATURE-VARIANT>
				  <SHORT-NAME>DELibDev_Gen</SHORT-NAME></SW-FEATURE-VARIANT>
				<SW-FEATURE-DEF>
				  <CHAPTER SI=\"ARCH-DESC\">
					 <LONG-NAME>Architecture specification (static view)</LONG-NAME>
					 <SHORT-NAME>arch-desc</SHORT-NAME>
					 <TOPIC-1 SI=\"ARCH-DATA\" VIEW=\"INTERNAL\">
						<LONG-NAME>Meta data of the architecture</LONG-NAME>
						<TABLE SI=\"ARCH-ATT\">
						  <TABLE-CAPTION>
							 <LONG-NAME>Meta data of the structural SW-component</LONG-NAME></TABLE-CAPTION>
						  <TGROUP COLS=\"2\">
							 <COLSPEC COLNUM=\"1\" COLNAME=\"col1\" COLWIDTH=\"1.50*\"/>
							 <COLSPEC COLNUM=\"2\" COLNAME=\"col2\" COLWIDTH=\"1.50*\"/>
							 <THEAD>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>Attributes</P></ENTRY>
								  <ENTRY COLNAME=\"col2\">
									 <P>Values</P></ENTRY></ROW></THEAD>
							 <TBODY>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>Summary Package</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SUMMARY-PACKAGE\">
									 <P></P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>Package</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"PACKAGE\">
									 <P></P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Package</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-PACKAGE\">
									 <P>MC</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Class</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-CLASS\">
									 <P>MC</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Element</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-ELEMENT\">
									 <P>DELibDev</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Variant</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-VARIANT\">
									 <P>1.5.0</P></ENTRY></ROW>
								<ROW>
								  <ENTRY COLNAME=\"col1\">
									 <P>SCM Revision</P></ENTRY>
								  <ENTRY COLNAME=\"col2\" SI=\"SCM-REVISION\">
									 <P>1</P></ENTRY></ROW></TBODY></TGROUP>
						</TABLE>
					 </TOPIC-1>
				  </CHAPTER>
				</SW-FEATURE-DEF>
				<SW-FEATURE-DECOMPOSITION>
   ";

        $content .= $subcomponents;

        $content .=
"	</SW-FEATURE-DECOMPOSITION> <SW-FEATURE-VARIANT-OF><SW-FEATURE-VARIANT-REF>DELibDev_1.5.0</SW-FEATURE-VARIANT-REF></SW-FEATURE-VARIANT-OF>
			 </SW-FEATURE>
			 ";
        $content .= $swfeatdef;

        $content .= "
		  </SW-COMPONENTS></SW-COMPONENT-SPEC>
	 </SW-SYSTEM>
  </SW-SYSTEMS>
  <MATCHING-DCIS>
	 <MATCHING-DCI>
		<SHORT-LABEL>ArComp</SHORT-LABEL>
	 </MATCHING-DCI>
  </MATCHING-DCIS></MSRSW> ";

        #write arcomp file
        delib_glbscripts_support::writeFile( $path, $content );

        #register it
        conf_process::RegisterDynamicArtifact( 'GEN_ARCOMP_TARGET', $arcompfilename . ".xml",
            'ARCOMP', "DELibDev", 'MC' );
    }
}

####################################################################################################
# routine returns a hash reference containing configured device names with there parents
#
# return hash reference
####################################################################################################
sub getDevNames {

    #find all configured Devices
    my @devNames = ();

    foreach my $lib (qw(DELib_ElecActr DELib_StdActr DELib_StdSens DELib_StepActr)) {
        my $hashNode = conf_process::Pop( uc $lib );

        my $devices = uc $lib . "_DEVICES";
        my $device  = uc $lib . "_DE";

        my $devRef;

        #find all configured devices, therefore go through whole parent hash
        foreach my $hashRef (@$hashNode) {
            my %hash = %$hashRef;
            foreach my $key ( keys(%hash) ) {
                if ( $key eq $devices ) {
                    $devRef = $hash{$key}->[0]->{$device};
                }
            }
        }

        #find names of the devices
        foreach my $href (@$devRef) {
            my $devName = uc $lib . "_NAME";

            #$devNames{ $href->{$devName}->{'content'} } = $lib;
            push @devNames, $href->{$devName}->{'content'} . "::" . $lib;
        }
    }

    #return hash reference of names compared to their parent names
    return \@devNames;
}

####################################################################################################
# Routine generates all process.pm using the template
# the routine also generates the delib report file
# \return  none
####################################################################################################
sub genProcAndReport {

    my @dir = ();

    my $report_file = "delib_report.txt";

    foreach my $file (@processfiles) {
        processFile($file);
    }

    #write logfile
    my $dummypath = $gen_report_target . $report_file;
    delib_glbscripts_support::writeFile( $dummypath, $temp_out );
}

sub reportAct {
    my $elem = shift;
    my $dtd  = shift;

    my $temp        = "";
    my $ELEM        = uc $elem;
    my $featListRef = delib_glbscripts_support::getAvailableFeatures( $elem, $self_store_dir, $dtd );
    my @featureList = @$featListRef;
    my $hashNode    = conf_process::Pop("$ELEM");
    my $_devices    = $ELEM . "_DEVICES";
    my $_device     = $ELEM . "_DE";

    my $devices = ();

    foreach my $hashRef (@$hashNode) {
        my %hash = %$hashRef;
        foreach my $key ( keys(%hash) ) {
            if ( $key eq $_devices ) {
                $devices = $hash{$key}->[0]->{$_device};
            }
        }
    }

    #going through all the devices and finding the necessary informations
    foreach my $device (@$devices) {
        my $_name = $ELEM . "_NAME";
        my $name  = $device->{$_name}->{'content'};

        $temp .= "Elementname: $name\n";

        my $featlist   = $ELEM . "_FEATURELIST";
        my $feat       = $ELEM . "_FEATURE";
        my $featvalues = $ELEM . "_FEATUREVALUES";
        my $features   = $device->{$featlist}->{$feat};
        $featvalues = $device->{$featvalues};
        my %tmp = ();

        foreach my $feature ( keys %$featvalues ) {
            if ( $feature ne "content" ) {
                my $cont = $featvalues->{$feature}->{'content'};
                $tmp{$feature} = $cont;
            }
        }

        %$featvalues = %tmp;

        foreach my $feature (@$features) {
            my $cont = $feature->{'content'};
            $featvalues->{$cont} = 1;
        }

        foreach my $featelem ( sort @featureList ) {
            my $value = 0;
            foreach my $feature ( keys %$featvalues ) {
                if ( $feature eq $featelem ) {
                    $value = $featvalues->{$feature};
                }
            }
            $temp .= $featelem . " = " . $value . "\n";
        }
        $temp .= "\n";
    }
    return $temp;
}

###################################
# Routine to compare a consisted and a generated file -> if possible overwrite the old with the generated file
#########################################
sub compareTwoStr {
    my $tpl  = shift;
    my $con  = shift;
    my $path = shift;

    my @consisting = split( /\n/, $con );
    my @generated  = split( /\n/, $tpl );

    my $counter  = 0;
    my @short    = ();
    my @long     = ();
    my $len_gene = @generated;
    my $len_cons = @consisting;

    if ( $len_cons >= $len_gene ) {
        @short = @generated;
        @long  = @consisting;
    }
    else {
        @short = @consisting;
        @long  = @generated;
    }

    foreach my $line (@long) {

        if ( $line ne $short[$counter] ) {

            #			print "Warning!!! There is something different between the consisting file $path and the generated!!\n";
            #			print "differences starting at line $counter: \n";
            #			print "	consisted: $line \n	generated: $short[$counter]\n\n ";
            conf_process::Log(
                "Warning!!! There is something different between the consisting file $path and the generated!!\n");
            conf_process::Log(
                "differences starting at line $counter: \n	consisted: $line \n	generated: $short[$counter]\n\n ");

            #writeTemplate
            delib_glbscripts_support::writeFile( $path, $tpl );

            last;
        }
        $counter += 1;
    }
}

sub whitespaceChecker {
    my $strg = shift;
    if ( $strg =~ /RegisterDynamicArtifact/ ) {
        if ( ( $strg =~ /\'\s[A-Za-z]/ ) or ( $strg =~ /[A-Za-z]\s\'/ ) ) {

            #print $strg ."\n";
            conf_process::Exit(" found whitespace at $strg\n");
        }
    }
}
####################################################################################################
# Routine for calling lws interface to get paths to docu files
####################################################################################################
sub queryDocuFilesAndPush {
    my $container      = "DELib";
    my $containerclass = "BC";

    # call lwscli with query and parameters
    my @args = (
        "lwscli",
        $globals{'delib_glbscripts_queryfiles.rt'},
        "catalog=./workunit.lws.cc.db3",
        "container=$container",
        "containerclass=$containerclass",
        "outfile=$pver_root/filelist_$container.txt"
    );

    ### solved MDG! problem
    if ( system(@args) == 0 ) {

        print "Parsing lwscli output file\n";
        open( IN, "<$pver_root/filelist_$container.txt" );
        my @filelist = split( "\n", <IN> );
        close IN;

        # gather information for all processes
        foreach my $process (@pushIntentions) {
            my %docuhash = ();
            my @pic      = ();
            my @doc      = ();
            my @xdidoc   = ();
            my @picsrc   = ();

            #iterate through files
            foreach my $file (@filelist) {
                my @elem = split( ';', $file );
                if ( lc( $elem[0] ) eq lc($process) ) {

                    # check, if artifact name is necessary somewhere,
                    # now only file path is pushed to arrays
                    if    ( $elem[1] =~ /^PIC-[A-Z]$/ ) { push @pic,    $elem[3]; }
                    elsif ( $elem[1] eq "TDOC" )        { push @doc,    $elem[3]; }
                    elsif ( $elem[1] eq "PIC-SRC" )     { push @picsrc, $elem[3]; }
                }
            }
            ##create datastructure for FC
            my %filtered = (
                "pic"    => \@pic,
                "doc"    => \@doc,
                "xdidoc" => \@xdidoc,
                "picsrc" => \@picsrc,
            );

            # add to the big hash
            $docuhash{ uc $process } = \%filtered;
            my $serialized = Data::Dumper->Dump( [ \%docuhash ], ['$hashref'] );
            my %metahash = ();
            $metahash{"DOCUFILES"} = $serialized;
            conf_process::Push( WhoAmI(), [ uc $process ], [ \%metahash ] );
        }
    }
}

sub genBamfAndReport {
    my @elecactr = ();
    my @stdactr  = ();
    my @stdsens  = ();
    my @stepactr = ();

    # Check if each FC is a part of any of the GCs. If yes, push it to the corresponding array

    foreach my $file (@processfiles) {
        my $FC = $file;
        $FC =~ s/\/_conf\/.*//;
        $FC =~ s/.*\///;

        $FC = lc $FC;

        if ( $FC =~ /elecactr/ ) {
            push @elecactr, $FC;
        }
        elsif ( $FC =~ /stdact/ ) {
            push @stdactr, $FC;
        }
        elsif ( $FC =~ /stdsens/ ) {
            push @stdsens, $FC;
        }
        elsif ( $FC =~ /stepactr/ ) {
            push @stepactr, $FC;
        }
    }

#print "The contents of the arrays are ElecActr: @elecactr\nStdActr: @stdactr\nStdSens: @stdsens\nStepActr: @stepactr\n";
#conf_process::Log("The contents of the arrays are ElecActr: @elecactr\nStdActr: @stdactr\nStdSens: @stdsens\nStepActr: @stepactr\n");

    # create and replace the corresponding BAMF file for each GC
    createandcheckBAMF( "ElecActr", \@elecactr );
    createandcheckBAMF( "StdActr",  \@stdactr );
    createandcheckBAMF( "StdSens",  \@stdsens );
    createandcheckBAMF( "StepActr", \@stepactr );

}

#
#
# This function is used to create the BAMF file from the template and compare it with the existing file
# Also, if the generated file and the existing file is different, the file is replaced
#
sub createandcheckBAMF {
    my $GC     = shift;
    my $FCList = shift;

    my $genBamfcontent = "";

    #print "The FC list:".@$FClist;
    # Creation of the  BAMF file name
    my $bamfname = lc $GC . ".bamf";
    my $bamffile = $globals{$bamfname};

    # Creation of the BAMF file path
    print "Current BAMF file  is : $bamffile processed for the GC: $GC\n";
    conf_process::Log( print "Current BAMF file path is : $bamffile processed for the GC: $GC\n" );

    #Generate the BAMF content: A single header followed by body and footer
    $genBamfcontent = BamfHeader();
    foreach my $element (@$FCList) {
        print "Generating BAMF content for $element\n";
        conf_process::Log("Generating BAMF content for $element\n");

        # Replace the wildcards and create an entry for each FC containing a process.pm file
        $genBamfcontent .= replaceBamf( $element, "DELIB_" . uc $GC );
    }
    $genBamfcontent .= BamfFooter();

    #todo check what this does !
    #compareTwoStr( $genBamfcontent, delib_glbscripts_support::readFile($bamffile), $bamffile );

}

#
#
# This function replaces the wildcards used in the BAMF file generation
#
#

sub replaceBamf {
    my $Shortcut = shift;
    my $parent   = shift;

    my $shortcut = lc $Shortcut;
    my $SHORTCUT = uc $Shortcut;
    my $tpl      = BamfBody();
    $tpl =~ s/000/$shortcut/g;
    $tpl =~ s/111/$parent/g;
    $tpl =~ s/222/$Shortcut/g;
    $tpl =~ s/333/$SHORTCUT/g;

    # 444 is the content of the FC in the filename of the XDIDATA and XDIDOC  and other generated files
    if ( $parent =~ /ELEC/ ) {
        $tpl =~ s/444/elec/g;
    }
    elsif ( $parent =~ /STDACTR/ ) {
        $tpl =~ s/444/stdactr/g;
    }
    elsif ( $parent =~ /STDSENS/ ) {
        $tpl =~ s/444/stdsens/g;
    }
    elsif ( $parent =~ /STEPACTR/ ) {
        $tpl =~ s/444/stepactr/g;
    }

    return $tpl;
}
#
#
# This function provides the header for the BAMF file
#
#
sub BamfHeader {
    my $head = "";

    $head = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<BUILD-ACTION-MANIFEST xsi:schemaLocation=\"http://bosch.com/schema/buildActionManifest/r1.0 BuildActionManifest_1-0-2.xsd\" xmlns=\"http://bosch.com/schema/buildActionManifest/r1.0\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">
  <SHORT-NAME>RB_Manifest</SHORT-NAME>
  <BUILD-ACTIONS>\n";
    return $head;
}

#
#
# This function provides the body for the BAMF file
#
#

sub BamfBody {
    my $body = "    <BUILD-ACTION>
      <SHORT-NAME>000_Register</SHORT-NAME>
      <CATEGORY>FORWARDER</CATEGORY>
      <INVOCATION>
        <SDGS>
          <SDG>
            <SD GID=\"MODULE_NAME\">333</SD>
            <SD GID=\"STEP_NAME\">Register</SD>
          </SDG>
        </SDGS>
      </INVOCATION>
      <INPUT-DATAS>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <SDGS>
            <SDG>
              <SD GID=\"USED_ACTION_ROLE\">PROCESSOR</SD>
            </SDG>
          </SDGS>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>000</SHORT-LABEL>
              <CATEGORY>CONFPROC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>pm</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
      </INPUT-DATAS>
      <REQUIRED-ENVIRONMENT-REF DEST=\"BUILD-ACTION-ENVIRONMENT\">/RB_Manifest/com_bosch_configfw_bfwaction_processstep</REQUIRED-ENVIRONMENT-REF>
    </BUILD-ACTION>
    <BUILD-ACTION>
      <SHORT-NAME>000_Forward</SHORT-NAME>
      <CATEGORY>FORWARDER</CATEGORY>
      <INVOCATION>
        <SDGS>
          <SDG>
            <SD GID=\"MODULE_NAME\">333</SD>
            <SD GID=\"STEP_NAME\">Forward</SD>
            <SD GID=\"USE_ARTEFACTS\">true</SD>
          </SDG>
        </SDGS>
      </INVOCATION>
      <PREDECESSOR-ACTION-REFS>
        <PREDECESSOR-ACTION-REF DEST=\"BUILD-ACTION\">/RB_Manifest/000_Register</PREDECESSOR-ACTION-REF>
      </PREDECESSOR-ACTION-REFS>
      <CREATED-DATAS>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/EEP</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/AVS</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/ATS</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/DIAXDI</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/DSM_XDI</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/DIO</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/PWMOUT</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/PWMIN</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/BYP</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>AR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/RB/RBA/rba_BypAdapt/EcucModuleDefs/rba_BypAdapt</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/ETC</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/OS</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/ENGDA</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/HBR</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*pavala</SHORT-LABEL>
              <CATEGORY>PJTCOREPAVALA</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>xml</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*</SHORT-LABEL>
              <CATEGORY>PJTHDR</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>h</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*</SHORT-LABEL>
              <CATEGORY>PJTSRC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>c</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*pavast</SHORT-LABEL>
              <CATEGORY>PJTCOREPVS</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>xml</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <SDGS>
            <SDG>
              <SD GID=\"ROLE_PROVIDER_TYPE\">MDF</SD>
			  <SD GID=\"USED_ACTION_ROLE\"></SD>
            </SDG>
          </SDGS>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*xdidoc</SHORT-LABEL>
              <CATEGORY>PJTCOREXDIDOC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>xml</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <SDGS>
            <SDG>
              <SD GID=\"ROLE_PROVIDER_TYPE\">MDF</SD>
              <SD GID=\"USED_ACTION_ROLE\"></SD>
            </SDG>
          </SDGS>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*xdi</SHORT-LABEL>
              <CATEGORY>PJTCOREXDIDATA</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>xml</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <SDGS>
            <SDG>
              <SD GID=\"ROLE_PROVIDER_TYPE\">MDF</SD>
              <SD GID=\"USED_ACTION_ROLE\"></SD>
            </SDG>
          </SDGS>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*</SHORT-LABEL>
              <CATEGORY>PJTCOREPIC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>eps</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <SDGS>
            <SDG>
              <SD GID=\"ROLE_PROVIDER_TYPE\">MDF</SD>
              <SD GID=\"USED_ACTION_ROLE\"></SD>
            </SDG>
          </SDGS>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>*fs</SHORT-LABEL>
              <CATEGORY>PJTCORETDOC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>xml</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>AR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/RB/RBA/rba_SyC/EcucModuleDefs/rba_SyC</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
      </CREATED-DATAS>
      <INPUT-DATAS>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <SDGS>
            <SDG>
              <SD GID=\"USED_ACTION_ROLE\">PROCESSOR</SD>
            </SDG>
          </SDGS>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>000</SHORT-LABEL>
              <CATEGORY>CONFPROC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>pm</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>MSR_OBJECT</CATEGORY>
          <ECUC-DEFINITION-REF DEST=\"ECUC-DEFINITION-ELEMENT\">/MEDC17/111</ECUC-DEFINITION-REF>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>delib*444*</SHORT-LABEL>
              <CATEGORY>TDOC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>xml</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>delib*444*</SHORT-LABEL>
              <CATEGORY>CONFTPLTDA</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>xt</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>delib*444*</SHORT-LABEL>
              <CATEGORY>PIC-G</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>eps</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
        <BUILD-ACTION-IO-ELEMENT>
          <CATEGORY>ARTIFACT</CATEGORY>
          <ENGINEERING-OBJECTS>
            <BUILD-ENGINEERING-OBJECT>
              <SHORT-LABEL>delib*444*</SHORT-LABEL>
              <CATEGORY>PIC-SRC</CATEGORY>
              <DOMAIN>SDOM</DOMAIN>
              <FILE-TYPE>axl</FILE-TYPE>
            </BUILD-ENGINEERING-OBJECT>
          </ENGINEERING-OBJECTS>
        </BUILD-ACTION-IO-ELEMENT>
      </INPUT-DATAS>
      <REQUIRED-ENVIRONMENT-REF DEST=\"BUILD-ACTION-ENVIRONMENT\">/RB_Manifest/com_bosch_configfw_bfwaction_processstep</REQUIRED-ENVIRONMENT-REF>
    </BUILD-ACTION>
";

    return $body;
}

#
#
# This function provides the footer for the BAMF file
#
#
sub BamfFooter {
    my $footer = "  </BUILD-ACTIONS>
</BUILD-ACTION-MANIFEST>";

    return $footer;
}

sub softwareSharingFix {
    find( { wanted => \&process_file, no_chdir => 1 }, $pver_root . "/DELib/" );
}

sub process_file {
    if ( -f $_ ) {
        $globals{'supportpm'} = $_ if ( $_ =~ /delib_glbscripts_support.pm/ );
        push @processfiles, $_
          if ( $_ =~ /_process.pm/
            && ( $_ =~ /glbscripts/ == 0 )
            && ( $_ =~ /glbdef/ == 0 )
            && ( $_ =~ /glbsrv/ == 0 )
            && ( $_ =~ /glbsrvsnsrseln/ == 0 )
            && ( $_ =~ /delib_process.pm/ == 0 ) );
        $globals{'template'}                       = $_ if ( $_ =~ /glbscripts_template.pl/ );
        $globals{'delib_elecactr.dtd'}             = $_ if ( $_ =~ /delib_elecactr.dtd/ );
        $globals{'delib_stdactr.dtd'}              = $_ if ( $_ =~ /delib_stdactr.dtd/ );
        $globals{'delib_stdsens.dtd'}              = $_ if ( $_ =~ /delib_stdsens.dtd/ );
        $globals{'delib_stepactr.dtd'}             = $_ if ( $_ =~ /delib_stepactr.dtd/ );
        $globals{'elecactr.bamf'}                  = $_ if ( $_ =~ /elecactr.bamf/ );
        $globals{'stdactr.bamf'}                   = $_ if ( $_ =~ /stdactr.bamf/ );
        $globals{'stdsens.bamf'}                   = $_ if ( $_ =~ /stdsens.bamf/ );
        $globals{'stepactr.bamf'}                  = $_ if ( $_ =~ /stepactr.bamf/ );
        $globals{'delib_glbscripts_queryfiles.rt'} = $_ if ( $_ =~ /delib_glbscripts_queryfiles.rt/ );
    }
}

sub getPverRoot {
    $pver_root = shift;
    if ( index( $pver_root, "_gen" ) > 1 ) {
        $pver_root = substr( $pver_root, 0, index( $pver_root, '_gen' ) );
    }
    if ( index( $pver_root, "_bin" ) > 1 ) {
        $pver_root = substr( $pver_root, 0, index( $pver_root, '_bin' ) );
    }
    $pver_root = substr( $pver_root, 0, index( $pver_root, '_out' ) );
}

sub processFile {
    my $file = shift;

    #00\DELib/ElecActr/DELib_ElecActrCoorrLib/_conf/delib_elecactrcoorrlib_process.pm
    #C:\Users\bh82wi\Desktop\test\build\DELib\DELib_ElecActrCoorr\delib_elecactrcoorr_process.pm
    my $filename = $file;
    $filename =~ s/.*\\//g;
    $filename =~ s/.*\///g;
    my $ShortCut = $file;
    my $parent = ();

    if ( $file =~ /_conf/ ) {

        $ShortCut =~ s/\/_conf.*//;
        $ShortCut =~ s/.*\///;
    }
    else {
        $ShortCut =~ s/$filename//;
        $ShortCut =~ s/\\$//;
        $ShortCut =~ s/\/$//;
        $ShortCut =~ s/.*\\//;
        $ShortCut =~ s/.*\///;

    }

    #searching the parent for each file
    if ( $file =~ /elecactr/ ) {
        $parent = "DELib_ElecActr";
    }
    elsif ( $file =~ /stdactr/ ) {
        $parent = "DELib_StdActr";
    }
    elsif ( $file =~ /stdsens/ ) {
        $parent = "DELib_StdSens";
    }
    elsif ( $file =~ /stepactr/ ) {
        $parent = "DELib_StepActr";
    }
    else {
        print "No suitable Parent found for $file at glbscripts_prozess.pm\n";
        conf_process::Log("No suitable Parent found for $file at glbscripts_process.pm\n");
    }

    #preparations of replacements
    $ShortCut =~ s/DELib_//;
    my $elem = $filename;
    $elem =~ s/_process.*//;

    $parent = lc $parent;

    my $tpl = delib_glbscripts_support::readFile( $globals{'template'} );

    #replacing elements in template.pl
    $tpl =~ s/PLACEHOLER/$elem/;
    $tpl =~ s/111/$parent/;
    $tpl =~ s/222/$ShortCut/;

    #comparing consisted and generated file
    compareTwoStr( $tpl, delib_glbscripts_support::readFile($file), $file );

    #check if there are whitespaces in the process.pm at dyn art registering
    my $content = delib_glbscripts_support::readFile($file);
    my @cont = split( /\n/, $content );
    foreach my $line (@cont) {
        whitespaceChecker($line);
    }
    #################################
    #
    # report elements
    #
    ###############################

    my $dtd = $globals{ $parent . ".dtd" };

    if ( $parent eq $elem ) {
        $temp_out .= reportAct( $elem, $dtd );
    }

}

####################################################################################################
# Anonymous function
####################################################################################################
{
    1;
}

