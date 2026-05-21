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
# 
# script is generating the required bamf files
#
# Author : RBOS/DGS-EC/ESH2 Andreas Schiller
# Version: 1.0.0
###################################################################################################
####################################################################################################
# Global settings
####################################################################################################
package delib_bamf_generating;


use strict;
{
	my @dir = ();
	my @elecactr = ();
	my @stdactr = ();
	my @stdsens = ();
	my @stepactr = ();
	my $home = "../";
	my $filecontent = "";
	
	@dir = readDir($home);
	
	foreach my $elem (@dir){
		if ($elem =~ /^DELib/ && ( !($elem =~ /\./))){
			my @subdir = ();
			@subdir = readDir("$home/$elem");
			
			foreach my $file (@subdir){
				if ( $file =~ /_process.pm/ && !($file =~ /glbscripts/) && !($file =~ /glbdef/)){
					if ($elem =~ /ElecActr/ || $elem =~ /Elecactr/){
						push @elecactr, $elem;
					}elsif ( $elem =~ /StdActr/){
						push @stdactr, $elem;
					}elsif ( $elem =~ /StdSens/){
						push @stdsens, $elem;
					}elsif ( $elem =~ /StepActr/){
						push @stepactr, $elem;
					}
						
				}
			}
		}
	}
	
	$filecontent = header();
	foreach my $element (@elecactr){
		$filecontent .= replaceBamf($element, "DELIB_ELECACTR");
	}	
	$filecontent .= footer();
	writeFile("../__ElecActr/elecactr.bamf",$filecontent);
	
	$filecontent = header();
	foreach my $element (@stdactr){
		$filecontent .= replaceBamf($element, "DELIB_STDACTR");
	}	
	$filecontent .= footer();
	writeFile("../__StdActr/stdactr.bamf",$filecontent);
	
	$filecontent = header();
	foreach my $element (@stdsens){
		$filecontent .= replaceBamf($element, "DELIB_STDSENS");
	}	
	$filecontent .= footer();
	writeFile("../__StdSens/stdsens.bamf",$filecontent);
	
	$filecontent = header();
	foreach my $element (@stepactr){
		$filecontent .= replaceBamf($element, "DELIB_STEPACTR");
	}	
	$filecontent .= footer();
	writeFile("../__StepActr/stepactr.bamf",$filecontent);
}

##############################
# writes the shifted content into the given file
#
# returns the file path as a string
###############
sub writeFile {
	my $file    = shift;
	my $content = shift;

	my $enable = 0;
	open( FILE, "> $file" ) or $enable = 1;

	if ( $enable eq 0 ) {
		print("write $file\n");
		print FILE $content;
		close(FILE);
	}
	else {
		print"Warning!!! Not able to write file $file because of write protection!\n";
		}
	return $file;
}

sub replaceBamf {
	my $Shortcut = shift;
	my $parent = shift; 
	
	my $shortcut = lc $Shortcut;
	my $SHORTCUT = uc $Shortcut;
	my $tpl = body();
	$tpl =~ s/000/$shortcut/g;
	$tpl =~ s/111/$parent/g;
	$tpl =~ s/222/$Shortcut/g;
	$tpl =~ s/333/$SHORTCUT/g;

	return $tpl;
}

sub header{
	my $head = "";
	
	$head = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<BUILD-ACTION-MANIFEST xsi:schemaLocation=\"http://bosch.com/schema/buildActionManifest/r1.0 BuildActionManifest_1-0-2.xsd\" xmlns=\"http://bosch.com/schema/buildActionManifest/r1.0\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">
  <SHORT-NAME>RB_Manifest</SHORT-NAME>
  <BUILD-ACTIONS>\n"; 	
	return $head;
}

sub body{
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
      </INPUT-DATAS>
      <REQUIRED-ENVIRONMENT-REF DEST=\"BUILD-ACTION-ENVIRONMENT\">/RB_Manifest/com_bosch_configfw_bfwaction_processstep</REQUIRED-ENVIRONMENT-REF>
    </BUILD-ACTION>
";
	
	return $body;
}

sub footer{
	my $footer = "  </BUILD-ACTIONS>
</BUILD-ACTION-MANIFEST>";
	
	return $footer;
}

##############################
# read the all files and folders of the shifted directory
#
# returns the directory as an array
###############
sub readDir {
	my $dir = shift;
	opendir( DIR, "$dir" );
	my @dircontent = readdir(DIR) or die "Can't readd $dir directory!!\n";
	closedir(DIR);

	return @dircontent;
}



####################################################################################################
# Anonymous function
####################################################################################################
{
	1;
}

