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
# Script used to generate configuration files for Temperature sensors device encapsulation module
#
#
# Author : RBOS/DGS-EC/ESA5 Hubert Baumgartner
# Version: 0.0.1
###################################################################################################
####################################################################################################
# Global settings
####################################################################################################
package delib_glbsrvsnsrseln_process;
require Exporter;
require conf_process;
@ISA       = qw(Exporter);
@EXPORT_OK = qw(execute);
use strict;
use Data::Dumper;
use File::Find;

#use  delib_glbscripts_support;
####################################################################################################
# Global variables
####################################################################################################
my $shortcut = "glbsrvsnsrseln";
my $ShortCut = "GlbSrvSnsrSeln";
my $SHORTCUT = "GLBSRVSNSRSELN";
my $whoami   = "DELib_" . $ShortCut;
my %globals;
my $pver_root;


####################################################################################################
# Global variables for file and directory paths
####################################################################################################
# Variables initialized by method 'Register'

#my $gen_asmsources_target;     # $$target_path_arr[2]  - Target for the generated .asm        files
#my $gen_docu_target;           # $$target_path_arr[3]
my $gen_pavast_target;    # $$target_path_arr[4]  - Target for the generated pavast      files

my $self_store_dir;       #                       - Path for to the script files

####################################################################################################
# WhoAmI - Routine returns name of this module.
#
# \return  String  "DELIB_ELECACTR"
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
    ################################################################################################
    # Recieve the arrays from the conf process
    ################################################################################################
    #                      $_[0]            # is self;
    my $target_path_arr = $_[1];    # Array containg path information for target directories
    $self_store_dir = $_[2];        # Path for self store directory
    my $flist_arr = $_[4];          # Array containing the file lists
    my $file;

    # Add the start of configuration for TSens to the conf process log file
    conf_process::Log( "# start " . WhoAmI() . " configuration script!\n" );
    ################################################################################################
    # Set the directory paths
    ################################################################################################
    getPverRoot( $target_path_arr->[0]);

    $gen_pavast_target = $$target_path_arr[4];

}
####################################################################################################
# "Forward" Routine.
#
# \return  none
####################################################################################################
sub Forward {
    local $/;

    softwareSharingFix();
    conf_process::Log( "# Begin forward phase for " . WhoAmI() . "\n" );

    ################################################################################################
    # get the available Features from DTD-file
    ################################################################################################

    my $temp3;
    my @tempsensors =
      qw(ENVT CENGDST OILT FUELT TEGRCLRUS TEGRCLRDS TTRBNUS TOXICATUS TOXICATDS TPFLTUS TPFLTDS CENGUST TEGRCLR2DS TEGRCLRLPDS CTEGRCLRUS CCACLPDST ENGDATENG HVDDC HYDSYSLOPT HYDSTORGHIPT ENGMIDT HVACSPT ENGCMPTMTT CENGUST2 SCTPMP1T CTEVINVRUS CTEVCHRGRDS CTEVLEDS CTEVEMDS CHDT HYDSTORGLOPT HYDSYSHIPTSEC CCACHPDST GBXOILT AIRTIN AIRTOUT COOLTTIN COOLTTOUT COOLTTRADROUT HTANKT HTIN HTOUT CACDSTLP ENGOILT DFLTEMP NOTEMP AIRHUMT);
    my @pressensors =
      qw(ENVP PAIRFLTDS CACUSP OILP FUELP PTRBNDS CACDSP PINTKVUS PTRBNUS PPFLTUS PPFLTDIFF BRKBSTP CRKCSPABSLT GBXOILP WTRCOOLTP WTRCOOLTP1 AIRPIN AIRPOUT COOLTPIN COOLTPOUT HPDIFF HPIN HPOUTPRR HTANKP EXHPPFLT CACDSPLP PEXHMNFLD PTRBNABSLTUS FLFLTDSP NOPRES);
    my @digsensors        = qw(PASSDOORRDNT NODIG);
    my @tempsensorsDGS    = qw(AFST CACUST CACDST TINTKVUS);
    my %tempsensorsDGS_sy = ( "AFST", 5, "CACUST", 4, "CACDST", 3, "TINTKVUS", 1 );
    my $compucontent      = "";
    my $compucontent1     = "";
    my $compucontent2     = "";
    my $compucontent3     = "";
    my $compucont         = "";
    my $compucont1        = "";
    my $compucont2        = "";
    my $compucont3        = "";
    my $count             = 0;
    my $count1            = 0;
    my $count2            = 0;
    my $count3            = 0;
    my $totalcount;
    my %gconf;
    my $sy                = "";
    my $compucontentvalid = "<SW-COMPU-SCALE> 
					<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_DFLTEMP</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
					<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_DFLTEMP</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
					<SW-COMPU-CONST> 
					<VT>DFLTEMP</VT> 
					</SW-COMPU-CONST> 
					</SW-COMPU-SCALE>";
    my $compucontentnotemp = "<SW-COMPU-SCALE> 
					<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_NOTEMP</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
					<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_NOTEMP</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
					<SW-COMPU-CONST> 
					<VT>NOTEMP</VT> 
					</SW-COMPU-CONST> 
					</SW-COMPU-SCALE>";
    my $compucontentnodig = "<SW-COMPU-SCALE> 
					<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_NODIG</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
					<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_NODIG</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
					<SW-COMPU-CONST> 
					<VT>NODIG</VT> 
					</SW-COMPU-CONST> 
					</SW-COMPU-SCALE>";
    my $compucontentnopres = "<SW-COMPU-SCALE> 
					<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_NOPRES</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
					<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_NOPRES</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
					<SW-COMPU-CONST> 
					<VT>NOPRES</VT> 
					</SW-COMPU-CONST> 
					</SW-COMPU-SCALE>";
    my $compucontvalid  = "<SW-SYSTEMCONST-REF>DELIB_DFLTEMP</SW-SYSTEMCONST-REF>";
    my $compucontnotemp = "<SW-SYSTEMCONST-REF>DELIB_NOTEMP</SW-SYSTEMCONST-REF>";
    my $compucontnodig  = "<SW-SYSTEMCONST-REF>DELIB_NODIG</SW-SYSTEMCONST-REF>";
    my $compucontnopres = "<SW-SYSTEMCONST-REF>DELIB_NOPRES</SW-SYSTEMCONST-REF>";

    #print `cd`;
    my $logstr = `cd`;

    conf_process::Log( "Verzeichnis: " . $logstr . "\n" );

    my $infile = $globals{'infile'};

    open( GCONF, "<$infile" ) || die "$infile not found\n";
    my $file;
    $file = <GCONF>;
    my @Loglines = split( /\n/, $file );

    foreach my $line (@Loglines) {
        chomp $line;
        if ( $line =~ /_SY<\/SHORT-NAME>/ ) {
            $line =~ s/.*<SHORT-NAME>//;
            $line =~ s/<.*//;
            $sy = $line;
        }
        elsif ( $line =~ /_SC<\/SHORT-NAME>/ ) {
            $line =~ s/.*<SHORT-NAME>//;
            $line =~ s/<.*//;
            $sy = $line;
        }
        if ( $line =~ /<VF>/ ) {
            $line =~ s/.*<VF>//;
            $line =~ s/<.*//;
            $gconf{$sy} = $line;
            $sy = "";
        }
    }

    #print Dumper(\%gconf);

    foreach my $temp (@tempsensors) {
        my $temp1 = "$temp" . "_TYPAVL_SY";
        my $tempx = "$temp" . "_TYPAVL_SC";
        my $tempy = "DELIB_" . "$temp" . "_TYPAVL_SC";
        foreach my $key ( keys %gconf ) {
            if ( ( $key eq $temp1 ) || ( $key eq $tempx ) || ( $key eq $tempy ) ) {
                if ( $gconf{$key} eq 1 ) {
                    $count1 = $count1 + 1;
                    $temp3  = $temp;
                    foreach my $temp2 ($temp3) {
                        $compucontent .= "<SW-COMPU-SCALE> 
					<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
					<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
					<SW-COMPU-CONST> 
					<VT>" . $temp2 . "</VT> 
					</SW-COMPU-CONST> 
					</SW-COMPU-SCALE>
					";
                        $compucont .= "<SW-SYSTEMCONST-REF>DELIB_$temp2</SW-SYSTEMCONST-REF> 
					";
                    }
                }
            }
        }
    }
    ##########Naveen############
    foreach my $temp (@tempsensorsDGS) {
        if (   ( $gconf{INTKAIRT_SNSR1POS_SC} eq $tempsensorsDGS_sy{$temp} )
            || ( $gconf{INTKAIRT_SNSR2POS_SC} eq $tempsensorsDGS_sy{$temp} )
            || ( $gconf{INTKAIRT_SNSR3POS_SC} eq $tempsensorsDGS_sy{$temp} ) )

        {
            $count2 = $count2 + 1;
            $temp3  = $temp;
            foreach my $temp2 ($temp3) {
                $compucontent1 .= "<SW-COMPU-SCALE> 
					<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
					<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
					<SW-COMPU-CONST> 
					<VT>" . $temp2 . "</VT> 
					</SW-COMPU-CONST> 
					</SW-COMPU-SCALE>
					";
                $compucont1 .= "<SW-SYSTEMCONST-REF>DELIB_$temp2</SW-SYSTEMCONST-REF> 
					";
            }

        }
    }

    if ( ( $count1 == 0 && $count2 == 0 ) ) {
        $compucontentvalid = "";
    }

    foreach my $temp (@pressensors) {
        my $temp1 = "$temp" . "_TYPAVL_SY";
        my $tempx = "$temp" . "_TYPAVL_SC";
        my $tempy = "DELIB_" . "$temp" . "_TYPAVL_SC";
        foreach my $key ( keys %gconf ) {
            if ( ( $key eq $temp1 ) || ( $key eq $tempx ) || ( $key eq $tempy ) ) {
                if ( $gconf{$key} eq 1 ) {
                    $count = $count + 1;
                    $temp3 = $temp;
                    foreach my $temp2 ($temp3) {
                        $compucontent2 .= "<SW-COMPU-SCALE> 
						<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
						<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
						<SW-COMPU-CONST> 
						<VT>" . $temp2 . "</VT> 
						</SW-COMPU-CONST> 
						</SW-COMPU-SCALE>
						";
                        $compucont2 .= "<SW-SYSTEMCONST-REF>DELIB_$temp2</SW-SYSTEMCONST-REF> 
						";
                    }
                }
            }
        }
    }

    $totalcount = $count + $count1 + $count2 + 4;

    #####################NaveenEnd##################

    my $compu_cont = "<?xml version=\"1.0\" encoding=\"ISO-8859-1\"?>
<!DOCTYPE MSRSW PUBLIC \"-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN\" \"msrsw_v222_rb17.xml.dtd\">
";
    $compu_cont .= "<MSRSW>
<CATEGORY>PaVaSt</CATEGORY>
<ADMIN-DATA>    
</ADMIN-DATA>
<SW-SYSTEMS>
<SW-SYSTEM>
<LONG-NAME>EDC/ME(D) 17</LONG-NAME>
<SHORT-NAME>MEDC17</SHORT-NAME>
<SW-DATA-DICTIONARY-SPEC>
<SW-VARIABLES> 
<SW-VARIABLE> 
<LONG-NAME>e_:Array to hold float values of sensors:_e;d_:SW Version der Applikationsdaten:_d</LONG-NAME> 
<SHORT-NAME>DELib_xArrSnsr</SHORT-NAME> 
<CATEGORY>VALUE</CATEGORY> 
<SW-ARRAYSIZE> 
<VF>DELIB_TOTALSNSR_SC</VF> 
</SW-ARRAYSIZE> 
<SW-DATA-DEF-PROPS> 
<SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF> 
<SW-BASE-TYPE-REF>real32</SW-BASE-TYPE-REF> 
<SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> 
<SW-CODE-SYNTAX-REF>MsgA_r32</SW-CODE-SYNTAX-REF> 
<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF> 
<SW-DATA-CONSTR-REF>DataConstrC__0551e37_1e37_r32</SW-DATA-CONSTR-REF> 
<SW-IMPL-POLICY>MESSAGE</SW-IMPL-POLICY> 
<SW-VARIABLE-ACCESS-IMPL-POLICY>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL-POLICY> 
</SW-DATA-DEF-PROPS> 
</SW-VARIABLE> 
<SW-VARIABLE> 
<LONG-NAME>e_:Array to hold sensor values:_e;d_:SW Version der Applikationsdaten:_d</LONG-NAME> 
<SHORT-NAME>DELib_phyArrSnsr</SHORT-NAME> 
<CATEGORY>VALUE</CATEGORY> 
<SW-ARRAYSIZE> 
<VF>DELIB_TOTALSNSR_SC</VF> 
</SW-ARRAYSIZE> 
<SW-DATA-DEF-PROPS> 
<SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF> 
<SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF> 
<SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> 
<SW-CODE-SYNTAX-REF>MsgA_s16</SW-CODE-SYNTAX-REF> 
<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF> 
<SW-IMPL-POLICY>MESSAGE</SW-IMPL-POLICY> 
<SW-VARIABLE-ACCESS-IMPL-POLICY>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL-POLICY> 
</SW-DATA-DEF-PROPS> 
</SW-VARIABLE> 
<SW-VARIABLE> 
<LONG-NAME>e_:SW Version of DELib calibration data:_e;d_:SW Version der Applikationsdaten:_d</LONG-NAME> 
<SHORT-NAME>DELib_stArrSnsr</SHORT-NAME> 
<CATEGORY>VALUE</CATEGORY> 
<SW-ARRAYSIZE> 
<VF>DELIB_TOTALSNSR_SC</VF> 
</SW-ARRAYSIZE> 
<SW-DATA-DEF-PROPS> 
<SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF> 
<SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF> 
<SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> 
<SW-CODE-SYNTAX-REF>MsgA_u8</SW-CODE-SYNTAX-REF> 
<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF> 
<SW-IMPL-POLICY>MESSAGE</SW-IMPL-POLICY> 
<SW-VARIABLE-ACCESS-IMPL-POLICY>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL-POLICY> 
</SW-DATA-DEF-PROPS> 
</SW-VARIABLE> 
<SW-VARIABLE> 
<LONG-NAME>e_:SW Version of DELib calibration data:_e;d_:SW Version der Applikationsdaten:_d</LONG-NAME> 
<SHORT-NAME>DELib_idxArrSnsr</SHORT-NAME> 
<CATEGORY>VALUE</CATEGORY> 
<SW-ARRAYSIZE> 
<VF>DELIB_TOTALSNSR_SC</VF> 
</SW-ARRAYSIZE> 
<SW-DATA-DEF-PROPS> 
<SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF> 
<SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF> 
<SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> 
<SW-CODE-SYNTAX-REF>MsgA_u16</SW-CODE-SYNTAX-REF> 
<SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF> 
<SW-IMPL-POLICY>MESSAGE</SW-IMPL-POLICY> 
<SW-VARIABLE-ACCESS-IMPL-POLICY>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL-POLICY> 
</SW-DATA-DEF-PROPS> 
</SW-VARIABLE> 
</SW-VARIABLES>
<SW-SYSTEMCONSTS>
<SW-SYSTEMCONST>
<LONG-NAME>Total number of sensors configured Via DELib</LONG-NAME>
<SHORT-NAME>DELIB_TOTALSNSR_SC</SHORT-NAME>
<DESC>Typ der verwendeten Beschleunigungsüberachung</DESC>
<CATEGORY>STABLE</CATEGORY>
<ADMIN-DATA>
<DOC-REVISIONS>
<DOC-REVISION>
<REVISION-LABEL>0</REVISION-LABEL>
<ISSUED-BY>SCR2SI</ISSUED-BY>
<DATE>28.07.2009 10:25</DATE>
</DOC-REVISION>
</DOC-REVISIONS>
</ADMIN-DATA>
<SW-VALUES-CODED>
<VF>" . $totalcount . "</VF>
</SW-VALUES-CODED>
<SW-DATA-DEF-PROPS>
<SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
<SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
</SW-DATA-DEF-PROPS>
</SW-SYSTEMCONST>
</SW-SYSTEMCONSTS>
<SW-COMPU-METHODS>
<SW-COMPU-METHOD> 
<SHORT-NAME>DELIB_ALLTEMP_VERB_COMPU</SHORT-NAME> 
<CATEGORY>TAB_VERB</CATEGORY> 
<ADMIN-DATA> 
<DOC-REVISIONS> 
<DOC-REVISION> 
<ISSUED-BY>DELib:Abey Palayiparambil (RBEI/EEA3)</ISSUED-BY> 
</DOC-REVISION> 
</DOC-REVISIONS> 
</ADMIN-DATA> 
<SW-UNIT-REF>no_sw_unit</SW-UNIT-REF> 
<SW-COMPU-INTERNAL-TO-PHYS> 
<SW-COMPU-SCALES> 
" . $compucontent . "
" . $compucontentvalid . "
" . $compucontentnotemp . "
" . $compucontent1 . "                     
</SW-COMPU-SCALES> 
</SW-COMPU-INTERNAL-TO-PHYS> 
</SW-COMPU-METHOD> 
";

    foreach my $temp (@digsensors) {
        my $temp1 = "$temp" . "_TYPAVL_SC";
        foreach my $key ( keys %gconf ) {
            if ( $key =~ /$temp1/ ) {
                if ( $gconf{$key} eq 1 ) {
                    $count3 = $count3 + 1;
                    $temp3  = $temp;
                    foreach my $temp2 ($temp3) {
                        $compucontent3 .= "<SW-COMPU-SCALE> 
						<LOWER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></LOWER-LIMIT> 
						<UPPER-LIMIT><SW-SYSTEMCONST-CODED-REF>DELIB_$temp2</SW-SYSTEMCONST-CODED-REF></UPPER-LIMIT> 
						<SW-COMPU-CONST> 
						<VT>" . $temp2 . "</VT> 
						</SW-COMPU-CONST> 
						</SW-COMPU-SCALE>
						";
                        $compucont3 .= "<SW-SYSTEMCONST-REF>DELIB_$temp2</SW-SYSTEMCONST-REF> 
						";
                    }
                }
            }
        }
    }
    $compu_cont .= "<SW-COMPU-METHOD> 
<SHORT-NAME>DELIB_ALLRDNTDIGSENS_VERB_COMPU</SHORT-NAME> 
<CATEGORY>TAB_VERB</CATEGORY> 
<ADMIN-DATA> 
<DOC-REVISIONS> 
<DOC-REVISION> 
<ISSUED-BY>DELib:Abey Palayiparambil (RBEI/EEA3)</ISSUED-BY> 
</DOC-REVISION> 
</DOC-REVISIONS> 
</ADMIN-DATA> 
<SW-UNIT-REF>no_sw_unit</SW-UNIT-REF> 
<SW-COMPU-INTERNAL-TO-PHYS> 
<SW-COMPU-SCALES> 
" . $compucontent3 . " 
" . $compucontentnodig . "                     
</SW-COMPU-SCALES> 
</SW-COMPU-INTERNAL-TO-PHYS> 
</SW-COMPU-METHOD>
";
    $compu_cont .= "<SW-COMPU-METHOD> 
<SHORT-NAME>DELIB_ALLPRES_VERB_COMPU</SHORT-NAME> 
<CATEGORY>TAB_VERB</CATEGORY> 
<ADMIN-DATA> 
<DOC-REVISIONS> 
<DOC-REVISION> 
<ISSUED-BY>DELib:Abey Palayiparambil (RBEI/EEA3)</ISSUED-BY> 
</DOC-REVISION> 
</DOC-REVISIONS> 
</ADMIN-DATA> 
<SW-UNIT-REF>no_sw_unit</SW-UNIT-REF> 
<SW-COMPU-INTERNAL-TO-PHYS> 
<SW-COMPU-SCALES> 
" . $compucontent2 . " 
" . $compucontentnopres . "                    
</SW-COMPU-SCALES> 
</SW-COMPU-INTERNAL-TO-PHYS> 
</SW-COMPU-METHOD>			
</SW-COMPU-METHODS>
<SW-DATA-CONSTRS> 
<SW-DATA-CONSTR> 
<SHORT-NAME>DataConstrC__0551e37_1e37_r32</SHORT-NAME> 
<SW-DATA-CONSTR-RULE> 
<SW-INTERNAL-CONSTRS> 
<LOWER-LIMIT INTERVAL-TYPE=\"CLOSED\">-1e37</LOWER-LIMIT> 
<UPPER-LIMIT INTERVAL-TYPE=\"CLOSED\">1e37</UPPER-LIMIT> 
</SW-INTERNAL-CONSTRS> 
</SW-DATA-CONSTR-RULE> 
</SW-DATA-CONSTR> 
</SW-DATA-CONSTRS>
</SW-DATA-DICTIONARY-SPEC>
";
    $compu_cont .= "<SW-COMPONENT-SPEC>
<SW-COMPONENTS>
<SW-FEATURE>
<SHORT-NAME>DELib_GlbSrvSnsrSeln_Auto</SHORT-NAME>
<CATEGORY>FCT</CATEGORY>
<SW-FEATURE-OWNED-ELEMENTS>
<SW-FEATURE-ELEMENTS>
<SW-COMPU-METHOD-REFS>
<SW-COMPU-METHOD-REF>DELIB_ALLTEMP_VERB_COMPU</SW-COMPU-METHOD-REF> 
<SW-COMPU-METHOD-REF>DELIB_ALLPRES_VERB_COMPU</SW-COMPU-METHOD-REF>
</SW-COMPU-METHOD-REFS>
<SW-SYSTEMCONST-REFS>
<SW-SYSTEMCONST-REF>DELIB_TOTALSNSR_SC</SW-SYSTEMCONST-REF>
</SW-SYSTEMCONST-REFS>  
<SW-VARIABLE-REFS> 
<SW-VARIABLE-REF>DELib_xArrSnsr</SW-VARIABLE-REF> 
<SW-VARIABLE-REF>DELib_phyArrSnsr</SW-VARIABLE-REF> 
<SW-VARIABLE-REF>DELib_stArrSnsr</SW-VARIABLE-REF> 
<SW-VARIABLE-REF>DELib_idxArrSnsr</SW-VARIABLE-REF> 
</SW-VARIABLE-REFS>              
</SW-FEATURE-ELEMENTS>
</SW-FEATURE-OWNED-ELEMENTS>
<SW-FEATURE-INTERFACES>
<SW-FEATURE-INTERFACE><SHORT-NAME>DELib_GlbSrvSnsrSeln_Auto_Ex</SHORT-NAME>
<CATEGORY>EXPORT</CATEGORY>
<SW-INTERFACE-EXPORTS>
<SW-INTERFACE-EXPORT>
<SW-INTERFACE-EXPORT-SCOPE>
<SW-INTERFACE-EXPORT-LEVEL>PARENT</SW-INTERFACE-EXPORT-LEVEL>
</SW-INTERFACE-EXPORT-SCOPE>
<SW-FEATURE-ELEMENTS>
<SW-SYSTEMCONST-REFS>
<SW-SYSTEMCONST-REF>DELIB_TOTALSNSR_SC</SW-SYSTEMCONST-REF>
</SW-SYSTEMCONST-REFS>
<SW-VARIABLE-REFS> 
<SW-VARIABLE-REF>DELib_xArrSnsr</SW-VARIABLE-REF> 
<SW-VARIABLE-REF>DELib_phyArrSnsr</SW-VARIABLE-REF> 
<SW-VARIABLE-REF>DELib_stArrSnsr</SW-VARIABLE-REF> 
<SW-VARIABLE-REF>DELib_idxArrSnsr</SW-VARIABLE-REF> 
</SW-VARIABLE-REFS>
</SW-FEATURE-ELEMENTS>
</SW-INTERFACE-EXPORT>
</SW-INTERFACE-EXPORTS>
</SW-FEATURE-INTERFACE>
<SW-FEATURE-INTERFACE>
<SHORT-NAME>DELib_GlbSrvSnsrSeln_Auto_Im</SHORT-NAME>
<CATEGORY>IMPORT</CATEGORY>
<SW-INTERFACE-IMPORTS>
<SW-INTERFACE-IMPORT>
<SW-FEATURE-ELEMENTS>
<SW-SYSTEMCONST-REFS>
" . $compucont . "
" . $compucontvalid . " 
" . $compucontnotemp . "
" . $compucontnodig . "
" . $compucontnopres . "
" . $compucont1 . "
" . $compucont2 . "
" . $compucont3 . "
</SW-SYSTEMCONST-REFS>
</SW-FEATURE-ELEMENTS>
</SW-INTERFACE-IMPORT>
</SW-INTERFACE-IMPORTS>
</SW-FEATURE-INTERFACE> 
</SW-FEATURE-INTERFACES>			  
</SW-FEATURE>
</SW-COMPONENTS>
</SW-COMPONENT-SPEC>
</SW-SYSTEM>
</SW-SYSTEMS>
<MATCHING-DCIS>
<MATCHING-DCI>
<SHORT-LABEL>PaVaSt</SHORT-LABEL>
</MATCHING-DCI>
</MATCHING-DCIS>
</MSRSW>
";
    my $filename = "delib_" . $shortcut . "_auto_pavast.xml";
    conf_process::Log("open $gen_pavast_target$filename\n");

    #if ( ($count == 0) || ($count1 == 0 && $count2 == 0)  ) {
    if ( $count == 0 ) {
        conf_process::Log("Warning!!!No Pressure sensor is configured\n");
    }
    if ( ( $count1 == 0 && $count2 == 0 ) ) {
        conf_process::Log("Warning!!!No Temperature sensor is configured\n");
    }

    #}
    #else {
    open( OUTPUT, ">$gen_pavast_target$filename" );
    print OUTPUT $compu_cont;
    close(OUTPUT);

    #}
    close(GCONF);
    conf_process::RegisterDynamicArtifact( 'GEN_PAVAST_TARGET', $filename, 'PAVAST', $whoami, 'FC', WhoAmI() );

    conf_process::Log( "generate pavast files for glbsrvsnsrseln " . "\n" );

    #EEPStuff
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
####################################################################################################
# Handle generation process of specified array of files.
#
# Function is used to handle gneration process of files which have to be generated for this module.
#
# \param   none
# \return  none
####################################################################################################
sub softwareSharingFix {
    find( { wanted => \&process_file, no_chdir => 1 }, $pver_root . "/GConf/" );
}

sub process_file {
    if ( -f $_ ) {
        $globals{'infile'}    = $_ if ( $_ =~ /gconf_sy_pavast.xml/ );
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

####################################################################################################
# Anonymous function
####################################################################################################
{
    1;
}

