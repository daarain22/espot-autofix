#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
package epmprot_process;
require Exporter;


use Data::Dumper;

####################################################################################################
# Global variables of this package
####################################################################################################
my  $DB;

#List of all perl modules to be loaded
my  @lstModules = qw(
                      epmdb
                      epmsrv
                    );



my $srvDir;       # storage location of the the perl module itself.

#
# List of Files to generate
#
my %gen_files = (
                   "csources" =>  [
                                  ],
                    "headers" =>  [
                                  ],
                    "pavast"  =>  [
                                  ],
                );

#List of all systemconstants that are required to be imported by protected configuration.
#Missing system constant will lead to SWB abortion
my	@lstRequiredSysConst =	qw
(
	EPM_PHIMAX
	CRS_BACKUP_SY
	CRSSENSTYP_SY
);



#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "Epm_Prot";
}

#---------------------------------------------------------------------------------------------------
# Register
#
# Get the target paths of the different file types which can be created in this module;
# Append the files which will be created in this file in the corresponding filelists;
# List all push intentions here.
#---------------------------------------------------------------------------------------------------
sub Register
{

}




#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
  conf_process::Log("# begin Forward phase for " . WhoAmI() . "\n");

  my  $glob = conf_process::Pop("GLOBDATA");

  $srvDir = $glob->{EPM}{EPMSTORAGE}{content};
  $DB = "epmdb"->New();

  ##################################################################################################
  # Load all perl modules
  ##################################################################################################
  foreach my $mod (@lstModules)
  {
    require $srvDir . $mod . ".pm";
  }

  my  $protConf = conf_process::Pop(WhoAmI());
  my  $errHdlr  = $DB->GetErrHdlr();
  my  $dbSysConst = epmdb_sysconst->New($protConf, $errHdlr, \@lstRequiredSysConst);
  $DB->{sysconst} = $dbSysConst;
  conf_process::Log("EPM_PROT input: " . Dumper($protConf));
}


#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{

}





#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
