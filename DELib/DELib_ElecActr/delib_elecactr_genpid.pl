use strict;
use warnings;

package delib;

my $env;
my %paths;

#### Determine environment ####
print "Please select environment:\n1 -> ClearCase\n2 -> Nestor\n3 -> SDOM\n";
do{
    if ($env) {print "Invalid input, please retry:\n";}
    $env = <STDIN>;
    chomp ($env);
}while (!($env =~ /^[1-3]$/));

#### define paths depending on working environment ####
if ($env==1){ 
	$paths{"csv"} = "delib_elecactr_pid.csv";
	$paths{"subs"} = "../../delibglb/_src/delib_glbscripts_genpid.pm";
}elsif ($env==2){ 
	$paths{"csv"} = "delib_elecactr_pid.csv";
	$paths{"subs"} = "../delib_glbscripts/delib_glbscripts_genpid.pm";
}elsif ($env==3){
	$paths{"csv"} = "../_src/_misc/delib_elecactr_pid.csv";
	$paths{"subs"} = "../../delib_glbscripts/_conf/delib_glbscripts_genpid.pm";
}

#### require subfunction files ####
if (-e $paths{"subs"}){
	require $paths{"subs"};
}else {
	&delib::exitScript("nomodules");
}

#### call function to process files ####
&delib::createPIDFile ($paths{"csv"});

#### hint for proceeding with generated file ####
if    ($env ==1){
    print "-------> Checkin on desired branch!\n";
}elsif($env ==2){
    print "-------> Use this File in FSP DELib_Config\n";
}elsif($env ==3){
    print "-------> Use this File in FCC DELib_ElecActr\n";
}

#### exit with no error ####
&delib::exitScript(0);

#### exit routing with error handling ####
sub exitScript{
	my $err = shift;
    my %errorcodes = (
    	"0" 		=> "No errors occured! ",
    	"readonly"	=> "Error: Cannot write file! Make sure it is checkedout and try again!\n",
    	"nocsv" 	=> "Error: Cannot open configuration file! Please check and retry!\n",
    	"nomodules" => "Error: Cannot find required Perl modules! For Nestor/SDOM please fetch DELib_GlbScripts!\n",
    );

    print "".$errorcodes{$err};
    print "Press any key to quit";
    my $dummy = <STDIN>;
    exit(0);
}




